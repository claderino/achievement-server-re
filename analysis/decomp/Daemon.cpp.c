// #### module: Daemon.cpp   (16 functions) ####

// ===== sub_20860  Daemon_CreateConsole  size=322 =====

undefined8 * Daemon_CreateConsole(void)

{
  undefined8 *puVar1;
  
  if (DAT_7ff6ce7b7208 == 0) {
    puVar1 = (undefined8 *)
             (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                       (&PTR_PTR_7ff6ce7b06d8,0xe8,L"source\\Daemon.cpp");
    if (puVar1 == (undefined8 *)0x0) {
      return (undefined8 *)0x0;
    }
    TextConsoleMedia_Create(puVar1);
    puVar1[0x17] = 0;
    puVar1[0x1c] = 0;
    *puVar1 = &PTR_ConsoleBase_dtor_7ff6ce793e20;
    puVar1[0x18] = 0;
    puVar1[0x19] = 0;
    puVar1[0x1a] = 0;
    *(undefined4 *)(puVar1 + 0x1b) = 0;
    return puVar1;
  }
  if (DAT_7ff6ce7b7208 == 1) {
    puVar1 = (undefined8 *)
             (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                       (&PTR_PTR_7ff6ce7b06d8,0x8c8,L"source\\Daemon.cpp",0x78);
    if (puVar1 != (undefined8 *)0x0) {
      puVar1 = TextConsoleMedia_CreateEx(puVar1);
      return puVar1;
    }
  }
  else if (DAT_7ff6ce7b7208 == 2) {
    puVar1 = (undefined8 *)
             (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                       (&PTR_PTR_7ff6ce7b06d8,0x118,L"source\\Daemon.cpp",0x7a);
    if (puVar1 != (undefined8 *)0x0) {
      puVar1 = WindowConsole_ctor(puVar1);
      return puVar1;
    }
  }
  else {
    LogWrite(0,(ushort *)L"source\\Daemon.cpp",0x7d,
             (ushort *)L"== CRASH == [daemon], invalid run mode");
    Assert_FailW((ushort *)L"source\\Daemon.cpp",0x7d,
                 (ushort *)L"== CRASH == [daemon], invalid run mode");
  }
  return (undefined8 *)0x0;
}



// ===== sub_20DB0  Daemon_Ctor  size=474 =====

undefined8 * Daemon_Ctor(undefined8 *param_1)

{
  undefined8 *puVar1;
  DWORD DVar2;
  ULONGLONG UVar3;
  __time64_t _Var4;
  
  *param_1 = &PTR_Daemon_Dtor_7ff6ce790600;
  param_1[5] = 0;
  if (DAT_7ff6ce7b7990 != (undefined8 *)0x0) {
    LogWrite(0,(ushort *)L"source\\Daemon.cpp",0x107,(ushort *)L"== CRASH == ASSERT CRASH",
             0xfffffffffffffffe,param_1);
    Assert_FailW((ushort *)L"source\\Daemon.cpp",0x107,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Daemon.cpp",0x107,"");
  }
  DAT_7ff6ce7b7990 = param_1;
  DAT_7ff6ce7b79c8 = _time64((__time64_t *)0x0);
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  *(undefined4 *)(param_1 + 4) = 1;
  DVar2 = GetTickCount();
  *(DWORD *)(param_1 + 6) = DVar2;
  UVar3 = GetTickCount64();
  param_1[7] = UVar3;
  *(undefined4 *)(param_1 + 8) = 0;
  _Var4 = _time64((__time64_t *)0x0);
  param_1[9] = _Var4;
  puVar1 = param_1 + 10;
  *puVar1 = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  memset(param_1 + 0x13,0,0x200);
  *(undefined8 *)((longlong)param_1 + 0x29c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x2a4) = 0;
  *(undefined8 *)((longlong)param_1 + 0x2ac) = 0;
  *(undefined8 *)((longlong)param_1 + 0x2b4) = 0;
  *(undefined8 *)((longlong)param_1 + 700) = 0;
  param_1[0x59] = 0;
  param_1[0x5a] = 0;
  param_1[0x5b] = 0;
  param_1[0x5c] = 0;
  param_1[0x5d] = 0;
  memset(param_1 + 0x5e,0,0x410);
  *(undefined4 *)(param_1 + 0x53) = 0;
  *(undefined4 *)((longlong)param_1 + 0x2c4) = 0;
  param_1[0xe3] = 0;
  param_1[0xe4] = 0;
  param_1[0xe0] = 0;
  *(undefined2 *)(param_1 + 0xe2) = 0;
  param_1[0xe1] = 0;
  if (puVar1 != (undefined8 *)0x0) {
    Daemon_ReadVersion((undefined2 *)puVar1,(wchar_t *)(param_1 + 0xb),0x20);
  }
  return param_1;
}



// ===== sub_20F90  Daemon_Dtor  size=62 =====

undefined8 * Daemon_Dtor(undefined8 *param_1)

{
  DAT_7ff6ce7b7990 = 0;
  *param_1 = &PTR_Daemon_Dtor_7ff6ce790600;
  if ((HANDLE)param_1[5] != (HANDLE)0x0) {
    CloseHandle((HANDLE)param_1[5]);
    param_1[5] = 0;
  }
  return param_1;
}



// ===== sub_20FD0  Daemon_Destruct  size=59 =====

void Daemon_Destruct(undefined8 *param_1)

{
  DAT_7ff6ce7b7990 = 0;
  *param_1 = &PTR_Daemon_Dtor_7ff6ce790600;
  if ((HANDLE)param_1[5] != (HANDLE)0x0) {
    CloseHandle((HANDLE)param_1[5]);
    param_1[5] = 0;
  }
  return;
}



// ===== sub_21010  Daemon_Start  size=476 =====

ulonglong Daemon_Start(longlong *param_1,char param_2)

{
  longlong lVar1;
  longlong *plVar2;
  char cVar3;
  uint *puVar4;
  ulonglong uVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  wchar_t *pwVar9;
  undefined8 uVar10;
  
  plVar2 = DAT_7ff6ce7b7990;
  if (param_1 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"source\\Daemon.cpp",0x13f,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Daemon.cpp",0x13f,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Daemon.cpp",0x13f,"");
  }
  puVar4 = (uint *)(**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                             (&PTR_PTR_7ff6ce7b06d8,0x20,L"source\\Daemon.cpp",0x143);
  puVar7 = (undefined8 *)0x0;
  if (puVar4 == (uint *)0x0) {
    puVar4 = (uint *)0x0;
    uVar5 = 0;
  }
  else {
    puVar4[0] = 0;
    puVar4[1] = 0;
    puVar4[2] = 0;
    puVar4[3] = 0;
    puVar4[4] = 0;
    puVar4[5] = 0;
    uVar5 = _time64((__time64_t *)0x0);
    *(ulonglong *)(puVar4 + 6) = uVar5;
  }
  plVar2[3] = (longlong)puVar4;
  if ((puVar4 != (uint *)0x0) && (uVar5 = ThreadManager_Init(puVar4,0x80), (char)uVar5 != '\0')) {
    pwVar9 = L"source\\Daemon.cpp";
    uVar10 = 0x148;
    uVar8 = 0x10aa8;
    puVar6 = (undefined8 *)(**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))(&PTR_PTR_7ff6ce7b06d8);
    if (puVar6 != (undefined8 *)0x0) {
      puVar7 = PipeConsole_ctor(puVar6);
    }
    plVar2[2] = (longlong)puVar7;
    uVar5 = 0;
    if ((puVar7 != (undefined8 *)0x0) &&
       (uVar5 = PipeConsole_Start(puVar7,uVar8,pwVar9,uVar10), (char)uVar5 != '\0')) {
      plVar2[1] = (longlong)param_1;
      cVar3 = (**(code **)(*param_1 + 0x30))(param_1);
      if (cVar3 != '\0') {
        if (param_2 == '\0') {
          uVar5 = Daemon_RunAsService(plVar2);
        }
        else {
          uVar5 = Daemon_Run(plVar2);
          if ((char)uVar5 == '\0') {
            lVar1 = *param_1;
            uVar8 = (**(code **)(*plVar2 + 0x20))(plVar2);
            uVar10 = (**(code **)(*plVar2 + 0x10))(plVar2);
            (**(code **)(lVar1 + 0x48))(param_1,0,L"[%s], cannot start, daemon: %s",uVar10,uVar8);
            uVar5 = (**(code **)(*param_1 + 0x38))(param_1);
            goto LAB_7ff6ce72117b;
          }
        }
        return CONCAT71((int7)(uVar5 >> 8),1);
      }
      lVar1 = *param_1;
      uVar8 = (**(code **)(*plVar2 + 0x20))();
      uVar10 = (**(code **)(*plVar2 + 0x10))(plVar2);
      uVar5 = (**(code **)(lVar1 + 0x48))
                        (param_1,0,L"[%s], cannot open console, daemon: %s",uVar10,uVar8);
    }
  }
LAB_7ff6ce72117b:
  return uVar5 & 0xffffffffffffff00;
}



// ===== sub_211F0  Daemon_Reload  size=278 =====

ulonglong Daemon_Reload(undefined8 param_1,undefined4 param_2)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 uVar4;
  ulonglong extraout_RAX;
  undefined8 extraout_RAX_00;
  
  plVar3 = DAT_7ff6ce7b7990;
  if ((int)DAT_7ff6ce7b7990[4] != 4) {
    uVar4 = (**(code **)(*DAT_7ff6ce7b7990 + 0x10))();
    LogWrite(0,(ushort *)L"source\\Daemon.cpp",0x16a,(ushort *)L"[%s], reload failed; not running",
             uVar4);
    return extraout_RAX & 0xffffffffffffff00;
  }
  lVar1 = DAT_7ff6ce7b7990[2];
  *(undefined4 *)(DAT_7ff6ce7b7990 + 4) = 9;
  if (lVar1 != 0) {
    EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
    *(undefined4 *)(lVar1 + 0x58) = 9;
    LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
  }
  plVar2 = (longlong *)plVar3[1];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x40))(plVar2,9);
  }
  uVar4 = (**(code **)(*plVar3 + 0x70))(plVar3,param_1,param_2);
  if ((char)uVar4 != '\0') {
    lVar1 = plVar3[2];
    *(undefined4 *)(plVar3 + 4) = 4;
    if (lVar1 != 0) {
      EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      *(undefined4 *)(lVar1 + 0x58) = 4;
      LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      uVar4 = extraout_RAX_00;
    }
    plVar3 = (longlong *)plVar3[1];
    if (plVar3 != (longlong *)0x0) {
      uVar4 = (**(code **)(*plVar3 + 0x40))(plVar3,4);
    }
  }
  return CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
}



// ===== sub_21310  Daemon_Cooldown  size=235 =====

ulonglong Daemon_Cooldown(void)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 uVar4;
  ulonglong extraout_RAX;
  undefined8 extraout_RAX_00;
  
  plVar3 = DAT_7ff6ce7b7990;
  if ((int)DAT_7ff6ce7b7990[4] != 4) {
    uVar4 = (**(code **)(*DAT_7ff6ce7b7990 + 0x10))();
    LogWrite(0,(ushort *)L"source\\Daemon.cpp",399,(ushort *)L"[%s], cooldown failed; not running",
             uVar4);
    return extraout_RAX & 0xffffffffffffff00;
  }
  lVar1 = DAT_7ff6ce7b7990[2];
  *(undefined4 *)(DAT_7ff6ce7b7990 + 4) = 7;
  if (lVar1 != 0) {
    EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
    *(undefined4 *)(lVar1 + 0x58) = 7;
    LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
  }
  plVar2 = (longlong *)plVar3[1];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x40))(plVar2,7);
  }
  uVar4 = (**(code **)(*plVar3 + 0x78))(plVar3);
  if ((char)uVar4 != '\0') {
    lVar1 = plVar3[2];
    *(undefined4 *)(plVar3 + 4) = 8;
    if (lVar1 != 0) {
      EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      *(undefined4 *)(lVar1 + 0x58) = 8;
      LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      uVar4 = extraout_RAX_00;
    }
    plVar3 = (longlong *)plVar3[1];
    if (plVar3 != (longlong *)0x0) {
      uVar4 = (**(code **)(*plVar3 + 0x40))(plVar3,8);
    }
  }
  return CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
}



// ===== sub_21400  Daemon_Run  size=2288 =====

ulonglong Daemon_Run(longlong *param_1)

{
  longlong lVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  PRTL_CRITICAL_SECTION_DEBUG p_Var5;
  char cVar6;
  DWORD DVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  BOOL BVar11;
  __time64_t _Var12;
  HANDLE pvVar13;
  ULONGLONG UVar14;
  ulonglong uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  ULONGLONG UVar19;
  undefined8 *puVar20;
  LPCRITICAL_SECTION p_Var21;
  undefined4 *puVar22;
  ulonglong extraout_RAX;
  undefined4 extraout_var;
  wchar_t *fmt;
  longlong lVar23;
  
  _Var12 = _time64((__time64_t *)0x0);
  srand((uint)_Var12);
  LogBuffer_InitTLS();
  PacketBuffer_TLS_Init();
  pvVar13 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
  param_1[5] = (longlong)pvVar13;
  GetHostNameEx((LPWSTR)(param_1 + 0x13));
  Session_SendDaemonVersion((longlong *)param_1[1]);
  *(undefined4 *)(param_1 + 4) = 3;
  lVar23 = param_1[2];
  if (lVar23 != 0) {
    EnterCriticalSection((LPCRITICAL_SECTION)(lVar23 + 0x30));
    *(undefined4 *)(lVar23 + 0x58) = 3;
    LeaveCriticalSection((LPCRITICAL_SECTION)(lVar23 + 0x30));
  }
  plVar3 = (longlong *)param_1[1];
  if (plVar3 != (longlong *)0x0) {
    (**(code **)(*plVar3 + 0x40))(plVar3,3);
  }
  UVar14 = GetTickCount64();
  lVar23 = *(longlong *)param_1[1];
  plVar3 = param_1 + 0xb;
  uVar15 = (**(code **)(*param_1 + 0x20))(param_1);
  uVar16 = (**(code **)(*param_1 + 0x10))(param_1);
  (**(code **)(lVar23 + 0x48))
            (param_1[1],1,L"[%s], starting, daemon: %s, version: %s",uVar16,uVar15,plVar3);
  if (DAT_7ff6ce7b7418 == (longlong *)0x0) {
    DAT_7ff6ce7b7418 = MemoryManager_Create(0);
  }
  else {
    LogWrite(0,(ushort *)L"source\\Memory.cpp",0x39,
             (ushort *)L"== CRASH == [memory], already initialized memory manager, section: %d",
             uVar15 & 0xffffffff00000000);
    Assert_FailW((ushort *)L"source\\Memory.cpp",0x39,
                 (ushort *)L"== CRASH == [memory], already initialized memory manager, section: %d",
                 0);
  }
  Log_Create();
  if (DAT_7ff6ce7b77d0 != 0) {
    *(undefined1 *)(DAT_7ff6ce7b77d0 + 0x30) = 1;
  }
  if (DAT_7ff6ce7b7208 == 0) {
    Daemon_SetCwdToExeDir();
  }
  cVar6 = (**(code **)(*param_1 + 0x40))(param_1);
  if (cVar6 == '\0') {
    lVar23 = *(longlong *)param_1[1];
    uVar16 = (**(code **)(*param_1 + 0x20))();
    uVar17 = (**(code **)(*param_1 + 0x10))(param_1);
    uVar15 = (**(code **)(lVar23 + 0x48))
                       (param_1[1],0,L"[%s], log initialize failed, daemon: %s",uVar17,uVar16);
  }
  else {
    Daemon_SelectNetworkAddresses(param_1);
    uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
    uVar17 = (**(code **)(*param_1 + 0x20))(param_1);
    uVar18 = (**(code **)(*param_1 + 0x10))(param_1);
    LogWrite(1,(ushort *)L"source\\Daemon.cpp",0x1e3,
             (ushort *)L"[%s], Starting, daemon: %s, version: %s, desc: %s",uVar18,uVar17,plVar3,
             uVar16);
    lVar23 = DAT_7ff6ce7b7990 + 0x2c8;
    lVar1 = DAT_7ff6ce7b7990 + 0x29c;
    lVar2 = DAT_7ff6ce7b7990 + 0x98;
    uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
    uVar17 = (**(code **)(*param_1 + 0x10))(param_1);
    LogWrite(1,(ushort *)L"source\\Daemon.cpp",0x1e4,
             (ushort *)
             L"[%s], Network Configuration, daemon: %s, hostname: %s, public: %s, internal: %s",
             uVar17,uVar16,lVar2,lVar1,lVar23);
    cVar6 = (**(code **)(*param_1 + 0x50))(param_1);
    if (cVar6 == '\0') {
      uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
      uVar17 = (**(code **)(*param_1 + 0x10))();
      fmt = L"[%s], initialize error, daemon: %s";
      iVar8 = 0x1ee;
    }
    else {
      DVar7 = GetTickCount();
      *(DWORD *)(param_1 + 6) = DVar7;
      UVar19 = GetTickCount64();
      param_1[7] = UVar19;
      *(undefined4 *)(param_1 + 8) = 0;
      iVar8 = (**(code **)(*param_1 + 0x28))(param_1);
      if (iVar8 != 0) {
        puVar20 = (undefined8 *)
                  (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                            (&PTR_PTR_7ff6ce7b06d8,0x78,L"source\\Daemon.cpp",0x1f9);
        if (puVar20 == (undefined8 *)0x0) {
          puVar20 = (undefined8 *)0x0;
        }
        else {
          puVar20 = TimerQueue_Create(puVar20);
        }
        param_1[0xe3] = (longlong)puVar20;
        iVar8 = (**(code **)(*param_1 + 0x28))(param_1);
        iVar9 = (**(code **)(*param_1 + 0x30))(param_1);
        uVar10 = (**(code **)(*param_1 + 0x28))(param_1);
        TimerQueue_Init(param_1[0xe3],uVar10,iVar9 * (int)(1000 / (longlong)iVar8) + 1);
      }
      p_Var21 = (LPCRITICAL_SECTION)
                (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                          (&PTR_PTR_7ff6ce7b06d8,0x50,L"source\\Daemon.cpp",0x1fe);
      if (p_Var21 == (LPCRITICAL_SECTION)0x0) {
        p_Var21 = (LPCRITICAL_SECTION)0x0;
      }
      else {
        InitializeCriticalSection(p_Var21);
        p_Var21[1].DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
        p_Var21[1].LockCount = 0;
        p_Var21[1].RecursionCount = 0;
        *(undefined4 *)&p_Var21[1].OwningThread = 0;
        p_Var21[1].LockSemaphore = (HANDLE)0x0;
        *(undefined4 *)&p_Var21[1].SpinCount = 1000;
        *(undefined4 *)((longlong)&p_Var21[1].SpinCount + 4) = 10000;
      }
      param_1[0xe4] = (longlong)p_Var21;
      puVar22 = Network_Create(param_1[3]);
      if ((puVar22 != (undefined4 *)0x0) &&
         (cVar6 = (**(code **)(*param_1 + 0x58))(param_1), cVar6 != '\0')) {
        cVar6 = (**(code **)(*param_1 + 0x60))(param_1);
        if (cVar6 != '\0') {
          if (DAT_7ff6ce7b7418 != (longlong *)0x0) {
            (**(code **)(*DAT_7ff6ce7b7418 + 0x10))();
            if (DAT_7ff6ce7b7418 != (longlong *)0x0) {
              (**(code **)*DAT_7ff6ce7b7418)(DAT_7ff6ce7b7418,1);
            }
            (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                      (&PTR_PTR_7ff6ce7b06d8,DAT_7ff6ce7b7418,L"source\\Memory.cpp",0x55);
            DAT_7ff6ce7b7418 = (longlong *)0x0;
          }
          *(undefined4 *)(param_1 + 4) = 4;
          lVar23 = param_1[2];
          if (lVar23 != 0) {
            EnterCriticalSection((LPCRITICAL_SECTION)(lVar23 + 0x30));
            *(undefined4 *)(lVar23 + 0x58) = 4;
            LeaveCriticalSection((LPCRITICAL_SECTION)(lVar23 + 0x30));
          }
          plVar4 = (longlong *)param_1[1];
          if (plVar4 != (longlong *)0x0) {
            (**(code **)(*plVar4 + 0x40))(plVar4,4);
          }
          UVar19 = GetTickCount64();
          uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
          uVar17 = (**(code **)(*param_1 + 0x10))(param_1);
          LogWrite(1,(ushort *)L"source\\Daemon.cpp",0x212,
                   (ushort *)L"[%s], start, daemon: %s, version: %s, loading time: %I64d",uVar17,
                   uVar16,plVar3,UVar19 - UVar14);
          lVar23 = *(longlong *)param_1[1];
          uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
          uVar17 = (**(code **)(*param_1 + 0x10))(param_1);
          (**(code **)(lVar23 + 0x48))
                    (param_1[1],1,L"[%s], start, daemon: %s, version: %s",uVar17,uVar16,plVar3);
          iVar8 = (**(code **)(*param_1 + 0x28))(param_1);
          if (iVar8 == 0) {
            Daemon_TimerLoopSimple((longlong)param_1);
          }
          else {
            Daemon_TimerLoop(param_1,(longlong)puVar22);
          }
          uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
          uVar17 = (**(code **)(*param_1 + 0x10))(param_1);
          LogWrite(1,(ushort *)L"source\\Daemon.cpp",0x21a,
                   (ushort *)L"[%s], stop, daemon: %s, version: %s",uVar17,uVar16,plVar3);
          lVar23 = *(longlong *)param_1[1];
          uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
          uVar17 = (**(code **)(*param_1 + 0x10))(param_1);
          (**(code **)(lVar23 + 0x48))
                    (param_1[1],1,L"[%s], stopping, daemon: %s, version: %s",uVar17,uVar16,plVar3);
          *(undefined4 *)(param_1 + 4) = 2;
          lVar23 = param_1[2];
          if (lVar23 != 0) {
            EnterCriticalSection((LPCRITICAL_SECTION)(lVar23 + 0x30));
            *(undefined4 *)(lVar23 + 0x58) = 2;
            LeaveCriticalSection((LPCRITICAL_SECTION)(lVar23 + 0x30));
          }
          plVar4 = (longlong *)param_1[1];
          if (plVar4 != (longlong *)0x0) {
            (**(code **)(*plVar4 + 0x40))(plVar4,2);
          }
          (**(code **)(*param_1 + 0x68))(param_1);
          DelayedRelease_FlushAll((LPCRITICAL_SECTION)param_1[0xe4]);
          Log_FlushAndStop();
          AlertSender_Shutdown(0x7ff6ce7cf710);
          PipeConsole_Shutdown(param_1[2]);
          ThreadManager_StopAll((uint *)param_1[3],3000);
          if ((uint *)param_1[3] != (uint *)0x0) {
            ThreadManager_Finalize((uint *)param_1[3]);
          }
          (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                    (&PTR_PTR_7ff6ce7b06d8,param_1[3],L"source\\Daemon.cpp",0x22b);
          param_1[3] = 0;
          puVar20 = (undefined8 *)param_1[2];
          if (puVar20 != (undefined8 *)0x0) {
            (**(code **)*puVar20)(puVar20,1);
          }
          (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                    (&PTR_PTR_7ff6ce7b06d8,param_1[2],L"source\\Daemon.cpp",0x22c);
          param_1[2] = 0;
          puVar20 = (undefined8 *)param_1[0xe3];
          if (puVar20 != (undefined8 *)0x0) {
            (**(code **)*puVar20)(puVar20,1);
          }
          (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                    (&PTR_PTR_7ff6ce7b06d8,param_1[0xe3],L"source\\Daemon.cpp",0x22d);
          param_1[0xe3] = 0;
          p_Var21 = (LPCRITICAL_SECTION)param_1[0xe4];
          if (p_Var21 != (LPCRITICAL_SECTION)0x0) {
            EnterCriticalSection(p_Var21);
            p_Var5 = p_Var21[1].DebugInfo;
            p_Var21[1].DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
            p_Var21[1].LockCount = 0;
            p_Var21[1].RecursionCount = 0;
            *(undefined4 *)&p_Var21[1].OwningThread = 0;
            LeaveCriticalSection(p_Var21);
            DelayedRelease_DrainNodes((longlong *)p_Var5);
            DeleteCriticalSection(p_Var21);
          }
          (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                    (&PTR_PTR_7ff6ce7b06d8,param_1[0xe4],L"source\\Daemon.cpp",0x22e);
          param_1[0xe4] = 0;
          *(undefined4 *)(param_1 + 4) = 1;
          lVar23 = param_1[2];
          if (lVar23 != 0) {
            EnterCriticalSection((LPCRITICAL_SECTION)(lVar23 + 0x30));
            *(undefined4 *)(lVar23 + 0x58) = 1;
            LeaveCriticalSection((LPCRITICAL_SECTION)(lVar23 + 0x30));
          }
          plVar4 = (longlong *)param_1[1];
          if (plVar4 != (longlong *)0x0) {
            (**(code **)(*plVar4 + 0x40))(plVar4,1);
          }
          lVar23 = *(longlong *)param_1[1];
          uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
          uVar17 = (**(code **)(*param_1 + 0x10))(param_1);
          (**(code **)(lVar23 + 0x48))
                    (param_1[1],1,L"[%s], stopped, daemon: %s, version: %s",uVar17,uVar16,plVar3);
          uVar16 = (**(code **)(*(longlong *)param_1[1] + 0x38))();
          return CONCAT71((int7)((ulonglong)uVar16 >> 8),1);
        }
        uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
        uVar17 = (**(code **)(*param_1 + 0x10))();
        LogWrite(0,(ushort *)L"source\\Daemon.cpp",0x20a,(ushort *)L"[%s], onStart fail, daemon: %s"
                 ,uVar17,uVar16);
        uVar15 = Log_FlushAndStop();
        goto LAB_7ff6ce721cd0;
      }
      uVar16 = (**(code **)(*param_1 + 0x20))(param_1);
      uVar17 = (**(code **)(*param_1 + 0x10))();
      fmt = L"[%s], network initialize error, daemon: %s";
      iVar8 = 0x203;
    }
    LogWrite(0,(ushort *)L"source\\Daemon.cpp",iVar8,(ushort *)fmt,uVar17,uVar16);
    lVar23 = DAT_7ff6ce7b77d0;
    uVar15 = extraout_RAX;
    if (DAT_7ff6ce7b77d0 != 0) {
      if (*(char *)(DAT_7ff6ce7b77d0 + 0x30) != '\0') {
        *(undefined1 *)(DAT_7ff6ce7b77d0 + 0x31) = 1;
        if (*(HANDLE *)(lVar23 + 0x38) != (HANDLE)0x0) {
          BVar11 = SetEvent(*(HANDLE *)(lVar23 + 0x38));
          uVar15 = CONCAT44(extraout_var,BVar11);
          lVar23 = DAT_7ff6ce7b77d0;
        }
      }
      *(undefined1 *)(lVar23 + 0x30) = 0;
    }
  }
LAB_7ff6ce721cd0:
  return uVar15 & 0xffffffffffffff00;
}



// ===== sub_21CF0  Daemon_RunAsService  size=171 =====

ulonglong Daemon_RunAsService(longlong *param_1)

{
  longlong lVar1;
  BOOL BVar2;
  DWORD DVar3;
  undefined4 extraout_var;
  undefined8 uVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  SERVICE_TABLE_ENTRYW local_28;
  undefined8 local_18;
  undefined8 local_10;
  
  local_28.lpServiceName = (LPWSTR)(**(code **)(*param_1 + 8))();
  local_28.lpServiceProc = WinServiceConsole_ServiceMain;
  local_18 = 0;
  local_10 = 0;
  BVar2 = StartServiceCtrlDispatcherW(&local_28);
  if (BVar2 == 0) {
    lVar1 = *(longlong *)param_1[1];
    DVar3 = GetLastError();
    uVar4 = (**(code **)(*param_1 + 0x20))(param_1);
    uVar5 = (**(code **)(*param_1 + 0x10))(param_1);
    uVar6 = (**(code **)(lVar1 + 0x48))
                      (param_1[1],0,L"[%s], service control dispatcher faild, daemon: %s, code: %s",
                       uVar5,uVar4,DVar3);
    return uVar6 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)(CONCAT44(extraout_var,BVar2) >> 8),1);
}



// ===== sub_21DA0  Daemon_ReadVersion  size=381 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void Daemon_ReadVersion(undefined2 *param_1,wchar_t *param_2,size_t param_3)

{
  LPVOID lpData;
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  longlong lVar4;
  DWORD DVar5;
  BOOL BVar6;
  ulonglong uVar7;
  undefined1 *puVar8;
  undefined8 uStack_4a0;
  undefined1 auStack_498 [32];
  uint auStack_478 [8];
  uint local_458 [2];
  LPVOID local_450;
  DWORD local_448 [4];
  WCHAR local_438 [512];
  ulonglong local_38;
  
  puVar8 = auStack_498;
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)local_458;
  if (param_2 != (wchar_t *)0x0) {
    uStack_4a0 = 0x7ff6ce721de8;
    DVar5 = GetModuleFileNameW((HMODULE)0x0,local_438,0x200);
    if (DVar5 == 0x200) {
      uStack_4a0 = 0x7ff6ce721e08;
      LogWrite(0,(ushort *)L"source\\Daemon.cpp",0x27e,(ushort *)L"== CRASH == ASSERT CRASH");
      uStack_4a0 = 0x7ff6ce721e20;
      Assert_FailW((ushort *)L"source\\Daemon.cpp",0x27e,(ushort *)L"== CRASH == ASSERT CRASH");
      uStack_4a0 = 0x7ff6ce721e38;
      Assert_FailA("source\\Daemon.cpp",0x27e,"");
    }
    uStack_4a0 = 0x7ff6ce721e46;
    DVar5 = GetFileVersionInfoSizeW(local_438,local_448);
    puVar8 = auStack_498;
    if (DVar5 != 0) {
      uVar7 = (ulonglong)DVar5 + 0xf;
      if (uVar7 <= DVar5) {
        uVar7 = 0xffffffffffffff0;
      }
      uStack_4a0 = 0x7ff6ce721e6d;
      lVar4 = -(uVar7 & 0xfffffffffffffff0);
      puVar8 = auStack_498 + lVar4;
      lpData = (LPVOID)((longlong)local_458 + lVar4);
      if (lpData != (LPVOID)0x0) {
        *(undefined8 *)(auStack_498 + lVar4 + -8) = 0x7ff6ce721e8d;
        BVar6 = GetFileVersionInfoW(local_438,0,DVar5,lpData);
        puVar8 = auStack_498 + lVar4;
        if (BVar6 != 0) {
          *(undefined8 *)(auStack_498 + lVar4 + -8) = 0x7ff6ce721ea9;
          BVar6 = VerQueryValueW(lpData,L"\\",&local_450,local_458);
          puVar8 = auStack_498 + lVar4;
          if (BVar6 != 0) {
            *param_1 = *(undefined2 *)((longlong)local_450 + 10);
            uVar1 = *(ushort *)((longlong)local_450 + 8);
            param_1[1] = uVar1;
            uVar2 = *(ushort *)((longlong)local_450 + 0xe);
            param_1[2] = uVar2;
            uVar3 = *(ushort *)((longlong)local_450 + 0xc);
            param_1[3] = uVar3;
            *(uint *)((longlong)auStack_478 + lVar4 + 0x10) = (uint)uVar3;
            *(uint *)((longlong)auStack_478 + lVar4 + 8) = (uint)uVar2;
            *(uint *)((longlong)auStack_478 + lVar4) = (uint)uVar1;
            *(undefined8 *)(auStack_498 + lVar4 + -8) = 0x7ff6ce721f00;
            swprintf_s(param_2,param_3,L"%d.%d.%d.%d");
            puVar8 = auStack_498 + lVar4;
          }
        }
      }
    }
  }
  *(undefined8 *)(puVar8 + -8) = 0x7ff6ce721f0f;
  return;
}



// ===== sub_21F20  Daemon_SetCwdToExeDir  size=209 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void Daemon_SetCwdToExeDir(void)

{
  undefined1 auStackY_ac8 [32];
  wchar_t local_a78 [8];
  wchar_t local_a68 [264];
  wchar_t local_858 [264];
  WCHAR local_648 [264];
  wchar_t local_438 [264];
  wchar_t local_228 [264];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_ac8;
  GetModuleFileNameW((HMODULE)0x0,local_648,0x104);
  _wsplitpath_s(local_648,local_a78,3,local_a68,0x104,local_228,0x104,local_438,0x104);
  swprintf_s(local_858,0x104,L"%s%s");
  SetCurrentDirectoryW(local_858);
  return;
}



// ===== sub_22000  Daemon_SelectNetworkAddresses  size=1138 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void Daemon_SelectNetworkAddresses(longlong *param_1)

{
  _struct_1249 hostlong;
  void *pvVar1;
  u_long uVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  char *_Dst;
  _struct_1249 _Var6;
  uint uVar7;
  wchar_t *lpWideCharStr;
  _struct_1249 *p_Var8;
  _struct_1249 _Var9;
  _struct_1249 in;
  longlong lVar10;
  ulonglong uVar11;
  bool bVar12;
  undefined1 uStack0000000000000000;
  undefined1 auStackY_f8 [32];
  uint local_c8 [4];
  _struct_1249 local_b8 [16];
  undefined4 auStack_78 [16];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_f8;
  _Var6.s_b1 = '\0';
  _Var6.s_b2 = '\0';
  _Var6.s_b3 = '\0';
  _Var6.s_b4 = '\0';
  local_c8[0] = 0x10;
  _Var9.s_b1 = '\0';
  _Var9.s_b2 = '\0';
  _Var9.s_b3 = '\0';
  _Var9.s_b4 = '\0';
  in.s_b1 = '\0';
  in.s_b2 = '\0';
  in.s_b3 = '\0';
  in.s_b4 = '\0';
  if (&uStack0000000000000000 != (undefined1 *)0xc8) {
    GetAllIpAddresses((LPCWSTR)(param_1 + 0x13),(int *)local_c8,(longlong)local_b8);
  }
  if (((char)param_1[0xe2] != '\0') && (iVar4 = 0, 0 < (int)local_c8[0])) {
    p_Var8 = local_b8;
    do {
      if ((*(uint *)(param_1 + 0xe0) & *(uint *)((longlong)param_1 + 0x704)) ==
          (*(uint *)((longlong)param_1 + 0x704) & (uint)*p_Var8)) {
        _Var6 = *p_Var8;
        break;
      }
      iVar4 = iVar4 + 1;
      p_Var8 = p_Var8 + 1;
    } while (iVar4 < (int)local_c8[0]);
  }
  if (*(char *)((longlong)param_1 + 0x711) != '\0') {
    iVar4 = 0;
    if ((int)local_c8[0] < 1) goto LAB_7ff6ce7222ed;
    p_Var8 = local_b8;
    do {
      if ((*(uint *)(param_1 + 0xe1) & *(uint *)((longlong)param_1 + 0x70c)) ==
          (*(uint *)((longlong)param_1 + 0x70c) & (uint)*p_Var8)) {
        _Var9 = *p_Var8;
        break;
      }
      iVar4 = iVar4 + 1;
      p_Var8 = p_Var8 + 1;
    } while (iVar4 < (int)local_c8[0]);
  }
  in = _Var9;
  if (0 < (int)local_c8[0]) {
    uVar11 = (ulonglong)local_c8[0];
    lVar10 = 0;
    _Var9 = in;
    do {
      hostlong = *(_struct_1249 *)(&local_b8[0].s_b1 + lVar10);
      uVar2 = htonl((u_long)hostlong);
      if ((((uVar2 & 0xff000000) == 0xa000000) ||
          (uVar2 = htonl((u_long)hostlong), (uVar2 & 0xfff00000) + 0x53f00000 < 0xf0001)) ||
         (uVar2 = htonl((u_long)hostlong), (uVar2 & 0xffff0000) == 0xc0a80000)) {
        if (((char)param_1[0xe2] == '\0') || (_Var6 == (_struct_1249)0x0)) {
          if (_Var6 != (_struct_1249)0x0) {
            uVar2 = htonl((u_long)_Var6);
            if ((uVar2 & 0xff000000) == 0xa000000) {
              uVar7 = 3;
            }
            else {
              uVar2 = htonl((u_long)_Var6);
              if ((uVar2 & 0xfff00000) + 0x53f00000 < 0xf0001) {
                uVar7 = 2;
              }
              else {
                uVar2 = htonl((u_long)_Var6);
                uVar7 = 0;
                if ((uVar2 & 0xffff0000) == 0xc0a80000) {
                  uVar7 = 1;
                }
              }
            }
            uVar2 = htonl((u_long)hostlong);
            if ((uVar2 & 0xff000000) == 0xa000000) {
              uVar5 = 3;
            }
            else {
              uVar2 = htonl((u_long)hostlong);
              if ((uVar2 & 0xfff00000) + 0x53f00000 < 0xf0001) {
                uVar5 = 2;
              }
              else {
                uVar2 = htonl((u_long)hostlong);
                uVar5 = 0;
                if ((uVar2 & 0xffff0000) == 0xc0a80000) {
                  uVar5 = 1;
                }
              }
            }
            if (uVar5 <= uVar7) goto LAB_7ff6ce7222d0;
          }
          _Var6 = hostlong;
        }
      }
      else {
        uVar2 = htonl((u_long)hostlong);
        if (((((uVar2 & 0xffff0000) != 0xa9fe0000) &&
             (uVar2 = htonl((u_long)hostlong), (uVar2 & 0xff000000) != 0x7f000000)) &&
            ((uVar2 = htonl((u_long)hostlong), (uVar2 & 0xf0000000) != 0xe0000000 &&
             (uVar2 = htonl((u_long)hostlong), (uVar2 & 0xf0000000) != 0xf0000000)))) &&
           (((*(char *)((longlong)param_1 + 0x711) == '\0' || (in == (_struct_1249)0x0)) &&
            (bVar12 = in == (_struct_1249)0x0, *(undefined4 *)((longlong)auStack_78 + lVar10) = 2,
            in = _Var9, bVar12)))) {
          in = hostlong;
          _Var9 = hostlong;
        }
      }
LAB_7ff6ce7222d0:
      lVar10 = lVar10 + 4;
      uVar11 = uVar11 - 1;
    } while (uVar11 != 0);
  }
LAB_7ff6ce7222ed:
  if (_Var6 == (_struct_1249)0x0) {
    (**(code **)(*param_1 + 0x10))();
    LogWrite(0,(ushort *)L"source\\Daemon.cpp",0x349,
             (ushort *)L"[%s], internal address is not found; set public address");
    if (in == (_struct_1249)0x0) {
      (**(code **)(*param_1 + 0x10))();
      LogWrite(0,(ushort *)L"source\\Daemon.cpp",0x34d,
               (ushort *)L"[%s], public address is not found");
    }
    *(_struct_1249 *)((longlong)param_1 + 0x2c4) = in;
  }
  else {
    *(_struct_1249 *)((longlong)param_1 + 0x2c4) = _Var6;
  }
  pvVar1 = ThreadLocalStoragePointer;
  *(_struct_1249 *)(param_1 + 0x53) = in;
  lVar10 = *(longlong *)pvVar1;
  lpWideCharStr = (wchar_t *)(lVar10 + 0x50);
  _Dst = (char *)(lVar10 + 0x30);
  *lpWideCharStr = L'\0';
  *_Dst = '\0';
  pcVar3 = inet_ntoa((in_addr)in);
  if (pcVar3 != (char *)0x0) {
    strcpy_s(_Dst,0x20,pcVar3);
  }
  if (_Dst != (char *)0x0) {
    *(undefined2 *)(lVar10 + 0x8e) = 0;
    MultiByteToWideChar(0,0,_Dst,-1,lpWideCharStr,0x1f);
  }
  wcsncpy((wchar_t *)((longlong)param_1 + 0x29c),lpWideCharStr,0x14);
  _Var6 = ((_union_1248 *)((longlong)param_1 + 0x2c4))->S_un_b;
  *lpWideCharStr = L'\0';
  *_Dst = '\0';
  pcVar3 = inet_ntoa((in_addr)_Var6);
  if (pcVar3 != (char *)0x0) {
    strcpy_s(_Dst,0x20,pcVar3);
  }
  if (_Dst != (char *)0x0) {
    *(undefined2 *)(lVar10 + 0x8e) = 0;
    MultiByteToWideChar(0,0,_Dst,-1,lpWideCharStr,0x1f);
  }
  wcsncpy((wchar_t *)(param_1 + 0x59),lpWideCharStr,0x14);
  return;
}



// ===== sub_22480  Daemon_TimerLoopSimple  size=334 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void Daemon_TimerLoopSimple(longlong param_1)

{
  longlong lVar1;
  __time64_t _Var2;
  __time64_t _Var3;
  ULONGLONG UVar4;
  DWORD DVar5;
  int iVar6;
  undefined1 auStack_68 [32];
  longlong local_48;
  tm local_40;
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_68;
  iVar6 = 1;
  local_48 = *(longlong *)(DAT_7ff6ce7b7990 + 0x48) + 600;
  _localtime64_s(&local_40,&local_48);
  local_40.tm_sec = 0;
  local_40.tm_min = 0;
  _Var2 = _mktime64(&local_40);
  do {
    _Var3 = _time64((__time64_t *)0x0);
    DVar5 = *(DWORD *)(*(longlong *)(param_1 + 0x720) + 0x48);
    if (((int)_Var2 - (int)_Var3) * 1000 < (int)DVar5) {
      _Var3 = _time64((__time64_t *)0x0);
      DVar5 = ((int)_Var2 - (int)_Var3) * 1000;
    }
    if (*(HANDLE *)(param_1 + 0x28) != (HANDLE)0x0) {
      DVar5 = WaitForSingleObject(*(HANDLE *)(param_1 + 0x28),DVar5);
      if (DVar5 == 0) {
        return;
      }
    }
    _Var3 = _time64((__time64_t *)0x0);
    *(__time64_t *)(*(longlong *)(param_1 + 0x18) + 0x18) = _Var3;
    DAT_7ff6ce7b79c8 = _Var3;
    UVar4 = GetTickCount64();
    DelayedRelease_Flush
              (*(LPCRITICAL_SECTION *)(param_1 + 0x720),
               (HANDLE)(UVar4 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38)));
    lVar1 = DAT_7ff6ce7b77d0;
    if (_Var2 <= _Var3) {
      iVar6 = iVar6 + -1;
      if (iVar6 == 0) {
        if ((DAT_7ff6ce7b77d0 != 0) && (*(char *)(DAT_7ff6ce7b77d0 + 0x30) != '\0')) {
          *(undefined1 *)(DAT_7ff6ce7b77d0 + 0x31) = 1;
          if (*(HANDLE *)(lVar1 + 0x38) != (HANDLE)0x0) {
            SetEvent(*(HANDLE *)(lVar1 + 0x38));
          }
        }
        iVar6 = 1;
      }
      _Var2 = _Var2 + 600;
    }
  } while( true );
}



// ===== sub_225D0  Daemon_TimerLoop  size=600 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void Daemon_TimerLoop(longlong *param_1,longlong param_2)

{
  longlong *plVar1;
  longlong lVar2;
  HANDLE CompletionPort;
  int iVar3;
  __time64_t _Var4;
  ULONGLONG UVar5;
  ULONGLONG UVar6;
  __time64_t _Var7;
  DWORD DVar8;
  longlong *dwCompletionKey;
  undefined8 uVar9;
  int iVar10;
  undefined1 auStack_c8 [32];
  undefined8 local_a8;
  DWORD local_a0;
  undefined8 local_98;
  longlong local_88;
  longlong *local_80;
  ULONGLONG local_78;
  HANDLE local_70;
  undefined1 local_68 [40];
  ulonglong local_40;
  
  local_40 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_c8;
  local_70 = *(HANDLE *)(param_2 + 0xd8);
  iVar10 = 1;
  local_88 = *(longlong *)(DAT_7ff6ce7b7990 + 0x48) + 600;
  local_80 = param_1;
  _localtime64_s((tm *)local_68,&local_88);
  local_68._0_4_ = 0;
  local_68._4_4_ = 0;
  _Var4 = _mktime64((tm *)local_68);
  iVar3 = (**(code **)(*param_1 + 0x28))(param_1);
  UVar5 = GetTickCount64();
  *(undefined4 *)(param_1 + 8) = 0;
  local_88 = (longlong)iVar3;
  do {
    UVar5 = UVar5 + local_88;
    local_78 = UVar5;
    UVar6 = GetTickCount64();
    DVar8 = (int)UVar5 - (int)UVar6;
    if ((int)DVar8 < 1) {
      local_a8 = (**(code **)(*param_1 + 0x10))(param_1);
      local_98 = 0;
      local_a0 = DVar8;
      LogWrite(1,(ushort *)L"source\\Daemon.cpp",0x3e0,
               (ushort *)
               L"[%s], no wait; wait interval is less than threshold, wait: %d, threshold: %d");
    }
    else if ((HANDLE)param_1[5] != (HANDLE)0x0) {
      DVar8 = WaitForSingleObject((HANDLE)param_1[5],DVar8);
      if (DVar8 == 0) {
        return;
      }
    }
    _Var7 = _time64((__time64_t *)0x0);
    *(__time64_t *)(param_1[3] + 0x18) = _Var7;
    DAT_7ff6ce7b79c8 = _Var7;
    UVar5 = GetTickCount64();
    DelayedRelease_Flush
              ((LPCRITICAL_SECTION)param_1[0xe4],
               (HANDLE)(UVar5 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38)));
    *(int *)(param_1 + 8) = (int)param_1[8] + 1;
    TimerQueue_Update(param_1[0xe3],(longlong)local_68);
    CompletionPort = local_70;
    dwCompletionKey = (longlong *)local_68._8_8_;
    uVar9 = local_68._16_8_;
    while (UVar5 = local_78, param_1 = local_80, lVar2 = DAT_7ff6ce7b77d0,
          dwCompletionKey != (longlong *)0x0) {
      dwCompletionKey[5] = 0;
      plVar1 = (longlong *)dwCompletionKey[4];
      dwCompletionKey[4] = 0;
      *(undefined4 *)(dwCompletionKey + 6) = 0xffffffff;
      if (plVar1 == (longlong *)0x0) {
        uVar9._0_4_ = 0;
        uVar9._4_4_ = 0;
      }
      local_68._16_8_ = uVar9;
      (**(code **)(*dwCompletionKey + 0x40))(dwCompletionKey);
      PostQueuedCompletionStatus(CompletionPort,0,(ULONG_PTR)dwCompletionKey,(LPOVERLAPPED)0x0);
      RefCnt_Release(dwCompletionKey,L"source\\Daemon.cpp",0x3fa);
      dwCompletionKey = plVar1;
    }
    local_68._8_8_ = dwCompletionKey;
    if (_Var4 <= _Var7) {
      iVar10 = iVar10 + -1;
      if (iVar10 == 0) {
        if ((DAT_7ff6ce7b77d0 != 0) && (*(char *)(DAT_7ff6ce7b77d0 + 0x30) != '\0')) {
          *(undefined1 *)(DAT_7ff6ce7b77d0 + 0x31) = 1;
          if (*(HANDLE *)(lVar2 + 0x38) != (HANDLE)0x0) {
            SetEvent(*(HANDLE *)(lVar2 + 0x38));
          }
        }
        iVar10 = 1;
      }
      _Var4 = _Var4 + 600;
    }
  } while( true );
}



// ===== sub_22830  Daemon_FormatPath  size=43 =====

void Daemon_FormatPath(wchar_t *param_1,wchar_t *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  vswprintf_s(param_1,0x208,param_2,(va_list)&local_res18);
  return;
}



// ===== sub_22C00  RefCntHistory_Add  size=155 =====

uint RefCntHistory_Add(uint *param_1,undefined2 param_2,undefined8 param_3,undefined4 param_4,
                      undefined1 param_5)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  DWORD DVar4;
  undefined8 *puVar5;
  
  uVar3 = *param_1;
  if ((uVar3 == 0) && (*(longlong *)(param_1 + 4) != 0)) {
    LOCK();
    puVar1 = param_1 + 1;
    uVar2 = *puVar1;
    *puVar1 = *puVar1 + 1;
    UNLOCK();
    uVar3 = uVar2 + 1;
    if ((0 < (int)uVar3) && ((int)uVar3 <= (int)param_1[2])) {
      puVar5 = (undefined8 *)((longlong)(int)uVar2 * 0x20 + *(longlong *)(param_1 + 4));
      *puVar5 = DAT_7ff6ce7b79c8;
      DVar4 = GetCurrentThreadId();
      puVar5[1] = param_3;
      *(DWORD *)((longlong)puVar5 + 0x14) = DVar4;
      *(undefined4 *)(puVar5 + 2) = param_4;
      *(undefined1 *)((longlong)puVar5 + 0x1a) = param_5;
      *(undefined2 *)(puVar5 + 3) = param_2;
      return 1;
    }
  }
  return uVar3 & 0xffffff00;
}


