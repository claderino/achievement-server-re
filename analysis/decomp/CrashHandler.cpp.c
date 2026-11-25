// #### module: CrashHandler.cpp   (11 functions) ####

// ===== sub_1E200  CrashHandler_CreateDirs  size=373 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void CrashHandler_CreateDirs(wchar_t *param_1)

{
  wchar_t wVar1;
  int iVar2;
  longlong lVar3;
  ulonglong uVar4;
  wchar_t *pwVar5;
  undefined1 auStackY_8b8 [32];
  wchar_t local_868 [8];
  wchar_t local_858 [263];
  wchar_t awStack_64a [265];
  wchar_t local_438 [264];
  wchar_t local_228 [264];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_8b8;
  _wsplitpath_s(param_1,local_868,3,awStack_64a + 1,0x104,local_228,0x104,local_438,0x104);
  lVar3 = -1;
  pwVar5 = local_868;
  do {
    if (lVar3 == 0) break;
    lVar3 = lVar3 + -1;
    wVar1 = *pwVar5;
    pwVar5 = pwVar5 + 1;
  } while (wVar1 != L'\0');
  if (lVar3 == -2) {
    GetCurrentDirectoryW(0x104,local_858);
    uVar4 = 0xffffffffffffffff;
    pwVar5 = local_858;
    do {
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      wVar1 = *pwVar5;
      pwVar5 = pwVar5 + 1;
    } while (wVar1 != L'\0');
    wcsncat(local_858,L"\\",0x104 - (~uVar4 - 1));
    uVar4 = 0xffffffffffffffff;
    pwVar5 = local_858;
    do {
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      wVar1 = *pwVar5;
      pwVar5 = pwVar5 + 1;
    } while (wVar1 != L'\0');
    wcsncat(local_858,u_D__log_AchievementDaemon_fatal__7ff6ce7b7210,0x104 - (~uVar4 - 1));
    CrashHandler_CreateDirs(local_858);
  }
  else {
    lVar3 = -1;
    pwVar5 = awStack_64a;
    do {
      pwVar5 = pwVar5 + 1;
      if (lVar3 == 0) break;
      lVar3 = lVar3 + -1;
    } while (*pwVar5 != L'\0');
    iVar2 = ~(uint)lVar3 - 1;
    if (1 < iVar2) {
      awStack_64a[iVar2] = L'\0';
      Session_FormatWide(local_858,0x104,L"%s%s",local_868);
      CrashHandler_CreateDirs(local_858);
      CreateDirectoryW(local_858,(LPSECURITY_ATTRIBUTES)0x0);
    }
  }
  return;
}



// ===== sub_1E380  CrashHandler_ExceptionName  size=301 =====

char * CrashHandler_ExceptionName(uint param_1)

{
  if (param_1 < 0xc0000006) {
    if (param_1 == 0xc0000005) {
      return "ACCESS_VIOLATION";
    }
    if (param_1 == 0x80000001) {
      return "GUARD_PAGE";
    }
    if (param_1 == 0x80000002) {
      return "DATATYPE_MISALIGNMENT";
    }
    if (param_1 == 0x80000003) {
      return "BREAKPOINT";
    }
    if (param_1 == 0x80000004) {
      return "SINGLE_STEP";
    }
  }
  else if (param_1 < 0xc0010000) {
    if (param_1 == 0xc000ffff) {
      return "USER_ASSERT_FAILED";
    }
    switch(param_1) {
    case 0xc0000006:
      return "IN_PAGE_ERROR";
    case 0xc0000008:
      return "INVALID_HANDLE";
    case 0xc000001d:
      return "ILLEGAL_INSTRUCTION";
    case 0xc0000025:
      return "NONCONTINUABLE_EXCEPTION";
    case 0xc0000026:
      return "INVALID_DISPOSITION";
    case 0xc000008c:
      return "ARRAY_BOUNDS_EXCEEDED";
    case 0xc000008d:
      return "FLT_DENORMAL_OPERAND";
    case 0xc000008e:
      return "FLT_DIVIDE_BY_ZERO";
    case 0xc000008f:
      return "FLT_INEXACT_RESULT";
    case 0xc0000090:
      return "FLT_INVALID_OPERATION";
    case 0xc0000091:
      return "FLT_OVERFLOW";
    case 0xc0000092:
      return "FLT_STACK_CHECK";
    case 0xc0000093:
      return "FLT_UNDERFLOW";
    case 0xc0000094:
      return "INT_DIVIDE_BY_ZERO";
    case 0xc0000095:
      return "INT_OVERFLOW";
    case 0xc0000096:
      return "PRIV_INSTRUCTION";
    case 0xc00000fd:
      return "STACK_OVERFLOW";
    }
  }
  return "?";
}



// ===== sub_1E5F0  CrashHandler_WriteRegisters  size=427 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void CrashHandler_WriteRegisters(HANDLE param_1)

{
  DWORD DVar1;
  undefined1 auStackY_8d8 [32];
  DWORD local_828 [4];
  char local_818 [2048];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_8d8;
  DVar1 = sprintf_s(local_818,0x800,"\r\n\r\nRegisters:\r\n");
  if (DVar1 != 0) {
    WriteFile(param_1,local_818,DVar1,local_828,(LPOVERLAPPED)0x0);
  }
  DVar1 = sprintf_s(local_818,0x800,
                    "RAX=%016I64X  RBX=%016I64X  RCX=%016I64X  RDX=%016I64X\r\nRSI=%016I64X  RDI=%016I64X  RBP=%016I64X  RSP=%016I64X\r\nRIP=%016I64X  FLG=%016X   R8=%016I64X   R9=%016I64X\r\nR10=%016I64X  R11=%016I64X  R12=%016I64X  R13=%016I64X\r\nR14=%016I64X  R15=%016I64X\r\n"
                   );
  if (DVar1 != 0) {
    WriteFile(param_1,local_818,DVar1,local_828,(LPOVERLAPPED)0x0);
  }
  return;
}



// ===== sub_1E7A0  CrashHandler_LoadDbgHelp  size=411 =====

bool CrashHandler_LoadDbgHelp(uint *param_1,LPCWSTR param_2)

{
  uint uVar1;
  int iVar2;
  HMODULE pHVar3;
  FARPROC pFVar4;
  HANDLE pvVar5;
  
  pHVar3 = LoadLibraryW(L"dbghelp.dll");
  *(HMODULE *)(param_1 + 2) = pHVar3;
  if (pHVar3 != (HMODULE)0x0) {
    pFVar4 = GetProcAddress(pHVar3,"SymInitialize");
    pHVar3 = *(HMODULE *)(param_1 + 2);
    *(FARPROC *)(param_1 + 4) = pFVar4;
    if (pFVar4 != (FARPROC)0x0) {
      pFVar4 = GetProcAddress(pHVar3,"SymCleanup");
      pHVar3 = *(HMODULE *)(param_1 + 2);
      *(FARPROC *)(param_1 + 6) = pFVar4;
      if (pFVar4 != (FARPROC)0x0) {
        pFVar4 = GetProcAddress(pHVar3,"StackWalk64");
        pHVar3 = *(HMODULE *)(param_1 + 2);
        *(FARPROC *)(param_1 + 8) = pFVar4;
        if (pFVar4 != (FARPROC)0x0) {
          pFVar4 = GetProcAddress(pHVar3,"SymFunctionTableAccess64");
          pHVar3 = *(HMODULE *)(param_1 + 2);
          *(FARPROC *)(param_1 + 10) = pFVar4;
          if (pFVar4 != (FARPROC)0x0) {
            pFVar4 = GetProcAddress(pHVar3,"SymGetModuleBase64");
            pHVar3 = *(HMODULE *)(param_1 + 2);
            *(FARPROC *)(param_1 + 0xc) = pFVar4;
            if (pFVar4 != (FARPROC)0x0) {
              pFVar4 = GetProcAddress(pHVar3,"SymGetSymFromAddr64");
              pHVar3 = *(HMODULE *)(param_1 + 2);
              *(FARPROC *)(param_1 + 0xe) = pFVar4;
              if (pFVar4 != (FARPROC)0x0) {
                pFVar4 = GetProcAddress(pHVar3,"SymGetLineFromAddr64");
                pHVar3 = *(HMODULE *)(param_1 + 2);
                *(FARPROC *)(param_1 + 0x10) = pFVar4;
                if (pFVar4 != (FARPROC)0x0) {
                  pFVar4 = GetProcAddress(pHVar3,"SymGetOptions");
                  pHVar3 = *(HMODULE *)(param_1 + 2);
                  *(FARPROC *)(param_1 + 0x12) = pFVar4;
                  if (pFVar4 != (FARPROC)0x0) {
                    pFVar4 = GetProcAddress(pHVar3,"SymSetOptions");
                    pHVar3 = *(HMODULE *)(param_1 + 2);
                    *(FARPROC *)(param_1 + 0x14) = pFVar4;
                    if (pFVar4 != (FARPROC)0x0) {
                      pFVar4 = GetProcAddress(pHVar3,"MiniDumpWriteDump");
                      *(FARPROC *)(param_1 + 0x16) = pFVar4;
                      if (pFVar4 != (FARPROC)0x0) {
                        uVar1 = (**(code **)(param_1 + 0x12))();
                        *param_1 = uVar1 | 0x14;
                        (**(code **)(param_1 + 0x14))(uVar1 | 0x14);
                        SetCurrentDirectoryW(param_2);
                        pvVar5 = GetCurrentProcess();
                        iVar2 = (**(code **)(param_1 + 4))(pvVar5,0,1);
                        return iVar2 != 0;
                      }
                      pHVar3 = *(HMODULE *)(param_1 + 2);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    FreeLibrary(pHVar3);
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return false;
}



// ===== sub_1E940  CrashHandler_WriteCallStacks  size=917 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void CrashHandler_WriteCallStacks(HANDLE param_1,longlong param_2,longlong param_3)

{
  DWORD DVar1;
  int iVar2;
  HANDLE pvVar3;
  HANDLE pvVar4;
  longlong lVar5;
  undefined1 auStackY_bf8 [32];
  DWORD local_ba8;
  int local_ba4;
  undefined8 local_ba0;
  undefined8 local_b98;
  undefined8 local_b90;
  undefined8 local_b88;
  undefined8 local_b80;
  longlong local_b78 [2];
  undefined8 local_b68;
  undefined4 local_b5c;
  longlong local_b48;
  undefined4 local_b3c;
  undefined8 local_b38;
  undefined4 local_b2c;
  undefined4 local_a58 [6];
  undefined4 local_a40;
  char local_838 [2048];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_bf8;
  lVar5 = *(longlong *)(param_3 + 8);
  memset(&local_b68,0,0x108);
  local_b68 = *(undefined8 *)(lVar5 + 0xf8);
  local_b5c = 3;
  local_b38 = *(undefined8 *)(lVar5 + 0x98);
  local_b2c = 3;
  local_b48 = *(longlong *)(lVar5 + 0xa0);
  local_b3c = 3;
  DVar1 = sprintf_s(local_838,0x800,"\r\n\r\nCall Stacks:\r\n");
  if (DVar1 != 0) {
    WriteFile(param_1,local_838,DVar1,&local_ba8,(LPOVERLAPPED)0x0);
  }
  pvVar3 = GetCurrentProcess();
  pvVar4 = GetCurrentThread();
  iVar2 = (**(code **)(param_2 + 0x20))(0x8664,pvVar3,pvVar4,&local_b68);
  while (((iVar2 != 0 && (local_b48 != 0)) &&
         (lVar5 = (**(code **)(param_2 + 0x30))(pvVar3,local_b68), lVar5 != 0))) {
    DVar1 = sprintf_s(local_838,0x800,"0x%016I64X");
    if (DVar1 != 0) {
      WriteFile(param_1,local_838,DVar1,&local_ba8,(LPOVERLAPPED)0x0);
    }
    local_a58[0] = 0x220;
    local_a40 = 0x200;
    iVar2 = (**(code **)(param_2 + 0x38))(pvVar3,local_b68,local_b78,local_a58);
    if (iVar2 != 0) {
      if (local_b78[0] == 0) {
        DVar1 = sprintf_s(local_838,0x800,"  %s");
      }
      else {
        DVar1 = sprintf_s(local_838,0x800,"  %s() + %I64d byte(s)");
      }
      if (DVar1 != 0) {
        WriteFile(param_1,local_838,DVar1,&local_ba8,(LPOVERLAPPED)0x0);
      }
    }
    DVar1 = sprintf_s(local_838,0x800,"\r\n\t[0x%016I64X 0x%016I64X 0x%016I64X 0x%016I64X]");
    if (DVar1 != 0) {
      WriteFile(param_1,local_838,DVar1,&local_ba8,(LPOVERLAPPED)0x0);
    }
    local_b98 = 0;
    local_b90 = 0;
    local_b88 = 0;
    local_b80 = 0;
    local_ba0 = 0x28;
    iVar2 = (**(code **)(param_2 + 0x40))(pvVar3,local_b68,&local_ba4,&local_ba0);
    if (iVar2 != 0) {
      if (local_ba4 == 0) {
        DVar1 = sprintf_s(local_838,0x800,"\r\n\t{%s, line %d}");
      }
      else {
        DVar1 = sprintf_s(local_838,0x800,"\r\n\t{%s, line %d + %d byte(s)}");
      }
      if (DVar1 != 0) {
        WriteFile(param_1,local_838,DVar1,&local_ba8,(LPOVERLAPPED)0x0);
      }
    }
    DVar1 = sprintf_s(local_838,0x800,"\r\n\r\n");
    if (DVar1 != 0) {
      WriteFile(param_1,local_838,DVar1,&local_ba8,(LPOVERLAPPED)0x0);
    }
    pvVar4 = GetCurrentThread();
    iVar2 = (**(code **)(param_2 + 0x20))(0x8664,pvVar3,pvVar4,&local_b68);
  }
  return;
}



// ===== sub_1ECE0  CrashHandler_Create  size=128 =====

undefined8 * CrashHandler_Create(undefined8 *param_1)

{
  bool bVar1;
  
  bVar1 = DAT_7ff6ce7b7808 != (undefined8 *)0x0;
  *param_1 = &PTR_CrashHandler_Destroy_7ff6ce78f218;
  if (bVar1) {
    LogWrite(0,(ushort *)L"source\\CrashHandler.cpp",0x1cd,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\CrashHandler.cpp",0x1cd,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\CrashHandler.cpp",0x1cd,"");
  }
  DAT_7ff6ce7b7808 = param_1;
  param_1[1] = 0;
  return param_1;
}



// ===== sub_1ED60  CrashHandler_Destroy  size=81 =====

undefined8 * CrashHandler_Destroy(undefined8 *param_1)

{
  *param_1 = &PTR_CrashHandler_Destroy_7ff6ce78f218;
  if (DAT_7ff6ce7b7808 != 0) {
    if (*(LPTOP_LEVEL_EXCEPTION_FILTER *)(DAT_7ff6ce7b7808 + 8) != (LPTOP_LEVEL_EXCEPTION_FILTER)0x0
       ) {
      SetUnhandledExceptionFilter(*(LPTOP_LEVEL_EXCEPTION_FILTER *)(DAT_7ff6ce7b7808 + 8));
      *(undefined8 *)(DAT_7ff6ce7b7808 + 8) = 0;
    }
    DAT_7ff6ce7b7808 = 0;
  }
  return param_1;
}



// ===== sub_1EDC0  CrashHandler_Init  size=221 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 CrashHandler_Init(void)

{
  longlong lVar1;
  HANDLE hHeap;
  LPTOP_LEVEL_EXCEPTION_FILTER pPVar2;
  undefined8 uVar3;
  undefined1 auStack_268 [32];
  undefined8 *local_248;
  undefined8 *local_240;
  undefined8 local_238;
  WCHAR local_228 [264];
  ulonglong local_18;
  
  local_238 = 0xfffffffffffffffe;
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_268;
  hHeap = GetProcessHeap();
  local_248 = HeapAlloc(hHeap,0,0x228);
  local_240 = local_248;
  if (local_248 != (undefined8 *)0x0) {
    CrashHandler_Create(local_248);
  }
  lVar1 = DAT_7ff6ce7b7808;
  *(undefined4 *)(DAT_7ff6ce7b7808 + 0x218) = 3;
  *(undefined4 *)(lVar1 + 0x21c) = 5;
  *(undefined1 *)(lVar1 + 0x220) = 1;
  pPVar2 = SetUnhandledExceptionFilter(CrashHelper_TailJump);
  *(LPTOP_LEVEL_EXCEPTION_FILTER *)(DAT_7ff6ce7b7808 + 8) = pPVar2;
  GetCurrentDirectoryW(0x104,local_228);
  wcsncpy((wchar_t *)(DAT_7ff6ce7b7808 + 0x10),local_228,0x104);
  uVar3 = CrashHandler_SetLogPath(L".\\log\\");
  return CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
}



// ===== sub_1EEA0  CrashHandler_SetLogPath  size=435 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Type propagation algorithm not settling */

void CrashHandler_SetLogPath(wchar_t *param_1)

{
  wchar_t wVar1;
  DWORD DVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  wchar_t *pwVar5;
  undefined1 auStack_498 [32];
  wchar_t *local_478;
  longlong local_468;
  tm local_460;
  short sStack_43a;
  wchar_t local_438 [264];
  wchar_t local_228 [264];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_498;
  wcsncpy(local_438,param_1,0x104);
  uVar4 = 0xffffffffffffffff;
  pwVar5 = local_438;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    wVar1 = *pwVar5;
    pwVar5 = pwVar5 + 1;
  } while (wVar1 != L'\0');
  if (*(short *)((longlong)local_438 + (~uVar4 - 2) * 2) != 0x5c) {
    wcsncat(local_438,L"\\",0x104 - (~uVar4 - 1));
  }
  uVar4 = 0xffffffffffffffff;
  pwVar5 = local_438;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    wVar1 = *pwVar5;
    pwVar5 = pwVar5 + 1;
  } while (wVar1 != L'\0');
  wcsncat(local_438,L"fatal\\",0x104 - (~uVar4 - 1));
  wcsncpy(u_D__log_AchievementDaemon_fatal__7ff6ce7b7210,local_438,0x104);
  local_468 = DAT_7ff6ce7b7990[9];
  _localtime64_s(&local_460,&local_468);
  uVar3 = (**(code **)(*DAT_7ff6ce7b7990 + 0x10))();
  Session_FormatWide(local_228,0x104,L"%s(",uVar3);
  uVar4 = 0xffffffffffffffff;
  pwVar5 = local_228;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    wVar1 = *pwVar5;
    pwVar5 = pwVar5 + 1;
  } while (wVar1 != L'\0');
  wcsftime(local_228 + (~uVar4 - 1),0x104 - (~uVar4 - 1),L"%Y%m%d-%H%M%S",&local_460);
  uVar4 = 0xffffffffffffffff;
  pwVar5 = local_228;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    wVar1 = *pwVar5;
    pwVar5 = pwVar5 + 1;
  } while (wVar1 != L'\0');
  DVar2 = GetCurrentProcessId();
  Session_FormatWide(local_228 + (~uVar4 - 1),0x104 - (~uVar4 - 1),L",%d),",(ulonglong)DVar2);
  local_478 = local_228;
  Session_FormatWide(u_D__log_AchievementDaemon_fatal_a_7ff6ce7b7430,0x104,L"%s%s",local_438);
  return;
}



// ===== sub_1F060  Assert_FailA  size=162  [varargs] =====

void Assert_FailA(char *file,int line,char *msg,...)

{
  HANDLE hHeap;
  undefined8 in_R9;
  undefined8 local_res20;
  undefined8 *local_28 [3];
  
  local_res20 = in_R9;
  hHeap = GetProcessHeap();
  local_28[0] = HeapAlloc(hHeap,0,0x2010);
  *local_28[0] = file;
  *(int *)(local_28[0] + 1) = line;
  _vswprintf_c_l((wchar_t *)((longlong)local_28[0] + 0xc),0x1000,(wchar_t *)msg,(_locale_t)0x0,
                 (va_list)&local_res20);
  RaiseException(0xc000ffff,1,1,(ULONG_PTR *)local_28);
  if (*(HANDLE *)(DAT_7ff6ce7b7990 + 0x28) != (HANDLE)0x0) {
    SetEvent(*(HANDLE *)(DAT_7ff6ce7b7990 + 0x28));
  }
  Sleep(1000);
  return;
}



// ===== sub_1F110  CrashHandler_Filter  size=2470 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 CrashHandler_Filter(undefined8 *param_1)

{
  wchar_t wVar1;
  uint *puVar2;
  longlong *plVar3;
  LPCVOID lpAddress;
  longlong lVar4;
  PVOID pvVar5;
  bool bVar6;
  DWORD DVar7;
  int iVar8;
  HANDLE pvVar9;
  HANDLE pvVar10;
  SIZE_T SVar11;
  uint uVar12;
  ulonglong uVar13;
  longlong lVar14;
  wchar_t *pwVar15;
  size_t sVar16;
  ulonglong uVar17;
  undefined1 auStackY_1308 [32];
  DWORD local_12c8;
  uint local_12c4;
  int local_12c0 [2];
  DWORD local_12b8;
  undefined8 *local_12b4;
  undefined4 local_12ac;
  _MEMORY_BASIC_INFORMATION local_12a8;
  longlong local_1278;
  __time64_t local_1270;
  uint local_1268 [2];
  HMODULE local_1260;
  code *local_1250;
  code *local_1230;
  code *local_1228;
  code *local_1210;
  longlong local_1208;
  tm local_1200;
  CHAR local_11d8 [258];
  undefined2 local_10d6;
  int local_10d4;
  longlong local_10d0;
  char local_10c8 [64];
  wchar_t local_1088 [264];
  WCHAR local_e78 [12];
  undefined4 local_e60;
  char local_c58 [2048];
  wchar_t local_458 [264];
  wchar_t local_248 [264];
  ulonglong local_38;
  undefined8 local_30;
  
  lVar4 = DAT_7ff6ce7b7808;
  local_30 = 0x7ff6ce71f12d;
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_1308;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf8c0);
  if (*(LPTOP_LEVEL_EXCEPTION_FILTER *)(lVar4 + 8) != (LPTOP_LEVEL_EXCEPTION_FILTER)0x0) {
    SetUnhandledExceptionFilter(*(LPTOP_LEVEL_EXCEPTION_FILTER *)(lVar4 + 8));
    *(undefined8 *)(lVar4 + 8) = 0;
  }
  Log_SignalFlush();
  if (*(int *)*param_1 == -0x3fffff03) {
    OutputDebugStringW(L"***************************************\n");
    OutputDebugStringW(L"** EXCEPTION_STACK_OVERFLOW occurred **\n");
    OutputDebugStringW(L"***************************************\n");
  }
  puVar2 = (uint *)*param_1;
  local_1270 = _time64((__time64_t *)0x0);
  local_12b8 = GetCurrentThreadId();
  local_12ac = 0;
  local_12b4 = param_1;
  _localtime64_s(&local_1200,&local_1270);
  if (*(longlong *)(*(longlong *)ThreadLocalStoragePointer + 0x28) == 0) {
    GetCurrentThreadId();
    swprintf_s(local_1088,0x104,L"%sMain(%d)");
  }
  else {
    plVar3 = *(longlong **)(*(longlong *)ThreadLocalStoragePointer + 0x28);
    GetCurrentThreadId();
    (**(code **)(*plVar3 + 0x10))(plVar3);
    swprintf_s(local_1088,0x104,L"%s%s(%d)");
  }
  uVar13 = 0xffffffffffffffff;
  pwVar15 = local_1088;
  do {
    if (uVar13 == 0) break;
    uVar13 = uVar13 - 1;
    wVar1 = *pwVar15;
    pwVar15 = pwVar15 + 1;
  } while (wVar1 != L'\0');
  wcsftime(local_1088 + (~uVar13 - 1),0x104 - (~uVar13 - 1),L",%Y%m%d-%H%M%S",&local_1200);
  uVar13 = 0xffffffffffffffff;
  pwVar15 = local_1088;
  do {
    if (uVar13 == 0) break;
    uVar13 = uVar13 - 1;
    wVar1 = *pwVar15;
    pwVar15 = pwVar15 + 1;
  } while (wVar1 != L'\0');
  sVar16 = ~uVar13 - 1;
  wcsncpy(local_248,local_1088,~uVar13 - 1);
  local_248[sVar16] = L'\0';
  wcsncpy(local_458,local_1088,sVar16);
  local_458[sVar16] = L'\0';
  sVar16 = 0x104 - sVar16;
  wcsncat(local_1088,L".log",sVar16);
  wcsncat(local_248,L",tiny.dmp",sVar16);
  wcsncat(local_458,L".dmp",sVar16);
  strftime(local_10c8,0x40,"%Y/%m/%d %H:%M:%S",&local_1200);
  memset(local_1268,0,0x60);
  CrashHandler_CreateDirs(u_D__log_AchievementDaemon_fatal__7ff6ce7b7210);
  if (((local_1260 != (HMODULE)0x0) ||
      (bVar6 = CrashHandler_LoadDbgHelp(local_1268,(LPCWSTR)(lVar4 + 0x10)), bVar6)) &&
     ((*(byte *)(lVar4 + 0x218) & 4) != 0)) {
    if (((*(byte *)(lVar4 + 0x21c) & 2) != 0) &&
       (pvVar9 = CreateFileW(local_248,0xc0000000,0,(LPSECURITY_ATTRIBUTES)0x0,2,0x80,(HANDLE)0x0),
       pvVar9 != (HANDLE)0xffffffffffffffff)) {
      DVar7 = GetCurrentProcessId();
      pvVar10 = GetCurrentProcess();
      (*local_1210)(pvVar10,DVar7,pvVar9,1);
      CloseHandle(pvVar9);
    }
    pvVar9 = CreateFileW(local_458,0xc0000000,0,(LPSECURITY_ATTRIBUTES)0x0,2,0x80,(HANDLE)0x0);
    if (pvVar9 != (HANDLE)0xffffffffffffffff) {
      DVar7 = GetCurrentProcessId();
      pvVar10 = GetCurrentProcess();
      (*local_1210)(pvVar10,DVar7,pvVar9,*(undefined4 *)(lVar4 + 0x21c));
      CloseHandle(pvVar9);
    }
  }
  pvVar9 = CreateFileW(local_1088,0x40000000,0,(LPSECURITY_ATTRIBUTES)0x0,4,0x80000000,(HANDLE)0x0);
  if (pvVar9 == (HANDLE)0xffffffffffffffff) goto LAB_7ff6ce71fa52;
  DVar7 = sprintf_s(local_c58,0x800,"Time: %s\r\n");
  if (DVar7 != 0) {
    WriteFile(pvVar9,local_c58,DVar7,&local_12c8,(LPOVERLAPPED)0x0);
  }
  CrashHandler_ExceptionName(*puVar2);
  DVar7 = sprintf_s(local_c58,0x800,"Code: %s [%08X]\r\n");
  if (DVar7 != 0) {
    WriteFile(pvVar9,local_c58,DVar7,&local_12c8,(LPOVERLAPPED)0x0);
  }
  lpAddress = *(LPCVOID *)(puVar2 + 4);
  SVar11 = VirtualQuery(lpAddress,&local_12a8,0x30);
  pvVar5 = local_12a8.AllocationBase;
  if ((SVar11 != 0) &&
     (DVar7 = GetModuleFileNameW(local_12a8.AllocationBase,local_e78,0x104), DVar7 != 0)) {
    local_10d6 = 0;
    WideCharToMultiByte(0,0,local_e78,-1,local_11d8,0x103,(LPCSTR)0x0,(LPBOOL)0x0);
    iVar8 = ((HMODULE)((longlong)pvVar5 + 0x3c))->unused;
    lVar14 = (longlong)&((HMODULE)((longlong)pvVar5 + 0x18))->unused +
             (longlong)iVar8 +
             (ulonglong)
             *(ushort *)((longlong)&((HMODULE)((longlong)pvVar5 + 0x14))->unused + (longlong)iVar8);
    uVar13 = (longlong)lpAddress - (longlong)pvVar5;
    for (local_12c4 = 0;
        local_12c4 <
        *(ushort *)((longlong)&((HMODULE)((longlong)pvVar5 + 4))->unused + (longlong)iVar8 + 2);
        local_12c4 = local_12c4 + 1) {
      uVar17 = (ulonglong)*(uint *)(lVar14 + 0xc);
      uVar12 = *(uint *)(lVar14 + 8);
      if (*(uint *)(lVar14 + 8) < *(uint *)(lVar14 + 0x10)) {
        uVar12 = *(uint *)(lVar14 + 0x10);
      }
      if ((uVar17 <= uVar13) && (uVar13 <= uVar12 + uVar17)) {
        local_10d4 = local_12c4 + 1;
        local_10d0 = uVar13 - uVar17;
        break;
      }
      lVar14 = lVar14 + 0x28;
      local_1208 = lVar14;
    }
  }
  DVar7 = sprintf_s(local_c58,0x800,"Address: %016p %s [%04X:%016I64X]\r\n");
  if (DVar7 != 0) {
    WriteFile(pvVar9,local_c58,DVar7,&local_12c8,(LPOVERLAPPED)0x0);
  }
  if ((*puVar2 == 0xc000ffff) && (puVar2[6] != 0)) {
    DVar7 = sprintf_s(local_c58,0x800,"Assert Failed: %s, %d\r\n");
    if (DVar7 != 0) {
      WriteFile(pvVar9,local_c58,DVar7,&local_12c8,(LPOVERLAPPED)0x0);
    }
    DVar7 = sprintf_s(local_c58,0x800,"Assert Description: %S\r\n");
LAB_7ff6ce71f9d5:
    if (DVar7 != 0) {
      WriteFile(pvVar9,local_c58,DVar7,&local_12c8,(LPOVERLAPPED)0x0);
    }
  }
  else {
    local_e78[0] = L'Ƞ';
    local_e78[1] = L'\0';
    local_e60 = 0x200;
    local_12a8.AllocationBase = (HMODULE)0x0;
    local_12a8.AllocationProtect = 0;
    local_12a8._20_4_ = 0;
    local_12a8.RegionSize = 0;
    local_12a8.State = 0;
    local_12a8.Protect = 0;
    local_12a8.BaseAddress = (PVOID)0x28;
    DVar7 = sprintf_s(local_c58,0x800,"Crashed at ");
    if (DVar7 != 0) {
      WriteFile(pvVar9,local_c58,DVar7,&local_12c8,(LPOVERLAPPED)0x0);
    }
    if ((local_1260 != (HMODULE)0x0) ||
       (bVar6 = CrashHandler_LoadDbgHelp(local_1268,(LPCWSTR)(lVar4 + 0x10)), bVar6)) {
      pvVar10 = GetCurrentProcess();
      iVar8 = (*local_1230)(pvVar10,*(undefined8 *)(puVar2 + 4),&local_1278,local_e78);
      if (iVar8 != 0) {
        if (local_1278 == 0) {
          DVar7 = sprintf_s(local_c58,0x800,"%s");
        }
        else {
          DVar7 = sprintf_s(local_c58,0x800,"%s() + %I64d byte(s)");
        }
        if (DVar7 != 0) {
          WriteFile(pvVar9,local_c58,DVar7,&local_12c8,(LPOVERLAPPED)0x0);
        }
      }
    }
    if ((local_1260 != (HMODULE)0x0) ||
       (bVar6 = CrashHandler_LoadDbgHelp(local_1268,(LPCWSTR)(lVar4 + 0x10)), bVar6)) {
      pvVar10 = GetCurrentProcess();
      iVar8 = (*local_1228)(pvVar10,*(undefined8 *)(puVar2 + 4),local_12c0,&local_12a8);
      if (iVar8 != 0) {
        if (local_12c0[0] == 0) {
          DVar7 = sprintf_s(local_c58,0x800," {%s, line %d}");
        }
        else {
          DVar7 = sprintf_s(local_c58,0x800," {%s, line %d + %d byte(s)}");
        }
        if (DVar7 != 0) {
          WriteFile(pvVar9,local_c58,DVar7,&local_12c8,(LPOVERLAPPED)0x0);
        }
      }
    }
    DVar7 = sprintf_s(local_c58,0x800,"\r\n");
    if (DVar7 != 0) {
      WriteFile(pvVar9,local_c58,DVar7,&local_12c8,(LPOVERLAPPED)0x0);
    }
    if ((*puVar2 == 0xc0000005) && (1 < puVar2[6])) {
      DVar7 = sprintf_s(local_c58,0x800,"Access Violataion: %s 0x%Ix\r\n");
      goto LAB_7ff6ce71f9d5;
    }
  }
  if ((*(byte *)(lVar4 + 0x218) & 1) != 0) {
    CrashHandler_WriteRegisters(pvVar9);
  }
  if (((local_1260 != (HMODULE)0x0) ||
      (bVar6 = CrashHandler_LoadDbgHelp(local_1268,(LPCWSTR)(lVar4 + 0x10)), bVar6)) &&
     ((*(byte *)(lVar4 + 0x218) & 2) != 0)) {
    CrashHandler_WriteCallStacks(pvVar9,(longlong)local_1268,(longlong)param_1);
  }
  CloseHandle(pvVar9);
LAB_7ff6ce71fa52:
  if (local_1260 != (HMODULE)0x0) {
    pvVar9 = GetCurrentProcess();
    (*local_1250)(pvVar9);
    FreeLibrary(local_1260);
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf8c0);
  return 0;
}


