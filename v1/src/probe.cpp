#include "metal.hpp"
int main(){
    auto pool=NS::AutoreleasePool::alloc()->init();auto d=MTL::CreateSystemDefaultDevice();
    check(d,"No Metal device");
    printf("Device %s unified=%d workingSet=%llu B, %0.2f GiB maxBuffer=%lu B\n",d->name()->utf8String(),d->hasUnifiedMemory(),d->recommendedMaxWorkingSetSize(),d->recommendedMaxWorkingSetSize()/1073741824.,d->maxBufferLength());
    printf("Raytracing=%d raytracingFromRender=%d MetalFX spatial=%d temporal=%d MSAA4=%d\n",d->supportsRaytracing(),d->supportsRaytracingFromRender(),MTLFX::SpatialScalerDescriptor::supportsDevice(d),MTLFX::TemporalScalerDescriptor::supportsDevice(d),d->supportsTextureSampleCount(4));
    for(int i:{1001,1002,1003,1004,1005,1006,1007,1008,1009,1010,1011,2002,3001,3002,3003,5001,5002})
        if(d->supportsFamily(MTL::GPUFamily(i)))printf("GPU family %d\n",i);
    auto q=d->newCommandQueue();auto b=d->newBuffer(256,MTL::ResourceStorageModeShared);
    auto lib=compileMSL(d,"#include <metal_stdlib>\nusing namespace metal;kernel void smoke(device int *a[[buffer(0)]], uint i[[thread_position_in_grid]]) {a[i]=i*i;}");
    NS::Error* e=nullptr;auto p=d->newComputePipelineState(lib->newFunction(str("smoke")),&e);check(p,"Cannot build smoke",e);
    auto cb=q->commandBuffer();auto enc=cb->computeCommandEncoder();enc->setComputePipelineState(p);enc->setBuffer(b,0,0);enc->dispatchThreads({64,1,1},{32,1,1});enc->endEncoding();
    cb->commit();cb->waitUntilCompleted();check(!cb->error()&&((int*)b->contents())[63]==3969,"smoke failed",cb->error());printf("Runtime Metal shader compile + compute passed\n");fflush(stdout);metrics(d);pool->release();
}
