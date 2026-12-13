#pragma once
#define NS_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION
#define MTLFX_PRIVATE_IMPLEMENTATION
#include <Metal/Metal.hpp>
#include <MetalFX/MetalFX.hpp>
#include <cstdio>
#include <cstdlib>
#include <chrono>
#include <thread>
#include <sys/sysctl.h>
#include <sys/resource.h>
#include <mach/mach.h>
#include <os/proc.h>
using Clock=std::chrono::steady_clock;
static NS::String* str(const char* s){ return NS::String::string(s,NS::UTF8StringEncoding); }
static void check(bool ok, const char* msg,NS::Error* error=nullptr){
    if(!ok){fprintf(stderr,"%s %s\n",msg,error?error->localizedDescription()->utf8String():"");exit(2);}
}
static MTL::Library* compileMSL(MTL::Device*d,const char* src){
    NS::Error* err=nullptr;
    auto lib=d->newLibrary(str(src),nullptr,&err);
    check(lib,"Metal compile failed",err);return lib;
}
static int heat(){
    auto p=((id(*)(id,SEL))objc_msgSend)((id)objc_getClass("NSProcessInfo"),sel_registerName("processInfo"));
    return ((long(*)(id,SEL))objc_msgSend)(p,sel_registerName("thermalState"));
}
static uint64_t availBytes(){vm_statistics64_data_t s={};mach_msg_type_number_t n=HOST_VM_INFO64_COUNT;host_statistics64(mach_host_self(),HOST_VM_INFO64,(host_info64_t)&s,&n);return uint64_t(s.free_count+s.inactive_count)*vm_page_size;}
static void metrics(MTL::Device*d){
    xsw_usage s={}; size_t n=sizeof(s); int status=sysctlbyname("vm.swapusage",&s,&n,0,0);
    mach_task_basic_info_data_t task={};mach_msg_type_number_t count=MACH_TASK_BASIC_INFO_COUNT;
    task_info(mach_task_self(),MACH_TASK_BASIC_INFO,(task_info_t)&task,&count);
    fprintf(stderr," Metal=%.1fMiB RSS=%.1fMiB free+inactive=%.1fMiB swap=%.1fMiB thermal=%d\n",
        d->currentAllocatedSize()/1048576.,task.resident_size/1048576.,availBytes()/1048576.,
        status?-1.:s.xsu_used/1048576.,heat());
}
