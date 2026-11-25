| id | EVENT_* name | achievement class | vtable | sizeof | creator RVA | slot-4 handler RVA | #fields | wire bytes |
|---:|---|---|---|---:|---|---|---:|---:|
| 1001 | EVENT_KILLBOSSNPC | AchievementKillBossNpcEvent | 8B538 | 0xf0 | sub_127F0 | sub_18640 | 25 | 95 |
| 1002 | EVENT_KILLNPC | AchievementKillNpcEvent | 8B568 | 0x70 | sub_127F0 | sub_18900 | 1 | 8 |
| 1003 | EVENT_KILLPC | AchievementKillPcEvent | 8B598 | 0x90 | sub_127F0 | ProcessAchievementEvent_CheckMatchingRule | 10 | 27 |
| 1004 | EVENT_EQUIPITEM | AchievementEquipItemEvent | 8B5C8 | 0x188 | sub_127F0 | sub_18B70 | 36 | 288 |
| 1005 | EVENT_USEGROCERY | AchievementUseGroceryEvent | 8B5F8 | 0x70 | sub_127F0 | sub_19040 | 1 | 8 |
| 1006 | EVENT_EXPANDINVENTORY | AchievementExpandInventoryEvent | 8B628 | 0x70 | sub_127F0 | sub_192F0 | 3 | 3 |
| 1007 | EVENT_QUESTACQUIRE | AchievementQuestAcquireEvent | 8B658 | 0x70 | sub_127F0 | sub_18610 | 1 | 2 |
| 1008 | EVENT_QUESTPROGRESS | AchievementQuestProgressEvent | 8B688 | 0x70 | sub_127F0 | sub_18610 | 2 | 4 |
| 1009 | EVENT_QUESTCOMPLETE | AchievementQuestCompleteEvent | 8B6B8 | 0x70 | sub_127F0 | sub_19310 | 1 | 2 |
| 1010 | EVENT_QUESTDISPOSE | AchievementQuestDisposeEvent | 8B6E8 | 0x70 | sub_127F0 | sub_18610 | 1 | 2 |
| 1011 | EVENT_USESKILLTONPC | AchievementUseSkillToNpcEvent | 8B718 | 0x90 | sub_127F0 | sub_19540 | 6 | 34 |
| 1012 | EVENT_DEFENDNPCSKILL | AchievementDefendNpcSkillEvent | 8B748 | 0xd0 | sub_127F0 | sub_197F0 | 13 | 97 |
| 1013 | EVENT_INCREMENTREGISTERFROMCLIENT | AchievementIncrementRegisterFromClientEvent | 8B778 | ? | sub_0C6C0 | sub_19B90 | 2 | 4 |
| 1014 | EVENT_COMPLETEREQUESTFROMCLIENT | AchievementCompleteRequestFromClientEvent | 8B7A8 | ? | sub_0C6C0 | sub_19C70 | 2 | 4 |
| 1015 | EVENT_PCLEVELUP | AchievementPcLevelUpEvent | 8B7D8 | 0x70 | sub_127F0 | sub_19EB0 | 4 | 6 |
| 1016 | EVENT_PCEXHAUSTION | AchievementPcExhaustionEvent | 8B808 | 0x70 | sub_127F0 | sub_19DC0 | 1 | 1 |
| 1017 | EVENT_PCDEAD | AchievementPcDeadEvent | 8B838 | 0x70 | sub_127F0 | sub_19E20 | 2 | 2 |
| 1019 | EVENT_EXCHANGEFACTIONSCORE | AchievementExchangeFactionScoreEvent | 8B868 | 0x88 | sub_127F0 | sub_1A010 | 6 | 28 |
| 1020 | EVENT_DETACHPOSTATTACHMENT | AchievementDetachPostAttachmentEvent | 8B898 | 0xf8 | sub_127F0 | sub_1A120 | 23 | 137 |
| 1021 | EVENT_TELEPORT | AchievementTeleportEvent | 8B8C8 | 0x70 | sub_127F0 | sub_1A0A0 | 1 | 8 |
| 1022 | EVENT_MANIPULATEENV2 | AchievementManipulateEnv2Event | 8B8F8 | 0x78 | sub_127F0 | sub_19ED0 | 2 | 9 |
| 1023 | EVENT_DUELRESULT | AchievementDuelResultEvent | 8B928 | 0x70 | sub_127F0 | sub_1A640 | 4 | 4 |
| 1024 | EVENT_HELPRESTORATION | AchievementHelpRestorationEvent | 8B958 | 0x78 | sub_127F0 | sub_1A6E0 | 2 | 12 |
| 1025 | EVENT_HELPRESURRECT | AchievementHelpResurrectEvent | 8B988 | 0x78 | sub_127F0 | sub_1A780 | 2 | 12 |
| 1026 | EVENT_GETCONTRIBUTIONSCORE | AchievementGetContributionScoreEvent | 8B9B8 | 0x78 | sub_127F0 | sub_1A820 | 2 | 16 |
| 1027 | EVENT_GIVEFACTIONSCORETOREFINER | AchievementGiveFactionScoreToRefinerEvent | 8B9E8 | 0x78 | sub_127F0 | sub_1AB20 | 2 | 16 |
| 1028 | EVENT_PARTYBATTLERESULT | AchievementPartyBattleResultEvent | 8BA18 | 0x70 | sub_127F0 | sub_1AA40 | 2 | 2 |
| 1029 | EVENT_DUELBOTCHALLENGEATTRACTIONRESULT | AchievementDuelBotChallengeAttractionResultEvent | 8BA48 | 0x70 | sub_127F0 | sub_1AC50 | 1 | 4 |
| 1030 | EVENT_GETFIELDPLAYPOINT | AchievementGetFieldPlayPointEvent | 8BA78 | 0x70 | sub_127F0 | sub_1ACC0 | 1 | 4 |
| 1031 | EVENT_SKILLTRANINGSUBJECTCOMPLETE | AchievementSkillTraningSubjectCompleteEvent | 8BAA8 | 0x70 | sub_127F0 | sub_1AD30 | 1 | 4 |
| 1100 | EVENT_GROWTHITEM | AchievementGrowthItemEvent | 8BAD8 | 0x98 | sub_127F0 | sub_1AE50 | 6 | 44 |
| 1101 | EVENT_AWAKENINGITEM | AchievementAwakeningItemEvent | 8BB08 | 0x98 | sub_127F0 | sub_1B030 | 6 | 41 |
| 1102 | EVENT_ATTACHEQUIPGEMPIECE | AchievementAttachEquipGemPieceEvent | 8BB38 | 0x80 | sub_127F0 | sub_1B1B0 | 5 | 21 |
| 1103 | EVENT_DECOMPOSEITEM | AchievementDecomposeItemEvent | 8BB68 | 0xd8 | sub_127F0 | sub_1B340 | 21 | 108 |
| 1104 | EVENT_ATTACHGEMTOWEAPON | AchievementAttachGemToWeaponEvent | 8BB98 | 0x78 | sub_127F0 | sub_1B6D0 | 2 | 16 |
| 1105 | EVENT_TRANSFORMITEM | AchievementTransformItemEvent | 8BBC8 | 0xe0 | sub_127F0 | sub_1B940 | 22 | 109 |
| 1106 | EVENT_ZERODURABILITY | AchievementZeroDurabilityEvent | 8BBF8 | 0x70 | sub_127F0 | sub_1BD00 | 1 | 8 |
| 1107 | EVENT_REPAIRITEM | AchievementRepairItemEvent | 8BC28 | 0x78 | sub_127F0 | sub_1BDF0 | 3 | 12 |
| 1108 | EVENT_COMPLETETAKEREWARD | AchievementCompleteTakeRewardEvent | 8BC58 | 0x80 | sub_127F0 | sub_182E0 | 5 | 18 |
| 1801 | EVENT_PCLOGIN | AchievementPcLoginEvent | 8BC88 | 0x98 | sub_127F0, sub_15500 | sub_183E0 | 15 | 26 |
| 1802 | EVENT_PCLOGOUT | AchievementPcLogoutEvent | 8BCB8 | 0x80 | sub_127F0, sub_155A0 | sub_185C0 | 2 | 4 |
| 1803 | EVENT_CLUSTERCONNECTED | AchievementClusterConnectedEvent | 8BCE8 | ? | sub_0C160 | sub_18610 | 1 | 2 |
| 1804 | EVENT_CLUSTERDISCONNECTED | AchievementClusterDisconnectedEvent | 8BD18 | ? | sub_086F0, sub_088D0 | sub_18620 | 2 | 4 |
| 1805 | EVENT_DAEMONSTART | AchievementDaemonStartEvent | 8BD48 | ? | AchievementDaemon_Initialize | sub_18610 | 1 | 2 |
| 1806 | EVENT_DAEMONSTOP | AchievementDaemonStopEvent | 8BD78 | ? | sub_026B0 | sub_18610 | 1 | 2 |
| 1807 | EVENT_PCISLOGINED | AchievementPcIsLoginedEvent | 8BDA8 | ? | sub_0D650 | sub_18610 | 1 | 2 |
| 1901 | EVENT_DEBUGCOMMANDADDREGISTER | AchievementDebugCommandAddRegisterEvent | 8BDD8 | 0x78 | sub_127F0 | sub_1A580 | 2 | 10 |
| 1902 | EVENT_DEBUGCOMMANDSETREGISTER | AchievementDebugCommandSetRegisterEvent | 8BE08 | 0x78 | sub_127F0 | sub_1A5D0 | 2 | 10 |
| 1903 | EVENT_DEBUGCOMMANDDELETEACHIEVEMENT | AchievementDebugCommandDeleteAchievementEvent | 8BE38 | 0x70 | sub_127F0 | sub_1A620 | 1 | 2 |
| 1904 | EVENT_DEBUGCOMMANDDELETEALL | AchievementDebugCommandDeleteAllEvent | 8BE68 | 0x70 | sub_127F0 | sub_1A630 | 1 | 2 |

## Field tables

### id 1001 - EVENT_KILLBOSSNPC (25 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | npc | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 12 |
| 1 | pc_first_attacker_dbid | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x00 | 0 |
| 2 | pc_last_attacker_dbid | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x01 | 0 |
| 3 | level | u8  | 1 | 0x18 | 0x080 (+0x000 for length) | 0x02 | 0 |
| 4 | party_type | u8  | 1 | 0x19 | 0x081 (+0x000 for length) | 0x03 | 0 |
| 5 | party_member_count | u8  | 1 | 0x1a | 0x082 (+0x000 for length) | 0x04 | 0 |
| 6 | pc1_pcdbid | u64 | 8 | 0x1b | 0x088 (+0x000 for length) | 0x05 | 0 |
| 7 | pc1_level | u8  | 1 | 0x23 | 0x090 (+0x000 for length) | 0x06 | 0 |
| 8 | pc1_job | u8  | 1 | 0x24 | 0x091 (+0x000 for length) | 0x07 | 0 |
| 9 | pc2_pcdbid | u64 | 8 | 0x25 | 0x098 (+0x000 for length) | 0x08 | 0 |
| 10 | pc2_level | u8  | 1 | 0x2d | 0x0a0 (+0x000 for length) | 0x09 | 0 |
| 11 | pc2_job | u8  | 1 | 0x2e | 0x0a1 (+0x000 for length) | 0x0a | 0 |
| 12 | pc3_pcdbid | u64 | 8 | 0x2f | 0x0a8 (+0x000 for length) | 0x0b | 0 |
| 13 | pc3_level | u8  | 1 | 0x37 | 0x0b0 (+0x000 for length) | 0x0c | 0 |
| 14 | pc3_job | u8  | 1 | 0x38 | 0x0b1 (+0x000 for length) | 0x0d | 0 |
| 15 | pc4_pcdbid | u64 | 8 | 0x39 | 0x0b8 (+0x000 for length) | 0x0e | 0 |
| 16 | pc4_level | u8  | 1 | 0x41 | 0x0c0 (+0x000 for length) | 0x0f | 0 |
| 17 | pc4_job | u8  | 1 | 0x42 | 0x0c1 (+0x000 for length) | 0x10 | 0 |
| 18 | pc5_pcdbid | u64 | 8 | 0x43 | 0x0c8 (+0x000 for length) | 0x11 | 0 |
| 19 | pc5_level | u8  | 1 | 0x4b | 0x0d0 (+0x000 for length) | 0x12 | 0 |
| 20 | pc5_job | u8  | 1 | 0x4c | 0x0d1 (+0x000 for length) | 0x13 | 0 |
| 21 | pc6_pcdbid | u64 | 8 | 0x4d | 0x0d8 (+0x000 for length) | 0x14 | 0 |
| 22 | pc6_level | u8  | 1 | 0x55 | 0x0e0 (+0x000 for length) | 0x15 | 0 |
| 23 | pc6_job | u8  | 1 | 0x56 | 0x0e1 (+0x000 for length) | 0x16 | 0 |
| 24 | npc_combat_sec | u64 | 8 | 0x57 | 0x0e8 (+0x000 for length) | 0x17 | 0 |

### id 1002 - EVENT_KILLNPC (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | npc | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 12 |

### id 1003 - EVENT_KILLPC (10 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | activate_faction | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | level | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |
| 2 | skill | u64 | 8 | 0x02 | 0x070 (+0x000 for length) | 0x02 | 0 |
| 3 | killed_pcdbid | u64 | 8 | 0x0a | 0x078 (+0x000 for length) | 0x03 | 0 |
| 4 | killed_activate_faction | u8  | 1 | 0x12 | 0x080 (+0x000 for length) | 0x04 | 0 |
| 5 | killed_level | u8  | 1 | 0x13 | 0x081 (+0x000 for length) | 0x05 | 0 |
| 6 | killed_job | u8  | 1 | 0x14 | 0x082 (+0x000 for length) | 0x06 | 0 |
| 7 | killed_race | u8  | 1 | 0x15 | 0x083 (+0x000 for length) | 0x07 | 0 |
| 8 | killed_sex | u8  | 1 | 0x16 | 0x084 (+0x000 for length) | 0x08 | 0 |
| 9 | zone | u32 | 4 | 0x17 | 0x088 (+0x000 for length) | 0x09 | 0 |

### id 1004 - EVENT_EQUIPITEM (36 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | hand | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | body | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |
| 2 | ear | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x02 | 0 |
| 3 | eye | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x03 | 0 |
| 4 | head | u64 | 8 | 0x20 | 0x088 (+0x000 for length) | 0x04 | 0 |
| 5 | finger | u64 | 8 | 0x28 | 0x090 (+0x000 for length) | 0x05 | 0 |
| 6 | neck | u64 | 8 | 0x30 | 0x098 (+0x000 for length) | 0x06 | 0 |
| 7 | gem1 | u64 | 8 | 0x38 | 0x0a0 (+0x000 for length) | 0x07 | 0 |
| 8 | gem2 | u64 | 8 | 0x40 | 0x0a8 (+0x000 for length) | 0x08 | 0 |
| 9 | gem3 | u64 | 8 | 0x48 | 0x0b0 (+0x000 for length) | 0x09 | 0 |
| 10 | gem4 | u64 | 8 | 0x50 | 0x0b8 (+0x000 for length) | 0x0a | 0 |
| 11 | gem5 | u64 | 8 | 0x58 | 0x0c0 (+0x000 for length) | 0x0b | 0 |
| 12 | gem6 | u64 | 8 | 0x60 | 0x0c8 (+0x000 for length) | 0x0c | 0 |
| 13 | gem7 | u64 | 8 | 0x68 | 0x0d0 (+0x000 for length) | 0x0d | 0 |
| 14 | gem8 | u64 | 8 | 0x70 | 0x0d8 (+0x000 for length) | 0x0e | 0 |
| 15 | wrist | u64 | 8 | 0x78 | 0x0e0 (+0x000 for length) | 0x0f | 0 |
| 16 | waist | u64 | 8 | 0x80 | 0x0e8 (+0x000 for length) | 0x10 | 0 |
| 17 | body_attach | u64 | 8 | 0x88 | 0x0f0 (+0x000 for length) | 0x11 | 0 |
| 18 | summoned_body | u64 | 8 | 0x90 | 0x0f8 (+0x000 for length) | 0x12 | 0 |
| 19 | summoned_head | u64 | 8 | 0x98 | 0x100 (+0x000 for length) | 0x13 | 0 |
| 20 | summoned_attach | u64 | 8 | 0xa0 | 0x108 (+0x000 for length) | 0x14 | 0 |
| 21 | soul | u64 | 8 | 0xa8 | 0x110 (+0x000 for length) | 0x15 | 0 |
| 22 | preset_gem1 | u64 | 8 | 0xb0 | 0x118 (+0x000 for length) | 0x16 | 0 |
| 23 | preset_gem2 | u64 | 8 | 0xb8 | 0x120 (+0x000 for length) | 0x17 | 0 |
| 24 | preset_gem3 | u64 | 8 | 0xc0 | 0x128 (+0x000 for length) | 0x18 | 0 |
| 25 | preset_gem4 | u64 | 8 | 0xc8 | 0x130 (+0x000 for length) | 0x19 | 0 |
| 26 | preset_gem5 | u64 | 8 | 0xd0 | 0x138 (+0x000 for length) | 0x1a | 0 |
| 27 | preset_gem6 | u64 | 8 | 0xd8 | 0x140 (+0x000 for length) | 0x1b | 0 |
| 28 | preset_gem7 | u64 | 8 | 0xe0 | 0x148 (+0x000 for length) | 0x1c | 0 |
| 29 | preset_gem8 | u64 | 8 | 0xe8 | 0x150 (+0x000 for length) | 0x1d | 0 |
| 30 | soul_2 | u64 | 8 | 0xf0 | 0x158 (+0x000 for length) | 0x1e | 0 |
| 31 | gloves | u64 | 8 | 0xf8 | 0x160 (+0x000 for length) | 0x1f | 0 |
| 32 | pet_1 | u64 | 8 | 0x100 | 0x168 (+0x000 for length) | 0x20 | 0 |
| 33 | pet_2 | u64 | 8 | 0x108 | 0x170 (+0x000 for length) | 0x21 | 0 |
| 34 | rune_1 | u64 | 8 | 0x110 | 0x178 (+0x000 for length) | 0x22 | 0 |
| 35 | rune_2 | u64 | 8 | 0x118 | 0x180 (+0x000 for length) | 0x23 | 0 |

### id 1005 - EVENT_USEGROCERY (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | item | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 10 |

### id 1006 - EVENT_EXPANDINVENTORY (3 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | inventory | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | depot | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |
| 2 | wardrobe | u8  | 1 | 0x02 | 0x06a (+0x000 for length) | 0x02 | 0 |

### id 1007 - EVENT_QUESTACQUIRE (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | quest | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 13 |

### id 1008 - EVENT_QUESTPROGRESS (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | quest | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 13 |
| 1 | mission_step | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x00 | 0 |

### id 1009 - EVENT_QUESTCOMPLETE (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | quest | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 13 |

### id 1010 - EVENT_QUESTDISPOSE (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | quest | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 13 |

### id 1011 - EVENT_USESKILLTONPC (6 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | skill_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 14 |
| 1 | target_npc | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 12 |
| 2 | effect_attribute1 | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x00 | 0 |
| 3 | effect_attribute2 | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x01 | 0 |
| 4 | is_critical | u8  | 1 | 0x20 | 0x088 (+0x000 for length) | 0x02 | 0 |
| 5 | is_dead | u8  | 1 | 0x21 | 0x089 (+0x000 for length) | 0x03 | 0 |

### id 1012 - EVENT_DEFENDNPCSKILL (13 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | caster_npc | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 12 |
| 1 | npc_skill | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 14 |
| 2 | skill_result | u8  | 1 | 0x10 | 0x078 (+0x000 for length) | 0x00 | 0 |
| 3 | skill_key_01 | u64 | 8 | 0x11 | 0x080 (+0x000 for length) | 0x32 | 14 |
| 4 | skill_key_02 | u64 | 8 | 0x19 | 0x088 (+0x000 for length) | 0x33 | 14 |
| 5 | skill_key_03 | u64 | 8 | 0x21 | 0x090 (+0x000 for length) | 0x34 | 14 |
| 6 | skill_key_04 | u64 | 8 | 0x29 | 0x098 (+0x000 for length) | 0x35 | 14 |
| 7 | skill_key_05 | u64 | 8 | 0x31 | 0x0a0 (+0x000 for length) | 0x36 | 14 |
| 8 | skill_key_06 | u64 | 8 | 0x39 | 0x0a8 (+0x000 for length) | 0x37 | 14 |
| 9 | skill_key_07 | u64 | 8 | 0x41 | 0x0b0 (+0x000 for length) | 0x38 | 14 |
| 10 | skill_key_08 | u64 | 8 | 0x49 | 0x0b8 (+0x000 for length) | 0x39 | 14 |
| 11 | skill_key_09 | u64 | 8 | 0x51 | 0x0c0 (+0x000 for length) | 0x3a | 14 |
| 12 | skill_key_10 | u64 | 8 | 0x59 | 0x0c8 (+0x000 for length) | 0x3b | 14 |

### id 1013 - EVENT_INCREMENTREGISTERFROMCLIENT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | register_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | register_value | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x01 | 0 |

### id 1014 - EVENT_COMPLETEREQUESTFROMCLIENT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | achievement_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | achievement_step | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x01 | 0 |

### id 1015 - EVENT_PCLEVELUP (4 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | faction | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | faction2 | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |
| 2 | level | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x02 | 0 |
| 3 | mastery_level | u16 | 2 | 0x04 | 0x06c (+0x000 for length) | 0x03 | 0 |

### id 1016 - EVENT_PCEXHAUSTION (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1017 - EVENT_PCDEAD (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | timeout | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | restoration | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |

### id 1019 - EVENT_EXCHANGEFACTIONSCORE (6 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | npc_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 12 |
| 1 | faction_score | u32 | 4 | 0x08 | 0x070 (+0x000 for length) | 0x00 | 0 |
| 2 | old_faction_reputation | u32 | 4 | 0x0c | 0x074 (+0x000 for length) | 0x01 | 0 |
| 3 | new_faction_reputation | u32 | 4 | 0x10 | 0x078 (+0x000 for length) | 0x02 | 0 |
| 4 | old_faction_level | u32 | 4 | 0x14 | 0x07c (+0x000 for length) | 0x03 | 0 |
| 5 | new_faction_level | u32 | 4 | 0x18 | 0x080 (+0x000 for length) | 0x04 | 0 |

### id 1020 - EVENT_DETACHPOSTATTACHMENT (23 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | item_key_01 | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | item_key_02 | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | item_key_03 | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | item_key_04 | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | item_key_05 | u64 | 8 | 0x20 | 0x088 (+0x000 for length) | 0x2c | 10 |
| 5 | item_key_06 | u64 | 8 | 0x28 | 0x090 (+0x000 for length) | 0x2d | 10 |
| 6 | item_key_07 | u64 | 8 | 0x30 | 0x098 (+0x000 for length) | 0x2e | 10 |
| 7 | item_key_08 | u64 | 8 | 0x38 | 0x0a0 (+0x000 for length) | 0x2f | 10 |
| 8 | item_key_09 | u64 | 8 | 0x40 | 0x0a8 (+0x000 for length) | 0x30 | 10 |
| 9 | item_key_10 | u64 | 8 | 0x48 | 0x0b0 (+0x000 for length) | 0x31 | 10 |
| 10 | item_count_01 | u32 | 4 | 0x50 | 0x0b8 (+0x000 for length) | 0x00 | 0 |
| 11 | item_count_02 | u32 | 4 | 0x54 | 0x0bc (+0x000 for length) | 0x01 | 0 |
| 12 | item_count_03 | u32 | 4 | 0x58 | 0x0c0 (+0x000 for length) | 0x02 | 0 |
| 13 | item_count_04 | u32 | 4 | 0x5c | 0x0c4 (+0x000 for length) | 0x03 | 0 |
| 14 | item_count_05 | u32 | 4 | 0x60 | 0x0c8 (+0x000 for length) | 0x04 | 0 |
| 15 | item_count_06 | u32 | 4 | 0x64 | 0x0cc (+0x000 for length) | 0x05 | 0 |
| 16 | item_count_07 | u32 | 4 | 0x68 | 0x0d0 (+0x000 for length) | 0x06 | 0 |
| 17 | item_count_08 | u32 | 4 | 0x6c | 0x0d4 (+0x000 for length) | 0x07 | 0 |
| 18 | item_count_09 | u32 | 4 | 0x70 | 0x0d8 (+0x000 for length) | 0x08 | 0 |
| 19 | item_count_10 | u32 | 4 | 0x74 | 0x0dc (+0x000 for length) | 0x09 | 0 |
| 20 | delivery_reason | u8  | 1 | 0x78 | 0x0e0 (+0x000 for length) | 0x14 | 0 |
| 21 | money | u64 | 8 | 0x79 | 0x0e8 (+0x000 for length) | 0x15 | 0 |
| 22 | hint1 | u64 | 8 | 0x81 | 0x0f0 (+0x000 for length) | 0x16 | 0 |

### id 1021 - EVENT_TELEPORT (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | teleport | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 19 |

### id 1022 - EVENT_MANIPULATEENV2 (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | env2_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 21 |
| 1 | env2_state | u8  | 1 | 0x08 | 0x070 (+0x000 for length) | 0x00 | 0 |

### id 1023 - EVENT_DUELRESULT (4 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | duel_type | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | duel_result | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |
| 2 | duel_solo_grade | u8  | 1 | 0x02 | 0x06a (+0x000 for length) | 0x02 | 0 |
| 3 | duel_team_grade | u8  | 1 | 0x03 | 0x06b (+0x000 for length) | 0x03 | 0 |

### id 1024 - EVENT_HELPRESTORATION (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | target_pcdbid | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | zone | u32 | 4 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1025 - EVENT_HELPRESURRECT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | target_pcdbid | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | zone | u32 | 4 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1026 - EVENT_GETCONTRIBUTIONSCORE (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | npc_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 12 |
| 1 | contribution_score | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1027 - EVENT_GIVEFACTIONSCORETOREFINER (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | env2 | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 21 |
| 1 | faction_score | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1028 - EVENT_PARTYBATTLERESULT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | party_battle_type | u8  | 1 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | party_battle_result | u8  | 1 | 0x01 | 0x069 (+0x000 for length) | 0x01 | 0 |

### id 1029 - EVENT_DUELBOTCHALLENGEATTRACTIONRESULT (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | finished_floor | u32 | 4 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1030 - EVENT_GETFIELDPLAYPOINT (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | field_play_point | u32 | 4 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1031 - EVENT_SKILLTRANINGSUBJECTCOMPLETE (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | skill_training_room_subject_id | u32 | 4 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1100 - EVENT_GROWTHITEM (6 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | seed_item_before_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | seed_item_after_key | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | feed_item_key | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | bm_item_key | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | exp | u32 | 4 | 0x20 | 0x088 (+0x000 for length) | 0x00 | 0 |
| 5 | money | u64 | 8 | 0x24 | 0x090 (+0x000 for length) | 0x01 | 0 |

### id 1101 - EVENT_AWAKENINGITEM (6 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | seed_item_before_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | seed_item_after_key | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | feed_item_key | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | bm_item_key | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | result | u8  | 1 | 0x20 | 0x088 (+0x000 for length) | 0x00 | 0 |
| 5 | money | u64 | 8 | 0x21 | 0x090 (+0x000 for length) | 0x01 | 0 |

### id 1102 - EVENT_ATTACHEQUIPGEMPIECE (5 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | primary_item_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | secondary_item_key | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | item_ability | u8  | 1 | 0x10 | 0x078 (+0x000 for length) | 0x00 | 0 |
| 3 | revealed_value | u16 | 2 | 0x11 | 0x07a (+0x000 for length) | 0x01 | 0 |
| 4 | potential_value | u16 | 2 | 0x13 | 0x07c (+0x000 for length) | 0x02 | 0 |

### id 1103 - EVENT_DECOMPOSEITEM (21 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | result_01 | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | result_02 | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | result_03 | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | result_04 | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | result_05 | u64 | 8 | 0x20 | 0x088 (+0x000 for length) | 0x2c | 10 |
| 5 | result_06 | u64 | 8 | 0x28 | 0x090 (+0x000 for length) | 0x2d | 10 |
| 6 | result_07 | u64 | 8 | 0x30 | 0x098 (+0x000 for length) | 0x2e | 10 |
| 7 | result_08 | u64 | 8 | 0x38 | 0x0a0 (+0x000 for length) | 0x2f | 10 |
| 8 | result_09 | u64 | 8 | 0x40 | 0x0a8 (+0x000 for length) | 0x30 | 10 |
| 9 | result_10 | u64 | 8 | 0x48 | 0x0b0 (+0x000 for length) | 0x31 | 10 |
| 10 | result_count_01 | u16 | 2 | 0x50 | 0x0b8 (+0x000 for length) | 0x00 | 0 |
| 11 | result_count_02 | u16 | 2 | 0x52 | 0x0ba (+0x000 for length) | 0x01 | 0 |
| 12 | result_count_03 | u16 | 2 | 0x54 | 0x0bc (+0x000 for length) | 0x02 | 0 |
| 13 | result_count_04 | u16 | 2 | 0x56 | 0x0be (+0x000 for length) | 0x03 | 0 |
| 14 | result_count_05 | u16 | 2 | 0x58 | 0x0c0 (+0x000 for length) | 0x04 | 0 |
| 15 | result_count_06 | u16 | 2 | 0x5a | 0x0c2 (+0x000 for length) | 0x05 | 0 |
| 16 | result_count_07 | u16 | 2 | 0x5c | 0x0c4 (+0x000 for length) | 0x06 | 0 |
| 17 | result_count_08 | u16 | 2 | 0x5e | 0x0c6 (+0x000 for length) | 0x07 | 0 |
| 18 | result_count_09 | u16 | 2 | 0x60 | 0x0c8 (+0x000 for length) | 0x08 | 0 |
| 19 | result_count_10 | u16 | 2 | 0x62 | 0x0ca (+0x000 for length) | 0x09 | 0 |
| 20 | decompose_item_key | u64 | 8 | 0x64 | 0x0d0 (+0x000 for length) | 0x3b | 10 |

### id 1104 - EVENT_ATTACHGEMTOWEAPON (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | weapon_item_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | gem_item_key | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |

### id 1105 - EVENT_TRANSFORMITEM (22 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | result_01 | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | result_02 | u64 | 8 | 0x08 | 0x070 (+0x000 for length) | 0x29 | 10 |
| 2 | result_03 | u64 | 8 | 0x10 | 0x078 (+0x000 for length) | 0x2a | 10 |
| 3 | result_04 | u64 | 8 | 0x18 | 0x080 (+0x000 for length) | 0x2b | 10 |
| 4 | result_05 | u64 | 8 | 0x20 | 0x088 (+0x000 for length) | 0x2c | 10 |
| 5 | result_06 | u64 | 8 | 0x28 | 0x090 (+0x000 for length) | 0x2d | 10 |
| 6 | result_07 | u64 | 8 | 0x30 | 0x098 (+0x000 for length) | 0x2e | 10 |
| 7 | result_08 | u64 | 8 | 0x38 | 0x0a0 (+0x000 for length) | 0x2f | 10 |
| 8 | result_09 | u64 | 8 | 0x40 | 0x0a8 (+0x000 for length) | 0x30 | 10 |
| 9 | result_10 | u64 | 8 | 0x48 | 0x0b0 (+0x000 for length) | 0x31 | 10 |
| 10 | result_count_01 | u16 | 2 | 0x50 | 0x0b8 (+0x000 for length) | 0x00 | 0 |
| 11 | result_count_02 | u16 | 2 | 0x52 | 0x0ba (+0x000 for length) | 0x01 | 0 |
| 12 | result_count_03 | u16 | 2 | 0x54 | 0x0bc (+0x000 for length) | 0x02 | 0 |
| 13 | result_count_04 | u16 | 2 | 0x56 | 0x0be (+0x000 for length) | 0x03 | 0 |
| 14 | result_count_05 | u16 | 2 | 0x58 | 0x0c0 (+0x000 for length) | 0x04 | 0 |
| 15 | result_count_06 | u16 | 2 | 0x5a | 0x0c2 (+0x000 for length) | 0x05 | 0 |
| 16 | result_count_07 | u16 | 2 | 0x5c | 0x0c4 (+0x000 for length) | 0x06 | 0 |
| 17 | result_count_08 | u16 | 2 | 0x5e | 0x0c6 (+0x000 for length) | 0x07 | 0 |
| 18 | result_count_09 | u16 | 2 | 0x60 | 0x0c8 (+0x000 for length) | 0x08 | 0 |
| 19 | result_count_10 | u16 | 2 | 0x62 | 0x0ca (+0x000 for length) | 0x09 | 0 |
| 20 | recipe_key | u64 | 8 | 0x64 | 0x0d0 (+0x000 for length) | 0x32 | 11 |
| 21 | transform_result | u8  | 1 | 0x6c | 0x0d8 (+0x000 for length) | 0x0a | 0 |

### id 1106 - EVENT_ZERODURABILITY (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | item_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |

### id 1107 - EVENT_REPAIRITEM (3 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | item_key | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x28 | 10 |
| 1 | old_durability | u16 | 2 | 0x08 | 0x070 (+0x000 for length) | 0x00 | 0 |
| 2 | new_durability | u16 | 2 | 0x0a | 0x072 (+0x000 for length) | 0x01 | 0 |

### id 1108 - EVENT_COMPLETETAKEREWARD (5 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | escrow_id | u64 | 8 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | id | u16 | 2 | 0x08 | 0x070 (+0x000 for length) | 0x01 | 0 |
| 2 | step | u16 | 2 | 0x0a | 0x072 (+0x000 for length) | 0x02 | 0 |
| 3 | job | u16 | 2 | 0x0c | 0x074 (+0x000 for length) | 0x03 | 0 |
| 4 | net_error | u32 | 4 | 0x0e | 0x078 (+0x000 for length) | 0x04 | 0 |

### id 1801 - EVENT_PCLOGIN (15 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | worldId | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | level | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x01 | 0 |
| 2 | mastery_level | u16 | 2 | 0x04 | 0x06c (+0x000 for length) | 0x02 | 0 |
| 3 | faction | u8  | 1 | 0x06 | 0x06e (+0x000 for length) | 0x03 | 0 |
| 4 | faction2 | u8  | 1 | 0x07 | 0x06f (+0x000 for length) | 0x04 | 0 |
| 5 | inventory | u8  | 1 | 0x08 | 0x070 (+0x000 for length) | 0x05 | 0 |
| 6 | depot | u8  | 1 | 0x09 | 0x071 (+0x000 for length) | 0x06 | 0 |
| 7 | wardrobe | u8  | 1 | 0x0a | 0x072 (+0x000 for length) | 0x07 | 0 |
| 8 | race | u8  | 1 | 0x0b | 0x073 (+0x000 for length) | 0x08 | 0 |
| 9 | sex | u8  | 1 | 0x0c | 0x074 (+0x000 for length) | 0x09 | 0 |
| 10 | job | u8  | 1 | 0x0d | 0x075 (+0x000 for length) | 0x0a | 0 |
| 11 | pcid | u64 | 8 | 0x0e | 0x078 (+0x000 for length) | 0x0b | 0 |
| 12 | duel_solo_grade | u8  | 1 | 0x16 | 0x080 (+0x000 for length) | 0x0c | 0 |
| 13 | duel_team_grade | u8  | 1 | 0x17 | 0x081 (+0x000 for length) | 0x0d | 0 |
| 14 | pcname | str | 2 | 0x18 | 0x088 (+0x090 for length) | 0x28 | 0 |

### id 1802 - EVENT_PCLOGOUT (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | worldId | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | pcname | str | 2 | 0x02 | 0x070 (+0x078 for length) | 0x28 | 0 |

### id 1803 - EVENT_CLUSTERCONNECTED (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1804 - EVENT_CLUSTERDISCONNECTED (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | disconnected_all | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | thread_id | u16 | 2 | 0x02 | 0x06a (+0x000 for length) | 0x01 | 0 |

### id 1805 - EVENT_DAEMONSTART (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1806 - EVENT_DAEMONSTOP (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1807 - EVENT_PCISLOGINED (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | logined | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1901 - EVENT_DEBUGCOMMANDADDREGISTER (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | register_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | register_value | u64 | 8 | 0x02 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1902 - EVENT_DEBUGCOMMANDSETREGISTER (2 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | register_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
| 1 | register_value | u64 | 8 | 0x02 | 0x070 (+0x000 for length) | 0x01 | 0 |

### id 1903 - EVENT_DEBUGCOMMANDDELETEACHIEVEMENT (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | achievement_id | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |

### id 1904 - EVENT_DEBUGCOMMANDDELETEALL (1 fields)
| # | wire field name | type | wire size | wire offset | object offset | A | B |
|---:|---|---|---:|---:|---:|---:|---:|
| 0 | dummy | u16 | 2 | 0x00 | 0x068 (+0x000 for length) | 0x00 | 0 |
