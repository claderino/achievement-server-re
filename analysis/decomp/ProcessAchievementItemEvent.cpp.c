// #### module: ProcessAchievementItemEvent.cpp   (11 functions) ####

// ===== sub_1AE50  AchievementGrowthItemEvent_Process  size=480 =====

void AchievementGrowthItemEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  
  lVar3 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x68));
  if (lVar3 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x19,
             (ushort *)
             L"[achievement-event], AchievementGrowthItemEvent; invalid seed item before key, pcdbid:0x%I64x, cluster-id:%d, seed-item-before-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x68));
    return;
  }
  lVar4 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x70));
  if (lVar4 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x20,
             (ushort *)
             L"[achievement-event], AchievementGrowthItemEvent; invalid seed item after key, pcdbid:0x%I64x, cluster-id:%d, seed-item-after-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x70));
    return;
  }
  lVar5 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x78));
  if (lVar5 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x27,
             (ushort *)
             L"[achievement-event], AchievementGrowthItemEvent; invalid feed item key, pcdbid:0x%I64x, cluster-id:%d, feed-item-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x78));
  }
  else {
    plVar6 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1db8);
    plVar1 = plVar6 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f00);
    for (; plVar6 != plVar1; plVar6 = plVar6 + 1) {
      lVar2 = *plVar6;
      if ((((((*(longlong *)(lVar2 + 0x68) == 0) ||
             (*(longlong *)(lVar2 + 0x68) == *(longlong *)(lVar4 + 0x18))) &&
            ((*(longlong *)(lVar2 + 0x70) == 0 ||
             (*(longlong *)(lVar2 + 0x70) == *(longlong *)(lVar5 + 0x18))))) &&
           ((*(char *)(lVar2 + 0x78) == '\0' || (*(char *)(lVar2 + 0x78) == *(char *)(lVar3 + 0xc)))
           )) && ((*(char *)(lVar2 + 0x79) == '\0' ||
                  ((*(char *)(lVar2 + 0x79) == *(char *)(lVar4 + 0xc) &&
                   (*(char *)(lVar3 + 0xc) < *(char *)(lVar4 + 0xc))))))) &&
         ((*(char *)(lVar2 + 0x7a) == '\0' || (*(char *)(lVar2 + 0x7a) == *(char *)(lVar5 + 0xc)))))
      {
        Pc_AddRegister(param_3,lVar2,1);
      }
    }
  }
  return;
}



// ===== sub_1B030  AchievementAwakeningItemEvent_Process  size=383 =====

void AchievementAwakeningItemEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *plVar4;
  
  lVar3 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x68));
  if (lVar3 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x5d,
             (ushort *)
             L"[achievement-event], AchievementAwakeningItemEvent; invalid seed item before key, pcdbid:0x%I64x, cluster-id:%d, seed-item-before-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x68));
    return;
  }
  lVar3 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x70));
  if (lVar3 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",100,
             (ushort *)
             L"[achievement-event], AchievementAwakeningItemEvent; invalid seed item after key, pcdbid:0x%I64x, cluster-id:%d, seed-item-after-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x70));
    return;
  }
  plVar4 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1df8);
  plVar1 = plVar4 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f20);
  for (; plVar4 != plVar1; plVar4 = plVar4 + 1) {
    lVar2 = *plVar4;
    if (((((*(longlong *)(lVar2 + 0x68) == 0) ||
          (*(longlong *)(lVar2 + 0x68) == *(longlong *)(lVar3 + 0x18))) &&
         ((*(char *)(lVar2 + 0x70) == '\0' || (*(char *)(lVar2 + 0x70) == *(char *)(lVar3 + 0x20))))
         ) && ((*(char *)(lVar2 + 0x71) != '\x01' || (*(char *)(param_1 + 0x88) != '\0')))) &&
       ((*(char *)(lVar2 + 0x71) != '\x02' || (*(char *)(param_1 + 0x88) == '\0')))) {
      Pc_AddRegister(param_3,lVar2,1);
    }
  }
  return;
}



// ===== sub_1B1B0  AchievementAttachEquipGemPieceEvent_Process  size=394 =====

void AchievementAttachEquipGemPieceEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong *plVar5;
  
  lVar3 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x68));
  if (lVar3 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x8c,
             (ushort *)
             L"[achievement-event], AchievementAttachEquipGemPieceEvent; invalid primary item key, pcdbid:0x%I64x, cluster-id:%d, primary-item-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x68));
    return;
  }
  lVar4 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x70));
  if (lVar4 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x93,
             (ushort *)
             L"[achievement-event], AchievementAttachEquipGemPieceEvent; invalid secondary item key, pcdbid:0x%I64x, cluster-id:%d, secondary-item-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x70));
    return;
  }
  plVar5 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1dc0);
  plVar1 = plVar5 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f04);
  for (; plVar5 != plVar1; plVar5 = plVar5 + 1) {
    lVar2 = *plVar5;
    if ((((((*(longlong *)(lVar2 + 0x68) == 0) ||
           (*(longlong *)(lVar2 + 0x68) == *(longlong *)(lVar3 + 0x18))) &&
          ((*(longlong *)(lVar2 + 0x70) == 0 ||
           (*(longlong *)(lVar2 + 0x70) == *(longlong *)(lVar4 + 0x18))))) &&
         ((*(char *)(lVar2 + 0x78) == '\0' || (*(char *)(lVar2 + 0x78) == *(char *)(lVar3 + 0x21))))
         ) && ((*(char *)(lVar2 + 0x79) == '\0' ||
               (*(char *)(lVar2 + 0x79) == *(char *)(lVar4 + 0x21))))) &&
       ((*(char *)(lVar2 + 0x7a) == '\0' ||
        (*(short *)(param_1 + 0x7a) == *(short *)(param_1 + 0x7c))))) {
      Pc_AddRegister(param_3,lVar2,1);
    }
  }
  return;
}



// ===== sub_1B340  AchievementDecomposeItemEvent_Process  size=904 =====

void AchievementDecomposeItemEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  char cVar2;
  longlong lVar3;
  ulonglong uVar4;
  undefined8 *puVar5;
  longlong lVar6;
  undefined8 *puVar7;
  char *pcVar8;
  undefined8 *puVar9;
  uint uVar10;
  longlong lVar11;
  longlong lVar12;
  undefined8 *puVar13;
  longlong *plVar14;
  
  lVar6 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0xd0));
  if (lVar6 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0xc5,
             (ushort *)
             L"[achievement-event], AchievementDecomposeItemEvent; invalid decompose item key, pcdbid:0x%I64x, cluster-id:%d, decompose-item-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0xd0));
    return;
  }
  lVar12 = 0;
  if ((*(short *)(lVar6 + 2) == 3) && (*(char *)(lVar6 + 0x28) == '\x01')) {
    lVar12 = lVar6;
  }
  lVar11 = 0;
  if ((*(short *)(lVar6 + 2) == 3) && (*(char *)(lVar6 + 0x28) == '\x02')) {
    lVar11 = lVar6;
  }
  plVar14 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1dc8);
  plVar1 = plVar14 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f08);
  for (; plVar14 != plVar1; plVar14 = plVar14 + 1) {
    lVar3 = *plVar14;
    if (((((*(longlong *)(lVar3 + 0x68) == 0) ||
          (*(longlong *)(lVar3 + 0x68) == *(longlong *)(lVar6 + 0x18))) &&
         ((*(char *)(lVar3 + 0x70) == '\0' || (*(char *)(lVar3 + 0x70) == *(char *)(lVar6 + 0x21))))
         ) && ((*(char *)(lVar3 + 0x71) == '\0' ||
               (*(char *)(lVar3 + 0x71) == *(char *)(lVar6 + 0xc))))) &&
       (((*(char *)(lVar3 + 0x72) == '\0' || (*(char *)(lVar3 + 0x72) == *(char *)(lVar6 + 0x20)))
        && (((*(char *)(lVar3 + 0x73) == '\0' || (lVar11 != 0)) &&
            ((*(char *)(lVar3 + 0x74) == '\0' ||
             ((lVar12 != 0 && ((short)*(char *)(lVar3 + 0x74) == *(short *)(lVar12 + 0x2a)))))))))))
    {
      Pc_AddRegister(param_3,lVar3,1);
    }
  }
  puVar13 = *(undefined8 **)(DAT_7ff6ce7b77c8 + 0x12f0);
  uVar4 = *(ulonglong *)(param_1 + 0xd0);
  cVar2 = *(char *)((longlong)puVar13[1] + 0x31);
  puVar5 = puVar13;
  puVar9 = (undefined8 *)puVar13[1];
  while (cVar2 == '\0') {
    if ((ulonglong)puVar9[3] < uVar4) {
      puVar7 = (undefined8 *)puVar9[2];
      puVar9 = puVar5;
    }
    else {
      if ((*(char *)((longlong)puVar13 + 0x31) != '\0') && (uVar4 < (ulonglong)puVar9[3])) {
        puVar13 = puVar9;
      }
      puVar7 = (undefined8 *)*puVar9;
    }
    puVar5 = puVar9;
    puVar9 = puVar7;
    cVar2 = *(char *)((longlong)puVar7 + 0x31);
  }
  if (*(char *)((longlong)puVar13 + 0x31) == '\0') {
    puVar9 = (undefined8 *)*puVar13;
  }
  else {
    puVar9 = *(undefined8 **)(*(longlong *)(DAT_7ff6ce7b77c8 + 0x12f0) + 8);
  }
  cVar2 = *(char *)((longlong)puVar9 + 0x31);
  while (cVar2 == '\0') {
    if (uVar4 < (ulonglong)puVar9[3]) {
      puVar7 = (undefined8 *)*puVar9;
      puVar13 = puVar9;
    }
    else {
      puVar7 = (undefined8 *)puVar9[2];
    }
    puVar9 = puVar7;
    cVar2 = *(char *)((longlong)puVar7 + 0x31);
  }
  while (puVar5 != puVar13) {
    Pc_OrRegister(param_3,puVar5[4],(longlong)(1 << ((byte)*(undefined4 *)(puVar5 + 5) & 0x1f)));
    if (*(char *)((longlong)puVar5 + 0x31) == '\0') {
      puVar9 = (undefined8 *)puVar5[2];
      if (*(char *)((longlong)puVar9 + 0x31) == '\0') {
        cVar2 = *(char *)((longlong)*puVar9 + 0x31);
        puVar5 = puVar9;
        puVar9 = (undefined8 *)*puVar9;
        while (cVar2 == '\0') {
          cVar2 = *(char *)((longlong)*puVar9 + 0x31);
          puVar5 = puVar9;
          puVar9 = (undefined8 *)*puVar9;
        }
      }
      else {
        cVar2 = *(char *)((longlong)puVar5[1] + 0x31);
        puVar7 = (undefined8 *)puVar5[1];
        puVar9 = puVar5;
        while ((puVar5 = puVar7, cVar2 == '\0' && (puVar9 == (undefined8 *)puVar5[2]))) {
          cVar2 = *(char *)((longlong)puVar5[1] + 0x31);
          puVar7 = (undefined8 *)puVar5[1];
          puVar9 = puVar5;
        }
      }
    }
  }
  plVar14 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1dd8);
  plVar1 = plVar14 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f10);
  for (; plVar14 != plVar1; plVar14 = plVar14 + 1) {
    lVar12 = *plVar14;
    if ((((*(longlong *)(lVar12 + 0x68) == 0) ||
         (*(longlong *)(lVar12 + 0x68) == *(longlong *)(lVar6 + 0x18))) &&
        ((*(char *)(lVar12 + 0x70) == '\0' || (*(char *)(lVar12 + 0x70) == *(char *)(lVar6 + 0x21)))
        )) && ((*(char *)(lVar12 + 0x71) == '\0' ||
               (*(char *)(lVar12 + 0x71) == *(char *)(lVar6 + 0xc))))) {
      uVar10 = 0;
      pcVar8 = (char *)(lVar12 + 0x72);
      do {
        if ((*pcVar8 != '\0') && (*pcVar8 == *(char *)(lVar6 + 0x20))) {
          Pc_OrRegister(param_3,lVar12,(longlong)(1 << ((byte)uVar10 & 0x1f)));
          break;
        }
        uVar10 = uVar10 + 1;
        pcVar8 = pcVar8 + 1;
      } while (uVar10 < 8);
    }
  }
  if ((*(short *)(lVar6 + 2) == 3) && (*(char *)(lVar6 + 0x28) == '\x01')) {
    plVar14 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1de0);
    plVar1 = plVar14 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f14);
    for (; plVar14 != plVar1; plVar14 = plVar14 + 1) {
      lVar12 = *plVar14;
      if (((*(longlong *)(lVar12 + 0x68) == 0) ||
          (*(longlong *)(lVar12 + 0x68) == *(longlong *)(lVar6 + 0x18))) &&
         ((*(char *)(lVar12 + 0x70) == '\0' || (*(char *)(lVar12 + 0x70) == *(char *)(lVar6 + 0x21))
          ))) {
        uVar10 = 0;
        pcVar8 = (char *)(lVar12 + 0x71);
        do {
          if ((*pcVar8 != '\0') && ((short)*pcVar8 == *(short *)(lVar6 + 0x2a))) {
            Pc_OrRegister(param_3,lVar12,(longlong)(1 << ((byte)uVar10 & 0x1f)));
            break;
          }
          uVar10 = uVar10 + 1;
          pcVar8 = pcVar8 + 1;
        } while (uVar10 < 8);
      }
    }
  }
  return;
}



// ===== sub_1B6D0  AchievementAttachGemToWeaponEvent_Process  size=615 =====

void AchievementAttachGemToWeaponEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong *plVar5;
  uint uVar6;
  longlong *plVar7;
  
  lVar3 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x68));
  if (lVar3 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x161,
             (ushort *)
             L"[achievement-event], AchievementAttachGemToWeaponEvent; invalid weapon item key, pcdbid:0x%I64x, cluster-id:%d, weapon-item-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x68));
    return;
  }
  lVar4 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x70));
  if (lVar4 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x168,
             (ushort *)
             L"[achievement-event], AchievementAttachGemToWeaponEvent; invalid gem item key (invalid key), pcdbid:0x%I64x, cluster-id:%d, gem-item-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x70));
  }
  else if ((*(short *)(lVar4 + 2) == 3) && (*(char *)(lVar4 + 0x28) == '\x01')) {
    plVar7 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1de8);
    plVar1 = plVar7 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f18);
    for (; plVar7 != plVar1; plVar7 = plVar7 + 1) {
      lVar2 = *plVar7;
      if ((((((*(longlong *)(lVar2 + 0x68) == 0) ||
             (*(longlong *)(lVar2 + 0x68) == *(longlong *)(lVar3 + 0x18))) &&
            ((*(char *)(lVar2 + 0x70) == '\0' ||
             (*(char *)(lVar2 + 0x70) == *(char *)(lVar3 + 0x21))))) &&
           ((*(longlong *)(lVar2 + 0x78) == 0 ||
            (*(longlong *)(lVar2 + 0x78) == (longlong)*(char *)(lVar4 + 0x21))))) &&
          ((*(char *)(lVar2 + 0x80) == '\0' || (*(char *)(lVar2 + 0x80) == *(char *)(lVar4 + 0x21)))
          )) && ((*(char *)(lVar2 + 0x81) == '\0' ||
                 ((short)*(char *)(lVar2 + 0x81) == *(short *)(lVar4 + 0x2a))))) {
        Pc_AddRegister(param_3,lVar2,1);
      }
    }
    plVar7 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1df0);
    plVar1 = plVar7 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f1c);
    for (; plVar7 != plVar1; plVar7 = plVar7 + 1) {
      lVar2 = *plVar7;
      if (((*(longlong *)(lVar2 + 0x68) == 0) ||
          (*(longlong *)(lVar2 + 0x68) == *(longlong *)(lVar3 + 0x18))) &&
         ((*(char *)(lVar2 + 0x70) == '\0' || (*(char *)(lVar2 + 0x70) == *(char *)(lVar3 + 0x21))))
         ) {
        uVar6 = 0;
        plVar5 = (longlong *)(lVar2 + 0x78);
        do {
          if ((*plVar5 != 0) && (*plVar5 == *(longlong *)(lVar4 + 8))) {
            Pc_OrRegister(param_3,lVar2,(longlong)(1 << ((byte)uVar6 & 0x1f)));
            break;
          }
          uVar6 = uVar6 + 1;
          plVar5 = plVar5 + 1;
        } while (uVar6 < 8);
      }
    }
  }
  else {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x174,
             (ushort *)
             L"[achievement-event], AchievementAttachGemToWeaponEvent; invalid gem item key (not weapon gem), pcdbid:0x%I64x, cluster-id:%d, gem-item-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x70));
  }
  return;
}



// ===== sub_1B940  AchievementTransformItemEvent_Process  size=954 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementTransformItemEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  int iVar5;
  int iVar6;
  longlong *plVar7;
  char cVar8;
  undefined1 auStack_f8 [32];
  undefined8 local_d8;
  int local_d0;
  undefined8 local_c8;
  longlong local_b8 [15];
  ulonglong local_40;
  
  local_40 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_f8;
  plVar1 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0);
  local_b8[0] = 0;
  local_b8[1] = 0;
  local_b8[2] = 0;
  local_b8[3] = 0;
  local_b8[4] = 0;
  local_b8[5] = 0;
  local_b8[6] = 0;
  local_b8[7] = 0;
  local_b8[8] = 0;
  local_b8[9] = 0;
  iVar6 = 0;
  if (*(longlong *)(param_1 + 0x68) != 0) {
    local_b8[0] = (**(code **)(*plVar1 + 0x70))(plVar1);
    iVar6 = 0;
    if (local_b8[0] != 0) {
      iVar6 = 1;
    }
  }
  if (*(longlong *)(param_1 + 0x70) != 0) {
    lVar3 = (**(code **)(*plVar1 + 0x70))(plVar1);
    local_b8[iVar6] = lVar3;
    if (lVar3 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  if (*(longlong *)(param_1 + 0x78) != 0) {
    lVar3 = (**(code **)(*plVar1 + 0x70))(plVar1);
    local_b8[iVar6] = lVar3;
    if (lVar3 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  if (*(longlong *)(param_1 + 0x80) != 0) {
    lVar3 = (**(code **)(*plVar1 + 0x70))(plVar1);
    local_b8[iVar6] = lVar3;
    if (lVar3 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  if (*(longlong *)(param_1 + 0x88) != 0) {
    lVar3 = (**(code **)(*plVar1 + 0x70))(plVar1);
    local_b8[iVar6] = lVar3;
    if (lVar3 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  if (*(longlong *)(param_1 + 0x90) != 0) {
    lVar3 = (**(code **)(*plVar1 + 0x70))(plVar1);
    local_b8[iVar6] = lVar3;
    if (lVar3 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  if (*(longlong *)(param_1 + 0x98) != 0) {
    lVar3 = (**(code **)(*plVar1 + 0x70))(plVar1);
    local_b8[iVar6] = lVar3;
    if (lVar3 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  if (*(longlong *)(param_1 + 0xa0) != 0) {
    lVar3 = (**(code **)(*plVar1 + 0x70))(plVar1);
    local_b8[iVar6] = lVar3;
    if (lVar3 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  if (*(longlong *)(param_1 + 0xa8) != 0) {
    lVar3 = (**(code **)(*plVar1 + 0x70))(plVar1);
    local_b8[iVar6] = lVar3;
    if (lVar3 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  if (*(longlong *)(param_1 + 0xb0) != 0) {
    lVar3 = (**(code **)(*plVar1 + 0x70))(plVar1);
    local_b8[iVar6] = lVar3;
    if (lVar3 != 0) {
      iVar6 = iVar6 + 1;
    }
  }
  if (iVar6 == 0) {
    local_c8 = *(undefined8 *)(param_1 + 0x68);
    local_d0 = (int)*(short *)(param_3 + 0xcc);
    local_d8 = *(undefined8 *)(param_3 + 0x40);
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x1d4,
             (ushort *)
             L"[achievement-event], AchievementTransformItemEvent; invalid transformed item key, pcdbid:0x%I64x, cluster-id:%d, result-01:0x%I64x"
            );
  }
  else {
    iVar5 = (int)*(char *)(param_1 + 0xd8);
    if (iVar5 == 1) {
      cVar8 = '\x01';
    }
    else if (iVar5 == 2) {
      cVar8 = '\x02';
    }
    else if (iVar5 == 3) {
      cVar8 = '\x03';
    }
    else {
      if (iVar5 != 4) {
        local_d0 = (int)*(short *)(param_3 + 0xcc);
        local_c8 = CONCAT44(local_c8._4_4_,iVar5);
        local_d8 = *(undefined8 *)(param_3 + 0x40);
        LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x1e0,
                 (ushort *)
                 L"[achievement-event], AchievementTransformItemEvent; invalid transform result, pcdbid:0x%I64x, cluster-id:%d, result:%d"
                );
        return;
      }
      cVar8 = '\x04';
    }
    lVar3 = (longlong)iVar6;
    plVar7 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e00);
    plVar1 = plVar7 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f24);
    for (; plVar7 != plVar1; plVar7 = plVar7 + 1) {
      lVar2 = *plVar7;
      if (((*(char *)(lVar2 + 0x72) == '\0') || (*(char *)(lVar2 + 0x72) == cVar8)) &&
         (lVar4 = 0, iVar6 != 0)) {
        do {
          if ((((*(longlong *)(lVar2 + 0x68) == 0) ||
               (*(longlong *)(lVar2 + 0x68) == *(longlong *)(local_b8[lVar4] + 0x18))) &&
              ((*(char *)(lVar2 + 0x70) == '\0' ||
               (*(char *)(lVar2 + 0x70) == *(char *)(local_b8[lVar4] + 0x21))))) &&
             ((*(char *)(lVar2 + 0x71) == '\0' ||
              (*(char *)(lVar2 + 0x71) == *(char *)(local_b8[lVar4] + 0x20))))) {
            Pc_AddRegister(param_3,lVar2,1);
            break;
          }
          lVar4 = lVar4 + 1;
        } while (lVar4 < lVar3);
      }
    }
    plVar7 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e08);
    plVar1 = plVar7 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f28);
    for (; plVar7 != plVar1; plVar7 = plVar7 + 1) {
      lVar2 = *plVar7;
      if (((*(char *)(lVar2 + 0x70) == '\0') || (*(char *)(lVar2 + 0x70) == cVar8)) &&
         (lVar4 = 0, lVar3 != 0)) {
        do {
          if ((*(longlong *)(lVar2 + 0x68) == 0) ||
             (*(longlong *)(lVar2 + 0x68) == *(longlong *)(local_b8[lVar4] + 8))) {
            Pc_AddRegister(param_3,lVar2,1);
            break;
          }
          lVar4 = lVar4 + 1;
        } while (lVar4 < lVar3);
      }
    }
  }
  return;
}



// ===== sub_1BD00  AchievementZeroDurabilityEvent_Process  size=235 =====

void AchievementZeroDurabilityEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *plVar4;
  
  lVar3 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x68));
  if (lVar3 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x23c,
             (ushort *)
             L"[achievement-event], AchievementZeroDurabilityEvent; invalid item key, pcdbid:0x%I64x, cluster-id:%d, item-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x68));
    return;
  }
  plVar4 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e10);
  plVar1 = plVar4 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f2c);
  for (; plVar4 != plVar1; plVar4 = plVar4 + 1) {
    lVar2 = *plVar4;
    if (((*(longlong *)(lVar2 + 0x68) == 0) ||
        (*(longlong *)(lVar2 + 0x68) == *(longlong *)(lVar3 + 0x18))) &&
       ((*(char *)(lVar2 + 0x70) == '\0' || (*(char *)(lVar2 + 0x70) == *(char *)(lVar3 + 0x21)))))
    {
      Pc_AddRegister(param_3,lVar2,1);
    }
  }
  return;
}



// ===== sub_1BDF0  AchievementRepairItemEvent_Process  size=235 =====

void AchievementRepairItemEvent_Process(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *plVar4;
  
  lVar3 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0),*(undefined8 *)(param_1 + 0x68));
  if (lVar3 == 0) {
    LogWrite(0,(ushort *)L"ProcessAchievementItemEvent.cpp",0x25c,
             (ushort *)
             L"[achievement-event], AchievementRepairItemEvent; invalid item key, pcdbid:0x%I64x, cluster-id:%d, item-key:0x%I64x"
             ,*(undefined8 *)(param_3 + 0x40),(int)*(short *)(param_3 + 0xcc),
             *(undefined8 *)(param_1 + 0x68));
    return;
  }
  plVar4 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e18);
  plVar1 = plVar4 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f30);
  for (; plVar4 != plVar1; plVar4 = plVar4 + 1) {
    lVar2 = *plVar4;
    if (((*(longlong *)(lVar2 + 0x68) == 0) ||
        (*(longlong *)(lVar2 + 0x68) == *(longlong *)(lVar3 + 0x18))) &&
       ((*(char *)(lVar2 + 0x70) == '\0' || (*(char *)(lVar2 + 0x70) == *(char *)(lVar3 + 0x21)))))
    {
      Pc_AddRegister(param_3,lVar2,1);
    }
  }
  return;
}



// ===== sub_1BEF0  AlertSender_Startup  size=188 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined ** AlertSender_Startup(void)

{
  PTR_PTR_7ff6ce7cf710 = (undefined *)&PTR_AlertSender_Destroy_7ff6ce78e110;
  _DAT_7ff6ce7cf718 = 0;
  DAT_7ff6ce7cf738 = 0;
  _DAT_7ff6ce7cf728 = 0x3c;
  _DAT_7ff6ce7cf720 = 0;
  _DAT_7ff6ce7cf730 = 0;
  _DAT_7ff6ce7cf8a8 = 0;
  DAT_7ff6ce7cf8b0 = 0;
  DAT_7ff6ce7cf8b8 = 0;
  InitializeCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf880);
  DAT_7ff6ce7cf740 = 0xffffffffffffffff;
  _DAT_7ff6ce7cf766 = 0;
  _DAT_7ff6ce7cf76e = 0;
  _DAT_7ff6ce7cf748 = 0;
  DAT_7ff6ce7cf750 = 0;
  _DAT_7ff6ce7cf758 = 0;
  DAT_7ff6ce7cf764 = 0;
  DAT_7ff6ce7cf760 = 1000;
  _DAT_7ff6ce7cf776 = 0;
  _DAT_7ff6ce7cf7f8 = 0;
  DAT_7ff6ce7cf87c = 0;
  return &PTR_PTR_7ff6ce7cf710;
}



// ===== sub_1BFB0  AlertSender_Destroy  size=70 =====

undefined8 * AlertSender_Destroy(undefined8 *param_1)

{
  *param_1 = &PTR_AlertSender_Destroy_7ff6ce78e110;
  AlertSender_Shutdown((longlong)param_1);
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x2e));
  *param_1 = Thread::vftable;
  return param_1;
}



// ===== sub_1C000  AlertSender_Initialize  size=382 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong AlertSender_Initialize(undefined8 param_1)

{
  short sVar1;
  bool bVar2;
  int iVar3;
  undefined7 extraout_var;
  undefined4 extraout_var_00;
  ulonglong uVar4;
  short *psVar5;
  undefined1 uStack0000000000000000;
  undefined4 local_18 [2];
  undefined2 local_10 [4];
  
  wcsncpy(u_ACHIEVEMENTD_7ff6ce7cf778,L"ACHIEVEMENTD",0xc);
  DAT_7ff6ce7cf776 = 0x18;
  u_ACHIEVEMENTD_7ff6ce7cf778[0xc] = L'\0';
  if (&uStack0000000000000000 != (undefined1 *)0x10) {
    Daemon_ReadVersion(local_10,&DAT_7ff6ce7cf7fa,0x40);
  }
  uVar4 = 0xffffffffffffffff;
  psVar5 = &DAT_7ff6ce7cf7fa;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    sVar1 = *psVar5;
    psVar5 = psVar5 + 1;
  } while (sVar1 != 0);
  local_18[0] = 0x10;
  (&DAT_7ff6ce7cf7fa)[~uVar4 - 1] = 0;
  DAT_7ff6ce7cf7f8 = (short)(~uVar4 - 1) * 2;
  _DAT_7ff6ce7cf766 = 0;
  _DAT_7ff6ce7cf76e = 0;
  DAT_7ff6ce7cf87c = 0;
  DAT_7ff6ce7cf760 = 1000;
  uVar4 = WSAStringToAddressW(param_1,2,0,&DAT_7ff6ce7cf766,local_18);
  if ((int)uVar4 != -1) {
    DAT_7ff6ce7cf750 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCWSTR)0x0);
    uVar4 = 0;
    if (DAT_7ff6ce7cf750 != (HANDLE)0x0) {
      bVar2 = AlertSender_OpenSocket(0x7ff6ce7cf710);
      uVar4 = CONCAT71(extraout_var,bVar2);
      if (bVar2) {
        iVar3 = connect(DAT_7ff6ce7cf740,(sockaddr *)&DAT_7ff6ce7cf766,0x10);
        if (iVar3 == -1) {
          iVar3 = WSAGetLastError();
          uVar4 = CONCAT44(extraout_var_00,iVar3);
          if (iVar3 != 0x2733) goto LAB_7ff6ce71c0db;
        }
        uVar4 = ThreadManager_Start(*(uint **)(DAT_7ff6ce7b7990 + 0x18),&PTR_PTR_7ff6ce7cf710,
                                    (ulonglong *)&DAT_7ff6ce7cf758);
        if ((char)uVar4 != '\0') {
          DAT_7ff6ce7cf764 = 1;
          return CONCAT71((int7)(uVar4 >> 8),1);
        }
      }
    }
  }
LAB_7ff6ce71c0db:
  return uVar4 & 0xffffffffffffff00;
}


