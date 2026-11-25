// #### module: StringBuilder.cpp   (13 functions) ####

// ===== sub_09AA0  AchievementLog_Create  size=329 =====

undefined8 * AchievementLog_Create(undefined8 *param_1)

{
  undefined2 *puVar1;
  undefined1 *puVar2;
  HANDLE pvVar3;
  undefined8 uVar4;
  
  uVar4 = 0xfffffffffffffffe;
  param_1[1] = 0;
  *(undefined1 *)(param_1 + 5) = 0;
  param_1[3] = 0x3c;
  param_1[2] = 0;
  param_1[4] = 0;
  *param_1 = AchievementLog::vftable;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
  *(undefined4 *)(param_1 + 0xd) = 0;
  *(undefined4 *)((longlong)param_1 + 0x6c) = 1;
  *(undefined4 *)(param_1 + 0xe) = 0x58;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xf] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  *(undefined1 *)(param_1 + 0x17) = 1;
  puVar1 = (undefined2 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x20))
                     (DAT_7ff6ce7b7428,8000,L"source\\StringBuilder.cpp",0x2a,uVar4);
  param_1[0x15] = puVar1;
  if (puVar1 != (undefined2 *)0x0) {
    *puVar1 = 0;
    *(undefined4 *)((longlong)param_1 + 0xb4) = 4000;
  }
  param_1[0x18] = 0;
  param_1[0x19] = 0;
  *(undefined1 *)(param_1 + 0x1a) = 1;
  puVar2 = (undefined1 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x20))
                     (DAT_7ff6ce7b7428,0x3e8000,L"source\\StringBuilder.cpp",0xe7);
  param_1[0x18] = puVar2;
  if (puVar2 != (undefined1 *)0x0) {
    *puVar2 = 0;
    *(undefined4 *)((longlong)param_1 + 0xcc) = 0x3e8000;
  }
  GetLocalTime((LPSYSTEMTIME)(param_1 + 0x10));
  pvVar3 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
  param_1[0xf] = pvVar3;
  *(undefined1 *)((longlong)param_1 + 0xa4) = 0;
  return param_1;
}



// ===== sub_09BF0  AchievementLog_DestroyThunk  size=23 =====

undefined8 * AchievementLog_DestroyThunk(undefined8 *param_1)

{
  AchievementLog_Destroy(param_1);
  return param_1;
}



// ===== sub_09C10  AchievementLog_Destroy  size=178 =====

void AchievementLog_Destroy(undefined8 *param_1)

{
  *param_1 = AchievementLog::vftable;
  if ((param_1[0x18] != 0) && (*(char *)(param_1 + 0x1a) != '\0')) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x18],L"source\\StringBuilder.cpp",0xf3,0xfffffffffffffffe);
  }
  if ((param_1[0x15] != 0) && (*(char *)(param_1 + 0x17) != '\0')) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x15],L"source\\StringBuilder.cpp",0x36);
  }
  if ((HANDLE)param_1[0xf] != (HANDLE)0x0) {
    CloseHandle((HANDLE)param_1[0xf]);
    param_1[0xf] = 0;
  }
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
  *param_1 = Thread::vftable;
  return;
}



// ===== sub_09CD0  AchievementLog_Init  size=146 =====

void AchievementLog_Init(void *param_1,undefined4 param_2,LPCWSTR param_3)

{
  undefined8 local_18;
  undefined8 uStack_10;
  
  PathCombineW((LPWSTR)((longlong)param_1 + 0xd8),param_3,L"event");
  PathAddBackslashW((LPWSTR)((longlong)param_1 + 0xd8));
  *(undefined4 *)((longlong)param_1 + 0xa0) = param_2;
  AchievementLog_CreateDirs(param_1,(wchar_t *)((longlong)param_1 + 0xd8));
  local_18 = *(undefined8 *)((longlong)param_1 + 0x80);
  uStack_10 = *(undefined8 *)((longlong)param_1 + 0x88);
  AchievementLog_MakeFileName((longlong)param_1,(ushort *)&local_18);
  ThreadManager_Start(*(uint **)(DAT_7ff6ce7b7990 + 0x18),param_1,
                      (ulonglong *)((longlong)param_1 + 0x98));
  return;
}



// ===== sub_09D70  AchievementLog_OnFlushTimer  size=153 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementLog_OnFlushTimer(longlong param_1)

{
  undefined1 auStack_68 [32];
  ulonglong local_38 [2];
  _SYSTEMTIME local_28;
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_68;
  if ((DAT_7ff6ce7b7990 != 0) && (*(uint **)(DAT_7ff6ce7b7990 + 0x18) != (uint *)0x0)) {
    ThreadManager_Stop(*(uint **)(DAT_7ff6ce7b7990 + 0x18),*(longlong *)(param_1 + 0x98),5000,'\x01'
                       ,'\x01');
  }
  GetLocalTime(&local_28);
  local_38[0]._0_2_ = local_28.wYear;
  local_38[0]._2_2_ = local_28.wMonth;
  local_38[0]._4_2_ = local_28.wDayOfWeek;
  local_38[0]._6_2_ = local_28.wDay;
  local_38[1]._0_2_ = local_28.wHour;
  local_38[1]._2_2_ = local_28.wMinute;
  local_38[1]._4_2_ = local_28.wSecond;
  local_38[1]._6_2_ = local_28.wMilliseconds;
  AchievementLog_WriteEvents(param_1,local_38,(longlong *)(param_1 + 0x58));
  local_38[0]._0_2_ = local_28.wYear;
  local_38[0]._2_2_ = local_28.wMonth;
  local_38[0]._4_2_ = local_28.wDayOfWeek;
  local_38[0]._6_2_ = local_28.wDay;
  local_38[1]._0_2_ = local_28.wHour;
  local_38[1]._2_2_ = local_28.wMinute;
  local_38[1]._4_2_ = local_28.wSecond;
  local_38[1]._6_2_ = local_28.wMilliseconds;
  AchievementLog_FlushFile(param_1,(short *)local_38);
  return;
}



// ===== sub_09E10  AchievementLog_QueueRecord  size=96 =====

void AchievementLog_QueueRecord(longlong param_1,longlong param_2)

{
  if ((param_2 != 0) && (*(char *)(param_1 + 0x28) != '\0')) {
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
    AchievementEventList_PushBack((longlong *)(param_1 + 0x58),param_2);
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
    if (*(HANDLE *)(param_1 + 0x78) != (HANDLE)0x0) {
      SetEvent(*(HANDLE *)(param_1 + 0x78));
    }
  }
  return;
}



// ===== sub_09E70  AchievementLog_CreateDirs  size=389 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementLog_CreateDirs(undefined8 param_1,wchar_t *param_2)

{
  wchar_t wVar1;
  int iVar2;
  longlong lVar3;
  ulonglong uVar4;
  wchar_t *pwVar5;
  undefined1 auStackY_8c8 [32];
  wchar_t local_878 [8];
  wchar_t local_868 [263];
  wchar_t awStack_65a [265];
  wchar_t local_448 [264];
  wchar_t local_238 [264];
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_8c8;
  _wsplitpath_s(param_2,local_878,3,awStack_65a + 1,0x104,local_238,0x104,local_448,0x104);
  lVar3 = -1;
  pwVar5 = local_878;
  do {
    if (lVar3 == 0) break;
    lVar3 = lVar3 + -1;
    wVar1 = *pwVar5;
    pwVar5 = pwVar5 + 1;
  } while (wVar1 != L'\0');
  if (lVar3 == -2) {
    GetCurrentDirectoryW(0x104,local_868);
    uVar4 = 0xffffffffffffffff;
    pwVar5 = local_868;
    do {
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      wVar1 = *pwVar5;
      pwVar5 = pwVar5 + 1;
    } while (wVar1 != L'\0');
    wcsncat(local_868,L"\\",0x104 - (~uVar4 - 1));
    uVar4 = 0xffffffffffffffff;
    pwVar5 = local_868;
    do {
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      wVar1 = *pwVar5;
      pwVar5 = pwVar5 + 1;
    } while (wVar1 != L'\0');
    wcsncat(local_868,param_2,0x104 - (~uVar4 - 1));
    AchievementLog_CreateDirs(param_1,local_868);
  }
  else {
    lVar3 = -1;
    pwVar5 = awStack_65a;
    do {
      pwVar5 = pwVar5 + 1;
      if (lVar3 == 0) break;
      lVar3 = lVar3 + -1;
    } while (*pwVar5 != L'\0');
    iVar2 = ~(uint)lVar3 - 1;
    if (1 < iVar2) {
      awStack_65a[iVar2] = L'\0';
      swprintf_s(local_868,0x104,L"%s%s");
      AchievementLog_CreateDirs(param_1,local_868);
      CreateDirectoryW(local_868,(LPSECURITY_ATTRIBUTES)0x0);
    }
  }
  return;
}



// ===== sub_0A000  AchievementLog_MakeFileName  size=253 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementLog_MakeFileName(longlong param_1,ushort *param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 auStack_c8 [32];
  int local_a8;
  int local_a0;
  int local_98;
  int local_90;
  int local_88;
  DWORD local_80;
  uint local_78;
  uint local_70;
  uint local_68;
  uint local_60;
  __time64_t local_58;
  tm local_50;
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_c8;
  local_58 = *(__time64_t *)(DAT_7ff6ce7b7990 + 0x48);
  _localtime64_s(&local_50,&local_58);
  uVar1 = param_2[4];
  uVar2 = param_2[3];
  uVar3 = param_2[1];
  uVar4 = *param_2;
  local_80 = GetCurrentProcessId();
  local_60 = (uint)uVar1;
  local_68 = (uint)uVar2;
  local_70 = (uint)uVar3;
  local_78 = (uint)uVar4;
  local_88 = local_50.tm_sec;
  local_a8 = local_50.tm_mon + 1;
  local_90 = local_50.tm_min;
  local_98 = local_50.tm_hour;
  local_a0 = local_50.tm_mday;
  AchievementLog_Format
            ((wchar_t *)(param_1 + 0x2e0),
             L"%sachievement-event(%04d%02d%02d-%02d%02d%02d,%05d)%04d%02d%02d-%02d.log",
             param_1 + 0xd8,(ulonglong)(local_50.tm_year + 0x76c));
  return;
}



// ===== sub_0A100  AchievementLog_ThreadProc  size=408 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementLog_ThreadProc(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  int iVar3;
  longlong lVar4;
  undefined1 auStack_a8 [32];
  longlong local_88;
  longlong local_80;
  int local_78;
  undefined4 local_74;
  undefined4 local_70;
  ulonglong local_68 [2];
  ulonglong local_58 [2];
  _SYSTEMTIME local_48;
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_a8;
  local_74 = 1;
  lVar2 = 0;
  iVar3 = 0;
  local_78 = 0;
  local_70 = 0x58;
  local_88 = 0;
  lVar4 = 0;
  local_80 = 0;
  if (*(char *)(param_1 + 0x28) != '\0') {
    do {
      if (*(HANDLE *)(param_1 + 0x78) != (HANDLE)0x0) {
        WaitForSingleObject(*(HANDLE *)(param_1 + 0x78),1000);
      }
      if (*(HANDLE *)(param_1 + 0x78) != (HANDLE)0x0) {
        ResetEvent(*(HANDLE *)(param_1 + 0x78));
      }
      *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(*(longlong *)(param_1 + 0x20) + 0x18);
      EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
      lVar1 = *(longlong *)(param_1 + 0x58);
      if (lVar1 != 0) {
        if (lVar2 == 0) {
          lVar2 = lVar1;
          local_88 = lVar1;
        }
        else {
          *(longlong *)(lVar4 + 8) = lVar1;
          **(longlong **)(param_1 + 0x58) = lVar4;
        }
        lVar4 = *(longlong *)(param_1 + 0x60);
        iVar3 = iVar3 + *(int *)(param_1 + 0x68);
        *(undefined8 *)(param_1 + 0x58) = 0;
        *(undefined4 *)(param_1 + 0x68) = 0;
        *(undefined8 *)(param_1 + 0x60) = 0;
        local_80 = lVar4;
        local_78 = iVar3;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
      GetLocalTime(&local_48);
      if (iVar3 != 0) {
        local_58[0]._0_2_ = local_48.wYear;
        local_58[0]._2_2_ = local_48.wMonth;
        local_58[0]._4_2_ = local_48.wDayOfWeek;
        local_58[0]._6_2_ = local_48.wDay;
        local_58[1]._0_2_ = local_48.wHour;
        local_58[1]._2_2_ = local_48.wMinute;
        local_58[1]._4_2_ = local_48.wSecond;
        local_58[1]._6_2_ = local_48.wMilliseconds;
        AchievementLog_WriteEvents(param_1,local_58,&local_88);
        lVar2 = local_88;
        lVar4 = local_80;
        iVar3 = local_78;
      }
      local_68[0]._0_2_ = local_48.wYear;
      local_68[0]._2_2_ = local_48.wMonth;
      local_68[0]._4_2_ = local_48.wDayOfWeek;
      local_68[0]._6_2_ = local_48.wDay;
      local_68[1]._0_2_ = local_48.wHour;
      local_68[1]._2_2_ = local_48.wMinute;
      local_68[1]._4_2_ = local_48.wSecond;
      local_68[1]._6_2_ = local_48.wMilliseconds;
      AchievementLog_FlushFile(param_1,(short *)local_68);
    } while (*(char *)(param_1 + 0x28) != '\0');
    if (iVar3 != 0) {
      GetLocalTime(&local_48);
      local_68[0]._0_2_ = local_48.wYear;
      local_68[0]._2_2_ = local_48.wMonth;
      local_68[0]._4_2_ = local_48.wDayOfWeek;
      local_68[0]._6_2_ = local_48.wDay;
      local_68[1]._0_2_ = local_48.wHour;
      local_68[1]._2_2_ = local_48.wMinute;
      local_68[1]._4_2_ = local_48.wSecond;
      local_68[1]._6_2_ = local_48.wMilliseconds;
      AchievementLog_WriteEvents(param_1,local_68,&local_88);
      local_68[0]._0_2_ = local_48.wYear;
      local_68[0]._2_2_ = local_48.wMonth;
      local_68[0]._4_2_ = local_48.wDayOfWeek;
      local_68[0]._6_2_ = local_48.wDay;
      local_68[1]._0_2_ = local_48.wHour;
      local_68[1]._2_2_ = local_48.wMinute;
      local_68[1]._4_2_ = local_48.wSecond;
      local_68[1]._6_2_ = local_48.wMilliseconds;
      AchievementLog_FlushFile(param_1,(short *)local_68);
    }
  }
  return;
}



// ===== sub_0A2A0  AchievementLog_FlushFile  size=402 =====

void AchievementLog_FlushFile(longlong param_1,short *param_2)

{
  BOOL BVar1;
  HANDLE hFile;
  LONG local_res8 [2];
  DWORD local_res18 [2];
  undefined8 local_28;
  undefined8 uStack_20;
  
  if (0 < *(int *)(param_1 + 200)) {
    if ((((param_2[4] != *(short *)(param_1 + 0x88)) || (param_2[3] != *(short *)(param_1 + 0x86)))
        || (param_2[1] != *(short *)(param_1 + 0x82))) || (*param_2 != *(short *)(param_1 + 0x80)))
    {
      local_28 = *(undefined8 *)param_2;
      uStack_20 = *(undefined8 *)(param_2 + 4);
      AchievementLog_MakeFileName(param_1,(ushort *)&local_28);
    }
    hFile = CreateFileW((LPCWSTR)(param_1 + 0x2e0),0x40000000,1,(LPSECURITY_ATTRIBUTES)0x0,4,0x80,
                        (HANDLE)0x0);
    if (hFile == (HANDLE)0xffffffffffffffff) {
      AchievementLog_CreateDirs(param_1,(wchar_t *)(param_1 + 0xd8));
      hFile = CreateFileW((LPCWSTR)(param_1 + 0x2e0),0x40000000,1,(LPSECURITY_ATTRIBUTES)0x0,4,0x80,
                          (HANDLE)0x0);
      if (hFile == (HANDLE)0xffffffffffffffff) {
        return;
      }
    }
    local_res8[0] = 0;
    SetFilePointer(hFile,0,local_res8,2);
    local_res18[0] = 0;
    BVar1 = WriteFile(hFile,*(LPCVOID *)(param_1 + 0xc0),*(DWORD *)(param_1 + 200),local_res18,
                      (LPOVERLAPPED)0x0);
    if (BVar1 == 0) {
      CloseHandle(hFile);
    }
    else {
      CloseHandle(hFile);
      *(undefined8 *)(param_1 + 0x80) = *(undefined8 *)param_2;
      *(undefined8 *)(param_1 + 0x88) = *(undefined8 *)(param_2 + 4);
      *(undefined4 *)(param_1 + 200) = 0;
      **(undefined1 **)(param_1 + 0xc0) = 0;
    }
  }
  return;
}



// ===== sub_28C50  StringBuilder_Release  size=49 =====

void StringBuilder_Release(longlong *param_1)

{
  if ((*param_1 != 0) && ((char)param_1[2] != '\0')) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*param_1,L"source\\StringBuilder.cpp",0x36);
  }
  return;
}



// ===== sub_28C90  StringBuilder_AppendFormat  size=121 =====

ulonglong StringBuilder_AppendFormat
                    (ulonglong *param_1,wchar_t *param_2,undefined8 param_3,undefined8 param_4)

{
  ulonglong uVar1;
  int iVar2;
  ulonglong in_RAX;
  undefined8 local_res18;
  undefined8 local_res20;
  
  if (*param_1 != 0) {
    local_res18 = param_3;
    local_res20 = param_4;
    iVar2 = _vsnwprintf_s((wchar_t *)(*param_1 + (longlong)(int)param_1[1] * 2),
                          (longlong)((*(int *)((longlong)param_1 + 0xc) - (int)param_1[1]) + -1),
                          0xffffffffffffffff,param_2,(va_list)&local_res18);
    if (-1 < iVar2) {
      *(int *)(param_1 + 1) = (int)param_1[1] + iVar2;
      uVar1 = *param_1;
      *(undefined2 *)(uVar1 + (longlong)(int)param_1[1] * 2) = 0;
      return CONCAT71((int7)(uVar1 >> 8),1);
    }
    in_RAX = *param_1;
    *(undefined2 *)(in_RAX + (longlong)(int)param_1[1] * 2) = 0;
  }
  return in_RAX & 0xffffffffffffff00;
}



// ===== sub_28D10  StringBuilder_AppendMultiByte  size=207 =====

ulonglong StringBuilder_AppendMultiByte(ulonglong *param_1,UINT param_2,LPCWSTR param_3,int param_4)

{
  uint uVar1;
  ulonglong uVar2;
  int iVar3;
  int iVar4;
  ulonglong in_RAX;
  
  if (*param_1 != 0) {
    iVar3 = WideCharToMultiByte(param_2,0,param_3,param_4,(LPSTR)0x0,0,(LPCSTR)0x0,(LPBOOL)0x0);
    iVar4 = (int)param_1[1];
    uVar1 = *(int *)((longlong)param_1 + 0xc) - 1;
    in_RAX = (ulonglong)uVar1;
    if (iVar4 + iVar3 < (int)uVar1) {
      iVar4 = WideCharToMultiByte(param_2,0,param_3,param_4,(LPSTR)((longlong)iVar4 + *param_1),
                                  (*(int *)((longlong)param_1 + 0xc) - iVar4) + -1,(LPCSTR)0x0,
                                  (LPBOOL)0x0);
      if (0 < iVar4) {
        *(int *)(param_1 + 1) = (int)param_1[1] + iVar4;
        uVar2 = *param_1;
        *(undefined1 *)((longlong)(int)param_1[1] + uVar2) = 0;
        return CONCAT71((int7)(uVar2 >> 8),1);
      }
      in_RAX = *param_1;
      *(undefined1 *)((longlong)(int)param_1[1] + in_RAX) = 0;
    }
  }
  return in_RAX & 0xffffffffffffff00;
}


