// #### module: WinServiceConsole.cpp   (14 functions) ####

// ===== sub_2D750  WinServiceConsole_Open  size=124 =====

undefined1 WinServiceConsole_Open(undefined8 param_1)

{
  if (DAT_7ff6ce7b7648 == 0) {
    DAT_7ff6ce7b7648 = param_1;
    return 1;
  }
  LogWrite(0,(ushort *)L"source\\WinServiceConsole.cpp",0x20,(ushort *)L"== CRASH == ASSERT CRASH");
  Assert_FailW((ushort *)L"source\\WinServiceConsole.cpp",0x20,(ushort *)L"== CRASH == ASSERT CRASH"
              );
  Assert_FailA("source\\WinServiceConsole.cpp",0x20,"");
  DAT_7ff6ce7b7648 = param_1;
  return 1;
}



// ===== sub_2D7D0  WinServiceConsole_ReportStopped  size=85 =====

void WinServiceConsole_ReportStopped(longlong param_1)

{
  BOOL BVar1;
  
  if (*(SERVICE_STATUS_HANDLE *)(param_1 + 0xe0) != (SERVICE_STATUS_HANDLE)0x0) {
    *(undefined4 *)(param_1 + 0xc4) = 1;
    *(undefined8 *)(param_1 + 200) = 1;
    *(undefined8 *)(param_1 + 0xd4) = 0;
    BVar1 = SetServiceStatus(*(SERVICE_STATUS_HANDLE *)(param_1 + 0xe0),
                             (LPSERVICE_STATUS)(param_1 + 0xc0));
    if (BVar1 == 0) {
      WinServiceConsole_WriteEventLog('\x01',L"SetServiceStatus failed");
    }
  }
  return;
}



// ===== sub_2D830  WinServiceConsole_SetState  size=136 =====

void WinServiceConsole_SetState(longlong param_1,int param_2)

{
  SERVICE_STATUS_HANDLE hServiceStatus;
  BOOL BVar1;
  
  hServiceStatus = *(SERVICE_STATUS_HANDLE *)(param_1 + 0xe0);
  if (hServiceStatus != (SERVICE_STATUS_HANDLE)0x0) {
    if (param_2 == 4) {
      *(undefined4 *)(param_1 + 0xc4) = 4;
      *(undefined8 *)(param_1 + 0xd4) = 0;
    }
    else {
      if (hServiceStatus == (SERVICE_STATUS_HANDLE)0x0) {
        return;
      }
      if (param_2 != 2) {
        return;
      }
      *(undefined4 *)(param_1 + 0xc4) = 3;
      *(undefined4 *)(param_1 + 0xd8) = 0;
      *(int *)(param_1 + 0xd4) = *(int *)(param_1 + 0xbc);
      *(int *)(param_1 + 0xbc) = *(int *)(param_1 + 0xbc) + 1;
    }
    *(undefined8 *)(param_1 + 200) = 1;
    BVar1 = SetServiceStatus(hServiceStatus,(LPSERVICE_STATUS)(param_1 + 0xc0));
    if (BVar1 == 0) {
      WinServiceConsole_WriteEventLog('\x01',L"SetServiceStatus failed");
    }
  }
  return;
}



// ===== sub_2D8C0  WinServiceConsole_ServiceMain  size=389 =====

void WinServiceConsole_ServiceMain(void)

{
  longlong *plVar1;
  int iVar2;
  BOOL BVar3;
  LPWSTR lpCmdLine;
  LPWSTR *hMem;
  LPCWSTR lpServiceName;
  SERVICE_STATUS_HANDLE hServiceStatus;
  wchar_t *pwVar4;
  int iVar5;
  LPWSTR *ppWVar6;
  undefined8 uVar7;
  undefined8 in_R9;
  int local_res18 [2];
  
  local_res18[0] = 0;
  lpCmdLine = GetCommandLineW();
  hMem = CommandLineToArgvW(lpCmdLine,local_res18);
  if (hMem != (LPWSTR *)0x0) {
    iVar5 = 1;
    if (1 < local_res18[0]) {
      ppWVar6 = hMem;
      do {
        ppWVar6 = ppWVar6 + 1;
        uVar7 = 6;
        iVar2 = _wcsnicmp(*ppWVar6,L"--conf",6);
        if (iVar2 == 0) {
          Daemon_FormatPath((wchar_t *)(DAT_7ff6ce7b7990 + 0x5e),*ppWVar6 + 7,uVar7,in_R9);
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < local_res18[0]);
    }
    LocalFree(hMem);
  }
  plVar1 = DAT_7ff6ce7b7648;
  lpServiceName = (LPCWSTR)(**(code **)(*DAT_7ff6ce7b7990 + 8))();
  hServiceStatus = RegisterServiceCtrlHandlerW(lpServiceName,WinServiceConsole_ControlCallback);
  plVar1[0x1c] = (longlong)hServiceStatus;
  if (hServiceStatus == (SERVICE_STATUS_HANDLE)0x0) {
    WinServiceConsole_WriteEventLog('\x01',L"RegisterServiceCtrlHandler failed");
    return;
  }
  iVar5 = *(int *)((longlong)plVar1 + 0xbc);
  *(undefined4 *)(plVar1 + 0x1a) = 0;
  *(int *)((longlong)plVar1 + 0xd4) = iVar5;
  *(undefined4 *)((longlong)plVar1 + 0xc4) = 2;
  ((LPSERVICE_STATUS)(plVar1 + 0x18))->dwServiceType = 0x10;
  plVar1[0x19] = 1;
  *(undefined4 *)(plVar1 + 0x1b) = 0;
  *(int *)((longlong)plVar1 + 0xbc) = iVar5 + 1;
  BVar3 = SetServiceStatus(hServiceStatus,(LPSERVICE_STATUS)(plVar1 + 0x18));
  if (BVar3 == 0) {
    WinServiceConsole_WriteEventLog('\x01',L"SetServiceStatus failed");
    pwVar4 = L"reportStatusToSCManager(SERVICE_START_PENDING) failed";
  }
  else {
    uVar7 = Daemon_Run(DAT_7ff6ce7b7990);
    if ((char)uVar7 != '\0') {
      return;
    }
    pwVar4 = L"Daemon Start failed";
  }
  WinServiceConsole_WriteEventLog('\x01',pwVar4);
  (**(code **)(*plVar1 + 0x38))(plVar1);
  return;
}



// ===== sub_2DA50  WinServiceConsole_Printf  size=102 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void WinServiceConsole_Printf(undefined8 param_1,int param_2,wchar_t *param_3,undefined8 param_4)

{
  undefined8 local_res20;
  undefined1 auStack_238 [32];
  wchar_t local_218 [256];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_238;
  local_res20 = param_4;
  vswprintf_s(local_218,0xff,param_3,(va_list)&local_res20);
  WinServiceConsole_WriteEventLog(param_2 == 0,local_218);
  return;
}



// ===== sub_2DAC0  WinServiceConsole_ControlHandler  size=57 =====

ulonglong WinServiceConsole_ControlHandler(longlong param_1,int param_2)

{
  BOOL BVar1;
  ulonglong uVar2;
  undefined4 extraout_var;
  
  if (param_2 != 1) {
    uVar2 = WinServiceConsole_ReportStatus(param_1,*(int *)(param_1 + 0xc4));
    return uVar2;
  }
  uVar2 = DAT_7ff6ce7b7990;
  if ((DAT_7ff6ce7b7990 != 0) && (*(HANDLE *)(DAT_7ff6ce7b7990 + 0x28) != (HANDLE)0x0)) {
    BVar1 = SetEvent(*(HANDLE *)(DAT_7ff6ce7b7990 + 0x28));
    uVar2 = CONCAT44(extraout_var,BVar1);
  }
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_2DB00  WinServiceConsole_ReportStatus  size=119 =====

ulonglong WinServiceConsole_ReportStatus(longlong param_1,int param_2)

{
  BOOL BVar1;
  undefined4 extraout_var;
  ulonglong uVar2;
  
  *(int *)(param_1 + 0xc4) = param_2;
  *(undefined8 *)(param_1 + 200) = 1;
  *(undefined4 *)(param_1 + 0xd8) = 0;
  if ((param_2 == 4) || (param_2 == 1)) {
    *(undefined4 *)(param_1 + 0xd4) = 0;
  }
  else {
    *(int *)(param_1 + 0xd4) = *(int *)(param_1 + 0xbc);
    *(int *)(param_1 + 0xbc) = *(int *)(param_1 + 0xbc) + 1;
  }
  BVar1 = SetServiceStatus(*(SERVICE_STATUS_HANDLE *)(param_1 + 0xe0),
                           (LPSERVICE_STATUS)(param_1 + 0xc0));
  if (BVar1 == 0) {
    uVar2 = WinServiceConsole_WriteEventLog('\x01',L"SetServiceStatus failed");
    return uVar2 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)(CONCAT44(extraout_var,BVar1) >> 8),1);
}



// ===== sub_2DB80  WinServiceConsole_FormatError  size=172 =====

wchar_t * WinServiceConsole_FormatError(wchar_t *param_1)

{
  DWORD DVar1;
  int iVar2;
  LPCWSTR local_res8;
  
  local_res8 = (LPCWSTR)0x0;
  DVar1 = GetLastError();
  DVar1 = FormatMessageW(0x3100,(LPCVOID)0x0,DVar1,0,(LPWSTR)&local_res8,0,(va_list *)0x0);
  if ((DVar1 == 0) || (0xff < (int)(DVar1 + 0xe))) {
    *param_1 = L'\0';
  }
  else {
    iVar2 = lstrlenW(local_res8);
    local_res8[(longlong)iVar2 + -2] = L'\0';
    GetLastError();
    Session_FormatWide(param_1,0xff,L"%s (0x%x)",local_res8);
  }
  if (local_res8 != (LPCWSTR)0x0) {
    LocalFree(local_res8);
  }
  return param_1;
}



// ===== sub_2DC30  WinServiceConsole_WriteEventLog  size=304 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void WinServiceConsole_WriteEventLog(char param_1,undefined8 param_2)

{
  longlong *plVar1;
  WORD wType;
  DWORD DVar2;
  LPCWSTR lpSourceName;
  HANDLE hEventLog;
  undefined8 uVar3;
  undefined1 auStackY_288 [32];
  wchar_t *local_238;
  undefined8 local_230;
  wchar_t local_228 [256];
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_288;
  DVar2 = GetLastError();
  plVar1 = DAT_7ff6ce7b7990;
  *(DWORD *)(DAT_7ff6ce7b7648 + 0xb8) = DVar2;
  lpSourceName = (LPCWSTR)(**(code **)(*plVar1 + 8))();
  hEventLog = RegisterEventSourceW((LPCWSTR)0x0,lpSourceName);
  uVar3 = (**(code **)(*DAT_7ff6ce7b7990 + 8))();
  Session_FormatWide(local_228,0xff,L"%s %s: %d",uVar3);
  local_238 = local_228;
  if (hEventLog != (HANDLE)0x0) {
    wType = 4;
    if (param_1 != '\0') {
      wType = 1;
    }
    local_230 = param_2;
    ReportEventW(hEventLog,wType,0,0,(PSID)0x0,2,0,&local_238,(LPVOID)0x0);
    DeregisterEventSource(hEventLog);
  }
  return;
}



// ===== sub_2DD60  WinServiceConsole_Install  size=640 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong WinServiceConsole_Install(wchar_t *param_1)

{
  WCHAR WVar1;
  longlong *plVar2;
  DWORD DVar3;
  int iVar4;
  ulonglong uVar5;
  longlong lVar6;
  wchar_t *pwVar7;
  undefined4 extraout_var;
  SC_HANDLE hSCManager;
  SC_HANDLE hSCObject;
  WCHAR *pWVar8;
  undefined1 auStackY_cd8 [32];
  wchar_t local_c68 [264];
  wchar_t local_a58 [264];
  wchar_t local_848 [256];
  WCHAR local_648 [784];
  ulonglong local_28;
  
  plVar2 = DAT_7ff6ce7b7990;
  uVar5 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_cd8;
  if (DAT_7ff6ce7b7990 != (longlong *)0x0) {
    local_28 = uVar5;
    lVar6 = (**(code **)(*DAT_7ff6ce7b7990 + 8))(DAT_7ff6ce7b7990);
    uVar5 = 0;
    if (lVar6 != 0) {
      lVar6 = (**(code **)(*plVar2 + 0x20))(plVar2);
      uVar5 = 0;
      if (lVar6 != 0) {
        pwVar7 = (wchar_t *)(**(code **)(*plVar2 + 8))(plVar2);
        wcscpy_s(local_a58,0x104,pwVar7);
        pwVar7 = (wchar_t *)(**(code **)(*plVar2 + 0x20))(plVar2);
        wcscpy_s(local_c68,0x104,pwVar7);
        if (param_1 != (wchar_t *)0x0) {
          wcscat_s(local_a58,0x104,param_1);
          wcscat_s(local_c68,0x104,param_1);
        }
        local_648[0] = L'\"';
        DVar3 = GetModuleFileNameW((HMODULE)0x0,local_648 + 1,0x30c);
        if (DVar3 != 0) {
          uVar5 = 0xffffffffffffffff;
          pWVar8 = local_648;
          do {
            if (uVar5 == 0) break;
            uVar5 = uVar5 - 1;
            WVar1 = *pWVar8;
            pWVar8 = pWVar8 + 1;
          } while (WVar1 != L'\0');
          lVar6 = ~uVar5 - 1;
          local_648[lVar6] = L'\"';
          swprintf_s(local_648 + ~uVar5,0x30b - lVar6,L" \"--conf=%s\"");
          hSCManager = OpenSCManagerW((LPCWSTR)0x0,(LPCWSTR)0x0,0xf003f);
          if (hSCManager == (SC_HANDLE)0x0) {
            WinServiceConsole_FormatError(local_848);
            wprintf(L"OpenSCManager failed - %s\n");
            return 0;
          }
          hSCObject = CreateServiceW(hSCManager,local_a58,local_c68,0xf01ff,0x10,3,1,local_648,
                                     (LPCWSTR)0x0,(LPDWORD)0x0,L"",(LPCWSTR)0x0,(LPCWSTR)0x0);
          if (hSCObject == (SC_HANDLE)0x0) {
            WinServiceConsole_FormatError(local_848);
            wprintf(L"CreateService failed - %s\n");
            CloseServiceHandle(hSCManager);
            return 0;
          }
          wprintf(L"[%s] was registered.\n");
          CloseServiceHandle(hSCObject);
          CloseServiceHandle(hSCManager);
          return 1;
        }
        WinServiceConsole_FormatError(local_848);
        iVar4 = wprintf(L"Unable to register [%s] - %s\n");
        uVar5 = CONCAT44(extraout_var,iVar4);
      }
    }
  }
  return uVar5 & 0xffffffffffffff00;
}



// ===== sub_2DFE0  WinServiceConsole_Uninstall  size=654 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong WinServiceConsole_Uninstall(wchar_t *param_1)

{
  longlong *plVar1;
  BOOL BVar2;
  int iVar3;
  ulonglong uVar4;
  longlong lVar5;
  wchar_t *pwVar6;
  SC_HANDLE hSCManager;
  SC_HANDLE hService;
  undefined1 auStack_678 [32];
  _SERVICE_STATUS local_658;
  wchar_t local_638 [264];
  wchar_t local_428 [256];
  wchar_t local_228 [264];
  ulonglong local_18;
  
  plVar1 = DAT_7ff6ce7b7990;
  uVar4 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_678;
  if (DAT_7ff6ce7b7990 != (longlong *)0x0) {
    local_18 = uVar4;
    lVar5 = (**(code **)(*DAT_7ff6ce7b7990 + 8))(DAT_7ff6ce7b7990);
    uVar4 = 0;
    if (lVar5 != 0) {
      lVar5 = (**(code **)(*plVar1 + 0x20))(plVar1);
      uVar4 = 0;
      if (lVar5 != 0) {
        pwVar6 = (wchar_t *)(**(code **)(*plVar1 + 8))(plVar1);
        wcscpy_s(local_228,0x104,pwVar6);
        pwVar6 = (wchar_t *)(**(code **)(*plVar1 + 0x20))(plVar1);
        wcscpy_s(local_638,0x104,pwVar6);
        if (param_1 != (wchar_t *)0x0) {
          wcscat_s(local_228,0x104,param_1);
          wcscat_s(local_638,0x104,param_1);
        }
        hSCManager = OpenSCManagerW((LPCWSTR)0x0,(LPCWSTR)0x0,0xf003f);
        if (hSCManager == (SC_HANDLE)0x0) {
          WinServiceConsole_FormatError(local_428);
          wprintf(L"OpenSCManager failed - %s\n");
          return 0;
        }
        hService = OpenServiceW(hSCManager,local_228,0xf01ff);
        if (hService == (SC_HANDLE)0x0) {
          WinServiceConsole_FormatError(local_428);
          wprintf(L"OpenService failed - %s\n");
          CloseServiceHandle(hSCManager);
          return 0;
        }
        BVar2 = ControlService(hService,1,&local_658);
        if (BVar2 != 0) {
          wprintf(L"Stopping [%s]...");
          Sleep(1000);
          iVar3 = QueryServiceStatus(hService,&local_658);
          while ((iVar3 != 0 && (local_658.dwCurrentState == 3))) {
            wprintf(L".");
            Sleep(1000);
            iVar3 = QueryServiceStatus(hService,&local_658);
          }
          pwVar6 = L"\n[%s] was stopped.\n";
          if (local_658.dwCurrentState != 1) {
            pwVar6 = L"\nFailed to stop [%s].\n";
          }
          wprintf(pwVar6);
        }
        BVar2 = DeleteService(hService);
        if (BVar2 == 0) {
          WinServiceConsole_FormatError(local_428);
          wprintf(L"DeleteService failed - %s\n");
          CloseServiceHandle(hService);
          CloseServiceHandle(hSCManager);
          return 0;
        }
        wprintf(L"[%s] was unregistered.\n");
        CloseServiceHandle(hService);
        CloseServiceHandle(hSCManager);
        return 1;
      }
    }
  }
  return uVar4 & 0xffffffffffffff00;
}



// ===== sub_2E270  RefCntObject_dtor_thunk  size=15 =====

void RefCntObject_dtor_thunk(undefined8 *param_1)

{
  *param_1 = &PTR_RefCntObject_dtor_7ff6ce794248;
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_2E280  RefCntObject_Destroy  size=73 =====

void RefCntObject_Destroy
               (undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4)

{
  (**(code **)*param_1)(param_1,0);
  (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))(&PTR_PTR_7ff6ce7b06d8,param_2,param_3,param_4);
  return;
}



// ===== sub_2E2D0  RefCntObject_dtor  size=33 =====

undefined8 * RefCntObject_dtor(undefined8 *param_1)

{
  *param_1 = &PTR_RefCntObject_dtor_7ff6ce794248;
  RefCntObject_Ctor(param_1);
  return param_1;
}


