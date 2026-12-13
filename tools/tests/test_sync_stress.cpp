// Host model of Vita wait primitives. Tests actual port_sync.cpp, not ARM/TLB.
#include <cassert>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <thread>
#include <vector>
#include <map>
#include <memory>
#include <cstdio>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/error.h>
struct Sema {std::mutex m;std::condition_variable cv;int value=0;};
static std::mutex registry;
static std::map<int,std::shared_ptr<Sema>> semas;
static std::atomic<int> ids{1},tids{1};
static thread_local int tid=tids++;
static std::shared_ptr<Sema> get(int id){std::lock_guard<std::mutex> l(registry);return semas.at(id);}
int sceKernelCreateLwMutex(SceKernelLwMutexWork*,const char*,int,int,void*){return 0;}
int sceKernelLockLwMutex(SceKernelLwMutexWork* w,int,void*){w->m.lock();return 0;}
int sceKernelUnlockLwMutex(SceKernelLwMutexWork* w,int){w->m.unlock();return 0;}
int sceKernelGetThreadInfo(SceUID,SceKernelThreadInfo*){return 0;}
SceUID sceKernelGetThreadId(){return tid;}
SceUID sceKernelCreateSema(const char*,int,int initial,int,void*){std::lock_guard<std::mutex> l(registry);int id=ids++;auto s=std::make_shared<Sema>();s->value=initial;semas[id]=s;return id;}
int sceKernelDeleteSema(SceUID id){std::lock_guard<std::mutex> l(registry);semas.erase(id);return 0;}
int sceKernelWaitSema(SceUID id,int,SceUInt* timeout){auto s=get(id);std::unique_lock<std::mutex> l(s->m);if(timeout){if(!s->cv.wait_for(l,std::chrono::microseconds(*timeout),[&]{return s->value>0;}))return SCE_KERNEL_ERROR_WAIT_TIMEOUT;}else s->cv.wait(l,[&]{return s->value>0;});--s->value;return 0;}
int sceKernelSignalSema(SceUID id,int){auto s=get(id);std::lock_guard<std::mutex> l(s->m);if(s->value)return -1;++s->value;s->cv.notify_one();return 0;}
int sceKernelPollSema(SceUID id,int){auto s=get(id);std::lock_guard<std::mutex> l(s->m);if(!s->value)return -1;--s->value;return 0;}
int sceKernelDelayThread(unsigned us){std::this_thread::sleep_for(std::chrono::microseconds(us));return 0;}
uint64_t sceKernelGetSystemTimeWide(){return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();}
extern "C" void SbLogRaw(const char*){}
#include "../../experiments/cobalt/vita/port_sync.cpp"
int main(){
  SbMutex m{};SbConditionVariable c{};assert(SbMutexCreate(&m));assert(SbConditionVariableCreate(&c,&m));
  int count=0;std::vector<std::thread> threads;
  for(int t=0;t<8;++t)threads.emplace_back([&]{for(int i=0;i<20000;++i){assert(SbMutexAcquire(&m)==kSbMutexAcquired);++count;assert(SbMutexRelease(&m));}});
  for(auto& t:threads)t.join();assert(count==160000);
  // Inject an unexpected semaphore signal, then verify the stack waiter was removed.
  assert(parking_lot());int sema=thread_sema();assert(sema>=0);assert(sceKernelSignalSema(sema,1)==0);
  volatile uint32_t word=5;assert(futex_wait(&word,5,1000));
  auto& b=bucket_for(&word);assert(b.head==nullptr);futex_wake(&word,1);
  assert(SbMutexAcquire(&m)==kSbMutexAcquired);
  assert(SbConditionVariableWaitTimed(&c,&m,2000)==kSbConditionVariableTimedOut);
  assert(SbMutexRelease(&m));
  bool go=false;std::atomic<bool> ready{false};
  std::thread worker([&]{SbMutexAcquire(&m);ready=true;while(!go)SbConditionVariableWait(&c,&m);SbMutexRelease(&m);});
  while(!ready)std::this_thread::yield();
  SbMutexAcquire(&m);go=true;SbConditionVariableSignal(&c);SbMutexRelease(&m);worker.join();
  std::puts("PASS: 160000 mutex operations, timeout, condition signal, unexpected-semaphore cleanup");
}
