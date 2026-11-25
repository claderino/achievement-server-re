// #### module: AchievementLog.cpp   (8 functions) ####

// ===== sub_0A440  AchievementLog_WriteEvents  size=1807 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void AchievementLog_WriteEvents(longlong param_1,ulonglong *param_2,longlong *param_3)

{
  ulonglong *puVar1;
  short sVar2;
  undefined2 uVar3;
  longlong lVar4;
  undefined8 uVar5;
  byte bVar6;
  ulonglong uVar7;
  longlong *plVar8;
  longlong lVar9;
  undefined2 *puVar10;
  undefined2 *puVar11;
  undefined2 *puVar12;
  longlong *plVar13;
  longlong lVar14;
  int line;
  wchar_t *pwVar15;
  wchar_t *pwVar16;
  byte bVar17;
  longlong *plVar18;
  undefined1 auStack_338 [32];
  uint local_318;
  undefined8 local_310;
  undefined8 local_308;
  uint local_300;
  wchar_t *local_2f8;
  undefined2 *local_2f0;
  undefined2 *local_2e8;
  undefined2 *local_2e0;
  uint local_2d8;
  longlong local_2c8;
  ulonglong *local_2c0;
  ulonglong local_2b8;
  ulonglong local_2b0;
  longlong local_2a8;
  longlong *local_2a0;
  longlong *local_298;
  ulonglong local_288;
  ulonglong uStack_280;
  tm local_278;
  wchar_t local_248 [128];
  wchar_t local_148 [128];
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_338;
  local_2c0 = param_2;
  local_2a8 = param_1;
  local_2a0 = param_3;
  if ((*param_3 != 0) && (local_2c8 = *param_3 - (longlong)(int)param_3[3], local_2c8 != 0)) {
    puVar1 = (ulonglong *)(param_1 + 0xa8);
    lVar9 = param_1;
    do {
      lVar14 = local_2c8;
      lVar4 = *(longlong *)(local_2c8 + 0x40);
      local_2e0 = &DAT_7ff6ce753aac;
      plVar18 = *(longlong **)(lVar4 + 8);
      *(undefined4 *)(param_1 + 0xb0) = 0;
      *(undefined2 *)*puVar1 = 0;
      local_2b0 = local_2c0[1];
      local_2b8 = *local_2c0;
      local_2e8 = &DAT_7ff6ce753aac;
      local_2f0 = (undefined2 *)CONCAT44(local_2f0._4_4_,(uint)(ushort)(local_2b0 >> 0x30));
      local_318 = (uint)(local_2b8 >> 0x10) & 0xffff;
      local_300 = (uint)(ushort)(local_2b0 >> 0x10);
      plVar13 = plVar18 + 0x3c;
      local_298 = plVar13;
      local_2f8._0_4_ = (uint)(ushort)(local_2b0 >> 0x20);
      local_308._0_4_ = (uint)(ushort)local_2b0;
      local_310._0_4_ = (uint)(ushort)(local_2b8 >> 0x30);
      Session_FormatWide(local_148,0x80,L"%04d/%02d/%02d-%02d:%02d:%02d.%03d%s%s",local_2b8 & 0xffff
                        );
      _localtime64_s(&local_278,(__time64_t *)(lVar14 + 0x18));
      local_2e8 = &DAT_7ff6ce753aac;
      local_2f0 = &DAT_7ff6ce753aac;
      local_2f8 = (wchar_t *)CONCAT44(local_2f8._4_4_,local_278.tm_sec);
      local_318 = local_278.tm_mon + 1;
      local_300 = local_278.tm_min;
      local_308 = CONCAT44(local_308._4_4_,local_278.tm_hour);
      local_310 = CONCAT44(local_310._4_4_,local_278.tm_mday);
      Session_FormatWide(local_248,0x80,L"%04d/%02d/%02d-%02d:%02d:%02d%s%s",
                         (ulonglong)(local_278.tm_year + 0x76c));
      *(longlong *)(lVar9 + 0x90) = *(longlong *)(lVar9 + 0x90) + 1;
      local_300 = (uint)*(short *)(lVar14 + 0x3a);
      local_318 = (uint)*(short *)(lVar4 + 0x20);
      local_2f8 = local_248;
      pwVar16 = local_148;
      local_308 = *(undefined8 *)(lVar14 + 0x28);
      local_310 = *(ulonglong *)(lVar14 + 0x20);
      uVar7 = StringBuilder_AppendFormat
                        (puVar1,L"%I64d,%s,%d,%I64d,%I64d,%d,%s",*(undefined8 *)(lVar9 + 0x90),
                         pwVar16);
      bVar17 = (byte)uVar7 & 1;
      if (plVar18 != plVar13) {
        do {
          lVar9 = *plVar18;
          if (lVar9 == 0) {
            if ((*puVar1 == 0) || (*(int *)(param_1 + 0xb4) + -1 <= *(int *)(param_1 + 0xb0))) {
LAB_7ff6ce70a9a0:
              bVar6 = 0;
              pwVar15 = pwVar16;
            }
            else {
              *(undefined2 *)(*puVar1 + (longlong)*(int *)(param_1 + 0xb0) * 2) = 0x2c;
              *(int *)(param_1 + 0xb0) = *(int *)(param_1 + 0xb0) + 1;
              *(undefined2 *)(*puVar1 + (longlong)*(int *)(param_1 + 0xb0) * 2) = 0;
              bVar6 = 1;
              pwVar15 = pwVar16;
            }
            goto LAB_7ff6ce70a9a2;
          }
          switch(*(undefined4 *)(lVar9 + 8)) {
          case 0:
            uVar7 = StringBuilder_AppendFormat
                              (puVar1,L",%d",
                               (ulonglong)(uint)(int)*(char *)(*(int *)(lVar9 + 0x10) + lVar14),
                               pwVar16);
            bVar6 = (byte)uVar7;
            pwVar15 = pwVar16;
            break;
          case 1:
            uVar7 = StringBuilder_AppendFormat
                              (puVar1,L",%d",
                               (ulonglong)(uint)(int)*(short *)(*(int *)(lVar9 + 0x10) + lVar14),
                               pwVar16);
            bVar6 = (byte)uVar7;
            pwVar15 = pwVar16;
            break;
          case 2:
            uVar7 = StringBuilder_AppendFormat
                              (puVar1,L",%d",(ulonglong)*(uint *)(*(int *)(lVar9 + 0x10) + lVar14),
                               pwVar16);
            bVar6 = (byte)uVar7;
            pwVar15 = pwVar16;
            break;
          case 3:
            pwVar15 = *(wchar_t **)(*(int *)(lVar9 + 0x10) + lVar14);
            if (((pwVar15 != (wchar_t *)0x0) && (0x27 < *(int *)(lVar9 + 0xc))) &&
               (*(int *)(lVar9 + 0xc) < 0x3c)) {
              switch(*(undefined4 *)(lVar9 + 0x1c)) {
              case 7:
                plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x2c0);
                break;
              default:
                goto switchD_7ff6ce70a775_caseD_8;
              case 10:
                plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x3e0);
                break;
              case 0xb:
                plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x440);
                break;
              case 0xc:
                plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x4a0);
                break;
              case 0xd:
                plVar8 = (longlong *)
                         (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0xe80) + 0x60))
                                   (*(longlong **)(DAT_7ff6ce7b77c8 + 0xe80),
                                    (ulonglong)pwVar15 & 0xffff);
                if (plVar8 == (longlong *)0x0) goto switchD_7ff6ce70a775_caseD_8;
                lVar9 = *plVar8;
                goto LAB_7ff6ce70a81b;
              case 0xe:
                plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x560);
                break;
              case 0x13:
                plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x740);
                break;
              case 0x15:
                plVar8 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x800);
              }
              lVar9 = (**(code **)(*plVar8 + 0x70))(plVar8,pwVar15);
              if (lVar9 != 0) {
LAB_7ff6ce70a81b:
                if (*(longlong *)(lVar9 + 0x10) != 0) {
                  uVar7 = StringBuilder_AppendFormat
                                    (puVar1,L",%s[%I64d]",*(longlong *)(lVar9 + 0x10),pwVar15);
                  bVar6 = (byte)uVar7;
                  break;
                }
              }
            }
switchD_7ff6ce70a775_caseD_8:
            uVar7 = StringBuilder_AppendFormat(puVar1,L",%I64d",pwVar15,pwVar16);
            bVar6 = (byte)uVar7;
            pwVar15 = pwVar16;
            break;
          case 4:
            uVar5 = *(undefined8 *)((longlong)*(int *)(lVar9 + 0x10) + 8 + lVar14);
            uVar7 = *(ulonglong *)(*(int *)(lVar9 + 0x10) + lVar14);
            local_2d8 = (uint)(byte)((ulonglong)uVar5 >> 0x38);
            local_2e0 = (undefined2 *)
                        CONCAT44(local_2e0._4_4_,(uint)(byte)((ulonglong)uVar5 >> 0x30));
            local_2e8 = (undefined2 *)
                        CONCAT44(local_2e8._4_4_,(uint)(byte)((ulonglong)uVar5 >> 0x28));
            local_2f0 = (undefined2 *)
                        CONCAT44(local_2f0._4_4_,(uint)(byte)((ulonglong)uVar5 >> 0x20));
            local_2f8 = (wchar_t *)CONCAT44(local_2f8._4_4_,(uint)(byte)((ulonglong)uVar5 >> 0x18));
            local_300 = (uint)(byte)((ulonglong)uVar5 >> 0x10);
            local_308 = CONCAT44(local_308._4_4_,(uint)(byte)((ulonglong)uVar5 >> 8));
            local_310 = CONCAT44(local_310._4_4_,(int)uVar5) & 0xffffffff000000ff;
            local_318 = (uint)(ushort)(uVar7 >> 0x30);
            pwVar15 = (wchar_t *)(uVar7 >> 0x20 & 0xffff);
            uVar7 = StringBuilder_AppendFormat
                              (puVar1,L",%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X",
                               uVar7 & 0xffffffff,pwVar15);
            bVar6 = (byte)uVar7;
            plVar13 = local_298;
            lVar14 = local_2c8;
            break;
          case 5:
            if ((*puVar1 == 0) || (*(int *)(param_1 + 0xb4) + -1 <= *(int *)(param_1 + 0xb0))) {
              bVar6 = 0;
            }
            else {
              *(undefined2 *)(*puVar1 + (longlong)*(int *)(param_1 + 0xb0) * 2) = 0x2c;
              *(int *)(param_1 + 0xb0) = *(int *)(param_1 + 0xb0) + 1;
              *(undefined2 *)(*puVar1 + (longlong)*(int *)(param_1 + 0xb0) * 2) = 0;
              bVar6 = 1;
            }
            bVar17 = bVar17 & bVar6;
            puVar11 = *(undefined2 **)(*(int *)(lVar9 + 0x10) + lVar14);
            sVar2 = *(short *)(*(int *)(lVar9 + 0x14) + lVar14);
            if ((*puVar1 == 0) ||
               (pwVar16 = (wchar_t *)(longlong)*(int *)(param_1 + 0xb0),
               *(int *)(param_1 + 0xb4) + -1 <= *(int *)(param_1 + 0xb0) + (int)sVar2))
            goto LAB_7ff6ce70a9a0;
            puVar10 = puVar11 + sVar2;
            puVar12 = (undefined2 *)(*puVar1 + (longlong)pwVar16 * 2);
            for (; puVar11 != puVar10; puVar11 = puVar11 + 1) {
              *puVar12 = *puVar11;
              puVar12 = puVar12 + 1;
            }
            *puVar12 = 0;
            *(int *)(param_1 + 0xb0) = *(int *)(param_1 + 0xb0) + (int)sVar2;
            bVar6 = 1;
            pwVar15 = pwVar16;
            break;
          default:
            goto switchD_7ff6ce70a6da_default;
          }
LAB_7ff6ce70a9a2:
          bVar17 = bVar17 & bVar6;
          pwVar16 = pwVar15;
switchD_7ff6ce70a6da_default:
          plVar18 = plVar18 + 1;
        } while (plVar18 != plVar13);
        lVar9 = local_2a8;
      }
      if ((*puVar1 == 0) || (*(int *)(param_1 + 0xb4) + -1 <= *(int *)(param_1 + 0xb0) + 2)) {
        bVar6 = 0;
      }
      else {
        puVar10 = &DAT_7ff6ce779184;
        puVar11 = (undefined2 *)(*puVar1 + (longlong)*(int *)(param_1 + 0xb0) * 2);
        do {
          uVar3 = *puVar10;
          puVar10 = puVar10 + 1;
          puVar12 = puVar11 + 1;
          *puVar11 = uVar3;
          puVar11 = puVar12;
        } while (puVar10 != (undefined2 *)&DAT_7ff6ce779188);
        *puVar12 = 0;
        *(int *)(param_1 + 0xb0) = *(int *)(param_1 + 0xb0) + 2;
        bVar6 = 1;
        lVar9 = local_2a8;
      }
      if ((bVar17 & bVar6) == 0) {
        pwVar16 = L"[achievement-log], write to line failed; invalid length, event-id:%d";
        line = 0x15a;
LAB_7ff6ce70aaa7:
        local_318 = (uint)*(short *)(lVar14 + 0x38);
        LogWrite(0,(ushort *)L"AchievementLog.cpp",line,(ushort *)pwVar16);
      }
      else {
        uVar7 = StringBuilder_AppendMultiByte
                          ((ulonglong *)(lVar9 + 0xc0),*(UINT *)(lVar9 + 0xa0),(LPCWSTR)*puVar1,
                           *(int *)(lVar9 + 0xb0));
        if ((char)uVar7 == '\0') {
          local_288 = *local_2c0;
          uStack_280 = local_2c0[1];
          AchievementLog_FlushFile(lVar9,(short *)&local_288);
          uVar7 = StringBuilder_AppendMultiByte
                            ((ulonglong *)(lVar9 + 0xc0),*(UINT *)(lVar9 + 0xa0),(LPCWSTR)*puVar1,
                             *(int *)(lVar9 + 0xb0));
          if ((char)uVar7 == '\0') {
            pwVar16 = L"[achievement-log], write to buffer failed; invalid length, event-id:%d";
            line = 0x162;
            goto LAB_7ff6ce70aaa7;
          }
        }
      }
      lVar4 = *(longlong *)(lVar14 + ((longlong)*(int *)((longlong)local_2a0 + 0x14) + 5) * 0x10);
    } while ((lVar4 != 0) && (local_2c8 = lVar4 - (int)local_2a0[3], local_2c8 != 0));
  }
  AchievementEventList_Clear(local_2a0);
  return;
}



// ===== sub_0ABB0  AchievementLog_Format  size=43 =====

void AchievementLog_Format(wchar_t *param_1,wchar_t *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  vswprintf_s(param_1,0x104,param_2,(va_list)&local_res18);
  return;
}



// ===== sub_0ABE0  RepeatPacketDecomposer_Reset  size=14 =====

void RepeatPacketDecomposer_Reset(longlong param_1)

{
  *(undefined4 *)(param_1 + 0x34) = 0xffffffff;
  *(undefined8 *)(param_1 + 0x14) = 0;
  return;
}



// ===== sub_0ABF0  AchievementGameChannel_GetClusterId  size=6 =====

longlong AchievementGameChannel_GetClusterId(longlong param_1)

{
  return (longlong)*(short *)(param_1 + 0x28);
}



// ===== sub_0AC00  AchievementManageChannel_GetSessionId  size=5 =====

undefined8 AchievementManageChannel_GetSessionId(longlong param_1)

{
  return *(undefined8 *)(param_1 + 0x28);
}



// ===== sub_0AC10  AchievementManageChannel_Construct  size=23 =====

undefined8 * AchievementManageChannel_Construct(undefined8 *param_1)

{
  Channel_dtor(param_1);
  return param_1;
}



// ===== sub_0AC30  AchievementdFlushTimer_GetType  size=6 =====

undefined8 AchievementdFlushTimer_GetType(void)

{
  return 3;
}



// ===== sub_0AC40  AchievementdFlushTimer_GetEventId  size=6 =====

undefined8 AchievementdFlushTimer_GetEventId(void)

{
  return 0x83;
}


