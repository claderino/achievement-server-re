// #### module: Log.cpp   (11 functions) ####

// ===== sub_1CB10  Log_Create  size=266 =====

ulonglong Log_Create(void)

{
  undefined8 in_RAX;
  undefined8 *puVar1;
  ulonglong uVar2;
  
  if (DAT_7ff6ce7b77d0 != (undefined8 *)0x0) {
    return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
  }
  puVar1 = (undefined8 *)
           (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                     (&PTR_PTR_7ff6ce7b06d8,0x120,L"source\\Log.cpp",0x2e);
  if (puVar1 != (undefined8 *)0x0) {
    puVar1[3] = 0x3c;
    *puVar1 = &PTR_Log_Destroy_7ff6ce78e258;
    puVar1[1] = 0;
    *(undefined1 *)(puVar1 + 5) = 0;
    puVar1[2] = 0;
    puVar1[4] = 0;
    puVar1[7] = 0;
    *(undefined2 *)(puVar1 + 6) = 0;
    *(undefined4 *)(puVar1 + 0x11) = 0;
    puVar1[8] = 0;
    puVar1[9] = 0;
    puVar1[10] = 0;
    puVar1[0xb] = 0;
    puVar1[0xc] = 0;
    puVar1[0xd] = 0;
    puVar1[0xe] = 0;
    puVar1[0xf] = 0;
    puVar1[0x10] = 0;
    memset(puVar1 + 0x12,0,0x60);
    puVar1[0x1e] = 0;
    puVar1[0x1f] = 0;
    puVar1[0x20] = 0;
    puVar1[0x21] = 0;
    puVar1[0x22] = 0;
    puVar1[0x23] = 0;
  }
  DAT_7ff6ce7b77d0 = puVar1;
  uVar2 = ThreadManager_Start(*(uint **)(DAT_7ff6ce7b7990 + 0x18),puVar1,(ulonglong *)0x0);
  return uVar2;
}



// ===== sub_1CC20  Log_AddMedia  size=208 =====

undefined8 Log_AddMedia(longlong *param_1)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  ulonglong in_RAX;
  longlong lVar4;
  int *piVar5;
  longlong lVar6;
  
  if ((DAT_7ff6ce7b77d0 == 0) || (param_1 == (longlong *)0x0)) {
LAB_7ff6ce71cce8:
    return in_RAX & 0xffffffffffffff00;
  }
  lVar4 = (**(code **)(*param_1 + 8))();
  lVar3 = DAT_7ff6ce7b77d0;
  if ((char)lVar4 != '\0') {
    in_RAX = (ulonglong)(int)*(uint *)(DAT_7ff6ce7b77d0 + 0x88);
    if (8 < *(uint *)(DAT_7ff6ce7b77d0 + 0x88)) goto LAB_7ff6ce71cce8;
    *(longlong **)(DAT_7ff6ce7b77d0 + 0x40 + in_RAX * 8) = param_1;
    piVar5 = (int *)(lVar3 + 0xf0);
    *(undefined4 *)(param_1 + 1) = *(undefined4 *)(lVar3 + 0x88);
    *(int *)(lVar3 + 0x88) = *(int *)(lVar3 + 0x88) + 1;
    lVar6 = 0;
    lVar4 = 0x10;
    do {
      if (*(char *)((longlong)param_1 + lVar6 + 0x70) != '\0') {
        lVar1 = *(longlong *)(lVar3 + 0x80 + lVar4);
        if (lVar1 == 0) {
          *(longlong **)(lVar3 + 0x80 + lVar4) = param_1;
        }
        else {
          lVar2 = *(longlong *)(lVar4 + lVar1);
          while (lVar2 != 0) {
            lVar1 = *(longlong *)(lVar4 + lVar1);
            lVar2 = *(longlong *)(lVar4 + lVar1);
          }
          *(longlong **)(lVar4 + lVar1) = param_1;
        }
        *piVar5 = *piVar5 + 1;
      }
      lVar4 = lVar4 + 8;
      lVar6 = lVar6 + 1;
      piVar5 = piVar5 + 1;
    } while (lVar4 < 0x70);
  }
  return CONCAT71((int7)((ulonglong)lVar4 >> 8),1);
}



// ===== sub_1CCF0  Log_FlushAndStop  size=57 =====

void Log_FlushAndStop(void)

{
  longlong lVar1;
  
  lVar1 = DAT_7ff6ce7b77d0;
  if (DAT_7ff6ce7b77d0 != 0) {
    if (*(char *)(DAT_7ff6ce7b77d0 + 0x30) != '\0') {
      *(undefined1 *)(DAT_7ff6ce7b77d0 + 0x31) = 1;
      if (*(HANDLE *)(lVar1 + 0x38) != (HANDLE)0x0) {
        SetEvent(*(HANDLE *)(lVar1 + 0x38));
        lVar1 = DAT_7ff6ce7b77d0;
      }
    }
    *(undefined1 *)(lVar1 + 0x30) = 0;
  }
  return;
}



// ===== sub_1CD30  Log_SignalFlush  size=46 =====

void Log_SignalFlush(void)

{
  longlong lVar1;
  
  lVar1 = DAT_7ff6ce7b77d0;
  if ((DAT_7ff6ce7b77d0 != 0) && (*(char *)(DAT_7ff6ce7b77d0 + 0x30) != '\0')) {
    *(undefined1 *)(DAT_7ff6ce7b77d0 + 0x31) = 1;
    if (*(HANDLE *)(lVar1 + 0x38) != (HANDLE)0x0) {
      SetEvent(*(HANDLE *)(lVar1 + 0x38));
    }
  }
  return;
}



// ===== sub_1CD60  LogWriteA  size=375 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void LogWriteA(ushort *file,int line,int err,ushort *api,void *va)

{
  WCHAR WVar1;
  longlong *plVar2;
  ulonglong uVar3;
  WCHAR *pWVar4;
  undefined1 auStackY_878 [32];
  WCHAR aWStack_83e [514];
  undefined2 local_43a;
  wchar_t local_438 [512];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_878;
  if (((DAT_7ff6ce7b77d0 != 0) && (*(char *)(DAT_7ff6ce7b77d0 + 0x30) != '\0')) &&
     (0 < *(int *)(DAT_7ff6ce7b77d0 + 0xf0))) {
    FormatMessageW(0x1000,(LPCVOID)0x0,err,0x400,aWStack_83e + 3,0x200,(va_list *)0x0);
    uVar3 = 0xffffffffffffffff;
    local_43a = 0;
    pWVar4 = aWStack_83e + 3;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      WVar1 = *pWVar4;
      pWVar4 = pWVar4 + 1;
    } while (WVar1 != L'\0');
    aWStack_83e[~uVar3] = L'\0';
    Session_FormatWide(local_438,0x200,L"%s, error: %d, msg: %s",api);
    plVar2 = LogBuffer_Acquire(*(uint **)(*(longlong *)ThreadLocalStoragePointer + 0x18));
    LogBuffer_SetHeader((longlong)plVar2,0,file,line);
    _vswprintf_c_l((wchar_t *)((longlong)plVar2 + 0x8e),0x7b8,local_438,(_locale_t)0x0,va);
    Log_Dispatch((longlong)plVar2);
    RefCnt_Release(plVar2,L"source\\Log.cpp",0xb9);
  }
  return;
}



// ===== sub_1CEE0  LogWrite  size=196  [varargs] =====

void LogWrite(int level,ushort *file,int line,ushort *fmt,...)

{
  longlong *plVar1;
  char cStack0000000000000028;
  
  if (((DAT_7ff6ce7b77d0 != 0) && (*(char *)(DAT_7ff6ce7b77d0 + 0x30) != '\0')) &&
     (0 < *(int *)(DAT_7ff6ce7b77d0 + 0xf0 + (longlong)level * 4))) {
    plVar1 = LogBuffer_Acquire(*(uint **)(*(longlong *)ThreadLocalStoragePointer + 0x18));
    LogBuffer_SetHeader((longlong)plVar1,level,file,line);
    _vswprintf_c_l((wchar_t *)((longlong)plVar1 + 0x8e),0x7b8,(wchar_t *)fmt,(_locale_t)0x0,
                   &cStack0000000000000028);
    Log_Dispatch((longlong)plVar1);
    RefCnt_Release(plVar1,L"source\\Log.cpp",0xd2);
  }
  return;
}



// ===== sub_1CFB0  LogWrite0  size=56  [varargs] =====

void LogWrite0(ushort *file,int line,int err,ushort *api,...)

{
  undefined1 uStack0000000000000028;
  
  if (((DAT_7ff6ce7b77d0 != 0) && (*(char *)(DAT_7ff6ce7b77d0 + 0x30) != '\0')) &&
     (0 < *(int *)(DAT_7ff6ce7b77d0 + 0xf0))) {
    LogWriteA(file,line,err,api,&uStack0000000000000028);
  }
  return;
}



// ===== sub_1CFF0  Log_Destroy  size=61 =====

undefined8 * Log_Destroy(undefined8 *param_1)

{
  *param_1 = &PTR_Log_Destroy_7ff6ce78e258;
  if ((HANDLE)param_1[7] != (HANDLE)0x0) {
    CloseHandle((HANDLE)param_1[7]);
    param_1[7] = 0;
  }
  *param_1 = Thread::vftable;
  return param_1;
}



// ===== sub_1D030  Log_Dispatch  size=136 =====

void Log_Dispatch(longlong param_1)

{
  int iVar1;
  bool bVar2;
  longlong lVar3;
  undefined8 uVar4;
  longlong lVar5;
  
  lVar3 = DAT_7ff6ce7b77d0;
  bVar2 = false;
  if (*(char *)(DAT_7ff6ce7b77d0 + 0x30) != '\0') {
    iVar1 = *(int *)(param_1 + 0x78);
    lVar5 = *(longlong *)(DAT_7ff6ce7b77d0 + 0x90 + (longlong)iVar1 * 8);
    if (lVar5 != 0) {
      do {
        uVar4 = LogMedia_AddRecord(lVar5,param_1);
        lVar5 = *(longlong *)(lVar5 + 0x10 + (longlong)iVar1 * 8);
        if ((int)uVar4 == 0) {
          bVar2 = true;
        }
      } while (lVar5 != 0);
      if ((bVar2) && (*(HANDLE *)(lVar3 + 0x38) != (HANDLE)0x0)) {
        SetEvent(*(HANDLE *)(lVar3 + 0x38));
      }
    }
  }
  return;
}



// ===== sub_1D0C0  Log_ThreadProc  size=211 =====

void Log_ThreadProc(longlong param_1)

{
  char cVar1;
  HANDLE pvVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  longlong lVar5;
  
  LogBuffer_InitTLS();
  PacketBuffer_TLS_Init();
  pvVar2 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
  *(HANDLE *)(param_1 + 0x38) = pvVar2;
  cVar1 = *(char *)(param_1 + 0x28);
  while (cVar1 != '\0') {
    if (*(HANDLE *)(param_1 + 0x38) != (HANDLE)0x0) {
      WaitForSingleObject(*(HANDLE *)(param_1 + 0x38),1000);
    }
    puVar3 = (undefined8 *)(param_1 + 0x40);
    lVar5 = 9;
    *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(*(longlong *)(param_1 + 0x20) + 0x18);
    do {
      if ((longlong *)*puVar3 != (longlong *)0x0) {
        LogMedia_FlushQueue((longlong *)*puVar3);
      }
      puVar3 = puVar3 + 1;
      lVar5 = lVar5 + -1;
    } while (lVar5 != 0);
    if (*(char *)(param_1 + 0x31) != '\0') {
      *(undefined1 *)(param_1 + 0x31) = 0;
      plVar4 = (longlong *)(param_1 + 0x40);
      lVar5 = 9;
      do {
        if (*plVar4 != 0) {
          (**(code **)(*(longlong *)*plVar4 + 0x10))();
        }
        plVar4 = plVar4 + 1;
        lVar5 = lVar5 + -1;
      } while (lVar5 != 0);
    }
    cVar1 = *(char *)(param_1 + 0x28);
  }
  return;
}



// ===== sub_1D1A0  Log_GetLevel  size=22 =====

longlong Log_GetLevel(longlong param_1)

{
  if (*(longlong *)(param_1 + 8) == 0) {
    return 0;
  }
  return (longlong)**(short **)(param_1 + 8) + (longlong)*(short **)(param_1 + 8);
}


