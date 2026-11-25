// #### module: UpdatePerfCounter.cpp   (6 functions) ####

// ===== sub_20750  PrintUsage  size=262 =====

void PrintUsage(undefined8 param_1)

{
  wprintf(L"Usage: %s [<option>]\n",param_1);
  wprintf(L"      %s\n",L"--help");
  wprintf(L"        : this screen.\n");
  wprintf(L"      %s\n",L"--version");
  wprintf(L"        : version.\n");
  wprintf(L"      %s\n",L"--window");
  wprintf(L"        : window console mode. DEFAULT\n");
  wprintf(L"      %s\n",L"--window-exitcmd");
  wprintf(L"        : window console mode and exit cmd\n");
  wprintf(L"      %s\n",L"--text");
  wprintf(L"        : text console mode.\n");
  wprintf(L"      %s [<postfix>] [<confdir>]\n",L"--install");
  wprintf(L"        : install service [with service name <postfix>] [with config dir <confdir>].\n")
  ;
  wprintf(L"      %s [<postfix>]\n",L"--uninstall");
  wprintf(L"        : uninstall service [with service name <postfix>].\n");
                    /* WARNING: Subroutine does not return */
  exit(1);
}



// ===== sub_22860  PerfCounters_LoadApi  size=488 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 PerfCounters_LoadApi(void)

{
  DAT_7ff6ce7cf8f8 = LoadLibraryW(L"advapi32.dll");
  if (DAT_7ff6ce7cf8f8 != (HMODULE)0x0) {
    DAT_7ff6ce7cf900 = GetProcAddress(DAT_7ff6ce7cf8f8,"PerfStartProviderEx");
    if (DAT_7ff6ce7cf900 != (FARPROC)0x0) {
      DAT_7ff6ce7cf908 = GetProcAddress(DAT_7ff6ce7cf8f8,"PerfStopProvider");
      if (DAT_7ff6ce7cf908 != (FARPROC)0x0) {
        DAT_7ff6ce7cf910 = GetProcAddress(DAT_7ff6ce7cf8f8,"PerfSetCounterSetInfo");
        if (DAT_7ff6ce7cf910 != (FARPROC)0x0) {
          DAT_7ff6ce7cf918 = GetProcAddress(DAT_7ff6ce7cf8f8,"PerfCreateInstance");
          if (DAT_7ff6ce7cf918 != (FARPROC)0x0) {
            DAT_7ff6ce7cf920 = GetProcAddress(DAT_7ff6ce7cf8f8,"PerfDeleteInstance");
            if (DAT_7ff6ce7cf920 != (FARPROC)0x0) {
              _DAT_7ff6ce7cf928 = GetProcAddress(DAT_7ff6ce7cf8f8,"PerfSetULongCounterValue");
              if (_DAT_7ff6ce7cf928 != (FARPROC)0x0) {
                DAT_7ff6ce7cf930 = GetProcAddress(DAT_7ff6ce7cf8f8,"PerfSetULongLongCounterValue");
                if (DAT_7ff6ce7cf930 != (FARPROC)0x0) {
                  _DAT_7ff6ce7cf938 = GetProcAddress(DAT_7ff6ce7cf8f8,"PerfSetCounterRefValue");
                  if (_DAT_7ff6ce7cf938 != (FARPROC)0x0) {
                    _DAT_7ff6ce7cf940 =
                         GetProcAddress(DAT_7ff6ce7cf8f8,"PerfIncrementULongCounterValue");
                    if (_DAT_7ff6ce7cf940 != (FARPROC)0x0) {
                      _DAT_7ff6ce7cf948 =
                           GetProcAddress(DAT_7ff6ce7cf8f8,"PerfIncrementULongLongCounterValue");
                      if (_DAT_7ff6ce7cf948 != (FARPROC)0x0) {
                        _DAT_7ff6ce7cf950 =
                             GetProcAddress(DAT_7ff6ce7cf8f8,"PerfDecrementULongCounterValue");
                        if (_DAT_7ff6ce7cf950 != (FARPROC)0x0) {
                          _DAT_7ff6ce7cf958 =
                               GetProcAddress(DAT_7ff6ce7cf8f8,"PerfDecrementULongLongCounterValue")
                          ;
                          if (_DAT_7ff6ce7cf958 != (FARPROC)0x0) {
                            return 1;
                          }
                          _DAT_7ff6ce7cf958 = (FARPROC)0x0;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    if (DAT_7ff6ce7cf8f8 != (HMODULE)0x0) {
      FreeLibrary(DAT_7ff6ce7cf8f8);
      DAT_7ff6ce7cf8f8 = (HMODULE)0x0;
    }
  }
  return 0;
}



// ===== sub_22A50  PerfCounters_Initialize  size=286 =====

ulonglong PerfCounters_Initialize(undefined8 param_1)

{
  BOOL BVar1;
  ulonglong uVar2;
  undefined4 extraout_var;
  undefined4 extraout_var_00;
  undefined **ppuVar3;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined8 local_20;
  undefined8 local_18;
  
  local_38 = 0x28;
  local_30 = 0;
  local_28 = 0;
  local_20 = 0;
  local_18 = 0;
  uVar2 = (*DAT_7ff6ce7cf900)(param_1,&local_38,&DAT_7ff6ce7cf8f0);
  if ((int)uVar2 != 0) {
    DAT_7ff6ce7cf8f0 = 0;
    if (DAT_7ff6ce7cf8f8 != (HMODULE)0x0) {
      BVar1 = FreeLibrary(DAT_7ff6ce7cf8f8);
      uVar2 = CONCAT44(extraout_var,BVar1);
      DAT_7ff6ce7cf8f8 = (HMODULE)0x0;
    }
    DAT_7ff6ce7b7794 = 0;
    return uVar2 & 0xffffffffffffff00;
  }
  ppuVar3 = &PTR_DAT_7ff6ce7a4508;
  do {
    uVar2 = (*DAT_7ff6ce7cf910)(DAT_7ff6ce7cf8f0,*ppuVar3,*(undefined4 *)(ppuVar3 + 1));
    if ((int)uVar2 != 0) {
      if (DAT_7ff6ce7cf8f0 != 0) {
        uVar2 = (*DAT_7ff6ce7cf908)();
        DAT_7ff6ce7cf8f0 = 0;
      }
      if (DAT_7ff6ce7cf8f8 != (HMODULE)0x0) {
        BVar1 = FreeLibrary(DAT_7ff6ce7cf8f8);
        uVar2 = CONCAT44(extraout_var_00,BVar1);
        DAT_7ff6ce7cf8f8 = (HMODULE)0x0;
      }
      DAT_7ff6ce7b7794 = 0;
      return uVar2 & 0xffffffffffffff00;
    }
    ppuVar3 = ppuVar3 + 2;
  } while ((longlong)ppuVar3 < 0x7ff6ce7a4518);
  return CONCAT71((int7)(uVar2 >> 8),1);
}



// ===== sub_22B80  PerfCounters_Unlock  size=114 =====

void PerfCounters_Unlock(longlong *param_1)

{
  if (*param_1 == 0) {
    LogWrite(0,(ushort *)
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
             ,0x7a,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)
                 L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                 ,0x7a,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\Lock.h"
                 ,0x7a,"");
  }
  if ((int)param_1[1] == 1) {
    LeaveCriticalSection((LPCRITICAL_SECTION)*param_1);
  }
  *(int *)(param_1 + 1) = (int)param_1[1] + -1;
  return;
}



// ===== sub_230B0  LogFile_Create  size=231 =====

undefined8 * LogFile_Create(undefined8 *param_1,wchar_t *param_2,undefined4 param_3)

{
  *param_1 = &PTR_ConsoleBase_dtor_7ff6ce790bf0;
  InitializeCriticalSectionAndSpinCount((LPCRITICAL_SECTION)(param_1 + 0x10),4000);
  *(undefined4 *)(param_1 + 1) = 0xffffffff;
  memset(param_1 + 2,0,0x60);
  param_1[0x16] = 0;
  param_1[0x15] = 0;
  param_1[0xe] = 0x101010101010101;
  *(undefined4 *)(param_1 + 0xf) = 0x1010101;
  *param_1 = &PTR_LogNetworkMedia_Dtor_7ff6ce790de8;
  param_1[0x17] = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  *(undefined4 *)(param_1 + 0x1b) = param_3;
  param_1[0x1d] = 0;
  param_1[0x1e] = 0;
  *(undefined8 *)((longlong)param_1 + 0xdc) = 0;
  *(undefined2 *)(param_1 + 0x1f) = 0;
  *(undefined2 *)(param_1 + 0x60) = 0;
  LogFile_Init((longlong)param_1,param_2);
  return param_1;
}



// ===== sub_231A0  LogNetworkMedia_Dtor  size=23 =====

undefined8 * LogNetworkMedia_Dtor(undefined8 *param_1)

{
  LogFile_Destroy(param_1);
  return param_1;
}


