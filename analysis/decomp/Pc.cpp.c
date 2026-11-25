// #### module: Pc.cpp   (11 functions) ####

// ===== sub_159B0  Pc_Relogin  size=365 =====

void Pc_Relogin(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
               undefined8 param_5,undefined1 param_6,undefined1 param_7,undefined1 param_8,
               short param_9)

{
  longlong *plVar1;
  int iVar2;
  
  LogWrite(1,(ushort *)L"Pc.cpp",0x60,
           (ushort *)
           L"[pc], relogin, old-pcname:%s, old-pcdbid:0x%I64x, old-pcid:0x%I64x, old-cluster-id:%d, old-tid:0x%I64x, new-pcname:%s, new-pcdbid:0x%I64x, new-pcid:0x%I64x, new-cluster-id:%d, new-tid:0x%I64x"
           ,(wchar_t *)(param_1 + 0xd2),*(undefined8 *)(param_1 + 0x40),
           *(undefined8 *)(param_1 + 0x48),(int)*(short *)(param_1 + 0xcc),
           *(undefined8 *)(param_1 + 0x38),param_5,param_3,param_4,(int)param_9,param_2);
  *(short *)(param_1 + 0xcc) = param_9;
  iVar2 = 0;
  *(undefined8 *)(param_1 + 0x38) = param_2;
  *(undefined4 *)(param_1 + 200) = 0;
  *(undefined8 *)(param_1 + 0x40) = param_3;
  *(undefined8 *)(param_1 + 0x48) = param_4;
  Pc_CopyName((wchar_t *)(param_1 + 0xd2),0xffffffffffffffff,L"%s",param_5);
  *(undefined1 *)(param_1 + 0x115) = param_7;
  *(undefined1 *)(param_1 + 0x114) = param_6;
  *(undefined1 *)(param_1 + 0x116) = param_8;
  *(undefined4 *)(param_1 + 200) = 0;
  if (*(longlong *)(param_1 + 0x88) != *(longlong *)(param_1 + 0x90)) {
    for (plVar1 = *(longlong **)(param_1 + 0x88); plVar1 != *(longlong **)(param_1 + 0x90);
        plVar1 = plVar1 + 3) {
      iVar2 = iVar2 + *(short *)(*plVar1 + 0xae);
      *(int *)(param_1 + 200) = iVar2;
    }
  }
  return;
}



// ===== sub_15B20  Pc_AddRegister  size=798 =====

void Pc_AddRegister(longlong param_1,longlong param_2,longlong param_3)

{
  short sVar1;
  int iVar2;
  longlong lVar3;
  __time64_t _Var4;
  longlong lVar5;
  uint uVar6;
  longlong *plVar7;
  longlong local_38;
  longlong local_30;
  undefined2 local_28;
  undefined2 local_26;
  undefined1 local_24;
  char local_23;
  
  plVar7 = *(longlong **)(param_1 + 0x68);
  sVar1 = *(short *)(param_2 + 8);
  do {
    if (plVar7 == *(longlong **)(param_1 + 0x70)) {
LAB_7ff6ce715b77:
      iVar2 = *(int *)(param_2 + 0x1c);
      if ((iVar2 != 0) && (iVar2 < param_3)) {
        param_3 = (longlong)iVar2;
      }
      if (param_3 < 0) {
        param_3 = 0;
      }
      local_38 = param_2;
      local_30 = param_3;
      if ((*(char *)(param_2 + 0x21) == '\0') && (*(char *)(param_2 + 0x23) == '\0')) {
        if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x58) != '\0') {
          LogWrite(1,(ushort *)L"Pc.cpp",0xbe,
                   (ushort *)
                   L"[pc], register add(add), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d"
                   ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,(int)sVar1,
                   *(undefined8 *)(param_2 + 0x10),param_3);
        }
        local_28 = *(undefined2 *)(param_2 + 8);
        local_26 = *(undefined2 *)(param_2 + 0x18);
        local_24 = 0;
        local_23 = *(char *)(param_2 + 0x23);
        if (local_23 == '\0') {
          if (*(char *)(param_2 + 0x20) == '\x01') {
            local_23 = '\x01';
          }
        }
        Vector_PushBack24((ulonglong *)(param_1 + 0x68),&local_38);
      }
      else {
        if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x58) != '\0') {
          LogWrite(1,(ushort *)L"Pc.cpp",0xb4,
                   (ushort *)
                   L"[pc], register add(add), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d"
                   ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,(int)sVar1,
                   *(undefined8 *)(param_2 + 0x10),param_3);
        }
        local_28 = *(undefined2 *)(param_2 + 8);
        local_26 = *(undefined2 *)(param_2 + 0x18);
        local_24 = 1;
        local_23 = *(char *)(param_2 + 0x23);
        if (local_23 == '\0') {
          if (*(char *)(param_2 + 0x20) == '\x01') {
            local_23 = '\x01';
          }
        }
        Vector_PushBack24((ulonglong *)(param_1 + 0x68),&local_38);
        *(undefined1 *)(param_1 + 0xce) = 1;
      }
LAB_7ff6ce715dd0:
      uVar6 = 0;
      _Var4 = _time64((__time64_t *)0x0);
      plVar7 = (longlong *)(param_2 + 0x28);
      do {
        if (*plVar7 == 0) {
          return;
        }
        lVar5 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))();
        Pc_CompleteAchievement(param_1,_Var4,lVar5);
        uVar6 = uVar6 + 1;
        plVar7 = plVar7 + 1;
      } while (uVar6 < 8);
      return;
    }
    if (*(short *)(*plVar7 + 8) == sVar1) {
      if (plVar7 != *(longlong **)(param_1 + 0x70)) {
        lVar5 = plVar7[1];
        plVar7[1] = plVar7[1] + param_3;
        iVar2 = *(int *)(param_2 + 0x1c);
        if ((iVar2 != 0) && ((longlong)iVar2 <= plVar7[1])) {
          plVar7[1] = (longlong)iVar2;
        }
        lVar3 = plVar7[1];
        if (lVar3 < 0) {
          lVar3 = 0;
        }
        plVar7[1] = lVar3;
        if (((lVar5 != lVar3) && (*(char *)((longlong)plVar7 + 0x14) != '\x01')) &&
           ((*(char *)(param_2 + 0x21) != '\0' || (*(char *)(param_2 + 0x23) != '\0')))) {
          if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x58) != '\0') {
            LogWrite(1,(ushort *)L"Pc.cpp",0x9b,
                     (ushort *)
                     L"[pc], register update(add), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, old:%I64d, new:%I64d"
                     ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,(int)*(short *)(param_2 + 8),
                     *(undefined8 *)(param_2 + 0x10),lVar5,lVar3);
          }
          *(undefined1 *)((longlong)plVar7 + 0x14) = 2;
          *(undefined1 *)(param_1 + 0xce) = 1;
        }
        goto LAB_7ff6ce715dd0;
      }
      goto LAB_7ff6ce715b77;
    }
    plVar7 = plVar7 + 3;
  } while( true );
}



// ===== sub_15E40  Pc_SetRegister  size=668 =====

void Pc_SetRegister(longlong param_1,longlong param_2,longlong param_3)

{
  short sVar1;
  longlong lVar2;
  __time64_t _Var3;
  longlong *plVar4;
  longlong local_38;
  longlong local_30;
  undefined2 local_28;
  undefined2 local_26;
  undefined1 local_24;
  char local_23;
  
  plVar4 = *(longlong **)(param_1 + 0x68);
  sVar1 = *(short *)(param_2 + 8);
  do {
    if (plVar4 == *(longlong **)(param_1 + 0x70)) {
LAB_7ff6ce715e97:
      local_38 = param_2;
      local_30 = param_3;
      if ((*(char *)(param_2 + 0x21) == '\0') && (*(char *)(param_2 + 0x23) == '\0')) {
        if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x58) != '\0') {
          LogWrite(1,(ushort *)L"Pc.cpp",0xfd,
                   (ushort *)
                   L"[pc], register add(set), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d"
                   ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,(int)sVar1,
                   *(undefined8 *)(param_2 + 0x10),param_3);
        }
        local_28 = *(undefined2 *)(param_2 + 8);
        local_26 = *(undefined2 *)(param_2 + 0x18);
        local_24 = 0;
        local_23 = *(char *)(param_2 + 0x23);
        if (local_23 == '\0') {
          if (*(char *)(param_2 + 0x20) == '\x01') {
            local_23 = '\x01';
          }
        }
        Vector_PushBack24((ulonglong *)(param_1 + 0x68),&local_38);
      }
      else {
        if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x58) != '\0') {
          LogWrite(1,(ushort *)L"Pc.cpp",0xf3,
                   (ushort *)
                   L"[pc], register add(set), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:%I64d"
                   ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,(int)sVar1,
                   *(undefined8 *)(param_2 + 0x10),param_3);
        }
        local_28 = *(undefined2 *)(param_2 + 8);
        local_26 = *(undefined2 *)(param_2 + 0x18);
        local_24 = 1;
        local_23 = *(char *)(param_2 + 0x23);
        if (local_23 == '\0') {
          if (*(char *)(param_2 + 0x20) == '\x01') {
            local_23 = '\x01';
          }
        }
        Vector_PushBack24((ulonglong *)(param_1 + 0x68),&local_38);
        *(undefined1 *)(param_1 + 0xce) = 1;
      }
LAB_7ff6ce7160ad:
      _Var3 = _time64((__time64_t *)0x0);
      Pc_CheckAchievementReferences(param_1,_Var3,param_2);
      return;
    }
    if (*(short *)(*plVar4 + 8) == sVar1) {
      if (plVar4 != *(longlong **)(param_1 + 0x70)) {
        lVar2 = plVar4[1];
        if (((lVar2 != param_3) &&
            (plVar4[1] = param_3, *(char *)((longlong)plVar4 + 0x14) != '\x01')) &&
           ((*(char *)(param_2 + 0x21) != '\0' || (*(char *)(param_2 + 0x23) != '\0')))) {
          if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x58) != '\0') {
            LogWrite(1,(ushort *)L"Pc.cpp",0xe7,
                     (ushort *)
                     L"[pc], register update(set), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, old:%I64d, new:%I64d"
                     ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,(int)*(short *)(param_2 + 8),
                     *(undefined8 *)(param_2 + 0x10),lVar2,param_3);
          }
          *(undefined1 *)((longlong)plVar4 + 0x14) = 2;
          *(undefined1 *)(param_1 + 0xce) = 1;
        }
        goto LAB_7ff6ce7160ad;
      }
      goto LAB_7ff6ce715e97;
    }
    plVar4 = plVar4 + 3;
  } while( true );
}



// ===== sub_160E0  Pc_OrRegister  size=722 =====

void Pc_OrRegister(longlong param_1,longlong param_2,ulonglong param_3)

{
  short sVar1;
  __time64_t _Var2;
  longlong lVar3;
  uint uVar4;
  longlong *plVar5;
  longlong local_38;
  ulonglong local_30;
  undefined2 local_28;
  undefined2 local_26;
  undefined1 local_24;
  char local_23;
  
  plVar5 = *(longlong **)(param_1 + 0x68);
  sVar1 = *(short *)(param_2 + 8);
  do {
    if (plVar5 == *(longlong **)(param_1 + 0x70)) {
LAB_7ff6ce716137:
      local_38 = param_2;
      local_30 = param_3;
      if ((*(char *)(param_2 + 0x21) == '\0') && (*(char *)(param_2 + 0x23) == '\0')) {
        if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x58) != '\0') {
          LogWrite(1,(ushort *)L"Pc.cpp",300,
                   (ushort *)
                   L"[pc], register add(bitwise or), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:0x%I64x"
                   ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,(int)sVar1,
                   *(undefined8 *)(param_2 + 0x10),param_3);
        }
        local_28 = *(undefined2 *)(param_2 + 8);
        local_26 = *(undefined2 *)(param_2 + 0x18);
        local_24 = 0;
        local_23 = *(char *)(param_2 + 0x23);
        if (local_23 == '\0') {
          if (*(char *)(param_2 + 0x20) == '\x01') {
            local_23 = '\x01';
          }
        }
        Vector_PushBack24((ulonglong *)(param_1 + 0x68),&local_38);
      }
      else {
        if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x58) != '\0') {
          LogWrite(1,(ushort *)L"Pc.cpp",0x122,
                   (ushort *)
                   L"[pc], register add(bitwise or), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, new:0x%I64x"
                   ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,(int)sVar1,
                   *(undefined8 *)(param_2 + 0x10),param_3);
        }
        local_28 = *(undefined2 *)(param_2 + 8);
        local_26 = *(undefined2 *)(param_2 + 0x18);
        local_24 = 1;
        local_23 = *(char *)(param_2 + 0x23);
        if (local_23 == '\0') {
          if (*(char *)(param_2 + 0x20) == '\x01') {
            local_23 = '\x01';
          }
        }
        Vector_PushBack24((ulonglong *)(param_1 + 0x68),&local_38);
        *(undefined1 *)(param_1 + 0xce) = 1;
      }
LAB_7ff6ce716351:
      _Var2 = _time64((__time64_t *)0x0);
      uVar4 = 0;
      plVar5 = (longlong *)(param_2 + 0x28);
      do {
        if (*plVar5 == 0) {
          return;
        }
        lVar3 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))();
        Pc_CompleteAchievement(param_1,_Var2,lVar3);
        uVar4 = uVar4 + 1;
        plVar5 = plVar5 + 1;
      } while (uVar4 < 8);
      return;
    }
    if (*(short *)(*plVar5 + 8) == sVar1) {
      if (plVar5 != *(longlong **)(param_1 + 0x70)) {
        lVar3 = plVar5[1];
        plVar5[1] = plVar5[1] | param_3;
        if (((lVar3 != plVar5[1]) && (*(char *)((longlong)plVar5 + 0x14) != '\x01')) &&
           ((*(char *)(param_2 + 0x21) != '\0' || (*(char *)(param_2 + 0x23) != '\0')))) {
          if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x58) != '\0') {
            LogWrite(1,(ushort *)L"Pc.cpp",0x117,
                     (ushort *)
                     L"[pc], register update(bitwise or), pcdbid:0x%I64x, pcname:%s, register-id:%d, alias:%s, old:0x%I64x, new:0x%I64x"
                     ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,(int)*(short *)(param_2 + 8),
                     *(undefined8 *)(param_2 + 0x10),lVar3,plVar5[1]);
          }
          *(undefined1 *)((longlong)plVar5 + 0x14) = 2;
          *(undefined1 *)(param_1 + 0xce) = 1;
        }
        goto LAB_7ff6ce716351;
      }
      goto LAB_7ff6ce716137;
    }
    plVar5 = plVar5 + 3;
  } while( true );
}



// ===== sub_163C0  Pc_CollectRegisterChanges  size=381 =====

void Pc_CollectRegisterChanges(longlong param_1,ulonglong *param_2,ulonglong *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong local_res8;
  
  if ((*(char *)(param_1 + 0xce) != '\0') &&
     (lVar1 = *(longlong *)(param_1 + 0x70), *(longlong *)(param_1 + 0x68) != lVar1)) {
    for (lVar4 = *(longlong *)(param_1 + 0x68); lVar4 != lVar1; lVar4 = lVar4 + 0x18) {
      local_res8 = lVar4;
      if (*(char *)(lVar4 + 0x14) == '\x01') {
        plVar2 = (longlong *)param_2[1];
        if ((&local_res8 < plVar2) && (plVar3 = (longlong *)*param_2, plVar3 <= &local_res8)) {
          if (plVar2 == (longlong *)param_2[2]) {
            Vector_Reserve8((longlong *)param_2);
          }
          if ((undefined8 *)param_2[1] != (undefined8 *)0x0) {
            *(undefined8 *)param_2[1] =
                 *(undefined8 *)(*param_2 + ((longlong)&local_res8 - (longlong)plVar3 >> 3) * 8);
          }
        }
        else {
          if (plVar2 == (longlong *)param_2[2]) {
            Vector_Reserve8((longlong *)param_2);
          }
          if ((longlong *)param_2[1] != (longlong *)0x0) {
            *(longlong *)param_2[1] = lVar4;
          }
        }
        param_2[1] = param_2[1] + 8;
LAB_7ff6ce71650c:
        *(undefined1 *)(lVar4 + 0x14) = 0;
      }
      else if (*(char *)(lVar4 + 0x14) == '\x02') {
        plVar2 = (longlong *)param_3[1];
        if ((&local_res8 < plVar2) && (plVar3 = (longlong *)*param_3, plVar3 <= &local_res8)) {
          if (plVar2 == (longlong *)param_3[2]) {
            Vector_Reserve8((longlong *)param_3);
          }
          if ((undefined8 *)param_3[1] != (undefined8 *)0x0) {
            *(undefined8 *)param_3[1] =
                 *(undefined8 *)(*param_3 + ((longlong)&local_res8 - (longlong)plVar3 >> 3) * 8);
            param_3[1] = param_3[1] + 8;
            goto LAB_7ff6ce71650c;
          }
        }
        else {
          if (plVar2 == (longlong *)param_3[2]) {
            Vector_Reserve8((longlong *)param_3);
          }
          if ((longlong *)param_3[1] != (longlong *)0x0) {
            *(longlong *)param_3[1] = lVar4;
          }
        }
        param_3[1] = param_3[1] + 8;
        goto LAB_7ff6ce71650c;
      }
    }
    *(undefined1 *)(param_1 + 0xce) = 0;
  }
  return;
}



// ===== sub_16540  Pc_CollectAchievementChanges  size=566 =====

void Pc_CollectAchievementChanges
               (longlong param_1,ulonglong *param_2,ulonglong *param_3,ulonglong *param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  longlong local_res8;
  
  if (((*(char *)(param_1 + 0xcf) != '\0') || (*(char *)(param_1 + 0xd0) != '\0')) &&
     (lVar4 = *(longlong *)(param_1 + 0x90), *(longlong *)(param_1 + 0x88) != lVar4)) {
    for (lVar3 = *(longlong *)(param_1 + 0x88); lVar3 != lVar4; lVar3 = lVar3 + 0x18) {
      local_res8 = lVar3;
      if (*(char *)(lVar3 + 0x14) == '\x01') {
        plVar1 = (longlong *)param_2[1];
        if ((&local_res8 < plVar1) && (plVar2 = (longlong *)*param_2, plVar2 <= &local_res8)) {
          if (plVar1 == (longlong *)param_2[2]) {
            Vector_Reserve8((longlong *)param_2);
          }
          if ((undefined8 *)param_2[1] != (undefined8 *)0x0) {
            *(undefined8 *)param_2[1] =
                 *(undefined8 *)(*param_2 + ((longlong)&local_res8 - (longlong)plVar2 >> 3) * 8);
          }
        }
        else {
          if (plVar1 == (longlong *)param_2[2]) {
            Vector_Reserve8((longlong *)param_2);
          }
          if ((longlong *)param_2[1] != (longlong *)0x0) {
            *(longlong *)param_2[1] = lVar3;
          }
        }
        param_2[1] = param_2[1] + 8;
LAB_7ff6ce7166a7:
        *(undefined1 *)(lVar3 + 0x14) = 0;
      }
      else if (*(char *)(lVar3 + 0x14) == '\x02') {
        plVar1 = (longlong *)param_3[1];
        if ((&local_res8 < plVar1) && (plVar2 = (longlong *)*param_3, plVar2 <= &local_res8)) {
          if (plVar1 == (longlong *)param_3[2]) {
            Vector_Reserve8((longlong *)param_3);
          }
          if ((undefined8 *)param_3[1] != (undefined8 *)0x0) {
            *(undefined8 *)param_3[1] =
                 *(undefined8 *)(*param_3 + ((longlong)&local_res8 - (longlong)plVar2 >> 3) * 8);
            param_3[1] = param_3[1] + 8;
            goto LAB_7ff6ce7166a7;
          }
        }
        else {
          if (plVar1 == (longlong *)param_3[2]) {
            Vector_Reserve8((longlong *)param_3);
          }
          if ((longlong *)param_3[1] != (longlong *)0x0) {
            *(longlong *)param_3[1] = lVar3;
          }
        }
        param_3[1] = param_3[1] + 8;
        goto LAB_7ff6ce7166a7;
      }
    }
    lVar3 = *(longlong *)(param_1 + 0xb0);
    for (lVar4 = *(longlong *)(param_1 + 0xa8); lVar4 != lVar3; lVar4 = lVar4 + 0x20) {
      if (*(char *)(lVar4 + 0x18) == '\x02') {
        plVar1 = (longlong *)param_4[1];
        local_res8 = lVar4;
        if ((&local_res8 < plVar1) && (plVar2 = (longlong *)*param_4, plVar2 <= &local_res8)) {
          if (plVar1 == (longlong *)param_4[2]) {
            Vector_Reserve8((longlong *)param_4);
          }
          if ((undefined8 *)param_4[1] != (undefined8 *)0x0) {
            *(undefined8 *)param_4[1] =
                 *(undefined8 *)(*param_4 + ((longlong)&local_res8 - (longlong)plVar2 >> 3) * 8);
          }
        }
        else {
          if (plVar1 == (longlong *)param_4[2]) {
            Vector_Reserve8((longlong *)param_4);
          }
          if ((longlong *)param_4[1] != (longlong *)0x0) {
            *(longlong *)param_4[1] = lVar4;
          }
        }
        param_4[1] = param_4[1] + 8;
        *(undefined1 *)(lVar4 + 0x18) = 0;
      }
    }
    *(undefined1 *)(param_1 + 0xcf) = 0;
  }
  return;
}



// ===== sub_16780  Pc_CheckTakeStepReward  size=468 =====

undefined8 Pc_CheckTakeStepReward(longlong param_1,longlong param_2,int param_3,undefined1 param_4)

{
  undefined8 uVar1;
  longlong lVar2;
  int line;
  short sVar3;
  undefined7 in_register_00000089;
  wchar_t *fmt;
  short sVar4;
  undefined8 local_res8;
  
  lVar2 = *(longlong *)(param_1 + 0x88);
  sVar4 = -1;
  sVar3 = 0;
  if (lVar2 != *(longlong *)(param_1 + 0x90)) {
    do {
      if (*(short *)(param_2 + 8) == *(short *)(lVar2 + 0x10)) {
        sVar3 = *(short *)(lVar2 + 0x12);
        break;
      }
      lVar2 = lVar2 + 0x18;
    } while (lVar2 != *(longlong *)(param_1 + 0x90));
  }
  lVar2 = *(longlong *)(param_1 + 0xa8);
  if (lVar2 != *(longlong *)(param_1 + 0xb0)) {
    do {
      if (*(short *)(param_2 + 8) == *(short *)(lVar2 + 0x10)) {
        sVar4 = *(short *)(lVar2 + 0x12);
        break;
      }
      lVar2 = lVar2 + 0x20;
    } while (lVar2 != *(longlong *)(param_1 + 0xb0));
  }
  if ((sVar3 == 0) && (sVar4 == -1)) {
    fmt = L"[pc], 0 == nowCompleteStep && -1 == nowRewardStep";
    line = 0x1cd;
  }
  else {
    if (*(char *)(param_2 + 0x18) != '\0') {
      return 7;
    }
    if ((*(char *)(param_2 + 0x19) != '\x01') && (*(longlong *)(param_2 + 0x20) != 0)) {
      if (param_3 <= sVar3) {
        if (param_3 <= sVar4) {
          return 8;
        }
        if (param_3 < 2) {
          return 0;
        }
        uVar1 = *(undefined8 *)(param_2 + 8);
        do {
          param_3 = param_3 + -1;
          if (param_3 <= sVar4) {
            return 0;
          }
          if (param_3 < 1) {
            return 0;
          }
          local_res8._0_2_ = (short)uVar1;
          local_res8._0_4_ = CONCAT22((short)param_3,(short)local_res8);
          local_res8._5_3_ = (undefined3)((ulonglong)uVar1 >> 0x28);
          local_res8._0_5_ = CONCAT14(param_4,(uint)local_res8);
          lVar2 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))
                            (*(longlong **)(DAT_7ff6ce7b77c8 + 0x80),local_res8);
          uVar1 = local_res8;
          if (lVar2 == 0) {
            lVar2 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))
                              (*(longlong **)(DAT_7ff6ce7b77c8 + 0x80),
                               CONCAT35(local_res8._5_3_,(uint5)(uint)local_res8));
            uVar1 = CONCAT35(local_res8._5_3_,(uint5)(uint)local_res8);
            if (lVar2 == 0) {
              LogWrite(0,(ushort *)L"Pc.cpp",0x1f8,
                       (ushort *)L"[pc], false == prevRecord.IsValid(), id:%d, step:%d, job:%d(%d)",
                       (int)(short)local_res8,(int)(short)param_3,0,
                       (int)(short)CONCAT71(in_register_00000089,param_4));
              return 5;
            }
          }
          local_res8 = uVar1;
          uVar1 = local_res8;
        } while (*(char *)(lVar2 + 0x90) == '\0');
      }
      return 9;
    }
    fmt = L"[pc], true == record->complete_from_client || 0 == record->register_ref[0]";
    line = 0x1d8;
  }
  LogWrite(0,(ushort *)L"Pc.cpp",line,(ushort *)fmt);
  return 5;
}



// ===== sub_16960  Pc_CheckAchievementReferences  size=106 =====

void Pc_CheckAchievementReferences(longlong param_1,undefined8 param_2,longlong param_3)

{
  longlong lVar1;
  longlong *plVar2;
  uint uVar3;
  
  uVar3 = 0;
  plVar2 = (longlong *)(param_3 + 0x28);
  do {
    if (*plVar2 == 0) {
      return;
    }
    lVar1 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))();
    Pc_CompleteAchievement(param_1,param_2,lVar1);
    uVar3 = uVar3 + 1;
    plVar2 = plVar2 + 1;
  } while (uVar3 < 8);
  return;
}



// ===== sub_169D0  Pc_CompleteAchievement  size=1210 =====

void Pc_CompleteAchievement(longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  int iVar2;
  undefined8 uVar3;
  bool bVar4;
  longlong *plVar5;
  longlong lVar6;
  longlong *plVar7;
  ulonglong uVar8;
  longlong lVar9;
  uint uVar10;
  int *piVar11;
  ulonglong uVar12;
  int iVar13;
  undefined8 local_res18;
  undefined8 in_stack_ffffffffffffff68;
  undefined4 uVar14;
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar15;
  undefined8 in_stack_ffffffffffffff80;
  undefined4 uVar16;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar17;
  longlong local_58;
  undefined8 local_50;
  undefined2 local_48;
  undefined2 uStack_46;
  undefined4 uStack_44;
  
  uVar14 = (undefined4)((ulonglong)in_stack_ffffffffffffff68 >> 0x20);
  uVar16 = (undefined4)((ulonglong)in_stack_ffffffffffffff80 >> 0x20);
  uVar17 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  if (*(char *)(param_3 + 0x18) == '\0') {
    iVar13 = -1;
    if (*(longlong *)(param_1 + 0x88) != *(longlong *)(param_1 + 0x90)) {
      plVar5 = *(longlong **)(param_1 + 0x88);
      if (plVar5 != *(longlong **)(param_1 + 0x90)) {
        plVar7 = plVar5;
        do {
          if (*(short *)(param_3 + 8) == *(short *)(*plVar7 + 8)) {
            lVar9 = ((longlong)plVar7 - (longlong)plVar5) / 6 +
                    ((longlong)plVar7 - (longlong)plVar5 >> 0x3f);
            iVar13 = (int)(lVar9 >> 2) - (int)(lVar9 >> 0x3f);
            if (*(short *)(param_3 + 10) <= *(short *)(*plVar7 + 10)) {
              return;
            }
            break;
          }
          plVar7 = plVar7 + 3;
        } while (plVar7 != *(longlong **)(param_1 + 0x90));
      }
    }
    bVar4 = true;
    if ((*(char *)(param_3 + 0x19) == '\0') &&
       (plVar5 = (longlong *)(param_3 + 0x20), *(longlong *)(param_3 + 0x20) != 0)) {
      uVar10 = 0;
      lVar9 = 0;
      piVar11 = (int *)(param_3 + 0x50);
      do {
        if ((!bVar4) || (*plVar5 == 0)) break;
        uVar12 = 0;
        for (plVar7 = *(longlong **)(param_1 + 0x68); plVar7 != *(longlong **)(param_1 + 0x70);
            plVar7 = plVar7 + 3) {
          if (*(short *)(*plVar7 + 8) == (short)*plVar5) {
            if (plVar7 != *(longlong **)(param_1 + 0x70)) {
              uVar12 = plVar7[1];
            }
            break;
          }
        }
        cVar1 = *(char *)(param_3 + 0x48 + lVar9);
        if (cVar1 == '\x01') {
          if ((longlong)uVar12 < (longlong)*piVar11) {
            bVar4 = false;
          }
        }
        else if (cVar1 == '\x02') {
          if ((longlong)*piVar11 < (longlong)uVar12) {
            bVar4 = false;
          }
        }
        else if (cVar1 == '\x03') {
          uVar8 = (1L << ((byte)*piVar11 & 0x3f)) - 1;
          if (uVar8 != (uVar8 & uVar12)) {
            bVar4 = false;
          }
        }
        else {
          bVar4 = false;
        }
        uVar10 = uVar10 + 1;
        lVar9 = lVar9 + 1;
        plVar5 = plVar5 + 1;
        piVar11 = piVar11 + 1;
      } while (uVar10 < 5);
    }
    plVar5 = (longlong *)
             AchievementGameChannel_FindByCluster
                       (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758),*(short *)(param_1 + 0xcc)
                       );
    if (bVar4) {
      iVar2 = *(int *)(param_1 + 200);
      uStack_44 = CONCAT31(uStack_44._1_3_,1);
      local_58 = param_3;
      local_50 = param_2;
      if (iVar13 < 0) {
        local_48 = *(undefined2 *)(param_3 + 8);
        uStack_46 = *(undefined2 *)(param_3 + 10);
        Vector_PushBack24((ulonglong *)(param_1 + 0x88),&local_58);
        *(int *)(param_1 + 200) = *(int *)(param_1 + 200) + (int)*(short *)(param_3 + 0xae);
        LogWrite(1,(ushort *)L"Pc.cpp",0x26e,
                 (ushort *)
                 L"[pc], completed add, pcdbid:0x%I64x, pcname:%s, achievement-id:%d, achievement-step:%d, alias:%s, score-old:%d, score-new:%d"
                 ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,
                 CONCAT44(uVar14,(int)*(short *)(param_3 + 8)),(int)*(short *)(param_3 + 10),
                 *(undefined8 *)(param_3 + 0x10),CONCAT44(uVar16,iVar2),
                 CONCAT44(uVar17,*(undefined4 *)(param_1 + 200)));
      }
      else {
        uVar12 = *(ulonglong *)(param_1 + 0x88);
        lVar6 = (longlong)iVar13;
        lVar9 = *(longlong *)(uVar12 + lVar6 * 0x18);
        *(int *)(param_1 + 200) = iVar2 - *(short *)(lVar9 + 0xae);
        local_48 = *(undefined2 *)(param_3 + 8);
        uStack_46 = *(undefined2 *)(param_3 + 10);
        uVar16 = *(undefined4 *)(param_3 + 8);
        if (*(char *)(uVar12 + 0x14 + lVar6 * 0x18) != '\x01') {
          uStack_44 = CONCAT31(uStack_44._1_3_,2);
        }
        *(longlong *)(uVar12 + lVar6 * 0x18) = param_3;
        *(undefined8 *)(uVar12 + 8 + lVar6 * 0x18) = param_2;
        *(ulonglong *)(uVar12 + 0x10 + lVar6 * 0x18) = CONCAT44(uStack_44,uVar16);
        *(int *)(param_1 + 200) = *(int *)(param_1 + 200) + (int)*(short *)(param_3 + 0xae);
        LogWrite(1,(ushort *)L"Pc.cpp",0x27e,
                 (ushort *)
                 L"[pc], completed step update, pcdbid:0x%I64x, pcname:%s, achievement-id:%d, achievement-step-old:%d, achievement-step-new:%d, old-alias:%s, new-alias:%s, score-old:%d, score-new:%d"
                 ,*(undefined8 *)(param_1 + 0x40),param_1 + 0xd2,
                 CONCAT44(uVar14,(int)*(short *)(param_3 + 8)),(int)*(short *)(lVar9 + 10),
                 CONCAT44(uVar15,(int)*(short *)(param_3 + 10)),*(undefined8 *)(lVar9 + 0x10),
                 *(undefined8 *)(param_3 + 0x10),iVar2,*(undefined4 *)(param_1 + 200));
      }
      uVar10 = 0;
      lVar9 = 0;
      plVar7 = (longlong *)(param_3 + 0x20);
      do {
        if (*plVar7 == 0) break;
        if ((*(char *)(lVar9 + 0x65 + param_3) != '\0') &&
           (lVar6 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0xe0) + 0x70))(), lVar6 != 0)) {
          Pc_SetRegister(param_1,lVar6,0);
        }
        uVar10 = uVar10 + 1;
        lVar9 = lVar9 + 1;
        plVar7 = plVar7 + 1;
      } while (uVar10 < 5);
      *(undefined1 *)(param_1 + 0xcf) = 1;
      if (plVar5 == (longlong *)0x0) {
        return;
      }
      uVar3 = *(undefined8 *)(param_3 + 8);
      local_res18._4_4_ = (undefined4)((ulonglong)uVar3 >> 0x20);
      local_res18._0_4_ = CONCAT22((short)((ulonglong)uVar3 >> 0x10) + 1,(short)uVar3);
      (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))
                (*(longlong **)(DAT_7ff6ce7b77c8 + 0x80),local_res18);
      FUN_7ff6ce725d60(plVar5,"hsqqqhhhc",10,param_1 + 0xd2);
    }
    if (plVar5 != (longlong *)0x0) {
      RefCnt_Release(plVar5,L"AchievementSessionHandler.cpp",0x217);
    }
  }
  return;
}



// ===== sub_16E90  Pc_RecordTakeStepReward  size=407 =====

undefined8
Pc_RecordTakeStepReward
          (longlong param_1,longlong param_2,short param_3,longlong param_4,undefined1 param_5,
          undefined4 param_6)

{
  longlong *plVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  longlong lVar5;
  undefined8 *puVar6;
  longlong local_38;
  longlong local_30;
  undefined2 local_28;
  short sStack_26;
  undefined4 uStack_24;
  undefined1 local_20;
  undefined7 uStack_1f;
  
  uVar4 = Pc_CheckTakeStepReward(param_1,param_2,(int)param_3,param_5);
  if ((short)uVar4 == 0) {
    lVar5 = *(longlong *)(param_1 + 0xa8);
    if (lVar5 != *(longlong *)(param_1 + 0xb0)) {
      do {
        if (*(short *)(param_2 + 8) == *(short *)(lVar5 + 0x10)) {
          *(undefined1 *)(lVar5 + 0x18) = 2;
          *(short *)(lVar5 + 0x12) = param_3;
          *(longlong *)(lVar5 + 8) = param_4;
          *(undefined4 *)(lVar5 + 0x14) = param_6;
          *(undefined1 *)(param_1 + 0xd0) = 1;
          break;
        }
        lVar5 = lVar5 + 0x20;
      } while (lVar5 != *(longlong *)(param_1 + 0xb0));
    }
    if (*(char *)(param_1 + 0xd0) == '\0') {
      local_28 = *(undefined2 *)(param_2 + 8);
      plVar1 = *(longlong **)(param_1 + 0xb0);
      uStack_24 = param_6;
      local_20 = 2;
      local_38 = param_2;
      local_30 = param_4;
      sStack_26 = param_3;
      if ((&local_38 < plVar1) && (plVar2 = *(longlong **)(param_1 + 0xa8), plVar2 <= &local_38)) {
        if (plVar1 == *(longlong **)(param_1 + 0xb8)) {
          Vector_Reserve32((longlong *)(param_1 + 0xa8));
        }
        puVar3 = *(undefined8 **)(param_1 + 0xb0);
        puVar6 = (undefined8 *)
                 (((longlong)&local_38 - (longlong)plVar2 & 0xffffffffffffffe0U) +
                 *(longlong *)(param_1 + 0xa8));
        if (puVar3 != (undefined8 *)0x0) {
          *puVar3 = *puVar6;
          puVar3[1] = puVar6[1];
          puVar3[2] = puVar6[2];
          puVar3[3] = puVar6[3];
        }
      }
      else {
        if (plVar1 == *(longlong **)(param_1 + 0xb8)) {
          Vector_Reserve32((longlong *)(param_1 + 0xa8));
        }
        plVar1 = *(longlong **)(param_1 + 0xb0);
        if (plVar1 != (longlong *)0x0) {
          *plVar1 = param_2;
          plVar1[1] = param_4;
          plVar1[2] = CONCAT44(uStack_24,CONCAT22(sStack_26,local_28));
          plVar1[3] = CONCAT71(uStack_1f,local_20);
        }
      }
      *(longlong *)(param_1 + 0xb0) = *(longlong *)(param_1 + 0xb0) + 0x20;
      *(undefined1 *)(param_1 + 0xd0) = 1;
    }
    uVar4 = 0;
  }
  return uVar4;
}



// ===== sub_17030  Pc_SendCompleteTakeRewardFail  size=226 =====

void Pc_SendCompleteTakeRewardFail(longlong param_1)

{
  short in_R9W;
  short in_stack_00000028;
  short in_stack_00000030;
  
  AchievementGameChannel_SendFmt
            (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758),*(short *)(param_1 + 0xcc),"hEqqhhh",
             9);
  LogWrite(0,(ushort *)L"Pc.cpp",0x2ce,
           (ushort *)
           L"[pc], SendCompleteTakeRewardFail, pcName:%s, pcId:0x%I64x, pcDbId:0x%I64x, achievementId:%d, rewardStep:%d, job:%d, escrowId:0x%I64x, reason:%d, "
           ,param_1 + 0xd2,*(undefined8 *)(param_1 + 0x48),*(undefined8 *)(param_1 + 0x40),
           (int)in_R9W,(int)in_stack_00000028,(int)in_stack_00000030);
  return;
}


