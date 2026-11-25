// #### module: WindowConsole.cpp   (16 functions) ####

// ===== sub_2CE70  WindowConsoleThread_dtor  size=130 =====

void WindowConsoleThread_dtor(undefined8 *param_1)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  
  uVar2 = 0xfffffffffffffffe;
  *param_1 = &PTR_WindowConsoleThread_dtor_thunk_7ff6ce7939a8;
  puVar1 = (undefined8 *)param_1[6];
  if (puVar1 != (undefined8 *)0x0) {
    if ((HANDLE)*puVar1 != (HANDLE)0x0) {
      CloseHandle((HANDLE)*puVar1);
      *puVar1 = 0;
    }
    (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
              (&PTR_PTR_7ff6ce7b06d8,param_1[6],L"source\\WindowConsole.cpp",0x33,uVar2);
    param_1[6] = 0;
  }
  *param_1 = Thread::vftable;
  return;
}



// ===== sub_2CF00  WindowConsoleThread_WaitStarted  size=123 =====

void WindowConsoleThread_WaitStarted(longlong param_1)

{
  HANDLE hHandle;
  undefined8 *puVar1;
  
  if (*(undefined8 **)(param_1 + 0x30) != (undefined8 *)0x0) {
    hHandle = (HANDLE)**(undefined8 **)(param_1 + 0x30);
    if (hHandle != (HANDLE)0x0) {
      WaitForSingleObject(hHandle,0xffffffff);
    }
    puVar1 = *(undefined8 **)(param_1 + 0x30);
    if ((puVar1 != (undefined8 *)0x0) && ((HANDLE)*puVar1 != (HANDLE)0x0)) {
      CloseHandle((HANDLE)*puVar1);
      *puVar1 = 0;
    }
    (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
              (&PTR_PTR_7ff6ce7b06d8,*(undefined8 *)(param_1 + 0x30),L"source\\WindowConsole.cpp",
               0x3a);
    *(undefined8 *)(param_1 + 0x30) = 0;
  }
  return;
}



// ===== sub_2CF80  WindowConsoleThread_Run  size=60 =====

void WindowConsoleThread_Run(longlong param_1)

{
  longlong lVar1;
  
  if ((HANDLE)**(undefined8 **)(param_1 + 0x30) != (HANDLE)0x0) {
    SetEvent((HANDLE)**(undefined8 **)(param_1 + 0x30));
  }
  lVar1 = DAT_7ff6ce7b7a90;
  LogBuffer_InitTLS();
  PacketBuffer_TLS_Init();
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72cfb8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(longlong **)(lVar1 + 200) + 0x10))();
  return;
}



// ===== sub_2CFC0  WindowConsole_ExitCallback  size=38 =====

ulonglong WindowConsole_ExitCallback(void)

{
  BOOL BVar1;
  undefined4 extraout_var;
  ulonglong uVar2;
  
  uVar2 = DAT_7ff6ce7b7990;
  if ((DAT_7ff6ce7b7990 != 0) && (*(HANDLE *)(DAT_7ff6ce7b7990 + 0x28) != (HANDLE)0x0)) {
    BVar1 = SetEvent(*(HANDLE *)(DAT_7ff6ce7b7990 + 0x28));
    uVar2 = CONCAT44(extraout_var,BVar1);
  }
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_2CFF0  WindowConsole_ReloadCallback  size=46 =====

void WindowConsole_ReloadCallback(void)

{
  wchar_t *local_res8 [4];
  
  local_res8[0] = L"reload-req";
  if (DAT_7ff6ce7b7990 != 0) {
    Daemon_Reload(local_res8,1);
  }
  return;
}



// ===== sub_2D020  WindowConsole_ShutdownCallback  size=24 =====

void WindowConsole_ShutdownCallback(void)

{
  if (DAT_7ff6ce7b7990 != 0) {
    Daemon_Cooldown();
  }
  return;
}



// ===== sub_2D040  WindowConsole_ctor  size=123 =====

undefined8 * WindowConsole_ctor(undefined8 *param_1)

{
  TextConsoleMedia_Create(param_1);
  param_1[0x17] = 0;
  *param_1 = &PTR_WindowConsole_dtor_thunk_7ff6ce7939d0;
  param_1[0x18] = 0;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  param_1[0x1b] = 0;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  param_1[0x1e] = 0;
  param_1[0x1f] = 0;
  param_1[0x20] = 0;
  param_1[0x21] = 0;
  param_1[0x22] = 0;
  return param_1;
}



// ===== sub_2D0C0  WindowConsole_dtor_thunk  size=23 =====

undefined8 * WindowConsole_dtor_thunk(undefined8 *param_1)

{
  WindowConsole_dtor(param_1);
  return param_1;
}



// ===== sub_2D0E0  WindowConsole_dtor  size=136 =====

void WindowConsole_dtor(undefined8 *param_1)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  
  uVar2 = 0xfffffffffffffffe;
  *param_1 = &PTR_WindowConsole_dtor_thunk_7ff6ce7939d0;
  WindowConsole_Close((longlong)param_1);
  puVar1 = (undefined8 *)param_1[0x17];
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
    (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
              (&PTR_PTR_7ff6ce7b06d8,param_1[0x17],L"source\\WindowConsole.cpp",0x78,uVar2);
    param_1[0x17] = 0;
  }
  *param_1 = &PTR_ConsoleBase_dtor_7ff6ce790bf0;
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72d161. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  return;
}



// ===== sub_2D170  WindowConsole_Open  size=709 =====

ulonglong WindowConsole_Open(longlong param_1)

{
  BOOL BVar1;
  ulonglong extraout_RAX;
  HMODULE hModule;
  FARPROC pFVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  HANDLE pvVar8;
  undefined4 extraout_var;
  
  if (*(longlong *)(param_1 + 0xb8) == 0) {
    *(undefined1 *)(param_1 + 0xe8) = 1;
    *(code **)(param_1 + 0xf0) = WindowConsole_ReloadCallback;
    *(undefined1 *)(param_1 + 0xf8) = 1;
    *(code **)(param_1 + 0x100) = WindowConsole_ShutdownCallback;
    *(undefined8 *)(param_1 + 0x108) = AchievementEvent_NoopHandler;
    *(code **)(param_1 + 0x110) = AchievementEvent_NoopHandler;
    *(undefined8 *)(param_1 + 0xc0) = 0;
    *(undefined8 *)(param_1 + 200) = 0;
    *(undefined8 *)(param_1 + 0xd0) = 0;
    *(undefined8 *)(param_1 + 0xd8) = 0;
    *(undefined8 *)(param_1 + 0xe0) = 0;
    hModule = LoadLibraryW(L"bsConsole_sv64.dll");
    *(HMODULE *)(param_1 + 0xc0) = hModule;
    uVar3 = 0;
    if (hModule != (HMODULE)0x0) {
      pFVar2 = GetProcAddress(hModule,"GetInterfaceVersion");
      *(FARPROC *)(param_1 + 0xd0) = pFVar2;
      pFVar2 = GetProcAddress(*(HMODULE *)(param_1 + 0xc0),"CreateConsoleWindow");
      *(FARPROC *)(param_1 + 0xd8) = pFVar2;
      pFVar2 = GetProcAddress(*(HMODULE *)(param_1 + 0xc0),"DestroyConsoleWindow");
      *(FARPROC *)(param_1 + 0xe0) = pFVar2;
      uVar3 = (**(code **)(param_1 + 0xd8))(*(undefined8 *)(param_1 + 0xc0));
      *(ulonglong *)(param_1 + 200) = uVar3;
    }
    if ((*(longlong *)(param_1 + 0xc0) != 0) &&
       (*(undefined8 **)(param_1 + 200) != (undefined8 *)0x0)) {
      puVar6 = (undefined8 *)**(undefined8 **)(param_1 + 200);
      uVar4 = (**(code **)(*DAT_7ff6ce7b7990 + 0x18))();
      uVar5 = (**(code **)(*DAT_7ff6ce7b7990 + 0x18))();
      uVar3 = (*(code *)*puVar6)(*(undefined8 *)(param_1 + 200),0,uVar5,uVar4,0,
                                 WindowConsole_ExitCallback,(undefined1 *)(param_1 + 0xe8),
                                 (undefined1 *)(param_1 + 0xf8),0,(undefined8 *)(param_1 + 0x108));
      if ((char)uVar3 != '\0') {
        puVar6 = (undefined8 *)
                 (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                           (&PTR_PTR_7ff6ce7b06d8,0x38,L"source\\WindowConsole.cpp",0x9d);
        if (puVar6 == (undefined8 *)0x0) {
          puVar6 = (undefined8 *)0x0;
        }
        else {
          puVar6[1] = 0;
          *(undefined1 *)(puVar6 + 5) = 0;
          puVar6[3] = 0;
          puVar6[2] = 0;
          puVar6[4] = 0;
          *puVar6 = &PTR_WindowConsoleThread_dtor_thunk_7ff6ce7939a8;
          DAT_7ff6ce7b7a90 = param_1;
          puVar7 = (undefined8 *)
                   (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                             (&PTR_PTR_7ff6ce7b06d8,8,L"source\\WindowConsole.cpp",0x2c);
          if (puVar7 == (undefined8 *)0x0) {
            puVar7 = (undefined8 *)0x0;
          }
          else {
            *puVar7 = 0;
          }
          puVar6[6] = puVar7;
          pvVar8 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
          *puVar7 = pvVar8;
        }
        *(undefined8 **)(param_1 + 0xb8) = puVar6;
        ThreadManager_Start((uint *)DAT_7ff6ce7b7990[3],puVar6,(ulonglong *)0x0);
        WindowConsoleThread_WaitStarted(*(longlong *)(param_1 + 0xb8));
        BVar1 = FreeConsole();
        return CONCAT71((int7)(CONCAT44(extraout_var,BVar1) >> 8),1);
      }
    }
  }
  else {
    LogWrite(0,(ushort *)L"source\\WindowConsole.cpp",0x7e,
             (ushort *)L"== CRASH == [console], already opened");
    Assert_FailW((ushort *)L"source\\WindowConsole.cpp",0x7e,
                 (ushort *)L"== CRASH == [console], already opened");
    uVar3 = extraout_RAX;
  }
  return uVar3 & 0xffffffffffffff00;
}



// ===== sub_2D440  WindowConsole_Close  size=163 =====

void WindowConsole_Close(longlong param_1)

{
  if ((DAT_7ff6ce7b7990 != 0) && (*(uint **)(DAT_7ff6ce7b7990 + 0x18) != (uint *)0x0)) {
    ThreadManager_Stop(*(uint **)(DAT_7ff6ce7b7990 + 0x18),
                       *(longlong *)(*(longlong *)(param_1 + 0xb8) + 8),2000,'\x01','\x01');
  }
  if (*(longlong *)(param_1 + 200) != 0) {
    (**(code **)(**(longlong **)(param_1 + 200) + 8))();
    if (*(longlong *)(param_1 + 0xc0) != 0) {
      (**(code **)(param_1 + 0xe0))(*(undefined8 *)(param_1 + 200));
      FreeLibrary(*(HMODULE *)(param_1 + 0xc0));
      *(undefined8 *)(param_1 + 0xc0) = 0;
      *(undefined8 *)(param_1 + 200) = 0;
      *(undefined8 *)(param_1 + 0xd0) = 0;
      *(undefined8 *)(param_1 + 0xd8) = 0;
      *(undefined8 *)(param_1 + 0xe0) = 0;
    }
  }
  return;
}



// ===== sub_2D510  WindowConsole_ProcessLogRecords  size=116 =====

void WindowConsole_ProcessLogRecords(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  int iVar2;
  
  if (param_2 != 0) {
    do {
      if (*(char *)(param_2 + 0x8c) == '\0') {
        plVar1 = (longlong *)(param_2 + 0x18);
        iVar2 = (**(code **)(*plVar1 + 0x10))(plVar1);
        if (iVar2 != 0) {
          (**(code **)(**(longlong **)(param_1 + 200) + 0x70))(*(longlong **)(param_1 + 200),plVar1)
          ;
        }
      }
      if (*(int *)(param_1 + 8) < 0) {
        param_2 = 0;
      }
      else {
        param_2 = *(longlong *)(param_2 + 0x20 + (longlong)*(int *)(param_1 + 8) * 8);
      }
    } while (param_2 != 0);
  }
  return;
}



// ===== sub_2D590  WindowConsole_WriteLog  size=187 =====

void WindowConsole_WriteLog
               (longlong *param_1,int param_2,undefined8 param_3,undefined4 param_4,wchar_t *param_5
               ,va_list param_6)

{
  undefined8 *puVar1;
  
  if (*(int *)(&DAT_7ff6ce75e828 + (longlong)param_2 * 4) != 0) {
    puVar1 = LogBuffer_Acquire(*(uint **)(*(longlong *)ThreadLocalStoragePointer + 0x18));
    GetLocalTime((LPSYSTEMTIME)(puVar1 + 0xd));
    *(int *)(puVar1 + 0xf) = param_2;
    puVar1[0x10] = param_3;
    *(undefined4 *)(puVar1 + 0x11) = param_4;
    *(wchar_t *)((longlong)puVar1 + 0x8e) = L'\0';
    _vswprintf_c_l((wchar_t *)((longlong)puVar1 + 0x8e),0x7b8,param_5,(_locale_t)0x0,param_6);
    (**(code **)(*param_1 + 0x28))(param_1,puVar1);
  }
  return;
}



// ===== sub_2D650  WindowConsole_Printf  size=125 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void WindowConsole_Printf(longlong param_1,undefined8 param_2,wchar_t *param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined8 local_res20;
  undefined1 auStackY_fb8 [32];
  wchar_t local_f88 [1976];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_fb8;
  local_res20 = param_4;
  _vswprintf_c_l(local_f88,0x7b8,param_3,(_locale_t)0x0,(va_list)&local_res20);
  plVar1 = *(longlong **)(param_1 + 200);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x68))(plVar1,local_f88,10000);
  }
  return;
}



// ===== sub_2D6F0  ConsoleBase_dtor  size=39 =====

undefined8 * ConsoleBase_dtor(undefined8 *param_1)

{
  *param_1 = &PTR_ConsoleBase_dtor_7ff6ce790bf0;
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  return param_1;
}



// ===== sub_2D720  WinServiceConsole_ControlCallback  size=38 =====

void WinServiceConsole_ControlCallback(undefined4 param_1)

{
  longlong *plVar1;
  
  if ((DAT_7ff6ce7b7990 != 0) &&
     (plVar1 = *(longlong **)(DAT_7ff6ce7b7990 + 8), plVar1 != (longlong *)0x0)) {
    (**(code **)(*plVar1 + 0x60))(plVar1,param_1);
  }
  return;
}


