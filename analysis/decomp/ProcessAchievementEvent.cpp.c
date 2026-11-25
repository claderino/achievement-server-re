// #### module: ProcessAchievementEvent.cpp   (35 functions) ####

// ===== sub_183E0  AchievementPcLoginEvent_Process  size=471 =====

void AchievementPcLoginEvent_Process(longlong param_1,longlong param_2,longlong *param_3)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  
  if (param_3 == (longlong *)0x0) {
    puVar1 = (undefined8 *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x118,L"ProcessAchievementEvent.cpp");
    if (puVar1 == (undefined8 *)0x0) {
      param_3 = (longlong *)0x0;
    }
    else {
      param_3 = Pc_Construct(puVar1,param_2);
    }
    if (param_3 == (longlong *)0x0) {
      LogWrite(0,(ushort *)L"ProcessAchievementEvent.cpp",0xa1,
               (ushort *)
               L"[pc-load], pc create failed; memory allocation failed, pcdbid:0x%I64x, pcname:%s",
               *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x88));
      return;
    }
    uVar2 = Pc_LoadFromDb((longlong)param_3,*(ulonglong *)(param_1 + 0x20),
                          *(wchar_t **)(param_1 + 0x28),*(wchar_t **)(param_1 + 0x78),
                          *(wchar_t **)(param_1 + 0x88),*(undefined1 *)(param_1 + 0x73),
                          *(undefined1 *)(param_1 + 0x74),*(byte *)(param_1 + 0x75),
                          *(ushort *)(param_1 + 0x3a));
    if ((char)uVar2 == '\0') {
      LogWrite(0,(ushort *)L"ProcessAchievementEvent.cpp",0xa7,
               (ushort *)L"[pc-load], pc load failed, pcdbid:0x%I64x, pcname:%s",
               *(undefined8 *)(param_1 + 0x28),*(undefined8 *)(param_1 + 0x88));
      RefCnt_Release(param_3,L"ProcessAchievementEvent.cpp",0xa8);
      return;
    }
    AchievementEventThread_LoadPc(param_2,(longlong)param_3);
  }
  else {
    Pc_Relogin((longlong)param_3,*(undefined8 *)(param_1 + 0x20),*(undefined8 *)(param_1 + 0x28),
               *(undefined8 *)(param_1 + 0x78),*(undefined8 *)(param_1 + 0x88),
               *(undefined1 *)(param_1 + 0x73),*(undefined1 *)(param_1 + 0x74),
               *(undefined1 *)(param_1 + 0x75),*(undefined2 *)(param_1 + 0x3a));
  }
  AchievementSessionHandler_OnIncrementRegisterList((longlong)param_3);
  Pc_SetLevelMastery((longlong)param_3,*(short *)(param_1 + 0x6a),*(short *)(param_1 + 0x6c));
  Pc_SetSizes((longlong)param_3,*(char *)(param_1 + 0x70),*(char *)(param_1 + 0x72),
              *(char *)(param_1 + 0x71));
  Pc_SetDuelGrades((longlong)param_3,*(char *)(param_1 + 0x80),*(char *)(param_1 + 0x81));
  return;
}



// ===== sub_185C0  AchievementPcLogoutEvent_Process  size=76 =====

void AchievementPcLogoutEvent_Process(longlong param_1,longlong param_2,longlong *param_3)

{
  if ((param_3 != (longlong *)0x0) && (*(longlong *)(param_1 + 0x20) == param_3[7])) {
    _time64((__time64_t *)0x0);
    AchievementEventThread_FlushPc(param_2,(longlong)param_3,'\0');
    AchievementEventThread_UnloadPc(param_2,param_3);
  }
  return;
}



// ===== sub_18610  AchievementEvent_NoopHandler  size=3 =====

void AchievementEvent_NoopHandler(void)

{
  return;
}



// ===== sub_18620  AchievementClusterDisconnectedEvent_Process  size=31 =====

void AchievementClusterDisconnectedEvent_Process(longlong param_1,longlong param_2)

{
  if (*(short *)(param_1 + 0x68) == 0) {
    AchievementEventThread_UnloadCluster(param_2,*(short *)(param_1 + 0x3a));
    return;
  }
  AchievementEventThread_UnloadAll(param_2);
  return;
}



// ===== sub_18640  AchievementKillBossNpcEvent_Process  size=692 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementKillBossNpcEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  longlong lVar8;
  uint uVar9;
  undefined8 *puVar10;
  bool bVar11;
  undefined1 auStack_88 [80];
  char local_38 [16];
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_88;
  uVar6 = *(ulonglong *)(param_1 + 0x68);
  puVar10 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0xef0);
  cVar1 = *(char *)((longlong)puVar10[1] + 0x31);
  puVar3 = puVar10;
  puVar5 = (undefined8 *)puVar10[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar5[3] < uVar6) {
      puVar4 = (undefined8 *)puVar5[2];
      puVar5 = puVar3;
    }
    else {
      if ((*(char *)((longlong)puVar10 + 0x31) != '\0') && (uVar6 < (ulonglong)puVar5[3])) {
        puVar10 = puVar5;
      }
      puVar4 = (undefined8 *)*puVar5;
    }
    puVar3 = puVar5;
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  if (*(char *)((longlong)puVar10 + 0x31) == '\0') {
    puVar5 = (undefined8 *)*puVar10;
  }
  else {
    puVar5 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0xef0) + 8);
  }
  cVar1 = *(char *)((longlong)puVar5 + 0x31);
  while (cVar1 == '\0') {
    if (uVar6 < (ulonglong)puVar5[3]) {
      puVar4 = (undefined8 *)*puVar5;
      puVar10 = puVar5;
    }
    else {
      puVar4 = (undefined8 *)puVar5[2];
    }
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  do {
    if (puVar3 == puVar10) {
      return;
    }
    lVar2 = puVar3[4];
    if ((((((*(char *)(lVar2 + 0x70) == '\0') ||
           (*(longlong *)(param_1 + 0x28) == *(longlong *)(param_1 + 0x70))) &&
          ((*(char *)(lVar2 + 0x71) == '\0' ||
           (*(longlong *)(param_1 + 0x28) == *(longlong *)(param_1 + 0x78))))) &&
         ((*(char *)(lVar2 + 0x72) < '\x01' ||
          (*(char *)(param_1 + 0x80) <= *(char *)(lVar2 + 0x72))))) &&
        ((*(char *)(lVar2 + 0x74) == '\0' || (*(char *)(param_1 + 0x81) == *(char *)(lVar2 + 0x74)))
        )) && ((((*(char *)(lVar2 + 0x75) == '\0' ||
                 (*(char *)(lVar2 + 0x75) <= *(char *)(param_1 + 0x82))) &&
                ((*(char *)(lVar2 + 0x76) == '\0' ||
                 (*(char *)(param_1 + 0x82) <= *(char *)(lVar2 + 0x76))))) &&
               ((*(short *)(lVar2 + 0x78) == 0 ||
                (*(longlong *)(param_1 + 0xe8) <= (longlong)*(short *)(lVar2 + 0x78))))))) {
      bVar11 = *(longlong *)(param_1 + 0x88) != 0;
      if (bVar11) {
        local_38[0] = *(char *)(param_1 + 0x91);
      }
      uVar7 = (ulonglong)bVar11;
      uVar9 = (uint)bVar11;
      uVar6 = uVar7;
      if (*(longlong *)(param_1 + 0x98) != 0) {
        uVar9 = uVar9 + 1;
        uVar6 = uVar7 + 1;
        local_38[uVar7] = *(char *)(param_1 + 0xa1);
      }
      uVar7 = uVar6;
      if (*(longlong *)(param_1 + 0xa8) != 0) {
        uVar9 = uVar9 + 1;
        uVar7 = uVar6 + 1;
        local_38[uVar6] = *(char *)(param_1 + 0xb1);
      }
      uVar6 = uVar7;
      if (*(longlong *)(param_1 + 0xb8) != 0) {
        uVar9 = uVar9 + 1;
        uVar6 = uVar7 + 1;
        local_38[uVar7] = *(char *)(param_1 + 0xc1);
      }
      uVar7 = uVar6;
      if (*(longlong *)(param_1 + 200) != 0) {
        uVar9 = uVar9 + 1;
        uVar7 = uVar6 + 1;
        local_38[uVar6] = *(char *)(param_1 + 0xd1);
      }
      if (*(longlong *)(param_1 + 0xd8) != 0) {
        uVar9 = uVar9 + 1;
        local_38[uVar7] = *(char *)(param_1 + 0xe1);
      }
      if (*(char *)(lVar2 + 0x77) != '\0') {
        if (*(char *)(param_1 + 0x82) < '\x02') goto LAB_7ff6ce718876;
        lVar8 = 1;
        if (1 < (ulonglong)(longlong)(int)uVar9) {
          do {
            if (local_38[0] != local_38[lVar8]) goto LAB_7ff6ce718876;
            lVar8 = lVar8 + 1;
          } while (lVar8 < (int)uVar9);
        }
      }
      Pc_AddRegister(param_3,lVar2,1);
    }
LAB_7ff6ce718876:
    if (*(char *)((longlong)puVar3 + 0x31) == '\0') {
      puVar5 = (undefined8 *)puVar3[2];
      if (*(char *)((longlong)puVar5 + 0x31) == '\0') {
        cVar1 = *(char *)((longlong)*puVar5 + 0x31);
        puVar3 = puVar5;
        puVar5 = (undefined8 *)*puVar5;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar5 + 0x31);
          puVar3 = puVar5;
          puVar5 = (undefined8 *)*puVar5;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
        puVar4 = (undefined8 *)puVar3[1];
        puVar5 = puVar3;
        while ((puVar3 = puVar4, cVar1 == '\0' && (puVar5 == (undefined8 *)puVar3[2]))) {
          cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
          puVar4 = (undefined8 *)puVar3[1];
          puVar5 = puVar3;
        }
      }
    }
  } while( true );
}



// ===== sub_18900  AchievementKillNpcEvent_Process  size=344 =====

void AchievementKillNpcEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  
  lVar5 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x4a0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x4a0),*(undefined8 *)(param_1 + 0x68));
  if (lVar5 != 0) {
    uVar2 = *(ulonglong *)(param_1 + 0x68);
    puVar8 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0xf10);
    cVar1 = *(char *)((longlong)puVar8[1] + 0x31);
    puVar4 = puVar8;
    puVar7 = (undefined8 *)puVar8[1];
    while (cVar1 == '\0') {
      if ((ulonglong)puVar7[3] < uVar2) {
        puVar6 = (undefined8 *)puVar7[2];
        puVar7 = puVar4;
      }
      else {
        if ((*(char *)((longlong)puVar8 + 0x31) != '\0') && (uVar2 < (ulonglong)puVar7[3])) {
          puVar8 = puVar7;
        }
        puVar6 = (undefined8 *)*puVar7;
      }
      puVar4 = puVar7;
      puVar7 = puVar6;
      cVar1 = *(char *)((longlong)puVar6 + 0x31);
    }
    if (*(char *)((longlong)puVar8 + 0x31) == '\0') {
      puVar7 = (undefined8 *)*puVar8;
    }
    else {
      puVar7 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0xf10) + 8);
    }
    cVar1 = *(char *)((longlong)puVar7 + 0x31);
    while (cVar1 == '\0') {
      if (uVar2 < (ulonglong)puVar7[3]) {
        puVar6 = (undefined8 *)*puVar7;
        puVar8 = puVar7;
      }
      else {
        puVar6 = (undefined8 *)puVar7[2];
      }
      puVar7 = puVar6;
      cVar1 = *(char *)((longlong)puVar6 + 0x31);
    }
    while (puVar4 != puVar8) {
      lVar3 = *(longlong *)(puVar4[4] + 0xa8);
      if ((lVar3 == 0) || (lVar3 == *(longlong *)(lVar5 + 0x28))) {
        Pc_AddRegister(param_3,puVar4[4],1);
      }
      if (*(char *)((longlong)puVar4 + 0x31) == '\0') {
        puVar7 = (undefined8 *)puVar4[2];
        if (*(char *)((longlong)puVar7 + 0x31) == '\0') {
          cVar1 = *(char *)((longlong)*puVar7 + 0x31);
          puVar4 = puVar7;
          puVar7 = (undefined8 *)*puVar7;
          while (cVar1 == '\0') {
            cVar1 = *(char *)((longlong)*puVar7 + 0x31);
            puVar4 = puVar7;
            puVar7 = (undefined8 *)*puVar7;
          }
        }
        else {
          cVar1 = *(char *)((longlong)puVar4[1] + 0x31);
          puVar6 = (undefined8 *)puVar4[1];
          puVar7 = puVar4;
          while ((puVar4 = puVar6, cVar1 == '\0' && (puVar7 == (undefined8 *)puVar4[2]))) {
            cVar1 = *(char *)((longlong)puVar4[1] + 0x31);
            puVar6 = (undefined8 *)puVar4[1];
            puVar7 = puVar4;
          }
        }
      }
    }
  }
  return;
}



// ===== sub_18A60  ProcessAchievementEvent_CheckMatchingRule  size=263 =====

void ProcessAchievementEvent_CheckMatchingRule(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  int *piVar3;
  longlong *plVar4;
  int iVar5;
  
  plVar4 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1ce0);
  plVar1 = plVar4 + *(int *)(DAT_7ff6ce7b77c8 + 0x1e94);
  iVar5 = (int)*(char *)(param_1 + 0x81) - (int)*(char *)(param_1 + 0x69);
  do {
    if (plVar4 == plVar1) {
      return;
    }
    lVar2 = *plVar4;
    if ((((((*(longlong *)(lVar2 + 0x68) == 0) ||
           ((longlong)*(char *)(param_1 + 0x80) == *(longlong *)(lVar2 + 0x68))) &&
          ((*(char *)(lVar2 + 0x71) == '\0' ||
           (*(char *)(param_1 + 0x82) == *(char *)(lVar2 + 0x71))))) &&
         ((*(char *)(lVar2 + 0x70) == '\0' || (*(char *)(param_1 + 0x83) == *(char *)(lVar2 + 0x70))
          ))) && ((*(char *)(lVar2 + 0x72) == '\0' || (*(char *)(lVar2 + 0x72) <= iVar5)))) &&
       ((*(char *)(lVar2 + 0x73) == '\0' || (iVar5 <= *(char *)(lVar2 + 0x73))))) {
      piVar3 = (int *)(lVar2 + 0x74);
      if (*(int *)(lVar2 + 0x74) == 0) {
LAB_7ff6ce718b31:
        Pc_AddRegister(param_3,lVar2,1);
      }
      else if (piVar3 != (int *)(lVar2 + 0x84)) {
        do {
          if (*piVar3 == *(int *)(param_1 + 0x88)) goto LAB_7ff6ce718b31;
          piVar3 = piVar3 + 1;
        } while (piVar3 != (int *)(lVar2 + 0x84));
      }
    }
    plVar4 = plVar4 + 1;
  } while( true );
}



// ===== sub_18B70  AchievementEquipItemEvent_Process  size=1218 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementEquipItemEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  undefined8 uVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  char *pcVar5;
  longlong *plVar6;
  longlong lVar7;
  longlong *plVar8;
  longlong *plVar9;
  ulonglong uVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  ulonglong uVar14;
  undefined1 auStack_538 [32];
  longlong local_518 [4];
  undefined8 local_4f8;
  undefined8 local_4f0;
  undefined8 local_4e8;
  undefined8 local_4e0;
  undefined8 local_4d8;
  undefined8 local_4d0;
  undefined8 local_4c8;
  undefined8 local_4c0;
  undefined8 local_4b8;
  undefined8 local_4b0;
  undefined8 local_4a8;
  undefined8 local_4a0;
  undefined8 local_498;
  undefined8 local_490;
  undefined8 local_488;
  undefined8 local_480;
  undefined8 local_478;
  undefined8 local_470;
  undefined8 local_468;
  undefined8 local_460;
  undefined8 local_458;
  undefined8 local_450;
  undefined8 local_448;
  undefined8 local_440;
  undefined8 local_438;
  undefined8 local_430;
  undefined8 local_428;
  undefined8 local_420;
  undefined8 local_418;
  undefined8 local_410;
  undefined8 local_408;
  undefined8 local_400;
  undefined8 local_3f8;
  int aiStack_3e8 [40];
  int aiStack_348 [40];
  longlong alStack_2a8 [38];
  longlong alStack_178 [38];
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_538;
  lVar2 = 4;
  plVar9 = local_518;
  do {
    plVar6 = plVar9;
    *plVar6 = 0;
    plVar6[1] = 0;
    plVar6[2] = 0;
    lVar2 = lVar2 + -1;
    plVar6[3] = 0;
    plVar6[4] = 0;
    plVar6[5] = 0;
    plVar6[6] = 0;
    plVar6[7] = 0;
    plVar9 = plVar6 + 8;
  } while (lVar2 != 0);
  uVar1 = *(undefined8 *)(param_1 + 0x68);
  plVar6[8] = 0;
  plVar6[9] = 0;
  plVar6[10] = 0;
  plVar6[0xb] = 0;
  plVar6[0xc] = 0;
  plVar9 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0);
  local_518[1] = (**(code **)(*plVar9 + 0x70))(plVar9,uVar1);
  local_518[2] = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x70));
  local_518[3] = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x78));
  local_4f8 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x80));
  local_4f0 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x88));
  local_4e8 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x90));
  local_4e0 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x98));
  local_4d8 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xa0));
  local_4d0 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xa8));
  local_4c8 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xb0));
  local_4c0 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xb8));
  local_4b8 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xc0));
  local_4b0 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 200));
  local_4a8 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xd0));
  local_4a0 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xd8));
  local_498 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xe0));
  local_490 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xe8));
  local_488 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xf0));
  local_480 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0xf8));
  local_478 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x100));
  local_470 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x108));
  local_468 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x110));
  local_460 = 0;
  local_458 = 0;
  local_450 = 0;
  local_448 = 0;
  local_440 = 0;
  local_438 = 0;
  local_430 = 0;
  local_428 = 0;
  local_420 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x158));
  local_418 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x160));
  local_410 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x168));
  local_408 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x170));
  local_400 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x178));
  local_3f8 = (**(code **)(*plVar9 + 0x70))(plVar9,*(undefined8 *)(param_1 + 0x180));
  iVar11 = 0;
  plVar9 = local_518;
  lVar13 = 0x25;
  lVar2 = 0;
  lVar12 = 0;
  do {
    lVar3 = *plVar9;
    lVar4 = lVar2;
    lVar7 = lVar12;
    if (lVar3 != 0) {
      iVar11 = iVar11 + 1;
      lVar4 = lVar2 + 8;
      *(undefined8 *)((longlong)alStack_178 + lVar2) = *(undefined8 *)(lVar3 + 8);
      lVar7 = lVar12 + 4;
      *(undefined8 *)((longlong)alStack_2a8 + lVar2) = *(undefined8 *)(lVar3 + 0x18);
      *(int *)((longlong)aiStack_348 + lVar12) = (int)*(char *)(lVar3 + 0x20);
      *(int *)((longlong)aiStack_3e8 + lVar12) = (int)*(char *)(lVar3 + 0xc);
    }
    plVar9 = plVar9 + 1;
    lVar13 = lVar13 + -1;
    lVar2 = lVar4;
    lVar12 = lVar7;
  } while (lVar13 != 0);
  lVar2 = (longlong)iVar11;
  plVar6 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1ce8);
  plVar9 = plVar6 + *(int *)(DAT_7ff6ce7b77c8 + 0x1e98);
  for (; plVar6 != plVar9; plVar6 = plVar6 + 1) {
    lVar12 = *plVar6;
    uVar10 = 1;
    uVar14 = 0;
    pcVar5 = (char *)(lVar12 + 0xa8);
    plVar8 = (longlong *)(lVar12 + 0x68);
    lVar13 = 8;
    do {
      if ((*plVar8 != 0) && (lVar3 = 0, 0 < lVar2)) {
        do {
          if (((*plVar8 == alStack_2a8[lVar3]) && ((int)pcVar5[8] <= aiStack_3e8[lVar3])) &&
             ((*pcVar5 == '\0' || ((int)*pcVar5 == aiStack_348[lVar3])))) {
            uVar14 = uVar14 | uVar10;
            break;
          }
          lVar3 = lVar3 + 1;
        } while (lVar3 < lVar2);
      }
      uVar10 = uVar10 << 1 | (ulonglong)((longlong)uVar10 < 0);
      plVar8 = plVar8 + 1;
      pcVar5 = pcVar5 + 1;
      lVar13 = lVar13 + -1;
    } while (lVar13 != 0);
    if (uVar14 != 0) {
      Pc_OrRegister(param_3,lVar12,uVar14);
    }
  }
  plVar6 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1cf0);
  plVar9 = plVar6 + *(int *)(DAT_7ff6ce7b77c8 + 0x1e9c);
  do {
    if (plVar6 == plVar9) {
      return;
    }
    uVar10 = 1;
    uVar14 = 0;
    plVar8 = (longlong *)(*plVar6 + 0x68);
    lVar12 = 8;
    do {
      if ((*plVar8 != 0) && (lVar13 = 0, 0 < lVar2)) {
        do {
          if (*plVar8 == alStack_178[lVar13]) {
            uVar14 = uVar14 | uVar10;
            break;
          }
          lVar13 = lVar13 + 1;
        } while (lVar13 < lVar2);
      }
      uVar10 = uVar10 << 1 | (ulonglong)((longlong)uVar10 < 0);
      plVar8 = plVar8 + 1;
      lVar12 = lVar12 + -1;
    } while (lVar12 != 0);
    if (uVar14 != 0) {
      Pc_OrRegister(param_3,*plVar6,uVar14);
    }
    plVar6 = plVar6 + 1;
  } while( true );
}



// ===== sub_19040  AchievementUseGroceryEvent_Process  size=674 =====

void AchievementUseGroceryEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  char cVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong *plVar6;
  uint uVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  undefined8 *puVar10;
  ulonglong uVar11;
  
  uVar11 = *(ulonglong *)(param_1 + 0x68);
  puVar10 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0xf90);
  cVar2 = *(char *)((longlong)puVar10[1] + 0x31);
  puVar3 = puVar10;
  puVar8 = (undefined8 *)puVar10[1];
  while (cVar2 == '\0') {
    if ((ulonglong)puVar8[3] < uVar11) {
      puVar4 = (undefined8 *)puVar8[2];
      puVar8 = puVar3;
    }
    else {
      if ((*(char *)((longlong)puVar10 + 0x31) != '\0') && (uVar11 < (ulonglong)puVar8[3])) {
        puVar10 = puVar8;
      }
      puVar4 = (undefined8 *)*puVar8;
    }
    puVar3 = puVar8;
    puVar8 = puVar4;
    cVar2 = *(char *)((longlong)puVar4 + 0x31);
  }
  if (*(char *)((longlong)puVar10 + 0x31) == '\0') {
    puVar8 = (undefined8 *)*puVar10;
  }
  else {
    puVar8 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0xf90) + 8);
  }
  cVar2 = *(char *)((longlong)puVar8 + 0x31);
  while (cVar2 == '\0') {
    if (uVar11 < (ulonglong)puVar8[3]) {
      puVar4 = (undefined8 *)*puVar8;
      puVar10 = puVar8;
    }
    else {
      puVar4 = (undefined8 *)puVar8[2];
    }
    puVar8 = puVar4;
    cVar2 = *(char *)((longlong)puVar4 + 0x31);
  }
  while (puVar3 != puVar10) {
    Pc_AddRegister(param_3,puVar3[4],1);
    if (*(char *)((longlong)puVar3 + 0x31) == '\0') {
      puVar8 = (undefined8 *)puVar3[2];
      if (*(char *)((longlong)puVar8 + 0x31) == '\0') {
        cVar2 = *(char *)((longlong)*puVar8 + 0x31);
        puVar3 = puVar8;
        puVar8 = (undefined8 *)*puVar8;
        while (cVar2 == '\0') {
          cVar2 = *(char *)((longlong)*puVar8 + 0x31);
          puVar3 = puVar8;
          puVar8 = (undefined8 *)*puVar8;
        }
      }
      else {
        cVar2 = *(char *)((longlong)puVar3[1] + 0x31);
        puVar4 = (undefined8 *)puVar3[1];
        puVar8 = puVar3;
        while ((puVar3 = puVar4, cVar2 == '\0' && (puVar8 == (undefined8 *)puVar3[2]))) {
          cVar2 = *(char *)((longlong)puVar3[1] + 0x31);
          puVar4 = (undefined8 *)puVar3[1];
          puVar8 = puVar3;
        }
      }
    }
  }
  puVar10 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0xfb0);
  uVar11 = *(ulonglong *)(param_1 + 0x68);
  cVar2 = *(char *)((longlong)puVar10[1] + 0x31);
  puVar3 = puVar10;
  puVar8 = (undefined8 *)puVar10[1];
  while (cVar2 == '\0') {
    if ((ulonglong)puVar8[3] < uVar11) {
      puVar4 = (undefined8 *)puVar8[2];
      puVar8 = puVar3;
    }
    else {
      if ((*(char *)((longlong)puVar10 + 0x31) != '\0') && (uVar11 < (ulonglong)puVar8[3])) {
        puVar10 = puVar8;
      }
      puVar4 = (undefined8 *)*puVar8;
    }
    puVar3 = puVar8;
    puVar8 = puVar4;
    cVar2 = *(char *)((longlong)puVar4 + 0x31);
  }
  if (*(char *)((longlong)puVar10 + 0x31) == '\0') {
    puVar8 = (undefined8 *)*puVar10;
  }
  else {
    puVar8 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0xfb0) + 8);
  }
  cVar2 = *(char *)((longlong)puVar8 + 0x31);
  while (cVar2 == '\0') {
    if (uVar11 < (ulonglong)puVar8[3]) {
      puVar4 = (undefined8 *)*puVar8;
      puVar10 = puVar8;
    }
    else {
      puVar4 = (undefined8 *)puVar8[2];
    }
    puVar8 = puVar4;
    cVar2 = *(char *)((longlong)puVar4 + 0x31);
  }
  while (puVar3 != puVar10) {
    Pc_OrRegister(param_3,puVar3[4],(longlong)(1 << ((byte)*(undefined4 *)(puVar3 + 5) & 0x1f)));
    if (*(char *)((longlong)puVar3 + 0x31) == '\0') {
      puVar8 = (undefined8 *)puVar3[2];
      if (*(char *)((longlong)puVar8 + 0x31) == '\0') {
        cVar2 = *(char *)((longlong)*puVar8 + 0x31);
        puVar3 = puVar8;
        puVar8 = (undefined8 *)*puVar8;
        while (cVar2 == '\0') {
          cVar2 = *(char *)((longlong)*puVar8 + 0x31);
          puVar3 = puVar8;
          puVar8 = (undefined8 *)*puVar8;
        }
      }
      else {
        cVar2 = *(char *)((longlong)puVar3[1] + 0x31);
        puVar4 = (undefined8 *)puVar3[1];
        puVar8 = puVar3;
        while ((puVar3 = puVar4, cVar2 == '\0' && (puVar8 == (undefined8 *)puVar3[2]))) {
          cVar2 = *(char *)((longlong)puVar3[1] + 0x31);
          puVar4 = (undefined8 *)puVar3[1];
          puVar8 = puVar3;
        }
      }
    }
  }
  lVar5 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x68));
  plVar9 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d08);
  plVar1 = plVar9 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ea8);
  do {
    if (plVar9 == plVar1) {
      return;
    }
    uVar7 = 0;
    plVar6 = (longlong *)(*plVar9 + 0x68);
    do {
      if ((*plVar6 != 0) && (*plVar6 == *(longlong *)(lVar5 + 0x18))) {
        uVar11 = 1L << ((byte)uVar7 & 0x3f);
        if (uVar11 != 0) {
          Pc_OrRegister(param_3,*plVar9,uVar11);
        }
        break;
      }
      uVar7 = uVar7 + 1;
      plVar6 = plVar6 + 1;
    } while (uVar7 < 8);
    plVar9 = plVar9 + 1;
  } while( true );
}



// ===== sub_192F0  AchievementExpandInventoryEvent_Process  size=25 =====

void AchievementExpandInventoryEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  Pc_SetSizes(param_3,*(char *)(param_1 + 0x68),*(char *)(param_1 + 0x6a),*(char *)(param_1 + 0x69))
  ;
  return;
}



// ===== sub_19310  AchievementQuestCompleteEvent_Process  size=557 =====

void AchievementQuestCompleteEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  ulonglong uVar9;
  longlong *plVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  
  uVar9 = (ulonglong)*(short *)(param_1 + 0x68);
  puVar12 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x10b0);
  cVar1 = *(char *)((longlong)puVar12[1] + 0x31);
  puVar5 = puVar12;
  puVar8 = (undefined8 *)puVar12[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar8[3] < uVar9) {
      puVar6 = (undefined8 *)puVar8[2];
      puVar8 = puVar5;
    }
    else {
      if ((*(char *)((longlong)puVar12 + 0x31) != '\0') && (uVar9 < (ulonglong)puVar8[3])) {
        puVar12 = puVar8;
      }
      puVar6 = (undefined8 *)*puVar8;
    }
    puVar5 = puVar8;
    puVar8 = puVar6;
    cVar1 = *(char *)((longlong)puVar6 + 0x31);
  }
  if (*(char *)((longlong)puVar12 + 0x31) == '\0') {
    puVar8 = (undefined8 *)*puVar12;
  }
  else {
    puVar8 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x10b0) + 8);
  }
  cVar1 = *(char *)((longlong)puVar8 + 0x31);
  while (cVar1 == '\0') {
    if (uVar9 < (ulonglong)puVar8[3]) {
      puVar6 = (undefined8 *)*puVar8;
      puVar12 = puVar8;
    }
    else {
      puVar6 = (undefined8 *)puVar8[2];
    }
    puVar8 = puVar6;
    cVar1 = *(char *)((longlong)puVar6 + 0x31);
  }
  while (puVar5 != puVar12) {
    lVar2 = *(longlong *)(puVar5[4] + 0x68);
    if ((lVar2 == 0) || (lVar2 == *(short *)(param_1 + 0x68))) {
      Pc_AddRegister(param_3,puVar5[4],1);
    }
    if (*(char *)((longlong)puVar5 + 0x31) == '\0') {
      puVar8 = (undefined8 *)puVar5[2];
      if (*(char *)((longlong)puVar8 + 0x31) == '\0') {
        cVar1 = *(char *)((longlong)*puVar8 + 0x31);
        puVar5 = puVar8;
        puVar8 = (undefined8 *)*puVar8;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar8 + 0x31);
          puVar5 = puVar8;
          puVar8 = (undefined8 *)*puVar8;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar5[1] + 0x31);
        puVar6 = (undefined8 *)puVar5[1];
        puVar8 = puVar5;
        while ((puVar5 = puVar6, cVar1 == '\0' && (puVar8 == (undefined8 *)puVar5[2]))) {
          cVar1 = *(char *)((longlong)puVar5[1] + 0x31);
          puVar6 = (undefined8 *)puVar5[1];
          puVar8 = puVar5;
        }
      }
    }
  }
  plVar7 = (longlong *)
           (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0xe80) + 0x60))
                     (*(longlong **)(DAT_7ff6ce7b77c8 + 0xe80),*(undefined2 *)(param_1 + 0x68));
  if (plVar7 != (longlong *)0x0) {
    lVar2 = *plVar7;
    plVar10 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d48);
    plVar11 = plVar10 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ec8);
    for (; plVar10 != plVar11; plVar10 = plVar10 + 1) {
      lVar3 = *plVar10;
      if (((*(char *)(lVar3 + 0x68) == '\0') || (*(char *)(lVar2 + 0x19) == *(char *)(lVar3 + 0x68))
          ) && ((*(char *)(lVar3 + 0x69) == '\0' ||
                (*(char *)(lVar2 + 0x1a) == *(char *)(lVar3 + 0x69))))) {
        Pc_AddRegister(param_3,lVar3,1);
      }
    }
    if (((*(char *)(lVar2 + 0x18) == '\x05') || (*(char *)(lVar2 + 0x18) == '\x06')) &&
       ((longlong *)plVar7[0x2a] != (longlong *)0x0)) {
      plVar11 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d50);
      lVar2 = *(longlong *)plVar7[0x2a];
      plVar7 = plVar11 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ecc);
      for (; plVar11 != plVar7; plVar11 = plVar11 + 1) {
        lVar3 = *plVar11;
        lVar4 = *(longlong *)(lVar2 + 0x10);
        if (((lVar4 == *(longlong *)(lVar3 + 0x70)) && (lVar4 != 0)) &&
           (*(char *)(lVar2 + 0x18) == *(char *)(lVar3 + 0x78))) {
          Pc_AddRegister(param_3,lVar3,1);
        }
      }
    }
  }
  return;
}



// ===== sub_19540  AchievementUseSkillToNpcEvent_Process  size=680 =====

void AchievementUseSkillToNpcEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  
  uVar2 = *(ulonglong *)(param_1 + 0x68);
  puVar8 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x1010);
  cVar1 = *(char *)((longlong)puVar8[1] + 0x31);
  puVar4 = puVar8;
  puVar7 = (undefined8 *)puVar8[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar7[3] < uVar2) {
      puVar6 = (undefined8 *)puVar7[2];
      puVar7 = puVar4;
    }
    else {
      if ((*(char *)((longlong)puVar8 + 0x31) != '\0') && (uVar2 < (ulonglong)puVar7[3])) {
        puVar8 = puVar7;
      }
      puVar6 = (undefined8 *)*puVar7;
    }
    puVar4 = puVar7;
    puVar7 = puVar6;
    cVar1 = *(char *)((longlong)puVar6 + 0x31);
  }
  if (*(char *)((longlong)puVar8 + 0x31) == '\0') {
    puVar7 = (undefined8 *)*puVar8;
  }
  else {
    puVar7 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x1010) + 8);
  }
  cVar1 = *(char *)((longlong)puVar7 + 0x31);
  while (cVar1 == '\0') {
    if (uVar2 < (ulonglong)puVar7[3]) {
      puVar6 = (undefined8 *)*puVar7;
      puVar8 = puVar7;
    }
    else {
      puVar6 = (undefined8 *)puVar7[2];
    }
    puVar7 = puVar6;
    cVar1 = *(char *)((longlong)puVar6 + 0x31);
  }
  do {
    if (puVar4 == puVar8) {
      puVar8 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x1090);
      uVar2 = *(ulonglong *)(param_1 + 0x68);
      cVar1 = *(char *)((longlong)puVar8[1] + 0x31);
      puVar4 = puVar8;
      puVar7 = (undefined8 *)puVar8[1];
      while (cVar1 == '\0') {
        if ((ulonglong)puVar7[3] < uVar2) {
          puVar6 = (undefined8 *)puVar7[2];
          puVar7 = puVar4;
        }
        else {
          if ((*(char *)((longlong)puVar8 + 0x31) != '\0') && (uVar2 < (ulonglong)puVar7[3])) {
            puVar8 = puVar7;
          }
          puVar6 = (undefined8 *)*puVar7;
        }
        puVar4 = puVar7;
        puVar7 = puVar6;
        cVar1 = *(char *)((longlong)puVar6 + 0x31);
      }
      if (*(char *)((longlong)puVar8 + 0x31) == '\0') {
        puVar7 = (undefined8 *)*puVar8;
      }
      else {
        puVar7 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x1090) + 8);
      }
      cVar1 = *(char *)((longlong)puVar7 + 0x31);
      while (cVar1 == '\0') {
        if (uVar2 < (ulonglong)puVar7[3]) {
          puVar6 = (undefined8 *)*puVar7;
          puVar8 = puVar7;
        }
        else {
          puVar6 = (undefined8 *)puVar7[2];
        }
        puVar7 = puVar6;
        cVar1 = *(char *)((longlong)puVar6 + 0x31);
      }
      while (puVar4 != puVar8) {
        lVar3 = *(longlong *)(puVar4[4] + 0x70);
        if ((lVar3 == 0) || (lVar3 == *(longlong *)(param_1 + 0x70))) {
          Pc_AddRegister(param_3,puVar4[4],1);
        }
        if (*(char *)((longlong)puVar4 + 0x31) == '\0') {
          puVar7 = (undefined8 *)puVar4[2];
          if (*(char *)((longlong)puVar7 + 0x31) == '\0') {
            cVar1 = *(char *)((longlong)*puVar7 + 0x31);
            puVar4 = puVar7;
            puVar7 = (undefined8 *)*puVar7;
            while (cVar1 == '\0') {
              cVar1 = *(char *)((longlong)*puVar7 + 0x31);
              puVar4 = puVar7;
              puVar7 = (undefined8 *)*puVar7;
            }
          }
          else {
            cVar1 = *(char *)((longlong)puVar4[1] + 0x31);
            puVar6 = (undefined8 *)puVar4[1];
            puVar7 = puVar4;
            while ((puVar4 = puVar6, cVar1 == '\0' && (puVar7 == (undefined8 *)puVar4[2]))) {
              cVar1 = *(char *)((longlong)puVar4[1] + 0x31);
              puVar6 = (undefined8 *)puVar4[1];
              puVar7 = puVar4;
            }
          }
        }
      }
      return;
    }
    lVar3 = puVar4[4];
    plVar5 = (longlong *)(lVar3 + 0x98);
    if (plVar5 != (longlong *)(lVar3 + 0xb8)) {
      do {
        if (*plVar5 == *(longlong *)(param_1 + 0x70)) {
          if ((*(char *)(lVar3 + 0xb9) != '\0') && (*(char *)(param_1 + 0x89) == '\0')) break;
          cVar1 = *(char *)(lVar3 + 0xb8);
          if (cVar1 != '\0') {
            if (cVar1 < 'A') {
              uVar2 = *(ulonglong *)(param_1 + 0x78) >> ((ulonglong)((int)cVar1 - 1U & 0xff) & 0x3f)
              ;
            }
            else {
              if (0x80 < cVar1) break;
              uVar2 = *(ulonglong *)(param_1 + 0x80) >>
                      ((ulonglong)((int)cVar1 - 0x41U & 0xff) & 0x3f);
            }
            if ((uVar2 & 1) == 0) break;
          }
          Pc_AddRegister(param_3,lVar3,1);
          break;
        }
        plVar5 = plVar5 + 1;
      } while (plVar5 != (longlong *)(lVar3 + 0xb8));
    }
    if (*(char *)((longlong)puVar4 + 0x31) == '\0') {
      puVar7 = (undefined8 *)puVar4[2];
      if (*(char *)((longlong)puVar7 + 0x31) == '\0') {
        cVar1 = *(char *)((longlong)*puVar7 + 0x31);
        puVar4 = puVar7;
        puVar7 = (undefined8 *)*puVar7;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar7 + 0x31);
          puVar4 = puVar7;
          puVar7 = (undefined8 *)*puVar7;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar4[1] + 0x31);
        puVar6 = (undefined8 *)puVar4[1];
        puVar7 = puVar4;
        while ((puVar4 = puVar6, cVar1 == '\0' && (puVar7 == (undefined8 *)puVar4[2]))) {
          cVar1 = *(char *)((longlong)puVar4[1] + 0x31);
          puVar6 = (undefined8 *)puVar4[1];
          puVar7 = puVar4;
        }
      }
    }
  } while( true );
}



// ===== sub_197F0  AchievementDefendNpcSkillEvent_Process  size=919 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementDefendNpcSkillEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  uint uVar10;
  undefined8 *puVar11;
  longlong lVar12;
  bool bVar13;
  undefined1 auStack_c8 [32];
  ulonglong local_a8 [14];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_c8;
  bVar13 = *(ulonglong *)(param_1 + 0x80) != 0;
  if (bVar13) {
    local_a8[0] = *(ulonglong *)(param_1 + 0x80);
  }
  uVar10 = (uint)bVar13;
  if ((*(ulonglong *)(param_1 + 0x88) != 0) && (bVar13 < 0xd)) {
    uVar10 = bVar13 + 1;
    local_a8[(int)(uint)bVar13] = *(ulonglong *)(param_1 + 0x88);
  }
  if ((*(ulonglong *)(param_1 + 0x90) != 0) && (uVar10 < 0xd)) {
    lVar5 = (longlong)(int)uVar10;
    uVar10 = uVar10 + 1;
    local_a8[lVar5] = *(ulonglong *)(param_1 + 0x90);
  }
  if ((*(ulonglong *)(param_1 + 0x98) != 0) && (uVar10 < 0xd)) {
    lVar5 = (longlong)(int)uVar10;
    uVar10 = uVar10 + 1;
    local_a8[lVar5] = *(ulonglong *)(param_1 + 0x98);
  }
  if ((*(ulonglong *)(param_1 + 0xa0) != 0) && (uVar10 < 0xd)) {
    lVar5 = (longlong)(int)uVar10;
    uVar10 = uVar10 + 1;
    local_a8[lVar5] = *(ulonglong *)(param_1 + 0xa0);
  }
  if ((*(ulonglong *)(param_1 + 0xa8) != 0) && (uVar10 < 0xd)) {
    lVar5 = (longlong)(int)uVar10;
    uVar10 = uVar10 + 1;
    local_a8[lVar5] = *(ulonglong *)(param_1 + 0xa8);
  }
  if ((*(ulonglong *)(param_1 + 0xb0) != 0) && (uVar10 < 0xd)) {
    lVar5 = (longlong)(int)uVar10;
    uVar10 = uVar10 + 1;
    local_a8[lVar5] = *(ulonglong *)(param_1 + 0xb0);
  }
  if ((*(ulonglong *)(param_1 + 0xb8) != 0) && (uVar10 < 0xd)) {
    lVar5 = (longlong)(int)uVar10;
    uVar10 = uVar10 + 1;
    local_a8[lVar5] = *(ulonglong *)(param_1 + 0xb8);
  }
  if ((*(ulonglong *)(param_1 + 0xc0) != 0) && (uVar10 < 0xd)) {
    lVar5 = (longlong)(int)uVar10;
    uVar10 = uVar10 + 1;
    local_a8[lVar5] = *(ulonglong *)(param_1 + 0xc0);
  }
  if ((*(ulonglong *)(param_1 + 200) != 0) && (uVar10 < 0xd)) {
    lVar5 = (longlong)(int)uVar10;
    uVar10 = uVar10 + 1;
    local_a8[lVar5] = *(ulonglong *)(param_1 + 200);
  }
  uVar2 = *(ulonglong *)(param_1 + 0x70);
  puVar11 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x1030);
  cVar1 = *(char *)((longlong)puVar11[1] + 0x31);
  puVar4 = puVar11;
  puVar8 = (undefined8 *)puVar11[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar8[3] < uVar2) {
      puVar6 = (undefined8 *)puVar8[2];
      puVar8 = puVar4;
    }
    else {
      if ((*(char *)((longlong)puVar11 + 0x31) != '\0') && (uVar2 < (ulonglong)puVar8[3])) {
        puVar11 = puVar8;
      }
      puVar6 = (undefined8 *)*puVar8;
    }
    puVar4 = puVar8;
    puVar8 = puVar6;
    cVar1 = *(char *)((longlong)puVar6 + 0x31);
  }
  if (*(char *)((longlong)puVar11 + 0x31) == '\0') {
    puVar8 = (undefined8 *)*puVar11;
  }
  else {
    puVar8 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x1030) + 8);
  }
  cVar1 = *(char *)((longlong)puVar8 + 0x31);
  while (cVar1 == '\0') {
    if (uVar2 < (ulonglong)puVar8[3]) {
      puVar6 = (undefined8 *)*puVar8;
      puVar11 = puVar8;
    }
    else {
      puVar6 = (undefined8 *)puVar8[2];
    }
    puVar8 = puVar6;
    cVar1 = *(char *)((longlong)puVar6 + 0x31);
  }
  lVar5 = DAT_7ff6ce7b77c8;
  do {
    if (puVar4 == puVar11) {
      return;
    }
    lVar3 = puVar4[4];
    if (*(char *)(lVar3 + 0x9a) == *(char *)(param_1 + 0x78)) {
      bVar13 = false;
      lVar12 = 0;
      if ((longlong)(int)uVar10 != 0) {
        do {
          if (bVar13) goto LAB_7ff6ce719ae9;
          puVar8 = *(undefined8 **)(lVar5 + 0x1730);
          uVar2 = local_a8[lVar12];
          cVar1 = *(char *)((longlong)puVar8[1] + 0x31);
          puVar6 = puVar8;
          puVar9 = (undefined8 *)puVar8[1];
          while (cVar1 == '\0') {
            if ((ulonglong)puVar9[3] < uVar2) {
              puVar7 = (undefined8 *)puVar9[2];
              puVar9 = puVar6;
            }
            else {
              if ((*(char *)((longlong)puVar8 + 0x31) != '\0') && (uVar2 < (ulonglong)puVar9[3])) {
                puVar8 = puVar9;
              }
              puVar7 = (undefined8 *)*puVar9;
            }
            puVar6 = puVar9;
            puVar9 = puVar7;
            cVar1 = *(char *)((longlong)puVar7 + 0x31);
          }
          if (*(char *)((longlong)puVar8 + 0x31) == '\0') {
            puVar9 = (undefined8 *)*puVar8;
          }
          else {
            puVar9 = *(undefined8 **)(*(longlong *)(lVar5 + 0x1730) + 8);
          }
          cVar1 = *(char *)((longlong)puVar9 + 0x31);
          while (cVar1 == '\0') {
            if (uVar2 < (ulonglong)puVar9[3]) {
              puVar7 = (undefined8 *)*puVar9;
              puVar8 = puVar9;
            }
            else {
              puVar7 = (undefined8 *)puVar9[2];
            }
            puVar9 = puVar7;
            cVar1 = *(char *)((longlong)puVar7 + 0x31);
          }
          if (puVar6 != puVar8) {
            do {
              if (*(longlong *)(lVar3 + 8) == *(longlong *)(puVar6[4] + 8)) {
                bVar13 = true;
                break;
              }
              if (*(char *)((longlong)puVar6 + 0x31) == '\0') {
                puVar9 = (undefined8 *)puVar6[2];
                if (*(char *)((longlong)puVar9 + 0x31) == '\0') {
                  cVar1 = *(char *)((longlong)*puVar9 + 0x31);
                  puVar6 = puVar9;
                  puVar9 = (undefined8 *)*puVar9;
                  while (cVar1 == '\0') {
                    cVar1 = *(char *)((longlong)*puVar9 + 0x31);
                    puVar6 = puVar9;
                    puVar9 = (undefined8 *)*puVar9;
                  }
                }
                else {
                  cVar1 = *(char *)((longlong)puVar6[1] + 0x31);
                  puVar7 = (undefined8 *)puVar6[1];
                  puVar9 = puVar6;
                  while ((puVar6 = puVar7, cVar1 == '\0' && (puVar9 == (undefined8 *)puVar6[2]))) {
                    cVar1 = *(char *)((longlong)puVar6[1] + 0x31);
                    puVar7 = (undefined8 *)puVar6[1];
                    puVar9 = puVar6;
                  }
                }
              }
            } while (puVar6 != puVar8);
          }
          lVar12 = lVar12 + 1;
        } while (lVar12 < (int)uVar10);
        if (bVar13) {
LAB_7ff6ce719ae9:
          Pc_AddRegister(param_3,lVar3,1);
          lVar5 = DAT_7ff6ce7b77c8;
        }
      }
    }
    if (*(char *)((longlong)puVar4 + 0x31) == '\0') {
      puVar8 = (undefined8 *)puVar4[2];
      if (*(char *)((longlong)puVar8 + 0x31) == '\0') {
        cVar1 = *(char *)((longlong)*puVar8 + 0x31);
        puVar4 = puVar8;
        puVar8 = (undefined8 *)*puVar8;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar8 + 0x31);
          puVar4 = puVar8;
          puVar8 = (undefined8 *)*puVar8;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar4[1] + 0x31);
        puVar6 = (undefined8 *)puVar4[1];
        puVar8 = puVar4;
        while ((puVar4 = puVar6, cVar1 == '\0' && (puVar8 == (undefined8 *)puVar4[2]))) {
          cVar1 = *(char *)((longlong)puVar4[1] + 0x31);
          puVar6 = (undefined8 *)puVar4[1];
          puVar8 = puVar4;
        }
      }
    }
  } while( true );
}



// ===== sub_19B90  AchievementIncrementRegisterFromClientEvent_Process  size=220 =====

void AchievementIncrementRegisterFromClientEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong lVar1;
  
  lVar1 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0xe0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0xe0),(longlong)*(short *)(param_1 + 0x68));
  if (lVar1 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementEvent.cpp",0x30d,
             (ushort *)
             L"[achievement-event], invalid register id, pcdbid:0x%I64x, cluster-id:%d, register-id:%d, register-value:%d"
             ,*(undefined8 *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x3a),
             (int)*(short *)(param_1 + 0x68),(int)*(short *)(param_1 + 0x6a));
    return;
  }
  if (*(char *)(lVar1 + 0x22) == '\0') {
    LogWrite(0,(ushort *)L"ProcessAchievementEvent.cpp",0x313,
             (ushort *)
             L"[achievement-event], cannot increment from client, pcdbid:0x%I64x, cluster-id:%d, register-id:%d, register-value:%d"
             ,*(undefined8 *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x3a),
             (int)*(short *)(param_1 + 0x68),(int)*(short *)(param_1 + 0x6a));
    return;
  }
  Pc_AddRegister(param_3,lVar1,(longlong)*(short *)(param_1 + 0x6a));
  return;
}



// ===== sub_19C70  AchievementCompleteRequestFromClientEvent_Process  size=325 =====

void AchievementCompleteRequestFromClientEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  undefined4 uVar1;
  longlong lVar2;
  __time64_t _Var3;
  undefined8 local_res8;
  
  uVar1 = *(undefined4 *)(param_1 + 0x68);
  local_res8 = (ulonglong)CONCAT14(*(undefined1 *)(param_3 + 0x116),uVar1);
  lVar2 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x80),local_res8);
  if (lVar2 == 0) {
    lVar2 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))
                      (*(longlong **)(DAT_7ff6ce7b77c8 + 0x80),uVar1);
    if (lVar2 == 0) {
      LogWrite(0,(ushort *)L"ProcessAchievementEvent.cpp",0x325,
               (ushort *)
               L"[achievement-event], invalid achievement id / step, pcdbid:0x%I64x, cluster-id:%d, achievement-id:%d, achievement-step:%d"
               ,*(undefined8 *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x3a),
               (int)*(short *)(param_1 + 0x68),(int)*(short *)(param_1 + 0x6a));
      return;
    }
  }
  if (*(char *)(lVar2 + 0x19) == '\0') {
    LogWrite(0,(ushort *)L"ProcessAchievementEvent.cpp",0x32c,
             (ushort *)
             L"[achievement-event], cannot complete from client, pcdbid:0x%I64x, cluster-id:%d, achievement-id:%d, achievement-step:%d"
             ,*(undefined8 *)(param_1 + 0x28),(int)*(short *)(param_1 + 0x3a),
             (int)*(short *)(param_1 + 0x68),(int)*(short *)(param_1 + 0x6a));
    return;
  }
  _Var3 = _time64((__time64_t *)0x0);
  Pc_CompleteAchievement(param_3,_Var3,lVar2);
  return;
}



// ===== sub_19DC0  AchievementPcExhaustionEvent_Process  size=90 =====

void AchievementPcExhaustionEvent_Process(undefined8 param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar2 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d28);
  plVar1 = plVar2 + *(int *)(DAT_7ff6ce7b77c8 + 0x1eb8);
  for (; plVar2 != plVar1; plVar2 = plVar2 + 1) {
    Pc_AddRegister(param_3,*plVar2,1);
  }
  return;
}



// ===== sub_19E20  AchievementPcDeadEvent_Process  size=135 =====

void AchievementPcDeadEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  
  plVar3 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d30);
  plVar1 = plVar3 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ebc);
  for (; plVar3 != plVar1; plVar3 = plVar3 + 1) {
    lVar2 = *plVar3;
    if (((*(char *)(lVar2 + 0x68) == '\0') || (*(char *)(param_1 + 0x69) != '\0')) &&
       ((*(char *)(lVar2 + 0x69) == '\0' || (*(char *)(param_1 + 0x68) != '\0')))) {
      Pc_AddRegister(param_3,lVar2,1);
    }
  }
  return;
}



// ===== sub_19EB0  AchievementPcLevelUpEvent_Process  size=20 =====

void AchievementPcLevelUpEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  Pc_SetLevelMastery(param_3,*(short *)(param_1 + 0x6a),*(short *)(param_1 + 0x6c));
  return;
}



// ===== sub_19ED0  AchievementManipulateEnv2Event_Process  size=320 =====

void AchievementManipulateEnv2Event_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  
  uVar2 = *(ulonglong *)(param_1 + 0x68);
  puVar6 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x1150);
  cVar1 = *(char *)((longlong)puVar6[1] + 0x31);
  puVar3 = puVar6;
  puVar5 = (undefined8 *)puVar6[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar5[3] < uVar2) {
      puVar4 = (undefined8 *)puVar5[2];
      puVar5 = puVar3;
    }
    else {
      if ((*(char *)((longlong)puVar6 + 0x31) != '\0') && (uVar2 < (ulonglong)puVar5[3])) {
        puVar6 = puVar5;
      }
      puVar4 = (undefined8 *)*puVar5;
    }
    puVar3 = puVar5;
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  if (*(char *)((longlong)puVar6 + 0x31) == '\0') {
    puVar5 = (undefined8 *)*puVar6;
  }
  else {
    puVar5 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x1150) + 8);
  }
  cVar1 = *(char *)((longlong)puVar5 + 0x31);
  while (cVar1 == '\0') {
    if (uVar2 < (ulonglong)puVar5[3]) {
      puVar4 = (undefined8 *)*puVar5;
      puVar6 = puVar5;
    }
    else {
      puVar4 = (undefined8 *)puVar5[2];
    }
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  while (puVar3 != puVar6) {
    cVar1 = *(char *)((longlong)*(int *)(puVar3 + 5) + 0xa8 + puVar3[4]);
    if ((cVar1 == '\0') || (cVar1 == *(char *)(param_1 + 0x70))) {
      Pc_AddRegister(param_3,puVar3[4],1);
    }
    if (*(char *)((longlong)puVar3 + 0x31) == '\0') {
      puVar5 = (undefined8 *)puVar3[2];
      if (*(char *)((longlong)puVar5 + 0x31) == '\0') {
        cVar1 = *(char *)((longlong)*puVar5 + 0x31);
        puVar3 = puVar5;
        puVar5 = (undefined8 *)*puVar5;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar5 + 0x31);
          puVar3 = puVar5;
          puVar5 = (undefined8 *)*puVar5;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
        puVar4 = (undefined8 *)puVar3[1];
        puVar5 = puVar3;
        while ((puVar3 = puVar4, cVar1 == '\0' && (puVar5 == (undefined8 *)puVar3[2]))) {
          cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
          puVar4 = (undefined8 *)puVar3[1];
          puVar5 = puVar3;
        }
      }
    }
  }
  return;
}



// ===== sub_1A010  AchievementExchangeFactionScoreEvent_Process  size=135 =====

void AchievementExchangeFactionScoreEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  
  plVar3 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d70);
  plVar1 = plVar3 + *(int *)(DAT_7ff6ce7b77c8 + 0x1edc);
  for (; plVar3 != plVar1; plVar3 = plVar3 + 1) {
    lVar2 = *plVar3;
    if (((*(longlong *)(lVar2 + 0x68) == 0) ||
        (*(longlong *)(lVar2 + 0x68) == *(longlong *)(param_1 + 0x68))) &&
       ((int)*(char *)(lVar2 + 0x70) <= *(int *)(param_1 + 0x70))) {
      Pc_AddRegister(param_3,lVar2,1);
    }
  }
  return;
}



// ===== sub_1A0A0  AchievementTeleportEvent_Process  size=126 =====

void AchievementTeleportEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  
  plVar3 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d78);
  plVar1 = plVar3 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ee0);
  for (; plVar3 != plVar1; plVar3 = plVar3 + 1) {
    lVar2 = *(longlong *)(*plVar3 + 0x68);
    if ((lVar2 == 0) || (lVar2 == *(longlong *)(param_1 + 0x68))) {
      Pc_AddRegister(param_3,*plVar3,1);
    }
  }
  return;
}



// ===== sub_1A120  AchievementDetachPostAttachmentEvent_Process  size=1079 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementDetachPostAttachmentEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  char cVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  uint uVar9;
  uint uVar10;
  longlong lVar11;
  ulonglong uVar12;
  longlong *plVar13;
  char cVar14;
  bool bVar15;
  undefined1 auStack_f8 [32];
  undefined8 local_d8;
  int local_d0;
  int local_c8;
  int local_b8 [12];
  longlong local_88 [10];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_f8;
  bVar15 = *(longlong *)(param_1 + 0x68) != 0;
  if (bVar15) {
    local_88[0] = *(longlong *)(param_1 + 0x68);
    local_b8[0] = *(int *)(param_1 + 0xb8);
  }
  uVar9 = (uint)bVar15;
  if (*(longlong *)(param_1 + 0x70) != 0) {
    uVar10 = (uint)bVar15;
    uVar9 = uVar10 + 1;
    local_88[(int)uVar10] = *(longlong *)(param_1 + 0x70);
    local_b8[(int)uVar10] = *(int *)(param_1 + 0xbc);
  }
  uVar10 = uVar9;
  if (*(longlong *)(param_1 + 0x78) != 0) {
    uVar10 = uVar9 + 1;
    local_88[(int)uVar9] = *(longlong *)(param_1 + 0x78);
    local_b8[(int)uVar9] = *(int *)(param_1 + 0xc0);
  }
  uVar9 = uVar10;
  if (*(longlong *)(param_1 + 0x80) != 0) {
    uVar9 = uVar10 + 1;
    local_88[(int)uVar10] = *(longlong *)(param_1 + 0x80);
    local_b8[(int)uVar10] = *(int *)(param_1 + 0xc4);
  }
  uVar10 = uVar9;
  if (*(longlong *)(param_1 + 0x88) != 0) {
    uVar10 = uVar9 + 1;
    local_88[(int)uVar9] = *(longlong *)(param_1 + 0x88);
    local_b8[(int)uVar9] = *(int *)(param_1 + 200);
  }
  uVar9 = uVar10;
  if (*(longlong *)(param_1 + 0x90) != 0) {
    uVar9 = uVar10 + 1;
    local_88[(int)uVar10] = *(longlong *)(param_1 + 0x90);
    local_b8[(int)uVar10] = *(int *)(param_1 + 0xcc);
  }
  uVar10 = uVar9;
  if (*(longlong *)(param_1 + 0x98) != 0) {
    uVar10 = uVar9 + 1;
    local_88[(int)uVar9] = *(longlong *)(param_1 + 0x98);
    local_b8[(int)uVar9] = *(int *)(param_1 + 0xd0);
  }
  uVar9 = uVar10;
  if (*(longlong *)(param_1 + 0xa0) != 0) {
    uVar9 = uVar10 + 1;
    local_88[(int)uVar10] = *(longlong *)(param_1 + 0xa0);
    local_b8[(int)uVar10] = *(int *)(param_1 + 0xd4);
  }
  uVar10 = uVar9;
  if (*(longlong *)(param_1 + 0xa8) != 0) {
    uVar10 = uVar9 + 1;
    local_88[(int)uVar9] = *(longlong *)(param_1 + 0xa8);
    local_b8[(int)uVar9] = *(int *)(param_1 + 0xd8);
  }
  uVar9 = uVar10;
  if (*(longlong *)(param_1 + 0xb0) != 0) {
    uVar9 = uVar10 + 1;
    local_88[(int)uVar10] = *(longlong *)(param_1 + 0xb0);
    local_b8[(int)uVar10] = *(int *)(param_1 + 0xdc);
  }
  local_c8 = (int)*(char *)(param_1 + 0xe0);
  switch(*(char *)(param_1 + 0xe0)) {
  case '\0':
    cVar14 = '\0';
    break;
  case '\x01':
    cVar14 = '\x01';
    break;
  case '\x02':
    cVar14 = '\x02';
    break;
  case '\x03':
    cVar14 = '\x03';
    break;
  case '\x04':
    cVar14 = '\x04';
    break;
  case '\x05':
    cVar14 = '\x05';
    break;
  case '\x06':
    cVar14 = '\x06';
    break;
  case '\a':
    cVar14 = '\a';
    break;
  case '\b':
    cVar14 = '\b';
    break;
  case '\t':
    cVar14 = '\t';
    break;
  default:
    local_d0 = (int)*(short *)(param_3 + 0xcc);
    local_d8 = *(undefined8 *)(param_3 + 0x40);
    LogWrite(0,(ushort *)L"ProcessAchievementEvent.cpp",0x3cf,
             (ushort *)
             L"[achievement-event], unknown delivery reason, pcdbid:0x%I64x, cluster-id:%d, reason:%d"
            );
    return;
  }
  plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e20);
  plVar1 = plVar8 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f34);
  for (; plVar8 != plVar1; plVar8 = plVar8 + 1) {
    lVar11 = *plVar8;
    cVar2 = *(char *)(lVar11 + 0x68);
    if (((cVar2 == '\0') || (((cVar2 == '\n' && ((byte)(cVar14 - 6U) < 2)) || (cVar2 == cVar14))))
       && ((*(int *)(lVar11 + 0x6c) == 0 ||
           ((longlong)*(int *)(lVar11 + 0x6c) <= *(longlong *)(param_1 + 0xe8))))) {
      Pc_AddRegister(param_3,lVar11,1);
    }
  }
  if (0 < *(longlong *)(param_1 + 0xe8)) {
    plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e28);
    plVar1 = plVar8 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f38);
    for (; plVar8 != plVar1; plVar8 = plVar8 + 1) {
      cVar2 = *(char *)(*plVar8 + 0x68);
      if (((cVar2 == '\0') || ((cVar2 == '\n' && ((byte)(cVar14 - 6U) < 2)))) || (cVar2 == cVar14))
      {
        Pc_AddRegister(param_3,*plVar8,*(longlong *)(param_1 + 0xe8));
      }
    }
  }
  if (uVar9 != 0) {
    plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e30);
    lVar11 = (longlong)(int)uVar9;
    plVar1 = plVar8 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f3c);
    for (; plVar8 != plVar1; plVar8 = plVar8 + 1) {
      lVar3 = *plVar8;
      cVar2 = *(char *)(lVar3 + 0x70);
      if ((cVar2 == '\0') || (((cVar2 == '\n' && ((byte)(cVar14 - 6U) < 2)) || (cVar2 == cVar14))))
      {
        iVar6 = 0;
        lVar4 = 0;
        if (lVar11 != 0) {
          do {
            if (local_88[lVar4] == *(longlong *)(lVar3 + 0x68)) {
              iVar6 = iVar6 + local_b8[lVar4];
            }
            lVar4 = lVar4 + 1;
          } while (lVar4 < lVar11);
          if (0 < iVar6) {
            Pc_AddRegister(param_3,lVar3,(longlong)iVar6);
          }
        }
      }
    }
    plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e38);
    plVar1 = plVar8 + *(int *)(DAT_7ff6ce7b77c8 + 8000);
    for (; plVar8 != plVar1; plVar8 = plVar8 + 1) {
      lVar3 = *plVar8;
      cVar2 = *(char *)(lVar3 + 0xa8);
      if (((cVar2 == '\0') || ((cVar2 == '\n' && ((byte)(cVar14 - 6U) < 2)))) || (cVar2 == cVar14))
      {
        uVar12 = 0;
        plVar13 = (longlong *)(lVar3 + 0x68);
        uVar7 = 1;
        lVar4 = 8;
        do {
          if ((*plVar13 != 0) && (lVar5 = 0, lVar11 != 0)) {
            do {
              if ((*plVar13 == local_88[lVar5]) && (0 < local_b8[lVar5])) {
                uVar12 = uVar12 | uVar7;
                break;
              }
              lVar5 = lVar5 + 1;
            } while (lVar5 < lVar11);
          }
          uVar7 = uVar7 << 1 | (ulonglong)((longlong)uVar7 < 0);
          plVar13 = plVar13 + 1;
          lVar4 = lVar4 + -1;
        } while (lVar4 != 0);
        if (uVar12 != 0) {
          Pc_OrRegister(param_3,lVar3,uVar12);
        }
      }
    }
  }
  return;
}



// ===== sub_1A580  AchievementDebugCommandAddRegisterEvent_Process  size=72 =====

void AchievementDebugCommandAddRegisterEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong lVar1;
  
  lVar1 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0xe0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0xe0),(longlong)*(short *)(param_1 + 0x68));
  if (lVar1 != 0) {
    Pc_AddRegister(param_3,lVar1,*(longlong *)(param_1 + 0x70));
  }
  return;
}



// ===== sub_1A5D0  AchievementDebugCommandSetRegisterEvent_Process  size=72 =====

void AchievementDebugCommandSetRegisterEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong lVar1;
  
  lVar1 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0xe0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0xe0),(longlong)*(short *)(param_1 + 0x68));
  if (lVar1 != 0) {
    Pc_SetRegister(param_3,lVar1,*(longlong *)(param_1 + 0x70));
  }
  return;
}



// ===== sub_1A620  AchievementDebugCommandDeleteAchievementEvent_Process  size=12 =====

void AchievementDebugCommandDeleteAchievementEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3,undefined8 param_4)

{
  Pc_DeleteAchievement(param_3,*(ushort *)(param_1 + 0x68),param_3,param_4);
  return;
}



// ===== sub_1A630  AchievementDebugCommandDeleteAllEvent_Process  size=8 =====

void AchievementDebugCommandDeleteAllEvent_Process
               (undefined8 param_1,wchar_t *param_2,longlong param_3,undefined8 param_4)

{
  Pc_DeleteAll(param_3,param_2,(wchar_t *)param_3,param_4);
  return;
}



// ===== sub_1A640  AchievementDuelResultEvent_Process  size=155 =====

void AchievementDuelResultEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  char cVar2;
  longlong *plVar3;
  
  if (*(char *)(param_1 + 0x69) == '\x01') {
    plVar3 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d58);
    plVar1 = plVar3 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ed0);
    for (; plVar3 != plVar1; plVar3 = plVar3 + 1) {
      cVar2 = *(char *)(*plVar3 + 0x68);
      if ((cVar2 == '\0') ||
         (((cVar2 != '\x01' || (*(char *)(param_1 + 0x68) != '\x02')) &&
          ((cVar2 != '\x02' || (*(char *)(param_1 + 0x68) != '\x01')))))) {
        Pc_AddRegister(param_3,*plVar3,1);
      }
    }
  }
  Pc_SetDuelGrades(param_3,*(char *)(param_1 + 0x6a),*(char *)(param_1 + 0x6b));
  return;
}



// ===== sub_1A6E0  AchievementHelpRestorationEvent_Process  size=158 =====

void AchievementHelpRestorationEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  int *piVar3;
  longlong *plVar4;
  
  if (*(longlong *)(param_1 + 0x28) != *(longlong *)(param_1 + 0x68)) {
    plVar4 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d80);
    plVar1 = plVar4 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ee4);
    for (; plVar4 != plVar1; plVar4 = plVar4 + 1) {
      lVar2 = *plVar4;
      piVar3 = (int *)(lVar2 + 0x68);
      if (*(int *)(lVar2 + 0x68) == 0) {
LAB_7ff6ce71a74f:
        Pc_AddRegister(param_3,lVar2,1);
      }
      else if (piVar3 != (int *)(lVar2 + 0x78)) {
        do {
          if (*piVar3 == *(int *)(param_1 + 0x70)) goto LAB_7ff6ce71a74f;
          piVar3 = piVar3 + 1;
        } while (piVar3 != (int *)(lVar2 + 0x78));
      }
    }
  }
  return;
}



// ===== sub_1A780  AchievementHelpResurrectEvent_Process  size=158 =====

void AchievementHelpResurrectEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  int *piVar3;
  longlong *plVar4;
  
  if (*(longlong *)(param_1 + 0x28) != *(longlong *)(param_1 + 0x68)) {
    plVar4 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d88);
    plVar1 = plVar4 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ee8);
    for (; plVar4 != plVar1; plVar4 = plVar4 + 1) {
      lVar2 = *plVar4;
      piVar3 = (int *)(lVar2 + 0x68);
      if (*(int *)(lVar2 + 0x68) == 0) {
LAB_7ff6ce71a7ef:
        Pc_AddRegister(param_3,lVar2,1);
      }
      else if (piVar3 != (int *)(lVar2 + 0x78)) {
        do {
          if (*piVar3 == *(int *)(param_1 + 0x70)) goto LAB_7ff6ce71a7ef;
          piVar3 = piVar3 + 1;
        } while (piVar3 != (int *)(lVar2 + 0x78));
      }
    }
  }
  return;
}



// ===== sub_1A820  AchievementGetContributionScoreEvent_Process  size=536 =====

void AchievementGetContributionScoreEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  
  uVar2 = *(ulonglong *)(param_1 + 0x68);
  puVar6 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x11f0);
  cVar1 = *(char *)((longlong)puVar6[1] + 0x31);
  puVar3 = puVar6;
  puVar5 = (undefined8 *)puVar6[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar5[3] < uVar2) {
      puVar4 = (undefined8 *)puVar5[2];
      puVar5 = puVar3;
    }
    else {
      if ((*(char *)((longlong)puVar6 + 0x31) != '\0') && (uVar2 < (ulonglong)puVar5[3])) {
        puVar6 = puVar5;
      }
      puVar4 = (undefined8 *)*puVar5;
    }
    puVar3 = puVar5;
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  if (*(char *)((longlong)puVar6 + 0x31) == '\0') {
    puVar5 = (undefined8 *)*puVar6;
  }
  else {
    puVar5 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x11f0) + 8);
  }
  cVar1 = *(char *)((longlong)puVar5 + 0x31);
  while (cVar1 == '\0') {
    if (uVar2 < (ulonglong)puVar5[3]) {
      puVar4 = (undefined8 *)*puVar5;
      puVar6 = puVar5;
    }
    else {
      puVar4 = (undefined8 *)puVar5[2];
    }
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  while (puVar3 != puVar6) {
    if (*(longlong *)(param_1 + 0x68) ==
        *(longlong *)(puVar3[4] + 0x68 + (longlong)*(int *)(puVar3 + 5) * 8)) {
      Pc_AddRegister(param_3,puVar3[4],1);
    }
    if (*(char *)((longlong)puVar3 + 0x31) == '\0') {
      puVar5 = (undefined8 *)puVar3[2];
      if (*(char *)((longlong)puVar5 + 0x31) == '\0') {
        cVar1 = *(char *)((longlong)*puVar5 + 0x31);
        puVar3 = puVar5;
        puVar5 = (undefined8 *)*puVar5;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar5 + 0x31);
          puVar3 = puVar5;
          puVar5 = (undefined8 *)*puVar5;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
        puVar4 = (undefined8 *)puVar3[1];
        puVar5 = puVar3;
        while ((puVar3 = puVar4, cVar1 == '\0' && (puVar5 == (undefined8 *)puVar3[2]))) {
          cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
          puVar4 = (undefined8 *)puVar3[1];
          puVar5 = puVar3;
        }
      }
    }
  }
  puVar6 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x1210);
  uVar2 = *(ulonglong *)(param_1 + 0x68);
  cVar1 = *(char *)((longlong)puVar6[1] + 0x31);
  puVar3 = puVar6;
  puVar5 = (undefined8 *)puVar6[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar5[3] < uVar2) {
      puVar4 = (undefined8 *)puVar5[2];
      puVar5 = puVar3;
    }
    else {
      if ((*(char *)((longlong)puVar6 + 0x31) != '\0') && (uVar2 < (ulonglong)puVar5[3])) {
        puVar6 = puVar5;
      }
      puVar4 = (undefined8 *)*puVar5;
    }
    puVar3 = puVar5;
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  if (*(char *)((longlong)puVar6 + 0x31) == '\0') {
    puVar5 = (undefined8 *)*puVar6;
  }
  else {
    puVar5 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x1210) + 8);
  }
  cVar1 = *(char *)((longlong)puVar5 + 0x31);
  while (cVar1 == '\0') {
    if (uVar2 < (ulonglong)puVar5[3]) {
      puVar4 = (undefined8 *)*puVar5;
      puVar6 = puVar5;
    }
    else {
      puVar4 = (undefined8 *)puVar5[2];
    }
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  while (puVar3 != puVar6) {
    if (*(longlong *)(param_1 + 0x68) ==
        *(longlong *)(puVar3[4] + 0x68 + (longlong)*(int *)(puVar3 + 5) * 8)) {
      Pc_AddRegister(param_3,puVar3[4],*(longlong *)(param_1 + 0x70));
    }
    if (*(char *)((longlong)puVar3 + 0x31) == '\0') {
      puVar5 = (undefined8 *)puVar3[2];
      if (*(char *)((longlong)puVar5 + 0x31) == '\0') {
        cVar1 = *(char *)((longlong)*puVar5 + 0x31);
        puVar3 = puVar5;
        puVar5 = (undefined8 *)*puVar5;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar5 + 0x31);
          puVar3 = puVar5;
          puVar5 = (undefined8 *)*puVar5;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
        puVar4 = (undefined8 *)puVar3[1];
        puVar5 = puVar3;
        while ((puVar3 = puVar4, cVar1 == '\0' && (puVar5 == (undefined8 *)puVar3[2]))) {
          cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
          puVar4 = (undefined8 *)puVar3[1];
          puVar5 = puVar3;
        }
      }
    }
  }
  return;
}



// ===== sub_1AA40  AchievementPartyBattleResultEvent_Process  size=215 =====

void AchievementPartyBattleResultEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  char cVar2;
  longlong *plVar3;
  
  if (*(char *)(param_1 + 0x69) == '\x01') {
    plVar3 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e70);
    plVar1 = plVar3 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f5c);
    for (; plVar3 != plVar1; plVar3 = plVar3 + 1) {
      cVar2 = *(char *)(*plVar3 + 0x68);
      if (((cVar2 == '\x01') && (*(char *)(param_1 + 0x68) == '\x01')) ||
         ((cVar2 == '\x02' && (*(char *)(param_1 + 0x68) == '\x02')))) {
        Pc_AddRegister(param_3,*plVar3,1);
        break;
      }
    }
  }
  if ((byte)(*(char *)(param_1 + 0x69) - 1U) < 3) {
    plVar3 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e78);
    plVar1 = plVar3 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f60);
    if (plVar3 != plVar1) {
      while( true ) {
        cVar2 = *(char *)(*plVar3 + 0x68);
        if (((cVar2 == '\x01') && (*(char *)(param_1 + 0x68) == '\x01')) ||
           ((cVar2 == '\x02' && (*(char *)(param_1 + 0x68) == '\x02')))) break;
        plVar3 = plVar3 + 1;
        if (plVar3 == plVar1) {
          return;
        }
      }
      Pc_AddRegister(param_3,*plVar3,1);
    }
  }
  return;
}



// ===== sub_1AB20  AchievementGiveFactionScoreToRefinerEvent_Process  size=296 =====

void AchievementGiveFactionScoreToRefinerEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  
  uVar2 = *(ulonglong *)(param_1 + 0x68);
  puVar6 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x1230);
  cVar1 = *(char *)((longlong)puVar6[1] + 0x31);
  puVar3 = puVar6;
  puVar5 = (undefined8 *)puVar6[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar5[3] < uVar2) {
      puVar4 = (undefined8 *)puVar5[2];
      puVar5 = puVar3;
    }
    else {
      if ((*(char *)((longlong)puVar6 + 0x31) != '\0') && (uVar2 < (ulonglong)puVar5[3])) {
        puVar6 = puVar5;
      }
      puVar4 = (undefined8 *)*puVar5;
    }
    puVar3 = puVar5;
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  if (*(char *)((longlong)puVar6 + 0x31) == '\0') {
    puVar5 = (undefined8 *)*puVar6;
  }
  else {
    puVar5 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x1230) + 8);
  }
  cVar1 = *(char *)((longlong)puVar5 + 0x31);
  while (cVar1 == '\0') {
    if (uVar2 < (ulonglong)puVar5[3]) {
      puVar4 = (undefined8 *)*puVar5;
      puVar6 = puVar5;
    }
    else {
      puVar4 = (undefined8 *)puVar5[2];
    }
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x31);
  }
  while (puVar3 != puVar6) {
    if (*(longlong *)(param_1 + 0x68) ==
        *(longlong *)(puVar3[4] + 0x68 + (longlong)*(int *)(puVar3 + 5) * 8)) {
      Pc_AddRegister(param_3,puVar3[4],*(longlong *)(param_1 + 0x70));
    }
    if (*(char *)((longlong)puVar3 + 0x31) == '\0') {
      puVar5 = (undefined8 *)puVar3[2];
      if (*(char *)((longlong)puVar5 + 0x31) == '\0') {
        cVar1 = *(char *)((longlong)*puVar5 + 0x31);
        puVar3 = puVar5;
        puVar5 = (undefined8 *)*puVar5;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar5 + 0x31);
          puVar3 = puVar5;
          puVar5 = (undefined8 *)*puVar5;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
        puVar4 = (undefined8 *)puVar3[1];
        puVar5 = puVar3;
        while ((puVar3 = puVar4, cVar1 == '\0' && (puVar5 == (undefined8 *)puVar3[2]))) {
          cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
          puVar4 = (undefined8 *)puVar3[1];
          puVar5 = puVar3;
        }
      }
    }
  }
  return;
}



// ===== sub_1AC50  AchievementDuelBotChallengeAttractionResultEvent_Process  size=109 =====

void AchievementDuelBotChallengeAttractionResultEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar2 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1da8);
  plVar1 = plVar2 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ef8);
  for (; plVar2 != plVar1; plVar2 = plVar2 + 1) {
    Pc_SetRegister(param_3,*plVar2,(longlong)*(int *)(param_1 + 0x68));
  }
  return;
}



// ===== sub_1ACC0  AchievementGetFieldPlayPointEvent_Process  size=109 =====

void AchievementGetFieldPlayPointEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar2 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1db0);
  plVar1 = plVar2 + *(int *)(DAT_7ff6ce7b77c8 + 0x1efc);
  for (; plVar2 != plVar1; plVar2 = plVar2 + 1) {
    Pc_AddRegister(param_3,*plVar2,(longlong)*(int *)(param_1 + 0x68));
  }
  return;
}



// ===== sub_1AD30  AchievementSkillTraningSubjectCompleteEvent_Process  size=275 =====

void AchievementSkillTraningSubjectCompleteEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  ulonglong uVar5;
  undefined8 *puVar6;
  
  uVar5 = (ulonglong)*(int *)(param_1 + 0x68);
  puVar6 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x15b0);
  cVar1 = *(char *)((longlong)puVar6[1] + 0x31);
  puVar2 = puVar6;
  puVar4 = (undefined8 *)puVar6[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar4[3] < uVar5) {
      puVar3 = (undefined8 *)puVar4[2];
      puVar4 = puVar2;
    }
    else {
      if ((*(char *)((longlong)puVar6 + 0x31) != '\0') && (uVar5 < (ulonglong)puVar4[3])) {
        puVar6 = puVar4;
      }
      puVar3 = (undefined8 *)*puVar4;
    }
    puVar2 = puVar4;
    puVar4 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x31);
  }
  if (*(char *)((longlong)puVar6 + 0x31) == '\0') {
    puVar4 = (undefined8 *)*puVar6;
  }
  else {
    puVar4 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x15b0) + 8);
  }
  cVar1 = *(char *)((longlong)puVar4 + 0x31);
  while (cVar1 == '\0') {
    if (uVar5 < (ulonglong)puVar4[3]) {
      puVar3 = (undefined8 *)*puVar4;
      puVar6 = puVar4;
    }
    else {
      puVar3 = (undefined8 *)puVar4[2];
    }
    puVar4 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x31);
  }
  while (puVar2 != puVar6) {
    Pc_OrRegister(param_3,puVar2[4],(longlong)(1 << ((byte)*(undefined4 *)(puVar2 + 5) & 0x1f)));
    if (*(char *)((longlong)puVar2 + 0x31) == '\0') {
      puVar4 = (undefined8 *)puVar2[2];
      if (*(char *)((longlong)puVar4 + 0x31) == '\0') {
        cVar1 = *(char *)((longlong)*puVar4 + 0x31);
        puVar2 = puVar4;
        puVar4 = (undefined8 *)*puVar4;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar4 + 0x31);
          puVar2 = puVar4;
          puVar4 = (undefined8 *)*puVar4;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar2[1] + 0x31);
        puVar3 = (undefined8 *)puVar2[1];
        puVar4 = puVar2;
        while ((puVar2 = puVar3, cVar1 == '\0' && (puVar4 == (undefined8 *)puVar2[2]))) {
          cVar1 = *(char *)((longlong)puVar2[1] + 0x31);
          puVar3 = (undefined8 *)puVar2[1];
          puVar4 = puVar2;
        }
      }
    }
  }
  return;
}


