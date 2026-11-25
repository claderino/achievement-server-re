// #### module: CRT.cpp   (213 functions) ####

// ===== sub_3CF50  FUN_7ff6ce73cf50  size=47 =====

undefined8 * FUN_7ff6ce73cf50(undefined8 *param_1,uint param_2)

{
  DataReader_HeapDestructor(param_1);
  if ((param_2 & 1) != 0) {
    AchievementEvent_NoopHandler();
  }
  return param_1;
}



// ===== sub_3CF80  FUN_7ff6ce73cf80  size=11 =====

void FUN_7ff6ce73cf80(undefined8 *param_1)

{
  *param_1 = &PTR_DataReader_CreateElReader_7ff6ce7528c0;
  return;
}



// ===== sub_3CF90  FUN_7ff6ce73cf90  size=38 =====

void FUN_7ff6ce73cf90(void)

{
  PTR_PTR_7ff6ce7b6780 = (undefined *)0x0;
  DataReader_SetHeap(0,(undefined *)0x0);
  DataReader_SetHeap(1,(undefined *)0x0);
  return;
}



// ===== sub_4F320  __security_check_cookie  size=31 =====

/* WARNING: This is an inlined function */
/* Library Function - Single Match
    __security_check_cookie
   
   Libraries: Visual Studio 2005 Debug, Visual Studio 2005 Release, Visual Studio 2010 Debug, Visual
   Studio 2010 Release */

void __cdecl __security_check_cookie(uintptr_t _StackCookie)

{
  if ((_StackCookie != DAT_7ff6ce7a41c0) || ((short)(_StackCookie >> 0x30) != 0)) {
                    /* WARNING: Subroutine does not return */
    __report_gsfailure(_StackCookie);
  }
  return;
}



// ===== sub_4F348  `vector_deleting_destructor'  size=105 =====

/* Library Function - Single Match
    public: virtual void * __ptr64 __cdecl type_info::`vector deleting destructor'(unsigned int)
   __ptr64
   
   Library: Visual Studio 2010 Release */

void * __thiscall type_info::_vector_deleting_destructor_(type_info *this,uint param_1)

{
  if ((param_1 & 2) == 0) {
    type_info::_type_info_dtor_internal_method(this);
    if ((param_1 & 1) != 0) {
      AchievementEvent_NoopHandler();
    }
  }
  else {
    _eh_vector_destructor_iterator_
              (this,0x18,*(int *)(this + -8),type_info::_type_info_dtor_internal_method);
    if ((param_1 & 1) != 0) {
      AchievementEvent_NoopHandler();
    }
    this = this + -8;
  }
  return this;
}



// ===== sub_4F3B4  __ArrayUnwind  size=74 =====

/* Library Function - Single Match
    void __cdecl __ArrayUnwind(void * __ptr64,unsigned __int64,int,void (__cdecl*)(void * __ptr64))
   
   Library: Visual Studio 2010 Release */

void __cdecl __ArrayUnwind(void *param_1,__uint64 param_2,int param_3,_func_void_void_ptr *param_4)

{
  while( true ) {
    param_3 = param_3 + -1;
    if (param_3 < 0) break;
    param_1 = (void *)((longlong)param_1 - param_2);
    (*param_4)(param_1);
  }
  return;
}



// ===== sub_4F400  `eh_vector_destructor_iterator'  size=93 =====

/* Library Function - Single Match
    void __cdecl `eh vector destructor iterator'(void * __ptr64,unsigned __int64,int,void
   (__cdecl*)(void * __ptr64))
   
   Library: Visual Studio 2010 Release */

void __cdecl
_eh_vector_destructor_iterator_
          (void *param_1,__uint64 param_2,int param_3,_func_void_void_ptr *param_4)

{
  void *pvVar1;
  uint uVar2;
  ulonglong uVar3;
  
  uVar3 = (ulonglong)param_3;
  pvVar1 = (void *)(uVar3 * param_2 + (longlong)param_1);
  while( true ) {
    uVar2 = (int)uVar3 - 1;
    uVar3 = (ulonglong)uVar2;
    if ((int)uVar2 < 0) break;
    pvVar1 = (void *)((longlong)pvVar1 - param_2);
    (*param_4)(pvVar1);
  }
  return;
}



// ===== sub_4F460  _onexit  size=176 =====

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2008 Release, Visual Studio 2010 Release, Visual Studio 2012 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  _onexit_t p_Var1;
  PVOID pvVar2;
  PVOID local_res10;
  PVOID local_res18 [2];
  
  local_res10 = DecodePointer(DAT_7ff6ce7cf9d0);
  if (local_res10 == (PVOID)0xffffffffffffffff) {
    p_Var1 = _onexit(_Func);
  }
  else {
    _lock(8);
    local_res10 = DecodePointer(DAT_7ff6ce7cf9d0);
    local_res18[0] = DecodePointer(DAT_7ff6ce7cf9c8);
    pvVar2 = EncodePointer(_Func);
    p_Var1 = (_onexit_t)__dllonexit(pvVar2,&local_res10,local_res18);
    DAT_7ff6ce7cf9d0 = EncodePointer(local_res10);
    DAT_7ff6ce7cf9c8 = EncodePointer(local_res18[0]);
    _unlock(8);
  }
  return p_Var1;
}



// ===== sub_4F510  atexit  size=23 =====

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2008 Release, Visual Studio 2010 Release, Visual Studio 2012 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}



// ===== sub_4F528  `eh_vector_constructor_iterator'  size=100 =====

/* Library Function - Single Match
    void __cdecl `eh vector constructor iterator'(void * __ptr64,unsigned __int64,int,void
   (__cdecl*)(void * __ptr64),void (__cdecl*)(void * __ptr64))
   
   Library: Visual Studio 2010 Release */

void __cdecl
_eh_vector_constructor_iterator_
          (void *param_1,__uint64 param_2,int param_3,_func_void_void_ptr *param_4,
          _func_void_void_ptr *param_5)

{
  int iVar1;
  
  for (iVar1 = 0; iVar1 < param_3; iVar1 = iVar1 + 1) {
    (*param_4)(param_1);
    param_1 = (void *)((longlong)param_1 + param_2);
  }
  return;
}



// ===== sub_4F58C  FUN_7ff6ce74f58c  size=101 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_7ff6ce74f58c(void)

{
  atexit(FUN_7ff6ce74fbf4);
  _DAT_7ff6ce7b67f4 = DAT_7ff6ce7b6d74;
  _DAT_7ff6ce7b67f0 =
       __wgetmainargs(&DAT_7ff6ce7b67d8,&DAT_7ff6ce7b67e8,&DAT_7ff6ce7b67e0,DAT_7ff6ce7b6d70,
                      &DAT_7ff6ce7b67f4);
  if (_DAT_7ff6ce7b67f0 < 0) {
    _amsg_exit(8);
  }
  return;
}



// ===== sub_4F5F4  TmainCRTStartup  size=339 =====

/* Library Function - Single Match
    __tmainCRTStartup
   
   Library: Visual Studio 2010 Release */

ulonglong TmainCRTStartup(void)

{
  void *pvVar1;
  bool bVar2;
  int iVar3;
  BOOL BVar4;
  void *pvVar5;
  ulonglong uVar6;
  wchar_t *in_R9;
  bool bVar7;
  
  pvVar1 = StackBase;
  bVar2 = false;
  while( true ) {
    pvVar5 = (void *)0x0;
    LOCK();
    bVar7 = DAT_7ff6ce7cf9b8 == (void *)0x0;
    if (bVar7) {
      DAT_7ff6ce7cf9b8 = pvVar1;
    }
    else {
      pvVar5 = DAT_7ff6ce7cf9b8;
    }
    UNLOCK();
    if (bVar7) goto LAB_7ff6ce74f63a;
    if (pvVar5 == pvVar1) break;
    Sleep(1000);
  }
  bVar2 = true;
LAB_7ff6ce74f63a:
  if (DAT_7ff6ce7cf9b4 == 1) {
    _amsg_exit(0x1f);
  }
  else if (DAT_7ff6ce7cf9b4 == 0) {
    DAT_7ff6ce7cf9b4 = 1;
    iVar3 = _initterm_e(&DAT_7ff6ce7527d8,&DAT_7ff6ce7527f0);
    if (iVar3 != 0) {
      return 0xff;
    }
  }
  else {
    DAT_7ff6ce7b67fc = 1;
  }
  if (DAT_7ff6ce7cf9b4 == 1) {
    _initterm(&DAT_7ff6ce752778,&DAT_7ff6ce7527d0);
    DAT_7ff6ce7cf9b4 = 2;
  }
  if (!bVar2) {
    LOCK();
    DAT_7ff6ce7cf9b8 = (void *)0x0;
    UNLOCK();
  }
  if ((DAT_7ff6ce7cf9c0 != (code *)0x0) &&
     (BVar4 = _IsNonwritableInCurrentImage((PBYTE)&DAT_7ff6ce7cf9c0), BVar4 != 0)) {
    (*DAT_7ff6ce7cf9c0)(0,2);
  }
  *(undefined8 *)__winitenv_exref = DAT_7ff6ce7b67e0;
  uVar6 = AchievementDaemon_Main(DAT_7ff6ce7b67d8,DAT_7ff6ce7b67e8,DAT_7ff6ce7b67e0,in_R9);
  DAT_7ff6ce7b67f8 = (uint)uVar6;
  if (DAT_7ff6ce7b67dc == 0) {
                    /* WARNING: Subroutine does not return */
    exit(DAT_7ff6ce7b67f8);
  }
  if (DAT_7ff6ce7b67fc == 0) {
    _cexit();
    uVar6 = (ulonglong)DAT_7ff6ce7b67f8;
  }
  return uVar6;
}



// ===== sub_4F774  mainCRTStartup  size=206 =====

/* WARNING: Removing unreachable block (ram,0x7ff6ce74f786) */

undefined8 mainCRTStartup(void)

{
  DAT_7ff6ce7b67dc = 0;
  __set_app_type(1);
  DAT_7ff6ce7cf9c8 = EncodePointer((PVOID)0xffffffffffffffff);
  DAT_7ff6ce7cf9d0 = DAT_7ff6ce7cf9c8;
  *(undefined4 *)_fmode_exref = DAT_7ff6ce7b6d7c;
  *(undefined4 *)_commode_exref = DAT_7ff6ce7b6d78;
  FUN_7ff6ce74fbbc();
  FUN_7ff6ce74fd10();
  if (DAT_7ff6ce7a41ec == 0) {
    __setusermatherr(FUN_7ff6ce74fd10);
  }
  if (DAT_7ff6ce7a41e8 == -1) {
    _configthreadlocale(-1);
  }
  return 0;
}



// ===== sub_4F844  FID_conflict:mainCRTStartup  size=18 =====

/* Library Function - Multiple Matches With Different Base Names
    mainCRTStartup
    wmainCRTStartup
   
   Library: Visual Studio 2010 Release */

void FID_conflict_mainCRTStartup(void)

{
  __security_init_cookie();
  TmainCRTStartup();
  return;
}



// ===== sub_4F85C  __GSHandlerCheckCommon  size=99 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* Library Function - Single Match
    __GSHandlerCheckCommon
   
   Libraries: Visual Studio 2008 Release, Visual Studio 2010 Release, Visual Studio 2019 Release */

longlong __GSHandlerCheckCommon(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  longlong lVar2;
  
  lVar1 = *(longlong *)(param_2 + 0x10);
  lVar2 = (ulonglong)*(uint *)(lVar1 + 8) + *(longlong *)(param_2 + 8);
  if ((*(byte *)(lVar2 + 3) & 0xf) != 0) {
    lVar1 = (longlong)(int)(*(byte *)(lVar2 + 3) & 0xfffffff0);
  }
  return lVar1;
}



// ===== sub_4F8C0  __GSHandlerCheck  size=29 =====

/* Library Function - Single Match
    __GSHandlerCheck
   
   Libraries: Visual Studio 2008 Release, Visual Studio 2010 Release, Visual Studio 2012 Release,
   Visual Studio 2019 Release */

undefined8
__GSHandlerCheck(undefined8 param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4);
  return 1;
}



// ===== sub_4F900  __chkstk  size=78 =====

/* WARNING: This is an inlined function */
/* Library Function - Single Match
    __chkstk
   
   Libraries: Visual Studio 2005, Visual Studio 2008, Visual Studio 2010, Visual Studio 2012 */

void __chkstk(void)

{
  undefined1 *in_RAX;
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 local_res8 [32];
  
  puVar1 = local_res8 + -(longlong)in_RAX;
  if (local_res8 < in_RAX) {
    puVar1 = (undefined1 *)0x0;
  }
  if (puVar1 < StackLimit) {
    puVar2 = StackLimit;
    do {
      puVar2 = puVar2 + -0x1000;
      *puVar2 = 0;
    } while ((undefined1 *)((ulonglong)puVar1 & 0xfffffffffffff000) != puVar2);
  }
  return;
}



// ===== sub_4F954  FUN_7ff6ce74f954  size=140 =====

undefined8 FUN_7ff6ce74f954(longlong param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  uint uVar1;
  longlong lVar2;
  uint uVar3;
  
  lVar2 = *(longlong *)(param_4 + 0x38);
  __GSHandlerCheckCommon(param_2,param_4);
  uVar1 = *(uint *)(lVar2 + 4);
  uVar3 = uVar1 & 2;
  if ((*(uint *)(param_1 + 4) & 0x66) == 0) {
    uVar3 = uVar1 & 1;
  }
  if (uVar3 != 0) {
                    /* WARNING: Subroutine does not return */
    __CxxFrameHandler3(param_1,param_2,param_3,param_4);
  }
  return 1;
}



// ===== sub_4F9F0  __report_gsfailure  size=330 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __report_gsfailure
   
   Libraries: Visual Studio 2005 Debug, Visual Studio 2005 Release, Visual Studio 2010 Debug, Visual
   Studio 2010 Release */

void __cdecl __report_gsfailure(uintptr_t _StackCookie)

{
  HANDLE hProcess;
  DWORD64 unaff_retaddr;
  uintptr_t local_res8 [4];
  PVOID local_48;
  ulonglong local_40;
  PRUNTIME_FUNCTION local_38;
  DWORD64 local_30;
  DWORD64 local_28;
  undefined8 local_20;
  undefined8 local_18;
  
  local_res8[0] = _StackCookie;
  RtlCaptureContext(&DAT_7ff6ce7b68a0);
  local_30 = DAT_7ff6ce7b6998;
  local_38 = RtlLookupFunctionEntry(DAT_7ff6ce7b6998,&local_28,(PUNWIND_HISTORY_TABLE)0x0);
  if (local_38 == (PRUNTIME_FUNCTION)0x0) {
    _DAT_7ff6ce7b6938 = local_res8;
    DAT_7ff6ce7b6998 = unaff_retaddr;
  }
  else {
    RtlVirtualUnwind(0,local_28,local_30,local_38,(PCONTEXT)&DAT_7ff6ce7b68a0,&local_48,&local_40,
                     (PKNONVOLATILE_CONTEXT_POINTERS)0x0);
  }
  _DAT_7ff6ce7b6810 = DAT_7ff6ce7b6998;
  _DAT_7ff6ce7b6920 = local_res8[0];
  _DAT_7ff6ce7b6800 = 0xc0000409;
  _DAT_7ff6ce7b6804 = 1;
  local_20 = DAT_7ff6ce7a41c0;
  local_18 = DAT_7ff6ce7a41c8;
  DAT_7ff6ce7b6898 = IsDebuggerPresent();
  __crt_debugger_hook(1);
  SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)0x0);
  UnhandledExceptionFilter((_EXCEPTION_POINTERS *)&PTR_DAT_7ff6ce7539c0);
  if (DAT_7ff6ce7b6898 == 0) {
    __crt_debugger_hook(1);
  }
  hProcess = GetCurrentProcess();
  TerminateProcess(hProcess,0xc0000409);
  return;
}



// ===== sub_4FB58  FUN_7ff6ce74fb58  size=64 =====

undefined8 FUN_7ff6ce74fb58(undefined8 *param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)*param_1;
  if (((*piVar2 == -0x1f928c9d) && (piVar2[6] == 4)) &&
     ((iVar1 = piVar2[8], iVar1 == 0x19930520 ||
      (((iVar1 == 0x19930521 || (iVar1 == 0x19930522)) || (iVar1 == 0x1994000)))))) {
                    /* WARNING: Subroutine does not return */
    terminate();
  }
  return 0;
}



// ===== sub_4FB9C  FUN_7ff6ce74fb9c  size=24 =====

undefined8 FUN_7ff6ce74fb9c(void)

{
  SetUnhandledExceptionFilter(FUN_7ff6ce74fb58);
  return 0;
}



// ===== sub_4FBBC  FUN_7ff6ce74fbbc  size=56 =====

void FUN_7ff6ce74fbbc(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_7ff6ce799be8; puVar1 < &DAT_7ff6ce799be8; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}



// ===== sub_4FBF4  FUN_7ff6ce74fbf4  size=56 =====

void FUN_7ff6ce74fbf4(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_7ff6ce799bf8; puVar1 < &DAT_7ff6ce799bf8; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}



// ===== sub_4FC40  _ValidateImageBase  size=47 =====

/* Library Function - Single Match
    _ValidateImageBase
   
   Libraries: Visual Studio 2008 Release, Visual Studio 2010 Release */

BOOL __cdecl _ValidateImageBase(PBYTE pImageBase)

{
  uint uVar1;
  
  if (*(short *)pImageBase != 0x5a4d) {
    return 0;
  }
  uVar1 = 0;
  if (*(int *)(pImageBase + *(int *)(pImageBase + 0x3c)) == 0x4550) {
    uVar1 = (uint)((short)*(int *)((longlong)(pImageBase + *(int *)(pImageBase + 0x3c)) + 0x18) ==
                  0x20b);
  }
  return uVar1;
}



// ===== sub_4FC70  _FindPESection  size=70 =====

/* Library Function - Single Match
    _FindPESection
   
   Libraries: Visual Studio 2008 Release, Visual Studio 2010 Release, Visual Studio 2019 Release */

PIMAGE_SECTION_HEADER __cdecl _FindPESection(PBYTE pImageBase,DWORD_PTR rva)

{
  int iVar1;
  PIMAGE_SECTION_HEADER p_Var2;
  uint uVar3;
  
  iVar1 = *(int *)(pImageBase + 0x3c);
  uVar3 = 0;
  p_Var2 = (PIMAGE_SECTION_HEADER)
           (pImageBase +
           (ulonglong)*(ushort *)(pImageBase + (longlong)iVar1 + 0x14) + 0x18 + (longlong)iVar1);
  if (*(ushort *)(pImageBase + (longlong)iVar1 + 6) != 0) {
    do {
      if ((p_Var2->VirtualAddress <= rva) &&
         (rva < (p_Var2->Misc).PhysicalAddress + p_Var2->VirtualAddress)) {
        return p_Var2;
      }
      uVar3 = uVar3 + 1;
      p_Var2 = p_Var2 + 1;
    } while (uVar3 < *(ushort *)(pImageBase + (longlong)iVar1 + 6));
  }
  return (PIMAGE_SECTION_HEADER)0x0;
}



// ===== sub_4FCC0  _IsNonwritableInCurrentImage  size=63 =====

/* Library Function - Single Match
    _IsNonwritableInCurrentImage
   
   Library: Visual Studio 2010 Release */

BOOL __cdecl _IsNonwritableInCurrentImage(PBYTE pTarget)

{
  BOOL BVar1;
  uint uVar2;
  PIMAGE_SECTION_HEADER p_Var3;
  IMAGE_DOS_HEADER *pImageBase;
  
  pImageBase = &IMAGE_DOS_HEADER_7ff6ce700000;
  BVar1 = _ValidateImageBase((PBYTE)&IMAGE_DOS_HEADER_7ff6ce700000);
  uVar2 = 0;
  if (BVar1 != 0) {
    p_Var3 = _FindPESection((PBYTE)pImageBase,(longlong)pTarget - (longlong)pImageBase);
    uVar2 = 0;
    if (p_Var3 != (PIMAGE_SECTION_HEADER)0x0) {
      uVar2 = ~(p_Var3->Characteristics >> 0x1f) & 1;
    }
  }
  return uVar2;
}



// ===== sub_4FD10  FUN_7ff6ce74fd10  size=3 =====

undefined8 FUN_7ff6ce74fd10(void)

{
  return 0;
}



// ===== sub_4FD14  __security_init_cookie  size=179 =====

/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2008 Release, Visual Studio 2010 Release */

void __cdecl __security_init_cookie(void)

{
  _FILETIME _Var1;
  DWORD DVar2;
  DWORD DVar3;
  DWORD DVar4;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  
  local_res8.dwLowDateTime = 0;
  local_res8.dwHighDateTime = 0;
  if (DAT_7ff6ce7a41c0 == 0x2b992ddfa232) {
    GetSystemTimeAsFileTime(&local_res8);
    _Var1 = local_res8;
    DVar2 = GetCurrentProcessId();
    DVar3 = GetCurrentThreadId();
    DVar4 = GetTickCount();
    QueryPerformanceCounter(&local_res10);
    DAT_7ff6ce7a41c0 =
         (local_res10.QuadPart ^
         (ulonglong)_Var1 ^ (ulonglong)DVar2 ^ (ulonglong)DVar3 ^ (ulonglong)DVar4) & 0xffffffffffff
    ;
    if (DAT_7ff6ce7a41c0 == 0x2b992ddfa232) {
      DAT_7ff6ce7a41c0 = 0x2b992ddfa233;
    }
  }
  DAT_7ff6ce7a41c8 = ~DAT_7ff6ce7a41c0;
  return;
}



// ===== sub_4FDE8  __GSHandlerCheck_SEH  size=148 =====

/* Library Function - Single Match
    __GSHandlerCheck_SEH
   
   Libraries: Visual Studio 2008 Release, Visual Studio 2010 Release, Visual Studio 2019 Release */

EXCEPTION_DISPOSITION
__GSHandlerCheck_SEH
          (_EXCEPTION_RECORD *param_1,void *param_2,_CONTEXT *param_3,_DISPATCHER_CONTEXT *param_4)

{
  uint uVar1;
  uint *puVar2;
  EXCEPTION_DISPOSITION EVar3;
  uint uVar4;
  
  puVar2 = *(uint **)(param_4 + 0x38);
  uVar1 = *puVar2;
  __GSHandlerCheckCommon(param_2,(longlong)param_4);
  uVar1 = puVar2[(ulonglong)uVar1 * 4 + 1];
  EVar3 = ExceptionContinueSearch;
  uVar4 = uVar1 & 2;
  if ((param_1->ExceptionFlags & 0x66) == 0) {
    uVar4 = uVar1 & 1;
  }
  if (uVar4 != 0) {
    EVar3 = __C_specific_handler(param_1,param_2,param_3,param_4);
  }
  return EVar3;
}



// ===== sub_4FE80  Unwind@7ff6ce74fe80  size=28 =====

void Unwind_7ff6ce74fe80(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_4FEA0  Unwind@7ff6ce74fea0  size=28 =====

void Unwind_7ff6ce74fea0(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_4FEC0  Unwind@7ff6ce74fec0  size=28 =====

void Unwind_7ff6ce74fec0(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_4FEE0  Unwind@7ff6ce74fee0  size=22 =====

void Unwind_7ff6ce74fee0(void)

{
  DAT_7ff6ce7b67a8 = DAT_7ff6ce7b67a8 & 0xfffffffe;
  return;
}



// ===== sub_4FF00  Unwind@7ff6ce74ff00  size=22 =====

void Unwind_7ff6ce74ff00(void)

{
  DAT_7ff6ce7b67c0 = DAT_7ff6ce7b67c0 & 0xfffffffe;
  return;
}



// ===== sub_4FF20  Unwind@7ff6ce74ff20  size=12 =====

void Unwind_7ff6ce74ff20(undefined8 param_1,longlong param_2)

{
  DataReader_InternalCtorA((undefined8 *)(param_2 + 0x40));
  return;
}



// ===== sub_4FF30  Catch_All@7ff6ce74ff30  size=54 =====

undefined * Catch_All_7ff6ce74ff30(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  
  lVar1 = *(longlong *)(param_2 + 0x68);
  *(longlong *)(param_2 + 0x68) = lVar1;
  uVar2 = ElReader_AllocWideBytes(*(longlong *)(param_2 + 0x60) + 0x20,lVar1 + 1);
  *(undefined8 *)(param_2 + 0x78) = uVar2;
  return &DAT_7ff6ce74157f;
}



// ===== sub_4FF70  Catch_All@7ff6ce74ff70  size=95 =====

void Catch_All_7ff6ce74ff70(undefined8 param_1,longlong param_2)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  undefined **ppuVar3;
  
  puVar1 = *(undefined8 **)(param_2 + 0x60);
  if (7 < (ulonglong)puVar1[3]) {
    uVar2 = *puVar1;
    ppuVar3 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar3 + 0x10))
              (ppuVar3,uVar2,
               L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
               ,0x4c);
  }
  puVar1[3] = 7;
  puVar1[2] = 0;
  *(undefined2 *)puVar1 = 0;
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_4FFE0  Unwind@7ff6ce74ffe0  size=12 =====

void Unwind_7ff6ce74ffe0(undefined8 param_1,longlong param_2)

{
  AliasMap_Destructor((undefined8 *)(param_2 + 0x40));
  return;
}



// ===== sub_4FFF0  Catch_All@7ff6ce74fff0  size=54 =====

undefined * Catch_All_7ff6ce74fff0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  
  lVar1 = *(longlong *)(param_2 + 0x68);
  *(longlong *)(param_2 + 0x68) = lVar1;
  uVar2 = ElReader_AllocWideBytes(*(longlong *)(param_2 + 0x60) + 0x20,lVar1 + 1);
  *(undefined8 *)(param_2 + 0x78) = uVar2;
  return &DAT_7ff6ce743d3f;
}



// ===== sub_50030  Catch_All@7ff6ce750030  size=95 =====

void Catch_All_7ff6ce750030(undefined8 param_1,longlong param_2)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  undefined **ppuVar3;
  
  puVar1 = *(undefined8 **)(param_2 + 0x60);
  if (7 < (ulonglong)puVar1[3]) {
    uVar2 = *puVar1;
    ppuVar3 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar3 + 0x10))
              (ppuVar3,uVar2,
               L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
               ,0x4c);
  }
  puVar1[3] = 7;
  puVar1[2] = 0;
  *(undefined2 *)puVar1 = 0;
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50090  Unwind@7ff6ce750090  size=39 =====

void Unwind_7ff6ce750090(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_500C0  Unwind@7ff6ce7500c0  size=12 =====

void Unwind_7ff6ce7500c0(undefined8 param_1,longlong param_2)

{
  WideString_Clear((undefined8 *)(param_2 + 0x40));
  return;
}



// ===== sub_500D0  Unwind@7ff6ce7500d0  size=28 =====

void Unwind_7ff6ce7500d0(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_500F0  Catch_All@7ff6ce7500f0  size=62 =====

void Catch_All_7ff6ce7500f0(undefined8 param_1,longlong param_2)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  
  puVar3 = *(undefined8 **)(param_2 + 0x60);
  puVar1 = *(undefined8 **)(param_2 + 0x70);
  if (puVar3 != puVar1) {
    uVar2 = *(undefined8 *)(param_2 + 0x78);
    do {
      WideString_Reset(uVar2,puVar3);
      puVar3 = puVar3 + 5;
    } while (puVar3 != puVar1);
  }
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50130  Unwind@7ff6ce750130  size=28 =====

void Unwind_7ff6ce750130(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_50150  Catch_All@7ff6ce750150  size=59 =====

void Catch_All_7ff6ce750150(undefined8 param_1,longlong param_2)

{
  undefined **ppuVar1;
  
  ppuVar1 = DataReader_GetAllocator(1);
  (**(code **)(*ppuVar1 + 0x10))
            (ppuVar1,*(undefined8 *)(param_2 + 0x50),
             L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
             ,0x4c);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50190  Catch_All@7ff6ce750190  size=46 =====

void Catch_All_7ff6ce750190(undefined8 param_1,longlong param_2)

{
  Heap1_Free(*(longlong *)(param_2 + 0x70) + 0x18,*(undefined8 *)(param_2 + 0x80));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_501C0  Unwind@7ff6ce7501c0  size=12 =====

void Unwind_7ff6ce7501c0(undefined8 param_1,longlong param_2)

{
  WideString_Clear((undefined8 *)(param_2 + 0x68));
  return;
}



// ===== sub_501D0  Unwind@7ff6ce7501d0  size=12 =====

void Unwind_7ff6ce7501d0(undefined8 param_1,longlong param_2)

{
  WideString_Clear((undefined8 *)(param_2 + 0x38));
  return;
}



// ===== sub_501E0  Unwind@7ff6ce7501e0  size=12 =====

void Unwind_7ff6ce7501e0(undefined8 param_1,longlong param_2)

{
  WideString_Clear((undefined8 *)(param_2 + 0x98));
  return;
}



// ===== sub_501F0  Unwind@7ff6ce7501f0  size=12 =====

void Unwind_7ff6ce7501f0(undefined8 param_1,longlong param_2)

{
  WideString_Clear((undefined8 *)(param_2 + 0x68));
  return;
}



// ===== sub_50200  Unwind@7ff6ce750200  size=12 =====

void Unwind_7ff6ce750200(undefined8 param_1,longlong param_2)

{
  AssociativeIndex_FreeNode(*(longlong *)(param_2 + 0x40));
  return;
}



// ===== sub_50210  Unwind@7ff6ce750210  size=16 =====

void Unwind_7ff6ce750210(undefined8 param_1,longlong param_2)

{
  RedBlackTree_ClearAlias(*(longlong *)(param_2 + 0x40) + 8);
  return;
}



// ===== sub_50220  Unwind@7ff6ce750220  size=12 =====

void Unwind_7ff6ce750220(undefined8 param_1,longlong param_2)

{
  AssociativeIndex_FreeNode(*(longlong *)(param_2 + 0x40));
  return;
}



// ===== sub_50230  Unwind@7ff6ce750230  size=12 =====

void Unwind_7ff6ce750230(undefined8 param_1,longlong param_2)

{
  WideString_Grow((undefined8 *)(param_2 + 0x30));
  return;
}



// ===== sub_50240  Unwind@7ff6ce750240  size=12 =====

void Unwind_7ff6ce750240(undefined8 param_1,longlong param_2)

{
  WideString_Clear((undefined8 *)(param_2 + 0x68));
  return;
}



// ===== sub_50250  Unwind@7ff6ce750250  size=28 =====

void Unwind_7ff6ce750250(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_50270  Unwind@7ff6ce750270  size=28 =====

void Unwind_7ff6ce750270(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_50290  Unwind@7ff6ce750290  size=12 =====

void Unwind_7ff6ce750290(undefined8 param_1,longlong param_2)

{
  BaseTable_Constructor(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_502A0  Unwind@7ff6ce7502a0  size=28 =====

void Unwind_7ff6ce7502a0(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_502C0  Unwind@7ff6ce7502c0  size=28 =====

void Unwind_7ff6ce7502c0(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_502E0  Unwind@7ff6ce7502e0  size=28 =====

void Unwind_7ff6ce7502e0(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_50300  Unwind@7ff6ce750300  size=28 =====

void Unwind_7ff6ce750300(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_50320  Unwind@7ff6ce750320  size=16 =====

void Unwind_7ff6ce750320(undefined8 param_1,longlong param_2)

{
  WideString_ClearAux(*(longlong *)(param_2 + 0x40) + 8);
  return;
}



// ===== sub_50330  Unwind@7ff6ce750330  size=12 =====

void Unwind_7ff6ce750330(undefined8 param_1,longlong param_2)

{
  AssociativeIndex_FreeNode(*(longlong *)(param_2 + 0x40));
  return;
}



// ===== sub_50340  Catch_All@7ff6ce750340  size=59 =====

void Catch_All_7ff6ce750340(undefined8 param_1,longlong param_2)

{
  undefined **ppuVar1;
  
  ppuVar1 = DataReader_GetAllocator(1);
  (**(code **)(*ppuVar1 + 0x10))
            (ppuVar1,*(undefined8 *)(param_2 + 0x40),
             L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
             ,0x4c);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50380  Unwind@7ff6ce750380  size=12 =====

void Unwind_7ff6ce750380(undefined8 param_1,longlong param_2)

{
  BaseTable_Constructor(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_50390  Unwind@7ff6ce750390  size=16 =====

void Unwind_7ff6ce750390(undefined8 param_1,longlong param_2)

{
  AssociativeIndex_Destructor((undefined8 *)(*(longlong *)(param_2 + 0x40) + 0x18));
  return;
}



// ===== sub_503A0  Catch_All@7ff6ce7503a0  size=22 =====

void Catch_All_7ff6ce7503a0(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_503C0  Catch_All@7ff6ce7503c0  size=22 =====

void Catch_All_7ff6ce7503c0(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_503E0  Unwind@7ff6ce7503e0  size=12 =====

void Unwind_7ff6ce7503e0(undefined8 param_1,longlong param_2)

{
  BaseTable_Constructor(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_503F0  Unwind@7ff6ce7503f0  size=16 =====

void Unwind_7ff6ce7503f0(undefined8 param_1,longlong param_2)

{
  PointerVector_Free((longlong *)(*(longlong *)(param_2 + 0x40) + 0x18));
  return;
}



// ===== sub_50400  Catch_All@7ff6ce750400  size=46 =====

void Catch_All_7ff6ce750400(undefined8 param_1,longlong param_2)

{
  Heap1_FreeAux(*(longlong *)(param_2 + 0x70) + 0x18,*(undefined8 *)(param_2 + 0x80));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50430  Catch_All@7ff6ce750430  size=46 =====

void Catch_All_7ff6ce750430(undefined8 param_1,longlong param_2)

{
  Heap1_FreeAux(*(longlong *)(param_2 + 0x90) + 0x18,*(undefined8 *)(param_2 + 0x38));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50460  Catch_All@7ff6ce750460  size=22 =====

void Catch_All_7ff6ce750460(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50477  FUN_7ff6ce750477  size=63 =====

undefined4 FUN_7ff6ce750477(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x38) = param_1;
  *(undefined8 *)(param_2 + 0x28) = param_1;
  *(undefined8 *)(param_2 + 0x30) = **(undefined8 **)(param_2 + 0x28);
  if (**(int **)(param_2 + 0x30) == -0x1f928c9d) {
                    /* WARNING: Subroutine does not return */
    terminate();
  }
  *(undefined4 *)(param_2 + 0x20) = 0;
  return *(undefined4 *)(param_2 + 0x20);
}



// ===== sub_504B8  fin$0  size=43 =====

/* Library Function - Single Match
    int `void __cdecl `eh vector destructor iterator'(void * __ptr64,unsigned __int64,int,void
   (__cdecl*)(void * __ptr64))'::`1'::fin$0
   
   Library: Visual Studio 2005 Release */

void `void___cdecl_`eh_vector_destructor_iterator'(void*___ptr64,unsigned___int64,int,void_(__cdecl*)(void*___ptr64))'
     ::__l1::fin_0(undefined8 param_1,longlong param_2)

{
  if (*(int *)(param_2 + 0x20) == 0) {
    __ArrayUnwind(*(void **)(param_2 + 0x60),*(__uint64 *)(param_2 + 0x68),*(int *)(param_2 + 0x70),
                  *(_func_void_void_ptr **)(param_2 + 0x78));
  }
  return;
}



// ===== sub_504E4  FUN_7ff6ce7504e4  size=26 =====

void FUN_7ff6ce7504e4(void)

{
  _unlock(8);
  return;
}



// ===== sub_504FF  FUN_7ff6ce7504ff  size=43 =====

void FUN_7ff6ce7504ff(undefined8 param_1,longlong param_2)

{
  if (*(int *)(param_2 + 0x20) == 0) {
    __ArrayUnwind(*(void **)(param_2 + 0x50),*(__uint64 *)(param_2 + 0x58),*(int *)(param_2 + 0x24),
                  *(_func_void_void_ptr **)(param_2 + 0x70));
  }
  return;
}



// ===== sub_5052B  FUN_7ff6ce75052b  size=29 =====

void FUN_7ff6ce75052b(_EXCEPTION_POINTERS *param_1)

{
  _XcptFilter(param_1->ExceptionRecord->ExceptionCode,param_1);
  return;
}



// ===== sub_50550  FUN_7ff6ce750550  size=33 =====

bool FUN_7ff6ce750550(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}



// ===== sub_50580  Catch_All@7ff6ce750580  size=22 =====

void Catch_All_7ff6ce750580(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_505A0  Unwind@7ff6ce7505a0  size=14 =====

void Unwind_7ff6ce7505a0(undefined8 param_1,longlong param_2)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce7505a7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  std::_Container_base12::~_Container_base12(*(_Container_base12 **)(param_2 + 0x40));
  return;
}



// ===== sub_505B0  Unwind@7ff6ce7505b0  size=12 =====

void Unwind_7ff6ce7505b0(undefined8 param_1,longlong param_2)

{
  SessionPool_deque_block_dtor(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_505C0  Unwind@7ff6ce7505c0  size=14 =====

void Unwind_7ff6ce7505c0(undefined8 param_1,longlong param_2)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce7505c7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  std::_Container_base12::~_Container_base12(*(_Container_base12 **)(param_2 + 0x40));
  return;
}



// ===== sub_505D0  Unwind@7ff6ce7505d0  size=12 =====

void Unwind_7ff6ce7505d0(undefined8 param_1,longlong param_2)

{
  Thread_Construct(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_505E0  Unwind@7ff6ce7505e0  size=12 =====

void Unwind_7ff6ce7505e0(undefined8 param_1,longlong param_2)

{
  Thread_Construct(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_505F0  Unwind@7ff6ce7505f0  size=16 =====

void Unwind_7ff6ce7505f0(undefined8 param_1,longlong param_2)

{
  Thread_CloseHandle((undefined8 *)(*(longlong *)(param_2 + 0x40) + 0x30));
  return;
}



// ===== sub_50600  Unwind@7ff6ce750600  size=16 =====

void Unwind_7ff6ce750600(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(param_2 + 0x40) + 0x38));
  return;
}



// ===== sub_50610  Unwind@7ff6ce750610  size=12 =====

void Unwind_7ff6ce750610(undefined8 param_1,longlong param_2)

{
  Thread_Construct(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_50680  Unwind@7ff6ce750680  size=12 =====

void Unwind_7ff6ce750680(undefined8 param_1,longlong param_2)

{
  RefCntHistoryMedia_Dtor(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_506B0  Catch_All@7ff6ce7506b0  size=52 =====

void Catch_All_7ff6ce7506b0(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x48),
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_506F0  Unwind@7ff6ce7506f0  size=12 =====

void Unwind_7ff6ce7506f0(undefined8 param_1,longlong param_2)

{
  Thread_Construct(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_50700  Unwind@7ff6ce750700  size=16 =====

void Unwind_7ff6ce750700(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(param_2 + 0x40) + 0x30));
  return;
}



// ===== sub_50710  Unwind@7ff6ce750710  size=16 =====

void Unwind_7ff6ce750710(undefined8 param_1,longlong param_2)

{
  Thread_CloseHandle((undefined8 *)(*(longlong *)(param_2 + 0x40) + 0x78));
  return;
}



// ===== sub_50720  Unwind@7ff6ce750720  size=19 =====

void Unwind_7ff6ce750720(undefined8 param_1,longlong param_2)

{
  StringBuilder_Release((longlong *)(*(longlong *)(param_2 + 0x40) + 0xa8));
  return;
}



// ===== sub_50740  Catch_All@7ff6ce750740  size=22 =====

void Catch_All_7ff6ce750740(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50760  Catch_All@7ff6ce750760  size=22 =====

void Catch_All_7ff6ce750760(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50780  Catch_All@7ff6ce750780  size=52 =====

void Catch_All_7ff6ce750780(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x70),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_507C0  Catch_All@7ff6ce7507c0  size=22 =====

void Catch_All_7ff6ce7507c0(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_507E0  Catch_All@7ff6ce7507e0  size=22 =====

void Catch_All_7ff6ce7507e0(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50800  Catch_All@7ff6ce750800  size=22 =====

void Catch_All_7ff6ce750800(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50820  Catch_All@7ff6ce750820  size=52 =====

void Catch_All_7ff6ce750820(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x48),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_50860  Catch_All@7ff6ce750860  size=52 =====

void Catch_All_7ff6ce750860(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x48),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_508A0  Catch_All@7ff6ce7508a0  size=52 =====

void Catch_All_7ff6ce7508a0(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x48),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_508E0  Unwind@7ff6ce7508e0  size=12 =====

void Unwind_7ff6ce7508e0(undefined8 param_1,longlong param_2)

{
  Daemon_Destruct(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_509C0  Unwind@7ff6ce7509c0  size=12 =====

void Unwind_7ff6ce7509c0(undefined8 param_1,longlong param_2)

{
  RefCntObject_Ctor(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_50A20  FUN_7ff6ce750a20  size=17 =====

undefined8 FUN_7ff6ce750a20(void)

{
  return 0;
}



// ===== sub_50A40  Unwind@7ff6ce750a40  size=12 =====

void Unwind_7ff6ce750a40(undefined8 param_1,longlong param_2)

{
  Timer_CtorInline(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_50A50  Unwind@7ff6ce750a50  size=16 =====

void Unwind_7ff6ce750a50(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(*(longlong *)(param_2 + 0x40) + 0x68));
  return;
}



// ===== sub_50A60  Unwind@7ff6ce750a60  size=19 =====

void Unwind_7ff6ce750a60(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(*(longlong *)(param_2 + 0x40) + 0x88));
  return;
}



// ===== sub_50A80  Unwind@7ff6ce750a80  size=19 =====

void Unwind_7ff6ce750a80(undefined8 param_1,longlong param_2)

{
  DataManager_DtorAliasVector(*(longlong *)(param_2 + 0x60) + 0xe88);
  return;
}



// ===== sub_50AA0  Unwind@7ff6ce750aa0  size=19 =====

void Unwind_7ff6ce750aa0(undefined8 param_1,longlong param_2)

{
  Thread_Destroy(*(longlong *)(param_2 + 0x60) + 0xea8);
  return;
}



// ===== sub_50AC0  dtor$21  size=49 =====

/* Library Function - Multiple Matches With Different Base Names
    int `protected: __cdecl CMFCVisualManagerOffice2007::CMFCVisualManagerOffice2007(void)
   __ptr64'::`1'::dtor$102
    int `protected: virtual __cdecl CMFCVisualManagerOffice2007::~CMFCVisualManagerOffice2007(void)
   __ptr64'::`1'::dtor$102
    int `protected: __cdecl CMFCVisualManagerOffice2007::CMFCVisualManagerOffice2007(void)
   __ptr64'::`1'::dtor$103
    int `protected: virtual __cdecl CMFCVisualManagerOffice2007::~CMFCVisualManagerOffice2007(void)
   __ptr64'::`1'::dtor$103
     69 names - too many to list
   
   Library: Visual Studio 2010 Release */

void `public:___cdecl_CMFCVisualManagerWindows7::CMFCVisualManagerWindows7(void)___ptr64'::__l1::
     dtor_21(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_
            ((void *)(*(longlong *)(param_2 + 0x60) + 0xec8),0x20,0x38,
             DataManager_DtorRegisterVector);
  return;
}



// ===== sub_50B00  dtor$21  size=49 =====

/* Library Function - Multiple Matches With Different Base Names
    int `protected: __cdecl CMFCVisualManagerOffice2007::CMFCVisualManagerOffice2007(void)
   __ptr64'::`1'::dtor$102
    int `protected: virtual __cdecl CMFCVisualManagerOffice2007::~CMFCVisualManagerOffice2007(void)
   __ptr64'::`1'::dtor$102
    int `protected: __cdecl CMFCVisualManagerOffice2007::CMFCVisualManagerOffice2007(void)
   __ptr64'::`1'::dtor$103
    int `protected: virtual __cdecl CMFCVisualManagerOffice2007::~CMFCVisualManagerOffice2007(void)
   __ptr64'::`1'::dtor$103
     69 names - too many to list
   
   Library: Visual Studio 2010 Release */

void `public:___cdecl_CMFCVisualManagerWindows7::CMFCVisualManagerWindows7(void)___ptr64'::__l1::
     dtor_21(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_
            ((void *)(*(longlong *)(param_2 + 0x60) + 0x15c8),0x20,0x38,
             DataManager_DtorRegisterVector);
  return;
}



// ===== sub_50B40  Unwind@7ff6ce750b40  size=12 =====

void Unwind_7ff6ce750b40(undefined8 param_1,longlong param_2)

{
  StdTreeDestroy(*(longlong *)(param_2 + 0x40));
  return;
}



// ===== sub_50B50  Unwind@7ff6ce750b50  size=12 =====

void Unwind_7ff6ce750b50(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection(*(LPCRITICAL_SECTION *)(param_2 + 0x40));
  return;
}



// ===== sub_50B60  Unwind@7ff6ce750b60  size=12 =====

void Unwind_7ff6ce750b60(undefined8 param_1,longlong param_2)

{
  RedBlackTree_FreeNode(*(longlong *)(param_2 + 0x40));
  return;
}



// ===== sub_50B70  Unwind@7ff6ce750b70  size=45 =====

void Unwind_7ff6ce750b70(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x480),0x208,0x40,FUN_7ff6ce7322a0);
  return;
}



// ===== sub_50BA0  Unwind@7ff6ce750ba0  size=12 =====

void Unwind_7ff6ce750ba0(undefined8 param_1,longlong param_2)

{
  FUN_7ff6ce7322a0(param_2 + 0x60);
  return;
}



// ===== sub_50BB0  Unwind@7ff6ce750bb0  size=12 =====

void Unwind_7ff6ce750bb0(undefined8 param_1,longlong param_2)

{
  FUN_7ff6ce7322a0(param_2 + 0x270);
  return;
}



// ===== sub_50BC0  Unwind@7ff6ce750bc0  size=12 =====

void Unwind_7ff6ce750bc0(undefined8 param_1,longlong param_2)

{
  FUN_7ff6ce7322a0(param_2 + 0xeb0);
  return;
}



// ===== sub_50C60  Unwind@7ff6ce750c60  size=12 =====

void Unwind_7ff6ce750c60(undefined8 param_1,longlong param_2)

{
  FUN_7ff6ce7322a0(param_2 + 0x880);
  return;
}



// ===== sub_50CD0  FUN_7ff6ce750cd0  size=33 =====

void FUN_7ff6ce750cd0(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x28) = param_1;
  *(undefined8 *)(param_2 + 0x20) = param_1;
  CrashHandler_Filter(*(undefined8 **)(param_2 + 0x20));
  return;
}



// ===== sub_50D00  Unwind@7ff6ce750d00  size=12 =====

void Unwind_7ff6ce750d00(undefined8 param_1,longlong param_2)

{
  AchievementEvent_VtableDelete(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_50D10  Unwind@7ff6ce750d10  size=12 =====

void Unwind_7ff6ce750d10(undefined8 param_1,longlong param_2)

{
  TableIterator_Release((longlong *)(param_2 + 0x48));
  return;
}



// ===== sub_50D20  Unwind@7ff6ce750d20  size=12 =====

void Unwind_7ff6ce750d20(undefined8 param_1,longlong param_2)

{
  TableIterator_Release((longlong *)(param_2 + 0x58));
  return;
}



// ===== sub_50D30  Unwind@7ff6ce750d30  size=12 =====

void Unwind_7ff6ce750d30(undefined8 param_1,longlong param_2)

{
  StdVectorDestroy((longlong *)(param_2 + 0x48));
  return;
}



// ===== sub_50D40  Unwind@7ff6ce750d40  size=12 =====

void Unwind_7ff6ce750d40(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection(*(LPCRITICAL_SECTION *)(param_2 + 0x40));
  return;
}



// ===== sub_50D50  Unwind@7ff6ce750d50  size=16 =====

void Unwind_7ff6ce750d50(undefined8 param_1,longlong param_2)

{
  GameChannelMgr_Dtor(*(longlong *)(param_2 + 0x40) + 0x28);
  return;
}



// ===== sub_50EC0  Unwind@7ff6ce750ec0  size=12 =====

void Unwind_7ff6ce750ec0(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection(*(LPCRITICAL_SECTION *)(param_2 + 0x40));
  return;
}



// ===== sub_50EE0  Unwind@7ff6ce750ee0  size=12 =====

void Unwind_7ff6ce750ee0(undefined8 param_1,longlong param_2)

{
  FUN_7ff6ce7322a0(param_2 + 0x50);
  return;
}



// ===== sub_50F40  Unwind@7ff6ce750f40  size=12 =====

void Unwind_7ff6ce750f40(undefined8 param_1,longlong param_2)

{
  RefCntObject_dtor_thunk(*(undefined8 **)(param_2 + 0x50));
  return;
}



// ===== sub_50FB0  Unwind@7ff6ce750fb0  size=12 =====

void Unwind_7ff6ce750fb0(undefined8 param_1,longlong param_2)

{
  RefCntObject_dtor_thunk(*(undefined8 **)(param_2 + 0x50));
  return;
}



// ===== sub_50FC0  Unwind@7ff6ce750fc0  size=16 =====

void Unwind_7ff6ce750fc0(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(param_2 + 0x50) + 0x30));
  return;
}



// ===== sub_50FD0  Unwind@7ff6ce750fd0  size=16 =====

void Unwind_7ff6ce750fd0(undefined8 param_1,longlong param_2)

{
  FUN_7ff6ce72fac0(*(longlong *)(param_2 + 0x50) + 0x58);
  return;
}



// ===== sub_50FE0  Unwind@7ff6ce750fe0  size=14 =====

void Unwind_7ff6ce750fe0(undefined8 param_1,longlong param_2)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce750fe7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  std::_Container_base12::~_Container_base12(*(_Container_base12 **)(param_2 + 0x60));
  return;
}



// ===== sub_50FF0  Unwind@7ff6ce750ff0  size=19 =====

void Unwind_7ff6ce750ff0(undefined8 param_1,longlong param_2)

{
  SessionPool_deque_dtor((undefined8 *)(*(longlong *)(param_2 + 0x50) + 0xa0));
  return;
}



// ===== sub_51010  Unwind@7ff6ce751010  size=12 =====

void Unwind_7ff6ce751010(undefined8 param_1,longlong param_2)

{
  RefCntObject_Ctor(*(undefined8 **)(param_2 + 0x50));
  return;
}



// ===== sub_51070  Catch_All@7ff6ce751070  size=52 =====

void Catch_All_7ff6ce751070(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x40),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_510B0  Catch_All@7ff6ce7510b0  size=52 =====

void Catch_All_7ff6ce7510b0(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x40),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_510F0  Catch_All@7ff6ce7510f0  size=52 =====

void Catch_All_7ff6ce7510f0(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x40),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_51130  Unwind@7ff6ce751130  size=28 =====

void Unwind_7ff6ce751130(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_51150  Catch_All@7ff6ce751150  size=52 =====

void Catch_All_7ff6ce751150(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x40),
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_51190  Catch_All@7ff6ce751190  size=52 =====

void Catch_All_7ff6ce751190(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x40),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_511D0  Catch_All@7ff6ce7511d0  size=52 =====

void Catch_All_7ff6ce7511d0(undefined8 param_1,longlong param_2)

{
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_2 + 0x40),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}



// ===== sub_51210  Unwind@7ff6ce751210  size=12 =====

void Unwind_7ff6ce751210(undefined8 param_1,longlong param_2)

{
  FUN_7ff6ce734420((undefined8 *)(param_2 + 0x50));
  return;
}



// ===== sub_51220  Unwind@7ff6ce751220  size=12 =====

void Unwind_7ff6ce751220(undefined8 param_1,longlong param_2)

{
  FUN_7ff6ce732c20((undefined8 *)(param_2 + 0x80));
  return;
}



// ===== sub_51230  Unwind@7ff6ce751230  size=12 =====

void Unwind_7ff6ce751230(undefined8 param_1,longlong param_2)

{
  Packet_Release((longlong *)(param_2 + 0x48));
  return;
}



// ===== sub_51240  Unwind@7ff6ce751240  size=12 =====

void Unwind_7ff6ce751240(undefined8 param_1,longlong param_2)

{
  DynamicRefCntObj_Dtor0(*(undefined8 **)(param_2 + 0x40));
  return;
}



// ===== sub_51250  Unwind@7ff6ce751250  size=28 =====

void Unwind_7ff6ce751250(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_51270  Unwind@7ff6ce751270  size=12 =====

void Unwind_7ff6ce751270(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection(*(LPCRITICAL_SECTION *)(param_2 + 0x58));
  return;
}



// ===== sub_51280  Unwind@7ff6ce751280  size=16 =====

void Unwind_7ff6ce751280(undefined8 param_1,longlong param_2)

{
  Thread_CloseHandle((undefined8 *)(*(longlong *)(param_2 + 0x28) + 0x28));
  return;
}



// ===== sub_51290  Unwind@7ff6ce751290  size=12 =====

void Unwind_7ff6ce751290(undefined8 param_1,longlong param_2)

{
  TableIterator_Release((longlong *)(param_2 + 0x50));
  return;
}



// ===== sub_512A0  Unwind@7ff6ce7512a0  size=12 =====

void Unwind_7ff6ce7512a0(undefined8 param_1,longlong param_2)

{
  TableIterator_Release((longlong *)(param_2 + 0x40));
  return;
}



// ===== sub_512B0  Unwind@7ff6ce7512b0  size=12 =====

void Unwind_7ff6ce7512b0(undefined8 param_1,longlong param_2)

{
  TableIterator_Release((longlong *)(param_2 + 0x40));
  return;
}



// ===== sub_512C0  Unwind@7ff6ce7512c0  size=12 =====

void Unwind_7ff6ce7512c0(undefined8 param_1,longlong param_2)

{
  TableIterator_Release((longlong *)(param_2 + 0x40));
  return;
}



// ===== sub_512D0  Unwind@7ff6ce7512d0  size=12 =====

void Unwind_7ff6ce7512d0(undefined8 param_1,longlong param_2)

{
  TableIterator_Release((longlong *)(param_2 + 0x40));
  return;
}



// ===== sub_512E0  Unwind@7ff6ce7512e0  size=12 =====

void Unwind_7ff6ce7512e0(undefined8 param_1,longlong param_2)

{
  Thread_Construct(*(undefined8 **)(param_2 + 0x60));
  return;
}



// ===== sub_512F0  Unwind@7ff6ce7512f0  size=16 =====

void Unwind_7ff6ce7512f0(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(param_2 + 0x60) + 0x30));
  return;
}



// ===== sub_51300  Unwind@7ff6ce751300  size=19 =====

void Unwind_7ff6ce751300(undefined8 param_1,longlong param_2)

{
  Thread_CloseHandle((undefined8 *)(*(longlong *)(param_2 + 0x60) + 0x98));
  return;
}



// ===== sub_51320  Unwind@7ff6ce751320  size=19 =====

void Unwind_7ff6ce751320(undefined8 param_1,longlong param_2)

{
  Thread_Destroy(*(longlong *)(param_2 + 0x60) + 0xb8);
  return;
}



// ===== sub_51340  Unwind@7ff6ce751340  size=19 =====

void Unwind_7ff6ce751340(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(*(longlong *)(param_2 + 0x60) + 0xd8));
  return;
}



// ===== sub_51360  Unwind@7ff6ce751360  size=19 =====

void Unwind_7ff6ce751360(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(*(longlong *)(param_2 + 0x60) + 0xf8));
  return;
}



// ===== sub_51380  Unwind@7ff6ce751380  size=19 =====

void Unwind_7ff6ce751380(undefined8 param_1,longlong param_2)

{
  TimerQueue_Destroy((undefined8 *)(*(longlong *)(param_2 + 0x60) + 0x128));
  return;
}



// ===== sub_513A0  Unwind@7ff6ce7513a0  size=19 =====

void Unwind_7ff6ce7513a0(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(*(longlong *)(param_2 + 0x60) + 0x1a0));
  return;
}



// ===== sub_513C0  Unwind@7ff6ce7513c0  size=19 =====

void Unwind_7ff6ce7513c0(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(*(longlong *)(param_2 + 0x60) + 0x1c0));
  return;
}



// ===== sub_513E0  Unwind@7ff6ce7513e0  size=19 =====

void Unwind_7ff6ce7513e0(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(*(longlong *)(param_2 + 0x60) + 0x1e0));
  return;
}



// ===== sub_51400  Unwind@7ff6ce751400  size=19 =====

void Unwind_7ff6ce751400(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(*(longlong *)(param_2 + 0x60) + 0x200));
  return;
}



// ===== sub_51420  Unwind@7ff6ce751420  size=19 =====

void Unwind_7ff6ce751420(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(*(longlong *)(param_2 + 0x60) + 0x220));
  return;
}



// ===== sub_51440  Unwind@7ff6ce751440  size=37 =====

void Unwind_7ff6ce751440(undefined8 param_1,longlong param_2)

{
  RefCntObject_DeleteOperator(*(undefined8 *)(param_2 + 0x68));
  return;
}



// ===== sub_51470  Unwind@7ff6ce751470  size=34 =====

void Unwind_7ff6ce751470(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_514A0  Unwind@7ff6ce7514a0  size=12 =====

void Unwind_7ff6ce7514a0(undefined8 param_1,longlong param_2)

{
  Thread_Construct(*(undefined8 **)(param_2 + 0x98));
  return;
}



// ===== sub_514B0  Unwind@7ff6ce7514b0  size=28 =====

void Unwind_7ff6ce7514b0(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_514D0  Unwind@7ff6ce7514d0  size=16 =====

void Unwind_7ff6ce7514d0(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(param_2 + 0x50) + 0x28));
  return;
}



// ===== sub_514E0  Unwind@7ff6ce7514e0  size=16 =====

void Unwind_7ff6ce7514e0(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(param_2 + 0x50) + 0x28));
  return;
}



// ===== sub_514F0  Unwind@7ff6ce7514f0  size=16 =====

void Unwind_7ff6ce7514f0(undefined8 param_1,longlong param_2)

{
  DeleteCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(param_2 + 0x50) + 0x28));
  return;
}



// ===== sub_51500  Unwind@7ff6ce751500  size=34 =====

void Unwind_7ff6ce751500(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_51530  Unwind@7ff6ce751530  size=28 =====

void Unwind_7ff6ce751530(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_51550  Unwind@7ff6ce751550  size=28 =====

void Unwind_7ff6ce751550(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_51570  Unwind@7ff6ce751570  size=28 =====

void Unwind_7ff6ce751570(void)

{
  DeleteOperator_Forbidden();
  return;
}



// ===== sub_51590  Unwind@7ff6ce751590  size=12 =====

void Unwind_7ff6ce751590(undefined8 param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  AchievementDaemon_DtorImpl((undefined8 *)(param_2 + 0x30),param_2,param_3,param_4);
  return;
}



// ===== sub_515A0  Unwind@7ff6ce7515a0  size=12 =====

void Unwind_7ff6ce7515a0(undefined8 param_1,longlong param_2)

{
  Daemon_Destruct((undefined8 *)(param_2 + 0x30));
  return;
}



// ===== sub_515B0  Unwind@7ff6ce7515b0  size=19 =====

void Unwind_7ff6ce7515b0(undefined8 param_1,longlong param_2)

{
  AchievementGameSessionHandler_SetBaseVtable((undefined8 *)(param_2 + 0x780));
  return;
}



// ===== sub_515D0  Unwind@7ff6ce7515d0  size=19 =====

void Unwind_7ff6ce7515d0(undefined8 param_1,longlong param_2)

{
  AchievementGameSessionHandler_SetBaseVtable((undefined8 *)(param_2 + 0x790));
  return;
}



// ===== sub_515F0  Unwind@7ff6ce7515f0  size=12 =====

void Unwind_7ff6ce7515f0(undefined8 param_1,longlong param_2)

{
  Packet_Release((longlong *)(param_2 + 0x38));
  return;
}



// ===== sub_51600  Unwind@7ff6ce751600  size=12 =====

void Unwind_7ff6ce751600(undefined8 param_1,longlong param_2)

{
  Packet_Release((longlong *)(param_2 + 0x38));
  return;
}



// ===== sub_51610  Unwind@7ff6ce751610  size=12 =====

void Unwind_7ff6ce751610(undefined8 param_1,longlong param_2)

{
  PerfCounters_Unlock((longlong *)(param_2 + 0x28));
  return;
}



// ===== sub_51620  Unwind@7ff6ce751620  size=12 =====

void Unwind_7ff6ce751620(undefined8 param_1,longlong param_2)

{
  Stmt_Release((longlong *)(param_2 + 0x58));
  return;
}



// ===== sub_51630  Unwind@7ff6ce751630  size=12 =====

void Unwind_7ff6ce751630(undefined8 param_1,longlong param_2)

{
  Stmt_Release((longlong *)(param_2 + 0x78));
  return;
}



// ===== sub_51640  Unwind@7ff6ce751640  size=12 =====

void Unwind_7ff6ce751640(undefined8 param_1,longlong param_2)

{
  Stmt_Release((longlong *)(param_2 + 0x68));
  return;
}



// ===== sub_51650  Unwind@7ff6ce751650  size=12 =====

void Unwind_7ff6ce751650(undefined8 param_1,longlong param_2)

{
  Stmt_Release((longlong *)(param_2 + 0x98));
  return;
}



// ===== sub_51660  Unwind@7ff6ce751660  size=12 =====

void Unwind_7ff6ce751660(undefined8 param_1,longlong param_2)

{
  Stmt_Release((longlong *)(param_2 + 0x88));
  return;
}



// ===== sub_51670  Unwind@7ff6ce751670  size=12 =====

void Unwind_7ff6ce751670(undefined8 param_1,longlong param_2)

{
  Stmt_Release((longlong *)(param_2 + 0xd0));
  return;
}



// ===== sub_51680  Unwind@7ff6ce751680  size=12 =====

void Unwind_7ff6ce751680(undefined8 param_1,longlong param_2)

{
  Stmt_Release((longlong *)(param_2 + 0xc0));
  return;
}



// ===== sub_51690  Unwind@7ff6ce751690  size=16 =====

void Unwind_7ff6ce751690(undefined8 param_1,longlong param_2)

{
  Packet_Release((longlong *)(param_2 + 0x58));
  return;
}



// ===== sub_516A0  Unwind@7ff6ce7516a0  size=12 =====

void Unwind_7ff6ce7516a0(undefined8 param_1,longlong param_2)

{
  Packet_ReleaseThunk(param_2 + 0x50);
  return;
}



// ===== sub_516B0  Unwind@7ff6ce7516b0  size=12 =====

void Unwind_7ff6ce7516b0(undefined8 param_1,longlong param_2)

{
  Vector_Destroy24((longlong *)(param_2 + 0x28));
  return;
}



// ===== sub_516C0  Unwind@7ff6ce7516c0  size=12 =====

void Unwind_7ff6ce7516c0(void)

{
  Thread_Construct(&PTR_PTR_7ff6ce7cf710);
  return;
}



// ===== sub_51710  FUN_7ff6ce751710  size=25 =====

void FUN_7ff6ce751710(void)

{
  AlertSender_Startup();
  atexit(FUN_7ff6ce751870);
  return;
}



// ===== sub_51730  FUN_7ff6ce751730  size=33 =====

void FUN_7ff6ce751730(void)

{
  InitializeCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf8c0);
  atexit(FUN_7ff6ce7518c0);
  return;
}



// ===== sub_51780  FUN_7ff6ce751780  size=38 =====

void FUN_7ff6ce751780(void)

{
  InitializeCriticalSectionAndSpinCount((LPCRITICAL_SECTION)&DAT_7ff6ce7cf960,4000);
  atexit(FUN_7ff6ce751930);
  return;
}



// ===== sub_517B0  FUN_7ff6ce7517b0  size=38 =====

void FUN_7ff6ce7517b0(void)

{
  InitializeCriticalSectionAndSpinCount((LPCRITICAL_SECTION)&DAT_7ff6ce7cf988,4000);
  atexit(FUN_7ff6ce751940);
  return;
}



// ===== sub_517E0  FUN_7ff6ce7517e0  size=54 =====

void FUN_7ff6ce7517e0(void)

{
  DAT_7ff6ce7b06e0 = HeapCreate(0,0,0);
  PTR_PTR_7ff6ce7b06d8 = (undefined *)&PTR_FUN_7ff6ce792dd0;
  atexit(FUN_7ff6ce751950);
  return;
}



// ===== sub_51860  FUN_7ff6ce751860  size=15 =====

void FUN_7ff6ce751860(void)

{
  PTR_vftable_7ff6ce7b00d8 = (undefined *)DrTable::vftable;
  return;
}



// ===== sub_51870  FUN_7ff6ce751870  size=72 =====

void FUN_7ff6ce751870(void)

{
  PTR_PTR_7ff6ce7cf710 = (undefined *)&PTR_AlertSender_Destroy_7ff6ce78e110;
  AlertSender_Shutdown(0x7ff6ce7cf710);
  DeleteCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf880);
  PTR_PTR_7ff6ce7cf710 = (undefined *)Thread::vftable;
  return;
}



// ===== sub_518C0  FUN_7ff6ce7518c0  size=14 =====

void FUN_7ff6ce7518c0(void)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce7518c7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DeleteCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf8c0);
  return;
}



// ===== sub_518D0  FUN_7ff6ce7518d0  size=83 =====

void FUN_7ff6ce7518d0(void)

{
  if (DAT_7ff6ce7b7794 != '\0') {
    if (DAT_7ff6ce7cf8f0 != 0) {
      (*DAT_7ff6ce7cf908)();
      DAT_7ff6ce7cf8f0 = 0;
    }
    if (DAT_7ff6ce7cf8f8 != (HMODULE)0x0) {
      FreeLibrary(DAT_7ff6ce7cf8f8);
      DAT_7ff6ce7cf8f8 = (HMODULE)0x0;
    }
    DAT_7ff6ce7b7794 = '\0';
  }
  return;
}



// ===== sub_51930  FUN_7ff6ce751930  size=14 =====

void FUN_7ff6ce751930(void)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce751937. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DeleteCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf960);
  return;
}



// ===== sub_51940  FUN_7ff6ce751940  size=14 =====

void FUN_7ff6ce751940(void)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce751947. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DeleteCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf988);
  return;
}



// ===== sub_51950  FUN_7ff6ce751950  size=50 =====

void FUN_7ff6ce751950(void)

{
  PTR_PTR_7ff6ce7b06d8 = (undefined *)&PTR_FUN_7ff6ce792dd0;
  HeapDestroy(DAT_7ff6ce7b06e0);
  PTR_PTR_7ff6ce7b06d8 = (undefined *)&PTR_LAB_7ff6ce7949e0;
  return;
}



// ===== sub_51990  FUN_7ff6ce751990  size=12 =====

void FUN_7ff6ce751990(void)

{
  DataReader_HeapDestructor(&PTR_PTR_7ff6ce7b6798);
  return;
}



// ===== sub_519A0  FUN_7ff6ce7519a0  size=12 =====

void FUN_7ff6ce7519a0(void)

{
  DataReader_HeapDestructor(&PTR_PTR_7ff6ce7b67b0);
  return;
}


