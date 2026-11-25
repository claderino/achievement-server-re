// #### module: PipeConsole.cpp   (23 functions) ####

// ===== sub_2B660  PipeCommandProcessor_ProcessCommands  size=158 =====

void PipeCommandProcessor_ProcessCommands(undefined8 *param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  int iVar3;
  longlong lVar4;
  wchar_t *pwVar5;
  wchar_t *pwVar6;
  bool bVar7;
  bool bVar8;
  
  puVar1 = (undefined8 *)*param_1;
  do {
    if (puVar1 == param_1 + 4) {
      return;
    }
    puVar2 = (undefined8 *)puVar1[2];
    if ((puVar2 != (undefined8 *)0x0) && (0 < *(int *)(puVar1 + 3))) {
      bVar7 = false;
      iVar3 = 0;
      bVar8 = true;
      lVar4 = 0xd;
      pwVar5 = (wchar_t *)*puVar2;
      pwVar6 = L"cooldown-req";
      do {
        if (lVar4 == 0) break;
        lVar4 = lVar4 + -1;
        bVar7 = (ushort)*pwVar5 < (ushort)*pwVar6;
        bVar8 = *pwVar5 == *pwVar6;
        pwVar5 = pwVar5 + 1;
        pwVar6 = pwVar6 + 1;
      } while (bVar8);
      if (!bVar8) {
        iVar3 = (1 - (uint)bVar7) - (uint)(bVar7 != 0);
      }
      if (iVar3 == 0) {
        Daemon_Cooldown();
      }
      else {
        bVar7 = false;
        iVar3 = 0;
        bVar8 = true;
        lVar4 = 0xb;
        pwVar5 = (wchar_t *)*puVar2;
        pwVar6 = L"reload-req";
        do {
          if (lVar4 == 0) break;
          lVar4 = lVar4 + -1;
          bVar7 = (ushort)*pwVar5 < (ushort)*pwVar6;
          bVar8 = *pwVar5 == *pwVar6;
          pwVar5 = pwVar5 + 1;
          pwVar6 = pwVar6 + 1;
        } while (bVar8);
        if (!bVar8) {
          iVar3 = (1 - (uint)bVar7) - (uint)(bVar7 != 0);
        }
        if (iVar3 == 0) {
          Daemon_Reload(puVar2,*(int *)(puVar1 + 3));
        }
      }
    }
    puVar1 = (undefined8 *)*puVar1;
  } while( true );
}



// ===== sub_2B700  PipeCommandProcessor_QueueCommand  size=179 =====

undefined8 PipeCommandProcessor_QueueCommand(longlong param_1,longlong param_2,undefined4 param_3)

{
  BOOL BVar1;
  longlong *plVar2;
  undefined8 extraout_RAX;
  undefined4 extraout_var;
  undefined8 uVar3;
  
  plVar2 = (longlong *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x20))(DAT_7ff6ce7b7428,0x20,L"source\\PipeConsole.cpp")
  ;
  uVar3 = 0;
  if (plVar2 != (longlong *)0x0) {
    plVar2[2] = param_2;
    *plVar2 = 0;
    plVar2[1] = 0;
    *(undefined4 *)(plVar2 + 3) = param_3;
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x38));
    **(undefined8 **)(param_1 + 0x88) = plVar2;
    plVar2[1] = *(longlong *)(param_1 + 0x88);
    *(longlong **)(param_1 + 0x88) = plVar2;
    *plVar2 = param_1 + 0x80;
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x38));
    uVar3 = extraout_RAX;
    if (*(HANDLE *)(param_1 + 0x30) != (HANDLE)0x0) {
      BVar1 = SetEvent(*(HANDLE *)(param_1 + 0x30));
      uVar3 = CONCAT44(extraout_var,BVar1);
    }
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
  }
  return uVar3;
}



// ===== sub_2B7C0  PipeCommandList_Clear  size=155 =====

void PipeCommandList_Clear(longlong *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  plVar1 = param_1 + 4;
  plVar3 = (longlong *)*param_1;
  while (plVar3 != plVar1) {
    plVar2 = (longlong *)*plVar3;
    if ((HLOCAL)plVar3[2] != (HLOCAL)0x0) {
      LocalFree((HLOCAL)plVar3[2]);
    }
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))(DAT_7ff6ce7b7428,plVar3,L"source\\PipeConsole.cpp",0x8f)
    ;
    plVar3 = plVar2;
  }
  *param_1 = (longlong)plVar1;
  param_1[1] = (longlong)param_1;
  param_1[5] = (longlong)param_1;
  *plVar1 = (longlong)plVar1;
  param_1[2] = 0;
  *(undefined4 *)(param_1 + 3) = 0;
  param_1[6] = 0;
  *(undefined4 *)(param_1 + 7) = 0;
  return;
}



// ===== sub_2B860  PipeConsole_ctor  size=264 =====

undefined8 * PipeConsole_ctor(undefined8 *param_1)

{
  longlong *plVar1;
  undefined8 *puVar2;
  
  param_1[3] = 0x3c;
  *param_1 = &PTR_PipeConsole_dtor_thunk_7ff6ce793850;
  param_1[1] = 0;
  *(undefined1 *)(param_1 + 5) = 0;
  param_1[2] = 0;
  param_1[4] = 0;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
  FreePacketThread_ctor(param_1 + 0x119);
  *(undefined4 *)(param_1 + 0xb) = 1;
  *(undefined1 *)(param_1 + 0x118) = 0;
  *(undefined4 *)((longlong)param_1 + 0x8c4) = 0;
  *(undefined2 *)((longlong)param_1 + 0x5a2) = 0;
  *(undefined2 *)(param_1 + 0xd7) = 0;
  *(undefined2 *)((longlong)param_1 + 0x7ba) = 0;
  plVar1 = param_1 + 0x92;
  *(undefined2 *)(param_1 + 0x94) = 0;
  param_1[0x93] = plVar1;
  param_1[0xd6] = plVar1;
  puVar2 = param_1 + 0xd5;
  *plVar1 = (longlong)puVar2;
  *puVar2 = puVar2;
  plVar1 = param_1 + 0xc;
  puVar2 = param_1 + 0x4f;
  *(undefined2 *)(param_1 + 0xe) = 0;
  *(undefined2 *)((longlong)param_1 + 0x172) = 0;
  param_1[0xd] = plVar1;
  *(undefined2 *)(param_1 + 0x51) = 0;
  *(undefined2 *)((longlong)param_1 + 0x38a) = 0;
  *plVar1 = (longlong)puVar2;
  param_1[0x50] = plVar1;
  *puVar2 = puVar2;
  memset(param_1 + 0x135,0,0x100e0);
  param_1[0x2151] = 0;
  param_1[0x2152] = 0;
  param_1[0x2153] = 0;
  param_1[0x2154] = 0;
  return param_1;
}



// ===== sub_2B970  PipeConsole_dtor_thunk  size=23 =====

undefined8 * PipeConsole_dtor_thunk(undefined8 *param_1)

{
  PipeConsole_dtor(param_1);
  return param_1;
}



// ===== sub_2B990  PipeConsole_dtor  size=166 =====

void PipeConsole_dtor(undefined8 *param_1)

{
  *param_1 = &PTR_PipeConsole_dtor_thunk_7ff6ce793850;
  PipeConsole_Shutdown((longlong)param_1);
  param_1[0x119] = &PTR_FreePacketThread_Destroy_7ff6ce793878;
  PipeCommandList_Clear(param_1 + 0x125);
  PipeCommandList_Clear(param_1 + 0x12d);
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x120));
  if ((HANDLE)param_1[0x11f] != (HANDLE)0x0) {
    CloseHandle((HANDLE)param_1[0x11f]);
    param_1[0x11f] = 0;
  }
  param_1[0x119] = Thread::vftable;
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
  *param_1 = Thread::vftable;
  return;
}



// ===== sub_2BA40  PipeConsole_Start  size=148 =====

ulonglong PipeConsole_Start(void *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  DWORD DVar1;
  ulonglong uVar2;
  ulonglong extraout_RAX;
  int line;
  wchar_t *fmt;
  
  uVar2 = PipeConsole_CreatePipes((longlong)param_1,param_2,param_3,param_4);
  if ((char)uVar2 != '\0') {
    uVar2 = ThreadManager_Start(*(uint **)(DAT_7ff6ce7b7990 + 0x18),
                                (void *)((longlong)param_1 + 0x8c8),(ulonglong *)0x0);
    if ((char)uVar2 == '\0') {
      DVar1 = GetLastError();
      fmt = L"[pipe-console], cannot start pipe command process thread, error:%d";
      line = 200;
    }
    else {
      uVar2 = ThreadManager_Start(*(uint **)(DAT_7ff6ce7b7990 + 0x18),param_1,(ulonglong *)0x0);
      if ((char)uVar2 != '\0') {
        return CONCAT71((int7)(uVar2 >> 8),1);
      }
      DVar1 = GetLastError();
      fmt = L"[pipe-console], cannot start pipe thread, error:%d";
      line = 0xcd;
    }
    LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",line,(ushort *)fmt,DVar1);
    uVar2 = extraout_RAX;
  }
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_2BAE0  PipeConsole_ProcessRequest  size=414 =====

void PipeConsole_ProcessRequest
               (longlong param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  LPWSTR *hMem;
  undefined8 uVar2;
  longlong lVar3;
  wchar_t *pwVar4;
  LPWSTR pWVar5;
  LPWSTR pWVar6;
  ulonglong uVar7;
  bool bVar8;
  bool bVar9;
  uint local_res10 [2];
  
  *(undefined2 *)(param_2 + 0x38 + (ulonglong)(*(uint *)(param_2 + 0x28) >> 1) * 2) = 0;
  PipeConsole_FormatReply(param_2,L"error \"invalid cmd\"",param_3,param_4);
  local_res10[0] = 0;
  hMem = CommandLineToArgvW((LPCWSTR)(param_2 + 0x38),(int *)local_res10);
  if (hMem == (LPWSTR *)0x0) {
    return;
  }
  uVar7 = (ulonglong)local_res10[0];
  if ((int)local_res10[0] < 1) {
    LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",0xe2,
             (ushort *)L"[pipe-console], invalid request, cmd:%s",(LPCWSTR)(param_2 + 0x38));
  }
  else {
    pWVar6 = *hMem;
    lVar3 = 0xb;
    bVar8 = false;
    iVar1 = 0;
    bVar9 = true;
    pWVar5 = pWVar6;
    pwVar4 = L"state-req2";
    do {
      if (lVar3 == 0) break;
      lVar3 = lVar3 + -1;
      bVar8 = (ushort)*pWVar5 < (ushort)*pwVar4;
      bVar9 = *pWVar5 == *pwVar4;
      pWVar5 = pWVar5 + 1;
      pwVar4 = pwVar4 + 1;
    } while (bVar9);
    if (!bVar9) {
      iVar1 = (1 - (uint)bVar8) - (uint)(bVar8 != 0);
    }
    if (iVar1 == 0) {
      PipeConsole_ReplyState2(param_1,param_2);
    }
    else {
      bVar8 = false;
      iVar1 = 0;
      bVar9 = true;
      lVar3 = 10;
      pWVar5 = pWVar6;
      pwVar4 = L"state-req";
      do {
        if (lVar3 == 0) break;
        lVar3 = lVar3 + -1;
        bVar8 = (ushort)*pWVar5 < (ushort)*pwVar4;
        bVar9 = *pWVar5 == *pwVar4;
        pWVar5 = pWVar5 + 1;
        pwVar4 = pwVar4 + 1;
      } while (bVar9);
      if (!bVar9) {
        iVar1 = (1 - (uint)bVar8) - (uint)(bVar8 != 0);
      }
      if (iVar1 == 0) {
        PipeConsole_ReplyState(param_1,param_2);
      }
      else {
        bVar8 = false;
        iVar1 = 0;
        bVar9 = true;
        lVar3 = 0xd;
        pWVar5 = pWVar6;
        pwVar4 = L"cooldown-req";
        do {
          if (lVar3 == 0) break;
          lVar3 = lVar3 + -1;
          bVar8 = (ushort)*pWVar5 < (ushort)*pwVar4;
          bVar9 = *pWVar5 == *pwVar4;
          pWVar5 = pWVar5 + 1;
          pwVar4 = pwVar4 + 1;
        } while (bVar9);
        if (!bVar9) {
          iVar1 = (1 - (uint)bVar8) - (uint)(bVar8 != 0);
        }
        if (iVar1 == 0) {
          uVar2 = PipeCommandProcessor_QueueCommand(param_1 + 0x8c8,(longlong)hMem,local_res10[0]);
          if ((char)uVar2 != '\0') {
            PipeConsole_FormatReply(param_2,L"cooldown-ok",uVar7,param_4);
            return;
          }
          pwVar4 = L"cooldown-fail";
        }
        else {
          bVar8 = false;
          iVar1 = 0;
          bVar9 = true;
          lVar3 = 0xb;
          pwVar4 = L"reload-req";
          do {
            if (lVar3 == 0) break;
            lVar3 = lVar3 + -1;
            bVar8 = (ushort)*pWVar6 < (ushort)*pwVar4;
            bVar9 = *pWVar6 == *pwVar4;
            pWVar6 = pWVar6 + 1;
            pwVar4 = pwVar4 + 1;
          } while (bVar9);
          if (!bVar9) {
            iVar1 = (1 - (uint)bVar8) - (uint)(bVar8 != 0);
          }
          if (iVar1 != 0) goto LAB_7ff6ce72bc62;
          uVar2 = PipeCommandProcessor_QueueCommand(param_1 + 0x8c8,(longlong)hMem,local_res10[0]);
          if ((char)uVar2 != '\0') {
            PipeConsole_FormatReply(param_2,L"reload-ok",uVar7,param_4);
            return;
          }
          pwVar4 = L"reload-fail";
        }
        PipeConsole_FormatReply(param_2,pwVar4,uVar7,param_4);
      }
    }
  }
LAB_7ff6ce72bc62:
  LocalFree(hMem);
  return;
}



// ===== sub_2BC80  PipeConsole_CheckFrozenThreads  size=946 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void PipeConsole_CheckFrozenThreads(longlong param_1)

{
  short sVar1;
  short sVar2;
  uint uVar3;
  uint *puVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  short *psVar9;
  longlong *plVar10;
  uint uVar11;
  longlong lVar12;
  uint uVar13;
  longlong lVar14;
  longlong *plVar15;
  ulonglong uVar16;
  int iVar17;
  undefined1 auStack_2288 [32];
  undefined8 local_2268;
  longlong local_2260;
  longlong local_2258;
  longlong local_2250;
  longlong local_2248;
  longlong local_2238 [1024];
  wchar_t local_238 [256];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_2288;
  puVar4 = *(uint **)(DAT_7ff6ce7b7990 + 0x18);
  if (puVar4 != (uint *)0x0) {
    uVar3 = *puVar4;
    lVar12 = *(longlong *)(puVar4 + 6);
    iVar17 = 0;
    uVar11 = 0;
    uVar13 = 0;
    if (uVar3 != 0) {
      lVar14 = 0;
      plVar15 = local_2238;
      do {
        if (0x3ff < uVar11) break;
        lVar5 = *(longlong *)(lVar14 + *(longlong *)(puVar4 + 2));
        if ((lVar5 != 0) && (*(char *)(lVar5 + 0x28) != '\0')) {
          *plVar15 = lVar5;
          uVar11 = uVar11 + 1;
          plVar15 = plVar15 + 1;
        }
        uVar13 = uVar13 + 1;
        lVar14 = lVar14 + 8;
      } while (uVar13 < uVar3);
    }
    local_2248 = lVar12;
    if (uVar11 != 0) {
      uVar16 = (ulonglong)uVar11;
      plVar15 = local_2238;
      do {
        plVar6 = (longlong *)*plVar15;
        if ((plVar6 != (longlong *)0x0) && (lVar14 = plVar6[3], lVar14 != 0)) {
          lVar5 = plVar6[1];
          uVar8 = (**(code **)(*plVar6 + 0x10))(plVar6);
          Daemon_FormatWide(local_238,L"thread frozen, name:%s, id:0x%08x",uVar8,lVar5);
          lVar12 = lVar12 - plVar6[2];
          if ((plVar6[2] == 0) || (lVar12 <= lVar14)) {
            EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
            for (plVar6 = *(longlong **)(param_1 + 0x60); plVar6 != (longlong *)(param_1 + 0x278);
                plVar6 = (longlong *)*plVar6) {
              plVar10 = plVar6 + 2;
              lVar12 = (longlong)local_238 - (longlong)plVar10;
              do {
                lVar14 = *plVar10;
                sVar1 = *(short *)((longlong)plVar10 + lVar12);
                if ((short)lVar14 != sVar1) break;
                plVar10 = (longlong *)((longlong)plVar10 + 2);
              } while (sVar1 != 0);
              if ((short)lVar14 == sVar1) {
                if (plVar6 != (longlong *)0x0) {
                  *(longlong *)(*plVar6 + 8) = plVar6[1];
                  *(longlong *)plVar6[1] = *plVar6;
                  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                            (DAT_7ff6ce7b7428,plVar6,L"source\\PipeConsole.cpp",0x32c);
                }
                break;
              }
            }
            LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
          }
          else {
            lVar5 = plVar6[1];
            local_2268 = (**(code **)(*plVar6 + 0x10))();
            local_2260 = lVar5;
            local_2258 = lVar12;
            local_2250 = lVar14;
            LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",0x137,
                     (ushort *)
                     L"[thread], thread frozen, name:%s, id:0x%08x, frozen-seconds:%d, max-frozen-seconds:%d"
                    );
            EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
            plVar6 = (longlong *)(param_1 + 0x60);
            for (puVar7 = *(undefined8 **)(param_1 + 0x60);
                puVar7 != (undefined8 *)(param_1 + 0x278); puVar7 = (undefined8 *)*puVar7) {
              psVar9 = (short *)(puVar7 + 2);
              lVar12 = (longlong)local_238 - (longlong)psVar9;
              do {
                sVar1 = *psVar9;
                sVar2 = *(short *)((longlong)psVar9 + lVar12);
                if (sVar1 != sVar2) break;
                psVar9 = psVar9 + 1;
              } while (sVar2 != 0);
              if (sVar1 == sVar2) {
                if (puVar7 != (undefined8 *)0x0) goto LAB_7ff6ce72bed0;
                break;
              }
            }
            plVar10 = (longlong *)
                      (**(code **)(*DAT_7ff6ce7b7428 + 0x20))
                                (DAT_7ff6ce7b7428,0x218,L"source\\PipeConsole.cpp",0x331);
            if (plVar10 != (longlong *)0x0) {
              wcsncpy_s((wchar_t *)(plVar10 + 2),0x81,local_238,0x80);
              *(undefined2 *)(plVar10 + 0x22) = 0;
              wcsncpy_s((wchar_t *)((longlong)plVar10 + 0x112),0x81,L"",0x80);
              *(undefined2 *)((longlong)plVar10 + 0x212) = 0;
              lVar12 = *plVar6;
              plVar10[1] = (longlong)plVar6;
              *plVar10 = lVar12;
              *(longlong **)(*plVar6 + 8) = plVar10;
              *plVar6 = (longlong)plVar10;
            }
LAB_7ff6ce72bed0:
            LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
            iVar17 = iVar17 + 1;
          }
          lVar12 = local_2248;
        }
        plVar15 = plVar15 + 1;
        uVar16 = uVar16 - 1;
      } while (uVar16 != 0);
    }
    if ((*(int *)(param_1 + 0x8c4) != 0) && (*(int *)(param_1 + 0x8c4) <= iVar17)) {
      LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",0x145,(ushort *)L"== CRASH == ASSERT CRASH");
      Assert_FailW((ushort *)L"source\\PipeConsole.cpp",0x145,(ushort *)L"== CRASH == ASSERT CRASH")
      ;
      Assert_FailA("source\\PipeConsole.cpp",0x145,"");
    }
  }
  return;
}



// ===== sub_2C040  PipeConsole_ResetThreadTicks  size=244 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void PipeConsole_ResetThreadTicks(longlong param_1)

{
  uint *puVar1;
  longlong lVar2;
  __time64_t _Var3;
  uint uVar4;
  uint uVar5;
  longlong *plVar6;
  longlong lVar7;
  ulonglong uVar8;
  longlong local_2008 [1023];
  undefined8 uStack_10;
  
  uStack_10 = 0x7ff6ce72c050;
  puVar1 = *(uint **)(DAT_7ff6ce7b7990 + 0x18);
  if (puVar1 == (uint *)0x0) {
    *(undefined1 *)(param_1 + 0x8c0) = 1;
    *(undefined4 *)(param_1 + 0x8c4) = 0;
    return;
  }
  _Var3 = _time64((__time64_t *)0x0);
  uVar4 = 0;
  *(__time64_t *)(puVar1 + 6) = _Var3;
  uVar5 = 0;
  if (*puVar1 != 0) {
    lVar7 = 0;
    plVar6 = local_2008;
    do {
      if (0x3ff < uVar4) break;
      lVar2 = *(longlong *)(lVar7 + *(longlong *)(puVar1 + 2));
      if ((lVar2 != 0) && (*(char *)(lVar2 + 0x28) != '\0')) {
        *plVar6 = lVar2;
        uVar4 = uVar4 + 1;
        plVar6 = plVar6 + 1;
      }
      uVar5 = uVar5 + 1;
      lVar7 = lVar7 + 8;
    } while (uVar5 < *puVar1);
  }
  if (uVar4 != 0) {
    plVar6 = local_2008;
    uVar8 = (ulonglong)uVar4;
    do {
      lVar7 = *plVar6;
      if ((lVar7 != 0) && (*(longlong *)(lVar7 + 0x18) != 0)) {
        *(undefined8 *)(lVar7 + 0x10) = *(undefined8 *)(*(longlong *)(lVar7 + 0x20) + 0x18);
      }
      plVar6 = plVar6 + 1;
      uVar8 = uVar8 - 1;
    } while (uVar8 != 0);
  }
  *(undefined1 *)(param_1 + 0x8c0) = 1;
  *(undefined4 *)(param_1 + 0x8c4) = 0;
  return;
}



// ===== sub_2C140  PipeConsole_FormatReply  size=107 =====

void PipeConsole_FormatReply
               (longlong param_1,wchar_t *param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  iVar1 = _vswprintf_c_l((wchar_t *)(param_1 + 0x2038),0x1000,param_2,(_locale_t)0x0,
                         (va_list)&local_res18);
  if (iVar1 < 0) {
    *(undefined2 *)(param_1 + 0x2038) = 0;
    *(undefined4 *)(param_1 + 0x2c) = 0;
    return;
  }
  *(undefined2 *)(param_1 + 0x2038 + (longlong)iVar1 * 2) = 0;
  *(int *)(param_1 + 0x2c) = iVar1 * 2;
  return;
}



// ===== sub_2C1B0  PipeConsole_GetStateText  size=317 =====

int PipeConsole_GetStateText(longlong param_1,longlong param_2,int *param_3)

{
  int iVar1;
  undefined8 *puVar2;
  int iVar3;
  longlong *plVar4;
  int iVar5;
  
  iVar1 = *param_3;
  *param_3 = 0;
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
  iVar5 = *(int *)(param_1 + 0x58);
  if (iVar5 == 4) {
    plVar4 = *(longlong **)(param_1 + 0x60);
    if (plVar4 == (longlong *)(param_1 + 0x278)) {
      for (puVar2 = *(undefined8 **)(param_1 + 0x490); puVar2 != (undefined8 *)(param_1 + 0x6a8);
          puVar2 = (undefined8 *)*puVar2) {
        iVar3 = Session_FormatWide((wchar_t *)(param_2 + (longlong)*param_3 * 2),
                                   (longlong)(iVar1 - *param_3),L"\"%s:%s\" ",puVar2 + 2);
        if (0 < iVar3) {
          *param_3 = *param_3 + iVar3;
        }
      }
    }
    else {
      iVar5 = 5;
      do {
        iVar3 = Session_FormatWide((wchar_t *)(param_2 + (longlong)*param_3 * 2),
                                   (longlong)(iVar1 - *param_3),L"\"%s\" ",plVar4 + 2);
        if (0 < iVar3) {
          *param_3 = *param_3 + iVar3;
        }
        plVar4 = (longlong *)*plVar4;
      } while (plVar4 != (longlong *)(param_1 + 0x278));
    }
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
  iVar1 = *param_3;
  if (0 < iVar1) {
    *(undefined2 *)(param_2 + -2 + (longlong)iVar1 * 2) = 0;
  }
  *(undefined2 *)(param_2 + (longlong)iVar1 * 2) = 0;
  return iVar5;
}



// ===== sub_2C2F0  PipeConsole_ReplyState  size=135 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void PipeConsole_ReplyState(longlong param_1,longlong param_2)

{
  int iVar1;
  undefined1 auStack_858 [32];
  undefined1 *local_838;
  int local_828 [4];
  undefined1 local_818 [2048];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_858;
  local_828[0] = 0x400;
  iVar1 = PipeConsole_GetStateText(param_1,(longlong)local_818,local_828);
  if ((iVar1 < 0) || (9 < iVar1)) {
    iVar1 = 0;
  }
  local_838 = local_818;
  PipeConsole_FormatReply(param_2,L"%s %s %s",L"state-ok",(&PTR_u_UNKNOWN_7ff6ce7a4420)[iVar1]);
  return;
}



// ===== sub_2C380  PipeConsole_ReplyState2  size=150 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void PipeConsole_ReplyState2(longlong param_1,longlong param_2)

{
  int iVar1;
  undefined1 auStack_858 [32];
  undefined *local_838;
  undefined1 *local_830;
  int local_828 [4];
  undefined1 local_818 [2048];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_858;
  local_828[0] = 0x400;
  iVar1 = PipeConsole_GetStateText(param_1,(longlong)local_818,local_828);
  if ((iVar1 < 0) || (9 < iVar1)) {
    iVar1 = 0;
  }
  local_838 = (&PTR_u_UNKNOWN_7ff6ce7a4420)[iVar1];
  local_830 = local_818;
  PipeConsole_FormatReply(param_2,L"%s %s %s %s",L"state-ok2",DAT_7ff6ce7b7990 + 0x58);
  return;
}



// ===== sub_2C420  PipeConsole_PipeThread  size=826 =====

void PipeConsole_PipeThread(longlong param_1)

{
  char cVar1;
  int iVar2;
  DWORD DVar3;
  BOOL BVar4;
  ULONGLONG UVar5;
  LPOVERLAPPED lpOverlapped;
  longlong lVar6;
  LPDWORD pDVar7;
  wchar_t *pwVar8;
  longlong lVar9;
  DWORD local_res8 [2];
  LPOVERLAPPED in_stack_ffffffffffffffc8;
  undefined4 uVar11;
  undefined8 uVar10;
  
  LogBuffer_InitTLS();
  PacketBuffer_TLS_Init();
  local_res8[0] = 0;
  UVar5 = GetTickCount64();
  lVar9 = UVar5 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38);
  cVar1 = *(char *)(param_1 + 0x28);
  do {
    if (cVar1 == '\0') {
      return;
    }
    pDVar7 = (LPDWORD)0x0;
    pwVar8 = (wchar_t *)0x3e8;
    DVar3 = WaitForMultipleObjects(4,(HANDLE *)(param_1 + 0x10a88),0,1000);
    if (DVar3 == 0xffffffff) {
      LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",0x1dc,
               (ushort *)L"[pipe-console], WaitForMultipleObject error, error:%d",GetLastError_exref
              );
      return;
    }
    *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(*(longlong *)(param_1 + 0x20) + 0x18);
    UVar5 = GetTickCount64();
    lVar6 = UVar5 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38);
    if ((*(char *)(param_1 + 0x8c0) != '\0') && (5000 < lVar6 - lVar9)) {
      PipeConsole_CheckFrozenThreads(param_1);
      lVar9 = lVar6;
    }
    uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
    if (DVar3 < 4) {
      lVar6 = (longlong)(int)DVar3 * 0x4038;
      if (*(int *)(lVar6 + 0x9dc + param_1) == 0) {
LAB_7ff6ce72c5d6:
        iVar2 = *(int *)(lVar6 + 0x9d8 + param_1);
        if (iVar2 == 1) {
          pDVar7 = (LPDWORD)(lVar6 + 0x9d0 + param_1);
          lpOverlapped = (LPOVERLAPPED)(lVar6 + 0x9a8 + param_1);
          in_stack_ffffffffffffffc8 = lpOverlapped;
          BVar4 = ReadFile(*(HANDLE *)(lVar6 + 0x9c8 + param_1),(LPVOID)(lVar6 + 0x9e0 + param_1),
                           0x2000,pDVar7,lpOverlapped);
          if ((BVar4 == 0) || (*pDVar7 == 0)) {
            DVar3 = GetLastError();
            if ((BVar4 != 0) || (DVar3 != 0x3e5)) goto LAB_7ff6ce72c6ff;
            *(undefined4 *)(lVar6 + 0x9dc + param_1) = 1;
          }
          else {
            *(undefined8 *)(lVar6 + 0x9d8 + param_1) = 2;
          }
        }
        else if (iVar2 == 2) {
          lpOverlapped = (LPOVERLAPPED)(lVar6 + 0x9a8 + param_1);
          PipeConsole_ProcessRequest(param_1,(longlong)lpOverlapped,pDVar7,pwVar8);
          in_stack_ffffffffffffffc8 = lpOverlapped;
          BVar4 = WriteFile(*(HANDLE *)(lVar6 + 0x9c8 + param_1),(LPCVOID)(lVar6 + 0x29e0 + param_1)
                            ,*(DWORD *)(lVar6 + 0x9d4 + param_1),local_res8,lpOverlapped);
          if ((BVar4 == 0) || (local_res8[0] != *(DWORD *)(lVar6 + 0x9d4 + param_1))) {
            DVar3 = GetLastError();
            if ((BVar4 != 0) || (DVar3 != 0x3e5)) goto LAB_7ff6ce72c6ff;
            *(undefined4 *)(lVar6 + 0x9dc + param_1) = 1;
          }
          else {
            *(undefined8 *)(lVar6 + 0x9d8 + param_1) = 1;
          }
        }
        else {
          in_stack_ffffffffffffffc8 = (LPOVERLAPPED)CONCAT44(uVar11,iVar2);
          LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",0x267,
                   (ushort *)L"[pipe-console], invalid pipe state, state:%d",
                   in_stack_ffffffffffffffc8);
        }
      }
      else {
        lpOverlapped = (LPOVERLAPPED)(lVar6 + 0x9a8 + param_1);
        pDVar7 = local_res8;
        pwVar8 = (wchar_t *)0x0;
        BVar4 = GetOverlappedResult(*(HANDLE *)(lVar6 + 0x9c8 + param_1),lpOverlapped,pDVar7,0);
        uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
        iVar2 = *(int *)(lVar6 + 0x9d8 + param_1);
        if (iVar2 == 0) {
          if (BVar4 == 0) {
            DVar3 = GetLastError();
            in_stack_ffffffffffffffc8 = (LPOVERLAPPED)CONCAT44(uVar11,DVar3);
            LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",0x202,
                     (ushort *)L"[pipe-console], connect failed, error:%d",in_stack_ffffffffffffffc8
                    );
            goto LAB_7ff6ce72c6ff;
          }
LAB_7ff6ce72c5cb:
          *(undefined4 *)(lVar6 + 0x9d8 + param_1) = 1;
          goto LAB_7ff6ce72c5d6;
        }
        if (iVar2 == 1) {
          if ((BVar4 != 0) && (local_res8[0] != 0)) {
            *(DWORD *)(lVar6 + 0x9d0 + param_1) = local_res8[0];
            *(undefined4 *)(lVar6 + 0x9d8 + param_1) = 2;
            goto LAB_7ff6ce72c5d6;
          }
        }
        else {
          if (iVar2 != 2) {
            uVar10 = CONCAT44(uVar11,iVar2);
            pwVar8 = L"[pipe-console], invalid pipe state, state:%d";
            pDVar7 = (LPDWORD)0x21f;
            LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",0x21f,
                     (ushort *)L"[pipe-console], invalid pipe state, state:%d",uVar10);
            uVar11 = (undefined4)((ulonglong)uVar10 >> 0x20);
            goto LAB_7ff6ce72c5d6;
          }
          if ((BVar4 != 0) && (local_res8[0] == *(DWORD *)(lVar6 + 0x9d4 + param_1)))
          goto LAB_7ff6ce72c5cb;
        }
LAB_7ff6ce72c6ff:
        PipeConsole_DisconnectPipe(lpOverlapped);
      }
    }
    cVar1 = *(char *)(param_1 + 0x28);
  } while( true );
}



// ===== sub_2C760  PipeConsole_CreatePipes  size=370 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong PipeConsole_CreatePipes
                    (longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  DWORD DVar1;
  uint uVar2;
  HANDLE pvVar3;
  ulonglong extraout_RAX;
  undefined8 *puVar4;
  uint uVar5;
  undefined8 *puVar6;
  int line;
  wchar_t *fmt;
  undefined1 auStackY_168 [32];
  wchar_t local_128 [128];
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_168;
  DVar1 = GetCurrentProcessId();
  WcsVFormat(local_128,L"\\\\.\\pipe\\bns_daemon_%08x",(ulonglong)DVar1,param_4);
  uVar5 = 0;
  puVar6 = (undefined8 *)(param_1 + 0x10a88);
  puVar4 = (undefined8 *)(param_1 + 0x9c8);
  do {
    pvVar3 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,1,(LPCWSTR)0x0);
    *puVar6 = pvVar3;
    if (pvVar3 == (HANDLE)0x0) {
      GetLastError();
      fmt = L"[pipe-console], cannot initialize pipe; create event failed, error:%d";
      line = 0x277;
LAB_7ff6ce72c896:
      LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",line,(ushort *)fmt);
      return extraout_RAX & 0xffffffffffffff00;
    }
    puVar4[-1] = pvVar3;
    pvVar3 = CreateNamedPipeW(local_128,0x40000003,6,4,0x2000,0x2000,5000,(LPSECURITY_ATTRIBUTES)0x0
                             );
    *puVar4 = pvVar3;
    if (pvVar3 == (HANDLE)0xffffffffffffffff) {
      GetLastError();
      fmt = L"[pipe-console], cannot initialize pipe; create named pipe failed, error:%d";
      line = 0x28c;
      goto LAB_7ff6ce72c896;
    }
    uVar2 = PipeConsole_ConnectPipe
                      (pvVar3,(LPOVERLAPPED)((longlong)(int)uVar5 * 0x4038 + 0x9a8 + param_1));
    *(uint *)((longlong)puVar4 + 0x14) = uVar2 & 0xff;
    uVar5 = uVar5 + 1;
    *(uint *)(puVar4 + 2) = (uint)((uVar2 & 0xff) == 0);
    puVar6 = puVar6 + 1;
    puVar4 = puVar4 + 0x807;
    if (3 < uVar5) {
      return 1;
    }
  } while( true );
}



// ===== sub_2C8E0  PipeConsole_ConnectPipe  size=160 =====

uint PipeConsole_ConnectPipe(HANDLE param_1,LPOVERLAPPED param_2)

{
  BOOL BVar1;
  DWORD DVar2;
  uint uVar3;
  uint extraout_EAX;
  int line;
  
  BVar1 = ConnectNamedPipe(param_1,param_2);
  if (BVar1 == 0) {
    DVar2 = GetLastError();
    if (DVar2 == 0x217) {
      uVar3 = SetEvent(param_2->hEvent);
      if (uVar3 != 0) {
        return uVar3 & 0xffffff00;
      }
    }
    else if (DVar2 == 0x3e5) {
      return 0x301;
    }
    DVar2 = GetLastError();
    line = 0x2b4;
  }
  else {
    DVar2 = GetLastError();
    line = 0x2a1;
  }
  LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",line,
           (ushort *)L"[pipe-console], cannot connect pipe; ConnectNamedPipe failed, error:%d",DVar2
          );
  return extraout_EAX & 0xffffff00;
}



// ===== sub_2C980  PipeConsole_DisconnectPipe  size=97 =====

void PipeConsole_DisconnectPipe(LPOVERLAPPED param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  uint uVar3;
  
  BVar1 = DisconnectNamedPipe((HANDLE)param_1[1].Internal);
  if (BVar1 == 0) {
    DVar2 = GetLastError();
    LogWrite(0,(ushort *)L"source\\PipeConsole.cpp",0x2bf,
             (ushort *)L"[pipe-console], disconnect named pipe failed, error:%d",DVar2);
  }
  uVar3 = PipeConsole_ConnectPipe((HANDLE)param_1[1].Internal,param_1);
  param_1[1].u.s.OffsetHigh = uVar3 & 0xff;
  param_1[1].u.s.Offset = (uint)((uVar3 & 0xff) == 0);
  return;
}



// ===== sub_2C9F0  PipeConsole_UpdateThreadState  size=284 =====

void PipeConsole_UpdateThreadState(longlong param_1,wchar_t *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  wchar_t *pwVar3;
  wchar_t *pwVar4;
  bool bVar5;
  
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
  plVar1 = *(longlong **)(param_1 + 0x490);
  do {
    if (plVar1 == (longlong *)(param_1 + 0x6a8)) {
LAB_7ff6ce72ca5d:
      if ((param_2 != (wchar_t *)0x0) && (*param_2 != L'\0')) {
        PipeConsole_AddThreadState((longlong *)(param_1 + 0x490),L"flushed",param_2);
      }
LAB_7ff6ce72ca7c:
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72ca99. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
      return;
    }
    lVar2 = 8;
    bVar5 = false;
    pwVar3 = (wchar_t *)(plVar1 + 2);
    pwVar4 = L"flushed";
    do {
      if (lVar2 == 0) break;
      lVar2 = lVar2 + -1;
      bVar5 = *pwVar3 == *pwVar4;
      pwVar3 = pwVar3 + 1;
      pwVar4 = pwVar4 + 1;
    } while (bVar5);
    if (bVar5) {
      if (plVar1 != (longlong *)0x0) {
        if ((param_2 == (wchar_t *)0x0) || (*param_2 == L'\0')) {
          *(longlong *)(*plVar1 + 8) = plVar1[1];
          *(longlong *)plVar1[1] = *plVar1;
          (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                    (DAT_7ff6ce7b7428,plVar1,L"source\\PipeConsole.cpp",0x32c);
        }
        else {
          wcsncpy_s((wchar_t *)((longlong)plVar1 + 0x112),0x81,param_2,0x80);
          *(undefined2 *)((longlong)plVar1 + 0x212) = 0;
        }
        goto LAB_7ff6ce72ca7c;
      }
      goto LAB_7ff6ce72ca5d;
    }
    plVar1 = (longlong *)*plVar1;
  } while( true );
}



// ===== sub_2CB10  PipeConsole_AddThreadState  size=176 =====

undefined8 PipeConsole_AddThreadState(longlong *param_1,wchar_t *param_2,wchar_t *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  undefined8 uVar3;
  
  plVar2 = (longlong *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x20))
                     (DAT_7ff6ce7b7428,0x218,L"source\\PipeConsole.cpp",0x331);
  uVar3 = 0;
  if (plVar2 != (longlong *)0x0) {
    wcsncpy_s((wchar_t *)(plVar2 + 2),0x81,param_2,0x80);
    *(undefined2 *)(plVar2 + 0x22) = 0;
    wcsncpy_s((wchar_t *)((longlong)plVar2 + 0x112),0x81,param_3,0x80);
    *(undefined2 *)((longlong)plVar2 + 0x212) = 0;
    lVar1 = *param_1;
    plVar2[1] = (longlong)param_1;
    *plVar2 = lVar1;
    lVar1 = *param_1;
    *(longlong **)(lVar1 + 8) = plVar2;
    *param_1 = (longlong)plVar2;
    uVar3 = CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
  }
  return uVar3;
}



// ===== sub_2CBC0  PipeThreadStateList_Clear  size=145 =====

void PipeThreadStateList_Clear(longlong *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  plVar1 = param_1 + 0x43;
  plVar3 = (longlong *)*param_1;
  while (plVar3 != plVar1) {
    plVar2 = (longlong *)*plVar3;
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,plVar3,L"source\\PipeConsole.cpp",0x34d);
    plVar3 = plVar2;
  }
  param_1[1] = (longlong)param_1;
  *(undefined2 *)(param_1 + 2) = 0;
  *(undefined2 *)((longlong)param_1 + 0x112) = 0;
  *(undefined2 *)(param_1 + 0x45) = 0;
  *(undefined2 *)((longlong)param_1 + 0x32a) = 0;
  *param_1 = (longlong)plVar1;
  param_1[0x44] = (longlong)param_1;
  *plVar1 = (longlong)plVar1;
  return;
}



// ===== sub_2CC60  PipeConsole_Shutdown  size=468 =====

void PipeConsole_Shutdown(longlong param_1)

{
  uint *puVar1;
  longlong *plVar2;
  DWORD DVar3;
  longlong *plVar4;
  uint uVar5;
  undefined8 *puVar6;
  longlong lVar7;
  longlong lVar8;
  
  PipeThreadStateList_Clear((longlong *)(param_1 + 0x60));
  PipeThreadStateList_Clear((longlong *)(param_1 + 0x490));
  lVar8 = 4;
  puVar6 = (undefined8 *)(param_1 + 0x9c8);
  lVar7 = 4;
  do {
    DisconnectNamedPipe((HANDLE)*puVar6);
    CloseHandle((HANDLE)*puVar6);
    *puVar6 = 0xffffffffffffffff;
    puVar6 = puVar6 + 0x807;
    lVar7 = lVar7 + -1;
  } while (lVar7 != 0);
  puVar6 = (undefined8 *)(param_1 + 0x10a88);
  do {
    CloseHandle((HANDLE)*puVar6);
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  puVar1 = *(uint **)(DAT_7ff6ce7b7990 + 0x18);
  if (puVar1 != (uint *)0x0) {
    if (*(char *)(param_1 + 0x8f0) != '\0') {
      uVar5 = 0;
      if (*puVar1 != 0) {
        plVar2 = *(longlong **)(puVar1 + 2);
        plVar4 = plVar2;
        do {
          if ((*plVar4 != 0) && (*(longlong *)(*plVar4 + 8) == *(longlong *)(param_1 + 0x8d0))) {
            if ((-1 < (int)uVar5) &&
               ((lVar7 = (longlong)(int)uVar5, plVar2[lVar7] != 0 &&
                (*(longlong *)(*(longlong *)(puVar1 + 4) + lVar7 * 8) != 0)))) {
              (**(code **)(*(longlong *)plVar2[lVar7] + 0x20))();
              DVar3 = WaitForSingleObject(*(HANDLE *)(*(longlong *)(puVar1 + 4) + lVar7 * 8),2000);
              if (DVar3 != 0) {
                TerminateThread(*(HANDLE *)(*(longlong *)(puVar1 + 4) + lVar7 * 8),0);
              }
              *(undefined8 *)(*(longlong *)(puVar1 + 2) + lVar7 * 8) = 0;
              LOCK();
              puVar1[1] = puVar1[1] - 1;
              UNLOCK();
            }
            break;
          }
          uVar5 = uVar5 + 1;
          plVar4 = plVar4 + 1;
        } while (uVar5 < *puVar1);
      }
    }
    if (*(char *)(param_1 + 0x28) != '\0') {
      uVar5 = 0;
      if (*puVar1 != 0) {
        plVar2 = *(longlong **)(puVar1 + 2);
        plVar4 = plVar2;
        do {
          if ((*plVar4 != 0) && (*(longlong *)(*plVar4 + 8) == *(longlong *)(param_1 + 8))) {
            if ((int)uVar5 < 0) {
              return;
            }
            lVar7 = (longlong)(int)uVar5;
            if (plVar2[lVar7] == 0) {
              return;
            }
            if (*(longlong *)(*(longlong *)(puVar1 + 4) + lVar7 * 8) == 0) {
              return;
            }
            (**(code **)(*(longlong *)plVar2[lVar7] + 0x20))();
            DVar3 = WaitForSingleObject(*(HANDLE *)(*(longlong *)(puVar1 + 4) + lVar7 * 8),2000);
            if (DVar3 != 0) {
              TerminateThread(*(HANDLE *)(*(longlong *)(puVar1 + 4) + lVar7 * 8),0);
            }
            *(undefined8 *)(*(longlong *)(puVar1 + 2) + lVar7 * 8) = 0;
            LOCK();
            puVar1[1] = puVar1[1] - 1;
            UNLOCK();
            return;
          }
          uVar5 = uVar5 + 1;
          plVar4 = plVar4 + 1;
        } while (uVar5 < *puVar1);
      }
    }
  }
  return;
}



// ===== sub_2CE50  WindowConsoleThread_dtor_thunk  size=23 =====

undefined8 * WindowConsoleThread_dtor_thunk(undefined8 *param_1)

{
  WindowConsoleThread_dtor(param_1);
  return param_1;
}


