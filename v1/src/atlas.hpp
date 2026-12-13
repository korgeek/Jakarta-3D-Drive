#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
// Grayscale Core Text coverage. Each row has the same aspect ratio, 8:1.
MTL::Texture *makeAtlas(MTL::Device*d,int width){
    const char* line[]={"B  63  JKT","B 1978 SD","transjakarta","1    KOTA","Semanggi","Senayan","Sudirman","Blok M","N U S A N T A R A","J A K A R T A","G A L E R I","S E T I A B U D I","MRT   Setiabudi","S U D I R M A N","J A K A R T A     /     1 8 : 0 7","A R U N A"};
    int h=width/8;
    vector<unsigned char> data(width*h*16);
    auto cs=CGColorSpaceCreateDeviceGray();
    for(int i=0;i<16;i++){
        auto gc=CGBitmapContextCreate(data.data()+i*width*h,width,h,8,width,cs,kCGImageAlphaNone);
        auto name=i==13?CFSTR("AvenirNext-Medium"):CFSTR("HelveticaNeue-Bold");
        auto font=CTFontCreateWithName(name,128,nullptr);
        auto txt=CFStringCreateWithCString(nullptr,line[i],kCFStringEncodingUTF8);
        const void* keys[]={kCTFontAttributeName,kCTForegroundColorFromContextAttributeName};
        const void* vals[]={font,kCFBooleanTrue};
        auto attr=CFDictionaryCreate(nullptr,keys,vals,2,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
        auto a=CFAttributedStringCreate(nullptr,txt,attr);
        auto l=CTLineCreateWithAttributedString(a);
        auto r=CTLineGetBoundsWithOptions(l,kCTLineBoundsUseGlyphPathBounds);
        float scale=min(width*.955f/float(r.size.width),h*.82f/float(r.size.height));
        CGContextTranslateCTM(gc,width*.5f,h*.5f);CGContextScaleCTM(gc,scale,scale);
        CGContextSetTextPosition(gc,-CGRectGetMidX(r),-CGRectGetMidY(r));CGContextSetGrayFillColor(gc,1,1);
        CTLineDraw(l,gc);
        CFRelease(l);CFRelease(a);CFRelease(attr);CFRelease(txt);CFRelease(font);CGContextRelease(gc);
    }
    CGColorSpaceRelease(cs);
    auto desc=MTL::TextureDescriptor::texture2DDescriptor(MTL::PixelFormatR8Unorm,width,16*h,true);
    desc->setStorageMode(MTL::StorageModeShared);desc->setUsage(MTL::TextureUsageShaderRead);auto tex=d->newTexture(desc);
    tex->replaceRegion(MTL::Region(0,0,width,16*h),0,data.data(),width);return tex;
}
