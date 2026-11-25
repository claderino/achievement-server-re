// #### module: Memory.cpp   (4 functions) ####

// ===== sub_209B0  DaemonMain  size=1010 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void DaemonMain(int param_1,undefined8 *param_2,undefined8 param_3,wchar_t *param_4)

{
  code *pcVar1;
  int iVar2;
  int iVar3;
  HWND pHVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 uVar7;
  size_t _MaxCount;
  int iVar8;
  longlong lVar9;
  undefined1 auStack_298 [32];
  wchar_t *local_278;
  _SYSTEM_INFO local_268;
  WCHAR local_238 [264];
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_298;
  lVar9 = (longlong)param_1;
  GetSystemInfo(&local_268);
  _DAT_7ff6ce7b7640 = local_268.dwPageSize;
  DAT_7ff6ce7b763c = local_268.dwNumberOfProcessors;
  DAT_7ff6ce7b7638 = local_268.dwAllocationGranularity;
  CrashHandler_Init();
  if (DAT_7ff6ce7b7420 == (longlong *)0x0) {
    DAT_7ff6ce7b7420 = MemoryManager_Create(0);
  }
  else {
    local_278 = (wchar_t *)CONCAT44(local_278._4_4_,1);
    LogWrite(0,(ushort *)L"source\\Memory.cpp",0x39,
             (ushort *)L"== CRASH == [memory], already initialized memory manager, section: %d");
    param_4 = (wchar_t *)0x1;
    Assert_FailW((ushort *)L"source\\Memory.cpp",0x39,
                 (ushort *)L"== CRASH == [memory], already initialized memory manager, section: %d")
    ;
  }
  if (DAT_7ff6ce7b7428 == (longlong *)0x0) {
    DAT_7ff6ce7b7428 = MemoryManager_Create(2);
  }
  else {
    local_278 = (wchar_t *)CONCAT44(local_278._4_4_,2);
    LogWrite(0,(ushort *)L"source\\Memory.cpp",0x39,
             (ushort *)L"== CRASH == [memory], already initialized memory manager, section: %d");
    param_4 = (wchar_t *)&DAT_00000002;
    Assert_FailW((ushort *)L"source\\Memory.cpp",0x39,
                 (ushort *)L"== CRASH == [memory], already initialized memory manager, section: %d")
    ;
  }
  if (DAT_7ff6ce7b7990 == (longlong *)0x0) {
    param_4 = L"== CRASH == ASSERT CRASH";
    LogWrite(0,(ushort *)L"source\\Daemon.cpp",0xa5,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Daemon.cpp",0xa5,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Daemon.cpp",0xa5,"");
  }
  lVar6 = 1;
  if (1 < lVar9) {
    do {
      iVar2 = _wcsicmp((wchar_t *)param_2[lVar6],L"--version");
      if (iVar2 == 0) {
        uVar7 = (**(code **)(*DAT_7ff6ce7b7990 + 0x20))();
        wprintf(L"%s\n",uVar7);
        plVar5 = DAT_7ff6ce7b7990 + 0xb;
        uVar7 = (**(code **)(*DAT_7ff6ce7b7990 + 0x18))();
        local_278 = L"0.0.210.359";
        wprintf(L"%s %s %s / PlatformBinary server %s\n",uVar7,L"service",plVar5);
        (**(code **)(*DAT_7ff6ce7b7990 + 0x38))();
                    /* WARNING: Subroutine does not return */
        exit(0);
      }
      lVar6 = lVar6 + 1;
    } while (lVar6 < lVar9);
  }
  uVar7 = 0x104;
  GetModuleFileNameW((HMODULE)0x0,local_238,0x104);
  PathRemoveFileSpecW(local_238);
  PathAddBackslashW(local_238);
  Daemon_FormatPath((wchar_t *)(DAT_7ff6ce7b7990 + 0x5e),local_238,uVar7,param_4);
  pHVar4 = GetConsoleWindow();
  if (pHVar4 == (HWND)0x0) {
    DAT_7ff6ce7b7208 = 0;
  }
  else {
    iVar2 = 1;
    DAT_7ff6ce7b7208 = 2;
    lVar6 = 1;
    if (1 < lVar9) {
      iVar8 = 3;
      do {
        iVar3 = _wcsicmp((wchar_t *)param_2[lVar6],L"--help");
        if (iVar3 == 0) {
          PrintUsage(*param_2);
          pcVar1 = (code *)swi(3);
          (*pcVar1)();
          return;
        }
        iVar3 = _wcsicmp((wchar_t *)param_2[lVar6],L"--text");
        if (iVar3 == 0) {
          DAT_7ff6ce7b7208 = 1;
        }
        else {
          iVar3 = _wcsicmp((wchar_t *)param_2[lVar6],L"--window");
          if (iVar3 == 0) {
            DAT_7ff6ce7b7208 = 2;
          }
          else {
            iVar3 = _wcsicmp((wchar_t *)param_2[lVar6],L"--install");
            if ((iVar3 == 0) && (iVar8 < param_1)) {
              WinServiceConsole_Install((wchar_t *)param_2[(longlong)iVar2 + 1]);
                    /* WARNING: Subroutine does not return */
              exit(0);
            }
            iVar3 = _wcsicmp((wchar_t *)param_2[lVar6],L"--uninstall");
            if (iVar3 == 0) {
              WinServiceConsole_Uninstall((wchar_t *)param_2[(longlong)iVar2 + 1]);
                    /* WARNING: Subroutine does not return */
              exit(0);
            }
            _MaxCount = (size_t)DAT_7ff6ce7b06d0;
            iVar3 = _wcsnicmp((wchar_t *)param_2[lVar6],L"--conf",_MaxCount);
            if (iVar3 != 0) {
              PrintUsage(*param_2);
              pcVar1 = (code *)swi(3);
              (*pcVar1)();
              return;
            }
            Daemon_FormatPath((wchar_t *)(DAT_7ff6ce7b7990 + 0x5e),
                              (wchar_t *)(param_2[lVar6] + 2 + (longlong)DAT_7ff6ce7b06d0 * 2),
                              _MaxCount,param_4);
          }
        }
        lVar6 = lVar6 + 1;
        iVar2 = iVar2 + 1;
        iVar8 = iVar8 + 1;
      } while (lVar6 < lVar9);
    }
  }
  plVar5 = Daemon_CreateConsole();
  Daemon_Start(plVar5,DAT_7ff6ce7b7208 != 0);
  return;
}



// ===== sub_25360  MemoryManager_Create  size=116 =====

longlong * MemoryManager_Create(undefined8 param_1)

{
  longlong *plVar1;
  HANDLE pvVar2;
  
  plVar1 = (longlong *)
           (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                     (&PTR_PTR_7ff6ce7b06d8,0x10,L"source\\Memory.cpp");
  if (plVar1 == (longlong *)0x0) {
    plVar1 = (longlong *)0x0;
  }
  else {
    *plVar1 = (longlong)&PTR_FUN_7ff6ce792dd0;
    pvVar2 = HeapCreate(0,0,0);
    plVar1[1] = (longlong)pvVar2;
  }
  (**(code **)(*plVar1 + 8))(plVar1,param_1,0);
  return plVar1;
}



// ===== sub_253E0  LogNetwork_Create  size=164 =====

undefined8 * LogNetwork_Create(undefined8 *param_1)

{
  *param_1 = &PTR_ConsoleBase_dtor_7ff6ce790bf0;
  InitializeCriticalSectionAndSpinCount((LPCRITICAL_SECTION)(param_1 + 0x10),4000);
  *(undefined4 *)(param_1 + 1) = 0xffffffff;
  memset(param_1 + 2,0,0x60);
  param_1[0x16] = 0;
  param_1[0x15] = 0;
  param_1[0xe] = 0x101010101010101;
  *(undefined4 *)(param_1 + 0xf) = 0x1010101;
  *param_1 = &PTR_LogNetwork_Destroy_7ff6ce7911a8;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
  *(undefined4 *)(param_1 + 0x17) = 0;
  DAT_7ff6ce7b7a08 = param_1;
  memset(param_1 + 0x1d,0,0x80);
  return param_1;
}



// ===== sub_25490  LogNetwork_Destroy  size=84 =====

undefined8 * LogNetwork_Destroy(undefined8 *param_1)

{
  *param_1 = &PTR_LogNetwork_Destroy_7ff6ce7911a8;
  LogNetwork_ReleaseConnections();
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
  *param_1 = &PTR_ConsoleBase_dtor_7ff6ce790bf0;
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  return param_1;
}


