// #### module: AchievementEventManager.cpp   (19 functions) ####

// ===== sub_07040  AchievementEventThread_Shutdown  size=476 =====

void AchievementEventThread_Shutdown(longlong param_1)

{
  undefined8 *puVar1;
  longlong *plVar2;
  void *pvVar3;
  longlong lVar4;
  undefined8 *puVar5;
  
  if ((DAT_7ff6ce7b7990 != 0) && (*(uint **)(DAT_7ff6ce7b7990 + 0x18) != (uint *)0x0)) {
    ThreadManager_Stop(*(uint **)(DAT_7ff6ce7b7990 + 0x18),*(longlong *)(param_1 + 0xa0),2000,'\x01'
                       ,'\x01');
  }
  AchievementEventThread_ProcessEvents(param_1);
  lVar4 = *(longlong *)(param_1 + 0x100) - *(longlong *)(param_1 + 0xf8) >> 3;
  if (*(longlong *)(param_1 + 200) != lVar4) {
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0x58,
             (ushort *)L"== CRASH == [event-thread], invalid pc count, pcmap:%d, density:%d",
             *(longlong *)(param_1 + 200),lVar4);
    Assert_FailW((ushort *)L"AchievementEventManager.cpp",0x58,
                 (ushort *)L"== CRASH == [event-thread], invalid pc count, pcmap:%d, density:%d",
                 *(undefined8 *)(param_1 + 200),
                 *(longlong *)(param_1 + 0x100) - *(longlong *)(param_1 + 0xf8) >> 3);
  }
  if (*(longlong *)(param_1 + 0xf8) != *(longlong *)(param_1 + 0x100)) {
    _time64((__time64_t *)0x0);
    puVar1 = *(undefined8 **)(param_1 + 0x100);
    for (puVar5 = *(undefined8 **)(param_1 + 0xf8); puVar5 != puVar1; puVar5 = puVar5 + 1) {
      plVar2 = (longlong *)*puVar5;
      AchievementEventThread_FlushPc(param_1,(longlong)plVar2,'\0');
      TimerQueue_Remove(param_1 + 0x128,plVar2);
      RefCnt_Release(plVar2,L"AchievementEventManager.cpp",0x67);
    }
  }
  AchievementEventManager_ClearPcMap(param_1 + 0xb8);
  pvVar3 = *(void **)(param_1 + 0xd8);
  if (pvVar3 != *(void **)(param_1 + 0xe0)) {
    memmove(pvVar3,*(void **)(param_1 + 0xe0),0);
    *(void **)(param_1 + 0xe0) = pvVar3;
  }
  pvVar3 = *(void **)(param_1 + 0xf8);
  if (pvVar3 != *(void **)(param_1 + 0x100)) {
    memmove(pvVar3,*(void **)(param_1 + 0x100),0);
    *(void **)(param_1 + 0x100) = pvVar3;
  }
  return;
}



// ===== sub_07220  AchievementEventThread_Run  size=366 =====

void AchievementEventThread_Run(longlong param_1)

{
  char cVar1;
  longlong *plVar2;
  DWORD DVar3;
  DWORD DVar4;
  int iVar5;
  longlong *plVar6;
  undefined8 uVar7;
  undefined1 local_48 [8];
  longlong *local_40;
  undefined8 local_38;
  
  LogBuffer_InitTLS();
  PacketBuffer_TLS_Init();
  DVar3 = 100;
  cVar1 = *(char *)(param_1 + 0x28);
  while (cVar1 != '\0') {
    iVar5 = *(int *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x54);
    _time64((__time64_t *)0x0);
    if (*(HANDLE *)(param_1 + 0x98) != (HANDLE)0x0) {
      WaitForSingleObject(*(HANDLE *)(param_1 + 0x98),DVar3);
    }
    *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(*(longlong *)(param_1 + 0x20) + 0x18);
    DVar3 = timeGetTime();
    AchievementEventThread_ProcessEvents(param_1);
    TimerQueue_Update(param_1 + 0x128,(longlong)local_48);
    plVar6 = local_40;
    uVar7 = local_38;
    while (plVar6 != (longlong *)0x0) {
      plVar6[5] = 0;
      plVar2 = (longlong *)plVar6[4];
      plVar6[4] = 0;
      *(undefined4 *)(plVar6 + 6) = 0xffffffff;
      if (plVar2 == (longlong *)0x0) {
        uVar7 = 0;
      }
      local_38 = uVar7;
      (**(code **)(*plVar6 + 0x40))(plVar6);
      AchievementEventThread_FlushPc(param_1,(longlong)plVar6,'\x01');
      TimerQueue_Add(param_1 + 0x128,iVar5,(longlong)plVar6);
      RefCnt_Release(plVar6,L"AchievementEventManager.cpp",0x90);
      plVar6 = plVar2;
    }
    local_40 = plVar6;
    DVar4 = timeGetTime();
    iVar5 = DVar4 - DVar3;
    if (iVar5 < 0) {
      iVar5 = 0;
    }
    DVar3 = 100 - iVar5;
    if ((int)DVar3 < 0) {
      DVar3 = 0;
    }
    cVar1 = *(char *)(param_1 + 0x28);
  }
  return;
}



// ===== sub_07390  AchievementEventThread_LoadPc  size=940 =====

ulonglong AchievementEventThread_LoadPc(longlong param_1,longlong param_2)

{
  char cVar1;
  longlong lVar2;
  uint uVar3;
  longlong *plVar4;
  ulonglong extraout_RAX;
  longlong *plVar5;
  longlong *plVar6;
  longlong **pplVar7;
  ulonglong uVar8;
  int iVar9;
  longlong *local_res8;
  longlong local_res10;
  longlong *local_res18 [2];
  undefined8 in_stack_ffffffffffffffa0;
  longlong lVar10;
  undefined4 uVar11;
  longlong local_48 [2];
  
  uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
  local_res10 = param_2;
  lVar2 = *(longlong *)(param_2 + 0x40);
  plVar6 = (longlong *)(*(longlong **)(param_1 + 0xc0))[1];
  cVar1 = *(char *)((longlong)plVar6 + 0x29);
  local_res8 = *(longlong **)(param_1 + 0xc0);
  while (cVar1 == '\0') {
    if (plVar6[3] < lVar2) {
      plVar4 = (longlong *)plVar6[2];
      plVar6 = local_res8;
    }
    else {
      plVar4 = (longlong *)*plVar6;
    }
    local_res8 = plVar6;
    plVar6 = plVar4;
    cVar1 = *(char *)((longlong)plVar4 + 0x29);
  }
  if ((local_res8 == *(longlong **)(param_1 + 0xc0)) || (lVar2 < local_res8[3])) {
    local_res18[0] = *(longlong **)(param_1 + 0xc0);
    pplVar7 = local_res18;
  }
  else {
    pplVar7 = &local_res8;
  }
  plVar6 = *pplVar7;
  if (plVar6 != *(longlong **)(param_1 + 0xc0)) {
    lVar10 = param_2 + 0xd2;
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0xa4,
             (ushort *)
             L"[event-thread], invalid pc found; remove old pc, old-pcdbid:0x%I64x, old-pcname:%s, pcdbid:0x%I64x, pcname:%s"
             ,*(undefined8 *)(plVar6[4] + 0x40),plVar6[4] + 0xd2,lVar2,lVar10);
    uVar11 = (undefined4)((ulonglong)lVar10 >> 0x20);
    AchievementEventThread_UnloadPc(param_1,(longlong *)plVar6[4]);
  }
  iVar9 = 0;
  uVar8 = (ulonglong)*(ushort *)(param_1 + 0xb0);
  if (*(longlong *)(param_1 + 0xe0) - *(longlong *)(param_1 + 0xd8) >> 3 != 0) {
    lVar2 = *(longlong *)(param_1 + 0xd8);
    do {
      *(int *)(param_1 + 0x118) = *(int *)(param_1 + 0x118) + 1;
      uVar3 = *(uint *)(param_1 + 0x118);
      if ((ulonglong)(*(longlong *)(param_1 + 0xe0) - lVar2 >> 3) <=
          (ulonglong)*(uint *)(param_1 + 0x118)) {
        uVar3 = 1;
      }
      *(uint *)(param_1 + 0x118) = uVar3;
      if (*(longlong *)(lVar2 + (ulonglong)uVar3 * 8) == 0) {
        uVar8 = (ulonglong)CONCAT42(*(undefined4 *)(param_1 + 0x118),*(ushort *)(param_1 + 0xb0));
        break;
      }
      iVar9 = iVar9 + 1;
    } while ((ulonglong)(longlong)iVar9 < (ulonglong)(*(longlong *)(param_1 + 0xe0) - lVar2 >> 3));
  }
  if (uVar8 >> 0x10 == 0) {
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0xbf,
             (ushort *)
             L"[event-thread], cannot make pc id; sparse index full, pcdbid:0x%I64x, pcname:%s, pc-map:%d, density:%d"
             ,*(undefined8 *)(param_2 + 0x40),param_2 + 0xd2,*(undefined8 *)(param_1 + 200),
             *(longlong *)(param_1 + 0x100) - *(longlong *)(param_1 + 0xf8) >> 3);
    return extraout_RAX & 0xffffffffffffff00;
  }
  lVar2 = *(longlong *)(param_2 + 0x40);
  plVar6 = (longlong *)(*(longlong **)(param_1 + 0xc0))[1];
  cVar1 = *(char *)((longlong)plVar6 + 0x29);
  plVar4 = *(longlong **)(param_1 + 0xc0);
  while (cVar1 == '\0') {
    if (plVar6[3] < lVar2) {
      plVar5 = (longlong *)plVar6[2];
      plVar6 = plVar4;
    }
    else {
      plVar5 = (longlong *)*plVar6;
    }
    plVar4 = plVar6;
    plVar6 = plVar5;
    cVar1 = *(char *)((longlong)plVar5 + 0x29);
  }
  if ((plVar4 == *(longlong **)(param_1 + 0xc0)) || (lVar2 < plVar4[3])) {
    local_48[1] = 0;
    local_48[0] = lVar2;
    plVar6 = RedBlackTree_NodeConstructorB(param_1 + 0xb8,local_48);
    RedBlackTree_InsertHint(param_1 + 0xb8,&local_res8,plVar4,plVar6);
    plVar4 = local_res8;
  }
  plVar4[4] = param_2;
  *(longlong *)(*(longlong *)(param_1 + 0xd8) + (uVar8 >> 0x10) * 8) = param_2;
  plVar6 = *(longlong **)(param_1 + 0x100);
  if ((&local_res10 < plVar6) && (plVar4 = *(longlong **)(param_1 + 0xf8), plVar4 <= &local_res10))
  {
    if (plVar6 == *(longlong **)(param_1 + 0x108)) {
      Vector_Reserve8((longlong *)(param_1 + 0xf8));
    }
    if (*(undefined8 **)(param_1 + 0x100) != (undefined8 *)0x0) {
      **(undefined8 **)(param_1 + 0x100) =
           *(undefined8 *)
            (*(longlong *)(param_1 + 0xf8) +
            ((longlong)local_res18 + (-8 - (longlong)plVar4) >> 3) * 8);
    }
  }
  else {
    if (plVar6 == *(longlong **)(param_1 + 0x108)) {
      Vector_Reserve8((longlong *)(param_1 + 0xf8));
    }
    if (*(longlong **)(param_1 + 0x100) != (longlong *)0x0) {
      **(longlong **)(param_1 + 0x100) = param_2;
    }
  }
  *(longlong *)(param_1 + 0x100) = *(longlong *)(param_1 + 0x100) + 8;
  *(ulonglong *)(param_2 + 0x58) = uVar8;
  *(int *)(param_2 + 0x60) =
       (int)(*(longlong *)(param_1 + 0x100) - *(longlong *)(param_1 + 0xf8) >> 3) + -1;
  TimerQueue_Add(param_1 + 0x128,*(int *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x54),param_2);
  LogWrite(1,(ushort *)L"AchievementEventManager.cpp",0xce,
           (ushort *)
           L"[pc], pc load success, tid:%I64d, pcdbid:0x%I64x, pcname:%s, cluster-id:%d, hint:0x%I64x"
           ,*(undefined8 *)(param_2 + 0x38),*(undefined8 *)(param_2 + 0x40),param_2 + 0xd2,
           CONCAT44(uVar11,(int)*(short *)(param_2 + 0xcc)),uVar8);
  return 1;
}



// ===== sub_07740  AchievementEventThread_UnloadPc  size=660 =====

void AchievementEventThread_UnloadPc(longlong param_1,longlong *param_2)

{
  uint uVar1;
  ulonglong uVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong lVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  longlong local_res8;
  undefined8 in_stack_ffffffffffffffe0;
  undefined4 uVar8;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
  local_res8 = param_2[8];
  lVar4 = AchievementEventManager_ErasePcMapEntry(param_1 + 0xb8,&local_res8);
  if (lVar4 == 0) {
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0xd7,
             (ushort *)
             L"[event-thread], cannot remove pc; cannot find pc from pcmap, pcdbid:0x%I64x, pcname:%s"
             ,param_2[8],(longlong)param_2 + 0xd2);
  }
  uVar2 = param_2[0xb];
  uVar1 = *(uint *)(param_2 + 0xc);
  uVar7 = (ulonglong)uVar1;
  uVar6 = uVar2 >> 0x10;
  plVar3 = *(longlong **)(*(longlong *)(param_1 + 0xd8) + uVar6 * 8);
  if (param_2 == plVar3) {
    *(undefined8 *)(*(longlong *)(param_1 + 0xd8) + uVar6 * 8) = 0;
  }
  else if (plVar3 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0xe5,
             (ushort *)
             L"[event-thread], cannot remove pc; cannot find pc from sparse map (already NULL), pcdbid:0x%I64x, pcname:%s"
             ,param_2[8],(longlong)param_2 + 0xd2);
  }
  else {
    lVar4 = (longlong)plVar3 + 0xd2;
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0xe1,
             (ushort *)
             L"[event-thread], cannot remove pc; cannot find pc from sparse map (other pc), pcdbid:0x%I64x, pcname:%s, sparse-pcdbid:0x%I64x, sparse-pcname:%s"
             ,param_2[8],(longlong)param_2 + 0xd2,plVar3[8],lVar4);
    uVar8 = (undefined4)((ulonglong)lVar4 >> 0x20);
  }
  lVar4 = *(longlong *)(param_1 + 0xf8);
  plVar3 = *(longlong **)(lVar4 + uVar7 * 8);
  if (param_2 == plVar3) {
    lVar5 = *(longlong *)(param_1 + 0x100) - lVar4 >> 3;
    if (lVar5 == 0) {
      PointerVector_Clear((undefined8 *)(param_1 + 0xf8));
    }
    else {
      *(undefined8 *)(lVar4 + uVar7 * 8) = *(undefined8 *)(lVar4 + (ulonglong)((int)lVar5 - 1) * 8);
      *(uint *)(*(longlong *)(*(longlong *)(param_1 + 0xf8) + uVar7 * 8) + 0x60) = uVar1;
      if (*(longlong *)(param_1 + 0xf8) != *(longlong *)(param_1 + 0x100)) {
        *(longlong *)(param_1 + 0x100) = *(longlong *)(param_1 + 0x100) + -8;
      }
    }
  }
  else if (plVar3 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0xf6,
             (ushort *)
             L"[event-thread], cannot remove pc; cannot find pc from density map (already NULL), pcdbid:0x%I64x, pcname:%s"
             ,param_2[8],(longlong)param_2 + 0xd2);
  }
  else {
    lVar4 = (longlong)plVar3 + 0xd2;
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0xf2,
             (ushort *)
             L"[event-thread], cannot remove pc; cannot find pc from density map (other pc), pcdbid:0x%I64x, pcname:%s, density-pcdbid:0x%I64x, density-pcname:%s"
             ,param_2[8],(longlong)param_2 + 0xd2,plVar3[8],lVar4);
    uVar8 = (undefined4)((ulonglong)lVar4 >> 0x20);
  }
  AchievementEventManager_UnregisterPc(*(LPCRITICAL_SECTION *)(param_1 + 0xa8),(longlong)param_2);
  TimerQueue_Remove(param_1 + 0x128,param_2);
  LogWrite(1,(ushort *)L"AchievementEventManager.cpp",0x10a,
           (ushort *)
           L"[pc], pc unload success, tid:%I64d, pcdbid:0x%I64x, pcname:%s, cluster-id:%d, hint:0x%I64x"
           ,param_2[7],param_2[8],(longlong)param_2 + 0xd2,
           CONCAT44(uVar8,(int)*(short *)((longlong)param_2 + 0xcc)),uVar2);
  RefCnt_Release(param_2,L"AchievementEventManager.cpp",0x10c);
  return;
}



// ===== sub_079E0  AchievementEventManager_FindPc  size=170 =====

longlong AchievementEventManager_FindPc(longlong param_1,longlong param_2,ulonglong param_3)

{
  char cVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 **ppuVar4;
  undefined8 *puVar5;
  ulonglong uVar6;
  undefined8 *local_res10 [2];
  undefined8 *local_res20;
  
  if (param_2 != 0) {
    if ((((0 < (longlong)param_3) &&
         (uVar6 = param_3 >> 0x10,
         uVar6 < (ulonglong)(*(longlong *)(param_1 + 0xe0) - *(longlong *)(param_1 + 0xd8) >> 3)))
        && (*(longlong *)(*(longlong *)(param_1 + 0xd8) + uVar6 * 8) != 0)) &&
       (lVar2 = *(longlong *)(*(longlong *)(param_1 + 0xd8) + uVar6 * 8),
       param_2 == *(longlong *)(lVar2 + 0x40))) {
      return lVar2;
    }
    puVar5 = (undefined8 *)(*(undefined8 **)(param_1 + 0xc0))[1];
    cVar1 = *(char *)((longlong)puVar5 + 0x29);
    local_res10[0] = *(undefined8 **)(param_1 + 0xc0);
    while (cVar1 == '\0') {
      if ((longlong)puVar5[3] < param_2) {
        puVar3 = (undefined8 *)puVar5[2];
        puVar5 = local_res10[0];
      }
      else {
        puVar3 = (undefined8 *)*puVar5;
      }
      local_res10[0] = puVar5;
      puVar5 = puVar3;
      cVar1 = *(char *)((longlong)puVar3 + 0x29);
    }
    if ((local_res10[0] == *(undefined8 **)(param_1 + 0xc0)) ||
       (param_2 < (longlong)local_res10[0][3])) {
      local_res20 = *(undefined8 **)(param_1 + 0xc0);
      ppuVar4 = &local_res20;
    }
    else {
      ppuVar4 = local_res10;
    }
    if (*ppuVar4 != *(undefined8 **)(param_1 + 0xc0)) {
      return (*ppuVar4)[4];
    }
  }
  return 0;
}



// ===== sub_07A90  AchievementEventThread_ProcessEvents  size=454 =====

void AchievementEventThread_ProcessEvents(longlong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  longlong lVar3;
  longlong *plVar4;
  ulonglong uVar5;
  longlong lVar6;
  
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
  lVar6 = *(longlong *)(param_1 + 0x58);
  if (lVar6 != 0) {
    if (*(longlong *)(param_1 + 0x78) == 0) {
      *(longlong *)(param_1 + 0x78) = lVar6;
    }
    else {
      *(longlong *)(*(longlong *)(param_1 + 0x80) + 8) = lVar6;
      **(undefined8 **)(param_1 + 0x58) = *(undefined8 *)(param_1 + 0x80);
    }
    *(undefined8 *)(param_1 + 0x80) = *(undefined8 *)(param_1 + 0x60);
    *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + *(int *)(param_1 + 0x68);
    *(undefined4 *)(param_1 + 0x68) = 0;
    *(undefined8 *)(param_1 + 0x58) = 0;
    *(undefined8 *)(param_1 + 0x60) = 0;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
  while( true ) {
    puVar1 = *(undefined8 **)(param_1 + 0x78);
    if (puVar1 == (undefined8 *)0x0) {
      return;
    }
    puVar2 = (undefined8 *)puVar1[1];
    *(undefined8 **)(param_1 + 0x78) = puVar2;
    if (puVar2 == (undefined8 *)0x0) {
      *(undefined8 *)(param_1 + 0x80) = 0;
      *(undefined4 *)(param_1 + 0x88) = 0;
    }
    else {
      *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + -1;
      *puVar2 = 0;
    }
    puVar1[1] = 0;
    *puVar1 = 0;
    plVar4 = (longlong *)((longlong)puVar1 - (longlong)*(int *)(param_1 + 0x90));
    if (plVar4 == (longlong *)0x0) break;
    uVar5 = plVar4[6];
    lVar6 = plVar4[5];
    lVar3 = AchievementEventManager_FindPc(param_1,lVar6,uVar5);
    if (lVar3 == 0) {
      if (*(char *)(plVar4[8] + 0x22) == '\0') {
        (**(code **)(*plVar4 + 0x20))(plVar4,param_1,0);
      }
      else {
        LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0x14f,
                 (ushort *)
                 L"[event-thread], cannot process event; invalid pc or event id, pcdbid:0x%I64x, event-id:%d, hint:0x%I64x"
                 ,lVar6,(int)(short)plVar4[7],uVar5);
      }
    }
    else if (*(longlong *)(lVar3 + 0x38) == plVar4[4]) {
      (**(code **)(*plVar4 + 0x20))(plVar4,param_1);
    }
    else if ((short)plVar4[7] == 0x709) {
      (**(code **)(*plVar4 + 0x20))(plVar4,param_1);
    }
    else {
      LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0x143,
               (ushort *)
               L"[event-thread], cannot process event; invalid tid, pcdbid:0x%I64x, event-id:%d, hint:0x%I64x, event-tid:%I64d, pc-tid:%I64d"
               ,lVar6,(int)(short)plVar4[7],uVar5,plVar4[4],*(longlong *)(lVar3 + 0x38));
    }
    RefCnt_Release(plVar4,L"AchievementEventManager.cpp",0x152);
  }
  return;
}



// ===== sub_07C60  AchievementEventThread_FlushPc  size=535 =====

void AchievementEventThread_FlushPc(longlong param_1,longlong param_2,char param_3)

{
  ulonglong *puVar1;
  ulonglong *puVar2;
  ulonglong *puVar3;
  wchar_t *pwVar4;
  void *pvVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong *puVar11;
  wchar_t *pwVar12;
  ulonglong *puVar13;
  
  puVar1 = (ulonglong *)(param_1 + 0x1a0);
  pvVar5 = (void *)*puVar1;
  if (pvVar5 != *(void **)(param_1 + 0x1a8)) {
    memmove(pvVar5,*(void **)(param_1 + 0x1a8),0);
    *(void **)(param_1 + 0x1a8) = pvVar5;
  }
  puVar2 = (ulonglong *)(param_1 + 0x1c0);
  pvVar5 = (void *)*puVar2;
  if (pvVar5 != *(void **)(param_1 + 0x1c8)) {
    memmove(pvVar5,*(void **)(param_1 + 0x1c8),0);
    *(void **)(param_1 + 0x1c8) = pvVar5;
  }
  puVar3 = (ulonglong *)(param_1 + 0x1e0);
  pvVar5 = (void *)*puVar3;
  if (pvVar5 != *(void **)(param_1 + 0x1e8)) {
    memmove(pvVar5,*(void **)(param_1 + 0x1e8),0);
    *(void **)(param_1 + 0x1e8) = pvVar5;
  }
  pwVar4 = (wchar_t *)(param_1 + 0x200);
  pvVar5 = *(void **)pwVar4;
  if (pvVar5 != *(void **)(param_1 + 0x208)) {
    memmove(pvVar5,*(void **)(param_1 + 0x208),0);
    *(void **)(param_1 + 0x208) = pvVar5;
  }
  puVar11 = (ulonglong *)(param_1 + 0x220);
  pvVar5 = (void *)*puVar11;
  if (pvVar5 != *(void **)(param_1 + 0x228)) {
    memmove(pvVar5,*(void **)(param_1 + 0x228),0);
    *(void **)(param_1 + 0x228) = pvVar5;
  }
  Pc_CollectRegisterChanges(param_2,puVar1,puVar2);
  pwVar12 = pwVar4;
  puVar13 = puVar11;
  Pc_CollectAchievementChanges(param_2,puVar3,(ulonglong *)pwVar4,puVar11);
  uVar6 = AchievementDB_InsertRegisters(*(undefined8 *)(param_2 + 0x40),puVar1,pwVar12,puVar13);
  uVar7 = AchievementDB_UpdateRegisters(*(undefined8 *)(param_2 + 0x40),puVar2,pwVar12,puVar13);
  uVar8 = AchievementDB_InsertCompleted(*(undefined8 *)(param_2 + 0x40),puVar3,pwVar12,puVar13);
  uVar9 = AchievementDB_UpdateCompleted
                    (*(undefined8 *)(param_2 + 0x40),(ulonglong *)pwVar4,pwVar12,puVar13);
  uVar10 = AchievementDB_UpdateTakeStepReward
                     (*(undefined8 *)(param_2 + 0x40),puVar11,pwVar12,puVar13);
  *(bool *)(param_2 + 0xce) = (char)uVar6 == '\0' || (char)uVar7 == '\0';
  *(bool *)(param_2 + 0xcf) = (char)uVar8 == '\0' || (char)uVar9 == '\0';
  *(bool *)(param_2 + 0xd0) = (char)uVar10 == '\0';
  if (param_3 != '\0') {
    AchievementSessionHandler_OnCompleteList
              (param_2,(longlong *)puVar1,(longlong *)puVar2,(longlong *)puVar3,(longlong *)pwVar4,
               (longlong *)puVar11);
  }
  return;
}



// ===== sub_07E80  AchievementEventThread_UnloadAll  size=566 =====

void AchievementEventThread_UnloadAll(longlong param_1)

{
  longlong *plVar1;
  code *pcVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  longlong lVar10;
  undefined8 uVar11;
  undefined8 *local_40;
  undefined8 *local_38;
  undefined8 *local_30;
  
  uVar11 = 0xfffffffffffffffe;
  if (*(longlong *)(param_1 + 0xf8) != *(longlong *)(param_1 + 0x100)) {
    local_40 = (undefined8 *)0x0;
    local_38 = (undefined8 *)0x0;
    local_30 = (undefined8 *)0x0;
    Vector_Grow8((longlong *)&local_40,
                 *(longlong *)(param_1 + 0x100) - *(longlong *)(param_1 + 0xf8) >> 3);
    puVar6 = *(undefined8 **)(param_1 + 0xf8);
    puVar7 = *(undefined8 **)(param_1 + 0x100);
    puVar8 = local_40;
    if (puVar6 != puVar7) {
      puVar9 = local_30;
      do {
        if ((puVar6 < local_38) && (puVar8 <= puVar6)) {
          lVar10 = (longlong)puVar6 - (longlong)puVar8;
          if (local_38 == puVar9) {
            uVar4 = (longlong)local_38 - (longlong)puVar8 >> 3;
            if (0x1ffffffffffffffe < uVar4) {
              std::_Xlength_error("vector<T> too long");
              pcVar2 = (code *)swi(3);
              (*pcVar2)();
              return;
            }
            uVar4 = uVar4 + 1;
            uVar5 = (longlong)puVar9 - (longlong)puVar8 >> 3;
            if (uVar5 < uVar4) {
              if (0x1fffffffffffffff - (uVar5 >> 1) < uVar5) {
                uVar5 = 0;
              }
              else {
                uVar5 = uVar5 + (uVar5 >> 1);
              }
              if (uVar5 < uVar4) {
                uVar5 = uVar4;
              }
              Vector_Grow8((longlong *)&local_40,uVar5);
              puVar8 = local_40;
              puVar9 = local_30;
            }
          }
          if (local_38 != (undefined8 *)0x0) {
            uVar3 = puVar8[lVar10 >> 3];
LAB_7ff6ce70800a:
            *local_38 = uVar3;
          }
        }
        else {
          if (local_38 == puVar9) {
            uVar4 = (longlong)local_38 - (longlong)puVar8 >> 3;
            if (0x1ffffffffffffffe < uVar4) {
              std::_Xlength_error("vector<T> too long");
              pcVar2 = (code *)swi(3);
              (*pcVar2)();
              return;
            }
            uVar4 = uVar4 + 1;
            uVar5 = (longlong)puVar9 - (longlong)puVar8 >> 3;
            if (uVar5 < uVar4) {
              if (0x1fffffffffffffff - (uVar5 >> 1) < uVar5) {
                uVar5 = 0;
              }
              else {
                uVar5 = uVar5 + (uVar5 >> 1);
              }
              if (uVar5 < uVar4) {
                uVar5 = uVar4;
              }
              Vector_Grow8((longlong *)&local_40,uVar5);
              puVar8 = local_40;
              puVar9 = local_30;
            }
          }
          if (local_38 != (undefined8 *)0x0) {
            uVar3 = *puVar6;
            goto LAB_7ff6ce70800a;
          }
        }
        local_38 = local_38 + 1;
        puVar6 = puVar6 + 1;
      } while (puVar6 != puVar7);
    }
    puVar6 = local_38;
    if (puVar8 != local_38) {
      _time64((__time64_t *)0x0);
      puVar7 = puVar8;
      do {
        plVar1 = (longlong *)*puVar7;
        AchievementEventThread_FlushPc(param_1,(longlong)plVar1,'\0');
        AchievementEventThread_UnloadPc(param_1,plVar1);
        puVar7 = puVar7 + 1;
      } while (puVar7 != puVar6);
    }
    if (puVar8 != (undefined8 *)0x0) {
      (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                (DAT_7ff6ce7b7428,puVar8,
                 L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                 ,0x40,uVar11);
    }
  }
  return;
}



// ===== sub_080C0  AchievementEventThread_UnloadCluster  size=672 =====

void AchievementEventThread_UnloadCluster(longlong param_1,short param_2)

{
  longlong *plVar1;
  code *pcVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong lVar9;
  longlong local_res8;
  undefined8 uVar10;
  longlong *local_50;
  longlong *local_48;
  longlong *local_40;
  
  uVar10 = 0xfffffffffffffffe;
  if (*(longlong *)(param_1 + 0xf8) != *(longlong *)(param_1 + 0x100)) {
    local_50 = (longlong *)0x0;
    local_48 = (longlong *)0x0;
    local_40 = (longlong *)0x0;
    Vector_Grow8((longlong *)&local_50,
                 *(longlong *)(param_1 + 0x100) - *(longlong *)(param_1 + 0xf8) >> 3);
    plVar5 = *(longlong **)(param_1 + 0xf8);
    plVar1 = *(longlong **)(param_1 + 0x100);
    plVar6 = local_50;
    plVar7 = local_48;
    if (plVar5 != plVar1) {
      plVar8 = local_40;
      do {
        lVar9 = *plVar5;
        local_res8 = lVar9;
        if (*(short *)(lVar9 + 0xcc) == param_2) {
          if ((&local_res8 < plVar7) && (plVar6 <= &local_res8)) {
            lVar9 = (longlong)&local_res8 - (longlong)plVar6;
            if (plVar7 == plVar8) {
              uVar3 = (longlong)plVar7 - (longlong)plVar6 >> 3;
              if (0x1ffffffffffffffe < uVar3) {
                std::_Xlength_error("vector<T> too long");
                pcVar2 = (code *)swi(3);
                (*pcVar2)();
                return;
              }
              uVar3 = uVar3 + 1;
              uVar4 = (longlong)plVar8 - (longlong)plVar6 >> 3;
              if (uVar4 < uVar3) {
                if (0x1fffffffffffffff - (uVar4 >> 1) < uVar4) {
                  uVar4 = 0;
                }
                else {
                  uVar4 = uVar4 + (uVar4 >> 1);
                }
                if (uVar4 < uVar3) {
                  uVar4 = uVar3;
                }
                Vector_Grow8((longlong *)&local_50,uVar4);
                plVar6 = local_50;
                plVar7 = local_48;
                plVar8 = local_40;
              }
            }
            if (plVar7 != (longlong *)0x0) {
              *plVar7 = plVar6[lVar9 >> 3];
            }
          }
          else {
            if (plVar7 == plVar8) {
              uVar3 = (longlong)plVar7 - (longlong)plVar6 >> 3;
              if (0x1ffffffffffffffe < uVar3) {
                std::_Xlength_error("vector<T> too long");
                pcVar2 = (code *)swi(3);
                (*pcVar2)();
                return;
              }
              uVar3 = uVar3 + 1;
              uVar4 = (longlong)plVar8 - (longlong)plVar6 >> 3;
              if (uVar4 < uVar3) {
                if (0x1fffffffffffffff - (uVar4 >> 1) < uVar4) {
                  uVar4 = 0;
                }
                else {
                  uVar4 = uVar4 + (uVar4 >> 1);
                }
                if (uVar4 < uVar3) {
                  uVar4 = uVar3;
                }
                Vector_Grow8((longlong *)&local_50,uVar4);
                plVar6 = local_50;
                plVar7 = local_48;
                plVar8 = local_40;
              }
            }
            if (plVar7 != (longlong *)0x0) {
              *plVar7 = lVar9;
            }
          }
          plVar7 = plVar7 + 1;
          local_48 = plVar7;
        }
        plVar5 = plVar5 + 1;
      } while (plVar5 != plVar1);
    }
    if (plVar6 != plVar7) {
      _time64((__time64_t *)0x0);
      plVar5 = plVar6;
      do {
        plVar1 = (longlong *)*plVar5;
        AchievementEventThread_FlushPc(param_1,(longlong)plVar1,'\0');
        AchievementEventThread_UnloadPc(param_1,plVar1);
        plVar5 = plVar5 + 1;
      } while (plVar5 != plVar7);
    }
    if (plVar6 != (longlong *)0x0) {
      (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                (DAT_7ff6ce7b7428,plVar6,
                 L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                 ,0x40,uVar10);
    }
  }
  return;
}



// ===== sub_08360  AchievementEventManager_Construct  size=131 =====

LPCRITICAL_SECTION AchievementEventManager_Construct(LPCRITICAL_SECTION param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0xfffffffffffffffe;
  InitializeCriticalSection(param_1);
  param_1[1].OwningThread = (HANDLE)0x0;
  uVar1 = (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                    (DAT_7ff6ce7b7428,0x30,
                     L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                     ,0x3c,uVar1);
  param_1[1].LockCount = (int)uVar1;
  param_1[1].RecursionCount = (int)((ulonglong)uVar1 >> 0x20);
  *(undefined8 *)uVar1 = uVar1;
  *(longlong *)(*(longlong *)&param_1[1].LockCount + 8) = *(longlong *)&param_1[1].LockCount;
  *(longlong *)(*(longlong *)&param_1[1].LockCount + 0x10) = *(longlong *)&param_1[1].LockCount;
  *(undefined1 *)(*(longlong *)&param_1[1].LockCount + 0x28) = 1;
  *(undefined1 *)(*(longlong *)&param_1[1].LockCount + 0x29) = 1;
  param_1[1].SpinCount = 0;
  param_1[2].DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  param_1[2].LockCount = 0;
  return param_1;
}



// ===== sub_083F0  AchievementEventManager_StartThreads  size=505 =====

ulonglong AchievementEventManager_StartThreads(longlong param_1,int param_2,longlong param_3)

{
  void *pvVar1;
  DWORD DVar2;
  longlong lVar3;
  ulonglong extraout_RAX;
  ulonglong uVar4;
  undefined8 *puVar5;
  ulonglong extraout_RAX_00;
  longlong lVar6;
  int iVar7;
  wchar_t *fmt;
  
  if (param_2 == 0) {
    param_2 = DAT_7ff6ce7b763c * 2;
  }
  *(undefined4 *)(param_1 + 0x58) = 0;
  lVar6 = (longlong)param_2 * 8;
  lVar3 = (**(code **)(*DAT_7ff6ce7b7428 + 0x20))
                    (DAT_7ff6ce7b7428,lVar6,L"AchievementEventManager.cpp",0x1d5);
  *(longlong *)(param_1 + 0x48) = lVar3;
  if (lVar3 == 0) {
    fmt = L"[event-manager], cannot create event thread array; memory allocation failed";
    iVar7 = 0x1d8;
  }
  else {
    uVar4 = (**(code **)(*DAT_7ff6ce7b7428 + 0x20))
                      (DAT_7ff6ce7b7428,lVar6,L"AchievementEventManager.cpp",0x1dc);
    *(ulonglong *)(param_1 + 0x50) = uVar4;
    if (uVar4 != 0) {
      iVar7 = 0;
      if (0 < param_2) {
        do {
          lVar6 = (longlong)iVar7;
          *(undefined8 *)(*(longlong *)(param_1 + 0x50) + lVar6 * 8) = 0;
          puVar5 = (undefined8 *)
                   (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                             (DAT_7ff6ce7b7428,0x240,L"AchievementEventManager.cpp");
          if (puVar5 == (undefined8 *)0x0) {
            puVar5 = (undefined8 *)0x0;
          }
          else {
            puVar5 = AchievementEventThread_Construct
                               (puVar5,param_1,(short)iVar7,
                                ((param_3 / (longlong)param_2 + 999) / 1000) * 1000);
          }
          *(undefined8 **)(*(longlong *)(param_1 + 0x48) + lVar6 * 8) = puVar5;
          if (*(longlong *)(*(longlong *)(param_1 + 0x48) + lVar6 * 8) == 0) {
            fmt = L"[event-manager], cannot create event thread; memory allocation failed";
            iVar7 = 0x1ea;
            goto LAB_7ff6ce70846b;
          }
          *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x58) + 1;
          pvVar1 = *(void **)(*(longlong *)(param_1 + 0x48) + lVar6 * 8);
          uVar4 = ThreadManager_Start(*(uint **)(DAT_7ff6ce7b7990 + 0x18),pvVar1,
                                      (ulonglong *)((longlong)pvVar1 + 0xa0));
          if ((char)uVar4 == '\0') {
            DVar2 = GetLastError();
            LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0x1f1,
                     (ushort *)L"[event-manager], event thread start failed, error:%d",DVar2);
            uVar4 = extraout_RAX_00;
            goto LAB_7ff6ce708479;
          }
          iVar7 = iVar7 + 1;
        } while (iVar7 < param_2);
      }
      return CONCAT71((int7)(uVar4 >> 8),1);
    }
    fmt = L"[event-manager], cannot create pc count per thread; memory allocation failed";
    iVar7 = 0x1df;
  }
LAB_7ff6ce70846b:
  LogWrite(0,(ushort *)L"AchievementEventManager.cpp",iVar7,(ushort *)fmt);
  uVar4 = extraout_RAX;
LAB_7ff6ce708479:
  return uVar4 & 0xffffffffffffff00;
}



// ===== sub_085F0  AchievementEventManager_StopThreads  size=242 =====

void AchievementEventManager_StopThreads(longlong param_1)

{
  undefined8 *puVar1;
  int iVar2;
  longlong lVar3;
  
  if (*(longlong *)(param_1 + 0x48) != 0) {
    iVar2 = 0;
    if (0 < *(int *)(param_1 + 0x58)) {
      lVar3 = 0;
      do {
        AchievementEventThread_Shutdown(*(longlong *)(lVar3 + *(longlong *)(param_1 + 0x48)));
        puVar1 = *(undefined8 **)(lVar3 + *(longlong *)(param_1 + 0x48));
        if (puVar1 != (undefined8 *)0x0) {
          (**(code **)*puVar1)(puVar1,1);
        }
        (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                  (DAT_7ff6ce7b7428,*(undefined8 *)(lVar3 + *(longlong *)(param_1 + 0x48)),
                   L"AchievementEventManager.cpp",0x200);
        iVar2 = iVar2 + 1;
        *(undefined8 *)(lVar3 + *(longlong *)(param_1 + 0x48)) = 0;
        lVar3 = lVar3 + 8;
      } while (iVar2 < *(int *)(param_1 + 0x58));
    }
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 0x48),L"AchievementEventManager.cpp",0x203
              );
    *(undefined8 *)(param_1 + 0x48) = 0;
    *(undefined4 *)(param_1 + 0x58) = 0;
  }
  if (*(longlong *)(param_1 + 0x50) != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*(longlong *)(param_1 + 0x50),L"AchievementEventManager.cpp",0x209);
    *(undefined8 *)(param_1 + 0x50) = 0;
  }
  AchievementEventManager_ClearPcMap(param_1 + 0x28);
  return;
}



// ===== sub_086F0  AchievementEventManager_QueueClusterDisconnect  size=473 =====

undefined8 AchievementEventManager_QueueClusterDisconnect(longlong param_1,short param_2)

{
  longlong lVar1;
  int iVar2;
  undefined8 in_RAX;
  longlong *plVar3;
  __time64_t _Var4;
  undefined4 extraout_var;
  ulonglong extraout_RAX;
  int iVar5;
  
  iVar5 = 0;
  if (0 < *(int *)(param_1 + 0x58)) {
    do {
      plVar3 = (longlong *)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,0x70,L"AchievementEventManager.cpp",0x214);
      if (plVar3 == (longlong *)0x0) {
        LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0x217,
                 (ushort *)L"[event-manager], cannot create pc unload all event, cluster-id:%d",
                 (int)param_2);
        return extraout_RAX & 0xffffffffffffff00;
      }
      _Var4 = _time64((__time64_t *)0x0);
      *(undefined4 *)((longlong)plVar3 + 0xc) = 1;
      *(undefined4 *)(plVar3 + 1) = 10;
      plVar3[2] = 0;
      *plVar3 = (longlong)AchievementEvent::vftable;
      plVar3[3] = 0;
      plVar3[5] = 0;
      plVar3[6] = 0;
      *(undefined4 *)(plVar3 + 7) = 0;
      plVar3[8] = 0;
      plVar3[9] = 0;
      plVar3[10] = 0;
      plVar3[0xb] = 0;
      plVar3[0xc] = 0;
      LOCK();
      DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
      UNLOCK();
      LOCK();
      DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
      UNLOCK();
      plVar3[3] = _Var4;
      *plVar3 = (longlong)AchievementClusterDisconnectedEvent::vftable;
      plVar3[4] = 0;
      plVar3[5] = 0;
      plVar3[6] = 0;
      *(undefined2 *)(plVar3 + 7) = 0x70c;
      *(short *)((longlong)plVar3 + 0x3a) = param_2;
      *(undefined2 *)(plVar3 + 0xd) = 0;
      *(short *)((longlong)plVar3 + 0x6a) = (short)iVar5;
      plVar3[8] = (longlong)&PTR_PTR_7ff6ce7ce740;
      lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x48) + (longlong)iVar5 * 8);
      EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      AchievementEventList_PushBack((longlong *)(lVar1 + 0x58),(longlong)plVar3);
      LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      if (*(HANDLE *)(lVar1 + 0x98) != (HANDLE)0x0) {
        SetEvent(*(HANDLE *)(lVar1 + 0x98));
      }
      lVar1 = *(longlong *)(DAT_7ff6ce7b77a8 + 0x738);
      if (*(char *)(lVar1 + 0x28) != '\0') {
        EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
        AchievementEventList_PushBack((longlong *)(lVar1 + 0x58),(longlong)plVar3);
        LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
        if (*(HANDLE *)(lVar1 + 0x78) != (HANDLE)0x0) {
          SetEvent(*(HANDLE *)(lVar1 + 0x78));
        }
      }
      iVar2 = RefCnt_Release(plVar3,L"AchievementEventManager.cpp",0x21d);
      in_RAX = CONCAT44(extraout_var,iVar2);
      iVar5 = iVar5 + 1;
    } while (iVar5 < *(int *)(param_1 + 0x58));
  }
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}



// ===== sub_088D0  AchievementEventManager_QueueUnloadAll  size=455 =====

undefined8 AchievementEventManager_QueueUnloadAll(longlong param_1)

{
  longlong lVar1;
  int iVar2;
  undefined8 in_RAX;
  longlong *plVar3;
  __time64_t _Var4;
  undefined4 extraout_var;
  ulonglong extraout_RAX;
  int iVar5;
  
  iVar5 = 0;
  if (0 < *(int *)(param_1 + 0x58)) {
    do {
      plVar3 = (longlong *)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,0x70,L"AchievementEventManager.cpp",0x228);
      if (plVar3 == (longlong *)0x0) {
        LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0x22b,
                 (ushort *)L"[event-manager], cannot create pc unload all event");
        return extraout_RAX & 0xffffffffffffff00;
      }
      _Var4 = _time64((__time64_t *)0x0);
      *(undefined4 *)((longlong)plVar3 + 0xc) = 1;
      *(undefined4 *)(plVar3 + 1) = 10;
      plVar3[2] = 0;
      *plVar3 = (longlong)AchievementEvent::vftable;
      plVar3[3] = 0;
      plVar3[5] = 0;
      plVar3[6] = 0;
      *(undefined4 *)(plVar3 + 7) = 0;
      plVar3[8] = 0;
      plVar3[9] = 0;
      plVar3[10] = 0;
      plVar3[0xb] = 0;
      plVar3[0xc] = 0;
      LOCK();
      DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
      UNLOCK();
      LOCK();
      DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
      UNLOCK();
      plVar3[3] = _Var4;
      *plVar3 = (longlong)AchievementClusterDisconnectedEvent::vftable;
      plVar3[4] = 0;
      plVar3[5] = 0;
      plVar3[6] = 0;
      *(undefined4 *)(plVar3 + 7) = 0x70c;
      *(undefined2 *)(plVar3 + 0xd) = 1;
      *(short *)((longlong)plVar3 + 0x6a) = (short)iVar5;
      plVar3[8] = (longlong)&PTR_PTR_7ff6ce7ce740;
      lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x48) + (longlong)iVar5 * 8);
      EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      AchievementEventList_PushBack((longlong *)(lVar1 + 0x58),(longlong)plVar3);
      LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      if (*(HANDLE *)(lVar1 + 0x98) != (HANDLE)0x0) {
        SetEvent(*(HANDLE *)(lVar1 + 0x98));
      }
      lVar1 = *(longlong *)(DAT_7ff6ce7b77a8 + 0x738);
      if (*(char *)(lVar1 + 0x28) != '\0') {
        EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
        AchievementEventList_PushBack((longlong *)(lVar1 + 0x58),(longlong)plVar3);
        LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
        if (*(HANDLE *)(lVar1 + 0x78) != (HANDLE)0x0) {
          SetEvent(*(HANDLE *)(lVar1 + 0x78));
        }
      }
      iVar2 = RefCnt_Release(plVar3,L"AchievementEventManager.cpp",0x231);
      in_RAX = CONCAT44(extraout_var,iVar2);
      iVar5 = iVar5 + 1;
    } while (iVar5 < *(int *)(param_1 + 0x58));
  }
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}



// ===== sub_08AA0  AchievementEventManager_PostEvent  size=489 =====

ulonglong AchievementEventManager_PostEvent(LPCRITICAL_SECTION param_1,longlong param_2)

{
  WORD *pWVar1;
  longlong lVar2;
  bool bVar3;
  int iVar4;
  BOOL BVar5;
  longlong *plVar6;
  longlong *plVar7;
  ulonglong extraout_RAX;
  ulonglong uVar8;
  undefined8 extraout_RAX_00;
  undefined4 extraout_var;
  undefined8 uVar9;
  PRTL_CRITICAL_SECTION_DEBUG p_Var10;
  longlong *plVar11;
  int iVar12;
  longlong lVar13;
  wchar_t *pwVar14;
  undefined4 local_res8;
  int iStackX_c;
  undefined8 local_28;
  undefined8 local_20;
  
  iVar12 = -1;
  bVar3 = false;
  EnterCriticalSection(param_1);
  plVar11 = *(longlong **)&param_1[1].LockCount;
  if (*(char *)(plVar11[1] + 0x29) == '\0') {
    plVar7 = (longlong *)plVar11[1];
    do {
      if (plVar7[3] < *(longlong *)(param_2 + 0x28)) {
        plVar6 = (longlong *)plVar7[2];
      }
      else {
        plVar6 = (longlong *)*plVar7;
        plVar11 = plVar7;
      }
      plVar7 = plVar6;
    } while (*(char *)((longlong)plVar6 + 0x29) == '\0');
  }
  if ((plVar11 == *(longlong **)&param_1[1].LockCount) ||
     (plVar11[3] != *(longlong *)(param_2 + 0x28))) {
    if (*(short *)(param_2 + 0x38) == 0x709) {
      iVar4 = 0;
      lVar13 = 0x7fffffffffffffff;
      if (0 < param_1[2].LockCount) {
        p_Var10 = param_1[2].DebugInfo;
        do {
          lVar2._0_2_ = p_Var10->Type;
          lVar2._2_2_ = p_Var10->CreatorBackTraceIndex;
          lVar2._4_4_ = *(undefined4 *)&p_Var10->field_0x4;
          if (lVar2 < lVar13) {
            lVar13 = lVar2;
            iVar12 = iVar4;
          }
          iVar4 = iVar4 + 1;
          p_Var10 = (PRTL_CRITICAL_SECTION_DEBUG)&p_Var10->CriticalSection;
        } while (iVar4 < param_1[2].LockCount);
        if (-1 < iVar12) {
          local_res8 = 1;
          pWVar1 = &(param_1[2].DebugInfo)->Type + (longlong)iVar12 * 4;
          *(longlong *)pWVar1 = *(longlong *)pWVar1 + 1;
          local_28 = *(undefined8 *)(param_2 + 0x28);
          local_20 = CONCAT44(iVar12,1);
          iStackX_c = iVar12;
          plVar7 = RedBlackTree_NodeConstructorA((longlong)(param_1 + 1),&local_28);
          RedBlackTree_InsertHint((longlong)(param_1 + 1),(undefined8 *)&local_res8,plVar11,plVar7);
        }
      }
    }
  }
  else {
    iVar12 = *(int *)((longlong)plVar11 + 0x24);
    bVar3 = true;
    if (*(short *)(param_2 + 0x38) == 0x709) {
      *(int *)(plVar11 + 4) = (int)plVar11[4] + 1;
    }
  }
  LeaveCriticalSection(param_1);
  if (iVar12 < 0) {
    pwVar14 = L"false";
    if (bVar3) {
      pwVar14 = L"true";
    }
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0x267,
             (ushort *)
             L"[event-manager], cannot post event; pc not found, pcdbid:0x%I64x, cluster-id:%d, event-id:%d, event-name:%s, found:%s"
             ,*(undefined8 *)(param_2 + 0x28),(int)*(short *)(param_2 + 0x3a),
             (int)*(short *)(param_2 + 0x38),*(undefined8 *)(*(longlong *)(param_2 + 0x40) + 0x18),
             pwVar14);
    uVar8 = extraout_RAX & 0xffffffffffffff00;
  }
  else {
    lVar13 = *(longlong *)(param_1[1].SpinCount + (longlong)iVar12 * 8);
    EnterCriticalSection((LPCRITICAL_SECTION)(lVar13 + 0x30));
    AchievementEventList_PushBack((longlong *)(lVar13 + 0x58),param_2);
    LeaveCriticalSection((LPCRITICAL_SECTION)(lVar13 + 0x30));
    uVar9 = extraout_RAX_00;
    if (*(HANDLE *)(lVar13 + 0x98) != (HANDLE)0x0) {
      BVar5 = SetEvent(*(HANDLE *)(lVar13 + 0x98));
      uVar9 = CONCAT44(extraout_var,BVar5);
    }
    uVar8 = CONCAT71((int7)((ulonglong)uVar9 >> 8),1);
  }
  return uVar8;
}



// ===== sub_08C90  AchievementEventManager_ContainsPc  size=143 =====

bool AchievementEventManager_ContainsPc(LPCRITICAL_SECTION param_1,longlong param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 **ppuVar3;
  undefined8 *puVar4;
  undefined8 *local_res8;
  undefined8 *local_res18;
  
  EnterCriticalSection(param_1);
  puVar4 = (undefined8 *)(*(undefined8 **)&param_1[1].LockCount)[1];
  cVar1 = *(char *)((longlong)puVar4 + 0x29);
  local_res8 = *(undefined8 **)&param_1[1].LockCount;
  while (cVar1 == '\0') {
    if ((longlong)puVar4[3] < param_2) {
      puVar2 = (undefined8 *)puVar4[2];
      puVar4 = local_res8;
    }
    else {
      puVar2 = (undefined8 *)*puVar4;
    }
    local_res8 = puVar4;
    puVar4 = puVar2;
    cVar1 = *(char *)((longlong)puVar2 + 0x29);
  }
  puVar4 = *(undefined8 **)&param_1[1].LockCount;
  if ((local_res8 == puVar4) || (param_2 < (longlong)local_res8[3])) {
    ppuVar3 = &local_res18;
    local_res18 = puVar4;
  }
  else {
    ppuVar3 = &local_res8;
  }
  LeaveCriticalSection(param_1);
  return puVar4 != *ppuVar3;
}



// ===== sub_08D20  AchievementEventManager_UnregisterPc  size=373 =====

void AchievementEventManager_UnregisterPc(LPCRITICAL_SECTION param_1,longlong param_2)

{
  char cVar1;
  longlong *plVar2;
  PRTL_CRITICAL_SECTION_DEBUG p_Var3;
  undefined8 *puVar4;
  int iVar5;
  longlong lVar6;
  int iVar7;
  undefined8 *puVar8;
  undefined8 **ppuVar9;
  undefined8 *local_res8;
  undefined8 *local_res10;
  undefined8 uVar10;
  undefined8 in_stack_ffffffffffffffd0;
  undefined8 uVar11;
  undefined4 uVar12;
  
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffffd0 >> 0x20);
  iVar7 = -1;
  iVar5 = -1;
  lVar6 = -1;
  EnterCriticalSection(param_1);
  puVar8 = (undefined8 *)(*(undefined8 **)&param_1[1].LockCount)[1];
  cVar1 = *(char *)((longlong)puVar8 + 0x29);
  local_res8 = *(undefined8 **)&param_1[1].LockCount;
  while (cVar1 == '\0') {
    if ((longlong)puVar8[3] < *(longlong *)(param_2 + 0x40)) {
      puVar4 = (undefined8 *)puVar8[2];
      puVar8 = local_res8;
    }
    else {
      puVar4 = (undefined8 *)*puVar8;
    }
    local_res8 = puVar8;
    puVar8 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x29);
  }
  if ((local_res8 == *(undefined8 **)&param_1[1].LockCount) ||
     (*(longlong *)(param_2 + 0x40) < (longlong)local_res8[3])) {
    local_res10 = *(undefined8 **)&param_1[1].LockCount;
    ppuVar9 = &local_res10;
  }
  else {
    ppuVar9 = &local_res8;
  }
  plVar2 = *ppuVar9;
  if (plVar2 != *(longlong **)&param_1[1].LockCount) {
    *(int *)(plVar2 + 4) = (int)plVar2[4] + -1;
    iVar7 = (int)plVar2[4];
    iVar5 = *(int *)((longlong)plVar2 + 0x24);
    lVar6 = (longlong)iVar5;
    p_Var3 = param_1[2].DebugInfo;
    if (iVar7 < 1) {
      *(longlong *)(&p_Var3->Type + lVar6 * 4) = *(longlong *)(&p_Var3->Type + lVar6 * 4) + -1;
      lVar6 = *(longlong *)(&p_Var3->Type + lVar6 * 4);
      MapTwo_Erase((longlong)(param_1 + 1),&local_res8,plVar2);
    }
    else {
      lVar6 = *(longlong *)(&p_Var3->Type + lVar6 * 4);
    }
  }
  LeaveCriticalSection(param_1);
  if (iVar7 < 0) {
    uVar10 = *(undefined8 *)(param_2 + 0x40);
    uVar11 = CONCAT44(uVar12,iVar7);
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0x296,
             (ushort *)
             L"== CRASH == [event-manager], unload failed; cannot erase pc in pcdbid map, pcdbid:0x%I64x, ref-count:%d"
             ,uVar10,uVar11);
    uVar12 = (undefined4)((ulonglong)uVar11 >> 0x20);
    Assert_FailW((ushort *)L"AchievementEventManager.cpp",0x296,
                 (ushort *)
                 L"== CRASH == [event-manager], unload failed; cannot erase pc in pcdbid map, pcdbid:0x%I64x, ref-count:%d"
                 ,*(undefined8 *)(param_2 + 0x40),CONCAT44((int)((ulonglong)uVar10 >> 0x20),iVar7));
  }
  if (lVar6 < 0) {
    uVar10 = *(undefined8 *)(param_2 + 0x40);
    LogWrite(0,(ushort *)L"AchievementEventManager.cpp",0x29b,
             (ushort *)
             L"== CRASH == [event-manager], invalid thread pc count; pcdbid:0x%I64x, tid:%d, pc-count:%I64d"
             ,uVar10,CONCAT44(uVar12,iVar5),lVar6);
    Assert_FailW((ushort *)L"AchievementEventManager.cpp",0x29b,
                 (ushort *)
                 L"== CRASH == [event-manager], invalid thread pc count; pcdbid:0x%I64x, tid:%d, pc-count:%I64d"
                 ,*(undefined8 *)(param_2 + 0x40),CONCAT44((int)((ulonglong)uVar10 >> 0x20),iVar5),
                 lVar6);
  }
  return;
}



// ===== sub_08EA0  AchievementEventManager_ErasePcMapEntry  size=392 =====

longlong AchievementEventManager_ErasePcMapEntry(longlong param_1,longlong *param_2)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 local_res8;
  
  plVar5 = *(longlong **)(param_1 + 8);
  plVar7 = plVar5;
  if (*(char *)(plVar5[1] + 0x29) == '\0') {
    plVar3 = (longlong *)plVar5[1];
    do {
      if (plVar3[3] < *param_2) {
        plVar4 = (longlong *)plVar3[2];
      }
      else {
        if ((*(char *)((longlong)plVar7 + 0x29) != '\0') && (*param_2 < plVar3[3])) {
          plVar7 = plVar3;
        }
        plVar4 = (longlong *)*plVar3;
        plVar5 = plVar3;
      }
      plVar3 = plVar4;
    } while (*(char *)((longlong)plVar4 + 0x29) == '\0');
  }
  if (*(char *)((longlong)plVar7 + 0x29) == '\0') {
    plVar3 = (longlong *)*plVar7;
  }
  else {
    plVar3 = *(longlong **)(*(longlong *)(param_1 + 8) + 8);
  }
  if (*(char *)((longlong)plVar3 + 0x29) == '\0') {
    do {
      if (*param_2 < plVar3[3]) {
        plVar4 = (longlong *)*plVar3;
        plVar7 = plVar3;
      }
      else {
        plVar4 = (longlong *)plVar3[2];
      }
      plVar3 = plVar4;
    } while (*(char *)((longlong)plVar4 + 0x29) == '\0');
  }
  lVar6 = 0;
  plVar3 = plVar5;
  while (plVar3 != plVar7) {
    lVar6 = lVar6 + 1;
    if (*(char *)((longlong)plVar3 + 0x29) == '\0') {
      plVar4 = (longlong *)plVar3[2];
      if (*(char *)((longlong)plVar4 + 0x29) == '\0') {
        cVar1 = *(char *)(*plVar4 + 0x29);
        plVar3 = plVar4;
        plVar4 = (longlong *)*plVar4;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar4 + 0x29);
          plVar3 = plVar4;
          plVar4 = (longlong *)*plVar4;
        }
      }
      else {
        cVar1 = *(char *)(plVar3[1] + 0x29);
        plVar2 = (longlong *)plVar3[1];
        plVar4 = plVar3;
        while ((plVar3 = plVar2, cVar1 == '\0' && (plVar4 == (longlong *)plVar3[2]))) {
          cVar1 = *(char *)(plVar3[1] + 0x29);
          plVar2 = (longlong *)plVar3[1];
          plVar4 = plVar3;
        }
      }
    }
  }
  if ((plVar5 == (longlong *)**(longlong **)(param_1 + 8)) &&
     (plVar7 == *(longlong **)(param_1 + 8))) {
    AchievementEventManager_ClearPcMap(param_1);
  }
  else {
    while (plVar5 != plVar7) {
      plVar3 = plVar5;
      if (*(char *)((longlong)plVar5 + 0x29) == '\0') {
        plVar3 = (longlong *)plVar5[2];
        if (*(char *)((longlong)plVar3 + 0x29) == '\0') {
          cVar1 = *(char *)(*plVar3 + 0x29);
          plVar4 = (longlong *)*plVar3;
          while (cVar1 == '\0') {
            cVar1 = *(char *)(*plVar4 + 0x29);
            plVar3 = plVar4;
            plVar4 = (longlong *)*plVar4;
          }
        }
        else {
          cVar1 = *(char *)(plVar5[1] + 0x29);
          plVar2 = (longlong *)plVar5[1];
          plVar4 = plVar5;
          while ((plVar3 = plVar2, cVar1 == '\0' && (plVar4 == (longlong *)plVar3[2]))) {
            cVar1 = *(char *)(plVar3[1] + 0x29);
            plVar2 = (longlong *)plVar3[1];
            plVar4 = plVar3;
          }
        }
      }
      MapTwo_Erase(param_1,&local_res8,plVar5);
      plVar5 = plVar3;
    }
  }
  return lVar6;
}



// ===== sub_09030  AchievementEventManager_ClearPcMap  size=135 =====

void AchievementEventManager_ClearPcMap(longlong param_1)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  plVar2 = *(longlong **)(*(longlong *)(param_1 + 8) + 8);
  cVar1 = *(char *)((longlong)plVar2 + 0x29);
  while (cVar1 == '\0') {
    RedBlackTree_Destroy(param_1,(longlong *)plVar2[2]);
    plVar3 = (longlong *)*plVar2;
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,plVar2,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    plVar2 = plVar3;
    cVar1 = *(char *)((longlong)plVar3 + 0x29);
  }
  *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
  *(undefined8 *)*(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_1 + 8);
  *(longlong *)(*(longlong *)(param_1 + 8) + 0x10) = *(longlong *)(param_1 + 8);
  *(undefined8 *)(param_1 + 0x10) = 0;
  return;
}


