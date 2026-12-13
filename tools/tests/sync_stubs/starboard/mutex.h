#pragma once
#include <cstdint>
struct SbMutex { uint32_t word; };
enum SbMutexResult { kSbMutexDestroyed,kSbMutexAcquired,kSbMutexBusy };
