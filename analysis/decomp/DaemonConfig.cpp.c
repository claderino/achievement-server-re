// #### module: DaemonConfig.cpp   (3 functions) ####

// ===== sub_02A10  AchievementDaemon_Reload  size=407 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
AchievementDaemon_Reload(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  int iVar2;
  errno_t eVar3;
  undefined8 uVar4;
  longlong lVar5;
  ulonglong uVar6;
  undefined1 auStack_498 [32];
  WCHAR *local_478;
  FILE *local_468;
  _stat64i32 local_460;
  WCHAR local_428 [520];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_498;
  lVar1 = *(longlong *)(param_1 + 0x728);
  uVar4 = (**(code **)(*DAT_7ff6ce7b7990 + 0x10))();
  lVar5 = LoadConfigViaXmlReader(uVar4,param_2,param_3,param_4);
  if (lVar5 != 0) {
    *(undefined4 *)(lVar1 + 0x54) = *(undefined4 *)(lVar5 + 0x54);
    *(undefined4 *)(lVar1 + 0x44) = *(undefined4 *)(lVar5 + 0x44);
    (**(code **)(*DAT_7ff6ce7b7420 + 0x38))(DAT_7ff6ce7b7420,lVar5,L"source\\DaemonConfig.cpp",0x73)
    ;
    DaemonConfig_PrintAll(lVar1);
  }
  PathCombineW(local_428,*(LPCWSTR *)(*(longlong *)(param_1 + 0x728) + 8),L"achievementd-iplist.xml"
              );
  uVar6 = GameChannelMgr_LoadIpListXml(*(LPCRITICAL_SECTION *)(param_1 + 0x758),local_428);
  if ((char)uVar6 == '\0') {
    local_478 = local_428;
    LogWrite(0,(ushort *)L"AchievementDaemon.cpp",0x1a2,
             (ushort *)L"[achievement-daemon], cannot load ip list, filename:%s");
    iVar2 = _wstat64i32(local_428,&local_460);
    if (iVar2 != 0) {
      eVar3 = _wfopen_s(&local_468,local_428,L"wt");
      if (eVar3 == 0) {
        fprintf(local_468,"<?xml version=\'1.0\' encoding=\'UTF-8\'?>\n");
        fprintf(local_468,"<cluster-list>\n");
        fprintf(local_468,"\t<cluster ip=\'70.1.2.117\' cluster-id=\'1\'/>\n");
        fprintf(local_468,"\t<cluster ip=\'70.1.2.117\' cluster-id=\'10001\'/>\n");
        fprintf(local_468,"</cluster-list>\n");
        fclose(local_468);
      }
    }
  }
  uVar4 = GameChannelMgr_Dump(*(LPCRITICAL_SECTION *)(param_1 + 0x758));
  return CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
}



// ===== sub_26240  DaemonConfig_PrintAll  size=611 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void DaemonConfig_PrintAll(longlong param_1)

{
  longlong *plVar1;
  int line;
  char *lpMultiByteStr;
  wchar_t *fmt;
  undefined1 auStackY_878 [32];
  WCHAR local_838 [1023];
  undefined2 local_3a;
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_878;
  plVar1 = &DAT_7ff6ce7b4fc8;
  do {
    if (*plVar1 == 0) {
      if (plVar1[3] != 0) {
        LogWrite(1,(ushort *)L"source\\DaemonConfig.cpp",0x84,(ushort *)L"[%s], ==== %s ====");
      }
      goto switchD_7ff6ce7262f0_default;
    }
    switch((int)plVar1[1]) {
    case 1:
      fmt = L"[%s], %s : %d";
      line = 0x8d;
      goto LAB_7ff6ce726454;
    case 2:
      fmt = L"[%s], %s : %I64d";
      line = 0x8e;
      goto LAB_7ff6ce726454;
    case 3:
      fmt = L"[%s], %s : %f";
      line = 0x8f;
      goto LAB_7ff6ce726454;
    case 4:
      line = 0x90;
      break;
    case 5:
      if (*(longlong *)(param_1 + plVar1[-1]) == 0) {
        line = 0x94;
      }
      else {
        IpToWideString((in_addr)SUB84(*(longlong *)(param_1 + plVar1[-1]),0).S_un_b);
        line = 0x94;
      }
      break;
    case 6:
    case 7:
      line = 0x9c;
      break;
    case 8:
      local_838[0] = L'\0';
      lpMultiByteStr = *(char **)(param_1 + plVar1[-1]);
      if ((lpMultiByteStr == (char *)0x0) || (*lpMultiByteStr == '\0')) {
        lpMultiByteStr = "N/A";
      }
      local_3a = 0;
      MultiByteToWideChar(0,0,lpMultiByteStr,-1,local_838,0x3ff);
      local_3a = 0;
      line = 0xa4;
      break;
    default:
      goto switchD_7ff6ce7262f0_default;
    }
    fmt = L"[%s], %s : %s";
LAB_7ff6ce726454:
    LogWrite(1,(ushort *)L"source\\DaemonConfig.cpp",line,(ushort *)fmt);
switchD_7ff6ce7262f0_default:
    plVar1 = plVar1 + 5;
    if (0x7ff6ce7b535f < (longlong)plVar1) {
      return;
    }
  } while( true );
}



// ===== sub_264D0  DaemonConfig_FormatPath  size=43 =====

void DaemonConfig_FormatPath
               (wchar_t *param_1,wchar_t *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  vswprintf_s(param_1,0x30c,param_2,(va_list)&local_res18);
  return;
}


