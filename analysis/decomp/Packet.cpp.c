// #### module: Packet.cpp   (11 functions) ####

// ===== sub_1D1D0  Packet_Release  size=394 =====

void Packet_Release(longlong *param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  longlong *plVar5;
  int iVar6;
  DWORD DVar7;
  undefined8 *puVar8;
  int iVar9;
  longlong *plVar10;
  wchar_t *in_stack_ffffffffffffffd8;
  undefined4 uVar11;
  
  plVar5 = (longlong *)param_1[2];
  while (plVar5 != (longlong *)0x0) {
    param_1[2] = plVar5[0x1fa];
    if (*(int *)((longlong)plVar5 + 0xc) < 1) {
      uVar11 = 0x7ff6;
      plVar10 = plVar5;
      LogWrite(0,(ushort *)
                 L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
               ,0xa7,(ushort *)
                     L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
               ,plVar5,*(int *)((longlong)plVar5 + 0xc),
               CONCAT44((int)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20),(int)plVar5[1]),
               L"source\\Packet.cpp",0x23);
      in_stack_ffffffffffffffd8 = L"source\\Packet.cpp";
      Assert_FailW((ushort *)
                   L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                   ,0xa7,(ushort *)
                         L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                   ,plVar5,CONCAT44((int)((ulonglong)plVar10 >> 0x20),
                                    *(undefined4 *)((longlong)plVar5 + 0xc)),(int)plVar5[1],
                   L"source\\Packet.cpp",CONCAT44(uVar11,0x23));
    }
    else {
      LOCK();
      piVar1 = (int *)((longlong)plVar5 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      piVar1 = (int *)plVar5[2];
      iVar9 = iVar3 + -1;
      if (((piVar1 != (int *)0x0) && (*piVar1 == 0)) && (*(longlong *)(piVar1 + 4) != 0)) {
        LOCK();
        piVar2 = piVar1 + 1;
        iVar4 = *piVar2;
        *piVar2 = *piVar2 + 1;
        UNLOCK();
        iVar6 = iVar4 + 1;
        if ((0 < iVar6) && (iVar6 <= piVar1[2])) {
          puVar8 = (undefined8 *)((longlong)iVar4 * 0x20 + *(longlong *)(piVar1 + 4));
          *puVar8 = DAT_7ff6ce7b79c8;
          DVar7 = GetCurrentThreadId();
          puVar8[1] = L"source\\Packet.cpp";
          *(undefined4 *)(puVar8 + 2) = 0x23;
          *(short *)(puVar8 + 3) = (short)iVar9;
          *(undefined1 *)((longlong)puVar8 + 0x1a) = 2;
          *(DWORD *)((longlong)puVar8 + 0x14) = DVar7;
        }
      }
      if (iVar9 == 0) {
        (**(code **)(*plVar5 + 8))(plVar5,L"source\\Packet.cpp",iVar3 + 0x22);
      }
    }
    plVar5 = (longlong *)param_1[2];
  }
  param_1[3] = 0;
  param_1[2] = 0;
  param_1[1] = 0;
  if ((longlong *)*param_1 != (longlong *)0x0) {
    (**(code **)(*(longlong *)*param_1 + 0x10))();
  }
  return;
}



// ===== sub_1D360  Packet_BeginAppend  size=146 =====

longlong Packet_BeginAppend(longlong *param_1)

{
  longlong lVar1;
  char cVar2;
  undefined8 *puVar3;
  
  lVar1 = param_1[1];
  puVar3 = PacketBuffer_Acquire(*(uint **)(*(longlong *)ThreadLocalStoragePointer + 0x20));
  if (param_1[2] == 0) {
    param_1[2] = (longlong)puVar3;
  }
  else {
    *(undefined8 **)(param_1[3] + 0xfd0) = puVar3;
  }
  param_1[3] = (longlong)puVar3;
  param_1[1] = (longlong)(puVar3 + 4);
  *(undefined2 *)(puVar3 + 4) = 2;
  puVar3 = (undefined8 *)*param_1;
  if (puVar3 != (undefined8 *)0x0) {
    cVar2 = (**(code **)*puVar3)(puVar3,lVar1,param_1[1]);
    if (cVar2 == '\0') {
      return 0;
    }
  }
  return (longlong)*(short *)param_1[1] + param_1[1];
}



// ===== sub_1D400  Packet_AppendAndCompose  size=179 =====

longlong Packet_AppendAndCompose(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  longlong lVar2;
  
  if (param_2 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"source\\Packet.cpp",0x41,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Packet.cpp",0x41,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Packet.cpp",0x41,"");
  }
  if (param_1[1] == 0) {
    lVar2 = 0;
  }
  else {
    lVar2 = (longlong)*(short *)param_1[1] + param_1[1];
  }
  lVar1 = Packet_BeginAppend(param_1);
  if (lVar1 != 0) {
    (**(code **)(*param_2 + 0x20))(param_2,param_1,lVar2);
  }
  return lVar1;
}



// ===== sub_1D4C0  Packet_ComposeAtV  size=255 =====

ulonglong Packet_ComposeAtV(longlong param_1,longlong *param_2,int param_3,longlong param_4)

{
  short sVar1;
  short *psVar2;
  int iVar3;
  char *pcVar4;
  ulonglong uVar5;
  
  if ((param_2 == (longlong *)0x0) || (*(longlong *)(param_1 + 8) == 0)) {
    LogWrite(0,(ushort *)L"source\\Packet.cpp",0x8b,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Packet.cpp",0x8b,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Packet.cpp",0x8b,"");
  }
  if (param_3 < 0) {
    iVar3 = (int)param_2[2] - *(int *)((longlong)param_2 + 0x14);
  }
  else {
    iVar3 = param_3;
  }
  psVar2 = *(short **)(param_1 + 8);
  sVar1 = *psVar2;
  pcVar4 = (char *)(**(code **)(*param_2 + 0x28))(param_2);
  uVar5 = Packet_ComposeFields
                    ((float *)((longlong)psVar2 + (longlong)sVar1),4000 - (int)sVar1,pcVar4,
                     (longlong)iVar3,param_4);
  (**(code **)(*param_2 + 0x10))(param_2,param_3);
  Packet_Advance(param_1,(short)uVar5);
  return uVar5 & 0xffff;
}



// ===== sub_1D5C0  Packet_Advance  size=153 =====

void Packet_Advance(longlong param_1,short param_2)

{
  short *psVar1;
  
  psVar1 = *(short **)(param_1 + 8);
  if ((psVar1 == (short *)0x0) || ((int)(uint)(ushort)(4000 - *psVar1) < (int)param_2)) {
    LogWrite(0,(ushort *)L"source\\Packet.cpp",0xf6,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Packet.cpp",0xf6,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Packet.cpp",0xf6,"");
    **(short **)(param_1 + 8) = **(short **)(param_1 + 8) + param_2;
    return;
  }
  *psVar1 = *psVar1 + param_2;
  return;
}



// ===== sub_1D660  Packet_Decompose  size=157 =====

void Packet_Decompose(longlong param_1,char *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  if ((param_2 == (char *)0x0) || (*(longlong *)(param_1 + 8) == 0)) {
    LogWrite(0,(ushort *)L"source\\Packet.cpp",0x1a9,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Packet.cpp",0x1a9,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Packet.cpp",0x1a9,"");
  }
  Packet_DecomposeFields
            (*(short **)(param_1 + 8) + 1,(int)**(short **)(param_1 + 8) - 2,param_2,
             0xffffffffffffffff,(longlong)&local_res18);
  return;
}



// ===== sub_1D700  Packet_DecomposeAt  size=335 =====

ulonglong Packet_DecomposeAt(longlong param_1,longlong *param_2,int param_3,undefined8 param_4)

{
  uint uVar1;
  short *psVar2;
  char *pcVar3;
  ulonglong uVar4;
  int iVar5;
  wchar_t *msg;
  undefined8 local_res20;
  undefined8 in_stack_ffffffffffffffb8;
  
  local_res20 = param_4;
  if (param_2 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"source\\Packet.cpp",0x1b8,(ushort *)L"== CRASH == [packet], invalid pdr")
    ;
    msg = L"== CRASH == [packet], invalid pdr";
    iVar5 = 0x1b8;
  }
  else {
    if (*(short **)(param_1 + 8) != (short *)0x0) {
      iVar5 = (int)**(short **)(param_1 + 8);
      if (iVar5 + -2 <= (int)param_2[3]) {
        LogWrite(0,(ushort *)L"source\\Packet.cpp",0x1c5,
                 (ushort *)L"[packet], pdr->offset %d >= CurHeader->size %d - HEADER_SIZE %d",
                 CONCAT44((int)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20),(int)param_2[3]),iVar5
                 ,2);
        return 0;
      }
      iVar5 = param_3;
      if (param_3 < 0) {
        iVar5 = (int)param_2[2] - *(int *)((longlong)param_2 + 0x14);
      }
      psVar2 = *(short **)(param_1 + 8);
      uVar1 = *(uint *)(param_2 + 3);
      pcVar3 = (char *)(**(code **)(*param_2 + 0x28))(param_2);
      uVar4 = Packet_DecomposeFields
                        ((short *)((ulonglong)uVar1 + 2 + (longlong)psVar2),
                         ((int)*psVar2 - uVar1) - 2,pcVar3,(longlong)iVar5,(longlong)&local_res20);
      *(int *)((longlong)param_2 + 0x14) = *(int *)((longlong)param_2 + 0x14) + param_3;
      *(uint *)(param_2 + 3) = (int)param_2[3] + ((uint)uVar4 & 0xffff);
      return uVar4;
    }
    LogWrite(0,(ushort *)L"source\\Packet.cpp",0x1bd,
             (ushort *)L"== CRASH == [packet], invalid CurHeader");
    msg = L"== CRASH == [packet], invalid CurHeader";
    iVar5 = 0x1bd;
  }
  Assert_FailW((ushort *)L"source\\Packet.cpp",iVar5,(ushort *)msg);
  return 0;
}



// ===== sub_25690  Packet_BroadcastConsoleMessage  size=899 =====

void Packet_BroadcastConsoleMessage(longlong param_1,longlong param_2)

{
  short *psVar1;
  LPCRITICAL_SECTION lpCriticalSection;
  short sVar2;
  int iVar3;
  int iVar4;
  undefined8 *puVar5;
  longlong lVar6;
  longlong lVar7;
  longlong *plVar8;
  short *psVar9;
  undefined8 *local_res8;
  undefined8 uVar10;
  LPCRITICAL_SECTION p_Var11;
  undefined4 uVar12;
  longlong local_50;
  short *local_48;
  undefined8 *local_40;
  undefined8 *local_38;
  
  uVar10 = 0xfffffffffffffffe;
  if (0 < *(int *)(param_1 + 0xb8)) {
    while (param_2 != 0) {
      if (*(char *)(param_2 + 0x8c) == '\0') {
        local_48 = (short *)0x0;
        local_50 = 0;
        local_40 = (undefined8 *)0x0;
        local_38 = (undefined8 *)0x0;
        puVar5 = PacketBuffer_Acquire(*(uint **)(*(longlong *)ThreadLocalStoragePointer + 0x20));
        psVar1 = (short *)(puVar5 + 4);
        psVar1[0] = 2;
        psVar1[1] = 0;
        local_48 = psVar1;
        local_40 = puVar5;
        local_38 = puVar5;
        Session_FormatWide((wchar_t *)((longlong)puVar5 + 0x24),
                           (ulonglong)((ushort)(4000U - *psVar1) >> 1),L"%c> ",
                           (ulonglong)(ushort)L"EDTNRA12345"[*(int *)(param_2 + 0x78)]);
        lVar6 = -1;
        psVar9 = (short *)((longlong)puVar5 +
                          (longlong)*(short *)((longlong)puVar5 + 0x22) * 2 + 0x24);
        do {
          if (lVar6 == 0) break;
          lVar6 = lVar6 + -1;
          sVar2 = *psVar9;
          psVar9 = psVar9 + 1;
        } while (sVar2 != 0);
        *(short *)((longlong)puVar5 + 0x22) =
             *(short *)((longlong)puVar5 + 0x22) + (~(ushort)lVar6 - 1);
        wcsncpy((wchar_t *)
                ((longlong)puVar5 + (longlong)*(short *)((longlong)puVar5 + 0x22) * 2 + 0x24),
                (wchar_t *)(param_2 + 0x8e),
                (ulonglong)((ushort)(4000U - *psVar1) >> 1) -
                (longlong)*(short *)((longlong)puVar5 + 0x22));
        lVar6 = -1;
        psVar9 = (short *)((longlong)puVar5 +
                          (longlong)*(short *)((longlong)puVar5 + 0x22) * 2 + 0x24);
        do {
          if (lVar6 == 0) break;
          lVar6 = lVar6 + -1;
          sVar2 = *psVar9;
          psVar9 = psVar9 + 1;
        } while (sVar2 != 0);
        *(ushort *)((longlong)puVar5 + 0x22) =
             *(short *)((longlong)puVar5 + 0x22) + (~(ushort)lVar6 - 1);
        lVar6 = -1;
        psVar9 = (short *)((longlong)puVar5 + 0x24);
        do {
          if (lVar6 == 0) break;
          lVar6 = lVar6 + -1;
          sVar2 = *psVar9;
          psVar9 = psVar9 + 1;
        } while (sVar2 != 0);
        sVar2 = (~(ushort)lVar6 - 1) * 2;
        if ((int)(uint)(ushort)(4000 - *psVar1) < (int)sVar2) {
          LogWrite(0,(ushort *)L"source\\Packet.cpp",0xf6,(ushort *)L"== CRASH == ASSERT CRASH",
                   uVar10);
          Assert_FailW((ushort *)L"source\\Packet.cpp",0xf6,(ushort *)L"== CRASH == ASSERT CRASH");
          Assert_FailA("source\\Packet.cpp",0xf6,"");
        }
        *psVar1 = *psVar1 + sVar2;
        lpCriticalSection = (LPCRITICAL_SECTION)(param_1 + 0xc0);
        iVar3 = (int)param_1;
        p_Var11 = lpCriticalSection;
        if (lpCriticalSection == (LPCRITICAL_SECTION)0x0) {
          LogWrite(0,(ushort *)
                     L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                   ,iVar3 + 0x131,(ushort *)L"== CRASH == ASSERT CRASH",uVar10,0,0);
          Assert_FailW((ushort *)
                       L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                       ,iVar3 + 0x131,(ushort *)L"== CRASH == ASSERT CRASH");
          Assert_FailA("e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                       ,iVar3 + 0x131,"");
        }
        EnterCriticalSection(lpCriticalSection);
        uVar12 = 1;
        plVar8 = (longlong *)(param_1 + 0xe8);
        lVar6 = 0x10;
        do {
          lVar7 = lVar6;
          lVar6 = *plVar8;
          if (lVar6 != 0) {
            Packet_EncryptChain((longlong)puVar5,*(longlong **)(lVar6 + 0x108),
                                *(longlong **)(lVar6 + 0x120));
            local_res8 = puVar5;
            EnterCriticalSection((LPCRITICAL_SECTION)(lVar6 + 0x18));
            Session_Enqueue(lVar6,(longlong *)&local_res8);
            LeaveCriticalSection((LPCRITICAL_SECTION)(lVar6 + 0x18));
          }
          plVar8 = plVar8 + 1;
          lVar6 = lVar7 + -1;
        } while (lVar6 != 0);
        if (lpCriticalSection == (LPCRITICAL_SECTION)0x0) {
          iVar4 = (int)lVar7;
          LogWrite(0,(ushort *)
                     L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                   ,iVar4 + 0x79,(ushort *)L"== CRASH == ASSERT CRASH",uVar10,p_Var11,uVar12);
          Assert_FailW((ushort *)
                       L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                       ,iVar4 + 0x79,(ushort *)L"== CRASH == ASSERT CRASH");
          Assert_FailA("e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                       ,iVar4 + 0x79,"");
        }
        LeaveCriticalSection(lpCriticalSection);
        if (lpCriticalSection == (LPCRITICAL_SECTION)0x0) {
          LogWrite(0,(ushort *)
                     L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                   ,iVar3 + 0x13a,(ushort *)L"== CRASH == ASSERT CRASH",uVar10,p_Var11,uVar12);
          Assert_FailW((ushort *)
                       L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                       ,iVar3 + 0x13a,(ushort *)L"== CRASH == ASSERT CRASH");
          Assert_FailA("e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                       ,iVar3 + 0x13a,"");
        }
        Packet_Release(&local_50);
      }
      if (*(int *)(param_1 + 8) < 0) {
        param_2 = 0;
      }
      else {
        param_2 = *(longlong *)(param_2 + 0x20 + (longlong)*(int *)(param_1 + 8) * 8);
      }
    }
  }
  return;
}



// ===== sub_28DE0  Session_ctor  size=255 =====

undefined8 * Session_ctor(undefined8 *param_1)

{
  *(undefined4 *)((longlong)param_1 + 0xc) = 1;
  *(undefined4 *)(param_1 + 1) = 10;
  *param_1 = &PTR_Session_DtorThunk_7ff6ce792da0;
  param_1[2] = 0;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 3));
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x12] = &PTR_LAB_7ff6ce794a30;
  *(undefined4 *)(param_1 + 1) = 0x70a;
  param_1[0xd] = 0;
  param_1[0x1c] = 0;
  param_1[9] = 0;
  param_1[0x17] = 0;
  param_1[0x18] = 0;
  param_1[0x19] = 0;
  param_1[10] = 0;
  param_1[0xe] = 0;
  param_1[0x1d] = 0;
  *(undefined4 *)(param_1 + 0xf) = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  *(undefined4 *)(param_1 + 0x20) = 0;
  param_1[0x21] = 0;
  param_1[0x22] = 0;
  param_1[0x23] = 0;
  param_1[0x24] = 0;
  param_1[0x1e] = 0;
  param_1[0xc] = 0;
  param_1[0x1f] = 0;
  *(undefined2 *)(param_1 + 0xb) = 0;
  *(undefined1 *)((longlong)param_1 + 0x5a) = 0;
  *(undefined1 *)(param_1 + 0x1a) = 0;
  LOCK();
  *(int *)((longlong)param_1 + 0xc) = *(int *)((longlong)param_1 + 0xc) + -1;
  UNLOCK();
  return param_1;
}



// ===== sub_28EE0  Session_DtorThunk  size=23 =====

undefined8 *
Session_DtorThunk(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  Session_ReleaseResources(param_1,param_2,param_3,param_4);
  return param_1;
}



// ===== sub_2A370  Session_ProcessRecv  size=528 =====

ulonglong Session_ProcessRecv(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  char cVar3;
  int iVar4;
  wchar_t *pwVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  uint uVar8;
  uint uVar9;
  longlong local_res8;
  longlong local_30;
  longlong local_28;
  undefined8 local_20;
  undefined8 local_18;
  
  uVar7 = 0;
  uVar8 = 0;
  local_28 = 0;
  local_30 = 0;
  local_20 = 0;
  local_18 = 0;
  uVar9 = *(uint *)(*(longlong *)(param_1 + 0xe0) + 0x48);
  if (*(uint *)(param_1 + 0x78) <= uVar9) {
    do {
      uVar8 = (uint)uVar7;
      iVar4 = (**(code **)(**(longlong **)(param_1 + 0xe8) + 0x28))
                        (*(longlong **)(param_1 + 0xe8),param_1,
                         uVar7 + 0x4c + *(longlong *)(param_1 + 0xe0),uVar9,
                         0xfa8 - *(int *)(*(longlong *)(param_1 + 0xe0) + 0x48),&local_res8);
      lVar2 = local_res8;
      if (iVar4 < 0) goto LAB_7ff6ce72a55e;
      if (iVar4 == 0) break;
      if (local_res8 == 0) {
        LogWrite(0,(ushort *)L"source\\Packet.cpp",0x235,(ushort *)L"== CRASH == ASSERT CRASH");
        Assert_FailW((ushort *)L"source\\Packet.cpp",0x235,(ushort *)L"== CRASH == ASSERT CRASH");
        Assert_FailA("source\\Packet.cpp",0x235,"");
      }
      Packet_Release(&local_30);
      local_28 = lVar2;
      plVar1 = *(longlong **)(*(longlong *)(param_1 + 0xb8) + 0x70);
      cVar3 = (**(code **)(*plVar1 + 0x30))(plVar1,param_1,&local_30);
      if (cVar3 == '\0') {
        pwVar5 = L"false";
        if (*(char *)(*(longlong *)(param_1 + 0xb8) + 0x11) != '\0') {
          pwVar5 = L"true";
        }
        LogWrite(0,(ushort *)L"source\\Session.cpp",0x3c4,
                 (ushort *)L"[session], packet handler failed, id:%I64x, this:%p, port-running:%s",
                 *(undefined8 *)(param_1 + 0x68),param_1,pwVar5);
        goto LAB_7ff6ce72a55e;
      }
      uVar8 = uVar8 + iVar4;
      uVar7 = (ulonglong)uVar8;
      uVar9 = *(int *)(*(longlong *)(param_1 + 0xe0) + 0x48) - uVar8;
    } while (*(uint *)(param_1 + 0x78) <= uVar9);
  }
  lVar2 = *(longlong *)(param_1 + 0xe0);
  uVar9 = *(uint *)(lVar2 + 0x48);
  if (uVar9 < uVar8) {
    LogWrite(0,(ushort *)L"source\\Session.cpp",0x3d2,
             (ushort *)L"[session], clear recv buffer error, id:%I64x, this:%p",
             *(undefined8 *)(param_1 + 0x68),param_1);
LAB_7ff6ce72a55e:
    uVar7 = Packet_Release(&local_30);
    uVar7 = uVar7 & 0xffffffffffffff00;
  }
  else {
    if (uVar8 < uVar9) {
      memmove((void *)(lVar2 + 0x4c),(void *)((ulonglong)uVar8 + 0x4c + lVar2),
              (ulonglong)(uVar9 - uVar8));
    }
    *(int *)(lVar2 + 0x48) = *(int *)(lVar2 + 0x48) - uVar8;
    uVar6 = Packet_Release(&local_30);
    uVar7 = CONCAT71((int7)((ulonglong)uVar6 >> 8),1);
  }
  return uVar7;
}


