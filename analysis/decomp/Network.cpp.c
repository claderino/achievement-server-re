// #### module: Network.cpp   (10 functions) ####

// ===== sub_24310  Network_ctor  size=237 =====

undefined4 * Network_ctor(undefined4 *param_1)

{
  if (DAT_7ff6ce7b79d0 != (undefined4 *)0x0) {
    LogWrite(0,(ushort *)L"source\\Network.cpp",0x34,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Network.cpp",0x34,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Network.cpp",0x34,"");
  }
  DAT_7ff6ce7b79d8 = 0;
  DAT_7ff6ce7b79d0 = param_1;
  DAT_7ff6ce7b79e0 =
       (undefined8 *)
       (**(code **)(*DAT_7ff6ce7b7428 + 0x18))(DAT_7ff6ce7b7428,0x18,L"source\\Network.cpp",0x38);
  if (DAT_7ff6ce7b79e0 == (undefined8 *)0x0) {
    DAT_7ff6ce7b79e0 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)DAT_7ff6ce7b79e0 + 0xc) = 1;
    DAT_7ff6ce7b79e0[2] = 0;
    *DAT_7ff6ce7b79e0 = &PTR_LogMedia_ReleaseThunk_7ff6ce790f60;
    *(undefined4 *)(DAT_7ff6ce7b79e0 + 1) = 0x60a;
  }
  *param_1 = 0;
  *(undefined8 *)(param_1 + 2) = 0;
  *(undefined8 *)(param_1 + 0x36) = 0;
  *(undefined8 *)(param_1 + 0x34) = 0;
  memset(param_1 + 4,0,0xc0);
  return param_1;
}



// ===== sub_24400  Network_Initialize  size=310 =====

ulonglong Network_Initialize(uint param_1)

{
  DWORD err;
  HANDLE pvVar1;
  undefined8 uVar2;
  ulonglong extraout_RAX;
  ulonglong uVar3;
  ulonglong extraout_RAX_00;
  ulonglong extraout_RAX_01;
  
  if (DAT_7ff6ce7b79d0 == 0) {
    LogWrite(0,(ushort *)L"source\\Network.cpp",0x50,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Network.cpp",0x50,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Network.cpp",0x50,"");
  }
  Network_ResolveWinsockExtensions();
  DAT_7ff6ce7b7795 = 1;
  pvVar1 = CreateIoCompletionPort((HANDLE)0xffffffffffffffff,(HANDLE)0x0,0,0);
  *(HANDLE *)(DAT_7ff6ce7b79d0 + 0xd8) = pvVar1;
  if ((pvVar1 == (HANDLE)0x0) || (pvVar1 == (HANDLE)0xffffffffffffffff)) {
    err = GetLastError();
    LogWrite0((ushort *)L"source\\Network.cpp",0x59,err,(ushort *)L"CreateIoCompletionPort");
    return extraout_RAX_01 & 0xffffffffffffff00;
  }
  uVar2 = Network_InitWorkers(param_1);
  if ((char)uVar2 == '\0') {
    LogWrite(0,(ushort *)L"source\\Network.cpp",0x60,(ushort *)L"Worker Thread Initialize Error");
    return extraout_RAX & 0xffffffffffffff00;
  }
  if (DAT_7ff6ce7b7ad0 < 1) {
    DAT_7ff6ce7b7ad0 = 4000;
    uVar3 = FUN_7ff6ce7322c0();
    return CONCAT71((int7)(uVar3 >> 8),1);
  }
  LogWrite(0,(ushort *)L"source\\Network.cpp",0x67,(ushort *)L"Crypt Module initialized failed(%d)",
           4);
  return extraout_RAX_00 & 0xffffffffffffff00;
}



// ===== sub_24540  Network_Finalize  size=750 =====

void Network_Finalize(void)

{
  undefined8 *puVar1;
  longlong *plVar2;
  undefined4 *puVar3;
  uint *puVar4;
  DWORD DVar5;
  uint *puVar6;
  longlong *plVar7;
  longlong lVar8;
  longlong lVar9;
  uint uVar10;
  uint uVar11;
  
  DAT_7ff6ce7b7795 = 0;
  puVar6 = DAT_7ff6ce7b79d0;
  if (*(longlong *)(DAT_7ff6ce7b79d0 + 0x34) != 0) {
    ThreadManager_Stop(*(uint **)(DAT_7ff6ce7b7990 + 0x18),
                       *(longlong *)(*(longlong *)(DAT_7ff6ce7b79d0 + 0x34) + 8),2000,'\x01','\x01')
    ;
    puVar1 = *(undefined8 **)(DAT_7ff6ce7b79d0 + 0x34);
    if (puVar1 != (undefined8 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
    (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
              (&PTR_PTR_7ff6ce7b06d8,*(undefined8 *)(DAT_7ff6ce7b79d0 + 0x34));
    puVar6 = DAT_7ff6ce7b79d0;
    puVar6[0x34] = 0;
    puVar6[0x35] = 0;
  }
  if (*(longlong *)(puVar6 + 0x36) != 0) {
    uVar10 = 0;
    if (*puVar6 != 0) {
      lVar8 = 0;
      do {
        if (*(longlong *)(*(longlong *)(puVar6 + 2) + lVar8) != 0) {
          ThreadManager_Stop(DAT_7ff6ce7b79d8,
                             *(longlong *)(*(longlong *)(*(longlong *)(puVar6 + 2) + lVar8) + 8),0,
                             '\0','\0');
          puVar6 = DAT_7ff6ce7b79d0;
        }
        uVar10 = uVar10 + 1;
        lVar8 = lVar8 + 8;
      } while (uVar10 < *puVar6);
    }
    uVar10 = 0;
    if (*puVar6 != 0) {
      lVar8 = 0;
      do {
        puVar4 = DAT_7ff6ce7b79d8;
        if (*(longlong *)(*(longlong *)(puVar6 + 2) + lVar8) != 0) {
          uVar11 = 0;
          lVar9 = 0;
          if (*DAT_7ff6ce7b79d8 != 0) {
            plVar2 = *(longlong **)(DAT_7ff6ce7b79d8 + 2);
            plVar7 = plVar2;
            do {
              if ((*plVar7 != 0) &&
                 (*(longlong *)(*plVar7 + 8) ==
                  *(longlong *)(*(longlong *)(*(longlong *)(puVar6 + 2) + lVar8) + 8))) {
                if (((-1 < lVar9) && (plVar2[lVar9] != 0)) &&
                   (*(longlong *)(*(longlong *)(DAT_7ff6ce7b79d8 + 4) + lVar9 * 8) != 0)) {
                  (**(code **)(*(longlong *)plVar2[lVar9] + 0x20))();
                  DVar5 = WaitForSingleObject(*(HANDLE *)(*(longlong *)(puVar4 + 4) + lVar9 * 8),
                                              2000);
                  if (DVar5 != 0) {
                    TerminateThread(*(HANDLE *)(*(longlong *)(puVar4 + 4) + lVar9 * 8),0);
                  }
                  *(undefined8 *)(*(longlong *)(puVar4 + 2) + lVar9 * 8) = 0;
                  LOCK();
                  puVar4[1] = puVar4[1] - 1;
                  UNLOCK();
                  puVar6 = DAT_7ff6ce7b79d0;
                }
                break;
              }
              uVar11 = uVar11 + 1;
              lVar9 = lVar9 + 1;
              plVar7 = plVar7 + 1;
            } while (uVar11 < *DAT_7ff6ce7b79d8);
          }
          puVar1 = *(undefined8 **)(lVar8 + *(longlong *)(puVar6 + 2));
          if (puVar1 != (undefined8 *)0x0) {
            (**(code **)*puVar1)(puVar1,1);
            puVar6 = DAT_7ff6ce7b79d0;
          }
          (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                    (&PTR_PTR_7ff6ce7b06d8,*(undefined8 *)(*(longlong *)(puVar6 + 2) + lVar8),
                     L"source\\Network.cpp",0x8d);
          *(undefined8 *)(lVar8 + *(longlong *)(DAT_7ff6ce7b79d0 + 2)) = 0;
          puVar6 = DAT_7ff6ce7b79d0;
        }
        uVar10 = uVar10 + 1;
        lVar8 = lVar8 + 8;
      } while (uVar10 < *puVar6);
    }
  }
  lVar8 = 0x10;
  lVar9 = 0x18;
  do {
    if (*(longlong *)(lVar8 + (longlong)puVar6) != 0) {
      *(undefined1 *)(*(longlong *)(lVar8 + (longlong)puVar6) + 0x10) = 0;
      Port_Clear(*(undefined4 **)(lVar8 + (longlong)puVar6));
      puVar3 = *(undefined4 **)(lVar8 + (longlong)DAT_7ff6ce7b79d0);
      if (puVar3 != (undefined4 *)0x0) {
        Port_Clear(puVar3);
        DeleteCriticalSection((LPCRITICAL_SECTION)(puVar3 + 10));
      }
      (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                (&PTR_PTR_7ff6ce7b06d8,*(undefined8 *)(lVar8 + (longlong)DAT_7ff6ce7b79d0),
                 L"source\\Network.cpp",0x98);
      puVar6 = DAT_7ff6ce7b79d0;
      *(undefined8 *)(lVar8 + (longlong)DAT_7ff6ce7b79d0) = 0;
    }
    lVar8 = lVar8 + 8;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  LOCK();
  DAT_7ff6ce7b7b08 = DAT_7ff6ce7b7b08 + -1;
  UNLOCK();
  if (*(HANDLE *)(DAT_7ff6ce7b79d0 + 0x36) != (HANDLE)0x0) {
    CloseHandle(*(HANDLE *)(DAT_7ff6ce7b79d0 + 0x36));
  }
  return;
}



// ===== sub_24830  Network_OpenPort  size=584 =====

ulonglong Network_OpenPort(int param_1,u_short param_2,longlong param_3,longlong *param_4)

{
  longlong lVar1;
  undefined4 *puVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  
  if (param_1 == 0) {
    LogWrite(0,(ushort *)L"source\\Network.cpp",0xaa,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Network.cpp",0xaa,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Network.cpp",0xaa,"");
  }
  if (*(longlong *)(DAT_7ff6ce7b79d0 + 0x10 + (ulonglong)(param_1 - 1) * 8) != 0) {
    LogWrite(0,(ushort *)L"source\\Network.cpp",0xb1,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Network.cpp",0xb1,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Network.cpp",0xb1,"");
  }
  puVar2 = (undefined4 *)
           (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                     (&PTR_PTR_7ff6ce7b06d8,0x80,L"source\\Network.cpp");
  if (puVar2 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    InitializeCriticalSection((LPCRITICAL_SECTION)(puVar2 + 10));
    *(undefined8 *)(puVar2 + 2) = 0;
    *(undefined8 *)(puVar2 + 0x18) = 0;
    *(undefined8 *)(puVar2 + 0x14) = 0;
    *(undefined8 *)(puVar2 + 0x16) = 0;
    *(undefined8 *)(puVar2 + 0x1c) = 0;
    *(undefined8 *)(puVar2 + 0x1e) = 0;
    *(undefined8 *)(puVar2 + 0x1a) = 0;
    Port_Clear(puVar2);
  }
  uVar3 = Port_Initialize(puVar2,param_1,param_2,10000,*(HANDLE *)(DAT_7ff6ce7b79d0 + 0xd8),param_3,
                          param_4);
  if ((char)uVar3 == '\0') {
    if (puVar2 != (undefined4 *)0x0) {
      Port_Clear(puVar2);
      DeleteCriticalSection((LPCRITICAL_SECTION)(puVar2 + 10));
    }
    uVar3 = 0xbc;
LAB_7ff6ce7249d2:
    uVar4 = (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                      (&PTR_PTR_7ff6ce7b06d8,puVar2,L"source\\Network.cpp",uVar3);
    uVar4 = uVar4 & 0xffffffffffffff00;
  }
  else {
    if (*(short *)(puVar2 + 1) != 0) {
      if (*(longlong *)(puVar2 + 0x18) == 0) {
        LogWrite(0,(ushort *)L"source\\Port.cpp",0x14a,(ushort *)L"Initialize first!");
        Port_ReleaseSessionPool((longlong)puVar2);
        Port_Clear(puVar2);
        DeleteCriticalSection((LPCRITICAL_SECTION)(puVar2 + 10));
        uVar3 = 0xc2;
        goto LAB_7ff6ce7249d2;
      }
      *(undefined1 *)(puVar2 + 4) = 1;
    }
    *(undefined2 *)(puVar2 + 4) = 0x100;
    lVar1 = DAT_7ff6ce7b79d0;
    *(undefined4 **)(DAT_7ff6ce7b79d0 + 0x10 + (ulonglong)(param_1 - 1) * 8) = puVar2;
    uVar4 = CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
  }
  return uVar4;
}



// ===== sub_24A80  Network_StartPort  size=197 =====

ulonglong Network_StartPort(int param_1)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if ((0x17 < param_1 - 1U) ||
     (*(longlong *)(DAT_7ff6ce7b79d0 + 0x10 + (ulonglong)(param_1 - 1) * 8) == 0)) {
    LogWrite(0,(ushort *)L"source\\Network.cpp",0xd1,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Network.cpp",0xd1,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Network.cpp",0xd1,"");
  }
  lVar1 = *(longlong *)(DAT_7ff6ce7b79d0 + 0x10 + (ulonglong)(param_1 - 1) * 8);
  if (*(short *)(lVar1 + 4) != 0) {
    if (*(longlong *)(lVar1 + 0x60) == 0) {
      LogWrite(0,(ushort *)L"source\\Port.cpp",0x14a,(ushort *)L"Initialize first!");
      uVar2 = Port_ReleaseSessionPool(lVar1);
      return uVar2 & 0xffffffffffffff00;
    }
    *(undefined1 *)(lVar1 + 0x10) = 1;
  }
  *(undefined1 *)(lVar1 + 0x11) = 1;
  return 1;
}



// ===== sub_24B50  Network_StopPort  size=115 =====

undefined8 Network_StopPort(void)

{
  longlong lVar1;
  
  if (*(longlong *)(DAT_7ff6ce7b79d0 + 0x10) == 0) {
    LogWrite(0,(ushort *)L"source\\Network.cpp",0xd7,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Network.cpp",0xd7,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Network.cpp",0xd7,"");
  }
  lVar1 = *(longlong *)(DAT_7ff6ce7b79d0 + 0x10);
  *(undefined1 *)(lVar1 + 0x10) = 0;
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_24BD0  IpToWideString  size=135 =====

LPWSTR IpToWideString(in_addr param_1)

{
  longlong lVar1;
  char *_Src;
  LPWSTR lpWideCharStr;
  char *_Dst;
  
  lVar1 = *(longlong *)ThreadLocalStoragePointer;
  lpWideCharStr = (LPWSTR)(lVar1 + 0x50);
  _Dst = (char *)(lVar1 + 0x30);
  *lpWideCharStr = L'\0';
  *_Dst = '\0';
  _Src = inet_ntoa(param_1);
  if (_Src != (char *)0x0) {
    strcpy_s(_Dst,0x20,_Src);
  }
  if (_Dst != (char *)0x0) {
    *(undefined2 *)(lVar1 + 0x8e) = 0;
    MultiByteToWideChar(0,0,_Dst,-1,lpWideCharStr,0x1f);
  }
  return lpWideCharStr;
}



// ===== sub_24C60  Network_Create  size=376 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 * Network_Create(undefined8 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 auStack_1f8 [32];
  undefined4 *local_1d8;
  undefined4 *local_1d0;
  undefined8 local_1c8;
  WSADATA local_1b8;
  ulonglong local_18;
  
  local_1c8 = 0xfffffffffffffffe;
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_1f8;
  if (DAT_7ff6ce7b79d0 != 0) {
    LogWrite(0,(ushort *)L"source\\Network.cpp",0x152,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Network.cpp",0x152,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Network.cpp",0x152,"");
  }
  local_1d8 = (undefined4 *)
              (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                        (&PTR_PTR_7ff6ce7b06d8,0xe0,L"source\\Network.cpp");
  local_1d0 = local_1d8;
  if (local_1d8 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    puVar2 = Network_ctor(local_1d8);
  }
  DAT_7ff6ce7b79d8 = param_1;
  if (puVar2 == (undefined4 *)0x0) {
    LogWrite(0,(ushort *)L"source\\Network.cpp",0x156,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Network.cpp",0x156,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Network.cpp",0x156,"");
  }
  iVar1 = WSAStartup(0x202,&local_1b8);
  if (iVar1 != 0) {
    iVar1 = WSAGetLastError();
    LogWrite0((ushort *)L"source\\Network.cpp",0x15a,iVar1,(ushort *)L"WSAStartup");
    puVar2 = (undefined4 *)0x0;
  }
  return puVar2;
}



// ===== sub_24DE0  Network_InitWorkers  size=312 =====

undefined8 Network_InitWorkers(uint param_1)

{
  uint *puVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  undefined8 extraout_RAX;
  uint uVar4;
  longlong lVar5;
  
  puVar1 = DAT_7ff6ce7b79d0;
  if (param_1 == 0) {
    param_1 = DAT_7ff6ce7b763c * 2;
  }
  uVar2 = (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x20))
                    (&PTR_PTR_7ff6ce7b06d8,(ulonglong)param_1 << 3,L"source\\Network.cpp",0x179);
  *(undefined8 *)(puVar1 + 2) = uVar2;
  uVar4 = 0;
  if (param_1 != 0) {
    lVar5 = 0;
    do {
      puVar3 = (undefined8 *)
               (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                         (&PTR_PTR_7ff6ce7b06d8,0x48,L"source\\Network.cpp",0x17c);
      if (puVar3 != (undefined8 *)0x0) {
        puVar3[1] = 0;
        *(undefined1 *)(puVar3 + 5) = 0;
        puVar3[3] = 0x3c;
        puVar3[2] = 0;
        puVar3[4] = 0;
        *puVar3 = &PTR_Thread_Delete_7ff6ce794498;
        *(undefined4 *)(puVar3 + 6) = 0;
        puVar3[7] = 0;
        puVar3[8] = 0;
        *(undefined8 **)(lVar5 + *(longlong *)(puVar1 + 2)) = puVar3;
        IoWorkerThread_Init((longlong)puVar3,uVar4 + 1,puVar1);
        ThreadManager_Start(DAT_7ff6ce7b79d8,puVar3,(ulonglong *)0x0);
      }
      uVar4 = uVar4 + 1;
      lVar5 = lVar5 + 8;
    } while (uVar4 < param_1);
  }
  *puVar1 = param_1;
  Sleep(1000);
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}



// ===== sub_24F20  Network_ResolveWinsockExtensions  size=724 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong Network_ResolveWinsockExtensions(void)

{
  int iVar1;
  SOCKET s;
  ulonglong extraout_RAX;
  undefined4 extraout_var;
  ulonglong uVar2;
  undefined4 extraout_var_00;
  int line;
  undefined1 auStack_78 [32];
  undefined8 *local_58;
  undefined4 local_50;
  undefined4 *local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined4 local_28 [2];
  undefined4 local_20;
  undefined2 local_1c;
  undefined2 uStack_1a;
  undefined2 local_18;
  undefined2 uStack_16;
  undefined2 local_14;
  undefined2 uStack_12;
  ulonglong local_10;
  
  local_10 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_78;
  local_50 = 1;
  local_28[0] = 0;
  local_58 = (undefined8 *)((ulonglong)local_58 & 0xffffffff00000000);
  s = WSASocketW(2,1,6,0);
  if (s == 0xffffffffffffffff) {
    iVar1 = WSAGetLastError();
    LogWrite0((ushort *)L"source\\Network.cpp",0x192,iVar1,(ushort *)L"WSASocket()");
    return extraout_RAX & 0xffffffffffffff00;
  }
  if (DAT_7ff6ce7b79e8 == 0) {
    local_38 = 0;
    local_40 = 0;
    local_48 = local_28;
    local_50 = 8;
    local_20 = 0xb5367df1;
    local_1c = 0xcbac;
    uStack_1a = 0x11cf;
    local_58 = &DAT_7ff6ce7b79e8;
    local_18 = 0xca95;
    uStack_16 = 0x8000;
    local_14 = 0x485f;
    uStack_12 = 0x92a1;
    iVar1 = WSAIoctl(s,0xc8000006,&local_20,0x10);
    if (iVar1 != -1) goto LAB_7ff6ce72501e;
    iVar1 = WSAGetLastError();
    line = 0x19d;
LAB_7ff6ce725198:
    LogWrite0((ushort *)L"source\\Network.cpp",line,iVar1,(ushort *)L"WSAIoctl()");
    iVar1 = closesocket(s);
    uVar2 = CONCAT44(extraout_var,iVar1) & 0xffffffffffffff00;
  }
  else {
LAB_7ff6ce72501e:
    if (DAT_7ff6ce7b79f0 == 0) {
      local_38 = 0;
      local_40 = 0;
      local_48 = local_28;
      local_50 = 8;
      local_20 = 0xb5367df2;
      local_1c = 0xcbac;
      uStack_1a = 0x11cf;
      local_58 = &DAT_7ff6ce7b79f0;
      local_18 = 0xca95;
      uStack_16 = 0x8000;
      local_14 = 0x485f;
      uStack_12 = 0x92a1;
      iVar1 = WSAIoctl(s,0xc8000006,&local_20,0x10);
      if (iVar1 == -1) {
        iVar1 = WSAGetLastError();
        line = 0x1aa;
        goto LAB_7ff6ce725198;
      }
    }
    if (DAT_7ff6ce7b79f8 == 0) {
      local_38 = 0;
      local_40 = 0;
      local_1c = 0xddf3;
      local_48 = local_28;
      local_50 = 8;
      local_20 = 0x25a207b9;
      uStack_1a = 0x4660;
      local_18 = 0xe98e;
      uStack_16 = 0xe576;
      local_14 = 0x748c;
      local_58 = &DAT_7ff6ce7b79f8;
      uStack_12 = 0x3e06;
      iVar1 = WSAIoctl(s,0xc8000006,&local_20,0x10);
      if (iVar1 == -1) {
        iVar1 = WSAGetLastError();
        line = 0x1b7;
        goto LAB_7ff6ce725198;
      }
    }
    if (DAT_7ff6ce7b7a00 == 0) {
      local_38 = 0;
      local_40 = 0;
      local_1c = 0x8630;
      local_48 = local_28;
      local_50 = 8;
      local_20 = 0x7fda2e11;
      uStack_1a = 0x436f;
      local_18 = 0x31a0;
      uStack_16 = 0x36f5;
      local_14 = 0xeea6;
      local_58 = &DAT_7ff6ce7b7a00;
      uStack_12 = 0x57c1;
      iVar1 = WSAIoctl(s,0xc8000006,&local_20,0x10);
      if (iVar1 == -1) {
        iVar1 = WSAGetLastError();
        line = 0x1c4;
        goto LAB_7ff6ce725198;
      }
    }
    iVar1 = closesocket(s);
    uVar2 = CONCAT71((int7)(CONCAT44(extraout_var_00,iVar1) >> 8),1);
  }
  return uVar2;
}


