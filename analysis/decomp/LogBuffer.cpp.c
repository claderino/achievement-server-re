// #### module: LogBuffer.cpp   (6 functions) ####

// ===== sub_273A0  LogBuffer_Release  size=251 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void LogBuffer_Release(int *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  int iVar5;
  undefined8 *puVar6;
  
  LOCK();
  _DAT_7ff6ce7b7a80 = _DAT_7ff6ce7b7a80 + -1;
  UNLOCK();
  (**(code **)*param_2)(param_2,0);
  param_2[0x1fa] = *(undefined8 *)(param_1 + 2);
  *param_1 = *param_1 + 1;
  *(undefined8 **)(param_1 + 2) = param_2;
  if (0x40 < *param_1) {
    puVar6 = (undefined8 *)0x0;
    if (0 < *param_1 / 2) {
      uVar4 = (ulonglong)(uint)(*param_1 / 2);
      do {
        puVar6 = param_2;
        uVar4 = uVar4 - 1;
        param_2 = (undefined8 *)puVar6[0x1fa];
      } while (uVar4 != 0);
    }
    puVar6[0x1fa] = 0;
    iVar5 = 1;
    *param_1 = *param_1 / 2;
    plVar1 = param_2 + 0x1fa;
    lVar2 = *plVar1;
    puVar6 = param_2;
    while (lVar2 != 0) {
      puVar6 = (undefined8 *)*plVar1;
      iVar5 = iVar5 + 1;
      plVar1 = puVar6 + 0x1fa;
      lVar2 = *plVar1;
    }
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf960);
    _DAT_7ff6ce7b7a20 = _DAT_7ff6ce7b7a20 + iVar5;
    puVar3 = param_2;
    puVar6[0x1fa] = DAT_7ff6ce7b7a18;
    DAT_7ff6ce7b7a18 = puVar3;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf960);
  }
  return;
}



// ===== sub_286E0  LogBuffer_FormatTimestamp  size=217 =====

bool LogBuffer_FormatTimestamp(longlong param_1,wchar_t *param_2,size_t param_3)

{
  int iVar1;
  
  iVar1 = Session_FormatWide(param_2,param_3,L"%04d/%02d/%02d-%02d:%02d:%02d.%03d%s%s",
                             *(ulonglong *)(param_1 + 0x50) & 0xffff);
  return 0 < iVar1;
}



// ===== sub_287C0  LogBuffer_Acquire  size=220 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * LogBuffer_Acquire(uint *param_1)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  if (*(longlong *)(param_1 + 2) == 0) {
    if (*param_1 != 0) {
      LogWrite(0,(ushort *)L"source\\LogBuffer.cpp",0xae,(ushort *)&DAT_7ff6ce791b90,*param_1);
      Assert_FailW((ushort *)L"source\\LogBuffer.cpp",0xae,(ushort *)&DAT_7ff6ce791b90,
                   (ulonglong)*param_1);
    }
    puVar2 = LogBuffer_AllocFromPool();
    *param_1 = 0x10;
    *(undefined8 **)(param_1 + 2) = puVar2;
  }
  puVar2 = *(undefined8 **)(param_1 + 2);
  uVar1 = puVar2[4];
  *param_1 = *param_1 - 1;
  *(undefined8 *)(param_1 + 2) = uVar1;
  puVar2[4] = 0;
  LOCK();
  *(int *)((longlong)puVar2 + 0xc) = *(int *)((longlong)puVar2 + 0xc) + 1;
  UNLOCK();
  puVar2[2] = 0;
  *(undefined4 *)((longlong)puVar2 + 0xc) = 1;
  *(undefined4 *)(puVar2 + 1) = 0x10a;
  *(undefined1 *)((longlong)puVar2 + 0x8c) = 0;
  *puVar2 = &PTR_LogBuffer_Create_7ff6ce791c10;
  puVar2[3] = &PTR_LogBuffer_AddRef_7ff6ce791c30;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  LOCK();
  _DAT_7ff6ce7b7b00 = _DAT_7ff6ce7b7b00 + 1;
  UNLOCK();
  return puVar2;
}



// ===== sub_28990  LogBuffer_InitTLS  size=107 =====

void LogBuffer_InitTLS(void)

{
  longlong lVar1;
  undefined4 *puVar2;
  
  lVar1 = *(longlong *)ThreadLocalStoragePointer;
  if (*(longlong *)(lVar1 + 0x18) == 0) {
    puVar2 = (undefined4 *)
             (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                       (&PTR_PTR_7ff6ce7b06d8,0x10,L"source\\LogBuffer.cpp",0xeb);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0;
      *(undefined8 *)(puVar2 + 2) = 0;
    }
    *(undefined4 **)(lVar1 + 0x18) = puVar2;
  }
  LogBuffer_InitPool();
  return;
}



// ===== sub_28A00  LogBuffer_InitPool  size=192 =====

void LogBuffer_InitPool(void)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf988);
  if (DAT_7ff6ce7b7a48 == (ulonglong *)0x0) {
    uVar3 = 0x400;
    do {
      uVar3 = uVar3 * 2;
    } while (uVar3 < 0x1000);
    puVar1 = (ulonglong *)
             (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                       (&PTR_PTR_7ff6ce7b06d8,0x48,L"source\\LogBuffer.cpp",0x105);
    if (puVar1 == (ulonglong *)0x0) {
      puVar1 = (ulonglong *)0x0;
    }
    else {
      InitializeCriticalSection((LPCRITICAL_SECTION)(puVar1 + 4));
      uVar2 = (ulonglong)DAT_7ff6ce7b7638;
      *puVar1 = 0;
      puVar1[2] = 0;
      puVar1[3] = 0;
      puVar1[1] = uVar2;
    }
    DAT_7ff6ce7b7a48 = puVar1;
    PagePoolManager_Init(puVar1,uVar3);
  }
                    /* WARNING: Could not recover jumptable at 0x7ff6ce728ab9. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf988);
  return;
}



// ===== sub_28AC0  LogBuffer_AllocFromPool  size=400 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * LogBuffer_AllocFromPool(void)

{
  longlong *plVar1;
  LPVOID pvVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf988);
  puVar5 = DAT_7ff6ce7b7a50;
  puVar6 = (undefined8 *)0x0;
  for (iVar3 = 0; (DAT_7ff6ce7b7a50 != (undefined8 *)0x0 && (iVar3 < 0x10)); iVar3 = iVar3 + 1) {
    puVar6 = DAT_7ff6ce7b7a50;
    DAT_7ff6ce7b7a50 = (undefined8 *)DAT_7ff6ce7b7a50[4];
  }
  _DAT_7ff6ce7b7a88 = _DAT_7ff6ce7b7a88 - iVar3;
  if (DAT_7ff6ce7b7a50 != (undefined8 *)0x0) {
    puVar6[4] = 0;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf988);
  if (iVar3 < 0x10) {
    uVar7 = (ulonglong)(0x10 - iVar3);
    do {
      plVar1 = DAT_7ff6ce7b7a48;
      EnterCriticalSection((LPCRITICAL_SECTION)(DAT_7ff6ce7b7a48 + 4));
      if ((ulonglong)plVar1[3] <= (ulonglong)plVar1[2]) {
        pvVar2 = VirtualAlloc((LPVOID)0x0,plVar1[1],0x3000,4);
        plVar1[2] = (longlong)pvVar2;
        plVar1[3] = (longlong)pvVar2 + plVar1[1];
      }
      puVar4 = (undefined8 *)plVar1[2];
      plVar1[2] = (longlong)puVar4 + *plVar1;
      LeaveCriticalSection((LPCRITICAL_SECTION)(plVar1 + 4));
      if (puVar4 == (undefined8 *)0x0) {
        puVar4 = (undefined8 *)0x0;
      }
      else {
        *(undefined4 *)((longlong)puVar4 + 0xc) = 1;
        puVar4[2] = 0;
        *(undefined4 *)(puVar4 + 1) = 0x10a;
        *(undefined1 *)((longlong)puVar4 + 0x8c) = 0;
        *puVar4 = &PTR_LogBuffer_Create_7ff6ce791c10;
        puVar4[3] = &PTR_LogBuffer_AddRef_7ff6ce791c30;
        puVar4[4] = 0;
        puVar4[5] = 0;
        puVar4[6] = 0;
        puVar4[7] = 0;
        puVar4[8] = 0;
        puVar4[9] = 0;
        puVar4[10] = 0;
        puVar4[0xb] = 0;
        puVar4[0xc] = 0;
      }
      LOCK();
      *(int *)((longlong)puVar4 + 0xc) = *(int *)((longlong)puVar4 + 0xc) + -1;
      UNLOCK();
      if (puVar6 == (undefined8 *)0x0) {
        puVar5 = puVar4;
      }
      else {
        puVar6[4] = puVar4;
      }
      LOCK();
      _DAT_7ff6ce7b7ac0 = _DAT_7ff6ce7b7ac0 + 1;
      UNLOCK();
      uVar7 = uVar7 - 1;
      puVar6 = puVar4;
    } while (uVar7 != 0);
  }
  return puVar5;
}


