// #### module: DelayedRelease.cpp   (22 functions) ####

// ===== sub_27750  GetHostNameEx  size=348 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

int GetHostNameEx(LPWSTR param_1)

{
  int iVar1;
  char *lpMultiByteStr;
  undefined1 auStackY_608 [32];
  WSADATA local_5c8;
  char local_428 [1040];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_608;
  htons(0);
  if (param_1 == (LPWSTR)0x0) {
    iVar1 = 3;
  }
  else {
    iVar1 = WSAStartup(0x202,&local_5c8);
    if (iVar1 == 0) {
      iVar1 = gethostname(local_428,0x401);
      if (iVar1 == 0) {
        param_1[0xff] = L'\0';
        MultiByteToWideChar(0,0,local_428,-1,param_1,0xff);
        iVar1 = 0;
      }
      else {
        iVar1 = 5;
      }
      WSACleanup();
      if (iVar1 == 0) {
        if (*param_1 != L'\0') {
          do {
            if (*param_1 == L'.') {
              *param_1 = L'\0';
              return 0;
            }
            param_1 = param_1 + 1;
          } while (*param_1 != L'\0');
          return 0;
        }
      }
      else {
        lpMultiByteStr = inet_ntoa((in_addr)0x0);
        param_1[0xff] = L'\0';
        MultiByteToWideChar(0,0,lpMultiByteStr,-1,param_1,0xff);
      }
    }
    else {
      iVar1 = 4;
    }
  }
  return iVar1;
}



// ===== sub_278B0  GetAllIpAddresses  size=788 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined4 GetAllIpAddresses(LPCWSTR param_1,int *param_2,longlong param_3)

{
  int iVar1;
  undefined4 uVar2;
  longlong lVar3;
  hostent *phVar4;
  longlong lVar5;
  void *_Memory;
  longlong lVar6;
  longlong lVar7;
  char **ppcVar8;
  int iVar9;
  uint uVar10;
  longlong lVar11;
  void *pvVar12;
  undefined1 auStackY_678 [32];
  longlong local_630 [7];
  WSADATA local_5f8;
  char local_458 [1023];
  undefined2 local_59;
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_678;
  if ((param_3 == 0) || (lVar11 = (longlong)*param_2, *param_2 < 1)) {
    return 3;
  }
  *param_2 = 0;
  iVar9 = 0;
  iVar1 = WSAStartup(0x202,&local_5f8);
  if (iVar1 == 0) {
    if (param_1 == (LPCWSTR)0x0) {
      iVar1 = gethostname(local_458,0x401);
      if (iVar1 == 0) {
        WSACleanup();
        *param_2 = 0;
        return 5;
      }
    }
    else {
      local_59 = 0;
      WideCharToMultiByte(0,0,param_1,-1,local_458,0x400,(LPCSTR)0x0,(LPBOOL)0x0);
    }
    local_630[1] = 0x200000000;
    local_630[2] = 0x600000001;
    local_630[0] = 0;
    local_630[3] = 0;
    local_630[4] = 0;
    local_630[5] = 0;
    local_630[6] = 0;
    iVar1 = getaddrinfo(local_458,0,local_630 + 1,local_630);
    if (iVar1 == 0) {
      lVar7 = 0;
      for (lVar6 = local_630[0]; lVar6 != 0; lVar6 = *(longlong *)(lVar6 + 0x28)) {
        if ((*(longlong *)(lVar6 + 0x10) == 0x10) &&
           (iVar1 = *(int *)(*(longlong *)(lVar6 + 0x20) + 4), lVar7 < lVar11)) {
          lVar3 = 0;
          if (0 < lVar7) {
            do {
              if (*(int *)(param_3 + lVar3 * 4) == iVar1) goto LAB_7ff6ce727a67;
              lVar3 = lVar3 + 1;
            } while (lVar3 < lVar7);
          }
          *(int *)(param_3 + lVar7 * 4) = iVar1;
          iVar9 = iVar9 + 1;
          lVar7 = lVar7 + 1;
        }
LAB_7ff6ce727a67:
      }
      freeaddrinfo();
    }
    phVar4 = gethostbyname(local_458);
    if (phVar4 != (hostent *)0x0) {
      ppcVar8 = phVar4->h_addr_list;
      lVar7 = 0;
      lVar6 = (longlong)iVar9;
      if (*ppcVar8 != (char *)0x0) {
        lVar3 = 0;
        do {
          if (lVar6 < lVar11) {
            lVar5 = 0;
            if (0 < lVar6) {
              do {
                if (*(int *)(param_3 + lVar5 * 4) == **(int **)(lVar3 + (longlong)ppcVar8))
                goto LAB_7ff6ce727ac8;
                lVar5 = lVar5 + 1;
              } while (lVar5 < lVar6);
            }
            *(int *)(param_3 + lVar6 * 4) = **(int **)(lVar3 + (longlong)ppcVar8);
            iVar9 = iVar9 + 1;
            lVar6 = lVar6 + 1;
          }
LAB_7ff6ce727ac8:
          ppcVar8 = phVar4->h_addr_list;
          lVar7 = lVar7 + 1;
          lVar3 = lVar7 * 8;
        } while (ppcVar8[lVar7] != (char *)0x0);
      }
    }
    uVar10 = 0;
    do {
      _Memory = malloc(0x3c00);
      if ((_Memory == (void *)0x0) ||
         (iVar1 = GetAdaptersAddresses(2,0x10,0,_Memory), iVar1 != 0x6f)) break;
      free(_Memory);
      uVar10 = uVar10 + 1;
      _Memory = (void *)0x0;
    } while (uVar10 < 3);
    lVar6 = (longlong)iVar9;
    pvVar12 = _Memory;
    if (_Memory != (void *)0x0) {
      do {
        for (lVar7 = *(longlong *)((longlong)pvVar12 + 0x18); lVar7 != 0;
            lVar7 = *(longlong *)(lVar7 + 8)) {
          if ((*(int *)(lVar7 + 0x18) == 0x10) &&
             (iVar1 = *(int *)(*(longlong *)(lVar7 + 0x10) + 4), lVar6 < lVar11)) {
            lVar3 = 0;
            if (0 < lVar6) {
              do {
                if (*(int *)(param_3 + lVar3 * 4) == iVar1) goto LAB_7ff6ce727b85;
                lVar3 = lVar3 + 1;
              } while (lVar3 < lVar6);
            }
            *(int *)(param_3 + lVar6 * 4) = iVar1;
            iVar9 = iVar9 + 1;
            lVar6 = lVar6 + 1;
          }
LAB_7ff6ce727b85:
        }
        pvVar12 = *(void **)((longlong)pvVar12 + 8);
      } while (pvVar12 != (void *)0x0);
      free(_Memory);
    }
    WSACleanup();
    *param_2 = iVar9;
    uVar2 = 1;
  }
  else {
    uVar2 = 4;
  }
  return uVar2;
}



// ===== sub_27BD0  TimerQueue_Create  size=75 =====

undefined8 * TimerQueue_Create(undefined8 *param_1)

{
  *param_1 = &PTR_TimerQueue_DestroyThunk_7ff6ce791b50;
  InitializeCriticalSectionAndSpinCount((LPCRITICAL_SECTION)(param_1 + 2),4000);
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  *(undefined1 *)(param_1 + 0xe) = 0;
  *(undefined4 *)(param_1 + 1) = 0;
  *(undefined4 *)(param_1 + 7) = 0;
  param_1[8] = 0;
  *(undefined4 *)(param_1 + 9) = 0;
  return param_1;
}



// ===== sub_27C20  TimerQueue_DestroyThunk  size=23 =====

undefined8 * TimerQueue_DestroyThunk(undefined8 *param_1)

{
  TimerQueue_Destroy(param_1);
  return param_1;
}



// ===== sub_2AA80  DelayedRelease_Enqueue  size=295 =====

ulonglong DelayedRelease_Enqueue
                    (LPCRITICAL_SECTION param_1,_RTL_CRITICAL_SECTION *param_2,_LIST_ENTRY *param_3,
                    longlong param_4)

{
  PRTL_CRITICAL_SECTION_DEBUG p_Var1;
  ulonglong extraout_RAX;
  ulonglong uVar2;
  undefined8 extraout_RAX_00;
  
  p_Var1 = (PRTL_CRITICAL_SECTION_DEBUG)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x30,L"source\\DelayedRelease.cpp");
  if (p_Var1 == (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
    LogWrite(0,(ushort *)L"source\\DelayedRelease.cpp",0x29,
             (ushort *)
             L"[delayed release], allocation failed, callback:%p, ref1:%p, ref2:%p, ref3:%p",
             Channel_UnbindIfEqual,param_3,param_4,0);
    uVar2 = extraout_RAX & 0xffffffffffffff00;
  }
  else {
    p_Var1->CriticalSection = param_2;
    (p_Var1->ProcessLocksList).Blink = param_3;
    p_Var1->EntryCount = (int)param_4;
    p_Var1->ContentionCount = (int)((ulonglong)param_4 >> 0x20);
    (p_Var1->ProcessLocksList).Flink = (_LIST_ENTRY *)Channel_UnbindIfEqual;
    p_Var1->Flags = 0;
    p_Var1->CreatorBackTraceIndexHigh = 0;
    p_Var1->SpareWORD = 0;
    if (param_3 != (_LIST_ENTRY *)0x0) {
      RefCnt_AddRef((longlong)param_3,L"source\\DelayedRelease.cpp",0x33);
    }
    if (param_4 != 0) {
      RefCnt_AddRef(param_4,L"source\\DelayedRelease.cpp",0x34);
    }
    p_Var1->Type = 0;
    p_Var1->CreatorBackTraceIndex = 0;
    *(undefined4 *)&p_Var1->field_0x4 = 0;
    EnterCriticalSection(param_1);
    if (param_1[1].DebugInfo == (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
      param_1[1].DebugInfo = p_Var1;
    }
    if (*(undefined8 **)&param_1[1].LockCount != (undefined8 *)0x0) {
      **(undefined8 **)&param_1[1].LockCount = p_Var1;
    }
    *(int *)&param_1[1].OwningThread = *(int *)&param_1[1].OwningThread + 1;
    *(PRTL_CRITICAL_SECTION_DEBUG *)&param_1[1].LockCount = p_Var1;
    LeaveCriticalSection(param_1);
    uVar2 = CONCAT71((int7)((ulonglong)extraout_RAX_00 >> 8),1);
  }
  return uVar2;
}



// ===== sub_2ABB0  DelayedRelease_Flush  size=345 =====

void DelayedRelease_Flush(LPCRITICAL_SECTION param_1,HANDLE param_2)

{
  PRTL_CRITICAL_SECTION_DEBUG p_Var1;
  BOOL BVar2;
  longlong *dwCompletionKey;
  PRTL_CRITICAL_SECTION_DEBUG p_Var3;
  HANDLE CompletionPort;
  PRTL_CRITICAL_SECTION_DEBUG p_Var4;
  int iVar5;
  
  CompletionPort = (HANDLE)0x0;
  p_Var3 = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  EnterCriticalSection(param_1);
  if ((param_1[1].LockSemaphore != (HANDLE)0x0) &&
     ((longlong)param_2 - (longlong)param_1[1].LockSemaphore <= (longlong)(int)param_1[1].SpinCount)
     ) goto LAB_7ff6ce72ac53;
  iVar5 = 0;
  p_Var4 = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  if (param_1[1].DebugInfo == (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
LAB_7ff6ce72ac4b:
    param_1[1].LockCount = 0;
    param_1[1].RecursionCount = 0;
  }
  else {
    do {
      p_Var1 = param_1[1].DebugInfo;
      if (((longlong)param_2 - (longlong)p_Var1->CriticalSection <=
           (longlong)*(int *)((longlong)&param_1[1].SpinCount + 4)) || (0x7ffffffe < iVar5)) break;
      if (p_Var3 == (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
        p_Var3 = p_Var1;
      }
      param_1[1].DebugInfo = *(PRTL_CRITICAL_SECTION_DEBUG *)p_Var1;
      p_Var1->Type = 0;
      p_Var1->CreatorBackTraceIndex = 0;
      *(undefined4 *)&p_Var1->field_0x4 = 0;
      if (p_Var4 != (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
        *(PRTL_CRITICAL_SECTION_DEBUG *)p_Var4 = p_Var1;
      }
      *(int *)&param_1[1].OwningThread = *(int *)&param_1[1].OwningThread + -1;
      iVar5 = iVar5 + 1;
      p_Var4 = p_Var1;
    } while (param_1[1].DebugInfo != (PRTL_CRITICAL_SECTION_DEBUG)0x0);
    if (param_1[1].DebugInfo == (PRTL_CRITICAL_SECTION_DEBUG)0x0) goto LAB_7ff6ce72ac4b;
  }
  param_1[1].LockSemaphore = param_2;
LAB_7ff6ce72ac53:
  LeaveCriticalSection(param_1);
  if (p_Var3 != (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
    dwCompletionKey =
         (longlong *)
         (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                   (DAT_7ff6ce7b7428,0x20,L"source\\DelayedRelease.cpp");
    if (dwCompletionKey != (longlong *)0x0) {
      *(undefined4 *)((longlong)dwCompletionKey + 0xc) = 1;
      *(undefined4 *)(dwCompletionKey + 1) = 10;
      dwCompletionKey[2] = 0;
      dwCompletionKey[3] = (longlong)p_Var3;
      *dwCompletionKey = (longlong)&PTR_DelegateJob_Destroy_7ff6ce792f40;
      if (DAT_7ff6ce7b79d0 != 0) {
        CompletionPort = *(HANDLE *)(DAT_7ff6ce7b79d0 + 0xd8);
      }
      BVar2 = PostQueuedCompletionStatus
                        (CompletionPort,0,(ULONG_PTR)dwCompletionKey,(LPOVERLAPPED)0x0);
      if (BVar2 != 0) {
        return;
      }
      RefCnt_Release(dwCompletionKey,L"source\\DelayedRelease.cpp",0x73);
    }
    DelayedRelease_DrainNodes((longlong *)p_Var3);
  }
  return;
}



// ===== sub_2AD10  DelayedRelease_FlushAll  size=63 =====

void DelayedRelease_FlushAll(LPCRITICAL_SECTION param_1)

{
  PRTL_CRITICAL_SECTION_DEBUG p_Var1;
  
  EnterCriticalSection(param_1);
  p_Var1 = param_1[1].DebugInfo;
  param_1[1].DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  param_1[1].LockCount = 0;
  param_1[1].RecursionCount = 0;
  *(undefined4 *)&param_1[1].OwningThread = 0;
  LeaveCriticalSection(param_1);
  DelayedRelease_DrainNodes((longlong *)p_Var1);
  return;
}



// ===== sub_2AD50  DelayedRelease_DrainNodes  size=448 =====

void DelayedRelease_DrainNodes(longlong *param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  longlong *plVar5;
  longlong *plVar6;
  int iVar7;
  DWORD DVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  wchar_t *in_stack_ffffffffffffffc8;
  undefined4 uVar11;
  
  if (param_1 != (longlong *)0x0) {
    do {
      plVar5 = (longlong *)*param_1;
      (*(code *)param_1[2])(param_1[3],param_1[4],param_1[5]);
      plVar6 = (longlong *)param_1[3];
      if (plVar6 != (longlong *)0x0) {
        if (*(int *)((longlong)plVar6 + 0xc) < 1) {
          uVar11 = 0x7ff6;
          plVar10 = plVar6;
          LogWrite(0,(ushort *)
                     L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                   ,0xa7,(ushort *)
                         L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                   ,plVar6,*(int *)((longlong)plVar6 + 0xc),
                   CONCAT44((int)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20),(int)plVar6[1]),
                   L"source\\DelayedRelease.cpp",0xbd);
          in_stack_ffffffffffffffc8 = L"source\\DelayedRelease.cpp";
          Assert_FailW((ushort *)
                       L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                       ,0xa7,(ushort *)
                             L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                       ,plVar6,CONCAT44((int)((ulonglong)plVar10 >> 0x20),
                                        *(undefined4 *)((longlong)plVar6 + 0xc)),(int)plVar6[1],
                       L"source\\DelayedRelease.cpp",CONCAT44(uVar11,0xbd));
        }
        else {
          LOCK();
          piVar1 = (int *)((longlong)plVar6 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          piVar1 = (int *)plVar6[2];
          if (((piVar1 != (int *)0x0) && (*piVar1 == 0)) && (*(longlong *)(piVar1 + 4) != 0)) {
            LOCK();
            piVar2 = piVar1 + 1;
            iVar4 = *piVar2;
            *piVar2 = *piVar2 + 1;
            UNLOCK();
            iVar7 = iVar4 + 1;
            if ((0 < iVar7) && (iVar7 <= piVar1[2])) {
              puVar9 = (undefined8 *)((longlong)iVar4 * 0x20 + *(longlong *)(piVar1 + 4));
              *puVar9 = DAT_7ff6ce7b79c8;
              DVar8 = GetCurrentThreadId();
              puVar9[1] = L"source\\DelayedRelease.cpp";
              *(undefined4 *)(puVar9 + 2) = 0xbd;
              *(short *)(puVar9 + 3) = (short)(iVar3 + -1);
              *(undefined1 *)((longlong)puVar9 + 0x1a) = 2;
              *(DWORD *)((longlong)puVar9 + 0x14) = DVar8;
            }
          }
          if (iVar3 + -1 == 0) {
            (**(code **)(*plVar6 + 8))(plVar6,L"source\\DelayedRelease.cpp",0xbd);
          }
        }
      }
      if ((longlong *)param_1[4] != (longlong *)0x0) {
        RefCnt_Release((longlong *)param_1[4],L"source\\DelayedRelease.cpp",0xbe);
      }
      if ((longlong *)param_1[5] != (longlong *)0x0) {
        RefCnt_Release((longlong *)param_1[5],L"source\\DelayedRelease.cpp",0xbf);
      }
      (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                (DAT_7ff6ce7b7428,param_1,L"source\\DelayedRelease.cpp",0xc1);
      param_1 = plVar5;
    } while (plVar5 != (longlong *)0x0);
  }
  return;
}



// ===== sub_2AF10  DelegateJob_Destroy  size=33 =====

undefined8 * DelegateJob_Destroy(undefined8 *param_1)

{
  *param_1 = &PTR_DelegateJob_Destroy_7ff6ce792f40;
  RefCntObject_Ctor(param_1);
  return param_1;
}



// ===== sub_2AF40  DelegateJob_HandleEvent  size=47 =====

undefined4 DelegateJob_HandleEvent(longlong *param_1)

{
  int iVar1;
  
  DelayedRelease_DrainNodes((longlong *)param_1[3]);
  iVar1 = RefCnt_Release(param_1,L"source\\DelayedRelease.cpp",0xd3);
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}



// ===== sub_2AF70  TextConsoleMedia_Create  size=109 =====

undefined8 * TextConsoleMedia_Create(undefined8 *param_1)

{
  *param_1 = &PTR_ConsoleBase_dtor_7ff6ce790bf0;
  InitializeCriticalSectionAndSpinCount((LPCRITICAL_SECTION)(param_1 + 0x10),4000);
  *(undefined4 *)(param_1 + 1) = 0xffffffff;
  memset(param_1 + 2,0,0x60);
  param_1[0x16] = 0;
  param_1[0x15] = 0;
  param_1[0xe] = 0x101010101010101;
  *(undefined4 *)(param_1 + 0xf) = 0x1010101;
  *param_1 = &PTR_ConsoleBase_dtor_7ff6ce792f80;
  return param_1;
}



// ===== sub_2AFE0  Stub_ReturnTrue  size=6 =====

undefined8 Stub_ReturnTrue(void)

{
  return 1;
}



// ===== sub_2AFF0  TextConsoleMedia_CreateEx  size=179 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * TextConsoleMedia_CreateEx(undefined8 *param_1)

{
  HANDLE hConsoleOutput;
  HWND hWnd;
  undefined1 auStack_48 [32];
  _CONSOLE_SCREEN_BUFFER_INFO local_28;
  ulonglong local_10;
  
  local_10 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_48;
  TextConsoleMedia_Create(param_1);
  *param_1 = &PTR_TextConsoleMedia_Destroy_7ff6ce792ff0;
  hConsoleOutput = GetStdHandle(0xfffffff5);
  *(undefined4 *)(param_1 + 0x18) = 0;
  local_28.srWindow.Bottom = 0;
  local_28.dwMaximumWindowSize.X = 0;
  local_28.dwMaximumWindowSize.Y = 0;
  local_28.dwSize.X = 0;
  local_28.dwSize.Y = 0;
  local_28.dwCursorPosition.X = 0;
  local_28.dwCursorPosition.Y = 0;
  local_28.wAttributes = 0;
  local_28.srWindow.Left = 0;
  local_28.srWindow.Top = 0;
  local_28.srWindow.Right = 0;
  param_1[0x17] = hConsoleOutput;
  GetConsoleScreenBufferInfo(hConsoleOutput,&local_28);
  *(WORD *)(param_1 + 0x18) = local_28.wAttributes;
  _DAT_7ff6ce7a4252 = local_28.wAttributes;
  hWnd = GetConsoleWindow();
  GetWindowTextW(hWnd,(LPWSTR)((longlong)param_1 + 0xc2),0x400);
  return param_1;
}



// ===== sub_2B0B0  TextConsoleMedia_Destroy  size=71 =====

undefined8 * TextConsoleMedia_Destroy(undefined8 *param_1)

{
  *param_1 = &PTR_TextConsoleMedia_Destroy_7ff6ce792ff0;
  SetConsoleTextAttribute((HANDLE)param_1[0x17],*(WORD *)(param_1 + 0x18));
  *param_1 = &PTR_ConsoleBase_dtor_7ff6ce790bf0;
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  return param_1;
}



// ===== sub_2B100  ConsoleCtrlHandler  size=54 =====

undefined8 ConsoleCtrlHandler(undefined4 param_1)

{
  longlong *plVar1;
  char cVar2;
  
  if ((DAT_7ff6ce7b7990 != 0) &&
     (plVar1 = *(longlong **)(DAT_7ff6ce7b7990 + 8), plVar1 != (longlong *)0x0)) {
    cVar2 = (**(code **)(*plVar1 + 0x60))(plVar1,param_1);
    if (cVar2 != '\0') {
      return 1;
    }
  }
  return 0;
}



// ===== sub_2B140  ConsoleCtrlHandler_Install  size=29 =====

undefined1 ConsoleCtrlHandler_Install(void)

{
  SetConsoleCtrlHandler(ConsoleCtrlHandler,1);
  return 1;
}



// ===== sub_2B160  TextConsoleMedia_Restore  size=57 =====

void TextConsoleMedia_Restore(longlong param_1)

{
  HWND pHVar1;
  
  SetConsoleTextAttribute(*(HANDLE *)(param_1 + 0xb8),*(WORD *)(param_1 + 0xc0));
  pHVar1 = GetConsoleWindow();
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72b192. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetWindowTextW(pHVar1,param_1 + 0xc2);
  return;
}



// ===== sub_2B1A0  Console_WriteFormatted  size=51 =====

void Console_WriteFormatted(undefined8 param_1,int param_2,wchar_t *param_3,undefined8 param_4)

{
  undefined8 local_res20;
  
  if (param_2 == 0) {
    local_res20 = param_4;
    vwprintf(param_3,(va_list)&local_res20);
    wprintf(L"\n");
  }
  return;
}



// ===== sub_2B1E0  Console_SignalDaemonStop  size=50 =====

ulonglong Console_SignalDaemonStop(undefined8 param_1,uint param_2)

{
  BOOL BVar1;
  ulonglong in_RAX;
  undefined4 extraout_var;
  longlong lVar2;
  
  if (2 < param_2) {
    return in_RAX & 0xffffffffffffff00;
  }
  lVar2 = DAT_7ff6ce7b7990;
  if ((DAT_7ff6ce7b7990 != 0) && (*(HANDLE *)(DAT_7ff6ce7b7990 + 0x28) != (HANDLE)0x0)) {
    BVar1 = SetEvent(*(HANDLE *)(DAT_7ff6ce7b7990 + 0x28));
    lVar2 = CONCAT44(extraout_var,BVar1);
  }
  return CONCAT71((int7)((ulonglong)lVar2 >> 8),1);
}



// ===== sub_2B220  Console_GetColor  size=33 =====

void Console_GetColor(undefined8 param_1,undefined8 param_2)

{
  HWND pHVar1;
  
  pHVar1 = GetConsoleWindow();
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72b23a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetWindowTextW(pHVar1,param_2);
  return;
}



// ===== sub_2B250  TextConsoleMedia_WriteLog  size=232 =====

void TextConsoleMedia_WriteLog(longlong param_1,longlong param_2)

{
  short sVar1;
  longlong lVar2;
  short *psVar3;
  DWORD local_res8 [2];
  
  local_res8[0] = 0;
  do {
    if (param_2 == 0) {
      SetConsoleTextAttribute(*(HANDLE *)(param_1 + 0xb8),*(WORD *)(param_1 + 0xc0));
      return;
    }
    if (*(char *)(param_2 + 0x8c) == '\0') {
      SetConsoleTextAttribute
                (*(HANDLE *)(param_1 + 0xb8),
                 *(WORD *)(&DAT_7ff6ce7a4250 + (longlong)*(int *)(param_2 + 0x78) * 2));
      lVar2 = -1;
      psVar3 = (short *)(param_2 + 0x8e);
      do {
        if (lVar2 == 0) break;
        lVar2 = lVar2 + -1;
        sVar1 = *psVar3;
        psVar3 = psVar3 + 1;
      } while (sVar1 != 0);
      WriteConsoleW(*(HANDLE *)(param_1 + 0xb8),(short *)(param_2 + 0x8e),~(uint)lVar2 - 1,
                    local_res8,(LPVOID)0x0);
      WriteConsoleW(*(HANDLE *)(param_1 + 0xb8),&DAT_7ff6ce792f70,1,local_res8,(LPVOID)0x0);
    }
    if (*(int *)(param_1 + 8) < 0) {
      param_2 = 0;
    }
    else {
      param_2 = *(longlong *)(param_2 + 0x20 + (longlong)*(int *)(param_1 + 8) * 8);
    }
  } while( true );
}



// ===== sub_2B340  Console_SetColorAndPrint  size=91 =====

void Console_SetColorAndPrint
               (longlong param_1,int param_2,undefined8 param_3,undefined8 param_4,wchar_t *param_5,
               va_list param_6)

{
  SetConsoleTextAttribute
            (*(HANDLE *)(param_1 + 0xb8),*(WORD *)(&DAT_7ff6ce7a4250 + (longlong)param_2 * 2));
  vwprintf(param_5,param_6);
  wprintf(L"\n");
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72b394. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetConsoleTextAttribute(*(HANDLE *)(param_1 + 0xb8),*(WORD *)(param_1 + 0xc0));
  return;
}


