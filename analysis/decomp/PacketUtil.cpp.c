// #### module: PacketUtil.cpp   (9 functions) ####

// ===== sub_0C6C0  AchievementSessionHandler_OnClientEvents  size=1710 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 AchievementSessionHandler_OnClientEvents(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  longlong *plVar4;
  ulonglong extraout_RAX;
  ulonglong extraout_RAX_00;
  int iVar5;
  undefined1 auStack_e8 [32];
  longlong *local_c8;
  longlong **local_c0;
  longlong *local_b8;
  short *local_b0;
  short local_a8 [2];
  short local_a4 [2];
  short local_a0 [2];
  short local_9c [2];
  short local_98 [4];
  longlong *local_90;
  longlong local_88;
  longlong local_80;
  longlong local_78;
  undefined **local_70;
  char *local_68;
  undefined4 local_60;
  int local_5c;
  uint local_58;
  short asStack_50 [4];
  int aiStack_48 [4];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_e8;
  local_68 = "hqqqqhChh;Chh;";
  local_70 = RepeatPacketDecomposer::vftable;
  local_b0 = local_a8;
  local_b8 = &local_78;
  local_c0 = &local_90;
  local_c8 = &local_88;
  local_80 = 0;
  local_88 = 0;
  local_90 = (longlong *)0x0;
  local_78 = 0;
  local_a8[0] = 0;
  local_60 = 0xe;
  local_5c = 1;
  local_58 = 2;
  aiStack_48[3] = -1;
  uVar2 = Packet_DecomposeAt(param_2,(longlong *)&local_70,5,&local_80);
  if ((short)uVar2 != 0) {
    if (param_2 == 0) {
      LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0xf1,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0xf1,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailA("source\\PacketUtil.cpp",0xf1,"");
    }
    uVar2 = RepeatPacketDecomposer_BeginRepeat
                      ((longlong)&local_70,
                       (undefined2 *)((longlong)*(short **)(param_2 + 8) + (ulonglong)local_58 + 2),
                       (ushort)(**(short **)(param_2 + 8) - 2) - local_58);
    iVar5 = 0;
    if (0 < (short)uVar2) {
      do {
        local_c8 = (longlong *)local_98;
        uVar3 = Packet_DecomposeAt(param_2,(longlong *)&local_70,2,local_9c);
        if ((short)uVar3 == 0) {
          local_c8 = local_90;
          LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x28e,
                   (ushort *)
                   L"[achievement], increment register from client event; decompose failed, pcdbid:0x%I64x"
                  );
          uVar2 = extraout_RAX;
          goto LAB_7ff6ce70cd2d;
        }
        local_5c = aiStack_48[aiStack_48[3]] + 1;
        asStack_50[aiStack_48[3]] = asStack_50[aiStack_48[3]] + -1;
        plVar4 = (longlong *)
                 (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                           (DAT_7ff6ce7b7428,0x70,L"AchievementSessionHandler.cpp",0x294);
        if (plVar4 == (longlong *)0x0) {
          local_b0 = (short *)CONCAT44(local_b0._4_4_,(int)local_98[0]);
          local_b8 = (longlong *)CONCAT44(local_b8._4_4_,(int)local_9c[0]);
          local_c0 = (longlong **)CONCAT44(local_c0._4_4_,(int)local_a8[0]);
          local_c8 = local_90;
          LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x297,
                   (ushort *)
                   L"[achievement], increment register from client event; create failed, pcdbid:0x%I64x, cluster-id:%d, register-id:%d, register-value:%d"
                  );
        }
        else {
          *(undefined4 *)((longlong)plVar4 + 0xc) = 1;
          *(undefined4 *)(plVar4 + 1) = 10;
          plVar4[2] = 0;
          plVar4[3] = 0;
          plVar4[5] = 0;
          plVar4[6] = 0;
          *(undefined4 *)(plVar4 + 7) = 0;
          plVar4[8] = 0;
          *plVar4 = (longlong)AchievementEvent::vftable;
          plVar4[9] = 0;
          plVar4[10] = 0;
          plVar4[0xb] = 0;
          plVar4[0xc] = 0;
          LOCK();
          DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
          UNLOCK();
          LOCK();
          DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
          UNLOCK();
          plVar4[3] = local_80;
          plVar4[4] = local_88;
          plVar4[8] = (longlong)&PTR_PTR_7ff6ce7c6ba8;
          lVar1 = DAT_7ff6ce7b77a8;
          *plVar4 = (longlong)AchievementIncrementRegisterFromClientEvent::vftable;
          plVar4[5] = (longlong)local_90;
          plVar4[6] = local_78;
          *(short *)((longlong)plVar4 + 0x3a) = local_a8[0];
          *(short *)(plVar4 + 0xd) = local_9c[0];
          *(short *)((longlong)plVar4 + 0x6a) = local_98[0];
          *(undefined2 *)(plVar4 + 7) = 0x3f5;
          AchievementEventManager_PostEvent(*(LPCRITICAL_SECTION *)(lVar1 + 0x740),(longlong)plVar4)
          ;
          lVar1 = *(longlong *)(DAT_7ff6ce7b77a8 + 0x738);
          if (*(char *)(lVar1 + 0x28) != '\0') {
            EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
            AchievementEventList_PushBack((longlong *)(lVar1 + 0x58),(longlong)plVar4);
            LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
            if (*(HANDLE *)(lVar1 + 0x78) != (HANDLE)0x0) {
              SetEvent(*(HANDLE *)(lVar1 + 0x78));
            }
          }
          RefCnt_Release(plVar4,L"AchievementSessionHandler.cpp",0x29d);
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < (short)uVar2);
    }
    if ((aiStack_48[3] < 0) || (local_68[aiStack_48[aiStack_48[3]]] != 'C')) {
      LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0xf8,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0xf8,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailA("source\\PacketUtil.cpp",0xf8,"");
    }
    (*(code *)local_70[7])(&local_70);
    aiStack_48[3] = aiStack_48[3] + -1;
    uVar2 = RepeatPacketDecomposer_BeginRepeat
                      ((longlong)&local_70,
                       (undefined2 *)((longlong)*(short **)(param_2 + 8) + (ulonglong)local_58 + 2),
                       (ushort)(**(short **)(param_2 + 8) - 2) - local_58);
    iVar5 = 0;
    if (0 < (short)uVar2) {
      do {
        local_c8 = (longlong *)local_a0;
        uVar3 = Packet_DecomposeAt(param_2,(longlong *)&local_70,2,local_a4);
        if ((short)uVar3 == 0) {
          local_c8 = local_90;
          LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x2aa,
                   (ushort *)
                   L"[achievement], complete achievement from client; decompose failed, pcdbid:0x%I64x"
                  );
          uVar2 = extraout_RAX_00;
          goto LAB_7ff6ce70cd2d;
        }
        local_5c = aiStack_48[aiStack_48[3]] + 1;
        asStack_50[aiStack_48[3]] = asStack_50[aiStack_48[3]] + -1;
        plVar4 = (longlong *)
                 (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                           (DAT_7ff6ce7b7428,0x70,L"AchievementSessionHandler.cpp",0x2b0);
        if (plVar4 == (longlong *)0x0) {
          local_b0 = (short *)CONCAT44(local_b0._4_4_,(int)local_a0[0]);
          local_b8 = (longlong *)CONCAT44(local_b8._4_4_,(int)local_a4[0]);
          local_c0 = (longlong **)CONCAT44(local_c0._4_4_,(int)local_a8[0]);
          local_c8 = local_90;
          LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x2b3,
                   (ushort *)
                   L"[achievement], complete achievement from client event; create failed, pcdbid:0x%I64x, cluster-id:%d, achievement-id:%d, achievement-step:%d"
                  );
        }
        else {
          *(undefined4 *)((longlong)plVar4 + 0xc) = 1;
          *(undefined4 *)(plVar4 + 1) = 10;
          plVar4[2] = 0;
          plVar4[3] = 0;
          plVar4[5] = 0;
          plVar4[6] = 0;
          *(undefined4 *)(plVar4 + 7) = 0;
          plVar4[8] = 0;
          *plVar4 = (longlong)AchievementEvent::vftable;
          plVar4[9] = 0;
          plVar4[10] = 0;
          plVar4[0xb] = 0;
          plVar4[0xc] = 0;
          LOCK();
          DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
          UNLOCK();
          LOCK();
          DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
          UNLOCK();
          plVar4[3] = local_80;
          plVar4[4] = local_88;
          plVar4[8] = (longlong)&PTR_PTR_7ff6ce7c6bd0;
          lVar1 = DAT_7ff6ce7b77a8;
          *plVar4 = (longlong)AchievementCompleteRequestFromClientEvent::vftable;
          plVar4[5] = (longlong)local_90;
          plVar4[6] = local_78;
          *(short *)((longlong)plVar4 + 0x3a) = local_a8[0];
          *(short *)(plVar4 + 0xd) = local_a4[0];
          *(short *)((longlong)plVar4 + 0x6a) = local_a0[0];
          *(undefined2 *)(plVar4 + 7) = 0x3f6;
          AchievementEventManager_PostEvent(*(LPCRITICAL_SECTION *)(lVar1 + 0x740),(longlong)plVar4)
          ;
          lVar1 = *(longlong *)(DAT_7ff6ce7b77a8 + 0x738);
          if (*(char *)(lVar1 + 0x28) != '\0') {
            EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
            AchievementEventList_PushBack((longlong *)(lVar1 + 0x58),(longlong)plVar4);
            LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
            if (*(HANDLE *)(lVar1 + 0x78) != (HANDLE)0x0) {
              SetEvent(*(HANDLE *)(lVar1 + 0x78));
            }
          }
          RefCnt_Release(plVar4,L"AchievementSessionHandler.cpp",0x2b9);
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < (short)uVar2);
    }
    if ((aiStack_48[3] < 0) || (local_68[aiStack_48[aiStack_48[3]]] != 'C')) {
      LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0xf8,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0xf8,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailA("source\\PacketUtil.cpp",0xf8,"");
    }
    uVar2 = (*(code *)local_70[7])(&local_70);
  }
LAB_7ff6ce70cd2d:
  return CONCAT71((int7)(uVar2 >> 8),1);
}



// ===== sub_0CD70  AchievementSessionHandler_ParseDebugEvent  size=164 =====

undefined8 AchievementSessionHandler_ParseDebugEvent(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  int iVar2;
  longlong *plVar3;
  undefined4 extraout_var;
  undefined8 uVar4;
  
  plVar3 = ParseAchievementEvent_CreateFromPacket(param_2);
  uVar4 = 0;
  if (plVar3 != (longlong *)0x0) {
    AchievementEventManager_PostEvent
              (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x740),(longlong)plVar3);
    lVar1 = *(longlong *)(DAT_7ff6ce7b77a8 + 0x738);
    if (*(char *)(lVar1 + 0x28) != '\0') {
      EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      AchievementEventList_PushBack((longlong *)(lVar1 + 0x58),(longlong)plVar3);
      LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      if (*(HANDLE *)(lVar1 + 0x78) != (HANDLE)0x0) {
        SetEvent(*(HANDLE *)(lVar1 + 0x78));
      }
    }
    iVar2 = RefCnt_Release(plVar3,L"AchievementSessionHandler.cpp",0x2ca);
    uVar4 = CONCAT44(extraout_var,iVar2);
  }
  return CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
}



// ===== sub_1D850  PacketUtil_SkipRepeatBlock  size=247 =====

void PacketUtil_SkipRepeatBlock(longlong param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = 1;
  if (*(char *)((longlong)*(int *)(param_1 + 0x14) + -1 + *(longlong *)(param_1 + 8)) != 'C') {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x18,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x18,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\PacketUtil.cpp",0x18,"");
  }
  do {
    cVar1 = *(char *)((longlong)*(int *)(param_1 + 0x14) + *(longlong *)(param_1 + 8));
    if (cVar1 == '\0') {
      LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x1c,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x1c,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailA("source\\PacketUtil.cpp",0x1c,"");
      return;
    }
    if (cVar1 == 'C') {
      iVar2 = iVar2 + 1;
    }
    else if (cVar1 == ';') {
      iVar2 = iVar2 + -1;
    }
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
  } while (0 < iVar2);
  return;
}



// ===== sub_1D950  PacketUtil_BeginRepeat  size=708 =====

void PacketUtil_BeginRepeat(longlong param_1,longlong param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  longlong lVar5;
  int iVar6;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar7;
  undefined8 in_stack_ffffffffffffffe0;
  
  *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + 1;
  iVar6 = *(int *)(param_1 + 0x3c);
  if (param_2 == 0) {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x31,
             (ushort *)L"[packet], packet is null pointer");
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x32,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x32,(ushort *)L"== CRASH == ASSERT CRASH");
    iVar6 = 0x32;
    goto LAB_7ff6ce71dbfd;
  }
  psVar4 = *(short **)(param_2 + 8);
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  if (psVar4 == (short *)0x0) {
LAB_7ff6ce71db98:
    iVar6 = 0;
  }
  else {
    if (1 < (ushort)(4000U - *psVar4)) {
      if (2 < iVar6) {
        LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x3b,
                 (ushort *)L"[packet], too many nested Repeat Format, current depth:%d, format:%s",
                 CONCAT44(uVar7,iVar6),*(undefined8 *)(param_1 + 8));
        return;
      }
      iVar2 = *(int *)(param_1 + 0xa0);
      uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20);
      if (iVar2 < 0) {
        if (*(char *)((longlong)*(int *)(param_1 + 0x14) + *(longlong *)(param_1 + 8)) != 'C') {
          LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x3f,
                   (ushort *)
                   L"[packet], invalid PushRepeatCount call when format is not \'C\', format:%s, index:%d"
                   ,*(longlong *)(param_1 + 8),CONCAT44(uVar7,*(int *)(param_1 + 0x14)));
          LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x40,(ushort *)L"== CRASH == ASSERT CRASH")
          ;
          Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x40,
                       (ushort *)L"== CRASH == ASSERT CRASH");
          iVar6 = 0x40;
          goto LAB_7ff6ce71dbfd;
        }
        if (iVar2 < 0) goto LAB_7ff6ce71db20;
      }
      iVar3 = *(int *)((longlong)iVar2 * 0x20 + 0x58 + param_1);
      lVar5 = *(longlong *)((longlong)iVar2 * 0x20 + 0x50 + param_1);
      if (*(char *)(iVar3 + lVar5) == 'C') {
LAB_7ff6ce71db20:
        *(longlong *)(param_1 + 0x18 + (longlong)iVar6 * 8) =
             (longlong)**(short **)(param_2 + 8) + (longlong)*(short **)(param_2 + 8);
        if (*(int *)(param_1 + 0xa0) < 0) {
          *(undefined4 *)(param_1 + 0x30 + (longlong)*(int *)(param_1 + 0x3c) * 4) =
               *(undefined4 *)(param_1 + 0x14);
          *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
        }
        else {
          *(undefined4 *)(param_1 + 0x30 + (longlong)*(int *)(param_1 + 0x3c) * 4) =
               *(undefined4 *)((longlong)*(int *)(param_1 + 0xa0) * 0x20 + 0x58 + param_1);
          piVar1 = (int *)((longlong)*(int *)(param_1 + 0xa0) * 0x20 + 0x58 + param_1);
          *piVar1 = *piVar1 + 1;
        }
        **(undefined2 **)(param_1 + 0x18 + (longlong)*(int *)(param_1 + 0x3c) * 8) = 0;
        Packet_Advance(param_2,2);
        return;
      }
      LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x45,
               (ushort *)
               L"[packet], invalid PushRepeatCount call when inner format is not \'C\', format:%s, index:%d, innerFormat:%s, innerIndex:%d"
               ,*(undefined8 *)(param_1 + 8),CONCAT44(uVar7,*(undefined4 *)(param_1 + 0x14)),lVar5,
               iVar3);
      LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x46,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x46,(ushort *)L"== CRASH == ASSERT CRASH");
      iVar6 = 0x46;
      goto LAB_7ff6ce71dbfd;
    }
    if (psVar4 == (short *)0x0) goto LAB_7ff6ce71db98;
    iVar6 = 4000 - *psVar4;
  }
  LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x36,
           (ushort *)L"[packet], not enough free size in packet, free size:%d, format:%s",
           CONCAT44(uVar7,iVar6) & 0xffffffff0000ffff,*(undefined8 *)(param_1 + 8));
  LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x37,(ushort *)L"== CRASH == ASSERT CRASH");
  Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x37,(ushort *)L"== CRASH == ASSERT CRASH");
  iVar6 = 0x37;
LAB_7ff6ce71dbfd:
  Assert_FailA("source\\PacketUtil.cpp",iVar6,"");
  return;
}



// ===== sub_1DC20  PacketUtil_EndRepeat  size=463 =====

void PacketUtil_EndRepeat(longlong *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  undefined8 in_stack_ffffffffffffffd8;
  undefined8 in_stack_ffffffffffffffe8;
  
  iVar1 = *(int *)((longlong)param_1 + 0x3c);
  lVar4 = (longlong)iVar1;
  if (iVar1 < 0) {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x59,
             (ushort *)L"[packet], invalid pop opertion , top:%d",
             CONCAT44((int)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20),iVar1));
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x5a,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x5a,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\PacketUtil.cpp",0x5a,"");
    return;
  }
  iVar2 = (int)param_1[0x14];
  if (iVar2 < 0) {
    iVar3 = *(int *)((longlong)param_1 + lVar4 * 4 + 0x30);
    if (*(char *)((longlong)iVar3 + param_1[1]) != 'C') {
      LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x5e,
               (ushort *)
               L"[packet], invalid pop repeat operation when format\'s start[top] is not \'C\', format:%s, top:%d, start[top]:%d"
               ,param_1[1],iVar1,CONCAT44((int)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20),iVar3)
              );
      LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x5f,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x5f,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailA("source\\PacketUtil.cpp",0x5f,"");
      return;
    }
    if (iVar2 < 0) goto LAB_7ff6ce71ddd8;
  }
  iVar3 = *(int *)((longlong)param_1 + lVar4 * 4 + 0x30);
  if (*(char *)((longlong)iVar3 + param_1[(longlong)iVar2 * 4 + 10]) != 'C') {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",99,
             (ushort *)
             L"[packet], invalid pop repeat operation when sub format\'s start[top] is not \'C\', format:%s, subformat:%s, top:%d, start[top]:%d"
             ,param_1[1],iVar1,param_1[(longlong)iVar2 * 4 + 10],iVar3);
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",100,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\PacketUtil.cpp",100,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\PacketUtil.cpp",100,"");
    return;
  }
LAB_7ff6ce71ddd8:
  param_1[lVar4 + 3] = 0;
  *(int *)((longlong)param_1 + 0x3c) = *(int *)((longlong)param_1 + 0x3c) + -1;
                    /* WARNING: Could not recover jumptable at 0x7ff6ce71ddeb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 0x38))();
  return;
}



// ===== sub_1DDF0  PacketUtil_CurrentFormat  size=148 =====

longlong PacketUtil_CurrentFormat(longlong param_1)

{
  longlong lVar1;
  
  if (*(int *)(param_1 + 0xa0) < 0) {
    return (longlong)*(int *)(param_1 + 0x14) + *(longlong *)(param_1 + 8);
  }
  if (*(longlong *)((longlong)*(int *)(param_1 + 0xa0) * 0x20 + 0x50 + param_1) == 0) {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x90,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x90,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\PacketUtil.cpp",0x90,"");
  }
  lVar1 = (longlong)*(int *)(param_1 + 0xa0) * 0x20;
  return (longlong)*(int *)(lVar1 + 0x58 + param_1) + *(longlong *)(lVar1 + 0x50 + param_1);
}



// ===== sub_1DE90  PacketUtil_AdjustCounts  size=129 =====

void PacketUtil_AdjustCounts(longlong param_1,longlong param_2,char param_3)

{
  longlong lVar1;
  longlong *plVar2;
  int iVar3;
  
  if ((-1 < *(int *)(param_1 + 0xa0)) && (iVar3 = 0, -1 < *(int *)(param_1 + 0xa0))) {
    plVar2 = (longlong *)(param_1 + 0x48);
    do {
      *(char *)plVar2[-1] = *(char *)plVar2[-1] + (param_3 - (char)*plVar2);
      lVar1 = Log_GetLevel(param_2);
      iVar3 = iVar3 + 1;
      *plVar2 = lVar1;
      plVar2 = plVar2 + 4;
    } while (iVar3 <= *(int *)(param_1 + 0xa0));
  }
  return;
}



// ===== sub_1DF20  PacketUtil_SkipRepeatBlockAt  size=318 =====

void PacketUtil_SkipRepeatBlockAt(longlong param_1)

{
  char cVar1;
  longlong lVar2;
  char *pcVar3;
  int iVar4;
  longlong lVar5;
  int iVar6;
  
  iVar4 = 1;
  if (*(int *)(param_1 + 0xa0) < 0) {
    lVar5 = *(longlong *)(param_1 + 8);
    iVar6 = *(int *)(param_1 + 0x14);
  }
  else {
    lVar2 = (longlong)*(int *)(param_1 + 0xa0) * 0x20;
    lVar5 = *(longlong *)(lVar2 + 0x50 + param_1);
    iVar6 = *(int *)(lVar2 + 0x58 + param_1);
  }
  if (*(char *)((longlong)iVar6 + -1 + lVar5) != 'C') {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0xd7,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0xd7,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\PacketUtil.cpp",0xd7,"");
  }
  pcVar3 = (char *)(iVar6 + lVar5);
  do {
    cVar1 = *pcVar3;
    if (cVar1 == '\0') {
      LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0xdb,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0xdb,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailA("source\\PacketUtil.cpp",0xdb,"");
      return;
    }
    if (cVar1 == 'C') {
      iVar4 = iVar4 + 1;
    }
    else if (cVar1 == ';') {
      iVar4 = iVar4 + -1;
    }
    iVar6 = iVar6 + 1;
    pcVar3 = pcVar3 + 1;
  } while (0 < iVar4);
  if (*(int *)(param_1 + 0xa0) < 0) {
    *(int *)(param_1 + 0x14) = iVar6;
  }
  else {
    *(int *)((longlong)*(int *)(param_1 + 0xa0) * 0x20 + 0x58 + param_1) = iVar6;
  }
  return;
}



// ===== sub_1E060  RepeatPacketDecomposer_BeginRepeat  size=395 =====

ulonglong RepeatPacketDecomposer_BeginRepeat(longlong param_1,undefined2 *param_2,uint param_3)

{
  char cVar1;
  
  *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + 1;
  if (param_3 < 2) {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x108,
             (ushort *)L"[packet], invalid buffer size, size:%d",param_3);
    return 0xffffffff;
  }
  cVar1 = *(char *)((longlong)*(int *)(param_1 + 0x14) + *(longlong *)(param_1 + 8));
  if (cVar1 != 'C') {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x10f,
             (ushort *)L"== CRASH == [packet], invalid format index, index:%d, char:%d",
             *(int *)(param_1 + 0x14),(int)cVar1);
    Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x10f,
                 (ushort *)L"== CRASH == [packet], invalid format index, index:%d, char:%d",
                 (longlong)*(int *)(param_1 + 0x14),
                 (int)*(char *)((longlong)*(int *)(param_1 + 0x14) + *(longlong *)(param_1 + 8)));
    return 0xffffffff;
  }
  if (2 < *(int *)(param_1 + 0x34)) {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x113,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x113,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\PacketUtil.cpp",0x113,"");
  }
  if (param_2 == (undefined2 *)0x0) {
    LogWrite(0,(ushort *)L"source\\PacketUtil.cpp",0x114,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\PacketUtil.cpp",0x114,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\PacketUtil.cpp",0x114,"");
  }
  *(undefined2 *)(param_1 + 0x20 + (longlong)*(int *)(param_1 + 0x34) * 2) = *param_2;
  *(undefined4 *)(param_1 + 0x28 + (longlong)*(int *)(param_1 + 0x34) * 4) =
       *(undefined4 *)(param_1 + 0x14);
  *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 2;
  return (ulonglong)*(ushort *)(param_1 + 0x20 + (longlong)*(int *)(param_1 + 0x34) * 2);
}


