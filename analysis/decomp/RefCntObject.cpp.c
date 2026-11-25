// #### module: RefCntObject.cpp   (2 functions) ####

// ===== sub_22CA0  RefCntHistory_Dump  size=670 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void RefCntHistory_Dump(int *param_1,longlong param_2)

{
  char cVar1;
  undefined4 uVar2;
  longlong lVar3;
  LPWSTR pWVar4;
  longlong lVar5;
  int iVar6;
  int iVar7;
  wchar_t *pwVar8;
  undefined1 auStack_1e8 [32];
  longlong local_1c8;
  int local_1c0;
  wchar_t *local_1b8;
  int local_1b0;
  int local_1a8;
  wchar_t *local_1a0;
  undefined2 *local_198;
  int local_190;
  LPWSTR local_188;
  undefined4 local_180;
  tm local_170;
  wchar_t local_148 [128];
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_1e8;
  if ((*(longlong *)(param_1 + 4) != 0) && (param_2 != 0)) {
    uVar2 = *(undefined4 *)(param_2 + 8);
    iVar7 = 1;
    LOCK();
    iVar6 = *param_1;
    if (iVar6 == 0) {
      *param_1 = 1;
    }
    UNLOCK();
    local_1c8 = param_2;
    local_1c0 = uVar2;
    if (iVar6 == 0) {
      local_1b0 = param_1[2];
      local_1b8 = (wchar_t *)CONCAT44(local_1b8._4_4_,param_1[1]);
      LogWrite(1,(ushort *)L"source\\RefCntObject.cpp",0x132,
               (ushort *)
               L"[refcnt-history], history dump, ptr:0x%p, tag:0x%08x, history-count:%d, history-max:%d"
              );
      iVar6 = 0;
      if (0 < param_1[2]) {
        lVar5 = 0;
        do {
          lVar3 = *(longlong *)(param_1 + 4);
          if ((((*(longlong *)(lVar5 + lVar3) != 0) || (*(longlong *)(lVar5 + 8 + lVar3) != 0)) ||
              (*(int *)(lVar5 + 0x10 + lVar3) != 0)) ||
             (((*(int *)(lVar5 + 0x14 + lVar3) != 0 || (*(short *)(lVar5 + 0x18 + lVar3) != 0)) ||
              (*(char *)(lVar5 + 0x1a + lVar3) != '\0')))) {
            pWVar4 = PathFindFileNameW(*(LPCWSTR *)(lVar5 + 8 + lVar3));
            pwVar8 = L"unknown_file";
            if (pWVar4 != (LPWSTR)0x0) {
              pwVar8 = pWVar4;
            }
            _localtime64_s(&local_170,
                           (__time64_t *)((longlong)iVar6 * 0x20 + *(longlong *)(param_1 + 4)));
            local_198 = &DAT_7ff6ce753aac;
            local_1a0 = L"";
            local_1a8 = local_170.tm_sec;
            local_1b0 = local_170.tm_min;
            local_1b8 = (wchar_t *)CONCAT44(local_1b8._4_4_,local_170.tm_hour);
            local_1c0 = local_170.tm_mday;
            local_1c8 = CONCAT44(local_1c8._4_4_,local_170.tm_mon + 1);
            Session_FormatWide(local_148,0x80,L"%04d/%02d/%02d-%02d:%02d:%02d%s%s",
                               (ulonglong)(local_170.tm_year + 0x76c));
            lVar3 = *(longlong *)(param_1 + 4);
            local_1a0 = L"none";
            cVar1 = *(char *)(lVar5 + 0x1a + lVar3);
            if (cVar1 == '\x01') {
              local_1a0 = L"addref";
              iVar7 = iVar7 + 1;
            }
            else if (cVar1 == '\x02') {
              local_1a0 = L"delref";
              iVar7 = iVar7 + -1;
            }
            local_180 = *(undefined4 *)(lVar5 + 0x10 + lVar3);
            local_1b0 = *(int *)(lVar5 + 0x14 + lVar3);
            local_198 = (undefined2 *)
                        CONCAT44(local_198._4_4_,(int)*(short *)(lVar5 + 0x18 + lVar3));
            local_1a8 = iVar6 + 1;
            local_1b8 = local_148;
            local_1c8 = param_2;
            local_1c0 = uVar2;
            local_190 = iVar7;
            local_188 = pwVar8;
            LogWrite(1,(ushort *)L"source\\RefCntObject.cpp",0x15a,
                     (ushort *)
                     L"[refcnt-history], ptr:0x%p, tag:0x%08x, time:%s, thread-id:%d, seq:%d, op:%s, ref:%d, calc-ref:%d, file:%s, line:%d"
                    );
          }
          iVar6 = iVar6 + 1;
          lVar5 = lVar5 + 0x20;
        } while (iVar6 < param_1[2]);
      }
    }
    else {
      LogWrite(0,(ushort *)L"source\\RefCntObject.cpp",0x12e,
               (ushort *)L"[refcnt-history], already dumped, ptr:0x%p, tag:0x%08x");
    }
  }
  return;
}



// ===== sub_22F40  RefCntHistoryMedia_Dtor  size=22 =====

void RefCntHistoryMedia_Dtor(undefined8 *param_1)

{
  *param_1 = &PTR_ConsoleBase_dtor_7ff6ce790bf0;
                    /* WARNING: Could not recover jumptable at 0x7ff6ce722f4f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  return;
}


