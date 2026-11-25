// #### module: AchievementDaemon.cpp   (14 functions) ####

// ===== sub_01810  AchievementDaemon_Main  size=355 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
AchievementDaemon_Main(int param_1,undefined8 *param_2,undefined8 param_3,wchar_t *param_4)

{
  undefined1 auStack_7d8 [32];
  undefined8 local_7b8;
  undefined **local_7a8 [5];
  HANDLE local_780;
  undefined8 local_80;
  undefined8 *local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined **local_58;
  undefined8 local_50;
  undefined **local_48;
  undefined8 local_40;
  ulonglong local_18;
  
  local_7b8 = 0xfffffffffffffffe;
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_7d8;
  Daemon_Ctor(local_7a8);
  local_7a8[0] = AchievementDaemon::vftable;
  local_80 = 0;
  local_78 = (undefined8 *)0x0;
  local_70 = 0;
  local_68 = 0;
  local_60 = 0;
  local_58 = AchievementGameSessionHandler::vftable;
  local_50 = 0;
  local_48 = AchievementManageSessionHandler::vftable;
  local_40 = 0;
  DAT_7ff6ce7b77a8 = local_7a8;
  DaemonMain(param_1,param_2,param_3,param_4);
  local_7a8[0] = AchievementDaemon::vftable;
  if (local_78 != (undefined8 *)0x0) {
    (**(code **)*local_78)(local_78,1);
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))(DAT_7ff6ce7b7428,local_78,L"AchievementDaemon.cpp",0x6c)
    ;
    local_78 = (undefined8 *)0x0;
  }
  local_48 = SessionHandler::vftable;
  local_58 = SessionHandler::vftable;
  local_7a8[0] = &PTR_Daemon_Dtor_7ff6ce790600;
  DAT_7ff6ce7b7990 = 0;
  if (local_780 != (HANDLE)0x0) {
    CloseHandle(local_780);
  }
  return 0;
}



// ===== sub_01980  AchievementDaemon_Dtor  size=23 =====

undefined8 *
AchievementDaemon_Dtor(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  AchievementDaemon_DtorImpl(param_1,param_2,param_3,param_4);
  return param_1;
}



// ===== sub_019A0  AchievementGameSessionHandler_SetBaseVtable  size=11 =====

void AchievementGameSessionHandler_SetBaseVtable(undefined8 *param_1)

{
  *param_1 = SessionHandler::vftable;
  return;
}



// ===== sub_019B0  AchievementGameSessionHandler_Create  size=14 =====

undefined8 * AchievementGameSessionHandler_Create(undefined8 *param_1)

{
  *param_1 = SessionHandler::vftable;
  return param_1;
}



// ===== sub_019C0  AchievementDaemon_DtorImpl  size=169 =====

void AchievementDaemon_DtorImpl
               (undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  
  *param_1 = AchievementDaemon::vftable;
  puVar1 = (undefined8 *)param_1[0xe6];
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1,param_3,param_4,0xfffffffffffffffe);
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0xe6],L"AchievementDaemon.cpp",0x6c);
    param_1[0xe6] = 0;
  }
  param_1[0xec] = SessionHandler::vftable;
  param_1[0xea] = SessionHandler::vftable;
  *param_1 = &PTR_Daemon_Dtor_7ff6ce790600;
  DAT_7ff6ce7b7990 = 0;
  if ((HANDLE)param_1[5] != (HANDLE)0x0) {
    CloseHandle((HANDLE)param_1[5]);
    param_1[5] = 0;
  }
  return;
}



// ===== sub_01A70  PerfCounters_SetValues  size=192 =====

void PerfCounters_SetValues(longlong param_1)

{
  longlong lVar1;
  
  if (*(longlong *)(param_1 + 0x748) != 0) {
    lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x748) + 8);
    if (lVar1 != 0) {
      (*DAT_7ff6ce7cf930)(DAT_7ff6ce7cf8f0,lVar1,1,DAT_7ff6ce7b77c0);
    }
    lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x748) + 8);
    if (lVar1 != 0) {
      (*DAT_7ff6ce7cf930)(DAT_7ff6ce7cf8f0,lVar1,2,DAT_7ff6ce7b7800);
    }
    lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x748) + 8);
    if (lVar1 != 0) {
      (*DAT_7ff6ce7cf930)(DAT_7ff6ce7cf8f0,lVar1,3,DAT_7ff6ce7b7980);
    }
    lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x748) + 8);
    if (lVar1 != 0) {
      (*DAT_7ff6ce7cf930)(DAT_7ff6ce7cf8f0,lVar1,4,DAT_7ff6ce7b79c0);
    }
  }
  return;
}



// ===== sub_01D00  AchievementDaemon_Initialize  size=1817 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x7ff6ce701eaa) */
/* WARNING: Removing unreachable block (ram,0x7ff6ce701eba) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong AchievementDaemon_Initialize(longlong param_1)

{
  char *pcVar1;
  undefined8 uVar2;
  char cVar3;
  errno_t eVar4;
  undefined4 uVar5;
  DWORD DVar6;
  int iVar7;
  size_t sVar8;
  ulonglong extraout_RAX;
  undefined8 uVar9;
  ulonglong extraout_RAX_00;
  longlong lVar10;
  undefined8 *puVar11;
  LPCRITICAL_SECTION p_Var12;
  undefined4 extraout_var;
  longlong *plVar13;
  __time64_t _Var14;
  undefined4 extraout_var_00;
  ulonglong extraout_RAX_01;
  ulonglong uVar15;
  undefined1 *puVar16;
  char *pcVar17;
  wchar_t *pwVar18;
  undefined1 auStackY_16f8 [32];
  FILE *local_16c0;
  undefined4 local_16b8;
  LPCRITICAL_SECTION local_16b0;
  LPCRITICAL_SECTION local_16a8;
  undefined8 local_1698;
  undefined8 uStack_1690;
  undefined8 local_1688;
  _stat64i32 local_1680;
  wchar_t local_1648 [256];
  WCHAR local_1448 [520];
  undefined1 local_1038;
  undefined1 local_1037 [1023];
  undefined1 local_c38 [1008];
  WCHAR local_848;
  undefined1 local_846 [2044];
  undefined2 local_4a;
  ulonglong local_48;
  
  local_1688 = 0xfffffffffffffffe;
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_16f8;
  local_848 = L'\0';
  memset(local_846,0,0x7fe);
  local_1038 = 0;
  memset(local_1037,0,0x3ff);
  local_16b8 = 0x400;
  pcVar1 = *(char **)(*(longlong *)(param_1 + 0x728) + 0x20);
  _time64((__time64_t *)0x0);
  local_16c0 = (FILE *)0x0;
  if (pcVar1 == (char *)0x0) {
    iVar7 = 2;
LAB_7ff6ce701e4f:
    lVar10 = *(longlong *)(param_1 + 0x728);
    pcVar1 = *(char **)(lVar10 + 0x20);
    uVar15 = 0xffffffffffffffff;
    pcVar17 = pcVar1;
    do {
      if (uVar15 == 0) break;
      uVar15 = uVar15 - 1;
      cVar3 = *pcVar17;
      pcVar17 = pcVar17 + 1;
    } while (cVar3 != '\0');
    puVar16 = (undefined1 *)0x0;
    memset(pcVar1,0,~uVar15 - 1);
    *(undefined8 *)(lVar10 + 0x20) = 0;
    if (iVar7 != 0) {
      LogWrite(0,(ushort *)L"AchievementDaemon.cpp",0xbf,
               (ushort *)L"[achievement-daemon], cannot execute, error:%d");
      uVar15 = extraout_RAX;
      goto LAB_7ff6ce7023f2;
    }
    DaemonConfig_PrintAll(*(longlong *)(param_1 + 0x728));
  }
  else {
    eVar4 = fopen_s(&local_16c0,pcVar1,"rb");
    if (((eVar4 != 0) || (local_16c0 == (FILE *)0x0)) ||
       (sVar8 = fread(local_c38,1,1000,local_16c0), (int)sVar8 < 1)) {
      iVar7 = 3;
      goto LAB_7ff6ce701e4f;
    }
    fclose(local_16c0);
    puVar16 = local_c38;
  }
  local_4a = 0;
  pwVar18 = (wchar_t *)0xffffffff;
  MultiByteToWideChar(0,0,(LPCSTR)((ulonglong)puVar16 & 0xffffffff),-1,&local_848,0x3ff);
  memset(&local_1038,0,0x400);
  uVar9 = Db_Init(&local_848);
  if ((char)uVar9 == '\0') {
    LogWrite(0,(ushort *)L"AchievementDaemon.cpp",0xd0,
             (ushort *)L"[achievement-daemon], failed to initialize db, dbId:%d");
    uVar15 = extraout_RAX_00;
    goto LAB_7ff6ce7023f2;
  }
  uVar5 = (**(code **)(*DAT_7ff6ce7b7990 + 0x28))();
  lVar10 = DataManager_InitInstance(uVar5);
  if (lVar10 == 0) {
    pwVar18 = L"[achievement-daemon], failed to initialize data manager.";
    iVar7 = 0xd7;
  }
  else {
    uVar15 = DataManager_LoadAllXml(DAT_7ff6ce7b77c8);
    if ((char)uVar15 == '\0') {
      pwVar18 = L"[achievement-daemon], failed to load matching-ruledata.";
      iVar7 = 0xdd;
    }
    else {
      ParseAchievementEvent_InitDescriptors();
      uVar2 = uRam00007ff6ce7a44f8;
      uVar9 = _DAT_7ff6ce7a44f0;
      if (DAT_7ff6ce7b7794 == '\0') {
        cVar3 = PerfCounters_LoadApi();
        if (cVar3 != '\0') {
          local_1698 = uVar9;
          uStack_1690 = uVar2;
          uVar9 = PerfCounters_Initialize(&local_1698);
          if ((char)uVar9 != '\0') {
            DAT_7ff6ce7b7794 = '\x01';
            goto LAB_7ff6ce70201a;
          }
        }
        pwVar18 = L"[perf-counter], cannot initialize performance counter";
        LogWrite(0,(ushort *)L"AchievementDaemon.cpp",0xeb,
                 (ushort *)L"[perf-counter], cannot initialize performance counter");
      }
LAB_7ff6ce70201a:
      DVar6 = GetCurrentProcessId();
      Daemon_FormatWide(local_1648,L"achievement_%d",(ulonglong)DVar6,pwVar18);
      puVar11 = (undefined8 *)
                (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                          (DAT_7ff6ce7b7428,0x10,L"AchievementDaemon.cpp",0xf1);
      if (puVar11 == (undefined8 *)0x0) {
        puVar11 = (undefined8 *)0x0;
      }
      else {
        puVar11[1] = 0;
        *puVar11 = AchievementCounterSet::vftable;
      }
      *(undefined8 **)(param_1 + 0x748) = puVar11;
      if (puVar11 == (undefined8 *)0x0) {
        pwVar18 = L"[perf-counter], cannot create performance counter instance, name:%s";
        iVar7 = 0xf4;
LAB_7ff6ce7020bf:
        LogWrite(0,(ushort *)L"AchievementDaemon.cpp",iVar7,(ushort *)pwVar18);
      }
      else {
        if (puVar11[1] != 0) {
LAB_7ff6ce7020b2:
          pwVar18 = L"[perf-counter], cannot initialize performance counter instance, name:%s";
          iVar7 = 0xf8;
          goto LAB_7ff6ce7020bf;
        }
        lVar10 = (*DAT_7ff6ce7cf918)(DAT_7ff6ce7cf8f0,&DAT_7ff6ce7a44e0,local_1648,0);
        puVar11[1] = lVar10;
        if (lVar10 == 0) goto LAB_7ff6ce7020b2;
      }
      local_16b0 = (LPCRITICAL_SECTION)
                   (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                             (DAT_7ff6ce7b7428,0x4e8,L"AchievementDaemon.cpp",0xfb);
      local_16a8 = local_16b0;
      if (local_16b0 == (LPCRITICAL_SECTION)0x0) {
        puVar11 = (undefined8 *)0x0;
      }
      else {
        puVar11 = AchievementLog_Create((undefined8 *)local_16b0);
      }
      *(undefined8 **)(param_1 + 0x738) = puVar11;
      if ((puVar11 == (undefined8 *)0x0) ||
         (cVar3 = AchievementLog_Init(puVar11,*(undefined4 *)(*(longlong *)(param_1 + 0x728) + 0x30)
                                      ,*(LPCWSTR *)(*(longlong *)(param_1 + 0x728) + 0x10)),
         cVar3 == '\0')) {
        pwVar18 = L"[achievement-daemon], failed to initialize achievement log";
        iVar7 = 0xfe;
      }
      else {
        local_16b0 = (LPCRITICAL_SECTION)
                     (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                               (DAT_7ff6ce7b7428,0x60,L"AchievementDaemon.cpp",0x102);
        local_16a8 = local_16b0;
        if (local_16b0 == (LPCRITICAL_SECTION)0x0) {
          p_Var12 = (LPCRITICAL_SECTION)0x0;
        }
        else {
          p_Var12 = AchievementEventManager_Construct(local_16b0);
        }
        *(LPCRITICAL_SECTION *)(param_1 + 0x740) = p_Var12;
        if ((p_Var12 == (LPCRITICAL_SECTION)0x0) ||
           (uVar9 = AchievementEventManager_StartThreads
                              ((longlong)p_Var12,*(int *)(*(longlong *)(param_1 + 0x728) + 0x4c),
                               (longlong)*(int *)(*(longlong *)(param_1 + 0x728) + 0x50)),
           (char)uVar9 == '\0')) {
          pwVar18 = L"[achievement-daemon], failed to initialize achievement event manager";
          iVar7 = 0x105;
        }
        else {
          local_16b0 = (LPCRITICAL_SECTION)
                       (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                                 (DAT_7ff6ce7b7428,0x68,L"AchievementDaemon.cpp",0x109);
          local_16a8 = local_16b0;
          if (local_16b0 == (LPCRITICAL_SECTION)0x0) {
            p_Var12 = (LPCRITICAL_SECTION)0x0;
          }
          else {
            p_Var12 = GameChannelMgr_Ctor(local_16b0);
          }
          *(LPCRITICAL_SECTION *)(param_1 + 0x758) = p_Var12;
          if (p_Var12 == (LPCRITICAL_SECTION)0x0) {
            pwVar18 = L"[achievement-daemon], cannot create achievement-game channel manager";
            iVar7 = 0x10c;
          }
          else {
            p_Var12 = (LPCRITICAL_SECTION)
                      (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                                (DAT_7ff6ce7b7428,0x30,L"AchievementDaemon.cpp",0x110);
            if (p_Var12 == (LPCRITICAL_SECTION)0x0) {
              p_Var12 = (LPCRITICAL_SECTION)0x0;
            }
            else {
              InitializeCriticalSection(p_Var12);
              p_Var12[1].DebugInfo = (PRTL_CRITICAL_SECTION_DEBUG)0x0;
            }
            *(LPCRITICAL_SECTION *)(param_1 + 0x768) = p_Var12;
            if (p_Var12 != (LPCRITICAL_SECTION)0x0) {
              PathCombineW(local_1448,*(LPCWSTR *)(*(longlong *)(param_1 + 0x728) + 8),
                           L"achievementd-iplist.xml");
              uVar15 = GameChannelMgr_LoadIpListXml
                                 (*(LPCRITICAL_SECTION *)(param_1 + 0x758),local_1448);
              if ((char)uVar15 != '\0') {
                GameChannelMgr_Dump(*(LPCRITICAL_SECTION *)(param_1 + 0x758));
                plVar13 = (longlong *)
                          (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                                    (DAT_7ff6ce7b7428,0x70,L"AchievementDaemon.cpp",0x123);
                uVar9 = 0;
                if (plVar13 != (longlong *)0x0) {
                  _Var14 = _time64((__time64_t *)0x0);
                  *(undefined4 *)((longlong)plVar13 + 0xc) = 1;
                  *(undefined4 *)(plVar13 + 1) = 10;
                  plVar13[2] = 0;
                  *plVar13 = (longlong)AchievementEvent::vftable;
                  plVar13[3] = 0;
                  plVar13[5] = 0;
                  plVar13[6] = 0;
                  *(undefined4 *)(plVar13 + 7) = 0;
                  plVar13[8] = 0;
                  plVar13[9] = 0;
                  plVar13[10] = 0;
                  plVar13[0xb] = 0;
                  plVar13[0xc] = 0;
                  LOCK();
                  DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
                  UNLOCK();
                  LOCK();
                  DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
                  UNLOCK();
                  *plVar13 = (longlong)AchievementDaemonStartEvent::vftable;
                  plVar13[3] = _Var14;
                  plVar13[4] = 0;
                  plVar13[5] = 0;
                  plVar13[6] = 0;
                  *(undefined4 *)(plVar13 + 7) = 0x70d;
                  plVar13[8] = (longlong)&PTR_PTR_7ff6ce7ce768;
                  *(undefined2 *)(plVar13 + 0xd) = 0;
                  AchievementLog_QueueRecord(*(longlong *)(param_1 + 0x738),(longlong)plVar13);
                  iVar7 = RefCnt_Release(plVar13,L"AchievementDaemon.cpp",0x127);
                  uVar9 = CONCAT44(extraout_var_00,iVar7);
                }
                return CONCAT71((int7)((ulonglong)uVar9 >> 8),1);
              }
              LogWrite(0,(ushort *)L"AchievementDaemon.cpp",0x11b,
                       (ushort *)L"[achievement-daemon], cannot load ip list, filename:%s");
              iVar7 = _wstat64i32(local_1448,&local_1680);
              uVar15 = CONCAT44(extraout_var,iVar7);
              if (iVar7 != 0) {
                uVar15 = GameChannelMgr_CreateDefaultIpListXml(local_1448);
              }
              goto LAB_7ff6ce7023f2;
            }
            pwVar18 = L"[achievement-daemon], cannot create achievement-manage channel manager";
            iVar7 = 0x113;
          }
        }
      }
    }
  }
  LogWrite(0,(ushort *)L"AchievementDaemon.cpp",iVar7,(ushort *)pwVar18);
  uVar15 = extraout_RAX_01;
LAB_7ff6ce7023f2:
  return uVar15 & 0xffffffffffffff00;
}



// ===== sub_02430  AchievementDaemon_InitNetwork  size=303 =====

ulonglong AchievementDaemon_InitNetwork(longlong param_1)

{
  undefined8 uVar1;
  ulonglong extraout_RAX;
  ulonglong uVar2;
  ulonglong extraout_RAX_00;
  ulonglong extraout_RAX_01;
  undefined8 extraout_RAX_02;
  undefined **local_res8 [4];
  
  uVar1 = Network_Initialize(*(uint *)(*(longlong *)(param_1 + 0x728) + 0x3c));
  if ((char)uVar1 == '\0') {
    LogWrite(0,(ushort *)L"AchievementDaemon.cpp",0x130,
             (ushort *)L"[achievement-daemon], failed to initialize network.");
    return extraout_RAX & 0xffffffffffffff00;
  }
  AlertSender_Initialize(*(undefined8 *)(*(longlong *)(param_1 + 0x728) + 0x28));
  local_res8[0] = TrustedPacketBufferHandler::vftable;
  *(longlong *)(param_1 + 0x778) = param_1 + 0x750;
  uVar2 = Network_OpenPort(1,*(u_short *)(*(longlong *)(param_1 + 0x728) + 0x34),param_1 + 0x750,
                           (longlong *)local_res8);
  if ((char)uVar2 == '\0') {
    LogWrite(0,(ushort *)L"AchievementDaemon.cpp",0x13c,
             (ushort *)L"[achievement-daemon], cannot open achievement-daemon port, port:%d",
             (uint)*(ushort *)(*(longlong *)(param_1 + 0x728) + 0x34));
    return extraout_RAX_00 & 0xffffffffffffff00;
  }
  *(longlong *)(param_1 + 0x780) = param_1 + 0x760;
  uVar2 = Network_OpenPort(2,*(u_short *)(*(longlong *)(param_1 + 0x728) + 0x38),param_1 + 0x760,
                           (longlong *)local_res8);
  if ((char)uVar2 == '\0') {
    LogWrite(0,(ushort *)L"AchievementDaemon.cpp",0x144,
             (ushort *)L"[achievement-daemon], cannot open achievement-manage port, port:%d",
             (uint)*(ushort *)(*(longlong *)(param_1 + 0x728) + 0x34));
    return extraout_RAX_01 & 0xffffffffffffff00;
  }
  LogWrite(1,(ushort *)L"AchievementDaemon.cpp",0x148,
           (ushort *)L"[achievement-daemon], network initialize ok.");
  return CONCAT71((int7)((ulonglong)extraout_RAX_02 >> 8),1);
}



// ===== sub_02560  AchievementDaemon_OnStart  size=325 =====

undefined8 AchievementDaemon_OnStart(longlong param_1)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  
  LogWrite(1,(ushort *)L"AchievementDaemon.cpp",0x14e,(ushort *)L"[achievement-daemon], start");
  Network_StartPort(1);
  Network_StartPort(2);
  if (*(char *)(*(longlong *)(param_1 + 0x728) + 0x48) != '\0') {
    puVar1 = (undefined8 *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x38,L"AchievementDaemon.cpp",0x155);
    if (puVar1 == (undefined8 *)0x0) {
      puVar1 = (undefined8 *)0x0;
    }
    else {
      *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
      *(undefined4 *)(puVar1 + 1) = 10;
      puVar1[2] = 0;
      *(undefined4 *)(puVar1 + 3) = 0;
      *(undefined1 *)((longlong)puVar1 + 0x34) = 0;
      *puVar1 = CheckPingTimer::vftable;
      puVar1[5] = 0;
      puVar1[4] = 0;
      *(undefined4 *)(puVar1 + 6) = 0xffffffff;
    }
    TimerQueue_Add(*(longlong *)(param_1 + 0x718),3000,(longlong)puVar1);
  }
  puVar1 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x38,L"AchievementDaemon.cpp",0x157);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *(undefined4 *)(puVar1 + 1) = 10;
    puVar1[2] = 0;
    *(undefined4 *)(puVar1 + 3) = 0;
    *(undefined1 *)((longlong)puVar1 + 0x34) = 0;
    *puVar1 = UpdatePerfCounter::vftable;
    puVar1[5] = 0;
    puVar1[4] = 0;
    *(undefined4 *)(puVar1 + 6) = 0xffffffff;
  }
  uVar2 = TimerQueue_Add(*(longlong *)(param_1 + 0x718),1000,(longlong)puVar1);
  if (*(longlong *)(param_1 + 0x10) != 0) {
    uVar2 = PipeConsole_ResetThreadTicks(*(longlong *)(param_1 + 0x10));
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}



// ===== sub_026B0  AchievementDaemon_Shutdown  size=736 =====

void AchievementDaemon_Shutdown(longlong param_1)

{
  undefined8 *puVar1;
  longlong *plVar2;
  __time64_t _Var3;
  
  plVar2 = (longlong *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x70,L"AchievementDaemon.cpp",0x160);
  if (plVar2 != (longlong *)0x0) {
    _Var3 = _time64((__time64_t *)0x0);
    *(undefined4 *)((longlong)plVar2 + 0xc) = 1;
    *(undefined4 *)(plVar2 + 1) = 10;
    plVar2[2] = 0;
    plVar2[3] = 0;
    plVar2[5] = 0;
    plVar2[6] = 0;
    *(undefined4 *)(plVar2 + 7) = 0;
    plVar2[8] = 0;
    *plVar2 = (longlong)AchievementEvent::vftable;
    plVar2[9] = 0;
    plVar2[10] = 0;
    plVar2[0xb] = 0;
    plVar2[0xc] = 0;
    LOCK();
    DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + 1;
    UNLOCK();
    LOCK();
    DAT_7ff6ce7b7800 = DAT_7ff6ce7b7800 + 1;
    UNLOCK();
    plVar2[3] = _Var3;
    plVar2[4] = 0;
    plVar2[5] = 0;
    plVar2[6] = 0;
    plVar2[8] = (longlong)&PTR_PTR_7ff6ce7ce790;
    *plVar2 = (longlong)AchievementDaemonStopEvent::vftable;
    *(undefined4 *)(plVar2 + 7) = 0x70e;
    *(undefined2 *)(plVar2 + 0xd) = 0;
    if (*(longlong *)(param_1 + 0x738) != 0) {
      AchievementLog_QueueRecord(*(longlong *)(param_1 + 0x738),(longlong)plVar2);
    }
    RefCnt_Release(plVar2,L"AchievementDaemon.cpp",0x168);
  }
  Network_StopPort();
  Network_Finalize();
  AlertSender_Shutdown(0x7ff6ce7cf710);
  if (*(longlong *)(param_1 + 0x738) != 0) {
    AchievementLog_OnFlushTimer(*(longlong *)(param_1 + 0x738));
    puVar1 = *(undefined8 **)(param_1 + 0x738);
    if (puVar1 != (undefined8 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 0x738),L"AchievementDaemon.cpp",0x17b);
    *(undefined8 *)(param_1 + 0x738) = 0;
  }
  if (*(longlong *)(param_1 + 0x740) != 0) {
    AchievementEventManager_StopThreads(*(longlong *)(param_1 + 0x740));
    if (*(LPCRITICAL_SECTION *)(param_1 + 0x740) != (LPCRITICAL_SECTION)0x0) {
      AchievementDaemon_DebugDeleteCriticalSection(*(LPCRITICAL_SECTION *)(param_1 + 0x740));
    }
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 0x740),L"AchievementDaemon.cpp",0x181);
    *(undefined8 *)(param_1 + 0x740) = 0;
  }
  if (*(LPCRITICAL_SECTION *)(param_1 + 0x758) != (LPCRITICAL_SECTION)0x0) {
    GameChannelMgr_Shutdown(*(LPCRITICAL_SECTION *)(param_1 + 0x758));
    if (*(LPCRITICAL_SECTION *)(param_1 + 0x758) != (LPCRITICAL_SECTION)0x0) {
      GameChannelMgr_Finalize(*(LPCRITICAL_SECTION *)(param_1 + 0x758));
    }
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 0x758),L"AchievementDaemon.cpp",0x187);
    *(undefined8 *)(param_1 + 0x758) = 0;
  }
  if (*(LPCRITICAL_SECTION *)(param_1 + 0x768) != (LPCRITICAL_SECTION)0x0) {
    ManageChannelMgr_RemoveAll(*(LPCRITICAL_SECTION *)(param_1 + 0x768));
    if (*(LPCRITICAL_SECTION *)(param_1 + 0x768) != (LPCRITICAL_SECTION)0x0) {
      DeleteCriticalSection(*(LPCRITICAL_SECTION *)(param_1 + 0x768));
    }
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 0x768),L"AchievementDaemon.cpp",0x18d);
    *(undefined8 *)(param_1 + 0x768) = 0;
  }
  puVar1 = *(undefined8 **)(param_1 + 0x748);
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 0x748),L"AchievementDaemon.cpp",0x192);
    *(undefined8 *)(param_1 + 0x748) = 0;
  }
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
  LogWrite(1,(ushort *)L"AchievementDaemon.cpp",0x197,(ushort *)L"[achievement-daemon], shutdown");
  return;
}



// ===== sub_02990  AchievementDaemon_DebugDeleteCriticalSection  size=114 =====

LPCRITICAL_SECTION AchievementDaemon_DebugDeleteCriticalSection(LPCRITICAL_SECTION param_1)

{
  undefined8 uVar1;
  undefined8 local_res18;
  undefined8 uVar2;
  
  uVar2 = 0xfffffffffffffffe;
  RedBlackTree_EraseRange
            ((longlong)(param_1 + 1),&local_res18,(longlong *)**(longlong **)&param_1[1].LockCount,
             *(longlong **)&param_1[1].LockCount);
  uVar1._0_4_ = param_1[1].LockCount;
  uVar1._4_4_ = param_1[1].RecursionCount;
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,uVar1,
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40,uVar2);
  DeleteCriticalSection(param_1);
  return param_1;
}



// ===== sub_02BB0  AchievementDaemon_CheckEventObjectId  size=79 =====

void AchievementDaemon_CheckEventObjectId(longlong *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (**(code **)(*param_1 + 0x20))();
  if ((iVar1 != 3) && (iVar1 != 5)) {
    uVar2 = (**(code **)(*param_1 + 0x20))(param_1);
    LogWrite(1,(ushort *)L"AchievementDaemon.cpp",0x1b4,
             (ushort *)L"[achievement-daemon], unknown event object id, id: %d, object: %p",uVar2,
             param_1);
  }
  return;
}



// ===== sub_02C00  AchievementDaemon_PrintVersion  size=316 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementDaemon_PrintVersion(void)

{
  longlong *plVar1;
  undefined1 auStack_238 [32];
  wchar_t local_218 [255];
  undefined2 local_1a;
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_238;
  wprintf_s(L"packet achievement-game %d.0\n");
  wprintf_s(L"packet achievement-manage %d.0\n");
  wprintf(L"lib xmlreader %s.0\n");
  wprintf(L"lib datareader %s.0\n");
  wprintf(L"property creature %d.0\n");
  plVar1 = &DAT_7ff6ce7aa4f0;
  do {
    if ((undefined8 *)*plVar1 != (undefined8 *)0x0) {
      wcscpy_s(local_218,0x100,*(wchar_t **)*plVar1);
      _wcslwr_s(local_218,0x100);
      local_1a = 0;
      wprintf_s(L"data %s %d.%d\n");
    }
    plVar1 = plVar1 + 1;
  } while ((longlong)plVar1 < 0x7ff6ce7aa5a0);
  wprintf(L"security cert %d.0\n");
  wprintf(L"event achievement %d.0\n");
  return;
}



// ===== sub_02D40  Daemon_FormatWide  size=43 =====

void Daemon_FormatWide(wchar_t *param_1,wchar_t *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  vswprintf_s(param_1,0x100,param_2,(va_list)&local_res18);
  return;
}


