// BloodLib - memory-related declarations used by daemon/framework sources.
#pragma once
#include "MemoryManager.h"

namespace blood {

u32 Memory_PageSize();
u32 Memory_ProcessorCount();
u32 Memory_AllocationGranularity();

} // namespace blood
