#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
// Grayscale Core Text coverage. Each row has the same aspect ratio, 8:1.
MTL::Texture *makeAtlas(MTL::Device*d,int width){
    const char* line[]={"KORGEEK","KORGEEK","transjakarta","1    KOTA","Kota","Cikini","Stasiun KA Bandara","Tosari","UOB","ICBC","GRAND INDONESIA","BCA","MRT   Dukuh Atas BNI","S U D I R M A N","PLAZA INDONESIA","GRAND HYATT","HOTEL INDONESIA","MANDARIN ORIENTAL","Deutsche Bank","PULLMAN","THAMRIN NINE","WISMA NUSANTARA","KORGEEK","KORGEEK","KORGEEK","KORGEEK","KORGEEK","KORGEEK","KORGEEK","KORGEEK","Bluebird","TAKSI","Grab","gojek","Bundaran HI","BLOK M","MENTENG","Tanah Abang","Thamrin","Pusat Kota","SANY","LIFE CENTRE","KORGEEK","1   BLOK M","KORGEEK","KORGEEK","KORGEEK","KORGEEK"};
    int h=width/8;
    vector<unsigned char> data(width*h*48);
    auto cs=CGColorSpaceCreateDeviceGray();
    for(int i=0;i<48;i++){
        auto gc=CGBitmapContextCreate(data.data()+i*width*h,width,h,8,width,cs,kCGImageAlphaNone);
        auto name=i==13?CFSTR("AvenirNext-Medium"):CFSTR("HelveticaNeue-Bold");
        auto font=CTFontCreateWithName(name,128,nullptr);
        bool plate=i==0||i==1||(i>=22&&i<=29)||i==42||i>=44;
        const char* word=line[i];
        auto txt=CFStringCreateWithCString(nullptr,word,kCFStringEncodingUTF8);
        const void* keys[]={kCTFontAttributeName,kCTForegroundColorFromContextAttributeName};
        const void* vals[]={font,kCFBooleanTrue};
        auto attr=CFDictionaryCreate(nullptr,keys,vals,2,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
        auto a=CFAttributedStringCreate(nullptr,txt,attr);
        auto l=CTLineCreateWithAttributedString(a);
        auto r=CTLineGetBoundsWithOptions(l,kCTLineBoundsUseGlyphPathBounds);
        float scale=min(width*.955f/float(r.size.width),h*.82f/float(r.size.height));
        CGContextTranslateCTM(gc,width*.5f,h*.5f);
        // Leave margins around each plate. The shader samples 64% of a row.
        if(plate) CGContextScaleCTM(gc,width*.51f/r.size.width,
                                  h*.57f/r.size.height);
        else CGContextScaleCTM(gc,scale,scale);
        CGContextSetTextPosition(gc,-CGRectGetMidX(r),-CGRectGetMidY(r));CGContextSetGrayFillColor(gc,1,1);
        CTLineDraw(l,gc);
        CFRelease(l);CFRelease(a);CFRelease(attr);CFRelease(txt);CFRelease(font);CGContextRelease(gc);
    }
    CGColorSpaceRelease(cs);
    auto desc=MTL::TextureDescriptor::texture2DDescriptor(MTL::PixelFormatR8Unorm,width,48*h,true);
    desc->setStorageMode(MTL::StorageModeShared);desc->setUsage(MTL::TextureUsageShaderRead);auto tex=d->newTexture(desc);
    tex->replaceRegion(MTL::Region(0,0,width,48*h),0,data.data(),width);return tex;
}
