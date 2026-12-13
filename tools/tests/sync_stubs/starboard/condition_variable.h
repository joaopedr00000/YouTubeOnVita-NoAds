#pragma once
#include <cstdint>
struct SbConditionVariable { uint32_t word; };
enum SbConditionVariableResult { kSbConditionVariableFailed,kSbConditionVariableSignaled,kSbConditionVariableTimedOut };
