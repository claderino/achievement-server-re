// #### module: Channel.cpp   (7 functions) ####

// ===== sub_25A20  Channel_dtor  size=137 =====

void Channel_dtor(undefined8 *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  
  *param_1 = &PTR_AchievementManageChannel_Construct_7ff6ce7912b0;
  plVar1 = (longlong *)param_1[3];
  if (plVar1 != (longlong *)0x0) {
    param_1[3] = 0;
    plVar2 = (longlong *)plVar1[0x18];
    if (plVar2 != (longlong *)0x0) {
      plVar1[0x18] = 0;
      RefCnt_Release(plVar2,L"source\\Channel.cpp",0x62);
    }
    RefCnt_Release(plVar1,L"source\\Channel.cpp",100);
  }
  *param_1 = DynamicRefCntObj::vftable;
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_25AB0  Channel_Bind  size=177 =====

void Channel_Bind(longlong param_1,longlong param_2)

{
  if ((param_2 == 0) || (*(longlong *)(param_1 + 0x18) != 0)) {
    LogWrite(0,(ushort *)L"source\\Channel.cpp",0x35,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Channel.cpp",0x35,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Channel.cpp",0x35,"");
  }
  RefCnt_AddRef(param_2,L"source\\Channel.cpp",0x37);
  *(longlong *)(param_1 + 0x18) = param_2;
  if (*(longlong *)(param_2 + 0xc0) == 0) {
    RefCnt_AddRef(param_1,L"source\\Session.cpp",0x3ef);
    *(longlong *)(param_2 + 0xc0) = param_1;
  }
  return;
}



// ===== sub_25B70  Channel_Detach  size=327 =====

void Channel_Detach(_LIST_ENTRY *param_1,_LIST_ENTRY *param_2,char param_3)

{
  _LIST_ENTRY *p_Var1;
  _LIST_ENTRY *p_Var2;
  longlong lVar3;
  undefined8 uVar4;
  ULONGLONG UVar5;
  _LIST_ENTRY *p_Var6;
  
  if ((param_2 != (_LIST_ENTRY *)0x0) && (p_Var1 = param_1[1].Blink, param_2 != p_Var1)) {
    if (p_Var1 == (_LIST_ENTRY *)0x0) {
      p_Var6 = (_LIST_ENTRY *)0x0;
    }
    else {
      p_Var6 = p_Var1[6].Blink;
    }
    p_Var2 = param_2[6].Blink;
    uVar4 = (*(code *)param_1->Flink[3].Blink)();
    LogWrite(0,(ushort *)L"source\\Channel.cpp",0x44,
             (ushort *)L"Channel(%p, %I64X), session(%p, %I64X), removing session(%p, %I64X)",
             param_1,uVar4,param_2,p_Var2,p_Var1,p_Var6);
  }
  lVar3 = DAT_7ff6ce7b7990;
  if ((param_3 == '\0') && (*(char *)&param_1[2].Flink != '\0')) {
    p_Var1 = param_1[1].Blink;
    if (p_Var1 != (_LIST_ENTRY *)0x0) {
      *(undefined1 *)((longlong)&param_1[2].Flink + 1) = 1;
      *(undefined1 *)&p_Var1[0xd].Flink = 1;
      p_Var1 = param_1[1].Blink;
      UVar5 = GetTickCount64();
      DelayedRelease_Enqueue
                (*(LPCRITICAL_SECTION *)(lVar3 + 0x720),
                 (_RTL_CRITICAL_SECTION *)(UVar5 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38)),param_1,
                 (longlong)p_Var1);
      return;
    }
  }
  else {
    p_Var1 = param_1[1].Blink;
    if (p_Var1 != (_LIST_ENTRY *)0x0) {
      param_1[1].Blink = (_LIST_ENTRY *)0x0;
      p_Var6 = p_Var1[0xc].Flink;
      if (p_Var6 != (_LIST_ENTRY *)0x0) {
        p_Var1[0xc].Flink = (_LIST_ENTRY *)0x0;
        RefCnt_Release((longlong *)p_Var6,L"source\\Channel.cpp",0x62);
      }
      RefCnt_Release((longlong *)p_Var1,L"source\\Channel.cpp",100);
    }
  }
  return;
}



// ===== sub_25CC0  Channel_UnbindIfEqual  size=83 =====

void Channel_UnbindIfEqual(longlong param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = *(longlong **)(param_1 + 0x18);
  if (plVar1 != (longlong *)0x0) {
    *(undefined8 *)(param_1 + 0x18) = 0;
    plVar2 = (longlong *)plVar1[0x18];
    if (plVar2 != (longlong *)0x0) {
      plVar1[0x18] = 0;
      RefCnt_Release(plVar2,L"source\\Channel.cpp",0x62);
    }
    RefCnt_Release(plVar1,L"source\\Channel.cpp",100);
  }
  return;
}



// ===== sub_25D20  Channel_GetSession  size=59 =====

longlong Channel_GetSession(longlong param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x18);
  if ((lVar1 == 0) || (*(char *)(param_1 + 0x21) != '\0')) {
    return 0;
  }
  RefCnt_AddRef(lVar1,L"source\\Channel.cpp",0x70);
  return lVar1;
}



// ===== sub_25E50  LoadConfigViaXmlReader  size=966 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

longlong LoadConfigViaXmlReader
                   (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  char cVar3;
  BOOL BVar4;
  int iVar5;
  HMODULE hModule;
  FARPROC pFVar6;
  FARPROC pFVar7;
  FARPROC pFVar8;
  wchar_t *_Str2;
  undefined8 *puVar9;
  longlong *plVar10;
  longlong lVar11;
  undefined1 auStack_698 [32];
  undefined *local_678;
  INT_PTR local_670;
  wchar_t *local_668;
  wchar_t local_658 [784];
  ulonglong local_38;
  
  lVar11 = DAT_7ff6ce7b7990;
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_698;
  BVar4 = PathIsFileSpecW(L"achievementd.config.xml");
  if ((BVar4 == 0) || (*(short *)(lVar11 + 0x2f0) == 0)) {
    DaemonConfig_FormatPath(local_658,L"achievementd.config.xml",param_3,param_4);
  }
  else {
    DaemonConfig_FormatPath(local_658,L"%s\\%s",lVar11 + 0x2f0,L"achievementd.config.xml");
  }
  plVar1 = *(longlong **)(DAT_7ff6ce7b7990 + 8);
  hModule = LoadLibraryW(L"XmlReader_sv64.dll");
  if (hModule == (HMODULE)0x0) {
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x48))
                (plVar1,0,L"[config], cannot load xml reader library, file: %s",
                 L"XmlReader_sv64.dll");
      Sleep(5000);
    }
  }
  else {
    pFVar6 = GetProcAddress(hModule,"GetInterfaceVersion");
    pFVar7 = GetProcAddress(hModule,"CreateXmlReader");
    pFVar8 = GetProcAddress(hModule,"DestroyXmlReader");
    _Str2 = (wchar_t *)(*pFVar6)();
    iVar5 = _wcsicmp(L"13",_Str2);
    if (iVar5 == 0) {
      puVar9 = (undefined8 *)(*pFVar7)();
      if (puVar9 == (undefined8 *)0x0) {
        if (plVar1 != (longlong *)0x0) {
          (**(code **)(*plVar1 + 0x48))
                    (plVar1,0,L"[config], cannot load xml reader library, file: %s",
                     L"XmlReader_sv64.dll");
          Sleep(5000);
        }
        FreeLibrary(hModule);
      }
      else {
        cVar3 = (**(code **)*puVar9)(puVar9,0,0,0);
        if (cVar3 == '\0') {
          if (plVar1 != (longlong *)0x0) {
            (**(code **)(*plVar1 + 0x48))
                      (plVar1,0,L"[config], xml reader library initialize failed.");
            Sleep(5000);
          }
          (*pFVar8)(puVar9);
          FreeLibrary(hModule);
        }
        else {
          pFVar6 = GetProcAddress(hModule,"CreateXmlConfigReader");
          pFVar7 = GetProcAddress(hModule,"DestroyXmlConfigReader");
          plVar10 = (longlong *)(*pFVar6)(puVar9);
          GetProcAddress(hModule,"EncodeToConfigPacket");
          GetProcAddress(hModule,"DecodeFromConfigPacket");
          if (plVar10 == (longlong *)0x0) {
            if (plVar1 != (longlong *)0x0) {
              (**(code **)(*plVar1 + 0x48))
                        (plVar1,0,L"[config], cannot create xml config, file: %s",
                         L"XmlReader_sv64.dll");
              Sleep(5000);
            }
            plVar10 = (longlong *)0x0;
          }
          else {
            local_678 = (undefined *)0x60;
            cVar3 = (**(code **)(*plVar10 + 8))
                              (plVar10,&DAT_7ff6ce7b4fc0,0x17,DaemonConfig_FreeString);
            if (cVar3 != '\0') {
              lVar11 = (**(code **)(*plVar10 + 0x28))(plVar10,local_658,param_1,0);
              if ((lVar11 == 0) && (plVar1 != (longlong *)0x0)) {
                lVar2 = *plVar1;
                local_678 = (undefined *)(**(code **)(*plVar10 + 0x30))(plVar10);
                (**(code **)(lVar2 + 0x48))
                          (plVar1,0,L"[config], cannot load config, file: %s, error: %s",local_658);
                Sleep(5000);
              }
              (*pFVar7)(plVar10);
              (*pFVar8)(puVar9);
              FreeLibrary(hModule);
              return lVar11;
            }
            if (plVar1 != (longlong *)0x0) {
              lVar11 = *plVar1;
              local_678 = (undefined *)(**(code **)(*plVar10 + 0x30))(plVar10);
              (**(code **)(lVar11 + 0x48))
                        (plVar1,0,
                         L"[config], xml config library initialize failed, file: %s, error: %s",
                         local_658);
              Sleep(5000);
            }
          }
          (*pFVar7)(plVar10);
          (*pFVar8)(puVar9);
          FreeLibrary(hModule);
        }
      }
    }
    else {
      if (plVar1 != (longlong *)0x0) {
        lVar11 = *plVar1;
        local_670 = (*pFVar6)();
        local_668 = L"0.0.210.359";
        local_678 = &DAT_7ff6ce774c50;
        (**(code **)(lVar11 + 0x48))
                  (plVar1,0,
                   L"[config], xml reader check version failed, file: %s, required: %s, loaded: %s, platform binary:%d"
                   ,L"XmlReader_sv64.dll");
        Sleep(5000);
      }
      FreeLibrary(hModule);
    }
  }
  return 0;
}



// ===== sub_26220  DaemonConfig_FreeString  size=30 =====

void DaemonConfig_FreeString(undefined8 param_1)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72623a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_7ff6ce7b7420 + 0x18))(DAT_7ff6ce7b7420,param_1,L"source\\DaemonConfig.cpp",0x6e)
  ;
  return;
}


