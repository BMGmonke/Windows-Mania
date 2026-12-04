// Diagnostic executable only: guard engine STL allocations at their end.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <new>
static struct Block{void*base,*ptr;size_t bytes,total;void*caller[4];}blocks[8192];
static bool enabled(){static int mode=-1;if(mode<0){char flag[8];mode=GetEnvironmentVariableA("DESKTOP_MANIA_HEAP_CHECKS",flag,8)>0;}return mode!=0;}
static void writeLine(const char*s){HANDLE f=CreateFileA("engine-guard.log",FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);if(f!=INVALID_HANDLE_VALUE){DWORD count;WriteFile(f,s,(DWORD)strlen(s),&count,nullptr);CloseHandle(f);}}
static LONG CALLBACK fault(EXCEPTION_POINTERS*p){if(p->ExceptionRecord->ExceptionCode!=EXCEPTION_ACCESS_VIOLATION)return EXCEPTION_CONTINUE_SEARCH;uintptr_t address=p->ExceptionRecord->ExceptionInformation[1];char text[600];for(auto&b:blocks)if(b.base&&address>=(uintptr_t)b.base&&address<(uintptr_t)b.base+b.total){HMODULE module=nullptr;GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,(LPCSTR)p->ExceptionRecord->ExceptionAddress,&module);snprintf(text,sizeof(text),"ENGINE GUARD bytes=%llu offset=%lld RIP=%p module=%p callers=%p,%p,%p,%p\n",(unsigned long long)b.bytes,(long long)(address-(uintptr_t)b.ptr),p->ExceptionRecord->ExceptionAddress,module,b.caller[0],b.caller[1],b.caller[2],b.caller[3]);writeLine(text);}return EXCEPTION_CONTINUE_SEARCH;}
static void*allocate(size_t bytes){if(!bytes)bytes=1;if(enabled()){static bool handler=false;if(!handler){handler=true;AddVectoredExceptionHandler(1,fault);}size_t rounded=(bytes+15)&~size_t(15),usable=(rounded+4095)&~size_t(4095);if(usable>=bytes&&usable<=SIZE_MAX-4096){void*base=VirtualAlloc(nullptr,usable+4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);if(base){DWORD old;VirtualProtect((char*)base+usable,4096,PAGE_NOACCESS,&old);for(auto&b:blocks)if(!b.base){b.base=base;b.ptr=(char*)base+usable-rounded;b.bytes=bytes;b.total=usable+4096;CaptureStackBackTrace(2,4,b.caller,nullptr);return b.ptr;}VirtualFree(base,0,MEM_RELEASE);}}}void*p=std::malloc(bytes);if(!p)throw std::bad_alloc();return p;}
static void release(void*p)noexcept{if(!p)return;if(enabled())for(auto&b:blocks)if(b.base&&b.ptr==p){VirtualFree(b.base,0,MEM_RELEASE);b={};return;}std::free(p);}
void*operator new(size_t n){return allocate(n);}void*operator new[](size_t n){return allocate(n);}
void operator delete(void*p)noexcept{release(p);}void operator delete[](void*p)noexcept{release(p);}
void operator delete(void*p,size_t)noexcept{release(p);}void operator delete[](void*p,size_t)noexcept{release(p);}
