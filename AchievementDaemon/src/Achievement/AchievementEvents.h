// Concrete achievement event classes. Names and object sizes follow rtti_classes.txt and the
// allocation switch in ParseAchievementEvent_CreateFromPacket (sub_127F0).
#pragma once

#include "AchievementEvent.h"

namespace achievement {

#define ACHIEVEMENT_DECLARE_EVENT(ClassName, EventIdValue, ObjectSizeValue)                    \
    struct ClassName : AchievementEvent {                                                     \
        ClassName() : AchievementEvent(EventIdValue) {                                        \
            std::memset(payload_, 0, sizeof(payload_));                                        \
        }                                                                                     \
        static constexpr u16 kEventId = EventIdValue;                                          \
        static constexpr size_t kObjectSize = ObjectSizeValue;                                 \
        void Process(AchievementEventManager* manager, Pc* pc) override {                      \
            ProcessAchievementEvent_Dispatch(this, manager, pc);                              \
        }                                                                                     \
    private:                                                                                  \
        alignas(8) u8 payload_[ObjectSizeValue - sizeof(AchievementEvent)];                    \
    }

ACHIEVEMENT_DECLARE_EVENT(AchievementKillBossNpcEvent, 1001, 0xF0);
ACHIEVEMENT_DECLARE_EVENT(AchievementKillNpcEvent, 1002, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementKillPcEvent, 1003, 0x90);
ACHIEVEMENT_DECLARE_EVENT(AchievementEquipItemEvent, 1004, 0x188);
ACHIEVEMENT_DECLARE_EVENT(AchievementUseGroceryEvent, 1005, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementExpandInventoryEvent, 1006, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementQuestAcquireEvent, 1007, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementQuestProgressEvent, 1008, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementQuestCompleteEvent, 1009, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementQuestDisposeEvent, 1010, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementUseSkillToNpcEvent, 1011, 0x90);
ACHIEVEMENT_DECLARE_EVENT(AchievementDefendNpcSkillEvent, 1012, 0xD0);
ACHIEVEMENT_DECLARE_EVENT(AchievementIncrementRegisterFromClientEvent, 1013, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementCompleteRequestFromClientEvent, 1014, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementPcLevelUpEvent, 1015, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementPcExhaustionEvent, 1016, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementPcDeadEvent, 1017, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementExchangeFactionScoreEvent, 1019, 0x88);
ACHIEVEMENT_DECLARE_EVENT(AchievementDetachPostAttachmentEvent, 1020, 0xF8);
ACHIEVEMENT_DECLARE_EVENT(AchievementTeleportEvent, 1021, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementManipulateEnv2Event, 1022, 0x78);
ACHIEVEMENT_DECLARE_EVENT(AchievementDuelResultEvent, 1023, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementHelpRestorationEvent, 1024, 0x78);
ACHIEVEMENT_DECLARE_EVENT(AchievementHelpResurrectEvent, 1025, 0x78);
ACHIEVEMENT_DECLARE_EVENT(AchievementGetContributionScoreEvent, 1026, 0x78);
ACHIEVEMENT_DECLARE_EVENT(AchievementGiveFactionScoreToRefinerEvent, 1027, 0x78);
ACHIEVEMENT_DECLARE_EVENT(AchievementPartyBattleResultEvent, 1028, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementDuelBotChallengeAttractionResultEvent, 1029, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementGetFieldPlayPointEvent, 1030, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementSkillTraningSubjectCompleteEvent, 1031, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementGrowthItemEvent, 1100, 0x98);
ACHIEVEMENT_DECLARE_EVENT(AchievementAwakeningItemEvent, 1101, 0x98);
ACHIEVEMENT_DECLARE_EVENT(AchievementAttachEquipGemPieceEvent, 1102, 0x80);
ACHIEVEMENT_DECLARE_EVENT(AchievementDecomposeItemEvent, 1103, 0xD8);
ACHIEVEMENT_DECLARE_EVENT(AchievementAttachGemToWeaponEvent, 1104, 0x78);
ACHIEVEMENT_DECLARE_EVENT(AchievementTransformItemEvent, 1105, 0xE0);
ACHIEVEMENT_DECLARE_EVENT(AchievementZeroDurabilityEvent, 1106, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementRepairItemEvent, 1107, 0x78);
ACHIEVEMENT_DECLARE_EVENT(AchievementCompleteTakeRewardEvent, 1108, 0x80);
ACHIEVEMENT_DECLARE_EVENT(AchievementPcLoginEvent, 1801, 0x98);
ACHIEVEMENT_DECLARE_EVENT(AchievementPcLogoutEvent, 1802, 0x80);
ACHIEVEMENT_DECLARE_EVENT(AchievementClusterConnectedEvent, 1803, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementClusterDisconnectedEvent, 1804, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementDaemonStartEvent, 1805, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementDaemonStopEvent, 1806, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementPcIsLoginedEvent, 1807, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementDebugCommandAddRegisterEvent, 1901, 0x78);
ACHIEVEMENT_DECLARE_EVENT(AchievementDebugCommandSetRegisterEvent, 1902, 0x78);
ACHIEVEMENT_DECLARE_EVENT(AchievementDebugCommandDeleteAchievementEvent, 1903, 0x70);
ACHIEVEMENT_DECLARE_EVENT(AchievementDebugCommandDeleteAllEvent, 1904, 0x70);

#undef ACHIEVEMENT_DECLARE_EVENT

} // namespace achievement
