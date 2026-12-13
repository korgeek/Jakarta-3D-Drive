#include "metal.hpp"
#include "city.hpp"
#include "atlas.hpp"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <cstring>
using namespace MTL;
using ID=AccelerationStructureInstanceDescriptor;
constexpr int capacity=4096;
struct Globals{Camera cam,prev;};
struct Range{unsigned model,offset,count;};
float halton(int i,int base){
    float f=1,val=0;
    while(i){f/=base;val+=f*(i%base);i/=base;}
    return val;
}
struct Engine{
    Device*d=CreateSystemDefaultDevice(); CommandQueue*q;
    Buffer *geo,*poses,*ids,*scratch,*pixels;
    Texture *atlas,*visibility,*depth,*light,*color,*motion,*scaled;
    ComputePipelineState *trace,*grade,*finish;
    RenderPipelineState* raster; DepthStencilState* depthTest;
    MTLFX::SpatialScaler* spatial=nullptr;
    MTLFX::TemporalScaler* temporal=nullptr;
    AccelerationStructure *world;
    vector<AccelerationStructure*> structures;
    NS::Array *blas;
    int w,h,W,H,spp,quality,mode;
    double gpu=0;
    Texture* tex(PixelFormat fmt,int x,int y,int flags,bool mip=false){
        auto t=TextureDescriptor::texture2DDescriptor(fmt,x,y,mip);
        t->setStorageMode(StorageModePrivate);t->setUsage(TextureUsage(flags));
        auto result=d->newTexture(t);check(result,"texture allocation failed");return result;
    }
    void wait(CommandBuffer*cb){
        cb->commit();cb->waitUntilCompleted();check(cb->status()==CommandBufferStatusCompleted,"GPU command failed",cb->error());
        gpu+=cb->GPUEndTime()-cb->GPUStartTime();
    }
    void setupGeometry(){
        makeCity();
        fprintf(stderr,"Scene: %zu unique triangles, %zu meshes\n",vert.size()/3,meshes.size());
        check(vert.size()/3<(1<<20),"index overflow");
        geo=d->newBuffer(vert.data(),vert.size()*sizeof(Vertex),ResourceStorageModeShared);
        vert.clear();vert.shrink_to_fit();
        auto cb=q->commandBuffer();
        auto b=cb->blitCommandEncoder();b->generateMipmaps(atlas);b->endEncoding();
        auto as=cb->accelerationStructureCommandEncoder();
        vector<Buffer*> tmp;
        for(auto &mesh:meshes){
            auto tri=AccelerationStructureTriangleGeometryDescriptor::descriptor();
            tri->setVertexBuffer(geo);tri->setVertexStride(sizeof(Vertex));tri->setTriangleCount(mesh.len/3);
            tri->setVertexBufferOffset(mesh.start*sizeof(Vertex));tri->setVertexFormat(AttributeFormatFloat3);tri->setOpaque(true);
            auto desc=PrimitiveAccelerationStructureDescriptor::descriptor();
            desc->setGeometryDescriptors(NS::Array::array(tri));auto size=d->accelerationStructureSizes(desc);
            auto mem=d->newBuffer(size.buildScratchBufferSize,ResourceStorageModePrivate);
            auto obj=d->newAccelerationStructure(size.accelerationStructureSize);
            as->buildAccelerationStructure(obj,desc,mem,0);structures.push_back(obj);tmp.push_back(mem);
        }
        as->endEncoding();wait(cb);for(auto mem:tmp)mem->release();
        blas=NS::Array::array((const NS::Object*const*)structures.data(),structures.size())->retain();
        poses=d->newBuffer(capacity*sizeof(Pose),ResourceStorageModeShared);
        ids=d->newBuffer(capacity*sizeof(ID),ResourceStorageModeShared);
        auto desc=InstanceAccelerationStructureDescriptor::descriptor();
        desc->setInstancedAccelerationStructures(blas);desc->setInstanceDescriptorBuffer(ids);
        desc->setInstanceCount(capacity);auto size=d->accelerationStructureSizes(desc);
        scratch=d->newBuffer(size.buildScratchBufferSize,ResourceStorageModePrivate);world=d->newAccelerationStructure(size.accelerationStructureSize);
    }
    Engine(int width,int out,int samples,int ql,int fx):w(width),h(width*9/16),W(out),H(out*9/16),spp(samples),quality(ql),mode(fx){
        check(d&&d->supportsRaytracing(),"Hardware RT device unavailable");
        check(width%16==0&&out%16==0&&spp>0&&W>=w,"invalid size");
        q=d->newCommandQueue();std::ifstream in("src/city.metal");std::ostringstream s;s<<in.rdbuf();
        auto lib=compileMSL(d,s.str().c_str());
        NS::Error* err=nullptr;
        auto pipe=[&](const char* name){
            auto state=d->newComputePipelineState(lib->newFunction(str(name)),&err);check(state,name,err);return state;
        };
        trace=pipe("shade");grade=pipe("grade");finish=pipe("finish");
        auto desc=RenderPipelineDescriptor::alloc()->init();
        desc->setVertexFunction(lib->newFunction(str("project")));desc->setFragmentFunction(lib->newFunction(str("recordHit")));
        desc->colorAttachments()->object(0)->setPixelFormat(PixelFormatRGBA32Uint);
        desc->setDepthAttachmentPixelFormat(PixelFormatDepth32Float);
        raster=d->newRenderPipelineState(desc,&err);check(raster,"raster failed",err);
        auto ds=DepthStencilDescriptor::alloc()->init();
        ds->setDepthCompareFunction(CompareFunctionLess);ds->setDepthWriteEnabled(true);depthTest=d->newDepthStencilState(ds);
        int rw=TextureUsageShaderRead|TextureUsageShaderWrite;
        int rt=TextureUsageShaderRead|TextureUsageRenderTarget;
        visibility=tex(PixelFormatRGBA32Uint,w,h,rt);depth=tex(PixelFormatDepth32Float,w,h,rt);
        light=tex(PixelFormatRGBA16Float,w,h,rw,true);
        color=tex(PixelFormatRGBA16Float,w,h,rw|rt);
        motion=tex(PixelFormatRG16Float,w,h,rw|rt);
        scaled=color;
        if(W!=w){
            scaled=tex(PixelFormatRGBA16Float,W,H,rw|rt);
            auto configure=[&](auto x){
                x->setInputWidth(w);x->setInputHeight(h);x->setOutputWidth(W);x->setOutputHeight(H);
                x->setColorTextureFormat(color->pixelFormat());x->setOutputTextureFormat(scaled->pixelFormat());
            };
            if(mode==2){
                auto x=MTLFX::TemporalScalerDescriptor::alloc()->init();configure(x);
                x->setDepthTextureFormat(depth->pixelFormat());x->setMotionTextureFormat(motion->pixelFormat());
                x->setAutoExposureEnabled(false);
                temporal=x->newTemporalScaler(d);check(temporal,"MetalFX temporal unavailable");
                temporal->setColorTexture(color);temporal->setOutputTexture(scaled);
                temporal->setDepthTexture(depth);temporal->setMotionTexture(motion);temporal->setDepthReversed(false);
                temporal->setMotionVectorScaleX(w);temporal->setMotionVectorScaleY(h);
            }else{
                auto x=MTLFX::SpatialScalerDescriptor::alloc()->init();configure(x);
                x->setColorProcessingMode(MTLFX::SpatialScalerColorProcessingModePerceptual);
                spatial=x->newSpatialScaler(d);check(spatial,"MetalFX spatial unavailable");
                spatial->setColorTexture(color);spatial->setOutputTexture(scaled);
            }
        }
        pixels=d->newBuffer(W*H*(mode==3?8:4),ResourceStorageModeShared);
        atlas=makeAtlas(d,quality>=2?2048:1024);
        setupGeometry();check(d->currentAllocatedSize()<d->recommendedMaxWorkingSetSize()*.8,"working set budget exceeded");
        fprintf(stderr,"ARM64 Metal %dx%d -> %dx%d %s spp=%d quality=%d",w,h,W,H,temporal?"MetalFX_Temporal":(spatial?"MetalFX_Spatial":"native"),spp,quality);
        metrics(d);gpu=0;
    }
    vector<Range> updateScene(CommandBuffer*cb,const Camera& c){
        sceneAt(c.eye.w,c.eye.xyz);
        auto p=(Pose*)poses->contents();auto a=(ID*)ids->contents();
        vector<Range> draws;
        int count=0;
        for(unsigned k=0;k<meshes.size();k++){
            auto &m=meshes[k];int start=count;
            for(auto pose:m.poses){
                check(count<capacity-1,"too many objects");
                a[count]={};
                auto& mat=a[count].transformationMatrix;
                for(int j=0;j<4;j++)memcpy(&mat.columns[j],(char*)&pose+j*16,12);
                a[count].options=AccelerationStructureInstanceOptionOpaque;a[count].mask=255;a[count].accelerationStructureIndex=k;
                // Encode longitudinal velocity for temporal reprojection.
                float x=fabsf(pose.P.x);
                pose.paint.w=int(k)==scooter?(pose.P.x<0?11.8f:-11.8f):int(k)==hero||int(k)==rims?speed:(int(k)==coach||int(k)==sedan||int(k)==suv)?
                    (pose.P.x<0?(x<5?12:x<9?14:x<13?12.7:10.1):-(10.3f+1.6f*roundf((x-3.15f)/3.7f))):0;
                p[count++]=pose;
            }
            if(count>start)draws.push_back({k,unsigned(start),unsigned(count-start)});
        }
        auto desc=InstanceAccelerationStructureDescriptor::descriptor();desc->setInstancedAccelerationStructures(blas);
        desc->setInstanceDescriptorBuffer(ids);desc->setInstanceCount(count);
        auto enc=cb->accelerationStructureCommandEncoder();enc->buildAccelerationStructure(world,desc,scratch,0);enc->endEncoding();
        return draws;
    }
    void draw(int frame,bool reset){
        float time=(frame+.5f)/30;
        for(int i=0;i<spp;i++){
            auto pool=NS::AutoreleasePool::alloc()->init();
            bool last=i==spp-1;
            int index=temporal?frame%16+1:0;
            float jx=index?halton(index,2)-.5f:0,jy=index?halton(index,3)-.5f:0;
            float dt=((i+.5f)/spp-.5f)*.52f/30;
            // Decouple the exposure time from the two spatial jitter axes.
            float ax=spp==1?0:halton(i,2)-.5f+.5f/spp;
            float ay=spp==1?0:float((i*7)%spp+.5f)/spp-.5f;
            Camera c=camera(time+dt,16.f/9,jx+ax,jy+ay,i,spp,quality);
            c.extra.y=w;c.extra.z=h;c.extra.w=mode;
            Globals g={c,camera(time-1.f/30+dt,16.f/9,0,0,i,spp,quality)};
            auto cb=q->commandBuffer();auto draws=updateScene(cb,c);
            auto rp=RenderPassDescriptor::renderPassDescriptor();
            auto ca=rp->colorAttachments()->object(0);ca->setTexture(visibility);ca->setLoadAction(LoadActionClear);ca->setClearColor({0,0,0,0});ca->setStoreAction(StoreActionStore);
            auto da=rp->depthAttachment();da->setTexture(depth);da->setLoadAction(LoadActionClear);da->setClearDepth(1);da->setStoreAction(temporal?StoreActionStore:StoreActionDontCare);
            auto r=cb->renderCommandEncoder(rp);r->setRenderPipelineState(raster);r->setDepthStencilState(depthTest);
            r->setVertexBytes(&c,sizeof(c),0);r->setVertexBuffer(geo,0,1);r->setVertexBuffer(poses,0,2);
            for(auto run:draws){
                auto&m=meshes[run.model];
                r->drawPrimitives(PrimitiveTypeTriangle,m.start,m.len,run.count,run.offset);
            }
            r->endEncoding();
            auto e=cb->computeCommandEncoder();e->setComputePipelineState(trace);
            e->setBytes(&g,sizeof(g),0);e->setBuffer(geo,0,1);e->setBuffer(poses,0,2);
            e->setAccelerationStructure(world,3);
            for(auto a:structures)e->useResource(a,ResourceUsageRead);
            e->setTexture(visibility,0);e->setTexture(light,1);e->setTexture(atlas,2);e->setTexture(motion,3);
            e->dispatchThreads({unsigned(w),unsigned(h),1},{16,8,1});e->endEncoding();
            if(last){
                auto b=cb->blitCommandEncoder();b->generateMipmaps(light);b->endEncoding();
                e=cb->computeCommandEncoder();e->setComputePipelineState(grade);
                e->setTexture(light,0);e->setTexture(color,1);e->dispatchThreads({unsigned(w),unsigned(h),1},{16,8,1});e->endEncoding();
                if(spatial)spatial->encodeToCommandBuffer(cb);
                if(temporal){
                    temporal->setReset(reset||frame==180||frame==360||frame==510||frame==660);
                    temporal->setJitterOffsetX(jx);temporal->setJitterOffsetY(jy);temporal->encodeToCommandBuffer(cb);
                }
                e=cb->computeCommandEncoder();e->setComputePipelineState(finish);
                e->setTexture(scaled,0);e->setTexture(atlas,1);e->setBytes(&c,sizeof(c),0);e->setBuffer(pixels,0,1);
                e->dispatchThreads({unsigned(W),unsigned(H),1},{16,8,1});e->endEncoding();
            }
            wait(cb);pool->release();
        }
    }
};
int main(int argc,char**argv){
    if(argc<8){fprintf(stderr,"usage: sudirman nativeWidth outputWidth first count spp quality fx[0=native 1=spatial 2=temporal 3=native16] [step] [discard]\n");return 1;}
    auto pool=NS::AutoreleasePool::alloc()->init();int first=atoi(argv[3]),count=atoi(argv[4]),step=argc>8?atoi(argv[8]):1;
    Engine engine(atoi(argv[1]),atoi(argv[2]),atoi(argv[5]),atoi(argv[6]),atoi(argv[7]));
    auto start=Clock::now();
    for(int i=0;i<count;i++){
        int j=first+i*step;
        engine.draw(j,i==0||step!=1);
        if(argc<10)check(fwrite(engine.pixels->contents(),engine.mode==3?8:4,engine.W*engine.H,stdout)==size_t(engine.W*engine.H),"stream failed");
        if(i==0||(i+1)%15==0||i==count-1){
            double seconds=std::chrono::duration<double>(Clock::now()-start).count();
            fprintf(stderr,"frame=%d done=%d/%d wall=%.3fs avg_ms=%.2f gpu_ms=%.2f eta=%.1fs",j,i+1,count,seconds,1000*seconds/(i+1),1000*engine.gpu/(i+1),seconds*(count-i-1)/(i+1));
            metrics(engine.d);
            if(heat()>=2||availBytes()<512ull*1024*1024)std::this_thread::sleep_for(std::chrono::seconds(2));
        }
    }
    pool->release();
}
