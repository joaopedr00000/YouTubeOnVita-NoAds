#pragma once
#include <cstdint>
#include <mutex>
using SceUID=int;
using SceUInt=unsigned;
struct SceKernelLwMutexWork { std::mutex m; };
struct SceKernelThreadInfo { unsigned size; };
int sceKernelCreateLwMutex(SceKernelLwMutexWork*,const char*,int,int,void*);
int sceKernelLockLwMutex(SceKernelLwMutexWork*,int,void*);
int sceKernelUnlockLwMutex(SceKernelLwMutexWork*,int);
int sceKernelGetThreadInfo(SceUID,SceKernelThreadInfo*);
SceUID sceKernelGetThreadId();
SceUID sceKernelCreateSema(const char*,int,int,int,void*);
int sceKernelDeleteSema(SceUID);
int sceKernelWaitSema(SceUID,int,SceUInt*);
int sceKernelSignalSema(SceUID,int);
int sceKernelPollSema(SceUID,int);
int sceKernelDelayThread(unsigned);
uint64_t sceKernelGetSystemTimeWide();
