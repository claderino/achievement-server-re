// Achievement event handlers (original: ProcessAchievementEvent.cpp and
// ProcessAchievementItemEvent.cpp).
#pragma once

#include "AchievementEvent.h"

namespace achievement {

struct Pc;
void ProcessAchievementEvent_Dispatch(AchievementEvent* event,
                                      AchievementEventManager* manager,
                                      Pc* pc);
void ProcessAchievementItemEvent_Dispatch(AchievementEvent* event, Pc* pc);

} // namespace achievement
