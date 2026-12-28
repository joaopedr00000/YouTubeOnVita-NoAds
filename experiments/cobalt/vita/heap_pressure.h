#pragma once

#include <malloc.h>
#include <stdint.h>

extern "C" unsigned int _newlib_heap_size_user __attribute__((weak));

namespace ytv {
constexpr unsigned kMiB = 1024 * 1024;

inline unsigned heap_free_bytes() {
  const unsigned total = &_newlib_heap_size_user ? _newlib_heap_size_user : 64 * kMiB;
  const unsigned used = mallinfo().uordblks;
  return total > used ? total - used : 0;
}

// Only the lifecycle owner samples this. Leave room for transient network
// buffers and for V8 to complete a collection before newlib starts failing.
struct MemoryPressure {
  uint64_t next_sample = 0;
  uint64_t next_event = 0;
  bool active = false;

  bool should_notify(uint64_t now, unsigned heap_free, unsigned user_free,
                     bool lite) {
    const unsigned reserve = (lite ? 16 : 32) * kMiB;
    if (heap_free >= reserve + 8 * kMiB && user_free >= 32 * kMiB)
      active = false;
    if (heap_free >= reserve && user_free >= 24 * kMiB) return false;
    if (now < next_event) return false;
    // One event per pressure episode. Retry only if memory remains critical.
    if (active && heap_free >= reserve / 2 && user_free >= 12 * kMiB)
      return false;
    active = true;
    next_event = now + 30000000ULL;
    return true;
  }
};
}  // namespace ytv
