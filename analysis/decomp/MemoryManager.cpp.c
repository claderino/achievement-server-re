// #### module: MemoryManager.cpp   (7 functions) ####

// ===== sub_2FAD0  PagePoolManager_Init  size=237 =====

ulonglong PagePoolManager_Init(ulonglong *param_1,ulonglong param_2)

{
  ulonglong uVar1;
  ulonglong extraout_RAX;
  ulonglong uVar2;
  ulonglong extraout_RAX_00;
  int line;
  wchar_t *msg;
  
  if (*param_1 != 0) {
    LogWrite(0,(ushort *)L"source\\MemoryManager.cpp",0x10a,
             (ushort *)L"== CRASH == [memory], Page Pool Memory Manager already initialized");
    Assert_FailW((ushort *)L"source\\MemoryManager.cpp",0x10a,
                 (ushort *)L"== CRASH == [memory], Page Pool Memory Manager already initialized");
    return extraout_RAX & 0xffffffffffffff00;
  }
  uVar2 = 0x400;
  if ((param_2 < 0x400) || (uVar1 = param_1[1], uVar1 < param_2)) {
    LogWrite(0,(ushort *)L"source\\MemoryManager.cpp",0x10f,
             (ushort *)
             L"== CRASH == [memory], Page Pool Memory Manager initialization failed, size: %d",
             param_2);
    msg = L"== CRASH == [memory], Page Pool Memory Manager initialization failed, size: %d";
    line = 0x10f;
LAB_7ff6ce72fba6:
    Assert_FailW((ushort *)L"source\\MemoryManager.cpp",line,(ushort *)msg,param_2);
    return extraout_RAX_00 & 0xffffffffffffff00;
  }
  if (0x400 < uVar1) {
    do {
      if (uVar2 == param_2) break;
      if (param_2 < uVar2) {
        LogWrite(0,(ushort *)L"source\\MemoryManager.cpp",0x117,
                 (ushort *)
                 L"== CRASH == [memory], Page Pool Memory Manager allocation size is invalid, size: %d"
                 ,param_2);
        msg = L"== CRASH == [memory], Page Pool Memory Manager allocation size is invalid, size: %d"
        ;
        line = 0x117;
        goto LAB_7ff6ce72fba6;
      }
      uVar2 = uVar2 * 2;
    } while (uVar2 < uVar1);
  }
  *param_1 = param_2;
  return CONCAT71((int7)(uVar2 >> 8),1);
}



// ===== sub_2FBC0  PagePoolManager_Alloc  size=118 =====

longlong PagePoolManager_Alloc(longlong *param_1)

{
  longlong lVar1;
  LPVOID pvVar2;
  
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 4));
  if ((ulonglong)param_1[3] <= (ulonglong)param_1[2]) {
    pvVar2 = VirtualAlloc((LPVOID)0x0,param_1[1],0x3000,4);
    param_1[2] = (longlong)pvVar2;
    param_1[3] = (longlong)pvVar2 + param_1[1];
  }
  lVar1 = param_1[2];
  param_1[2] = lVar1 + *param_1;
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 4));
  return lVar1;
}



// ===== sub_2FC50  StaticPageVtbl_Set  size=11 =====

void StaticPageVtbl_Set(undefined8 *param_1)

{
  *param_1 = &PTR_LAB_7ff6ce7949e0;
  return;
}



// ===== sub_2FC60  StaticPageMemory_Init  size=152 =====

ulonglong StaticPageMemory_Init(longlong param_1,longlong param_2,undefined8 param_3)

{
  ulonglong extraout_RAX;
  
  if (param_2 == 0) {
    LogWrite(0,(ushort *)L"source\\MemoryManager.cpp",0x14e,
             (ushort *)
             L"== CRASH == [memory], static page memory manager initialization failed, page: %p, size: %d, allocated: %d"
             ,0,0x800,0x248);
    Assert_FailW((ushort *)L"source\\MemoryManager.cpp",0x14e,
                 (ushort *)
                 L"== CRASH == [memory], static page memory manager initialization failed, page: %p, size: %d, allocated: %d"
                 ,0,0x800,0x248);
    return extraout_RAX & 0xffffffffffffff00;
  }
  *(longlong *)(param_1 + 8) = param_2;
  *(undefined8 *)(param_1 + 0x20) = param_3;
  *(longlong *)(param_1 + 0x10) = param_2 + 0x800;
  *(longlong *)(param_1 + 0x18) = param_2 + 0x250;
  return CONCAT71((int7)((ulonglong)(param_2 + 0x250) >> 8),1);
}



// ===== sub_2FD00  StaticPageMemory_Alloc  size=154 =====

longlong StaticPageMemory_Alloc(longlong param_1,longlong param_2,undefined8 param_3)

{
  longlong *plVar1;
  longlong lVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  
  if (*(longlong *)(param_1 + 0x18) == 0) {
    LogWrite(0,(ushort *)L"source\\MemoryManager.cpp",0x160,
             (ushort *)L"[memory], static page memory not initialized");
    return 0;
  }
  uVar4 = *(longlong *)(param_1 + 0x10) - *(longlong *)(param_1 + 0x18);
  uVar3 = param_2 + 0xfU & 0xfffffffffffffff0;
  if (uVar3 <= uVar4) {
    lVar2 = *(longlong *)(param_1 + 0x18) + uVar3;
    *(longlong *)(param_1 + 0x18) = lVar2;
    return lVar2 - uVar3;
  }
  plVar1 = *(longlong **)(param_1 + 0x20);
  if (plVar1 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"source\\MemoryManager.cpp",0x16a,
             (ushort *)L"[memory], static page memory full, free size: %d, size: %d",uVar4,uVar3);
    return 0;
  }
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72fd5b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lVar2 = (**(code **)(*plVar1 + 0x18))(plVar1,uVar3,param_3);
  return lVar2;
}



// ===== sub_2FDB0  StaticPageMemory_FreeCheck  size=31 =====

void StaticPageMemory_FreeCheck(longlong param_1,ulonglong param_2)

{
  if ((param_2 < *(ulonglong *)(param_1 + 8)) || (*(ulonglong *)(param_1 + 0x10) <= param_2)) {
    (**(code **)(**(longlong **)(param_1 + 0x20) + 0x38))();
  }
  return;
}



// ===== sub_2FDE0  PagePoolManager_Ctor  size=33 =====

undefined8 * PagePoolManager_Ctor(undefined8 *param_1)

{
  *param_1 = &PTR_PagePoolManager_Ctor_7ff6ce794cf8;
  SessionSendBuffer_Clear((longlong)param_1);
  return param_1;
}


