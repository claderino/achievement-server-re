// #### module: ParseAchievementEvent.cpp   (3 functions) ####

// ===== sub_127F0  ParseAchievementEvent_CreateFromPacket  size=6892 =====

longlong * ParseAchievementEvent_CreateFromPacket(longlong param_1)

{
  longlong *plVar1;
  ushort uVar2;
  short sVar3;
  short *psVar4;
  longlong lVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 uVar8;
  int iVar9;
  longlong lVar10;
  int *piVar11;
  int iVar12;
  wchar_t *fmt;
  longlong *plVar13;
  longlong *plVar14;
  longlong *plVar15;
  undefined4 local_res18 [2];
  longlong local_res20;
  longlong lVar16;
  
  psVar4 = *(short **)(param_1 + 8);
  plVar1 = (longlong *)((longlong)psVar4 + (ulonglong)(ushort)(*psVar4 - 2U) + 2);
  if ((ushort)(*psVar4 - 2U) < 0x26) {
    LogWrite(0,(ushort *)L"ParseAchievementEvent.cpp",0x1e,
             (ushort *)L"[achievement-parse], packet decompose failed");
    return (longlong *)0x0;
  }
  lVar10 = *(longlong *)(psVar4 + 6);
  lVar16 = *(longlong *)(psVar4 + 2);
  lVar5 = *(longlong *)(psVar4 + 0xe);
  uVar2 = psVar4[0x12];
  sVar3 = psVar4[0x13];
  lVar6 = *(longlong *)(psVar4 + 10);
  local_res20 = lVar16;
  if (0x770 < uVar2) {
LAB_7ff6ce7142a9:
    LogWrite(0,(ushort *)L"ParseAchievementEvent.cpp",0x2d,
             (ushort *)
             L"[achievement-parse], create event failed; invalid event id, event-id:%d, pcdbid:%I64x, time:%I64d"
             ,(int)(short)uVar2,lVar6,lVar16);
    return (longlong *)0x0;
  }
  plVar14 = &DAT_7ff6ce7bcd60 + (longlong)(short)uVar2 * 5;
  if (plVar14 == (longlong *)0x0) goto LAB_7ff6ce7142a9;
  iVar9 = (int)(short)uVar2;
  if (0x709 < iVar9) {
    if (iVar9 == 0x70a) {
      plVar7 = (longlong *)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,0x80,L"ParseAchievementEvent.cpp");
      if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
      *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
      *(undefined4 *)(plVar7 + 1) = 10;
      plVar7[2] = 0;
      plVar7[3] = 0;
      plVar7[5] = 0;
      plVar7[6] = 0;
      *(undefined4 *)(plVar7 + 7) = 0;
      plVar7[8] = 0;
      *plVar7 = (longlong)AchievementEvent::vftable;
      plVar7[9] = 0;
      plVar7[10] = 0;
      plVar7[0xb] = 0;
      plVar7[0xc] = 0;
      LOCK();
      DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
      UNLOCK();
      LOCK();
      DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
      UNLOCK();
      plVar7[0xe] = 0;
      *plVar7 = (longlong)AchievementPcLogoutEvent::vftable;
    }
    else if (iVar9 == 0x76d) {
      plVar7 = (longlong *)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,0x78,L"ParseAchievementEvent.cpp");
      if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
      *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
      *(undefined4 *)(plVar7 + 1) = 10;
      plVar7[2] = 0;
      plVar7[3] = 0;
      plVar7[5] = 0;
      plVar7[6] = 0;
      *(undefined4 *)(plVar7 + 7) = 0;
      plVar7[8] = 0;
      *plVar7 = (longlong)AchievementEvent::vftable;
      plVar7[9] = 0;
      plVar7[10] = 0;
      plVar7[0xb] = 0;
      plVar7[0xc] = 0;
      LOCK();
      DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
      UNLOCK();
      LOCK();
      DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
      UNLOCK();
      *plVar7 = (longlong)AchievementDebugCommandAddRegisterEvent::vftable;
    }
    else if (iVar9 == 0x76e) {
      plVar7 = (longlong *)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,0x78,L"ParseAchievementEvent.cpp");
      if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
      *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
      *(undefined4 *)(plVar7 + 1) = 10;
      plVar7[2] = 0;
      plVar7[3] = 0;
      plVar7[5] = 0;
      plVar7[6] = 0;
      *(undefined4 *)(plVar7 + 7) = 0;
      plVar7[8] = 0;
      *plVar7 = (longlong)AchievementEvent::vftable;
      plVar7[9] = 0;
      plVar7[10] = 0;
      plVar7[0xb] = 0;
      plVar7[0xc] = 0;
      LOCK();
      DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
      UNLOCK();
      LOCK();
      DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
      UNLOCK();
      *plVar7 = (longlong)AchievementDebugCommandSetRegisterEvent::vftable;
    }
    else if (iVar9 == 0x76f) {
      plVar7 = (longlong *)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
      if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
      *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
      *(undefined4 *)(plVar7 + 1) = 10;
      plVar7[2] = 0;
      plVar7[3] = 0;
      plVar7[5] = 0;
      plVar7[6] = 0;
      *(undefined4 *)(plVar7 + 7) = 0;
      plVar7[8] = 0;
      *plVar7 = (longlong)AchievementEvent::vftable;
      plVar7[9] = 0;
      plVar7[10] = 0;
      plVar7[0xb] = 0;
      plVar7[0xc] = 0;
      LOCK();
      DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
      UNLOCK();
      LOCK();
      DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
      UNLOCK();
      *plVar7 = (longlong)AchievementDebugCommandDeleteAchievementEvent::vftable;
    }
    else {
      if (iVar9 != 0x770) goto switchD_7ff6ce712917_caseD_3f5;
      plVar7 = (longlong *)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
      if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
      *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
      *(undefined4 *)(plVar7 + 1) = 10;
      plVar7[2] = 0;
      plVar7[3] = 0;
      plVar7[5] = 0;
      plVar7[6] = 0;
      *(undefined4 *)(plVar7 + 7) = 0;
      plVar7[8] = 0;
      *plVar7 = (longlong)AchievementEvent::vftable;
      plVar7[9] = 0;
      plVar7[10] = 0;
      plVar7[0xb] = 0;
      plVar7[0xc] = 0;
      LOCK();
      DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
      UNLOCK();
      LOCK();
      DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
      UNLOCK();
      *plVar7 = (longlong)AchievementDebugCommandDeleteAllEvent::vftable;
    }
    goto LAB_7ff6ce714081;
  }
  if (iVar9 == 0x709) {
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x98,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    plVar7[0x11] = 0;
    *plVar7 = (longlong)AchievementPcLoginEvent::vftable;
    goto LAB_7ff6ce714081;
  }
  switch(iVar9) {
  case 0x3e9:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0xf0,L"ParseAchievementEvent.cpp",0x34);
    if (plVar7 == (longlong *)0x0) {
LAB_7ff6ce71407e:
      plVar7 = (longlong *)0x0;
    }
    else {
      *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
      *(undefined4 *)(plVar7 + 1) = 10;
      plVar7[2] = 0;
      plVar7[3] = 0;
      plVar7[5] = 0;
      plVar7[6] = 0;
      *(undefined4 *)(plVar7 + 7) = 0;
      plVar7[8] = 0;
      *plVar7 = (longlong)AchievementEvent::vftable;
      plVar7[9] = 0;
      plVar7[10] = 0;
      plVar7[0xb] = 0;
      plVar7[0xc] = 0;
      LOCK();
      DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
      UNLOCK();
      LOCK();
      DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
      UNLOCK();
      *plVar7 = (longlong)AchievementKillBossNpcEvent::vftable;
    }
    break;
  case 0x3ea:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementKillNpcEvent::vftable;
    break;
  case 0x3eb:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x90,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementKillPcEvent::vftable;
    break;
  case 0x3ec:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x188,L"ParseAchievementEvent.cpp",0x37);
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementEquipItemEvent::vftable;
    break;
  case 0x3ed:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementUseGroceryEvent::vftable;
    break;
  case 0x3ee:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementExpandInventoryEvent::vftable;
    break;
  case 0x3ef:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementQuestAcquireEvent::vftable;
    break;
  case 0x3f0:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementQuestProgressEvent::vftable;
    break;
  case 0x3f1:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementQuestCompleteEvent::vftable;
    break;
  case 0x3f2:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementQuestDisposeEvent::vftable;
    break;
  case 0x3f3:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x90,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementUseSkillToNpcEvent::vftable;
    break;
  case 0x3f4:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0xd0,L"ParseAchievementEvent.cpp",0x3f);
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementDefendNpcSkillEvent::vftable;
    break;
  default:
    goto switchD_7ff6ce712917_caseD_3f5;
  case 0x3f7:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementPcLevelUpEvent::vftable;
    break;
  case 0x3f8:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementPcExhaustionEvent::vftable;
    break;
  case 0x3f9:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementPcDeadEvent::vftable;
    break;
  case 0x3fb:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x88,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementExchangeFactionScoreEvent::vftable;
    break;
  case 0x3fc:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0xf8,L"ParseAchievementEvent.cpp",0x44);
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementDetachPostAttachmentEvent::vftable;
    break;
  case 0x3fd:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementTeleportEvent::vftable;
    break;
  case 0x3fe:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x78,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementManipulateEnv2Event::vftable;
    break;
  case 0x3ff:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementDuelResultEvent::vftable;
    break;
  case 0x400:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x78,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementHelpRestorationEvent::vftable;
    break;
  case 0x401:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x78,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementHelpResurrectEvent::vftable;
    break;
  case 0x402:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x78,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementGetContributionScoreEvent::vftable;
    break;
  case 0x403:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x78,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementGiveFactionScoreToRefinerEvent::vftable;
    break;
  case 0x404:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementPartyBattleResultEvent::vftable;
    break;
  case 0x405:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementDuelBotChallengeAttractionResultEvent::vftable;
    break;
  case 0x406:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementGetFieldPlayPointEvent::vftable;
    break;
  case 0x407:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementSkillTraningSubjectCompleteEvent::vftable;
    break;
  case 0x44c:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x98,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementGrowthItemEvent::vftable;
    break;
  case 0x44d:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x98,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementAwakeningItemEvent::vftable;
    break;
  case 0x44e:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x80,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementAttachEquipGemPieceEvent::vftable;
    break;
  case 0x44f:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0xd8,L"ParseAchievementEvent.cpp",0x53);
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementDecomposeItemEvent::vftable;
    break;
  case 0x450:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x78,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementAttachGemToWeaponEvent::vftable;
    break;
  case 0x451:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0xe0,L"ParseAchievementEvent.cpp",0x55);
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementTransformItemEvent::vftable;
    break;
  case 0x452:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x70,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementZeroDurabilityEvent::vftable;
    break;
  case 0x453:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x78,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementRepairItemEvent::vftable;
    break;
  case 0x454:
    plVar7 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x80,L"ParseAchievementEvent.cpp");
    if (plVar7 == (longlong *)0x0) goto LAB_7ff6ce71407e;
    *(undefined4 *)((longlong)plVar7 + 0xc) = 1;
    *(undefined4 *)(plVar7 + 1) = 10;
    plVar7[2] = 0;
    plVar7[3] = 0;
    plVar7[5] = 0;
    plVar7[6] = 0;
    *(undefined4 *)(plVar7 + 7) = 0;
    plVar7[8] = 0;
    *plVar7 = (longlong)AchievementEvent::vftable;
    plVar7[9] = 0;
    plVar7[10] = 0;
    plVar7[0xb] = 0;
    plVar7[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    *plVar7 = (longlong)AchievementCompleteTakeRewardEvent::vftable;
  }
LAB_7ff6ce714081:
  if (plVar7 == (longlong *)0x0) {
switchD_7ff6ce712917_caseD_3f5:
    fmt = 
    L"[achievement-parse], create event failed; invalid event id, event-id:%d, pcdbid:%I64x, time:%I64d"
    ;
    iVar12 = 99;
LAB_7ff6ce714289:
    LogWrite(0,(ushort *)L"ParseAchievementEvent.cpp",iVar12,(ushort *)fmt,iVar9,lVar6,lVar16);
    plVar7 = (longlong *)0x0;
  }
  else {
    plVar7[3] = lVar16;
    plVar7[5] = lVar6;
    plVar7[4] = lVar10;
    *(ushort *)(plVar7 + 7) = uVar2;
    plVar7[6] = lVar5;
    plVar7[8] = (longlong)plVar14;
    *(short *)((longlong)plVar7 + 0x3a) = sVar3;
    iVar12 = (&DAT_7ff6ce7bcd70)[(longlong)(short)uVar2 * 10];
    lVar10 = 0;
    if (0 < (longlong)iVar12) {
      piVar11 = (int *)(*plVar14 + 0x18);
      plVar14 = (longlong *)(psVar4 + 0x14);
      do {
        plVar13 = (longlong *)((longlong)piVar11[-2] + (longlong)plVar7);
        if (plVar1 < (longlong *)((longlong)*piVar11 + (longlong)plVar14)) {
          RefCnt_Release(plVar7,L"ParseAchievementEvent.cpp",0x77);
          fmt = 
          L"[achievement-parse], create event failed; decompose failed, event-id:%d, pcdbid:%I64x, time:%I64d"
          ;
          iVar12 = 0x78;
LAB_7ff6ce714272:
          lVar16 = local_res20;
          goto LAB_7ff6ce714289;
        }
        plVar15 = plVar14;
        switch(piVar11[-4]) {
        case 0:
          plVar15 = (longlong *)((longlong)plVar14 + 1);
          *(char *)plVar13 = (char)*plVar14;
          break;
        case 1:
          plVar15 = (longlong *)((longlong)plVar14 + 2);
          *(short *)plVar13 = (short)*plVar14;
          break;
        case 2:
          plVar15 = (longlong *)((longlong)plVar14 + 4);
          *(int *)plVar13 = (int)*plVar14;
          break;
        case 3:
          plVar15 = plVar14 + 1;
          *plVar13 = *plVar14;
          break;
        case 4:
          plVar15 = plVar14 + 2;
          *plVar13 = *plVar14;
          plVar13[1] = plVar14[1];
          break;
        case 5:
          local_res18[0] = 0;
          plVar15 = (longlong *)((longlong)((short)*plVar14 * 2) + (longlong)plVar14 + 2);
          if (plVar1 < plVar15) {
            RefCnt_Release(plVar7,L"ParseAchievementEvent.cpp",0x88);
            fmt = 
            L"[achievement-parse], create event failed; decompose string failed, event-id:%d, pcdbid:%I64x, time:%I64d"
            ;
            iVar12 = 0x89;
          }
          else {
            uVar8 = AchievementEvent_EscapeString
                              ((ushort *)((longlong)plVar14 + 2),(int)(short)*plVar14,plVar13,
                               local_res18);
            if ((char)uVar8 != '\0') {
              *(undefined2 *)((longlong)piVar11[-1] + (longlong)plVar7) = (undefined2)local_res18[0]
              ;
              break;
            }
            RefCnt_Release(plVar7,L"ParseAchievementEvent.cpp",0x8e);
            fmt = 
            L"[achievement-parse], create event failed; string allocation failed, event-id:%d, pcdbid:%I64x, time:%I64d"
            ;
            iVar12 = 0x8f;
          }
          goto LAB_7ff6ce714272;
        }
        lVar10 = lVar10 + 1;
        piVar11 = piVar11 + 8;
        plVar14 = plVar15;
      } while (lVar10 < iVar12);
    }
  }
  return plVar7;
}



// ===== sub_14400  ParseAchievementEvent_InitDescriptors  size=4311 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ParseAchievementEvent_InitDescriptors(void)

{
  undefined4 uStack_24;
  undefined5 uStack_15;
  
  _DAT_7ff6ce7c69d8 = CONCAT44(uStack_24,0x19);
  _DAT_7ff6ce7c69e8 = CONCAT53(uStack_15,0x103e9);
  PTR_PTR_7ff6ce7c69c8 = (undefined *)&PTR_DAT_7ff6ce75e870;
  PTR_PTR_7ff6ce7c69f0 = (undefined *)&PTR_DAT_7ff6ce75eb90;
  PTR_DAT_7ff6ce7c69f8 = &DAT_7ff6ce7a4700;
  _DAT_7ff6ce7c6a00 = CONCAT44(uStack_24,1);
  pwRam00007ff6ce7c6a08 = L"EVENT_KILLNPC";
  _DAT_7ff6ce7c6a10 = CONCAT53(uStack_15,0x103ea);
  _DAT_7ff6ce7c6a28 = CONCAT44(uStack_24,10);
  _DAT_7ff6ce7c6a38 = CONCAT53(uStack_15,0x103eb);
  PTR_PTR_7ff6ce7c69d0 = (undefined *)&PTR_PTR_7ff6ce7a4520;
  PTR_u_EVENT_KILLBOSSNPC_7ff6ce7c69e0 = (undefined *)u_EVENT_KILLBOSSNPC_7ff6ce78abf8;
  PTR_PTR_7ff6ce7c6a40 = (undefined *)&PTR_u_hand_7ff6ce75ecf0;
  PTR_PTR_7ff6ce7c6a48 = (undefined *)&PTR_PTR_7ff6ce7a4ac0;
  _DAT_7ff6ce7c6a50 = CONCAT44(uStack_24,0x24);
  pwRam00007ff6ce7c6a58 = L"EVENT_EQUIPITEM";
  _DAT_7ff6ce7c6a60 = CONCAT53(uStack_15,0x103ec);
  _DAT_7ff6ce7c6a78 = CONCAT44(uStack_24,1);
  PTR_PTR_7ff6ce7c6a18 = (undefined *)&PTR_u_activate_faction_7ff6ce75ebb0;
  PTR_PTR_7ff6ce7c6a20 = (undefined *)&PTR_PTR_7ff6ce7a48e0;
  _DAT_7ff6ce7c6a88 = CONCAT53(uStack_15,0x103ed);
  PTR_u_EVENT_KILLPC_7ff6ce7c6a30 = (undefined *)u_EVENT_KILLPC_7ff6ce78ac40;
  PTR_PTR_7ff6ce7c6a68 = (undefined *)&PTR_u_item_7ff6ce75f170;
  PTR_PTR_7ff6ce7c6a70 = (undefined *)&PTR_PTR_7ff6ce7a4ca0;
  PTR_u_EVENT_USEGROCERY_7ff6ce7c6a80 = (undefined *)u_EVENT_USEGROCERY_7ff6ce78ac80;
  PTR_PTR_7ff6ce7c6a90 = (undefined *)&PTR_u_inventory_7ff6ce75f190;
  PTR_PTR_7ff6ce7c6a98 = (undefined *)&PTR_PTR_7ff6ce7a4e80;
  _DAT_7ff6ce7c6aa0 = CONCAT44(uStack_24,3);
  pwRam00007ff6ce7c6aa8 = L"EVENT_EXPANDINVENTORY";
  _DAT_7ff6ce7c6ab0 = CONCAT53(uStack_15,0x103ee);
  _DAT_7ff6ce7c6ac8 = CONCAT44(uStack_24,1);
  _DAT_7ff6ce7c6ad8 = CONCAT53(uStack_15,0x103ef);
  PTR_PTR_7ff6ce7c6ab8 = (undefined *)&PTR_u_quest_7ff6ce75f1f0;
  PTR_DAT_7ff6ce7c6ac0 = &DAT_7ff6ce7a5060;
  PTR_PTR_7ff6ce7c6ae0 = (undefined *)&PTR_u_quest_7ff6ce75f210;
  PTR_PTR_7ff6ce7c6ae8 = (undefined *)&PTR_PTR_7ff6ce7a5240;
  _DAT_7ff6ce7c6af0 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7c6af8 = L"EVENT_QUESTPROGRESS";
  _DAT_7ff6ce7c6b00 = CONCAT53(uStack_15,0x103f0);
  _DAT_7ff6ce7c6b18 = CONCAT44(uStack_24,1);
  _DAT_7ff6ce7c6b28 = CONCAT53(uStack_15,0x103f1);
  PTR_u_EVENT_QUESTACQUIRE_7ff6ce7c6ad0 = (undefined *)u_EVENT_QUESTACQUIRE_7ff6ce78acd8;
  PTR_PTR_7ff6ce7c6b30 = (undefined *)&PTR_u_quest_7ff6ce75f270;
  PTR_DAT_7ff6ce7c6b38 = &DAT_7ff6ce7a5600;
  _DAT_7ff6ce7c6b40 = CONCAT44(uStack_24,1);
  pwRam00007ff6ce7c6b48 = L"EVENT_QUESTDISPOSE";
  _DAT_7ff6ce7c6b50 = CONCAT53(uStack_15,0x103f2);
  PTR_PTR_7ff6ce7c6b08 = (undefined *)&PTR_u_quest_7ff6ce75f250;
  PTR_DAT_7ff6ce7c6b10 = &DAT_7ff6ce7a5420;
  PTR_u_EVENT_QUESTCOMPLETE_7ff6ce7c6b20 = (undefined *)u_EVENT_QUESTCOMPLETE_7ff6ce78ad28;
  _DAT_7ff6ce7c6b68 = CONCAT44(uStack_24,6);
  PTR_PTR_7ff6ce7c6b58 = (undefined *)&PTR_u_skill_key_7ff6ce75f290;
  PTR_PTR_7ff6ce7c6b60 = (undefined *)&PTR_PTR_7ff6ce7a57e0;
  PTR_u_EVENT_USESKILLTONPC_7ff6ce7c6b70 = (undefined *)u_EVENT_USESKILLTONPC_7ff6ce78ad78;
  _DAT_7ff6ce7c6b78 = CONCAT53(uStack_15,0x103f3);
  PTR_PTR_7ff6ce7c6ba8 = (undefined *)&PTR_u_register_id_7ff6ce75f4f0;
  PTR_PTR_7ff6ce7c6b80 = (undefined *)&PTR_u_caster_npc_7ff6ce75f350;
  PTR_PTR_7ff6ce7c6b88 = (undefined *)&PTR_PTR_7ff6ce7a59c0;
  _DAT_7ff6ce7c6b90 = CONCAT44(uStack_24,0xd);
  pwRam00007ff6ce7c6b98 = L"EVENT_DEFENDNPCSKILL";
  _DAT_7ff6ce7c6ba0 = CONCAT53(uStack_15,0x103f4);
  _DAT_7ff6ce7c6bb8 = CONCAT44(uStack_24,2);
  _DAT_7ff6ce7c6bc8 = CONCAT53(uStack_15,0x103f5);
  PTR_PTR_7ff6ce7c6bb0 = (undefined *)&PTR_PTR_7ff6ce7a5ba0;
  PTR_PTR_7ff6ce7c6bd0 = (undefined *)&PTR_u_achievement_id_7ff6ce75f530;
  PTR_PTR_7ff6ce7c6bd8 = (undefined *)&PTR_PTR_7ff6ce7a5d80;
  _DAT_7ff6ce7c6be0 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7c6be8 = L"EVENT_COMPLETEREQUESTFROMCLIENT";
  _DAT_7ff6ce7c6bf0 = CONCAT53(uStack_15,0x103f6);
  _DAT_7ff6ce7c6c08 = CONCAT44(uStack_24,4);
  _DAT_7ff6ce7c6c18 = CONCAT53(uStack_15,0x103f7);
  PTR_u_EVENT_INCREMENTREGISTERFROMCLIEN_7ff6ce7c6bc0 =
       (undefined *)u_EVENT_INCREMENTREGISTERFROMCLIEN_7ff6ce78add0;
  PTR_PTR_7ff6ce7c6bf8 = (undefined *)&PTR_u_faction_7ff6ce75f570;
  PTR_PTR_7ff6ce7c6c20 = (undefined *)&PTR_u_dummy_7ff6ce75f5f0;
  PTR_PTR_7ff6ce7c6c28 = (undefined *)&PTR_PTR_7ff6ce7a6140;
  PTR_PTR_7ff6ce7c6c00 = (undefined *)&PTR_PTR_7ff6ce7a5f60;
  PTR_u_EVENT_PCLEVELUP_7ff6ce7c6c10 = (undefined *)u_EVENT_PCLEVELUP_7ff6ce78ae60;
  _DAT_7ff6ce7c6c30 = CONCAT44(uStack_24,1);
  pwRam00007ff6ce7c6c38 = L"EVENT_PCEXHAUSTION";
  _DAT_7ff6ce7c6c40 = CONCAT53(uStack_15,0x103f8);
  PTR_PTR_7ff6ce7c6c48 = (undefined *)&PTR_u_timeout_7ff6ce75f610;
  _DAT_7ff6ce7c6c58 = CONCAT44(uStack_24,2);
  _DAT_7ff6ce7c6c68 = CONCAT53(uStack_15,0x103f9);
  PTR_PTR_7ff6ce7c6c50 = (undefined *)&PTR_PTR_7ff6ce7a6320;
  _DAT_7ff6ce7c6ca8 = CONCAT44(uStack_24,6);
  _DAT_7ff6ce7c6cb8 = CONCAT53(uStack_15,0x103fb);
  PTR_u_EVENT_PCDEAD_7ff6ce7c6c60 = (undefined *)u_EVENT_PCDEAD_7ff6ce78aea8;
  PTR_PTR_7ff6ce7c6cc0 = (undefined *)&PTR_u_item_key_01_7ff6ce75f710;
  PTR_PTR_7ff6ce7c6cc8 = (undefined *)&PTR_PTR_7ff6ce7a66e0;
  _DAT_7ff6ce7c6cd0 = CONCAT44(uStack_24,0x17);
  pwRam00007ff6ce7c6cd8 = L"EVENT_DETACHPOSTATTACHMENT";
  _DAT_7ff6ce7c6ce0 = CONCAT53(uStack_15,0x103fc);
  _DAT_7ff6ce7c6cf8 = CONCAT44(uStack_24,1);
  _DAT_7ff6ce7c6d08 = CONCAT53(uStack_15,0x103fd);
  PTR_PTR_7ff6ce7c6c98 = (undefined *)&PTR_u_npc_key_7ff6ce75f650;
  PTR_PTR_7ff6ce7c6ca0 = (undefined *)&PTR_PTR_7ff6ce7a6500;
  PTR_PTR_7ff6ce7c6d10 = (undefined *)&PTR_u_env2_key_7ff6ce75fa10;
  PTR_PTR_7ff6ce7c6d18 = (undefined *)&PTR_PTR_7ff6ce7a6aa0;
  PTR_u_EVENT_EXCHANGEFACTIONSCORE_7ff6ce7c6cb0 =
       (undefined *)u_EVENT_EXCHANGEFACTIONSCORE_7ff6ce78aec8;
  _DAT_7ff6ce7c6d20 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7c6d28 = L"EVENT_MANIPULATEENV2";
  PTR_PTR_7ff6ce7c6ce8 = (undefined *)&PTR_u_teleport_7ff6ce75f9f0;
  PTR_DAT_7ff6ce7c6cf0 = &DAT_7ff6ce7a68c0;
  _DAT_7ff6ce7c6d30 = CONCAT53(uStack_15,0x103fe);
  PTR_u_EVENT_TELEPORT_7ff6ce7c6d00 = (undefined *)u_EVENT_TELEPORT_7ff6ce78af38;
  PTR_PTR_7ff6ce7c6d38 = (undefined *)&PTR_u_duel_type_7ff6ce75fa50;
  PTR_PTR_7ff6ce7c6d40 = (undefined *)&PTR_PTR_7ff6ce7a6c80;
  _DAT_7ff6ce7c6d48 = CONCAT44(uStack_24,4);
  _DAT_7ff6ce7c6d58 = CONCAT53(uStack_15,0x103ff);
  PTR_u_EVENT_DUELRESULT_7ff6ce7c6d50 = (undefined *)u_EVENT_DUELRESULT_7ff6ce78af88;
  PTR_PTR_7ff6ce7c6d60 = (undefined *)&PTR_u_target_pcdbid_7ff6ce75fad0;
  PTR_PTR_7ff6ce7c6d68 = (undefined *)&PTR_PTR_7ff6ce7a6e60;
  _DAT_7ff6ce7c6d70 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7c6d78 = L"EVENT_HELPRESTORATION";
  _DAT_7ff6ce7c6d80 = CONCAT53(uStack_15,0x10400);
  _DAT_7ff6ce7c6d98 = CONCAT44(uStack_24,2);
  _DAT_7ff6ce7c6da8 = CONCAT53(uStack_15,0x10401);
  PTR_PTR_7ff6ce7c6d88 = (undefined *)&PTR_u_target_pcdbid_7ff6ce75fb10;
  PTR_PTR_7ff6ce7c6db0 = (undefined *)&PTR_u_npc_key_7ff6ce75fb50;
  PTR_PTR_7ff6ce7c6db8 = (undefined *)&PTR_PTR_7ff6ce7a7220;
  _DAT_7ff6ce7c6dc0 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7c6dc8 = L"EVENT_GETCONTRIBUTIONSCORE";
  _DAT_7ff6ce7c6dd0 = CONCAT53(uStack_15,0x10402);
  _DAT_7ff6ce7c6de8 = CONCAT44(uStack_24,2);
  _DAT_7ff6ce7c6df8 = CONCAT53(uStack_15,0x10403);
  PTR_PTR_7ff6ce7c6d90 = (undefined *)&PTR_PTR_7ff6ce7a7040;
  PTR_u_EVENT_HELPRESURRECT_7ff6ce7c6da0 = (undefined *)u_EVENT_HELPRESURRECT_7ff6ce78afe0;
  PTR_PTR_7ff6ce7c6e00 = (undefined *)&PTR_u_party_battle_type_7ff6ce75fbd0;
  PTR_PTR_7ff6ce7c6e08 = (undefined *)&PTR_PTR_7ff6ce7a75e0;
  PTR_PTR_7ff6ce7c6dd8 = (undefined *)&PTR_u_env2_7ff6ce75fb90;
  _DAT_7ff6ce7c6e10 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7c6e18 = L"EVENT_PARTYBATTLERESULT";
  _DAT_7ff6ce7c6e20 = CONCAT53(uStack_15,0x10404);
  PTR_PTR_7ff6ce7c6de0 = (undefined *)&PTR_PTR_7ff6ce7a7400;
  PTR_u_EVENT_GIVEFACTIONSCORETOREFINER_7ff6ce7c6df0 =
       (undefined *)u_EVENT_GIVEFACTIONSCORETOREFINER_7ff6ce78b040;
  _DAT_7ff6ce7c6e38 = CONCAT44(uStack_24,1);
  _DAT_7ff6ce7c6e48 = CONCAT53(uStack_15,0x10405);
  PTR_PTR_7ff6ce7c6e28 = (undefined *)&PTR_u_finished_floor_7ff6ce75fc10;
  PTR_PTR_7ff6ce7c6e30 = (undefined *)&PTR_PTR_7ff6ce7a77c0;
  PTR_PTR_7ff6ce7c6e50 = (undefined *)&PTR_u_field_play_point_7ff6ce75fc30;
  PTR_PTR_7ff6ce7c6e58 = (undefined *)&PTR_PTR_7ff6ce7a79a0;
  _DAT_7ff6ce7c6e60 = CONCAT44(uStack_24,1);
  pwRam00007ff6ce7c6e68 = L"EVENT_GETFIELDPLAYPOINT";
  _DAT_7ff6ce7c6e70 = CONCAT53(uStack_15,0x10406);
  _DAT_7ff6ce7c6e88 = CONCAT44(uStack_24,1);
  _DAT_7ff6ce7c6e98 = CONCAT53(uStack_15,0x10407);
  PTR_u_EVENT_DUELBOTCHALLENGEATTRACTION_7ff6ce7c6e40 =
       (undefined *)u_EVENT_DUELBOTCHALLENGEATTRACTION_7ff6ce78b0b0;
  PTR_PTR_7ff6ce7c7940 = (undefined *)&PTR_u_seed_item_before_key_7ff6ce75fc70;
  PTR_PTR_7ff6ce7c7948 = (undefined *)&PTR_PTR_7ff6ce7a7d60;
  _DAT_7ff6ce7c7950 = CONCAT44(uStack_24,6);
  pwRam00007ff6ce7c7958 = L"EVENT_GROWTHITEM";
  _DAT_7ff6ce7c7960 = CONCAT53(uStack_15,0x1044c);
  _DAT_7ff6ce7c7978 = CONCAT44(uStack_24,6);
  _DAT_7ff6ce7c7988 = CONCAT53(uStack_15,0x1044d);
  PTR_PTR_7ff6ce7c6e78 = (undefined *)&PTR_u_skill_training_room_subject_id_7ff6ce75fc50;
  PTR_PTR_7ff6ce7c6e80 = (undefined *)&PTR_PTR_7ff6ce7a7b80;
  PTR_u_EVENT_SKILLTRANINGSUBJECTCOMPLET_7ff6ce7c6e90 =
       (undefined *)u_EVENT_SKILLTRANINGSUBJECTCOMPLET_7ff6ce78b130;
  PTR_PTR_7ff6ce7c7968 = (undefined *)&PTR_u_seed_item_before_key_7ff6ce75fd30;
  PTR_PTR_7ff6ce7c7970 = (undefined *)&PTR_PTR_7ff6ce7a7f40;
  PTR_u_EVENT_AWAKENINGITEM_7ff6ce7c7980 = (undefined *)u_EVENT_AWAKENINGITEM_7ff6ce78b1a0;
  PTR_PTR_7ff6ce7c7990 = (undefined *)&PTR_u_primary_item_key_7ff6ce75fdf0;
  PTR_PTR_7ff6ce7c7998 = (undefined *)&PTR_PTR_7ff6ce7a8120;
  _DAT_7ff6ce7c79a0 = CONCAT44(uStack_24,5);
  pwRam00007ff6ce7c79a8 = L"EVENT_ATTACHEQUIPGEMPIECE";
  _DAT_7ff6ce7c79b0 = CONCAT53(uStack_15,0x1044e);
  _DAT_7ff6ce7c79c8 = CONCAT44(uStack_24,0x15);
  _DAT_7ff6ce7c79d8 = CONCAT53(uStack_15,0x1044f);
  PTR_PTR_7ff6ce7c79b8 = (undefined *)&PTR_u_result_01_7ff6ce75fe90;
  PTR_PTR_7ff6ce7c79c0 = (undefined *)&PTR_PTR_7ff6ce7a8300;
  PTR_u_EVENT_DECOMPOSEITEM_7ff6ce7c79d0 = (undefined *)u_EVENT_DECOMPOSEITEM_7ff6ce78b200;
  PTR_PTR_7ff6ce7c79e0 = (undefined *)&PTR_u_weapon_item_key_7ff6ce760130;
  PTR_DAT_7ff6ce7c79e8 = &DAT_7ff6ce7a84e0;
  _DAT_7ff6ce7c79f0 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7c79f8 = L"EVENT_ATTACHGEMTOWEAPON";
  _DAT_7ff6ce7c7a00 = CONCAT53(uStack_15,0x10450);
  _DAT_7ff6ce7c7a18 = CONCAT44(uStack_24,0x16);
  _DAT_7ff6ce7c7a28 = CONCAT53(uStack_15,0x10451);
  PTR_PTR_7ff6ce7c7a30 = (undefined *)&PTR_u_item_key_7ff6ce760430;
  PTR_DAT_7ff6ce7c7a38 = &DAT_7ff6ce7a88a0;
  _DAT_7ff6ce7c7a40 = CONCAT44(uStack_24,1);
  pwRam00007ff6ce7c7a48 = L"EVENT_ZERODURABILITY";
  PTR_PTR_7ff6ce7c7a08 = (undefined *)&PTR_u_result_01_7ff6ce760170;
  _DAT_7ff6ce7c7a50 = CONCAT53(uStack_15,0x10452);
  PTR_PTR_7ff6ce7c7a10 = (undefined *)&PTR_PTR_7ff6ce7a86c0;
  PTR_u_EVENT_TRANSFORMITEM_7ff6ce7c7a20 = (undefined *)u_EVENT_TRANSFORMITEM_7ff6ce78b258;
  _DAT_7ff6ce7c7a68 = CONCAT44(uStack_24,3);
  PTR_PTR_7ff6ce7c7a58 = (undefined *)&PTR_u_item_key_7ff6ce760450;
  PTR_PTR_7ff6ce7c7a60 = (undefined *)&PTR_PTR_7ff6ce7a8a80;
  PTR_u_EVENT_REPAIRITEM_7ff6ce7c7a70 = (undefined *)u_EVENT_REPAIRITEM_7ff6ce78b2b0;
  _DAT_7ff6ce7c7a78 = CONCAT53(uStack_15,0x10453);
  PTR_PTR_7ff6ce7ce6c8 = (undefined *)&PTR_u_worldId_7ff6ce760550;
  PTR_PTR_7ff6ce7ce6d0 = (undefined *)&PTR_PTR_7ff6ce7a8e40;
  PTR_PTR_7ff6ce7c7a80 = (undefined *)&PTR_u_escrow_id_7ff6ce7604b0;
  PTR_PTR_7ff6ce7c7a88 = (undefined *)&PTR_PTR_7ff6ce7a8c60;
  _DAT_7ff6ce7c7a90 = CONCAT44(uStack_24,5);
  pwRam00007ff6ce7c7a98 = L"EVENT_COMPLETETAKEREWARD";
  _DAT_7ff6ce7c7aa0 = CONCAT53(uStack_15,0x10454);
  _DAT_7ff6ce7ce6d8 = CONCAT44(uStack_24,0xf);
  _DAT_7ff6ce7ce6e8 = CONCAT53(uStack_15,0x709);
  PTR_u_EVENT_PCLOGIN_7ff6ce7ce6e0 = (undefined *)u_EVENT_PCLOGIN_7ff6ce78b310;
  PTR_PTR_7ff6ce7ce6f0 = (undefined *)&PTR_u_worldId_7ff6ce760730;
  PTR_PTR_7ff6ce7ce6f8 = (undefined *)&PTR_PTR_7ff6ce7a9020;
  _DAT_7ff6ce7ce700 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7ce708 = L"EVENT_PCLOGOUT";
  _DAT_7ff6ce7ce710 = CONCAT53(uStack_15,0x70a);
  _DAT_7ff6ce7ce728 = CONCAT44(uStack_24,1);
  _DAT_7ff6ce7ce738 = CONCAT53(uStack_15,0x70b);
  PTR_PTR_7ff6ce7ce718 = (undefined *)&PTR_u_dummy_7ff6ce760770;
  PTR_PTR_7ff6ce7ce720 = (undefined *)&PTR_PTR_7ff6ce7a9200;
  PTR_PTR_7ff6ce7ce740 = (undefined *)&PTR_u_disconnected_all_7ff6ce760790;
  PTR_PTR_7ff6ce7ce748 = (undefined *)&PTR_PTR_7ff6ce7a93e0;
  PTR_u_EVENT_CLUSTERCONNECTED_7ff6ce7ce730 = (undefined *)u_EVENT_CLUSTERCONNECTED_7ff6ce78b350;
  _DAT_7ff6ce7ce750 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7ce758 = L"EVENT_CLUSTERDISCONNECTED";
  _DAT_7ff6ce7ce760 = CONCAT53(uStack_15,0x70c);
  PTR_PTR_7ff6ce7ce768 = (undefined *)&PTR_u_dummy_7ff6ce7607d0;
  _DAT_7ff6ce7ce778 = CONCAT44(uStack_24,1);
  _DAT_7ff6ce7ce788 = CONCAT53(uStack_15,0x70d);
  PTR_PTR_7ff6ce7ce770 = (undefined *)&PTR_PTR_7ff6ce7a95c0;
  PTR_u_EVENT_DAEMONSTART_7ff6ce7ce780 = (undefined *)u_EVENT_DAEMONSTART_7ff6ce78b3b8;
  PTR_PTR_7ff6ce7ce790 = (undefined *)&PTR_u_dummy_7ff6ce7607f0;
  PTR_PTR_7ff6ce7ce798 = (undefined *)&PTR_PTR_7ff6ce7a97a0;
  _DAT_7ff6ce7ce7a0 = CONCAT44(uStack_24,1);
  pwRam00007ff6ce7ce7a8 = L"EVENT_DAEMONSTOP";
  _DAT_7ff6ce7ce7b0 = CONCAT53(uStack_15,0x70e);
  _DAT_7ff6ce7ce7c8 = CONCAT44(uStack_24,1);
  _DAT_7ff6ce7ce7d8 = CONCAT53(uStack_15,0x70f);
  _DAT_7ff6ce7cf678 = CONCAT44(uStack_24,2);
  _DAT_7ff6ce7cf688 = CONCAT53(uStack_15,0x1076d);
  PTR_PTR_7ff6ce7ce7b8 = (undefined *)&PTR_u_logined_7ff6ce760810;
  PTR_PTR_7ff6ce7ce7c0 = (undefined *)&PTR_PTR_7ff6ce7a9980;
  PTR_PTR_7ff6ce7cf690 = (undefined *)&PTR_u_register_id_7ff6ce760870;
  PTR_PTR_7ff6ce7cf698 = (undefined *)&PTR_PTR_7ff6ce7a9d40;
  _DAT_7ff6ce7cf6a0 = CONCAT44(uStack_24,2);
  pwRam00007ff6ce7cf6a8 = L"EVENT_DEBUGCOMMANDSETREGISTER";
  PTR_u_EVENT_PCISLOGINED_7ff6ce7ce7d0 = (undefined *)u_EVENT_PCISLOGINED_7ff6ce78b408;
  _DAT_7ff6ce7cf6b0 = CONCAT53(uStack_15,0x1076e);
  PTR_PTR_7ff6ce7cf668 = (undefined *)&PTR_u_register_id_7ff6ce760830;
  PTR_PTR_7ff6ce7cf670 = (undefined *)&PTR_PTR_7ff6ce7a9b60;
  PTR_u_EVENT_DEBUGCOMMANDADDREGISTER_7ff6ce7cf680 =
       (undefined *)u_EVENT_DEBUGCOMMANDADDREGISTER_7ff6ce78b430;
  _DAT_7ff6ce7cf6c8 = CONCAT44(uStack_24,1);
  PTR_PTR_7ff6ce7cf6b8 = (undefined *)&PTR_u_achievement_id_7ff6ce7608b0;
  PTR_PTR_7ff6ce7cf6c0 = (undefined *)&PTR_PTR_7ff6ce7a9f20;
  _DAT_7ff6ce7cf6d8 = CONCAT53(uStack_15,0x1076f);
  PTR_u_EVENT_DEBUGCOMMANDDELETEACHIEVEM_7ff6ce7cf6d0 =
       (undefined *)u_EVENT_DEBUGCOMMANDDELETEACHIEVEM_7ff6ce78b4b0;
  PTR_PTR_7ff6ce7cf6e0 = (undefined *)&PTR_u_dummy_7ff6ce7608d0;
  PTR_PTR_7ff6ce7cf6e8 = (undefined *)&PTR_PTR_7ff6ce7aa100;
  _DAT_7ff6ce7cf6f0 = CONCAT44(uStack_24,1);
  pwRam00007ff6ce7cf6f8 = L"EVENT_DEBUGCOMMANDDELETEALL";
  _DAT_7ff6ce7cf700 = CONCAT53(uStack_15,0x10770);
  return;
}



// ===== sub_154E0  AchievementPcLoginEvent_Destroy  size=23 =====

undefined8 * AchievementPcLoginEvent_Destroy(undefined8 *param_1)

{
  AchievementPcLoginEvent_Destroy(param_1);
  return param_1;
}


