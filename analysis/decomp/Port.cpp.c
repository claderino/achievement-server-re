// #### module: Port.cpp   (19 functions) ####

// ===== sub_2E420  SessionPool_dtor  size=237 =====

void SessionPool_dtor(undefined8 *param_1)

{
  undefined8 *puVar1;
  
  *param_1 = &PTR_SessionSendBuffer_dtor_7ff6ce794268;
  if (*(char *)((longlong)param_1 + 0x1c) != '\0') {
    LogWrite(0,(ushort *)L"source\\Port.cpp",0x2b,
             (ushort *)L"== CRASH == [port], not cleared, id: %d",*(undefined4 *)(param_1 + 3));
    Assert_FailW((ushort *)L"source\\Port.cpp",0x2b,
                 (ushort *)L"== CRASH == [port], not cleared, id: %d",
                 (ulonglong)*(uint *)(param_1 + 3));
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
    *(undefined1 *)((longlong)param_1 + 0x1c) = 0;
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
  }
  puVar1 = param_1 + 0x14;
  SessionPool_deque_clear((longlong)puVar1);
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*puVar1,
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
             ,0x40);
  *puVar1 = 0;
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0xf));
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
  *param_1 = &PTR_RefCntObject_dtor_7ff6ce794248;
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_2E510  SessionPool_Initialize  size=294 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong SessionPool_Initialize(longlong param_1,int param_2,int param_3)

{
  uint uVar1;
  ulonglong extraout_RAX;
  LPVOID pvVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  
  if (*(char *)(param_1 + 0x1c) != '\0') {
    LogWrite(0,(ushort *)L"source\\Port.cpp",0x36,
             (ushort *)L"== CRASH == [port], session pool is already initialized, id: %d",
             *(undefined4 *)(param_1 + 0x18));
    Assert_FailW((ushort *)L"source\\Port.cpp",0x36,
                 (ushort *)L"== CRASH == [port], session pool is already initialized, id: %d",
                 (ulonglong)*(uint *)(param_1 + 0x18));
    return extraout_RAX & 0xffffffffffffff00;
  }
  *(undefined1 *)(param_1 + 0x1d) = 0;
  uVar1 = (param_2 * param_3) / 100;
  uVar4 = (ulonglong)(uint)-(param_2 * param_3 >> 0x1f);
  if (0 < (int)uVar1) {
    uVar5 = (ulonglong)uVar1;
    do {
      EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x78));
      if (*(ulonglong *)(param_1 + 0x70) <= *(ulonglong *)(param_1 + 0x68)) {
        pvVar2 = VirtualAlloc((LPVOID)0x0,*(SIZE_T *)(param_1 + 0x60),0x3000,4);
        *(LPVOID *)(param_1 + 0x68) = pvVar2;
        *(longlong *)(param_1 + 0x70) = (longlong)pvVar2 + *(longlong *)(param_1 + 0x60);
      }
      puVar3 = *(undefined8 **)(param_1 + 0x68);
      *(longlong *)(param_1 + 0x68) = (longlong)puVar3 + *(longlong *)(param_1 + 0x58);
      LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x78));
      if (puVar3 == (undefined8 *)0x0) {
        puVar3 = (undefined8 *)0x0;
      }
      else {
        puVar3 = Session_ctor(puVar3);
      }
      uVar4 = SessionPool_Free(param_1,puVar3);
      LOCK();
      _DAT_7ff6ce7b7680 = _DAT_7ff6ce7b7680 + 1;
      UNLOCK();
      uVar5 = uVar5 - 1;
    } while (uVar5 != 0);
  }
  *(undefined1 *)(param_1 + 0x1c) = 1;
  return CONCAT71((int7)(uVar4 >> 8),1);
}



// ===== sub_2E640  SessionPool_Alloc  size=514 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * SessionPool_Alloc(longlong param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  DWORD local_res8 [2];
  undefined8 local_38 [4];
  
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
  if (*(char *)(param_1 + 0x1c) == '\0') {
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
    LogWrite(0,(ushort *)L"source\\Port.cpp",0x59,(ushort *)L"[port], cannot make session, id: %d",
             *(undefined4 *)(param_1 + 0x18));
    return (undefined8 *)0x0;
  }
  if (*(char *)(param_1 + 0x1d) == '\0') {
    puVar3 = *(undefined8 **)(param_1 + 0x20);
    if (puVar3 != (undefined8 *)0x0) {
      lVar2 = puVar3[0xc];
      *(longlong *)(param_1 + 0x20) = lVar2;
      if (lVar2 == 0) {
        *(undefined8 *)(param_1 + 0x28) = 0;
      }
      goto LAB_7ff6ce72e7bf;
    }
  }
  else if (*(longlong *)(param_1 + 0xc0) != 0) {
    plVar1 = SessionPool_deque_iterator((undefined8 *)(param_1 + 0xa0),local_38);
    if ((longlong *)*plVar1 == (longlong *)0x0) {
      lVar2 = 0;
    }
    else {
      lVar2 = *(longlong *)*plVar1;
    }
    uVar4 = (ulonglong)plVar1[2] >> 1;
    if (*(ulonglong *)(lVar2 + 0x10) <= uVar4) {
      uVar4 = uVar4 - *(ulonglong *)(lVar2 + 0x10);
    }
    puVar3 = *(undefined8 **)
              (*(longlong *)(*(longlong *)(lVar2 + 8) + uVar4 * 8) +
              (ulonglong)((uint)plVar1[2] & 1) * 8);
    if (*(longlong *)(param_1 + 0xc0) != 0) {
      *(longlong *)(param_1 + 0xb8) = *(longlong *)(param_1 + 0xb8) + 1;
      uVar4 = *(ulonglong *)(param_1 + 0xb8);
      lVar2 = *(longlong *)(param_1 + 0xc0) + -1;
      if ((ulonglong)(*(longlong *)(param_1 + 0xb0) * 2) <= uVar4) {
        uVar4 = 0;
      }
      *(longlong *)(param_1 + 0xc0) = lVar2;
      *(ulonglong *)(param_1 + 0xb8) = uVar4;
      if (lVar2 == 0) {
        *(undefined8 *)(param_1 + 0xb8) = 0;
      }
    }
    local_res8[0] = 0;
    VirtualProtect(puVar3,*(SIZE_T *)(param_1 + 0x58),4,local_res8);
    goto LAB_7ff6ce72e7bf;
  }
  puVar3 = (undefined8 *)PagePoolManager_Alloc((longlong *)(param_1 + 0x58));
  if (puVar3 == (undefined8 *)0x0) {
    puVar3 = (undefined8 *)0x0;
  }
  else {
    puVar3 = Session_ctor(puVar3);
  }
  LOCK();
  _DAT_7ff6ce7b7680 = _DAT_7ff6ce7b7680 + 1;
  UNLOCK();
LAB_7ff6ce72e7bf:
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
  if (puVar3 == (undefined8 *)0x0) {
    LogWrite(0,(ushort *)L"source\\Port.cpp",0x85,(ushort *)L"[port], cannot make session, id: %d",
             *(undefined4 *)(param_1 + 0x18));
    return (undefined8 *)0x0;
  }
  LOCK();
  _DAT_7ff6ce7b76c0 = _DAT_7ff6ce7b76c0 + 1;
  UNLOCK();
  Session_ctor(puVar3,*(undefined4 *)(param_1 + 0x18),param_2);
  RefCnt_AddRef(param_1,L"source\\Port.cpp",0x8c);
  return puVar3;
}



// ===== sub_2E850  Port_RemoveSession  size=153 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void Port_RemoveSession(longlong *param_1,undefined8 *param_2)

{
  if (param_2 == (undefined8 *)0x0) {
    LogWrite(0,(ushort *)L"source\\Port.cpp",0x95,
             (ushort *)L"== CRASH == [port], invalid session in removing, id: %d",(int)param_1[3]);
    Assert_FailW((ushort *)L"source\\Port.cpp",0x95,
                 (ushort *)L"== CRASH == [port], invalid session in removing, id: %d",
                 (ulonglong)*(uint *)(param_1 + 3));
    return;
  }
  LOCK();
  _DAT_7ff6ce7b76c0 = _DAT_7ff6ce7b76c0 + -1;
  UNLOCK();
  (**(code **)*param_2)(param_2,0);
  SessionPool_Free((longlong)param_1,param_2);
  RefCnt_Release(param_1,L"source\\Port.cpp",0x9c);
  return;
}



// ===== sub_2E8F0  SessionPool_Free  size=146 =====

void SessionPool_Free(longlong param_1,LPVOID param_2)

{
  DWORD local_res8 [2];
  LPVOID local_res10;
  
  local_res10 = param_2;
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
  if (*(char *)(param_1 + 0x1d) == '\0') {
    if (*(longlong *)(param_1 + 0x28) == 0) {
      *(LPVOID *)(param_1 + 0x20) = param_2;
      *(LPVOID *)(param_1 + 0x28) = param_2;
    }
    else {
      *(LPVOID *)(*(longlong *)(param_1 + 0x28) + 0x60) = param_2;
      *(LPVOID *)(param_1 + 0x28) = param_2;
    }
  }
  else {
    local_res8[0] = 0;
    VirtualProtect(param_2,*(SIZE_T *)(param_1 + 0x58),2,local_res8);
    SessionPool_deque_push_back(param_1 + 0xa0,&local_res10);
  }
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72e97b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
  return;
}



// ===== sub_2E990  Port_Initialize  size=508 =====

undefined8
Port_Initialize(undefined4 *param_1,undefined4 param_2,u_short param_3,undefined4 param_4,
               HANDLE param_5,longlong param_6,longlong *param_7)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  ulonglong uVar4;
  longlong *plVar5;
  
  if ((*(longlong *)(param_1 + 0x18) != 0) || (param_6 == 0)) {
    LogWrite(0,(ushort *)L"source\\Port.cpp",0xd8,(ushort *)L"== CRASH == ASSERT CRASH",
             0xfffffffffffffffe);
    Assert_FailW((ushort *)L"source\\Port.cpp",0xd8,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Port.cpp",0xd8,"");
  }
  *param_1 = param_2;
  *(u_short *)(param_1 + 1) = param_3;
  *(undefined1 *)((longlong)param_1 + 0x12) = 1;
  param_1[6] = param_4;
  *(longlong *)(param_1 + 0x1c) = param_6;
  uVar1 = (**(code **)(*param_7 + 8))(param_7,0);
  *(undefined8 *)(param_1 + 0x1e) = uVar1;
  param_1[5] = 1;
  puVar2 = (undefined8 *)
           (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                     (&PTR_PTR_7ff6ce7b06d8,0xd0,L"source\\Port.cpp");
  plVar5 = (longlong *)0x0;
  if (puVar2 == (undefined8 *)0x0) {
    plVar3 = plVar5;
  }
  else {
    plVar3 = SessionSendBuffer_ctor(puVar2,*param_1);
  }
  *(longlong **)(param_1 + 0x16) = plVar3;
  SessionPool_Initialize((longlong)plVar3,param_1[6],100);
  param_1[7] = 1;
  uVar1 = (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x20))
                    (&PTR_PTR_7ff6ce7b06d8,(ulonglong)(uint)param_1[6] << 3,L"source\\Port.cpp",0xf8
                    );
  *(undefined8 *)(param_1 + 0x14) = uVar1;
  *(HANDLE *)(param_1 + 2) = param_5;
  if (param_3 != 0) {
    plVar3 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x6428,L"source\\Port.cpp",0xff);
    if (plVar3 != (longlong *)0x0) {
      *(undefined4 *)((longlong)plVar3 + 0xc) = 1;
      plVar3[2] = 0;
      *plVar3 = (longlong)&PTR_Listener_dtor_7ff6ce7951f0;
      *(undefined4 *)(plVar3 + 1) = 0x30a;
      plVar3[3] = 0;
      plVar3[4] = -1;
      memset(plVar3 + 5,0,0x6400);
      plVar5 = plVar3;
    }
    *(longlong **)(param_1 + 0x18) = plVar5;
    uVar1 = Listener_Initialize(plVar5,(longlong)param_1,param_5,param_3);
    if ((char)uVar1 == '\0') {
      Port_Clear(param_1);
      uVar4 = Port_ReleaseSessionPool((longlong)param_1);
      return uVar4 & 0xffffffffffffff00;
    }
  }
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}



// ===== sub_2EB90  Port_Clear  size=330 =====

void Port_Clear(undefined4 *param_1)

{
  SOCKET s;
  longlong *plVar1;
  longlong lVar2;
  uint uVar3;
  
  plVar1 = *(longlong **)(param_1 + 0x18);
  *(undefined1 *)(param_1 + 4) = 0;
  if (plVar1 != (longlong *)0x0) {
    LOCK();
    s = plVar1[4];
    plVar1[4] = 0xffffffffffffffff;
    UNLOCK();
    if (s != 0xffffffffffffffff) {
      closesocket(s);
      plVar1[3] = 0;
      RefCnt_Release(plVar1,L"source\\Listener.cpp",0x71);
    }
    RefCnt_Release(*(longlong **)(param_1 + 0x18),L"source\\Port.cpp",0x118);
    *(undefined8 *)(param_1 + 0x18) = 0;
  }
  if (*(longlong *)(param_1 + 0x14) != 0) {
    uVar3 = 0;
    if (param_1[6] != 0) {
      lVar2 = 0;
      do {
        if (*(longlong *)(*(longlong *)(param_1 + 0x14) + lVar2) != 0) {
          Port_RemoveBySession(param_1,*(longlong **)(*(longlong *)(param_1 + 0x14) + lVar2));
        }
        uVar3 = uVar3 + 1;
        lVar2 = lVar2 + 8;
      } while (uVar3 < (uint)param_1[6]);
    }
    (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
              (&PTR_PTR_7ff6ce7b06d8,*(undefined8 *)(param_1 + 0x14),L"source\\Port.cpp",0x127);
    *(undefined8 *)(param_1 + 0x14) = 0;
  }
  plVar1 = *(longlong **)(param_1 + 0x1e);
  *(undefined8 *)(param_1 + 0x1c) = 0;
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x10))(plVar1,0);
    *(undefined8 *)(param_1 + 0x1e) = 0;
  }
  lVar2 = *(longlong *)(param_1 + 0x16);
  *param_1 = 0;
  *(undefined8 *)(param_1 + 2) = 0;
  *(undefined2 *)(param_1 + 1) = 0;
  *(undefined2 *)(param_1 + 4) = 0;
  *(undefined1 *)((longlong)param_1 + 0x12) = 0;
  *(undefined8 *)(param_1 + 5) = 0;
  *(undefined8 *)(param_1 + 7) = 0;
  if (lVar2 != 0) {
    EnterCriticalSection((LPCRITICAL_SECTION)(lVar2 + 0x30));
    *(undefined1 *)(lVar2 + 0x1c) = 0;
    LeaveCriticalSection((LPCRITICAL_SECTION)(lVar2 + 0x30));
    RefCnt_Release(*(longlong **)(param_1 + 0x16),L"source\\Port.cpp",0x13f);
    *(undefined8 *)(param_1 + 0x16) = 0;
  }
  return;
}



// ===== sub_2ECE0  Port_CreateSession  size=198 =====

longlong *
Port_CreateSession(undefined4 *param_1,undefined8 *param_2,in_addr param_3,short param_4,
                  undefined4 param_5)

{
  longlong *plVar1;
  undefined8 uVar2;
  ulonglong local_18 [2];
  
  local_18[0] = 0;
  plVar1 = Port_AllocSlot(param_1,(longlong *)local_18);
  if (plVar1 != (longlong *)0x0) {
    RefCnt_AddRef((longlong)plVar1,L"source\\Port.cpp",0x183);
    uVar2 = Session_OnAccept((ULONG_PTR)plVar1,param_1,local_18[0],param_2,param_3,param_4,param_5);
    if ((char)uVar2 != '\0') {
      return plVar1;
    }
    RefCnt_Release(plVar1,L"source\\Port.cpp",0x186);
    Port_RemoveBySession(param_1,plVar1);
  }
  return (longlong *)0x0;
}



// ===== sub_2EDB0  Port_RemoveBySession  size=360 =====

bool Port_RemoveBySession(undefined4 *param_1,longlong *param_2)

{
  uint uVar1;
  longlong *plVar2;
  
  if (param_2 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"source\\Port.cpp",0x1c2,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Port.cpp",0x1c2,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Port.cpp",0x1c2,"");
  }
  uVar1 = *(uint *)(param_2 + 0xd);
  if ((uint)param_1[6] <= uVar1) {
    LogWrite(0,(ushort *)L"source\\Port.cpp",0x1c5,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Port.cpp",0x1c5,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Port.cpp",0x1c5,"");
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 10));
  plVar2 = *(longlong **)(*(longlong *)(param_1 + 0x14) + (ulonglong)uVar1 * 8);
  if (plVar2 == param_2) {
    *(undefined8 *)(*(longlong *)(param_1 + 0x14) + (ulonglong)uVar1 * 8) = 0;
    param_1[8] = param_1[8] + -1;
    RefCnt_Release(plVar2,L"source\\Port.cpp",0x1ce);
  }
  else {
    plVar2 = (longlong *)0x0;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 10));
  if (plVar2 != (longlong *)0x0) {
    LogWrite(1,(ushort *)L"source\\Port.cpp",0x1dc,
             (ushort *)L"[session], removed, port-id:%u, session-id:%I64x, session:%p",*param_1,
             CONCAT44(*param_1,uVar1),param_2);
  }
  return plVar2 != (longlong *)0x0;
}



// ===== sub_2EF20  Port_AllocSlot  size=355 =====

longlong * Port_AllocSlot(undefined4 *param_1,longlong *param_2)

{
  uint uVar1;
  uint uVar2;
  longlong *plVar3;
  int iVar4;
  
  if ((uint)param_1[6] <= (uint)param_1[8]) {
    LogWrite(0,(ushort *)L"source\\Port.cpp",0x25d,(ushort *)L"Session List if full, %d",param_1[6])
    ;
    return (longlong *)0x0;
  }
  iVar4 = 0;
  plVar3 = SessionPool_Alloc(*(longlong *)(param_1 + 0x16),*(longlong **)(param_1 + 0x1e));
  if (plVar3 != (longlong *)0x0) {
    *param_2 = 0;
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 10));
    uVar1 = param_1[6];
    if (0 < (int)uVar1) {
      do {
        uVar2 = param_1[7];
        if ((uVar2 != 0) &&
           (*(longlong *)(*(longlong *)(param_1 + 0x14) + (ulonglong)uVar2 * 8) == 0)) {
          *(longlong **)(*(longlong *)(param_1 + 0x14) + (ulonglong)(uint)param_1[7] * 8) = plVar3;
          iVar4 = param_1[7];
          param_1[8] = param_1[8] + 1;
          *param_2 = CONCAT44(*param_1,iVar4);
          param_1[7] = (iVar4 + 1U) % (uint)param_1[6];
          break;
        }
        iVar4 = iVar4 + 1;
        param_1[7] = (uVar2 + 1) % uVar1;
      } while (iVar4 < (int)uVar1);
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 10));
    if (*param_2 != 0) {
      LogWrite(1,(ushort *)L"source\\Port.cpp",0x288,
               (ushort *)L"[session], created, port-id:%u, session-id:%I64x, session:%p",*param_1,
               *param_2,plVar3);
      return plVar3;
    }
    RefCnt_Release(plVar3,L"source\\Port.cpp",0x282);
    LogWrite(0,(ushort *)L"source\\Port.cpp",0x283,
             (ushort *)L"[port], Cannot find empty slot in session list, id: %d",*param_1);
  }
  return (longlong *)0x0;
}



// ===== sub_2F090  Port_ReleaseSessionPool  size=97 =====

void Port_ReleaseSessionPool(longlong param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x58);
  if (lVar1 != 0) {
    EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
    *(undefined1 *)(lVar1 + 0x1c) = 0;
    LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
    RefCnt_Release(*(longlong **)(param_1 + 0x58),L"source\\Port.cpp",0x293);
    *(undefined8 *)(param_1 + 0x58) = 0;
  }
  return;
}



// ===== sub_2F100  SessionPool_deque_dtor  size=70 =====

void SessionPool_deque_dtor(undefined8 *param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0xfffffffffffffffe;
  SessionPool_deque_clear((longlong)param_1);
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*param_1,
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
             ,0x40,uVar1);
  *param_1 = 0;
  return;
}



// ===== sub_2F150  SessionPool_deque_push_back  size=188 =====

void SessionPool_deque_push_back(longlong param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  
  if (((*(char *)(param_1 + 0x18) + (char)*(longlong *)(param_1 + 0x20) & 1U) == 0) &&
     (*(ulonglong *)(param_1 + 0x10) <= *(longlong *)(param_1 + 0x20) + 2U >> 1)) {
    SessionPool_deque_grow(param_1);
  }
  uVar3 = *(longlong *)(param_1 + 0x18) + *(longlong *)(param_1 + 0x20);
  uVar4 = uVar3 >> 1;
  if (*(ulonglong *)(param_1 + 0x10) <= uVar4) {
    uVar4 = uVar4 - *(ulonglong *)(param_1 + 0x10);
  }
  if (*(longlong *)(*(longlong *)(param_1 + 8) + uVar4 * 8) == 0) {
    uVar2 = (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                      (DAT_7ff6ce7b7428,0x10,
                       L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
                      );
    *(undefined8 *)(*(longlong *)(param_1 + 8) + uVar4 * 8) = uVar2;
  }
  puVar1 = (undefined8 *)
           (*(longlong *)(*(longlong *)(param_1 + 8) + uVar4 * 8) + (ulonglong)((uint)uVar3 & 1) * 8
           );
  if (puVar1 != (undefined8 *)0x0) {
    *puVar1 = *param_2;
  }
  *(longlong *)(param_1 + 0x20) = *(longlong *)(param_1 + 0x20) + 1;
  return;
}



// ===== sub_2F210  SessionPool_deque_iterator  size=26 =====

undefined8 * SessionPool_deque_iterator(undefined8 *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  uVar1 = *param_1;
  uVar2 = param_1[3];
  param_2[1] = 0;
  *param_2 = uVar1;
  param_2[2] = uVar2;
  return param_2;
}



// ===== sub_2F230  SessionPool_deque_grow  size=319 =====

void SessionPool_deque_grow(longlong param_1)

{
  ulonglong uVar1;
  code *pcVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  
  uVar1 = *(ulonglong *)(param_1 + 0x10);
  uVar7 = 1;
  if (uVar1 == 0xfffffffffffffff) {
    std::_Xlength_error("deque<T> too long");
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
  uVar3 = uVar1 >> 1;
  if (uVar3 < 8) {
    uVar3 = 8;
  }
  else if (uVar3 < 2) goto LAB_7ff6ce72f295;
  if (uVar1 <= 0xfffffffffffffff - uVar3) {
    uVar7 = uVar3;
  }
LAB_7ff6ce72f295:
  uVar3 = *(ulonglong *)(param_1 + 0x18) >> 1;
  puVar4 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,(uVar1 + uVar7) * 8,
                      L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
                      ,0x3c);
  puVar5 = Vector_CopyRangeQword
                     ((undefined8 *)(*(longlong *)(param_1 + 8) + uVar3 * 8),
                      (undefined8 *)(*(longlong *)(param_1 + 8) + *(longlong *)(param_1 + 0x10) * 8)
                      ,puVar4 + uVar3);
  puVar6 = *(undefined8 **)(param_1 + 8);
  if (uVar7 < uVar3) {
    Vector_CopyRangeQword(puVar6,puVar6 + uVar7,puVar5);
    puVar6 = Vector_CopyRangeQword
                       ((undefined8 *)(*(longlong *)(param_1 + 8) + uVar7 * 8),
                        (undefined8 *)(*(longlong *)(param_1 + 8) + uVar3 * 8),puVar4);
    uVar3 = uVar7;
  }
  else {
    puVar6 = Vector_CopyRangeQword(puVar6,puVar6 + uVar3,puVar5);
    SessionPool_fill_zero(puVar6,uVar7 - uVar3);
    puVar6 = puVar4;
  }
  SessionPool_fill_zero(puVar6,uVar3);
  if (*(longlong *)(param_1 + 8) != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*(longlong *)(param_1 + 8),
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40);
  }
  *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + uVar7;
  *(undefined8 **)(param_1 + 8) = puVar4;
  return;
}



// ===== sub_2F370  SessionPool_deque_clear  size=172 =====

void SessionPool_deque_clear(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  
  lVar2 = *(longlong *)(param_1 + 0x20);
  lVar1 = lVar2;
  while (lVar1 != 0) {
    if (lVar2 != 0) {
      lVar2 = lVar2 + -1;
      *(longlong *)(param_1 + 0x20) = lVar2;
      if (lVar2 == 0) {
        *(undefined8 *)(param_1 + 0x18) = 0;
      }
    }
    lVar1 = *(longlong *)(param_1 + 0x20);
  }
  lVar2 = *(longlong *)(param_1 + 0x10);
  while (lVar2 != 0) {
    lVar2 = lVar2 + -1;
    if (*(longlong *)(*(longlong *)(param_1 + 8) + lVar2 * 8) != 0) {
      (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                (DAT_7ff6ce7b7428,*(undefined8 *)(*(longlong *)(param_1 + 8) + lVar2 * 8),
                 L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
                 ,0x40);
    }
  }
  if (*(longlong *)(param_1 + 8) != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*(longlong *)(param_1 + 8),
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40);
  }
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  return;
}



// ===== sub_2F420  SessionPool_deque_block_dtor  size=64 =====

void SessionPool_deque_block_dtor(undefined8 *param_1)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*param_1,
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
             ,0x40,0xfffffffffffffffe);
  *param_1 = 0;
  return;
}



// ===== sub_2F460  SessionPool_fill_zero  size=43 =====

void SessionPool_fill_zero(undefined8 *param_1,longlong param_2)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (param_1 != (undefined8 *)0x0) {
      *param_1 = 0;
    }
    param_1 = param_1 + 1;
  }
  return;
}



// ===== sub_305B0  Connection_dtor  size=52 =====

undefined8 * Connection_dtor(undefined8 *param_1)

{
  *param_1 = &PTR_Connection_dtor_7ff6ce794f48;
  if (param_1[1] != 0xffffffffffffffff) {
    closesocket(param_1[1]);
    param_1[1] = 0xffffffffffffffff;
  }
  return param_1;
}


