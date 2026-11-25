// #### module: AchievementSessionHandler.cpp   (58 functions) ####

// ===== sub_0AC50  AchievementdFlushTimer_Flush  size=475 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 AchievementdFlushTimer_Flush(longlong *param_1)

{
  longlong lVar1;
  longlong *plVar2;
  bool bVar3;
  longlong lVar4;
  int iVar5;
  undefined8 uVar6;
  undefined4 extraout_var;
  undefined1 auStack_178 [32];
  wchar_t *local_158;
  uint local_150;
  uint local_148;
  uint local_140;
  _SYSTEMTIME local_138;
  wchar_t local_128 [128];
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_178;
  *(int *)(param_1 + 7) = (int)param_1[7] + 5000;
  lVar1 = DAT_7ff6ce7b7980;
  lVar4 = DAT_7ff6ce7b77a8;
  bVar3 = 300000 < (int)param_1[7];
  if ((DAT_7ff6ce7b7980 < 1) || (bVar3)) {
    lVar1 = *(longlong *)(DAT_7ff6ce7b77a8 + 0x10);
    *(undefined4 *)(DAT_7ff6ce7b77a8 + 0x20) = 4;
    if (lVar1 != 0) {
      EnterCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
      *(undefined4 *)(lVar1 + 0x58) = 4;
      LeaveCriticalSection((LPCRITICAL_SECTION)(lVar1 + 0x30));
    }
    plVar2 = *(longlong **)(lVar4 + 8);
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x40))(plVar2,4);
    }
    GetLocalTime(&local_138);
    local_140 = (uint)local_138.wSecond;
    local_148 = (uint)local_138.wMinute;
    local_150 = (uint)local_138.wHour;
    local_158 = (wchar_t *)CONCAT44(local_158._4_4_,(uint)local_138.wDay);
    WcsVFormat(local_128,L" at %04d-%02d-%02d %02d:%02d:%02d",(ulonglong)local_138.wYear,
               (ulonglong)local_138.wMonth);
    if (*(longlong *)(DAT_7ff6ce7b77a8 + 0x10) != 0) {
      PipeConsole_UpdateThreadState(*(longlong *)(DAT_7ff6ce7b77a8 + 0x10),local_128);
    }
    Network_StartPort(1);
    local_158 = L"false";
    if (bVar3) {
      local_158 = L"true";
    }
    LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x47,
             (ushort *)L"[achievementd], flush completed, timeover:%s");
    iVar5 = RefCnt_Release(param_1,L"AchievementSessionHandler.cpp",0x48);
    uVar6 = CONCAT44(extraout_var,iVar5);
  }
  else {
    AchievementEventManager_QueueUnloadAll(*(longlong *)(DAT_7ff6ce7b77a8 + 0x740));
    local_158 = (wchar_t *)lVar1;
    LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x4d,
             (ushort *)L"[achievementd], flushing now, remain:%d");
    uVar6 = TimerQueue_Add(*(longlong *)(DAT_7ff6ce7b7990 + 0x718),5000,(longlong)param_1);
  }
  return CONCAT71((int7)((ulonglong)uVar6 >> 8),1);
}



// ===== sub_0AE30  AchievementGameSessionHandler_OnAccept  size=72 =====

undefined8 AchievementGameSessionHandler_OnAccept(undefined8 param_1,longlong param_2)

{
  undefined8 extraout_RAX;
  undefined8 uVar1;
  
  LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x56,
           (ushort *)L"[achievement-game], session accepted, session-id:0x%I64x",
           *(undefined8 *)(param_2 + 0x68));
  uVar1 = extraout_RAX;
  if (*(longlong *)(DAT_7ff6ce7b77a8 + 0x10) != 0) {
    uVar1 = PipeConsole_UpdateThreadState(*(longlong *)(DAT_7ff6ce7b77a8 + 0x10),(wchar_t *)0x0);
  }
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}



// ===== sub_0AE80  AchievementGameSessionHandler_OnConnectForbidden  size=81 =====

undefined8 AchievementGameSessionHandler_OnConnectForbidden(undefined8 param_1,longlong param_2)

{
  undefined8 extraout_RAX;
  
  LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x5d,
           (ushort *)L"== CRASH == [achievement-game], cannot connect session, session-id:0x%I64x",
           *(undefined8 *)(param_2 + 0x68));
  Assert_FailW((ushort *)L"AchievementSessionHandler.cpp",0x5d,
               (ushort *)
               L"== CRASH == [achievement-game], cannot connect session, session-id:0x%I64x",
               *(undefined8 *)(param_2 + 0x68));
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}



// ===== sub_0AEE0  AchievementGameSessionHandler_OnClose  size=469 =====

void AchievementGameSessionHandler_OnClose(undefined8 param_1,longlong param_2)

{
  int iVar1;
  longlong *plVar2;
  LPCRITICAL_SECTION lpCriticalSection;
  longlong lVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  
  uVar6 = *(undefined8 *)(param_2 + 0x68);
  LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",99,
           (ushort *)L"[achievement-game], session closeed, session-id:0x%I64x",uVar6);
  if ((*(longlong *)(param_2 + 0xc0) != 0) && (*(char *)(param_2 + 0xd0) == '\0')) {
    RefCnt_AddRef(*(longlong *)(param_2 + 0xc0),L"source\\Session.cpp",0x407);
    plVar2 = *(longlong **)(param_2 + 0xc0);
    if (plVar2 != (longlong *)0x0) {
      GameChannelMgr_Remove(*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758),plVar2);
      AchievementEventManager_QueueClusterDisconnect
                (*(longlong *)(DAT_7ff6ce7b77a8 + 0x740),(short)plVar2[5]);
      (**(code **)(*plVar2 + 0x28))(plVar2,0,0);
      RefCnt_Release(plVar2,L"source\\Session.cpp",0x40f);
    }
  }
  lpCriticalSection = *(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758);
  EnterCriticalSection(lpCriticalSection);
  iVar1 = *(int *)&lpCriticalSection[1].OwningThread;
  LeaveCriticalSection(lpCriticalSection);
  if (iVar1 == 0) {
    LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x71,
             (ushort *)L"[achievementd], flush started",uVar6);
    Network_StopPort();
    lVar4 = DAT_7ff6ce7b77a8;
    lVar3 = *(longlong *)(DAT_7ff6ce7b77a8 + 0x10);
    *(undefined4 *)(DAT_7ff6ce7b77a8 + 0x20) = 6;
    if (lVar3 != 0) {
      EnterCriticalSection((LPCRITICAL_SECTION)(lVar3 + 0x30));
      *(undefined4 *)(lVar3 + 0x58) = 6;
      LeaveCriticalSection((LPCRITICAL_SECTION)(lVar3 + 0x30));
    }
    plVar2 = *(longlong **)(lVar4 + 8);
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x40))(plVar2,6);
    }
    puVar5 = (undefined8 *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x40,L"AchievementSessionHandler.cpp");
    if (puVar5 == (undefined8 *)0x0) {
      puVar5 = (undefined8 *)0x0;
    }
    else {
      *(undefined4 *)((longlong)puVar5 + 0xc) = 1;
      *(undefined4 *)(puVar5 + 1) = 10;
      puVar5[2] = 0;
      *(undefined4 *)(puVar5 + 3) = 0;
      *(undefined1 *)((longlong)puVar5 + 0x34) = 0;
      *puVar5 = AchievementdFlushTimer::vftable;
      puVar5[5] = 0;
      puVar5[4] = 0;
      *(undefined4 *)(puVar5 + 6) = 0xffffffff;
      *(undefined4 *)(puVar5 + 7) = 0;
    }
    TimerQueue_Add(*(longlong *)(DAT_7ff6ce7b77a8 + 0x718),5000,(longlong)puVar5);
  }
  return;
}



// ===== sub_0B0C0  AchievementGameSessionHandler_OnPacket  size=409 =====

undefined8
AchievementGameSessionHandler_OnPacket(undefined8 param_1,longlong param_2,longlong param_3)

{
  ushort uVar1;
  char cVar2;
  undefined8 extraout_RAX;
  undefined8 uVar3;
  longlong *plVar4;
  undefined4 extraout_var;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  int line;
  wchar_t *fmt;
  int iVar5;
  
  uVar1 = **(ushort **)(param_3 + 8);
  if ((ushort)(uVar1 - 2) < 2) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x82,
             (ushort *)L"[achievement-game], invalid packet size, session:0x%I64x, size:%d",
             *(undefined8 *)(param_2 + 0x68),(uint)uVar1);
    return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
  }
  uVar1 = (*(ushort **)(param_3 + 8))[1];
  if (((ushort)(uVar1 - 1) < 0xb) &&
     (*(longlong *)(&DAT_7ff6ce7aeb60 + (longlong)(short)uVar1 * 8) != 0)) {
    if (uVar1 == 1) {
      uVar3 = (*(code *)PTR_HandleAchievementGame_Hello_7ff6ce7aeb68)(param_2,param_3);
      if ((char)uVar3 != '\0') goto LAB_7ff6ce70b240;
      iVar5 = 1;
      fmt = L"[achievement-game], packet process failed, session:0x%I64x, command:%d";
      line = 0x92;
    }
    else {
      plVar4 = (longlong *)Session_GetPacketForSend(param_2);
      if (plVar4 != (longlong *)0x0) {
        cVar2 = (**(code **)(&DAT_7ff6ce7aeb60 + (longlong)(short)uVar1 * 8))(param_2,param_3);
        if (cVar2 == '\0') {
          LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x9c,
                   (ushort *)
                   L"[achievement-game], packet process failed, session:0x%I64x, command:%d",
                   *(undefined8 *)(param_2 + 0x68),(int)(short)uVar1);
        }
        iVar5 = RefCnt_Release(plVar4,L"source\\Session.cpp",0x40f);
        uVar3 = CONCAT44(extraout_var,iVar5);
        goto LAB_7ff6ce70b240;
      }
      iVar5 = (int)(short)uVar1;
      fmt = L"[achievement-game], invalid packet; not authorized, session:0x%I64x, command:%d";
      line = 0xa4;
    }
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",line,(ushort *)fmt,
             *(undefined8 *)(param_2 + 0x68),iVar5);
    uVar3 = extraout_RAX_00;
  }
  else {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x89,
             (ushort *)L"[achievement-game], invalid command, session:0x%I64x, command:%d",
             *(undefined8 *)(param_2 + 0x68),(int)(short)uVar1);
    uVar3 = extraout_RAX_01;
  }
LAB_7ff6ce70b240:
  return CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
}



// ===== sub_0B260  AchievementGameChannel_Ctor  size=33 =====

undefined8 * AchievementGameChannel_Ctor(undefined8 *param_1)

{
  *param_1 = AchievementGameChannel::vftable;
  Channel_dtor(param_1);
  return param_1;
}



// ===== sub_0B290  GameChannelMgr_Ctor  size=132 =====

LPCRITICAL_SECTION GameChannelMgr_Ctor(LPCRITICAL_SECTION param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0xfffffffffffffffe;
  InitializeCriticalSection(param_1);
  param_1[1].OwningThread = (HANDLE)0x0;
  uVar1 = (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                    (DAT_7ff6ce7b7428,0x30,
                     L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
                     ,0x3c,uVar1);
  param_1[1].LockCount = (int)uVar1;
  param_1[1].RecursionCount = (int)((ulonglong)uVar1 >> 0x20);
  *(undefined8 *)uVar1 = uVar1;
  *(longlong *)(*(longlong *)&param_1[1].LockCount + 8) = *(longlong *)&param_1[1].LockCount;
  *(longlong *)(*(longlong *)&param_1[1].LockCount + 0x10) = *(longlong *)&param_1[1].LockCount;
  *(undefined1 *)(*(longlong *)&param_1[1].LockCount + 0x28) = 1;
  *(undefined1 *)(*(longlong *)&param_1[1].LockCount + 0x29) = 1;
  param_1[1].SpinCount = 0;
  param_1[2].DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  param_1[2].LockCount = 0;
  param_1[2].RecursionCount = 0;
  return param_1;
}



// ===== sub_0B320  GameChannelMgr_Dtor  size=79 =====

void GameChannelMgr_Dtor(longlong param_1)

{
  undefined8 local_res10 [3];
  
  StdTreeEraseRange(param_1,local_res10,(longlong *)**(longlong **)(param_1 + 8),
                    *(longlong **)(param_1 + 8));
                    /* WARNING: Could not recover jumptable at 0x7ff6ce70b36b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 8),
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
             ,0x40);
  return;
}



// ===== sub_0B370  GameChannelMgr_Finalize  size=160 =====

void GameChannelMgr_Finalize(LPCRITICAL_SECTION param_1)

{
  undefined8 uVar1;
  undefined8 local_res18;
  
  if (param_1[1].SpinCount != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[1].SpinCount,
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40,0xfffffffffffffffe);
  }
  param_1[1].SpinCount = 0;
  param_1[2].DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  param_1[2].LockCount = 0;
  param_1[2].RecursionCount = 0;
  StdTreeEraseRange((longlong)(param_1 + 1),&local_res18,
                    (longlong *)**(longlong **)&param_1[1].LockCount,
                    *(longlong **)&param_1[1].LockCount);
  uVar1._0_4_ = param_1[1].LockCount;
  uVar1._4_4_ = param_1[1].RecursionCount;
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,uVar1,
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
             ,0x40);
                    /* WARNING: Could not recover jumptable at 0x7ff6ce70b409. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DeleteCriticalSection(param_1);
  return;
}



// ===== sub_0B410  GameChannelMgr_LoadIpListXml  size=1309 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong GameChannelMgr_LoadIpListXml(LPCRITICAL_SECTION param_1,undefined8 param_2)

{
  ULONG_PTR *pUVar1;
  code *pcVar2;
  LPCRITICAL_SECTION lpCriticalSection;
  char cVar3;
  int iVar4;
  HMODULE hModule;
  FARPROC pFVar5;
  FARPROC pFVar6;
  wchar_t *pwVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong lVar10;
  longlong *plVar11;
  LPCWSTR lpWideCharStr;
  PRTL_CRITICAL_SECTION_DEBUG p_Var12;
  ulonglong extraout_RAX;
  ulonglong uVar13;
  ulonglong uVar14;
  PRTL_CRITICAL_SECTION_DEBUG p_Var15;
  byte bVar16;
  wchar_t *pwVar17;
  _RTL_CRITICAL_SECTION *p_Var18;
  _RTL_CRITICAL_SECTION *p_Var19;
  PRTL_CRITICAL_SECTION_DEBUG p_Var20;
  undefined1 uVar21;
  undefined1 auStackY_f8 [32];
  undefined1 local_b8 [48];
  HMODULE local_88;
  longlong *local_80;
  FARPROC local_78;
  LPCRITICAL_SECTION local_70;
  undefined8 local_68;
  CHAR local_60 [30];
  undefined2 local_42;
  ulonglong local_40;
  
  local_68 = 0xfffffffffffffffe;
  local_40 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_f8;
  bVar16 = 0;
  p_Var18 = (_RTL_CRITICAL_SECTION *)0x0;
  local_b8._8_8_ = (_RTL_CRITICAL_SECTION *)0x0;
  p_Var15 = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  local_b8._16_8_ = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  p_Var20 = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  local_b8._24_8_ = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  local_70 = param_1;
  hModule = LoadLibraryW(L"XmlReader_sv64.dll");
  local_88 = hModule;
  if (hModule == (HMODULE)0x0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0xcf,
             (ushort *)L"[daemon-list], %s missing.");
    return extraout_RAX & 0xffffffffffffff00;
  }
  pFVar5 = GetProcAddress(hModule,"GetInterfaceVersion");
  pFVar6 = GetProcAddress(hModule,"CreateXmlReader");
  local_78 = GetProcAddress(local_88,"DestroyXmlReader");
  pwVar7 = (wchar_t *)(*pFVar5)();
  if (pwVar7 == (wchar_t *)0x0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0xd6,
             (ushort *)L"[daemon-list], xml-reader version invalid");
    goto LAB_7ff6ce70b877;
  }
  iVar4 = _wcsicmp(L"13",pwVar7);
  if (iVar4 != 0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0xdb,
             (ushort *)
             L"[daemon-list], xml-reader version invalid, current version:%s, loaded version:%s");
    goto LAB_7ff6ce70b877;
  }
  plVar8 = (longlong *)(*pFVar6)();
  local_80 = plVar8;
  if (plVar8 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0xe2,
             (ushort *)L"[daemon-list], xml-reader create failed");
    goto LAB_7ff6ce70b877;
  }
  cVar3 = (**(code **)*plVar8)(plVar8,0,0);
  bVar16 = 0;
  if (cVar3 == '\0') {
    pwVar7 = L"[daemon-list], xml-reader initialize failed";
    iVar4 = 0xe8;
LAB_7ff6ce70b863:
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",iVar4,(ushort *)pwVar7);
  }
  else {
    plVar9 = (longlong *)(**(code **)(*plVar8 + 0x30))(plVar8,param_2);
    local_b8._40_8_ = plVar9;
    if ((plVar9 == (longlong *)0x0) || (lVar10 = (**(code **)(*plVar9 + 0x10))(), lVar10 == 0)) {
      pwVar7 = L"[daemon-list], no root in document";
      iVar4 = 0xef;
      goto LAB_7ff6ce70b863;
    }
    plVar11 = (longlong *)(**(code **)(*plVar9 + 0x10))(plVar9);
    plVar11 = (longlong *)(**(code **)(*plVar11 + 0x60))(plVar11);
    if (plVar11 != (longlong *)0x0) {
      plVar11 = (longlong *)(**(code **)(*plVar11 + 0x30))(plVar11);
      if (plVar11 != (longlong *)0x0) {
        do {
          cVar3 = (**(code **)(*plVar11 + 8))(plVar11);
          if (cVar3 == '\0') break;
          iVar4 = (**(code **)*plVar11)(plVar11);
          if (iVar4 == 1) {
            plVar8 = (longlong *)(**(code **)(*plVar11 + 0x88))(plVar11);
            uVar21 = plVar8 == (longlong *)0x0;
            if (!(bool)uVar21) {
              pwVar7 = (wchar_t *)(**(code **)(*plVar8 + 0x18))(plVar8);
              lVar10 = 8;
              pwVar17 = L"cluster";
              do {
                if (lVar10 == 0) break;
                lVar10 = lVar10 + -1;
                uVar21 = *pwVar7 == *pwVar17;
                pwVar7 = pwVar7 + 1;
                pwVar17 = pwVar17 + 1;
              } while ((bool)uVar21);
              if ((((bool)uVar21) &&
                  (lVar10 = (**(code **)(*plVar8 + 0x40))(plVar8,L"cluster-id"), lVar10 != 0)) &&
                 (lVar10 = (**(code **)(*plVar8 + 0x40))(plVar8,&DAT_7ff6ce779c00), lVar10 != 0)) {
                pwVar7 = (wchar_t *)(**(code **)(*plVar8 + 0x40))(plVar8,L"cluster-id");
                iVar4 = _wtoi(pwVar7);
                local_b8._4_2_ = SUB42(iVar4,0);
                lpWideCharStr = (LPCWSTR)(**(code **)(*plVar8 + 0x40))(plVar8);
                local_42 = 0;
                WideCharToMultiByte(0,0,lpWideCharStr,-1,local_60,0x1f,(LPCSTR)0x0,(LPBOOL)0x0);
                local_b8._0_4_ = inet_addr(local_60);
                if (((PRTL_CRITICAL_SECTION_DEBUG)local_b8 < p_Var15) &&
                   (p_Var18 <= (_RTL_CRITICAL_SECTION *)local_b8)) {
                  lVar10 = -0x58 - (longlong)p_Var18;
                  if (p_Var15 == p_Var20) {
                    uVar13 = (longlong)p_Var15 - (longlong)p_Var18 >> 3;
                    if (0x1ffffffffffffffe < uVar13) {
                      std::_Xlength_error("vector<T> too long");
                      pcVar2 = (code *)swi(3);
                      uVar13 = (*pcVar2)();
                      return uVar13;
                    }
                    uVar13 = uVar13 + 1;
                    uVar14 = (longlong)p_Var20 - (longlong)p_Var18 >> 3;
                    if (uVar14 < uVar13) {
                      if (0x1fffffffffffffff - (uVar14 >> 1) < uVar14) {
                        uVar14 = 0;
                      }
                      else {
                        uVar14 = uVar14 + (uVar14 >> 1);
                      }
                      if (uVar14 < uVar13) {
                        uVar14 = uVar13;
                      }
                      StdVectorReserve((longlong *)(local_b8 + 8),uVar14);
                      p_Var15 = (PRTL_CRITICAL_SECTION_DEBUG)local_b8._16_8_;
                      p_Var18 = (_RTL_CRITICAL_SECTION *)local_b8._8_8_;
                      p_Var20 = (PRTL_CRITICAL_SECTION_DEBUG)local_b8._24_8_;
                    }
                  }
                  if (p_Var15 != (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
                    p_Var12 = (&p_Var18->DebugInfo)[(longlong)(local_60 + lVar10) >> 3];
LAB_7ff6ce70b800:
                    *(PRTL_CRITICAL_SECTION_DEBUG *)p_Var15 = p_Var12;
                  }
                }
                else {
                  if (p_Var15 == p_Var20) {
                    uVar13 = (longlong)p_Var15 - (longlong)p_Var18 >> 3;
                    if (0x1ffffffffffffffe < uVar13) {
                      std::_Xlength_error("vector<T> too long");
                      pcVar2 = (code *)swi(3);
                      uVar13 = (*pcVar2)();
                      return uVar13;
                    }
                    uVar13 = uVar13 + 1;
                    uVar14 = (longlong)p_Var20 - (longlong)p_Var18 >> 3;
                    if (uVar14 < uVar13) {
                      if (0x1fffffffffffffff - (uVar14 >> 1) < uVar14) {
                        uVar14 = 0;
                      }
                      else {
                        uVar14 = uVar14 + (uVar14 >> 1);
                      }
                      if (uVar14 < uVar13) {
                        uVar14 = uVar13;
                      }
                      StdVectorReserve((longlong *)(local_b8 + 8),uVar14);
                      p_Var15 = (PRTL_CRITICAL_SECTION_DEBUG)local_b8._16_8_;
                      p_Var18 = (_RTL_CRITICAL_SECTION *)local_b8._8_8_;
                      p_Var20 = (PRTL_CRITICAL_SECTION_DEBUG)local_b8._24_8_;
                    }
                  }
                  if (p_Var15 != (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
                    p_Var12 = (PRTL_CRITICAL_SECTION_DEBUG)
                              CONCAT26(local_b8._6_2_,CONCAT24(local_b8._4_2_,local_b8._0_4_));
                    goto LAB_7ff6ce70b800;
                  }
                }
                p_Var15 = (PRTL_CRITICAL_SECTION_DEBUG)&p_Var15->CriticalSection;
                local_b8._16_8_ = p_Var15;
              }
            }
          }
          plVar11 = (longlong *)(**(code **)(*plVar11 + 0x40))(plVar11);
        } while (plVar11 != (longlong *)0x0);
        plVar8 = local_80;
        plVar9 = (longlong *)local_b8._40_8_;
      }
      bVar16 = 1;
    }
    (**(code **)(*plVar8 + 0x40))(plVar8,plVar9);
  }
  (*local_78)(plVar8);
LAB_7ff6ce70b877:
  FreeLibrary(local_88);
  lpCriticalSection = local_70;
  p_Var19 = p_Var18;
  if (bVar16 != 0) {
    EnterCriticalSection(local_70);
    pUVar1 = &lpCriticalSection[1].SpinCount;
    if (pUVar1 != (ULONG_PTR *)(local_b8 + 8)) {
      p_Var19 = (_RTL_CRITICAL_SECTION *)*pUVar1;
      *pUVar1 = (ULONG_PTR)p_Var18;
      lpCriticalSection[2].DebugInfo = p_Var15;
      *(PRTL_CRITICAL_SECTION_DEBUG *)&lpCriticalSection[2].LockCount = p_Var20;
    }
    LeaveCriticalSection(lpCriticalSection);
  }
  if (p_Var19 != (_RTL_CRITICAL_SECTION *)0x0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,p_Var19,
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40);
  }
  return (ulonglong)bVar16;
}



// ===== sub_0B930  GameChannelMgr_CreateDefaultIpListXml  size=135 =====

void GameChannelMgr_CreateDefaultIpListXml(wchar_t *param_1)

{
  errno_t eVar1;
  FILE *local_18 [3];
  
  eVar1 = _wfopen_s(local_18,param_1,L"wt");
  if (eVar1 == 0) {
    fprintf(local_18[0],"<?xml version=\'1.0\' encoding=\'UTF-8\'?>\n");
    fprintf(local_18[0],"<cluster-list>\n");
    fprintf(local_18[0],"\t<cluster ip=\'70.1.2.117\' cluster-id=\'1\'/>\n");
    fprintf(local_18[0],"\t<cluster ip=\'70.1.2.117\' cluster-id=\'10001\'/>\n");
    fprintf(local_18[0],"</cluster-list>\n");
    fclose(local_18[0]);
  }
  return;
}



// ===== sub_0B9C0  GameChannelMgr_Dump  size=263 =====

void GameChannelMgr_Dump(LPCRITICAL_SECTION param_1)

{
  _struct_1249 in;
  _union_1248 *p_Var1;
  longlong lVar2;
  char *_Src;
  _union_1248 *p_Var3;
  char *_Dst;
  LPWSTR lpWideCharStr;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar5;
  LPWSTR pWVar4;
  
  EnterCriticalSection(param_1);
  p_Var3 = (_union_1248 *)param_1[1].SpinCount;
  p_Var1 = (_union_1248 *)param_1[2].DebugInfo;
  if (p_Var3 != p_Var1) {
    lVar2 = *(longlong *)ThreadLocalStoragePointer;
    _Dst = (char *)(lVar2 + 0x30);
    lpWideCharStr = (LPWSTR)(lVar2 + 0x50);
    do {
      uVar5 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
      in = p_Var3->S_un_b;
      *lpWideCharStr = L'\0';
      *_Dst = '\0';
      _Src = inet_ntoa((in_addr)in);
      if (_Src != (char *)0x0) {
        strcpy_s(_Dst,0x20,_Src);
      }
      if (_Dst != (char *)0x0) {
        *(undefined2 *)(lVar2 + 0x8e) = 0;
        pWVar4 = lpWideCharStr;
        MultiByteToWideChar(0,0,_Dst,-1,lpWideCharStr,0x1f);
        uVar5 = (undefined4)((ulonglong)pWVar4 >> 0x20);
      }
      in_stack_ffffffffffffffd8 = CONCAT44(uVar5,(int)(short)p_Var3[1].S_un_w.s_w1);
      LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x143,
               (ushort *)L"[daemon-list], dump, cluster-id:%d, ip:%s",in_stack_ffffffffffffffd8,
               lpWideCharStr);
      p_Var3 = p_Var3 + 2;
    } while (p_Var3 != p_Var1);
  }
                    /* WARNING: Could not recover jumptable at 0x7ff6ce70bac0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection(param_1);
  return;
}



// ===== sub_0BAD0  GameChannelMgr_Shutdown  size=304 =====

void GameChannelMgr_Shutdown(LPCRITICAL_SECTION param_1)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  ulonglong uVar8;
  
  EnterCriticalSection(param_1);
  puVar2 = *(undefined8 **)&param_1[1].LockCount;
  puVar3 = (undefined8 *)*puVar2;
  while (puVar3 != puVar2) {
    plVar4 = (longlong *)puVar3[4];
    plVar7 = (longlong *)(**(code **)(*plVar4 + 0x30))(plVar4);
    if (plVar7 != (longlong *)0x0) {
      (**(code **)(*plVar4 + 0x28))(plVar4,0,0);
      EnterCriticalSection((LPCRITICAL_SECTION)(plVar7 + 3));
      uVar8 = Session_Close((longlong)plVar7,'\0');
      LeaveCriticalSection((LPCRITICAL_SECTION)(plVar7 + 3));
      if ((char)uVar8 != '\0') {
        Port_RemoveBySession((undefined4 *)plVar7[0x17],plVar7);
      }
      RefCnt_Release(plVar7,
                     L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\Channel.h"
                     ,0x34);
    }
    RefCnt_Release((longlong *)puVar3[4],L"AchievementSessionHandler.cpp",0x153);
    if (*(char *)((longlong)puVar3 + 0x29) == '\0') {
      puVar5 = (undefined8 *)puVar3[2];
      if (*(char *)((longlong)puVar5 + 0x29) == '\0') {
        cVar1 = *(char *)((longlong)*puVar5 + 0x29);
        puVar3 = puVar5;
        puVar5 = (undefined8 *)*puVar5;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar5 + 0x29);
          puVar3 = puVar5;
          puVar5 = (undefined8 *)*puVar5;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar3[1] + 0x29);
        puVar6 = (undefined8 *)puVar3[1];
        puVar5 = puVar3;
        while ((puVar3 = puVar6, cVar1 == '\0' && (puVar5 == (undefined8 *)puVar3[2]))) {
          cVar1 = *(char *)((longlong)puVar3[1] + 0x29);
          puVar6 = (undefined8 *)puVar3[1];
          puVar5 = puVar3;
        }
      }
    }
  }
                    /* WARNING: Could not recover jumptable at 0x7ff6ce70bbf9. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection(param_1);
  return;
}



// ===== sub_0BC00  GameChannelMgr_AddOrReplace  size=229 =====

undefined8 GameChannelMgr_AddOrReplace(LPCRITICAL_SECTION param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  longlong *plVar3;
  int iVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined8 extraout_RAX;
  undefined4 extraout_var;
  undefined8 uVar7;
  longlong *plVar8;
  undefined8 local_res8;
  short local_28 [4];
  longlong local_20;
  
  plVar8 = (longlong *)0x0;
  EnterCriticalSection(param_1);
  sVar2 = *(short *)(param_2 + 0x28);
  plVar6 = (longlong *)(*(longlong **)&param_1[1].LockCount)[1];
  cVar1 = *(char *)((longlong)plVar6 + 0x29);
  plVar3 = *(longlong **)&param_1[1].LockCount;
  while (cVar1 == '\0') {
    if ((short)plVar6[3] < sVar2) {
      plVar5 = (longlong *)plVar6[2];
      plVar6 = plVar3;
    }
    else {
      plVar5 = (longlong *)*plVar6;
    }
    plVar3 = plVar6;
    plVar6 = plVar5;
    cVar1 = *(char *)((longlong)plVar5 + 0x29);
  }
  if ((plVar3 == *(longlong **)&param_1[1].LockCount) || ((short)plVar3[3] != sVar2)) {
    local_28[0] = sVar2;
    local_20 = param_2;
    plVar6 = StdMapNodeAlloc((longlong)(param_1 + 1),local_28);
    StdMapInsertHint((longlong)(param_1 + 1),&local_res8,plVar3,plVar6);
  }
  else {
    plVar8 = (longlong *)plVar3[4];
    plVar3[4] = param_2;
    RefCnt_AddRef(param_2,L"AchievementSessionHandler.cpp",0x171);
  }
  LeaveCriticalSection(param_1);
  uVar7 = extraout_RAX;
  if (plVar8 != (longlong *)0x0) {
    FUN_7ff6ce725dc0(plVar8);
    iVar4 = RefCnt_Release(plVar8,L"AchievementSessionHandler.cpp",0x17d);
    uVar7 = CONCAT44(extraout_var,iVar4);
  }
  return CONCAT71((int7)((ulonglong)uVar7 >> 8),1);
}



// ===== sub_0BCF0  GameChannelMgr_Remove  size=179 =====

undefined8 GameChannelMgr_Remove(LPCRITICAL_SECTION param_1,longlong *param_2)

{
  char cVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  undefined8 extraout_RAX;
  undefined8 *puVar4;
  undefined8 **ppuVar5;
  undefined8 *local_res8;
  undefined8 *local_res10;
  
  EnterCriticalSection(param_1);
  puVar4 = (undefined8 *)(*(undefined8 **)&param_1[1].LockCount)[1];
  cVar1 = *(char *)((longlong)puVar4 + 0x29);
  local_res8 = *(undefined8 **)&param_1[1].LockCount;
  while (cVar1 == '\0') {
    if (*(short *)(puVar4 + 3) < (short)param_2[5]) {
      puVar3 = (undefined8 *)puVar4[2];
      puVar4 = local_res8;
    }
    else {
      puVar3 = (undefined8 *)*puVar4;
    }
    local_res8 = puVar4;
    puVar4 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x29);
  }
  if ((local_res8 == *(undefined8 **)&param_1[1].LockCount) ||
     ((short)param_2[5] < *(short *)(local_res8 + 3))) {
    local_res10 = *(undefined8 **)&param_1[1].LockCount;
    ppuVar5 = &local_res10;
  }
  else {
    ppuVar5 = &local_res8;
  }
  plVar2 = *ppuVar5;
  if ((plVar2 != *(longlong **)&param_1[1].LockCount) && ((longlong *)plVar2[4] == param_2)) {
    StdMapErase((longlong)(param_1 + 1),&local_res8,plVar2);
    RefCnt_Release(param_2,L"AchievementSessionHandler.cpp",399);
  }
  LeaveCriticalSection(param_1);
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}



// ===== sub_0BDB0  GameChannelMgr_CheckPingTimeout  size=569 =====

void GameChannelMgr_CheckPingTimeout(LPCRITICAL_SECTION param_1,longlong param_2)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong *plVar4;
  ULONGLONG UVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  ulonglong uVar8;
  int iVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  undefined8 local_res8;
  longlong alStack_348 [100];
  
  UVar5 = GetTickCount64();
  lVar11 = 0;
  lVar12 = UVar5 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38);
  iVar9 = 0;
  EnterCriticalSection(param_1);
  plVar2 = *(longlong **)&param_1[1].LockCount;
  lVar10 = 0;
  plVar7 = (longlong *)*plVar2;
  while ((plVar7 != plVar2 && (lVar10 < 100))) {
    if (param_2 < lVar12 - *(longlong *)(plVar7[4] + 0x30)) {
      alStack_348[lVar10] = plVar7[4];
      iVar9 = iVar9 + 1;
      lVar10 = lVar10 + 1;
      puVar6 = StdMapErase((longlong)(param_1 + 1),&local_res8,plVar7);
      plVar7 = (longlong *)*puVar6;
    }
    else if (*(char *)((longlong)plVar7 + 0x29) == '\0') {
      plVar3 = (longlong *)plVar7[2];
      if (*(char *)((longlong)plVar3 + 0x29) == '\0') {
        cVar1 = *(char *)(*plVar3 + 0x29);
        plVar7 = plVar3;
        plVar3 = (longlong *)*plVar3;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar3 + 0x29);
          plVar7 = plVar3;
          plVar3 = (longlong *)*plVar3;
        }
      }
      else {
        cVar1 = *(char *)(plVar7[1] + 0x29);
        plVar4 = (longlong *)plVar7[1];
        plVar3 = plVar7;
        while ((plVar7 = plVar4, cVar1 == '\0' && (plVar3 == (longlong *)plVar7[2]))) {
          cVar1 = *(char *)(plVar7[1] + 0x29);
          plVar4 = (longlong *)plVar7[1];
          plVar3 = plVar7;
        }
      }
    }
  }
  LeaveCriticalSection(param_1);
  if (0 < iVar9) {
    do {
      plVar2 = (longlong *)alStack_348[lVar11];
      plVar7 = (longlong *)(**(code **)(*plVar2 + 0x30))(plVar2);
      if (plVar7 != (longlong *)0x0) {
        lVar10 = lVar12 - plVar2[6];
        LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x1b9,
                 (ushort *)
                 L"[achievement-game], ping timeout, session-id:0x%I64x, cluster-id:%d, last-received:%I64d, current:%I64d, diff:%I64d"
                 ,plVar7[0xd],(int)(short)plVar2[5],plVar2[6],lVar12,lVar10);
        if (*(char *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x49) != '\0') {
          LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x1be,
                   (ushort *)
                   L"[achievement-game], disconnect by ping, session-id:0x%I64x, cluster-id:%d, last-received:%I64d, current:%I64d, diff:%I64d"
                   ,plVar7[0xd],(int)(short)plVar2[5],plVar2[6],lVar12,lVar10);
          EnterCriticalSection((LPCRITICAL_SECTION)(plVar7 + 3));
          uVar8 = Session_Close((longlong)plVar7,'\x01');
          LeaveCriticalSection((LPCRITICAL_SECTION)(plVar7 + 3));
          if ((char)uVar8 != '\0') {
            Port_RemoveBySession((undefined4 *)plVar7[0x17],plVar7);
          }
        }
        RefCnt_Release(plVar7,
                       L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\Channel.h"
                       ,0x34);
      }
      RefCnt_Release(plVar2,L"AchievementSessionHandler.cpp",0x1c4);
      lVar11 = lVar11 + 1;
    } while (lVar11 < iVar9);
  }
  return;
}



// ===== sub_0BFF0  AchievementGameChannel_SendFmt  size=192 =====

ulonglong AchievementGameChannel_SendFmt
                    (LPCRITICAL_SECTION param_1,short param_2,char *param_3,undefined8 param_4)

{
  longlong *plVar1;
  ulonglong extraout_RAX;
  longlong *plVar2;
  undefined8 local_res20;
  
  local_res20 = param_4;
  plVar1 = (longlong *)AchievementGameChannel_FindByCluster(param_1,param_2);
  if (plVar1 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x1e4,
             (ushort *)L"[achievement-game], channel get failed, cluster-id:%d",(int)param_2);
    return extraout_RAX & 0xffffffffffffff00;
  }
  plVar2 = (longlong *)(**(code **)(*plVar1 + 0x30))(plVar1);
  if (plVar2 != (longlong *)0x0) {
    Session_SendPacket((longlong)plVar2,param_3,(longlong)&local_res20);
    RefCnt_Release(plVar2,
                   L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\Channel.h"
                   ,0x34);
  }
  RefCnt_Release(plVar1,L"AchievementSessionHandler.cpp",0x1ed);
  return (ulonglong)(plVar2 != (longlong *)0x0);
}



// ===== sub_0C0B0  AchievementGameChannel_FindByCluster  size=172 =====

longlong AchievementGameChannel_FindByCluster(LPCRITICAL_SECTION param_1,short param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 **ppuVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 *local_res8;
  undefined8 *local_res18;
  
  lVar4 = 0;
  EnterCriticalSection(param_1);
  puVar5 = (undefined8 *)(*(undefined8 **)&param_1[1].LockCount)[1];
  cVar1 = *(char *)((longlong)puVar5 + 0x29);
  local_res8 = *(undefined8 **)&param_1[1].LockCount;
  while (cVar1 == '\0') {
    if (*(short *)(puVar5 + 3) < param_2) {
      puVar2 = (undefined8 *)puVar5[2];
      puVar5 = local_res8;
    }
    else {
      puVar2 = (undefined8 *)*puVar5;
    }
    local_res8 = puVar5;
    puVar5 = puVar2;
    cVar1 = *(char *)((longlong)puVar2 + 0x29);
  }
  if ((local_res8 == *(undefined8 **)&param_1[1].LockCount) ||
     (param_2 < *(short *)(local_res8 + 3))) {
    local_res18 = *(undefined8 **)&param_1[1].LockCount;
    ppuVar3 = &local_res18;
  }
  else {
    ppuVar3 = &local_res8;
  }
  if (*ppuVar3 != *(undefined8 **)&param_1[1].LockCount) {
    lVar4 = (*ppuVar3)[4];
    RefCnt_AddRef(lVar4,L"AchievementSessionHandler.cpp",0x20b);
  }
  LeaveCriticalSection(param_1);
  return lVar4;
}



// ===== sub_0C160  HandleAchievementGame_Hello  size=1071 =====

undefined8 HandleAchievementGame_Hello(longlong param_1,longlong param_2)

{
  int iVar1;
  LPCRITICAL_SECTION lpCriticalSection;
  bool bVar2;
  longlong lVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  undefined8 uVar7;
  LPWSTR pWVar8;
  longlong *plVar9;
  ULONGLONG UVar10;
  undefined4 extraout_var;
  __time64_t _Var11;
  ulonglong uVar12;
  PRTL_CRITICAL_SECTION_DEBUG p_Var13;
  short local_res18 [4];
  undefined1 local_res20 [8];
  int *piVar14;
  short *psVar15;
  undefined4 uVar16;
  int local_38;
  int local_34 [3];
  
  psVar15 = local_res18;
  piVar14 = &local_38;
  sVar5 = Packet_Decompose(param_2,"hiih",local_res20,local_34);
  sVar4 = local_res18[0];
  if (sVar5 == 0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x226,
             (ushort *)L"[achievement-game], hello failed; decompose failed, session:0x%I64x",
             *(undefined8 *)(param_1 + 0x68));
    uVar7 = 2;
LAB_7ff6ce70c1cc:
    uVar7 = Session_SendFmt(param_1,"hh",3,uVar7);
    return CONCAT71((int7)((ulonglong)uVar7 >> 8),1);
  }
  if ((local_34[0] != 9) || (local_38 != 0x18)) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x22f,
             (ushort *)
             L"[achievement-game], hello failed; invalid version, session:0x%I64x, received-version:%d, received-event:%d, current-version:%d, current-event:%d"
             ,*(undefined8 *)(param_1 + 0x68),
             CONCAT44((int)((ulonglong)psVar15 >> 0x20),local_34[0]),local_38,9,0x18);
    uVar7 = 3;
    goto LAB_7ff6ce70c1cc;
  }
  iVar6 = *(int *)(*(longlong *)(param_1 + 0x40) + 0x10);
  lpCriticalSection = *(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758);
  bVar2 = false;
  EnterCriticalSection(lpCriticalSection);
  for (p_Var13 = (PRTL_CRITICAL_SECTION_DEBUG)lpCriticalSection[1].SpinCount;
      p_Var13 != lpCriticalSection[2].DebugInfo;
      p_Var13 = (PRTL_CRITICAL_SECTION_DEBUG)&p_Var13->CriticalSection) {
    iVar1._0_2_ = p_Var13->Type;
    iVar1._2_2_ = p_Var13->CreatorBackTraceIndex;
    if ((iVar1 == iVar6) && (*(short *)&p_Var13->field_0x4 == sVar4)) {
      bVar2 = true;
      break;
    }
  }
  LeaveCriticalSection(lpCriticalSection);
  if (bVar2) {
    plVar9 = (longlong *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x38,L"AchievementSessionHandler.cpp",0x23d,piVar14,psVar15
                       );
    uVar16 = (undefined4)((ulonglong)psVar15 >> 0x20);
    if (plVar9 != (longlong *)0x0) {
      *(undefined4 *)((longlong)plVar9 + 0xc) = 1;
      *(undefined4 *)(plVar9 + 1) = 10;
      plVar9[2] = 0;
      plVar9[3] = 0;
      *(undefined2 *)(plVar9 + 4) = 1;
      *(short *)(plVar9 + 5) = local_res18[0];
      *plVar9 = (longlong)AchievementGameChannel::vftable;
      UVar10 = GetTickCount64();
      plVar9[6] = UVar10 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38);
      (**(code **)(*plVar9 + 0x20))(plVar9,param_1);
      uVar7 = GameChannelMgr_AddOrReplace
                        (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758),(longlong)plVar9);
      if ((char)uVar7 == '\0') {
        LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x24a,
                 (ushort *)
                 L"[achievement-game], hello failed; cannot create channel, session:0x%I64x",
                 *(undefined8 *)(param_1 + 0x68));
        Session_SendFmt(param_1,"hh",3,2);
        iVar6 = RefCnt_Release(plVar9,L"AchievementSessionHandler.cpp",0x24c);
        return CONCAT71((int7)(CONCAT44(extraout_var,iVar6) >> 8),1);
      }
      plVar9 = (longlong *)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,0x70,L"AchievementSessionHandler.cpp",0x251);
      if (plVar9 != (longlong *)0x0) {
        _Var11 = _time64((__time64_t *)0x0);
        *(undefined4 *)((longlong)plVar9 + 0xc) = 1;
        *(undefined4 *)(plVar9 + 1) = 10;
        plVar9[2] = 0;
        plVar9[3] = 0;
        plVar9[5] = 0;
        plVar9[6] = 0;
        *(undefined4 *)(plVar9 + 7) = 0;
        plVar9[8] = 0;
        *plVar9 = (longlong)AchievementEvent::vftable;
        plVar9[9] = 0;
        plVar9[10] = 0;
        plVar9[0xb] = 0;
        plVar9[0xc] = 0;
        LOCK();
        DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
        UNLOCK();
        LOCK();
        DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
        UNLOCK();
        plVar9[3] = _Var11;
        *(short *)((longlong)plVar9 + 0x3a) = local_res18[0];
        lVar3 = DAT_7ff6ce7b77a8;
        plVar9[4] = 0;
        *(undefined2 *)(plVar9 + 7) = 0x70b;
        *plVar9 = (longlong)AchievementClusterConnectedEvent::vftable;
        plVar9[5] = 0;
        plVar9[6] = 0;
        *(undefined2 *)(plVar9 + 0xd) = 0;
        plVar9[8] = (longlong)&PTR_PTR_7ff6ce7ce718;
        AchievementLog_QueueRecord(*(longlong *)(lVar3 + 0x738),(longlong)plVar9);
        RefCnt_Release(plVar9,L"AchievementSessionHandler.cpp",0x255);
      }
      LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",600,
               (ushort *)L"[achievement-game], hello success, session:0x%I64x, cluster-id:%d",
               *(undefined8 *)(param_1 + 0x68),CONCAT44(uVar16,(int)local_res18[0]));
      uVar12 = (ulonglong)(uint)(int)local_res18[0];
      uVar7 = 2;
      goto LAB_7ff6ce70c524;
    }
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x240,
             (ushort *)L"[achievement-game], hello failed; cannot create channel, session:0x%I64x",
             *(undefined8 *)(param_1 + 0x68));
    uVar12 = 2;
  }
  else {
    uVar7 = *(undefined8 *)(param_1 + 0x68);
    pWVar8 = IpToWideString((in_addr)((_union_1248 *)(*(longlong *)(param_1 + 0x40) + 0x10))->S_un_b
                           );
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x237,
             (ushort *)L"[achievement-game], hello failed; not allowed ip, session:0x%I64x, ip:%s",
             uVar7,pWVar8);
    uVar12 = 4;
  }
  uVar7 = 3;
LAB_7ff6ce70c524:
  uVar7 = Session_SendFmt(param_1,"hh",uVar7,uVar12);
  return CONCAT71((int7)((ulonglong)uVar7 >> 8),1);
}



// ===== sub_0C590  HandleAchievementGame_PingReq  size=298 =====

undefined8 HandleAchievementGame_PingReq(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  short sVar2;
  undefined8 extraout_RAX;
  ULONGLONG UVar3;
  undefined8 extraout_RAX_00;
  short local_res18 [4];
  undefined1 local_res20 [8];
  short *psVar4;
  undefined4 uVar5;
  undefined8 local_18 [2];
  
  psVar4 = local_res18;
  local_18[0] = 0;
  local_res18[0] = 0;
  sVar2 = Packet_Decompose(param_2,"hqh",local_res20,local_18);
  if (sVar2 == 0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x266,
             (ushort *)L"[achievement-game], ping failed; decompose failed",psVar4);
    return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
  }
  uVar5 = (undefined4)((ulonglong)psVar4 >> 0x20);
  Session_SendFmt(param_1,"hqh",5,local_18[0]);
  if ((*(longlong *)(param_1 + 0xc0) != 0) && (*(char *)(param_1 + 0xd0) == '\0')) {
    RefCnt_AddRef(*(longlong *)(param_1 + 0xc0),L"source\\Session.cpp",0x407);
    plVar1 = *(longlong **)(param_1 + 0xc0);
    if (plVar1 != (longlong *)0x0) {
      UVar3 = GetTickCount64();
      plVar1[6] = UVar3 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38);
      RefCnt_Release(plVar1,L"source\\Session.cpp",0x40f);
    }
  }
  LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x273,
           (ushort *)L"[achievement-game], ping received, cluster-id:%d, count:%I64d",
           CONCAT44(uVar5,(int)local_res18[0]),local_18[0]);
  return CONCAT71((int7)((ulonglong)extraout_RAX_00 >> 8),1);
}



// ===== sub_0CE20  AchievementManageSessionHandler_OnAccept  size=50 =====

undefined8 AchievementManageSessionHandler_OnAccept(undefined8 param_1,longlong param_2)

{
  undefined8 extraout_RAX;
  
  LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x2d3,
           (ushort *)L"[achievement-manage], session accepted, session-id:0x%I64x",
           *(undefined8 *)(param_2 + 0x68));
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}



// ===== sub_0CE60  AchievementManageSessionHandler_OnConnectForbidden  size=81 =====

undefined8 AchievementManageSessionHandler_OnConnectForbidden(undefined8 param_1,longlong param_2)

{
  undefined8 extraout_RAX;
  
  LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x2d9,
           (ushort *)L"== CRASH == [achievement-manage], cannot connect session, session-id:0x%I64x"
           ,*(undefined8 *)(param_2 + 0x68));
  Assert_FailW((ushort *)L"AchievementSessionHandler.cpp",0x2d9,
               (ushort *)
               L"== CRASH == [achievement-manage], cannot connect session, session-id:0x%I64x",
               *(undefined8 *)(param_2 + 0x68));
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}



// ===== sub_0CEC0  AchievementManageSessionHandler_OnClose  size=163 =====

void AchievementManageSessionHandler_OnClose(undefined8 param_1,longlong param_2)

{
  PRTL_CRITICAL_SECTION_DEBUG p_Var1;
  
  LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x2df,
           (ushort *)L"[achievement-manage], session closeed, session-id:0x%I64x",
           *(undefined8 *)(param_2 + 0x68));
  if ((*(longlong *)(param_2 + 0xc0) != 0) && (*(char *)(param_2 + 0xd0) == '\0')) {
    RefCnt_AddRef(*(longlong *)(param_2 + 0xc0),L"source\\Session.cpp",0x407);
    p_Var1 = *(PRTL_CRITICAL_SECTION_DEBUG *)(param_2 + 0xc0);
    if (p_Var1 != (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
      ManageChannelMgr_RemoveIf(*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x768),p_Var1);
      (**(code **)(*(longlong *)p_Var1 + 0x28))(p_Var1,0,0);
      RefCnt_Release((longlong *)p_Var1,L"source\\Session.cpp",0x40f);
    }
  }
  return;
}



// ===== sub_0CF70  AchievementManageSessionHandler_OnPacket  size=409 =====

undefined8
AchievementManageSessionHandler_OnPacket(undefined8 param_1,longlong param_2,longlong param_3)

{
  ushort uVar1;
  char cVar2;
  undefined8 extraout_RAX;
  undefined8 uVar3;
  longlong *plVar4;
  undefined4 extraout_var;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  int line;
  wchar_t *fmt;
  int iVar5;
  
  uVar1 = **(ushort **)(param_3 + 8);
  if ((ushort)(uVar1 - 2) < 2) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x2f2,
             (ushort *)L"[achievement-manage], invalid packet size, session:0x%I64x, size:%d",
             *(undefined8 *)(param_2 + 0x68),(uint)uVar1);
    return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
  }
  uVar1 = (*(ushort **)(param_3 + 8))[1];
  if (((ushort)(uVar1 - 1) < 7) &&
     (*(longlong *)(&DAT_7ff6ce7aeb20 + (longlong)(short)uVar1 * 8) != 0)) {
    if (uVar1 == 1) {
      uVar3 = (*(code *)PTR_HandleAchievementManage_HelloReq_7ff6ce7aeb28)(param_2,param_3);
      if ((char)uVar3 != '\0') goto LAB_7ff6ce70d0f0;
      iVar5 = 1;
      fmt = L"[achievement-game], packet process failed, session:0x%I64x, command:%d";
      line = 0x302;
    }
    else {
      plVar4 = (longlong *)Session_GetPacketForSend(param_2);
      if (plVar4 != (longlong *)0x0) {
        cVar2 = (**(code **)(&DAT_7ff6ce7aeb20 + (longlong)(short)uVar1 * 8))(param_2,param_3);
        if (cVar2 == '\0') {
          LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x30c,
                   (ushort *)
                   L"[achievement-manage], packet process failed, session:0x%I64x, command:%d",
                   *(undefined8 *)(param_2 + 0x68),(int)(short)uVar1);
        }
        iVar5 = RefCnt_Release(plVar4,L"source\\Session.cpp",0x40f);
        uVar3 = CONCAT44(extraout_var,iVar5);
        goto LAB_7ff6ce70d0f0;
      }
      iVar5 = (int)(short)uVar1;
      fmt = L"[achievement-manage], invalid packet; not authorized, session:0x%I64x, command:%d";
      line = 0x314;
    }
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",line,(ushort *)fmt,
             *(undefined8 *)(param_2 + 0x68),iVar5);
    uVar3 = extraout_RAX_00;
  }
  else {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x2f9,
             (ushort *)L"[achievement-manage], invalid command, session:0x%I64x, command:%d",
             *(undefined8 *)(param_2 + 0x68),(int)(short)uVar1);
    uVar3 = extraout_RAX_01;
  }
LAB_7ff6ce70d0f0:
  return CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
}



// ===== sub_0D110  ManageChannelMgr_RemoveAll  size=129 =====

void ManageChannelMgr_RemoveAll(LPCRITICAL_SECTION param_1)

{
  PRTL_CRITICAL_SECTION_DEBUG p_Var1;
  undefined8 uVar2;
  
  EnterCriticalSection(param_1);
  p_Var1 = param_1[1].DebugInfo;
  param_1[1].DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  LeaveCriticalSection(param_1);
  if (p_Var1 != (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
    uVar2 = (**(code **)(*(longlong *)p_Var1 + 0x38))(p_Var1);
    LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x331,
             (ushort *)L"[achievement-manage], remove from manager, session-id:0x%I64x",uVar2);
    FUN_7ff6ce725dc0((longlong *)p_Var1);
    RefCnt_Release((longlong *)p_Var1,L"AchievementSessionHandler.cpp",0x333);
  }
  return;
}



// ===== sub_0D1A0  ManageChannelMgr_Set  size=203 =====

void ManageChannelMgr_Set(LPCRITICAL_SECTION param_1,PRTL_CRITICAL_SECTION_DEBUG param_2)

{
  PRTL_CRITICAL_SECTION_DEBUG p_Var1;
  undefined8 uVar2;
  
  EnterCriticalSection(param_1);
  p_Var1 = param_1[1].DebugInfo;
  RefCnt_AddRef((longlong)param_2,L"AchievementSessionHandler.cpp",0x33d);
  param_1[1].DebugInfo = param_2;
  uVar2 = (**(code **)(*(longlong *)param_2 + 0x38))(param_2);
  LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x33f,
           (ushort *)L"[achievement-manage], add to manager, session-id:0x%I64x",uVar2);
  LeaveCriticalSection(param_1);
  if (p_Var1 != (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
    uVar2 = (**(code **)(*(longlong *)p_Var1 + 0x38))(p_Var1);
    LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x345,
             (ushort *)L"[achievement-manage], remove from manager, session-id:0x%I64x",uVar2);
    FUN_7ff6ce725dc0((longlong *)p_Var1);
    RefCnt_Release((longlong *)p_Var1,L"AchievementSessionHandler.cpp",0x347);
  }
  return;
}



// ===== sub_0D270  ManageChannelMgr_RemoveIf  size=152 =====

void ManageChannelMgr_RemoveIf(LPCRITICAL_SECTION param_1,PRTL_CRITICAL_SECTION_DEBUG param_2)

{
  PRTL_CRITICAL_SECTION_DEBUG p_Var1;
  undefined8 uVar2;
  PRTL_CRITICAL_SECTION_DEBUG p_Var3;
  
  EnterCriticalSection(param_1);
  p_Var1 = param_1[1].DebugInfo;
  p_Var3 = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
  if (param_2 == p_Var1) {
    param_1[1].DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
    p_Var3 = p_Var1;
  }
  LeaveCriticalSection(param_1);
  if (p_Var3 != (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
    uVar2 = (**(code **)(*(longlong *)p_Var3 + 0x38))(p_Var3);
    LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x35a,
             (ushort *)L"[achievement-manage], remove from manager, session-id:0x%I64x",uVar2);
    FUN_7ff6ce725dc0((longlong *)p_Var3);
    RefCnt_Release((longlong *)p_Var3,L"AchievementSessionHandler.cpp",0x35c);
  }
  return;
}



// ===== sub_0D310  ManageChannelMgr_SendPacket  size=193 =====

ulonglong ManageChannelMgr_SendPacket
                    (LPCRITICAL_SECTION param_1,char *param_2,undefined8 param_3,undefined8 param_4)

{
  PRTL_CRITICAL_SECTION_DEBUG p_Var1;
  ulonglong extraout_RAX;
  longlong *plVar2;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  EnterCriticalSection(param_1);
  p_Var1 = param_1[1].DebugInfo;
  if (p_Var1 != (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
    RefCnt_AddRef((longlong)p_Var1,L"AchievementSessionHandler.cpp",0x367);
  }
  LeaveCriticalSection(param_1);
  if (p_Var1 == (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
    return extraout_RAX & 0xffffffffffffff00;
  }
  plVar2 = (longlong *)(**(code **)(*(longlong *)p_Var1 + 0x30))(p_Var1);
  if (plVar2 != (longlong *)0x0) {
    Session_SendPacket((longlong)plVar2,param_2,(longlong)&local_res18);
    RefCnt_Release(plVar2,
                   L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\Channel.h"
                   ,0x34);
  }
  RefCnt_Release((longlong *)p_Var1,L"AchievementSessionHandler.cpp",0x372);
  return (ulonglong)(plVar2 != (longlong *)0x0);
}



// ===== sub_0D3E0  HandleAchievementManage_HelloReq  size=468 =====

undefined8 HandleAchievementManage_HelloReq(longlong param_1,longlong param_2)

{
  short sVar1;
  undefined8 uVar2;
  PRTL_CRITICAL_SECTION_DEBUG p_Var3;
  wchar_t *pwVar4;
  undefined1 local_res18 [8];
  int local_res20 [2];
  
  sVar1 = Packet_Decompose(param_2,"hi",local_res18,local_res20);
  if (sVar1 == 0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x398,
             (ushort *)L"[achievement-manage], hello failed; decompose failed, session:0x%I64x",
             *(undefined8 *)(param_1 + 0x68));
    uVar2 = 2;
  }
  else {
    if (local_res20[0] == 4) {
      p_Var3 = (PRTL_CRITICAL_SECTION_DEBUG)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,0x30,L"AchievementSessionHandler.cpp",0x3a6);
      if (p_Var3 == (PRTL_CRITICAL_SECTION_DEBUG)0x0) {
        LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x3a9,
                 (ushort *)
                 L"[achievement-manage], hello failed, cannot create channel, session:0x%I64x",
                 *(undefined8 *)(param_1 + 0x68));
        uVar2 = Session_SendFmt(param_1,"hh",3,2);
        return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
      }
      uVar2 = *(undefined8 *)(param_1 + 0x68);
      *(undefined4 *)((longlong)&p_Var3->CriticalSection + 4) = 1;
      *(undefined4 *)&p_Var3->CriticalSection = 10;
      (p_Var3->ProcessLocksList).Flink = (_LIST_ENTRY *)0x0;
      (p_Var3->ProcessLocksList).Blink = (_LIST_ENTRY *)0x0;
      *(undefined2 *)&p_Var3->EntryCount = 0;
      p_Var3->Flags = (int)uVar2;
      p_Var3->CreatorBackTraceIndexHigh = (short)((ulonglong)uVar2 >> 0x20);
      p_Var3->SpareWORD = (short)((ulonglong)uVar2 >> 0x30);
      *(undefined ***)p_Var3 = AchievementManageChannel::vftable;
      Channel_Bind((longlong)p_Var3,param_1);
      ManageChannelMgr_Set(*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x768),p_Var3);
      pwVar4 = L"[achievement-manage], hello success, session:0x%I64x";
      LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x3b3,
               (ushort *)L"[achievement-manage], hello success, session:0x%I64x",
               *(undefined8 *)(param_1 + 0x68));
      uVar2 = Session_SendFmt(param_1,"h",2,pwVar4);
      return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
    }
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x3a0,
             (ushort *)
             L"[achievement-manage], hello failed, invalid version, session:0x%I64x, received-version:%d, current-version:%d"
             ,*(undefined8 *)(param_1 + 0x68),local_res20[0],4);
    uVar2 = 3;
  }
  uVar2 = Session_SendFmt(param_1,"hh",3,uVar2);
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}



// ===== sub_0D5C0  HandleAchievementManage_PingReq  size=140 =====

undefined8 HandleAchievementManage_PingReq(longlong param_1,longlong param_2)

{
  short sVar1;
  undefined8 extraout_RAX;
  undefined8 uVar2;
  undefined1 local_res18 [16];
  undefined8 local_18 [2];
  
  sVar1 = Packet_Decompose(param_2,"hqq",local_res18,local_18);
  if (sVar1 == 0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x3c1,
             (ushort *)L"[achievement-manage], ping failed; decompose failed, session:0x%I64x",
             *(undefined8 *)(param_1 + 0x68));
    return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
  }
  uVar2 = Session_SendFmt(param_1,"hqq",5,local_18[0]);
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}



// ===== sub_0D650  HandleAchievementManage_CheckPcLogin  size=511 =====

undefined8 HandleAchievementManage_CheckPcLogin(longlong param_1,longlong param_2)

{
  longlong lVar1;
  bool bVar2;
  short sVar3;
  undefined8 extraout_RAX;
  longlong *plVar4;
  __time64_t _Var5;
  undefined8 extraout_RAX_00;
  undefined1 local_res18 [8];
  longlong local_res20;
  undefined8 uVar6;
  undefined8 in_stack_ffffffffffffffc0;
  undefined4 uVar8;
  undefined8 uVar7;
  undefined8 local_28;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc0 >> 0x20);
  sVar3 = Packet_Decompose(param_2,"hqq",local_res18,&local_res20);
  if (sVar3 == 0) {
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x3d2,
             (ushort *)L"[achievement-manage], check failed; decompose failed, session:0x%I64x",
             *(undefined8 *)(param_1 + 0x68));
    return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
  }
  bVar2 = AchievementEventManager_ContainsPc
                    (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x740),local_res20);
  uVar7 = CONCAT44(uVar8,(int)bVar2);
  uVar6 = local_28;
  ManageChannelMgr_SendPacket
            (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x768),"hqqc",7,local_res20);
  plVar4 = (longlong *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x70,L"AchievementSessionHandler.cpp",0x3da,uVar6,uVar7);
  if (plVar4 != (longlong *)0x0) {
    _Var5 = _time64((__time64_t *)0x0);
    *(undefined4 *)((longlong)plVar4 + 0xc) = 1;
    *(undefined4 *)(plVar4 + 1) = 10;
    plVar4[2] = 0;
    plVar4[3] = 0;
    plVar4[5] = 0;
    plVar4[6] = 0;
    *(undefined4 *)(plVar4 + 7) = 0;
    plVar4[8] = 0;
    *plVar4 = (longlong)AchievementEvent::vftable;
    plVar4[9] = 0;
    plVar4[10] = 0;
    plVar4[0xb] = 0;
    plVar4[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    plVar4[5] = local_res20;
    lVar1 = DAT_7ff6ce7b77a8;
    plVar4[3] = _Var5;
    plVar4[4] = 0;
    *plVar4 = (longlong)AchievementPcIsLoginedEvent::vftable;
    plVar4[6] = 0;
    *(undefined4 *)(plVar4 + 7) = 0x70f;
    plVar4[8] = (longlong)&PTR_PTR_7ff6ce7ce7b8;
    *(undefined2 *)(plVar4 + 0xd) = 0;
    AchievementLog_QueueRecord(*(longlong *)(lVar1 + 0x738),(longlong)plVar4);
    RefCnt_Release(plVar4,L"AchievementSessionHandler.cpp",0x3de);
  }
  LogWrite(1,(ushort *)L"AchievementSessionHandler.cpp",0x3e1,
           (ushort *)
           L"[achievement-manage], pc login check, session:0x%I64x, pcdbid:0x%I64x, tid:%I64d, result:%d"
           ,*(undefined8 *)(param_1 + 0x68),local_res20,local_28,(int)bVar2);
  return CONCAT71((int7)((ulonglong)extraout_RAX_00 >> 8),1);
}



// ===== sub_0D850  StdMapErase  size=879 =====

undefined8 * StdMapErase(longlong param_1,undefined8 *param_2,longlong *param_3)

{
  char cVar1;
  longlong lVar2;
  code *pcVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong *plVar10;
  
  if (*(char *)((longlong)param_3 + 0x29) != '\0') {
    std::_Xout_of_range("invalid map/set<T> iterator");
    pcVar3 = (code *)swi(3);
    puVar5 = (undefined8 *)(*pcVar3)();
    return puVar5;
  }
  plVar8 = (longlong *)param_3[2];
  plVar9 = param_3 + 2;
  if (*(char *)((longlong)plVar8 + 0x29) == '\0') {
    cVar1 = *(char *)(*plVar8 + 0x29);
    plVar7 = (longlong *)*plVar8;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar7 + 0x29);
      plVar8 = plVar7;
      plVar7 = (longlong *)*plVar7;
    }
  }
  else {
    cVar1 = *(char *)(param_3[1] + 0x29);
    plVar10 = (longlong *)param_3[1];
    plVar7 = param_3;
    while ((plVar8 = plVar10, cVar1 == '\0' && (plVar7 == (longlong *)plVar8[2]))) {
      cVar1 = *(char *)(plVar8[1] + 0x29);
      plVar10 = (longlong *)plVar8[1];
      plVar7 = plVar8;
    }
  }
  plVar7 = (longlong *)*param_3;
  if (*(char *)((longlong)plVar7 + 0x29) == '\0') {
    if (*(char *)(*plVar9 + 0x29) == '\0') {
      plVar10 = (longlong *)plVar8[2];
      if (plVar8 != param_3) {
        plVar7[1] = (longlong)plVar8;
        *plVar8 = *param_3;
        if (plVar8 == (longlong *)*plVar9) {
          plVar7 = plVar8;
        }
        else {
          plVar7 = (longlong *)plVar8[1];
          if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
            plVar10[1] = (longlong)plVar7;
          }
          *plVar7 = (longlong)plVar10;
          plVar8[2] = *plVar9;
          *(longlong **)(*plVar9 + 8) = plVar8;
        }
        if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        }
        else {
          plVar9 = (longlong *)param_3[1];
          if ((longlong *)*plVar9 == param_3) {
            *plVar9 = (longlong)plVar8;
          }
          else {
            plVar9[2] = (longlong)plVar8;
          }
        }
        plVar8[1] = param_3[1];
        lVar2 = plVar8[5];
        *(char *)(plVar8 + 5) = (char)param_3[5];
        *(char *)(param_3 + 5) = (char)lVar2;
        goto LAB_7ff6ce70da1f;
      }
    }
    else {
      plVar10 = plVar7;
    }
  }
  else {
    plVar10 = (longlong *)*plVar9;
  }
  plVar7 = (longlong *)param_3[1];
  if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
    plVar10[1] = (longlong)plVar7;
  }
  if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
    *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar10;
  }
  else if ((longlong *)*plVar7 == param_3) {
    *plVar7 = (longlong)plVar10;
  }
  else {
    plVar7[2] = (longlong)plVar10;
  }
  if ((longlong *)**(longlong **)(param_1 + 8) == param_3) {
    if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
      cVar1 = *(char *)(*plVar10 + 0x29);
      plVar9 = (longlong *)*plVar10;
      plVar6 = plVar10;
      while (plVar4 = plVar9, cVar1 == '\0') {
        plVar9 = (longlong *)*plVar4;
        cVar1 = *(char *)((longlong)plVar9 + 0x29);
        plVar6 = plVar4;
      }
    }
    else {
      plVar6 = plVar7;
    }
    **(longlong **)(param_1 + 8) = (longlong)plVar6;
  }
  lVar2 = *(longlong *)(param_1 + 8);
  if (*(longlong **)(lVar2 + 0x10) == param_3) {
    if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
      cVar1 = *(char *)(plVar10[2] + 0x29);
      plVar9 = (longlong *)plVar10[2];
      plVar6 = plVar10;
      while (plVar4 = plVar9, cVar1 == '\0') {
        plVar9 = (longlong *)plVar4[2];
        cVar1 = *(char *)((longlong)plVar9 + 0x29);
        plVar6 = plVar4;
      }
      *(longlong **)(lVar2 + 0x10) = plVar6;
    }
    else {
      *(longlong **)(lVar2 + 0x10) = plVar7;
    }
  }
LAB_7ff6ce70da1f:
  if ((char)param_3[5] == '\x01') {
    if (plVar10 != *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
      do {
        plVar9 = plVar7;
        if ((char)plVar10[5] != '\x01') break;
        plVar7 = (longlong *)*plVar9;
        if (plVar10 == plVar7) {
          plVar7 = (longlong *)plVar9[2];
          if ((char)plVar7[5] == '\0') {
            *(undefined1 *)(plVar7 + 5) = 1;
            *(undefined1 *)(plVar9 + 5) = 0;
            RedBlackTree_RotateLeft(param_1,(longlong)plVar9);
            plVar7 = (longlong *)plVar9[2];
          }
          if (*(char *)((longlong)plVar7 + 0x29) == '\0') {
            if ((*(char *)(*plVar7 + 0x28) != '\x01') || (*(char *)(plVar7[2] + 0x28) != '\x01')) {
              if (*(char *)(plVar7[2] + 0x28) == '\x01') {
                *(undefined1 *)(*plVar7 + 0x28) = 1;
                *(undefined1 *)(plVar7 + 5) = 0;
                StdTreeRotateLeft(param_1,plVar7);
                plVar7 = (longlong *)plVar9[2];
              }
              *(char *)(plVar7 + 5) = (char)plVar9[5];
              *(undefined1 *)(plVar9 + 5) = 1;
              *(undefined1 *)(plVar7[2] + 0x28) = 1;
              RedBlackTree_RotateLeft(param_1,(longlong)plVar9);
              break;
            }
LAB_7ff6ce70db10:
            *(undefined1 *)(plVar7 + 5) = 0;
          }
        }
        else {
          if ((char)plVar7[5] == '\0') {
            *(undefined1 *)(plVar7 + 5) = 1;
            *(undefined1 *)(plVar9 + 5) = 0;
            StdTreeRotateLeft(param_1,plVar9);
            plVar7 = (longlong *)*plVar9;
          }
          if (*(char *)((longlong)plVar7 + 0x29) == '\0') {
            if ((*(char *)(plVar7[2] + 0x28) == '\x01') && (*(char *)(*plVar7 + 0x28) == '\x01'))
            goto LAB_7ff6ce70db10;
            if (*(char *)(*plVar7 + 0x28) == '\x01') {
              *(undefined1 *)(plVar7[2] + 0x28) = 1;
              *(undefined1 *)(plVar7 + 5) = 0;
              RedBlackTree_RotateLeft(param_1,(longlong)plVar7);
              plVar7 = (longlong *)*plVar9;
            }
            *(char *)(plVar7 + 5) = (char)plVar9[5];
            *(undefined1 *)(plVar9 + 5) = 1;
            *(undefined1 *)(*plVar7 + 0x28) = 1;
            StdTreeRotateLeft(param_1,plVar9);
            break;
          }
        }
        plVar7 = (longlong *)plVar9[1];
        plVar10 = plVar9;
      } while (plVar9 != *(longlong **)(*(longlong *)(param_1 + 8) + 8));
    }
    *(undefined1 *)(plVar10 + 5) = 1;
  }
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,param_3,
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
             ,0x40);
  if (*(longlong *)(param_1 + 0x10) != 0) {
    *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
  }
  *param_2 = plVar8;
  return param_2;
}



// ===== sub_0DBC0  StdVectorDestroy  size=62 =====

void StdVectorDestroy(longlong *param_1)

{
  if (*param_1 != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*param_1,
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40);
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  return;
}



// ===== sub_0DC00  StdTreeRotateLeft  size=90 =====

void StdTreeRotateLeft(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  longlong *plVar2;
  
  lVar1 = *param_2;
  *param_2 = *(longlong *)(lVar1 + 0x10);
  if (*(char *)(*(longlong *)(lVar1 + 0x10) + 0x29) == '\0') {
    *(longlong **)(*(longlong *)(lVar1 + 0x10) + 8) = param_2;
  }
  *(longlong *)(lVar1 + 8) = param_2[1];
  if (param_2 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
    *(longlong *)(*(longlong *)(param_1 + 8) + 8) = lVar1;
    *(longlong **)(lVar1 + 0x10) = param_2;
    param_2[1] = lVar1;
    return;
  }
  plVar2 = (longlong *)param_2[1];
  if (param_2 == (longlong *)plVar2[2]) {
    plVar2[2] = lVar1;
    *(longlong **)(lVar1 + 0x10) = param_2;
    param_2[1] = lVar1;
    return;
  }
  *plVar2 = lVar1;
  *(longlong **)(lVar1 + 0x10) = param_2;
  param_2[1] = lVar1;
  return;
}



// ===== sub_0DC60  StdTreeDestroy  size=31 =====

void StdTreeDestroy(longlong param_1)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce70dc7b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 8),
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
             ,0x40);
  return;
}



// ===== sub_0DC80  StdTreeEraseRange  size=218 =====

undefined8 *
StdTreeEraseRange(longlong param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 local_res8;
  longlong *local_res18;
  
  if ((param_3 == (longlong *)**(longlong **)(param_1 + 8)) &&
     (param_4 == *(longlong **)(param_1 + 8))) {
    StdTreeClear(param_1);
    *param_2 = **(undefined8 **)(param_1 + 8);
    return param_2;
  }
  while (param_3 != param_4) {
    local_res18 = param_3;
    if (*(char *)((longlong)param_3 + 0x29) == '\0') {
      local_res18 = (longlong *)param_3[2];
      if (*(char *)((longlong)local_res18 + 0x29) == '\0') {
        cVar1 = *(char *)(*local_res18 + 0x29);
        plVar2 = (longlong *)*local_res18;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar2 + 0x29);
          local_res18 = plVar2;
          plVar2 = (longlong *)*plVar2;
        }
      }
      else {
        cVar1 = *(char *)(param_3[1] + 0x29);
        plVar3 = (longlong *)param_3[1];
        plVar2 = param_3;
        while ((local_res18 = plVar3, cVar1 == '\0' && (plVar2 == (longlong *)local_res18[2]))) {
          cVar1 = *(char *)(local_res18[1] + 0x29);
          plVar3 = (longlong *)local_res18[1];
          plVar2 = local_res18;
        }
      }
    }
    StdMapErase(param_1,&local_res8,param_3);
    param_3 = local_res18;
  }
  *param_2 = param_3;
  return param_2;
}



// ===== sub_0DD60  StdVectorReserve  size=225 =====

void StdVectorReserve(longlong *param_1,ulonglong param_2)

{
  longlong lVar1;
  longlong lVar2;
  code *pcVar3;
  undefined8 *puVar4;
  
  if (0x1fffffffffffffff < param_2) {
    std::_Xlength_error("vector<T> too long");
    pcVar3 = (code *)swi(3);
    (*pcVar3)();
    return;
  }
  if ((ulonglong)(param_1[2] - *param_1 >> 3) < param_2) {
    puVar4 = (undefined8 *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,param_2 * 8,
                        L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
                        ,0x3c,0xfffffffffffffffe);
    Vector_CopyRangeQword((undefined8 *)*param_1,(undefined8 *)param_1[1],puVar4);
    lVar1 = *param_1;
    lVar2 = param_1[1];
    if (lVar1 != 0) {
      (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                (DAT_7ff6ce7b7428,lVar1,
                 L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
                 ,0x40);
    }
    param_1[2] = (longlong)(puVar4 + param_2);
    param_1[1] = (longlong)(puVar4 + (lVar2 - lVar1 >> 3));
    *param_1 = (longlong)puVar4;
  }
  return;
}



// ===== sub_0DE50  StdTreeClear  size=135 =====

void StdTreeClear(longlong param_1)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  plVar2 = *(longlong **)(*(longlong *)(param_1 + 8) + 8);
  cVar1 = *(char *)((longlong)plVar2 + 0x29);
  while (cVar1 == '\0') {
    StdTreeDestroyRecursive(param_1,(longlong *)plVar2[2]);
    plVar3 = (longlong *)*plVar2;
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,plVar2,
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40);
    plVar2 = plVar3;
    cVar1 = *(char *)((longlong)plVar3 + 0x29);
  }
  *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
  *(undefined8 *)*(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_1 + 8);
  *(longlong *)(*(longlong *)(param_1 + 8) + 0x10) = *(longlong *)(param_1 + 8);
  *(undefined8 *)(param_1 + 0x10) = 0;
  return;
}



// ===== sub_0DEE0  StdTreeDestroyRecursive  size=101 =====

void StdTreeDestroyRecursive(undefined8 param_1,longlong *param_2)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_2 + 0x29);
  while (cVar1 == '\0') {
    StdTreeDestroyRecursive(param_1,(longlong *)param_2[2]);
    plVar2 = (longlong *)*param_2;
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_2,
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40);
    param_2 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x29);
  }
  return;
}



// ===== sub_0DF50  WcsVFormat  size=43 =====

void WcsVFormat(wchar_t *param_1,wchar_t *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  vswprintf_s(param_1,0x80,param_2,(va_list)&local_res18);
  return;
}



// ===== sub_0DF80  StdMapInsertHint  size=536 =====

undefined8 *
StdMapInsertHint(longlong param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  char cVar1;
  short sVar2;
  short sVar3;
  longlong *plVar4;
  short sVar5;
  longlong *plVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  longlong *plVar10;
  undefined8 local_18 [2];
  
  if (*(longlong *)(param_1 + 0x10) == 0) {
    StdMapInsertNode(param_1,param_2,'\x01',*(undefined8 **)(param_1 + 8),param_4);
    return param_2;
  }
  plVar4 = *(longlong **)(param_1 + 8);
  if (param_3 == (longlong *)*plVar4) {
    if ((short)param_4[3] < (short)param_3[3]) {
      StdMapInsertNode(param_1,param_2,'\x01',param_3,param_4);
      return param_2;
    }
  }
  else {
    if (param_3 == plVar4) {
      if (*(short *)((undefined8 *)plVar4[2] + 3) < (short)param_4[3]) {
        StdMapInsertNode(param_1,param_2,'\0',(undefined8 *)plVar4[2],param_4);
        return param_2;
      }
      goto LAB_7ff6ce70e174;
    }
    sVar2 = (short)param_4[3];
    sVar3 = (short)param_3[3];
    sVar5 = sVar3 - sVar2;
    plVar9 = param_3;
    if (sVar2 < sVar3) {
      if (*(char *)((longlong)param_3 + 0x29) == '\0') {
        plVar10 = (longlong *)*param_3;
        if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
          cVar1 = *(char *)(plVar10[2] + 0x29);
          plVar7 = (longlong *)plVar10[2];
          while (cVar1 == '\0') {
            cVar1 = *(char *)(plVar7[2] + 0x29);
            plVar10 = plVar7;
            plVar7 = (longlong *)plVar7[2];
          }
        }
        else {
          cVar1 = *(char *)(param_3[1] + 0x29);
          plVar7 = (longlong *)param_3[1];
          plVar10 = param_3;
          while ((plVar6 = plVar7, cVar1 == '\0' && (plVar10 == (longlong *)*plVar6))) {
            cVar1 = *(char *)(plVar6[1] + 0x29);
            plVar7 = (longlong *)plVar6[1];
            plVar10 = plVar6;
          }
          if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
            plVar10 = plVar6;
          }
        }
      }
      else {
        plVar10 = (longlong *)param_3[2];
      }
      if ((short)plVar10[3] < sVar2) {
        if (*(char *)(plVar10[2] + 0x29) != '\0') goto LAB_7ff6ce70e15e;
        goto LAB_7ff6ce70e0c0;
      }
      sVar3 = (short)param_3[3];
      sVar5 = sVar3 - sVar2;
    }
    if (SBORROW2(sVar3,sVar2) != sVar5 < 0) {
      if (*(char *)((longlong)param_3 + 0x29) == '\0') {
        plVar9 = (longlong *)param_3[2];
        if (*(char *)((longlong)plVar9 + 0x29) == '\0') {
          cVar1 = *(char *)(*plVar9 + 0x29);
          plVar10 = (longlong *)*plVar9;
          while (cVar1 == '\0') {
            cVar1 = *(char *)(*plVar10 + 0x29);
            plVar9 = plVar10;
            plVar10 = (longlong *)*plVar10;
          }
        }
        else {
          cVar1 = *(char *)(param_3[1] + 0x29);
          plVar7 = (longlong *)param_3[1];
          plVar10 = param_3;
          while ((plVar9 = plVar7, cVar1 == '\0' && (plVar10 == (longlong *)plVar9[2]))) {
            cVar1 = *(char *)(plVar9[1] + 0x29);
            plVar7 = (longlong *)plVar9[1];
            plVar10 = plVar9;
          }
        }
      }
      if ((plVar9 == plVar4) || (sVar2 < (short)plVar9[3])) {
        if (*(char *)(param_3[2] + 0x29) != '\0') {
          plVar10 = param_3;
LAB_7ff6ce70e15e:
          StdMapInsertNode(param_1,param_2,'\0',plVar10,param_4);
          return param_2;
        }
LAB_7ff6ce70e0c0:
        StdMapInsertNode(param_1,param_2,'\x01',plVar9,param_4);
        return param_2;
      }
    }
  }
LAB_7ff6ce70e174:
  puVar8 = StdMapLowerBound(param_1,local_18,param_4);
  *param_2 = *puVar8;
  return param_2;
}



// ===== sub_0E1A0  StdMapLowerBound  size=299 =====

undefined8 * StdMapLowerBound(longlong param_1,undefined8 *param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  bool bVar6;
  longlong *plVar7;
  undefined8 local_res8;
  
  plVar7 = *(longlong **)(param_1 + 8);
  bVar6 = true;
  if (*(char *)(plVar7[1] + 0x29) == '\0') {
    plVar4 = (longlong *)plVar7[1];
    do {
      plVar7 = plVar4;
      bVar6 = (short)param_3[3] < (short)plVar7[3];
      if (bVar6) {
        plVar4 = (longlong *)*plVar7;
      }
      else {
        plVar4 = (longlong *)plVar7[2];
      }
    } while (*(char *)((longlong)plVar4 + 0x29) == '\0');
  }
  plVar4 = plVar7;
  if (bVar6 != false) {
    if (plVar7 == (longlong *)**(longlong **)(param_1 + 8)) {
      bVar6 = true;
      goto LAB_7ff6ce70e208;
    }
    if (*(char *)((longlong)plVar7 + 0x29) == '\0') {
      plVar4 = (longlong *)*plVar7;
      if (*(char *)((longlong)plVar4 + 0x29) == '\0') {
        cVar1 = *(char *)(plVar4[2] + 0x29);
        plVar3 = (longlong *)plVar4[2];
        while (cVar1 == '\0') {
          cVar1 = *(char *)(plVar3[2] + 0x29);
          plVar4 = plVar3;
          plVar3 = (longlong *)plVar3[2];
        }
      }
      else {
        cVar1 = *(char *)(plVar7[1] + 0x29);
        plVar3 = (longlong *)plVar7[1];
        plVar4 = plVar7;
        while ((plVar2 = plVar3, cVar1 == '\0' && (plVar4 == (longlong *)*plVar2))) {
          cVar1 = *(char *)(plVar2[1] + 0x29);
          plVar3 = (longlong *)plVar2[1];
          plVar4 = plVar2;
        }
        if (*(char *)((longlong)plVar4 + 0x29) == '\0') {
          plVar4 = plVar2;
        }
      }
    }
    else {
      plVar4 = (longlong *)plVar7[2];
    }
  }
  if ((short)param_3[3] <= (short)plVar4[3]) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_3,
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40);
    *param_2 = plVar4;
    *(undefined1 *)(param_2 + 1) = 0;
    return param_2;
  }
LAB_7ff6ce70e208:
  puVar5 = StdMapInsertNode(param_1,&local_res8,bVar6,plVar7,param_3);
  *(undefined1 *)(param_2 + 1) = 1;
  *param_2 = *puVar5;
  return param_2;
}



// ===== sub_0E2D0  StdMapInsertNode  size=674 =====

undefined8 *
StdMapInsertNode(longlong param_1,undefined8 *param_2,char param_3,undefined8 *param_4,
                longlong *param_5)

{
  char cVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  
  if (0xffffffffffffffd < *(ulonglong *)(param_1 + 0x10)) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_5,
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40);
    std::_Xlength_error("map/set<T> too long");
    pcVar3 = (code *)swi(3);
    puVar4 = (undefined8 *)(*pcVar3)();
    return puVar4;
  }
  *(ulonglong *)(param_1 + 0x10) = *(ulonglong *)(param_1 + 0x10) + 1;
  param_5[1] = (longlong)param_4;
  if (param_4 == *(undefined8 **)(param_1 + 8)) {
    (*(undefined8 **)(param_1 + 8))[1] = param_5;
    **(undefined8 **)(param_1 + 8) = param_5;
    lVar5 = *(longlong *)(param_1 + 8);
  }
  else {
    if (param_3 != '\0') {
      *param_4 = param_5;
      if (param_4 == (undefined8 *)**(longlong **)(param_1 + 8)) {
        **(longlong **)(param_1 + 8) = (longlong)param_5;
      }
      goto LAB_7ff6ce70e36e;
    }
    param_4[2] = param_5;
    lVar5 = *(longlong *)(param_1 + 8);
    if (param_4 != *(undefined8 **)(lVar5 + 0x10)) goto LAB_7ff6ce70e36e;
  }
  *(longlong **)(lVar5 + 0x10) = param_5;
LAB_7ff6ce70e36e:
  cVar1 = *(char *)(param_5[1] + 0x28);
  plVar7 = param_5;
  do {
    if (cVar1 != '\0') {
      lVar5 = *(longlong *)(param_1 + 8);
      *param_2 = param_5;
      *(undefined1 *)(*(longlong *)(lVar5 + 8) + 0x28) = 1;
      return param_2;
    }
    plVar6 = (longlong *)plVar7[1];
    plVar8 = (longlong *)plVar6[1];
    if (plVar6 == (longlong *)*plVar8) {
      lVar5 = plVar8[2];
      if (*(char *)(lVar5 + 0x28) == '\0') goto LAB_7ff6ce70e472;
      if (plVar7 == (longlong *)plVar6[2]) {
        plVar7 = (longlong *)plVar6[2];
        plVar6[2] = *plVar7;
        if (*(char *)(*plVar7 + 0x29) == '\0') {
          *(longlong **)(*plVar7 + 8) = plVar6;
        }
        plVar7[1] = plVar6[1];
        if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar7;
        }
        else {
          plVar8 = (longlong *)plVar6[1];
          if (plVar6 == (longlong *)*plVar8) {
            *plVar8 = (longlong)plVar7;
          }
          else {
            plVar8[2] = (longlong)plVar7;
          }
        }
        *plVar7 = (longlong)plVar6;
        plVar6[1] = (longlong)plVar7;
        plVar7 = plVar6;
      }
      *(undefined1 *)(plVar7[1] + 0x28) = 1;
      *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x28) = 0;
      plVar6 = *(longlong **)(plVar7[1] + 8);
      plVar8 = (longlong *)*plVar6;
      *plVar6 = plVar8[2];
      if (*(char *)(plVar8[2] + 0x29) == '\0') {
        *(longlong **)(plVar8[2] + 8) = plVar6;
      }
      plVar8[1] = plVar6[1];
      if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
        *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        plVar8[2] = (longlong)plVar6;
      }
      else {
        plVar2 = (longlong *)plVar6[1];
        if (plVar6 == (longlong *)plVar2[2]) {
          plVar2[2] = (longlong)plVar8;
          plVar8[2] = (longlong)plVar6;
        }
        else {
          *plVar2 = (longlong)plVar8;
          plVar8[2] = (longlong)plVar6;
        }
      }
LAB_7ff6ce70e548:
      plVar6[1] = (longlong)plVar8;
    }
    else {
      lVar5 = *plVar8;
      if (*(char *)(lVar5 + 0x28) != '\0') {
        if (plVar7 == (longlong *)*plVar6) {
          lVar5 = *plVar6;
          *plVar6 = *(longlong *)(lVar5 + 0x10);
          if (*(char *)(*(longlong *)(lVar5 + 0x10) + 0x29) == '\0') {
            *(longlong **)(*(longlong *)(lVar5 + 0x10) + 8) = plVar6;
          }
          *(longlong *)(lVar5 + 8) = plVar6[1];
          if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
            *(longlong *)(*(longlong *)(param_1 + 8) + 8) = lVar5;
          }
          else {
            plVar7 = (longlong *)plVar6[1];
            if (plVar6 == (longlong *)plVar7[2]) {
              plVar7[2] = lVar5;
            }
            else {
              *plVar7 = lVar5;
            }
          }
          *(longlong **)(lVar5 + 0x10) = plVar6;
          plVar6[1] = lVar5;
          plVar7 = plVar6;
        }
        *(undefined1 *)(plVar7[1] + 0x28) = 1;
        *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x28) = 0;
        plVar6 = *(longlong **)(plVar7[1] + 8);
        plVar8 = (longlong *)plVar6[2];
        plVar6[2] = *plVar8;
        if (*(char *)(*plVar8 + 0x29) == '\0') {
          *(longlong **)(*plVar8 + 8) = plVar6;
        }
        plVar8[1] = plVar6[1];
        if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        }
        else {
          puVar4 = (undefined8 *)plVar6[1];
          if (plVar6 == (longlong *)*puVar4) {
            *puVar4 = plVar8;
          }
          else {
            puVar4[2] = plVar8;
          }
        }
        *plVar8 = (longlong)plVar6;
        goto LAB_7ff6ce70e548;
      }
LAB_7ff6ce70e472:
      *(undefined1 *)(plVar6 + 5) = 1;
      *(undefined1 *)(lVar5 + 0x28) = 1;
      *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x28) = 0;
      plVar7 = *(longlong **)(plVar7[1] + 8);
    }
    cVar1 = *(char *)(plVar7[1] + 0x28);
  } while( true );
}



// ===== sub_0E580  StdMapNodeAlloc  size=127 =====

undefined8 * StdMapNodeAlloc(longlong param_1,undefined2 *param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x30,
                      L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
                      ,0x3c,0xfffffffffffffffe);
  *puVar2 = *(undefined8 *)(param_1 + 8);
  puVar2[1] = *(undefined8 *)(param_1 + 8);
  puVar2[2] = *(undefined8 *)(param_1 + 8);
  *(undefined2 *)(puVar2 + 5) = 0;
  uVar1 = *(undefined8 *)(param_2 + 4);
  if (puVar2 + 3 != (undefined8 *)0x0) {
    *(undefined2 *)(puVar2 + 3) = *param_2;
    puVar2[4] = uVar1;
  }
  return puVar2;
}



// ===== sub_0E600  DrTable_Constructor  size=14 =====

undefined8 * DrTable_Constructor(undefined8 *param_1)

{
  *param_1 = DrTable::vftable;
  return param_1;
}



// ===== sub_0E610  Stub_ReturnZero  size=3 =====

undefined8 Stub_ReturnZero(void)

{
  return 0;
}



// ===== sub_0E620  TableIterator_Release  size=30 =====

void TableIterator_Release(longlong *param_1)

{
  if (*param_1 != 0) {
    (**(code **)(*(longlong *)param_1[1] + 0x90))();
  }
  return;
}



// ===== sub_0E640  DataLogger_LogV  size=170 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void DataLogger_LogV(int param_1,ushort *param_2,int param_3,wchar_t *param_4,va_list param_5)

{
  undefined1 auStack_868 [32];
  wchar_t *local_848;
  wchar_t local_838 [1032];
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_868;
  memset(local_838,0,0x802);
  vswprintf_s(local_838,0x401,param_4,param_5);
  local_848 = local_838;
  LogWrite(param_1,param_2,param_3,(ushort *)L"[datareader], %s");
  return;
}



// ===== sub_17120  AchievementSessionHandler_OnIncrementRegisterList  size=1269 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementSessionHandler_OnIncrementRegisterList(longlong param_1)

{
  short sVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined1 auStack_168 [32];
  undefined8 local_148;
  undefined8 local_140;
  int local_138;
  undefined4 local_130;
  longlong local_128;
  undefined8 local_120;
  undefined4 local_118 [2];
  undefined ***local_110;
  short *local_108;
  longlong local_100;
  undefined8 local_f8;
  undefined **local_f0;
  undefined2 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined **local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined8 auStack_b8 [3];
  int aiStack_a0 [10];
  int aiStack_78 [18];
  int local_30;
  ulonglong local_28;
  
  local_120 = 0xfffffffffffffffe;
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_168;
  local_108 = (short *)0x0;
  local_110 = (undefined ***)0x0;
  local_100 = 0;
  local_f8 = 0;
  local_f0 = FragmentPacketSplitter::vftable;
  local_e0 = 0;
  local_d8 = 0;
  local_c8 = 0;
  local_c0 = 0;
  local_d0 = RepeatPacketComposer::vftable;
  aiStack_a0[3] = -1;
  local_30 = -1;
  local_118[0] = 0;
  local_e8 = 7;
  PacketUtil_ctor((longlong)&local_d0,"hiqqqihcChq;Chhq;Chhiq;",2);
  local_110 = &local_f0;
  Packet_AppendAndCompose((longlong *)&local_110,(longlong *)&local_d0);
  local_138 = (int)*(short *)(param_1 + 0xcc);
  local_130 = 0;
  local_140 = CONCAT44(local_140._4_4_,*(undefined4 *)(param_1 + 200));
  local_148 = *(undefined8 *)(param_1 + 0x58);
  RepeatPacketComposer_Compose
            ((longlong)local_118,6,*(undefined8 *)(param_1 + 0x38),*(undefined8 *)(param_1 + 0x40));
  if ((local_108 == (short *)0x0) || ((ushort)(4000U - *local_108) < 2)) {
    Packet_AppendAndCompose((longlong *)&local_110,(longlong *)&local_d0);
  }
  PacketUtil_BeginRepeat((longlong)&local_d0,(longlong)&local_110);
  lVar2 = *(longlong *)(param_1 + 0x70);
  if (*(longlong *)(param_1 + 0x68) != lVar2) {
    for (lVar5 = *(longlong *)(param_1 + 0x68); lVar5 != lVar2; lVar5 = lVar5 + 0x18) {
      if (*(char *)(lVar5 + 0x15) != '\0') {
        if ((local_108 == (short *)0x0) || ((ushort)(4000U - *local_108) < 10)) {
          Packet_AppendAndCompose((longlong *)&local_110,(longlong *)&local_d0);
        }
        RepeatPacketComposer_Compose
                  ((longlong)local_118,2,(ulonglong)(uint)(int)*(short *)(lVar5 + 0x10),
                   *(undefined8 *)(lVar5 + 8));
        if (local_30 < 0) {
          local_c0 = CONCAT44(aiStack_a0[aiStack_a0[3]] + 1,(undefined4)local_c0);
        }
        else {
          aiStack_78[(longlong)local_30 * 8] = aiStack_a0[aiStack_a0[3]] + 1;
        }
        *(short *)auStack_b8[aiStack_a0[3]] = *(short *)auStack_b8[aiStack_a0[3]] + 1;
      }
    }
  }
  PacketUtil_EndRepeat((longlong *)&local_d0);
  if ((local_108 == (short *)0x0) || ((ushort)(4000U - *local_108) < 2)) {
    Packet_AppendAndCompose((longlong *)&local_110,(longlong *)&local_d0);
  }
  PacketUtil_BeginRepeat((longlong)&local_d0,(longlong)&local_110);
  lVar2 = *(longlong *)(param_1 + 0x90);
  if (*(longlong *)(param_1 + 0x88) != lVar2) {
    for (lVar5 = *(longlong *)(param_1 + 0x88); lVar5 != lVar2; lVar5 = lVar5 + 0x18) {
      if ((local_108 == (short *)0x0) || ((ushort)(4000U - *local_108) < 0xc)) {
        Packet_AppendAndCompose((longlong *)&local_110,(longlong *)&local_d0);
      }
      local_148 = *(undefined8 *)(lVar5 + 8);
      RepeatPacketComposer_Compose
                ((longlong)local_118,3,(ulonglong)(uint)(int)*(short *)(lVar5 + 0x10),
                 (ulonglong)(uint)(int)*(short *)(lVar5 + 0x12));
      if (local_30 < 0) {
        local_c0 = CONCAT44(aiStack_a0[aiStack_a0[3]] + 1,(undefined4)local_c0);
      }
      else {
        aiStack_78[(longlong)local_30 * 8] = aiStack_a0[aiStack_a0[3]] + 1;
      }
      *(short *)auStack_b8[aiStack_a0[3]] = *(short *)auStack_b8[aiStack_a0[3]] + 1;
    }
  }
  PacketUtil_EndRepeat((longlong *)&local_d0);
  if ((local_108 == (short *)0x0) || ((ushort)(4000U - *local_108) < 2)) {
    Packet_AppendAndCompose((longlong *)&local_110,(longlong *)&local_d0);
  }
  PacketUtil_BeginRepeat((longlong)&local_d0,(longlong)&local_110);
  lVar2 = *(longlong *)(param_1 + 0xb0);
  if (*(longlong *)(param_1 + 0xa8) != lVar2) {
    for (lVar5 = *(longlong *)(param_1 + 0xa8); lVar5 != lVar2; lVar5 = lVar5 + 0x20) {
      if ((local_108 == (short *)0x0) || ((ushort)(4000U - *local_108) < 0x10)) {
        Packet_AppendAndCompose((longlong *)&local_110,(longlong *)&local_d0);
      }
      local_140 = *(undefined8 *)(lVar5 + 8);
      local_148 = CONCAT44(local_148._4_4_,*(undefined4 *)(lVar5 + 0x14));
      RepeatPacketComposer_Compose
                ((longlong)local_118,4,(ulonglong)(uint)(int)*(short *)(lVar5 + 0x10),
                 (ulonglong)(uint)(int)*(short *)(lVar5 + 0x12));
      if (local_30 < 0) {
        local_c0 = CONCAT44(aiStack_a0[aiStack_a0[3]] + 1,(undefined4)local_c0);
      }
      else {
        aiStack_78[(longlong)local_30 * 8] = aiStack_a0[aiStack_a0[3]] + 1;
      }
      *(short *)auStack_b8[aiStack_a0[3]] = *(short *)auStack_b8[aiStack_a0[3]] + 1;
      *(undefined8 *)(lVar5 + 8) = 0;
      *(undefined4 *)(lVar5 + 0x14) = 0;
    }
  }
  PacketUtil_EndRepeat((longlong *)&local_d0);
  if (local_110 != (undefined ***)0x0) {
    (*(code *)(*local_110)[1])(local_110,local_108);
  }
  sVar1 = *(short *)(param_1 + 0xcc);
  plVar3 = (longlong *)
           AchievementGameChannel_FindByCluster
                     (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758),sVar1);
  if (plVar3 == (longlong *)0x0) {
    local_148 = CONCAT44(local_148._4_4_,(int)sVar1);
    LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x1f6,
             (ushort *)L"[achievement-game], channel get failed, cluster-id:%d");
  }
  else {
    plVar4 = (longlong *)(**(code **)(*plVar3 + 0x30))(plVar3);
    if (plVar4 != (longlong *)0x0) {
      Packet_EncryptChain(local_100,(longlong *)plVar4[0x21],(longlong *)plVar4[0x24]);
      local_128 = local_100;
      EnterCriticalSection((LPCRITICAL_SECTION)(plVar4 + 3));
      Session_Enqueue((longlong)plVar4,&local_128);
      LeaveCriticalSection((LPCRITICAL_SECTION)(plVar4 + 3));
      RefCnt_Release(plVar4,
                     L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\Channel.h"
                     ,0x34);
    }
    RefCnt_Release(plVar3,L"AchievementSessionHandler.cpp",0x1fb);
  }
  Packet_Release((longlong *)&local_110);
  return;
}



// ===== sub_17620  Pc_FilterClientVisibleRegisters  size=113 =====

void Pc_FilterClientVisibleRegisters(longlong *param_1)

{
  longlong lVar1;
  int iVar2;
  longlong lVar3;
  
  lVar3 = *param_1;
  if (lVar3 != param_1[1]) {
    iVar2 = 0;
    if (param_1[1] - lVar3 >> 3 != 0) {
      lVar1 = 0;
      do {
        if (*(char *)(*(longlong *)(lVar1 + lVar3) + 0x15) == '\0') {
          *(undefined8 *)(lVar1 + lVar3) =
               *(undefined8 *)(lVar3 + -8 + (param_1[1] - lVar3 >> 3) * 8);
          lVar3 = *param_1;
          if (lVar3 != param_1[1]) {
            param_1[1] = param_1[1] + -8;
          }
        }
        else {
          iVar2 = iVar2 + 1;
          lVar1 = lVar1 + 8;
        }
      } while ((ulonglong)(longlong)iVar2 < (ulonglong)(param_1[1] - *param_1 >> 3));
    }
  }
  return;
}



// ===== sub_176A0  AchievementSessionHandler_OnCompleteList  size=1657 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementSessionHandler_OnCompleteList
               (longlong param_1,longlong *param_2,longlong *param_3,longlong *param_4,
               longlong *param_5,longlong *param_6)

{
  short sVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  undefined1 auStack_198 [32];
  undefined8 local_178;
  undefined8 local_170;
  int local_168;
  undefined4 local_160;
  longlong local_158;
  undefined8 local_150;
  undefined4 local_148 [2];
  undefined ***local_140;
  short *local_138;
  longlong local_130;
  undefined8 local_128;
  undefined **local_120;
  undefined2 local_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined **local_100;
  undefined8 local_f8;
  undefined8 local_f0;
  undefined8 auStack_e8 [3];
  int aiStack_d0 [10];
  int aiStack_a8 [18];
  int local_60;
  ulonglong local_58;
  
  local_150 = 0xfffffffffffffffe;
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_198;
  local_158 = param_1;
  Pc_FilterClientVisibleRegisters(param_2);
  Pc_FilterClientVisibleRegisters(param_3);
  if ((((*param_2 != param_2[1]) || (*param_3 != param_3[1])) || (*param_4 != param_4[1])) ||
     ((*param_5 != param_5[1] || (*param_6 != param_6[1])))) {
    local_138 = (short *)0x0;
    local_140 = (undefined ***)0x0;
    local_130 = 0;
    local_128 = 0;
    local_120 = FragmentPacketSplitter::vftable;
    local_110 = 0;
    local_108 = 0;
    local_f8 = 0;
    local_f0 = 0;
    local_100 = RepeatPacketComposer::vftable;
    aiStack_d0[3] = -1;
    local_60 = -1;
    local_148[0] = 0;
    local_118 = 7;
    PacketUtil_ctor((longlong)&local_100,"hiqqqihcChq;Chhq;Chhiq;",2);
    local_140 = &local_120;
    Packet_AppendAndCompose((longlong *)&local_140,(longlong *)&local_100);
    local_168 = (int)*(short *)(param_1 + 0xcc);
    local_160 = 1;
    local_170 = CONCAT44(local_170._4_4_,*(undefined4 *)(param_1 + 200));
    local_178 = *(undefined8 *)(param_1 + 0x58);
    RepeatPacketComposer_Compose
              ((longlong)local_148,6,*(undefined8 *)(param_1 + 0x38),*(undefined8 *)(param_1 + 0x40)
              );
    if ((local_138 == (short *)0x0) || ((ushort)(4000U - *local_138) < 2)) {
      Packet_AppendAndCompose((longlong *)&local_140,(longlong *)&local_100);
    }
    PacketUtil_BeginRepeat((longlong)&local_100,(longlong)&local_140);
    plVar4 = (longlong *)param_2[1];
    for (plVar3 = (longlong *)*param_2; plVar3 != plVar4; plVar3 = plVar3 + 1) {
      lVar2 = *plVar3;
      if ((local_138 == (short *)0x0) || ((ushort)(4000U - *local_138) < 10)) {
        Packet_AppendAndCompose((longlong *)&local_140,(longlong *)&local_100);
      }
      RepeatPacketComposer_Compose
                ((longlong)local_148,2,(ulonglong)(uint)(int)*(short *)(lVar2 + 0x10),
                 *(undefined8 *)(lVar2 + 8));
      if (local_60 < 0) {
        local_f0 = CONCAT44(aiStack_d0[aiStack_d0[3]] + 1,(undefined4)local_f0);
      }
      else {
        aiStack_a8[(longlong)local_60 * 8] = aiStack_d0[aiStack_d0[3]] + 1;
      }
      *(short *)auStack_e8[aiStack_d0[3]] = *(short *)auStack_e8[aiStack_d0[3]] + 1;
    }
    plVar4 = (longlong *)param_3[1];
    for (plVar3 = (longlong *)*param_3; plVar3 != plVar4; plVar3 = plVar3 + 1) {
      lVar2 = *plVar3;
      if ((local_138 == (short *)0x0) || ((ushort)(4000U - *local_138) < 10)) {
        Packet_AppendAndCompose((longlong *)&local_140,(longlong *)&local_100);
      }
      RepeatPacketComposer_Compose
                ((longlong)local_148,2,(ulonglong)(uint)(int)*(short *)(lVar2 + 0x10),
                 *(undefined8 *)(lVar2 + 8));
      if (local_60 < 0) {
        local_f0 = CONCAT44(aiStack_d0[aiStack_d0[3]] + 1,(undefined4)local_f0);
      }
      else {
        aiStack_a8[(longlong)local_60 * 8] = aiStack_d0[aiStack_d0[3]] + 1;
      }
      *(short *)auStack_e8[aiStack_d0[3]] = *(short *)auStack_e8[aiStack_d0[3]] + 1;
    }
    PacketUtil_EndRepeat((longlong *)&local_100);
    if ((local_138 == (short *)0x0) || ((ushort)(4000U - *local_138) < 2)) {
      Packet_AppendAndCompose((longlong *)&local_140,(longlong *)&local_100);
    }
    PacketUtil_BeginRepeat((longlong)&local_100,(longlong)&local_140);
    plVar4 = (longlong *)param_4[1];
    for (plVar3 = (longlong *)*param_4; plVar3 != plVar4; plVar3 = plVar3 + 1) {
      lVar2 = *plVar3;
      if ((local_138 == (short *)0x0) || ((ushort)(4000U - *local_138) < 0xc)) {
        Packet_AppendAndCompose((longlong *)&local_140,(longlong *)&local_100);
      }
      local_178 = *(undefined8 *)(lVar2 + 8);
      RepeatPacketComposer_Compose
                ((longlong)local_148,3,(ulonglong)(uint)(int)*(short *)(lVar2 + 0x10),
                 (ulonglong)(uint)(int)*(short *)(lVar2 + 0x12));
      if (local_60 < 0) {
        local_f0 = CONCAT44(aiStack_d0[aiStack_d0[3]] + 1,(undefined4)local_f0);
      }
      else {
        aiStack_a8[(longlong)local_60 * 8] = aiStack_d0[aiStack_d0[3]] + 1;
      }
      *(short *)auStack_e8[aiStack_d0[3]] = *(short *)auStack_e8[aiStack_d0[3]] + 1;
    }
    plVar4 = (longlong *)param_5[1];
    for (plVar3 = (longlong *)*param_5; plVar3 != plVar4; plVar3 = plVar3 + 1) {
      lVar2 = *plVar3;
      if ((local_138 == (short *)0x0) || ((ushort)(4000U - *local_138) < 0xc)) {
        Packet_AppendAndCompose((longlong *)&local_140,(longlong *)&local_100);
      }
      local_178 = *(undefined8 *)(lVar2 + 8);
      RepeatPacketComposer_Compose
                ((longlong)local_148,3,(ulonglong)(uint)(int)*(short *)(lVar2 + 0x10),
                 (ulonglong)(uint)(int)*(short *)(lVar2 + 0x12));
      if (local_60 < 0) {
        local_f0 = CONCAT44(aiStack_d0[aiStack_d0[3]] + 1,(undefined4)local_f0);
      }
      else {
        aiStack_a8[(longlong)local_60 * 8] = aiStack_d0[aiStack_d0[3]] + 1;
      }
      *(short *)auStack_e8[aiStack_d0[3]] = *(short *)auStack_e8[aiStack_d0[3]] + 1;
    }
    PacketUtil_EndRepeat((longlong *)&local_100);
    if ((local_138 == (short *)0x0) || ((ushort)(4000U - *local_138) < 2)) {
      Packet_AppendAndCompose((longlong *)&local_140,(longlong *)&local_100);
    }
    PacketUtil_BeginRepeat((longlong)&local_100,(longlong)&local_140);
    plVar4 = (longlong *)param_6[1];
    for (plVar3 = (longlong *)*param_6; plVar3 != plVar4; plVar3 = plVar3 + 1) {
      lVar2 = *plVar3;
      if ((local_138 == (short *)0x0) || ((ushort)(4000U - *local_138) < 0x10)) {
        Packet_AppendAndCompose((longlong *)&local_140,(longlong *)&local_100);
      }
      local_170 = *(undefined8 *)(lVar2 + 8);
      local_178 = CONCAT44(local_178._4_4_,*(undefined4 *)(lVar2 + 0x14));
      RepeatPacketComposer_Compose
                ((longlong)local_148,4,(ulonglong)(uint)(int)*(short *)(lVar2 + 0x10),
                 (ulonglong)(uint)(int)*(short *)(lVar2 + 0x12));
      if (local_60 < 0) {
        local_f0 = CONCAT44(aiStack_d0[aiStack_d0[3]] + 1,(undefined4)local_f0);
      }
      else {
        aiStack_a8[(longlong)local_60 * 8] = aiStack_d0[aiStack_d0[3]] + 1;
      }
      *(short *)auStack_e8[aiStack_d0[3]] = *(short *)auStack_e8[aiStack_d0[3]] + 1;
      *(undefined8 *)(lVar2 + 8) = 0;
      *(undefined4 *)(lVar2 + 0x14) = 0;
    }
    PacketUtil_EndRepeat((longlong *)&local_100);
    if (local_140 != (undefined ***)0x0) {
      (*(code *)(*local_140)[1])(local_140,local_138);
    }
    sVar1 = *(short *)(local_158 + 0xcc);
    plVar3 = (longlong *)
             AchievementGameChannel_FindByCluster
                       (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758),sVar1);
    if (plVar3 == (longlong *)0x0) {
      local_178 = CONCAT44(local_178._4_4_,(int)sVar1);
      LogWrite(0,(ushort *)L"AchievementSessionHandler.cpp",0x1f6,
               (ushort *)L"[achievement-game], channel get failed, cluster-id:%d");
    }
    else {
      plVar4 = (longlong *)(**(code **)(*plVar3 + 0x30))(plVar3);
      if (plVar4 != (longlong *)0x0) {
        Packet_EncryptChain(local_130,(longlong *)plVar4[0x21],(longlong *)plVar4[0x24]);
        local_158 = local_130;
        EnterCriticalSection((LPCRITICAL_SECTION)(plVar4 + 3));
        Session_Enqueue((longlong)plVar4,&local_158);
        LeaveCriticalSection((LPCRITICAL_SECTION)(plVar4 + 3));
        RefCnt_Release(plVar4,
                       L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\Channel.h"
                       ,0x34);
      }
      RefCnt_Release(plVar3,L"AchievementSessionHandler.cpp",0x1fb);
    }
    Packet_Release((longlong *)&local_140);
  }
  return;
}



// ===== sub_17D20  Pc_DeleteAchievement  size=464 =====

void Pc_DeleteAchievement(longlong param_1,ushort param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  ushort *puVar2;
  undefined8 uVar3;
  longlong *plVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  ulonglong uVar8;
  int iVar9;
  ulonglong uVar10;
  wchar_t *pwVar11;
  longlong lVar12;
  
  iVar9 = 0;
  pwVar11 = (wchar_t *)(*(longlong *)(param_1 + 0x90) - *(longlong *)(param_1 + 0x88));
  uVar10 = 0;
  lVar6 = (longlong)pwVar11 / 6 + ((longlong)pwVar11 >> 0x3f);
  uVar8 = (lVar6 >> 2) - (lVar6 >> 0x3f);
  if (uVar8 != 0) {
    puVar2 = (ushort *)(*(longlong *)(param_1 + 0x88) + 0x10);
    do {
      if (*puVar2 == param_2) break;
      uVar10 = uVar10 + 1;
      puVar2 = puVar2 + 0xc;
    } while (uVar10 < uVar8);
    if (uVar10 != uVar8) {
      uVar3 = AchievementDB_DeleteCompleted
                        (*(undefined8 *)(param_1 + 0x40),(ulonglong)param_2,pwVar11,param_4);
      if ((char)uVar3 != '\0') {
        lVar6 = *(longlong *)(param_1 + 0x88);
        *(undefined8 *)(lVar6 + uVar10 * 0x18) = *(undefined8 *)(lVar6 + -0x18 + uVar8 * 0x18);
        *(undefined8 *)(lVar6 + 8 + uVar10 * 0x18) = *(undefined8 *)(lVar6 + -0x10 + uVar8 * 0x18);
        *(undefined8 *)(lVar6 + 0x10 + uVar10 * 0x18) = *(undefined8 *)(lVar6 + -8 + uVar8 * 0x18);
        if (*(longlong *)(param_1 + 0x88) != *(longlong *)(param_1 + 0x90)) {
          *(longlong *)(param_1 + 0x90) = *(longlong *)(param_1 + 0x90) + -0x18;
        }
        lVar6 = *(longlong *)(param_1 + 0xb0) - *(longlong *)(param_1 + 0xa8) >> 5;
        if (lVar6 != 0) {
          lVar7 = 0;
          lVar12 = lVar6;
          do {
            lVar1 = *(longlong *)(param_1 + 0xa8);
            if (*(ushort *)(lVar7 + 0x10 + lVar1) == param_2) {
              lVar5 = lVar6 * 0x20;
              *(undefined8 *)(lVar7 + lVar1) = *(undefined8 *)(lVar5 + -0x20 + lVar1);
              *(undefined8 *)(lVar7 + 8 + lVar1) = *(undefined8 *)(lVar5 + -0x18 + lVar1);
              *(undefined8 *)(lVar7 + 0x10 + lVar1) = *(undefined8 *)(lVar5 + -0x10 + lVar1);
              *(undefined8 *)(lVar7 + 0x18 + lVar1) = *(undefined8 *)(lVar5 + -8 + lVar1);
              if (*(longlong *)(param_1 + 0xa8) != *(longlong *)(param_1 + 0xb0)) {
                *(longlong *)(param_1 + 0xb0) = *(longlong *)(param_1 + 0xb0) + -0x20;
              }
            }
            lVar7 = lVar7 + 0x20;
            lVar12 = lVar12 + -1;
          } while (lVar12 != 0);
        }
        *(undefined4 *)(param_1 + 200) = 0;
        if (*(longlong *)(param_1 + 0x88) != *(longlong *)(param_1 + 0x90)) {
          for (plVar4 = *(longlong **)(param_1 + 0x88); plVar4 != *(longlong **)(param_1 + 0x90);
              plVar4 = plVar4 + 3) {
            iVar9 = iVar9 + *(short *)(*plVar4 + 0xae);
            *(int *)(param_1 + 200) = iVar9;
          }
        }
      }
      AchievementSessionHandler_OnIncrementRegisterList(param_1);
    }
  }
  return;
}



// ===== sub_17EF0  Pc_DeleteAll  size=316 =====

/* WARNING: Removing unreachable block (ram,0x7ff6ce717f76) */
/* WARNING: Removing unreachable block (ram,0x7ff6ce717f80) */
/* WARNING: Removing unreachable block (ram,0x7ff6ce717f25) */
/* WARNING: Removing unreachable block (ram,0x7ff6ce717f30) */
/* WARNING: Removing unreachable block (ram,0x7ff6ce717fe6) */
/* WARNING: Removing unreachable block (ram,0x7ff6ce717ff0) */

void Pc_DeleteAll(longlong param_1,wchar_t *param_2,wchar_t *param_3,undefined8 param_4)

{
  wchar_t *pwVar1;
  undefined8 uVar2;
  
  uVar2 = AchievementDB_DeleteCompletedAll(*(undefined8 *)(param_1 + 0x40),param_2,param_3,param_4);
  if ((char)uVar2 != '\0') {
    pwVar1 = *(wchar_t **)(param_1 + 0x90);
    if (*(wchar_t **)(param_1 + 0x88) != pwVar1) {
      *(wchar_t **)(param_1 + 0x90) = *(wchar_t **)(param_1 + 0x88);
      param_2 = pwVar1;
    }
    param_3 = *(wchar_t **)(param_1 + 0xb0);
    if (*(wchar_t **)(param_1 + 0xa8) != param_3) {
      *(wchar_t **)(param_1 + 0xb0) = *(wchar_t **)(param_1 + 0xa8);
      param_2 = param_3;
    }
    *(undefined1 *)(param_1 + 0xcf) = 0;
    *(undefined4 *)(param_1 + 200) = 0;
  }
  uVar2 = AchievementDB_DeleteRegistersAll(*(undefined8 *)(param_1 + 0x40),param_2,param_3,param_4);
  if ((char)uVar2 != '\0') {
    if (*(longlong *)(param_1 + 0x68) != *(longlong *)(param_1 + 0x70)) {
      *(longlong *)(param_1 + 0x70) = *(longlong *)(param_1 + 0x68);
    }
    *(undefined1 *)(param_1 + 0xce) = 0;
  }
  AchievementSessionHandler_OnIncrementRegisterList(param_1);
  return;
}



// ===== sub_18030  Pc_CopyName  size=46 =====

void Pc_CopyName(wchar_t *param_1,size_t param_2,wchar_t *param_3,undefined8 param_4)

{
  undefined8 local_res20;
  
  local_res20 = param_4;
  _vsnwprintf_s(param_1,0x21,param_2,param_3,(va_list)&local_res20);
  return;
}



// ===== sub_18060  Pc_SetSizes  size=256 =====

void Pc_SetSizes(longlong param_1,char param_2,char param_3,char param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar2 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e40);
  plVar1 = plVar2 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f44);
  if (plVar2 != plVar1) {
    do {
      Pc_SetRegister(param_1,*plVar2,(longlong)param_2);
      plVar2 = plVar2 + 1;
    } while (plVar2 != plVar1);
  }
  plVar2 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e48);
  plVar1 = plVar2 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f48);
  if (plVar2 != plVar1) {
    do {
      Pc_SetRegister(param_1,*plVar2,(longlong)param_3);
      plVar2 = plVar2 + 1;
    } while (plVar2 != plVar1);
  }
  plVar2 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e50);
  plVar1 = plVar2 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f4c);
  if (plVar2 != plVar1) {
    do {
      Pc_SetRegister(param_1,*plVar2,(longlong)param_4);
      plVar2 = plVar2 + 1;
    } while (plVar2 != plVar1);
  }
  return;
}



// ===== sub_18160  Pc_SetLevelMastery  size=194 =====

void Pc_SetLevelMastery(longlong param_1,short param_2,short param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar2 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e58);
  plVar1 = plVar2 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f50);
  if (plVar2 != plVar1) {
    do {
      Pc_SetRegister(param_1,*plVar2,(longlong)param_2);
      plVar2 = plVar2 + 1;
    } while (plVar2 != plVar1);
  }
  plVar2 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1e60);
  plVar1 = plVar2 + *(int *)(DAT_7ff6ce7b77c8 + 0x1f54);
  if (plVar2 != plVar1) {
    do {
      Pc_SetRegister(param_1,*plVar2,(longlong)param_3);
      plVar2 = plVar2 + 1;
    } while (plVar2 != plVar1);
  }
  return;
}



// ===== sub_18230  Pc_SetDuelGrades  size=164 =====

void Pc_SetDuelGrades(longlong param_1,char param_2,char param_3)

{
  longlong *plVar1;
  char cVar2;
  longlong *plVar3;
  longlong lVar4;
  
  plVar3 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x1d60);
  plVar1 = plVar3 + *(int *)(DAT_7ff6ce7b77c8 + 0x1ed4);
  do {
    if (plVar3 == plVar1) {
      return;
    }
    cVar2 = *(char *)(*plVar3 + 0x68);
    if (cVar2 == '\0') {
      cVar2 = param_3;
      if (param_3 < param_2) {
        cVar2 = param_2;
      }
      lVar4 = (longlong)cVar2;
LAB_7ff6ce7182a8:
      Pc_SetRegister(param_1,*plVar3,lVar4);
    }
    else {
      if (cVar2 == '\x01') {
        lVar4 = (longlong)param_2;
        goto LAB_7ff6ce7182a8;
      }
      if (cVar2 == '\x02') {
        lVar4 = (longlong)param_3;
        goto LAB_7ff6ce7182a8;
      }
    }
    plVar3 = plVar3 + 1;
  } while( true );
}



// ===== sub_182E0  AchievementCompleteTakeRewardEvent_Process  size=247 =====

void AchievementCompleteTakeRewardEvent_Process
               (longlong param_1,undefined8 param_2,longlong param_3)

{
  uint5 uVar1;
  longlong lVar2;
  undefined8 uVar3;
  ulonglong local_res18;
  
  if (param_3 == 0) {
    return;
  }
  uVar1 = *(uint5 *)(param_1 + 0x70);
  local_res18 = (ulonglong)uVar1;
  lVar2 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))
                    (*(longlong **)(DAT_7ff6ce7b77c8 + 0x80),local_res18);
  if (lVar2 == 0) {
    local_res18 = (ulonglong)(uVar1 & 0xffffffff);
    lVar2 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x80) + 0x70))
                      (*(longlong **)(DAT_7ff6ce7b77c8 + 0x80),local_res18);
    if (lVar2 == 0) goto LAB_7ff6ce7183b5;
  }
  uVar3 = Pc_RecordTakeStepReward
                    (param_3,lVar2,*(short *)(param_1 + 0x72),*(longlong *)(param_1 + 0x68),
                     (char)*(undefined2 *)(param_1 + 0x74),*(undefined4 *)(param_1 + 0x78));
  if ((short)uVar3 == 0) {
    return;
  }
LAB_7ff6ce7183b5:
  Pc_SendCompleteTakeRewardFail(param_3);
  return;
}


