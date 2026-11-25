// #### module: AchievementDB.cpp   (13 functions) ####

// ===== sub_02D70  AchievementDB_LoadRegisters  size=1920 =====

ulonglong AchievementDB_LoadRegisters
                    (ulonglong param_1,wchar_t *param_2,wchar_t *param_3,wchar_t *param_4,
                    char param_5,ushort param_6,ulonglong *param_7)

{
  longlong *plVar1;
  undefined2 uVar2;
  short sVar3;
  uint *puVar4;
  ulonglong extraout_RAX;
  undefined8 uVar5;
  longlong *plVar6;
  longlong lVar7;
  ulonglong uVar8;
  wchar_t *pwVar9;
  wchar_t *pwVar10;
  undefined8 uVar11;
  undefined4 uVar14;
  undefined8 uVar12;
  undefined8 *puVar13;
  undefined8 in_stack_ffffffffffffff08;
  undefined4 uVar15;
  undefined4 uVar16;
  int iVar17;
  undefined8 *puVar18;
  short local_c8 [2];
  short local_c4 [2];
  int local_c0;
  undefined8 local_b8;
  undefined8 local_b0;
  longlong local_a8;
  undefined8 local_a0;
  undefined2 local_98;
  short local_96;
  undefined1 local_94;
  char local_93;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  uint *local_68;
  undefined4 local_60;
  undefined8 local_58;
  
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff08 >> 0x20);
  local_58 = 0xfffffffffffffffe;
  local_60 = 10;
  puVar4 = Db_GetTransaction(1,param_2,param_3,param_4);
  local_68 = puVar4;
  if (puVar4 == (uint *)0x0) {
    LogWrite(0,(ushort *)L"AchievementDB.cpp",0x1c,
             (ushort *)L"[achievement-db], get transaction failed, query:%s, pcdbid:0x%I64x",
             L"{? = CALL dbo.usp_LoadRegisters(?)}",param_2);
    uVar8 = extraout_RAX;
    goto LAB_7ff6ce7034da;
  }
  local_60 = 0;
  uVar11 = 0;
  uVar5 = 0;
  SQLSetStmtAttrW(*(undefined8 *)(puVar4 + 4),0);
  uVar2 = DbTransaction_Prepare
                    ((longlong)puVar4,L"{? = CALL dbo.usp_LoadRegisters(?)}",uVar5,uVar11);
  if ((char)uVar2 == '\0') {
    LogWrite(0,(ushort *)L"AchievementDB.cpp",0x22,
             (ushort *)L"[achievement-db], failed to prepare sql, query:%s, pcdbid:0x%I64x",
             L"{? = CALL dbo.usp_LoadRegisters(?)}",param_2);
  }
  else {
    local_c0 = 0;
    local_70 = 0;
    local_78 = 0;
    local_88 = 0;
    local_90 = 0;
    local_80 = 0;
    puVar18 = &local_70;
    uVar16 = 4;
    uVar14 = 0;
    uVar5 = DbTransaction_BindParam((longlong)puVar4,1,4);
    if ((char)uVar5 == '\0') {
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x34,
               (ushort *)
               L"[achievement-db], bind failed(retValue), query:%s, db-error-code:%d, pcdbid:0x%I64x"
               ,L"{? = CALL dbo.usp_LoadRegisters(?)}",CONCAT44(uVar14,local_c0),param_2,uVar16,
               puVar18);
    }
    else {
      puVar18 = &local_78;
      iVar17 = -0x19;
      uVar8 = CONCAT44(uVar15,0xfffffffb);
      uVar12 = 0;
      uVar11 = 0;
      uVar5 = DbTransaction_BindParam((longlong)puVar4,2,1);
      if ((char)uVar5 == '\0') {
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x39,
                 (ushort *)
                 L"[achievement-db], bind failed(pcdbid), query:%s, db-error-code:%d, pcdbid:0x%I64x"
                 ,L"{? = CALL dbo.usp_LoadRegisters(?)}",
                 CONCAT44((int)((ulonglong)uVar12 >> 0x20),local_c0),param_2);
      }
      else {
        if (*(longlong *)(puVar4 + 4) == 0) {
          LogWrite(0,(ushort *)L"source\\Db.cpp",0x11e,
                   (ushort *)L"DbTransaction::BindCol(), Not initialized",uVar11,uVar12);
          uVar15 = (undefined4)((ulonglong)uVar12 >> 0x20);
        }
        else {
          local_88 = 0xfffffffffffffffd;
          puVar13 = &local_88;
          sVar3 = SQLBindCol(*(undefined8 *)(puVar4 + 4),1,0xfffffff1,local_c8,0,puVar13,uVar8,
                             iVar17,puVar18);
          uVar15 = (undefined4)((ulonglong)puVar13 >> 0x20);
          if ((sVar3 == 0) || (sVar3 == 1)) {
            *(undefined1 *)(puVar4 + 6) = 1;
            if (*(longlong *)(puVar4 + 4) == 0) {
              LogWrite(0,(ushort *)L"source\\Db.cpp",0x11e,
                       (ushort *)L"DbTransaction::BindCol(), Not initialized");
            }
            else {
              local_90 = 0xfffffffffffffffd;
              puVar13 = &local_90;
              sVar3 = SQLBindCol(*(undefined8 *)(puVar4 + 4),2,0xfffffff1,local_c4,0,puVar13,uVar8,
                                 iVar17,puVar18);
              uVar15 = (undefined4)((ulonglong)puVar13 >> 0x20);
              if ((sVar3 == 0) || (sVar3 == 1)) {
                *(undefined1 *)(puVar4 + 6) = 1;
                if (*(longlong *)(puVar4 + 4) == 0) {
                  LogWrite(0,(ushort *)L"source\\Db.cpp",0x11e,
                           (ushort *)L"DbTransaction::BindCol(), Not initialized");
                }
                else {
                  local_80 = 0xfffffffffffffffd;
                  uVar5 = 3;
                  uVar11 = 0xffffffe7;
                  uVar15 = (undefined4)((ulonglong)&local_80 >> 0x20);
                  pwVar10 = (wchar_t *)&local_b8;
                  sVar3 = SQLBindCol(*(undefined8 *)(puVar4 + 4));
                  if ((sVar3 == 0) || (sVar3 == 1)) {
                    *(undefined1 *)(puVar4 + 6) = 1;
                    uVar2 = DbTransaction_Execute((longlong)puVar4,uVar5,uVar11,pwVar10);
                    if ((char)uVar2 == '\0') {
                      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x4f,
                               (ushort *)
                               L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x"
                               ,L"{? = CALL dbo.usp_LoadRegisters(?)}",CONCAT44(uVar15,local_c0),
                               param_2);
                    }
                    else if (local_c0 == 0) {
                      pwVar9 = (wchar_t *)(ulonglong)param_6;
                      plVar6 = (longlong *)
                               AchievementGameChannel_FindByCluster
                                         (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758),param_6)
                      ;
                      plVar1 = *(longlong **)(DAT_7ff6ce7b77c8 + 0xe0);
                      while( true ) {
                        local_b8 = 0;
                        local_c8[0] = 0;
                        local_c4[0] = local_c8[0];
                        uVar5 = DbTransaction_Fetch((longlong)puVar4,pwVar9,uVar11,pwVar10);
                        if ((int)uVar5 == -1) break;
                        if ((int)uVar5 == 0) {
                          if (plVar6 != (longlong *)0x0) {
                            RefCnt_Release(plVar6,L"AchievementSessionHandler.cpp",0x217);
                          }
                          SQLSetStmtAttrW(*(undefined8 *)(puVar4 + 4),0,0,0);
                          uVar5 = Db_ReleaseTransaction(puVar4);
                          return CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
                        }
                        local_b0._0_3_ = CONCAT12(param_5,local_c8[0]);
                        local_b0 = (ulonglong)(uint3)local_b0;
                        lVar7 = (**(code **)(*plVar1 + 0x70))(plVar1,local_b0);
                        if (lVar7 == 0) {
                          local_b0._0_3_ = (uint3)(ushort)local_b0;
                          lVar7 = (**(code **)(*plVar1 + 0x70))(plVar1,local_b0);
                          if (lVar7 != 0) goto LAB_7ff6ce70330b;
                          iVar17 = (int)local_c8[0];
                          puVar18 = (undefined8 *)
                                    CONCAT44((int)((ulonglong)puVar18 >> 0x20),(int)local_c4[0]);
                          uVar8 = CONCAT44((int)(uVar8 >> 0x20),(int)param_5);
                          pwVar10 = 
                          L"[achievement-db], cannot load achievement record; no data record, query:%s, pcdbid:0x%I64x, pc-job:%d, register-id:%d, register-version:%d, register-value:%I64d"
                          ;
                          uVar11 = 0x80;
                          pwVar9 = L"AchievementDB.cpp";
                          LogWrite(0,(ushort *)L"AchievementDB.cpp",0x80,
                                   (ushort *)
                                   L"[achievement-db], cannot load achievement record; no data record, query:%s, pcdbid:0x%I64x, pc-job:%d, register-id:%d, register-version:%d, register-value:%I64d"
                                   ,L"{? = CALL dbo.usp_LoadRegisters(?)}",param_2,uVar8,iVar17,
                                   puVar18,local_b8);
                        }
                        else {
LAB_7ff6ce70330b:
                          sVar3 = *(short *)(lVar7 + 0x18);
                          if (sVar3 == local_c4[0]) {
                            local_a0 = local_b8;
                            local_98 = *(undefined2 *)(lVar7 + 8);
                            local_94 = 0;
                            local_96 = sVar3;
                          }
                          else {
                            iVar17 = (int)local_c4[0];
                            puVar18 = (undefined8 *)
                                      CONCAT44((int)((ulonglong)puVar18 >> 0x20),(int)sVar3);
                            uVar8 = CONCAT44((int)(uVar8 >> 0x20),(int)local_c8[0]);
                            pwVar10 = 
                            L"[achievement-db], reset achievement register; invalid version, query:%s, pcdbid:0x%I64x, register-id:%d, old-register-version:%d, new-register-version:%d, old-register-value:%I64d"
                            ;
                            uVar11 = 0x8c;
                            LogWrite(1,(ushort *)L"AchievementDB.cpp",0x8c,
                                     (ushort *)
                                     L"[achievement-db], reset achievement register; invalid version, query:%s, pcdbid:0x%I64x, register-id:%d, old-register-version:%d, new-register-version:%d, old-register-value:%I64d"
                                     ,L"{? = CALL dbo.usp_LoadRegisters(?)}",param_2,uVar8,iVar17,
                                     puVar18,local_b8);
                            if (plVar6 != (longlong *)0x0) {
                              iVar17 = (int)local_c8[0];
                              puVar18 = (undefined8 *)
                                        CONCAT44((int)((ulonglong)puVar18 >> 0x20),(int)local_c4[0])
                              ;
                              uVar11 = 0xb;
                              pwVar10 = param_4;
                              uVar8 = param_1;
                              FUN_7ff6ce725d60(plVar6,"hsqqqhhhqq",0xb,param_4);
                            }
                            local_a0 = 0;
                            local_98 = *(undefined2 *)(lVar7 + 8);
                            local_96 = *(short *)(lVar7 + 0x18);
                            local_94 = 2;
                          }
                          local_93 = *(char *)(lVar7 + 0x23);
                          if (local_93 == '\0') {
                            if (*(char *)(lVar7 + 0x20) == '\x01') {
                              local_93 = '\x01';
                            }
                          }
                          pwVar9 = (wchar_t *)&local_a8;
                          local_a8 = lVar7;
                          Vector_PushBack24(param_7,(undefined8 *)pwVar9);
                        }
                      }
                      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x6c,
                               (ushort *)
                               L"[achievement-db], failed to fetch, query:%s, pcdbid:0x%I64x",
                               L"{? = CALL dbo.usp_LoadRegisters(?)}",param_2,uVar8,iVar17,puVar18);
                      if (plVar6 != (longlong *)0x0) {
                        RefCnt_Release(plVar6,L"AchievementSessionHandler.cpp",0x217);
                      }
                    }
                    else {
                      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x54,
                               (ushort *)
                               L"[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x"
                               ,L"{? = CALL dbo.usp_LoadRegisters(?)}",CONCAT44(uVar15,local_c0),
                               param_2);
                    }
                    goto LAB_7ff6ce7034bb;
                  }
                  uVar15 = 0;
                  DbTransaction_LogError
                            ((longlong)puVar4,L"SQLBindCol(%d, %d, %d, %p, %p)",3,0xffffffe7);
                }
                LogWrite(0,(ushort *)L"AchievementDB.cpp",0x4a,
                         (ushort *)
                         L"[achievement-db], bind failed(register-value), query:%s, db-error-code:%d"
                         ,L"{? = CALL dbo.usp_LoadRegisters(?)}",CONCAT44(uVar15,local_c0),param_2);
                goto LAB_7ff6ce7034bb;
              }
              uVar15 = 0;
              DbTransaction_LogError
                        ((longlong)puVar4,L"SQLBindCol(%d, %d, %d, %p, %p)",2,0xfffffff1);
            }
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x45,
                     (ushort *)
                     L"[achievement-db], bind failed(register-version), query:%s, db-error-code:%d",
                     L"{? = CALL dbo.usp_LoadRegisters(?)}",CONCAT44(uVar15,local_c0),param_2);
            goto LAB_7ff6ce7034bb;
          }
          uVar15 = 0;
          DbTransaction_LogError((longlong)puVar4,L"SQLBindCol(%d, %d, %d, %p, %p)",1,0xfffffff1);
        }
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x40,
                 (ushort *)
                 L"[achievement-db], bind failed(register-id), query:%s, db-error-code:%d, pcdbid:0x%I64x"
                 ,L"{? = CALL dbo.usp_LoadRegisters(?)}",CONCAT44(uVar15,local_c0),param_2);
      }
    }
  }
LAB_7ff6ce7034bb:
  SQLSetStmtAttrW(*(undefined8 *)(puVar4 + 4),0,0,0);
  uVar8 = Db_ReleaseTransaction(puVar4);
LAB_7ff6ce7034da:
  return uVar8 & 0xffffffffffffff00;
}



// ===== sub_034F0  AchievementDB_LoadCompleted  size=2003 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong AchievementDB_LoadCompleted
                    (undefined8 *param_1,undefined8 param_2,wchar_t *param_3,ulonglong *param_4)

{
  longlong *plVar1;
  undefined2 uVar2;
  short sVar3;
  uint *puVar4;
  ulonglong extraout_RAX;
  undefined8 uVar5;
  undefined8 uVar6;
  longlong lVar7;
  ulonglong uVar8;
  wchar_t *pwVar9;
  wchar_t *pwVar10;
  undefined1 auStack_168 [32];
  wchar_t *local_148;
  undefined8 *local_140;
  undefined8 *local_138;
  int local_130;
  undefined8 *local_128;
  short local_118 [2];
  short local_114 [2];
  int local_110;
  undefined8 *local_108;
  wchar_t local_100 [4];
  undefined8 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  undefined8 local_d8;
  longlong local_d0;
  __time64_t local_c8;
  undefined2 local_c0;
  wchar_t local_be;
  uint local_bc;
  undefined1 local_b8;
  wchar_t *local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  uint *local_98;
  undefined4 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  tm local_70;
  ulonglong local_48;
  
  local_88 = 0xfffffffffffffffe;
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_168;
  local_90 = 10;
  local_108 = param_1;
  local_b0 = param_3;
  puVar4 = Db_GetTransaction(1,param_2,param_3,param_4);
  local_98 = puVar4;
  if (puVar4 == (uint *)0x0) {
    local_140 = local_108;
    local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
    LogWrite(0,(ushort *)L"AchievementDB.cpp",0xa6,
             (ushort *)L"[achievement-db], get transaction failed, query:%s, pcdbid:0x%I64x");
    uVar8 = extraout_RAX;
    goto LAB_7ff6ce703c9f;
  }
  local_90 = 0;
  uVar6 = 0;
  uVar5 = 0;
  SQLSetStmtAttrW(*(undefined8 *)(puVar4 + 4),0);
  uVar2 = DbTransaction_Prepare((longlong)puVar4,L"{? = CALL dbo.usp_LoadCompleted(?)}",uVar5,uVar6)
  ;
  if ((char)uVar2 == '\0') {
    local_140 = local_108;
    local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
    LogWrite(0,(ushort *)L"AchievementDB.cpp",0xac,
             (ushort *)L"[achievement-db], failed to prepare sql, query:%s, pcdbid:0x%I64x");
  }
  else {
    local_110 = 0;
    local_a0 = 0;
    local_a8 = 0;
    local_e8 = 0;
    local_d8 = 0;
    local_f0 = 0;
    local_e0 = 0;
    local_128 = &local_a0;
    local_130 = 4;
    local_138._0_4_ = 4;
    local_140 = (undefined8 *)0x0;
    local_148 = (wchar_t *)0x0;
    uVar5 = DbTransaction_BindParam((longlong)puVar4,1,4);
    if ((char)uVar5 == '\0') {
      local_138 = local_108;
      local_140 = (undefined8 *)CONCAT44(local_140._4_4_,local_110);
      local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0xc1,
               (ushort *)
               L"[achievement-db], bind failed(retValue), query:%s, db-error-code:%d, pcdbid:0x%I64x"
              );
    }
    else {
      local_128 = &local_a8;
      local_130 = -0x19;
      local_138 = (undefined8 *)CONCAT44(local_138._4_4_,0xfffffffb);
      local_140 = (undefined8 *)0x0;
      local_148 = (wchar_t *)0x0;
      uVar5 = DbTransaction_BindParam((longlong)puVar4,2,1);
      if ((char)uVar5 == '\0') {
        local_138 = local_108;
        local_140 = (undefined8 *)CONCAT44(local_140._4_4_,local_110);
        local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0xc6,
                 (ushort *)
                 L"[achievement-db], bind failed(pcdbid), query:%s, db-error-code:%d, pcdbid:0x%I64x"
                );
      }
      else {
        if (*(longlong *)(puVar4 + 4) == 0) {
          LogWrite(0,(ushort *)L"source\\Db.cpp",0x11e,
                   (ushort *)L"DbTransaction::BindCol(), Not initialized");
        }
        else {
          local_e8 = 0xfffffffffffffffd;
          local_140 = &local_e8;
          local_148 = (wchar_t *)0x0;
          sVar3 = SQLBindCol(*(undefined8 *)(puVar4 + 4),1,0xfffffff1,local_118);
          if ((sVar3 == 0) || (sVar3 == 1)) {
            *(undefined1 *)(puVar4 + 6) = 1;
            if (*(longlong *)(puVar4 + 4) == 0) {
              LogWrite(0,(ushort *)L"source\\Db.cpp",0x11e,
                       (ushort *)L"DbTransaction::BindCol(), Not initialized");
            }
            else {
              local_d8 = 0xfffffffffffffffd;
              local_140 = &local_d8;
              local_148 = (wchar_t *)0x0;
              sVar3 = SQLBindCol(*(undefined8 *)(puVar4 + 4),2,0xfffffff1,local_114);
              if ((sVar3 == 0) || (sVar3 == 1)) {
                *(undefined1 *)(puVar4 + 6) = 1;
                if (*(longlong *)(puVar4 + 4) == 0) {
                  LogWrite(0,(ushort *)L"source\\Db.cpp",0x11e,
                           (ushort *)L"DbTransaction::BindCol(), Not initialized");
                }
                else {
                  local_f0 = 0xfffffffffffffffd;
                  local_140 = &local_f0;
                  local_148 = (wchar_t *)0x10;
                  sVar3 = SQLBindCol(*(undefined8 *)(puVar4 + 4),3,0x5d,&local_80);
                  if ((sVar3 == 0) || (sVar3 == 1)) {
                    *(undefined1 *)(puVar4 + 6) = 1;
                    if (*(longlong *)(puVar4 + 4) == 0) {
                      LogWrite(0,(ushort *)L"source\\Db.cpp",0x11e,
                               (ushort *)L"DbTransaction::BindCol(), Not initialized");
                    }
                    else {
                      local_e0 = 0xfffffffffffffffd;
                      pwVar9 = (wchar_t *)0x4;
                      uVar5 = 0xfffffff1;
                      local_140 = &local_e0;
                      local_148 = (wchar_t *)0x2;
                      pwVar10 = local_100;
                      sVar3 = SQLBindCol(*(undefined8 *)(puVar4 + 4));
                      if ((sVar3 == 0) || (sVar3 == 1)) {
                        *(undefined1 *)(puVar4 + 6) = 1;
                        uVar2 = DbTransaction_Execute((longlong)puVar4,pwVar9,uVar5,pwVar10);
                        if ((char)uVar2 == '\0') {
                          local_138 = local_108;
                          local_140 = (undefined8 *)CONCAT44(local_140._4_4_,local_110);
                          local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
                          LogWrite(0,(ushort *)L"AchievementDB.cpp",0xe1,
                                   (ushort *)
                                   L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x"
                                  );
                        }
                        else if (local_110 == 0) {
                          plVar1 = *(longlong **)(DAT_7ff6ce7b77c8 + 0x80);
                          while( true ) {
                            local_118[0] = 0;
                            local_114[0] = 0;
                            local_80 = 0;
                            local_78 = 0;
                            local_70.tm_sec = 0;
                            local_70.tm_min = 0;
                            local_70.tm_hour = 0;
                            local_70.tm_mday = 0;
                            local_70.tm_mon = 0;
                            local_70.tm_year = 0;
                            local_70.tm_wday = 0;
                            local_70.tm_yday = 0;
                            local_70.tm_isdst = 0;
                            uVar6 = DbTransaction_Fetch((longlong)puVar4,pwVar9,uVar5,pwVar10);
                            if ((int)uVar6 == -1) break;
                            if ((int)uVar6 == 0) {
                              SQLSetStmtAttrW(*(undefined8 *)(puVar4 + 4),0,0,0);
                              uVar5 = Db_ReleaseTransaction(puVar4);
                              return CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
                            }
                            local_f8._0_4_ = CONCAT22(local_114[0],local_118[0]);
                            local_f8._0_5_ = CONCAT14((char)param_2,(uint)local_f8);
                            local_f8 = (ulonglong)(uint5)local_f8;
                            lVar7 = (**(code **)(*plVar1 + 0x70))(plVar1,local_f8);
                            if (lVar7 == 0) {
                              local_f8._0_5_ = (uint5)(uint)local_f8;
                              lVar7 = (**(code **)(*plVar1 + 0x70))(plVar1,local_f8);
                              if (lVar7 != 0) goto LAB_7ff6ce703b93;
                              local_130 = (int)local_114[0];
                              local_138 = (undefined8 *)CONCAT44(local_138._4_4_,(int)local_118[0]);
                              local_140 = local_108;
                              local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
                              pwVar10 = 
                              L"[achievement-db], cannot load achievement record; no data record, query:%s, pcdbid:0x%I64x, achievement-id:%d, achievement-step:%d"
                              ;
                              uVar5 = 0x10e;
                              pwVar9 = L"AchievementDB.cpp";
                              LogWrite(0,(ushort *)L"AchievementDB.cpp",0x10e,
                                       (ushort *)
                                       L"[achievement-db], cannot load achievement record; no data record, query:%s, pcdbid:0x%I64x, achievement-id:%d, achievement-step:%d"
                                      );
                            }
                            else {
LAB_7ff6ce703b93:
                              local_70.tm_year = (short)local_80 + -0x76c;
                              local_70.tm_mon = local_80._2_2_ - 1;
                              local_70.tm_mday._0_2_ = local_80._4_2_;
                              local_70.tm_hour = (uint)local_80._6_2_;
                              local_70.tm_mday._2_2_ = 0;
                              local_70._0_8_ =
                                   CONCAT44((int)local_78,(uint)local_78._2_2_) & 0xffffffffffff;
                              local_c8 = _mktime64(&local_70);
                              local_bc = local_bc & 0xffffff00;
                              local_c0 = *(undefined2 *)(lVar7 + 8);
                              local_be = *(wchar_t *)(lVar7 + 10);
                              pwVar9 = (wchar_t *)&local_d0;
                              local_d0 = lVar7;
                              Vector_PushBack24((ulonglong *)local_b0,(undefined8 *)pwVar9);
                              if (L'\0' < local_100[0]) {
                                local_c8 = 0;
                                local_be = local_100[0];
                                local_bc = 0;
                                local_b8 = 0;
                                local_c0 = *(undefined2 *)(lVar7 + 8);
                                pwVar9 = (wchar_t *)&local_d0;
                                local_d0 = lVar7;
                                Vector_PushBack32(param_4,(undefined8 *)pwVar9);
                              }
                            }
                          }
                          local_140 = local_108;
                          local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
                          LogWrite(0,(ushort *)L"AchievementDB.cpp",0xfc,
                                   (ushort *)
                                   L"[achievement-db], failed to fetch, query:%s, pcdbid:0x%I64x");
                        }
                        else {
                          local_138 = local_108;
                          local_140 = (undefined8 *)CONCAT44(local_140._4_4_,local_110);
                          local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
                          LogWrite(0,(ushort *)L"AchievementDB.cpp",0xe6,
                                   (ushort *)
                                   L"[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x"
                                  );
                        }
                        goto LAB_7ff6ce703c80;
                      }
                      local_138 = &local_e0;
                      local_140 = (undefined8 *)&DAT_00000002;
                      local_148 = local_100;
                      DbTransaction_LogError
                                ((longlong)puVar4,L"SQLBindCol(%d, %d, %d, %p, %p)",4,0xfffffff1);
                    }
                    local_138 = local_108;
                    local_140 = (undefined8 *)CONCAT44(local_140._4_4_,local_110);
                    local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
                    LogWrite(0,(ushort *)L"AchievementDB.cpp",0xdc,
                             (ushort *)
                             L"[achievement-db], bind failed(achievement-reward-step), query:%s, db-error-code:%d"
                            );
                    goto LAB_7ff6ce703c80;
                  }
                  local_138 = &local_f0;
                  local_140 = (undefined8 *)0x10;
                  local_148 = (wchar_t *)&local_80;
                  DbTransaction_LogError((longlong)puVar4,L"SQLBindCol(%d, %d, %d, %p, %p)",3,0x5d);
                }
                local_138 = local_108;
                local_140 = (undefined8 *)CONCAT44(local_140._4_4_,local_110);
                local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
                LogWrite(0,(ushort *)L"AchievementDB.cpp",0xd7,
                         (ushort *)
                         L"[achievement-db], bind failed(completed-data), query:%s, db-error-code:%d"
                        );
                goto LAB_7ff6ce703c80;
              }
              local_138 = &local_d8;
              local_140 = (undefined8 *)0x0;
              local_148 = local_114;
              DbTransaction_LogError
                        ((longlong)puVar4,L"SQLBindCol(%d, %d, %d, %p, %p)",2,0xfffffff1);
            }
            local_138 = local_108;
            local_140 = (undefined8 *)CONCAT44(local_140._4_4_,local_110);
            local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0xd2,
                     (ushort *)
                     L"[achievement-db], bind failed(achievement-step), query:%s, db-error-code:%d")
            ;
            goto LAB_7ff6ce703c80;
          }
          local_138 = &local_e8;
          local_140 = (undefined8 *)0x0;
          local_148 = local_118;
          DbTransaction_LogError((longlong)puVar4,L"SQLBindCol(%d, %d, %d, %p, %p)",1,0xfffffff1);
        }
        local_138 = local_108;
        local_140 = (undefined8 *)CONCAT44(local_140._4_4_,local_110);
        local_148 = L"{? = CALL dbo.usp_LoadCompleted(?)}";
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0xcd,
                 (ushort *)
                 L"[achievement-db], bind failed(achievement-id), query:%s, db-error-code:%d, pcdbid:0x%I64x"
                );
      }
    }
  }
LAB_7ff6ce703c80:
  SQLSetStmtAttrW(*(undefined8 *)(puVar4 + 4),0,0,0);
  uVar8 = Db_ReleaseTransaction(puVar4);
LAB_7ff6ce703c9f:
  return uVar8 & 0xffffffffffffff00;
}



// ===== sub_03CD0  AchievementDB_InsertRegisters  size=1297 =====

/* WARNING: Removing unreachable block (ram,0x7ff6ce704119) */

ulonglong AchievementDB_InsertRegisters
                    (undefined8 param_1,ulonglong *param_2,wchar_t *param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined2 uVar2;
  uint *puVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  longlong lVar7;
  int iVar8;
  longlong lVar9;
  undefined8 uVar10;
  wchar_t *pwVar11;
  ulonglong uVar12;
  undefined8 in_stack_ffffffffffffff48;
  undefined8 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  longlong *plVar16;
  longlong local_98 [7];
  uint *local_60;
  undefined4 local_58;
  
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff48 >> 0x20);
  local_98[6] = 0xfffffffffffffffe;
  if (*param_2 == param_2[1]) {
    uVar4 = CONCAT71((int7)(param_2[1] >> 8),1);
  }
  else {
    puVar3 = Db_GetTransaction(1,param_2,param_3,param_4);
    local_58 = 10;
    local_60 = puVar3;
    if (puVar3 == (uint *)0x0) {
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x162,
               (ushort *)L"[achievement-db], get transaction failed, query:%s, pcdbid:0x%I64x",
               L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}",param_1);
      plVar1 = (longlong *)param_2[1];
      for (plVar16 = (longlong *)*param_2; plVar16 != plVar1; plVar16 = plVar16 + 1) {
        *(undefined1 *)(*plVar16 + 0x14) = 1;
      }
      uVar4 = (ulonglong)plVar1 & 0xffffffffffffff00;
    }
    else {
      uVar2 = DbTransaction_Prepare
                        ((longlong)puVar3,L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}",param_3,
                         param_4);
      if ((char)uVar2 == '\0') {
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x169,
                 (ushort *)L"[achievement-db], failed to prepare sql, query:%s, pcdbid:0x%I64x",
                 L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}",param_1);
        plVar1 = (longlong *)param_2[1];
        for (plVar16 = (longlong *)*param_2; plVar16 != plVar1; plVar16 = plVar16 + 1) {
          *(undefined1 *)(*plVar16 + 0x14) = 1;
        }
        uVar4 = Db_ReleaseTransaction(puVar3);
        uVar4 = uVar4 & 0xffffffffffffff00;
      }
      else {
        local_98[0] = 0;
        local_98[1] = 0;
        local_98[2] = 0;
        local_98[3] = 0;
        local_98[4] = 0;
        local_98[5] = 0;
        plVar16 = local_98 + 1;
        uVar14 = 4;
        uVar10 = CONCAT44(uVar15,4);
        uVar5 = DbTransaction_BindParam((longlong)puVar3,1,4);
        if ((char)uVar5 == '\0') {
          LogWrite(0,(ushort *)L"AchievementDB.cpp",0x179,
                   (ushort *)L"[achievement-db], bind failed(retValue), query:%s, pcdbid:0x%I64x",
                   L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}",param_1,uVar10,uVar14,plVar16);
          uVar4 = Db_ReleaseTransaction(puVar3);
          uVar4 = uVar4 & 0xffffffffffffff00;
        }
        else {
          plVar16 = local_98 + 2;
          uVar15 = 0xffffffe7;
          uVar10 = CONCAT44((int)((ulonglong)uVar10 >> 0x20),0xfffffffb);
          uVar5 = DbTransaction_BindParam((longlong)puVar3,2,1);
          if ((char)uVar5 == '\0') {
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x17e,
                     (ushort *)L"[achievement-db], bind failed(pcdbid), query:%s, pcdbid:0x%I64x",
                     L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}",param_1,uVar10,uVar15,plVar16);
            uVar4 = Db_ReleaseTransaction(puVar3);
            uVar4 = uVar4 & 0xffffffffffffff00;
          }
          else {
            plVar16 = local_98 + 3;
            uVar15 = 0xfffffff1;
            uVar10 = CONCAT44((int)((ulonglong)uVar10 >> 0x20),5);
            uVar5 = DbTransaction_BindParam((longlong)puVar3,3,1);
            if ((char)uVar5 == '\0') {
              LogWrite(0,(ushort *)L"AchievementDB.cpp",0x183,
                       (ushort *)L"[achievement-db], bind failed(id), query:%s, pcdbid:0x%I64x",
                       L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}",param_1,uVar10,uVar15,plVar16);
              uVar4 = Db_ReleaseTransaction(puVar3);
              uVar4 = uVar4 & 0xffffffffffffff00;
            }
            else {
              plVar16 = local_98 + 4;
              uVar15 = 0xfffffff1;
              uVar10 = CONCAT44((int)((ulonglong)uVar10 >> 0x20),5);
              uVar5 = DbTransaction_BindParam((longlong)puVar3,4,1);
              if ((char)uVar5 == '\0') {
                LogWrite(0,(ushort *)L"AchievementDB.cpp",0x188,
                         (ushort *)
                         L"[achievement-db], bind failed(version), query:%s, pcdbid:0x%I64x",
                         L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}",param_1,uVar10,uVar15,plVar16
                        );
                uVar4 = Db_ReleaseTransaction(puVar3);
                uVar4 = uVar4 & 0xffffffffffffff00;
              }
              else {
                plVar16 = local_98 + 5;
                uVar15 = 0xffffffe7;
                uVar13 = CONCAT44((int)((ulonglong)uVar10 >> 0x20),0xfffffffb);
                uVar12 = 0;
                pwVar11 = (wchar_t *)local_98;
                uVar6 = 5;
                uVar10 = 1;
                uVar5 = DbTransaction_BindParam((longlong)puVar3,5,1);
                if ((char)uVar5 == '\0') {
                  LogWrite(0,(ushort *)L"AchievementDB.cpp",0x18d,
                           (ushort *)
                           L"[achievement-db], bind failed(value), query:%s, pcdbid:0x%I64x",
                           L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}",param_1,uVar13,uVar15,
                           plVar16);
                  uVar4 = Db_ReleaseTransaction(puVar3);
                  uVar4 = uVar4 & 0xffffffffffffff00;
                }
                else {
                  uVar4 = 1;
                  iVar8 = 0;
                  if ((longlong)(param_2[1] - *param_2) >> 3 != 0) {
                    lVar9 = 0;
                    do {
                      plVar1 = *(longlong **)(lVar9 + *param_2);
                      if (*(char *)(*plVar1 + 0x21) == '\0') {
LAB_7ff6ce70419f:
                        iVar8 = iVar8 + 1;
                        lVar9 = lVar9 + 8;
                      }
                      else {
                        local_98[0] = plVar1[1];
                        local_98[1] = 0;
                        local_98[2] = 0;
                        local_98[3] = 0;
                        local_98[4] = 0;
                        local_98[5] = 0;
                        uVar2 = DbTransaction_Execute((longlong)puVar3,uVar6,uVar10,pwVar11);
                        if ((char)uVar2 != '\0') {
                          uVar10 = 0;
                          goto LAB_7ff6ce70419f;
                        }
                        pwVar11 = 
                        L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, register-id:%d, register-version:%d, register-value:%I64d"
                        ;
                        uVar10 = 0x1ad;
                        plVar16 = (longlong *)
                                  CONCAT44((int)((ulonglong)plVar16 >> 0x20),
                                           (int)*(short *)((longlong)plVar1 + 0x12));
                        uVar12 = uVar12 & 0xffffffff00000000;
                        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x1ad,
                                 (ushort *)
                                 L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, register-id:%d, register-version:%d, register-value:%I64d"
                                 ,L"{? = CALL dbo.usp_InsertRegister(?,?,?,?)}",uVar12,param_1,
                                 (int)(short)plVar1[2],plVar16,plVar1[1]);
                        uVar4 = 0;
                        *(undefined1 *)((longlong)plVar1 + 0x14) = 1;
                        uVar6 = *param_2;
                        lVar7 = (longlong)(param_2[1] - uVar6) >> 3;
                        *(undefined8 *)(lVar9 + uVar6) = *(undefined8 *)((uVar6 - 8) + lVar7 * 8);
                        *(undefined8 *)((*param_2 - 8) + lVar7 * 8) = 0;
                        if (*param_2 != param_2[1]) {
                          param_2[1] = param_2[1] - 8;
                        }
                      }
                      uVar6 = (longlong)(param_2[1] - *param_2) >> 3;
                    } while ((ulonglong)(longlong)iVar8 < uVar6);
                  }
                  Db_ReleaseTransaction(puVar3);
                }
              }
            }
          }
        }
      }
    }
  }
  return uVar4;
}



// ===== sub_041F0  AchievementDB_UpdateRegisters  size=1265 =====

/* WARNING: Removing unreachable block (ram,0x7ff6ce70461a) */

ulonglong AchievementDB_UpdateRegisters
                    (undefined8 param_1,ulonglong *param_2,wchar_t *param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined2 uVar2;
  uint *puVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  longlong lVar7;
  int iVar8;
  longlong lVar9;
  undefined8 uVar10;
  wchar_t *pwVar11;
  ulonglong uVar12;
  undefined8 in_stack_ffffffffffffff48;
  undefined8 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  longlong *plVar16;
  longlong local_98 [7];
  uint *local_60;
  undefined4 local_58;
  
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff48 >> 0x20);
  local_98[6] = 0xfffffffffffffffe;
  if (*param_2 == param_2[1]) {
    uVar4 = CONCAT71((int7)(param_2[1] >> 8),1);
  }
  else {
    puVar3 = Db_GetTransaction(1,param_2,param_3,param_4);
    local_58 = 10;
    local_60 = puVar3;
    if (puVar3 == (uint *)0x0) {
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x1da,
               (ushort *)L"[achievement-db], get transaction failed");
      plVar1 = (longlong *)param_2[1];
      for (plVar16 = (longlong *)*param_2; plVar16 != plVar1; plVar16 = plVar16 + 1) {
        *(undefined1 *)(*plVar16 + 0x14) = 2;
      }
      uVar4 = (ulonglong)plVar1 & 0xffffffffffffff00;
    }
    else {
      uVar2 = DbTransaction_Prepare
                        ((longlong)puVar3,L"{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}",param_3,
                         param_4);
      if ((char)uVar2 == '\0') {
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x1e2,
                 (ushort *)L"[achievement-db], failed to prepare sql, query:%s",
                 L"{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}");
        plVar1 = (longlong *)param_2[1];
        for (plVar16 = (longlong *)*param_2; plVar16 != plVar1; plVar16 = plVar16 + 1) {
          *(undefined1 *)(*plVar16 + 0x14) = 2;
        }
        uVar4 = Db_ReleaseTransaction(puVar3);
        uVar4 = uVar4 & 0xffffffffffffff00;
      }
      else {
        local_98[0] = 0;
        local_98[1] = 0;
        local_98[2] = 0;
        local_98[3] = 0;
        local_98[4] = 0;
        local_98[5] = 0;
        plVar16 = local_98 + 1;
        uVar14 = 4;
        uVar10 = CONCAT44(uVar15,4);
        uVar5 = DbTransaction_BindParam((longlong)puVar3,1,4);
        if ((char)uVar5 == '\0') {
          LogWrite(0,(ushort *)L"AchievementDB.cpp",0x1f2,
                   (ushort *)L"[achievement-db], bind failed(retValue), query:%s, pcdbid:0x%I64x",
                   L"{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}",param_1,uVar10,uVar14,plVar16);
          uVar4 = Db_ReleaseTransaction(puVar3);
          uVar4 = uVar4 & 0xffffffffffffff00;
        }
        else {
          plVar16 = local_98 + 2;
          uVar15 = 0xffffffe7;
          uVar10 = CONCAT44((int)((ulonglong)uVar10 >> 0x20),0xfffffffb);
          uVar5 = DbTransaction_BindParam((longlong)puVar3,2,1);
          if ((char)uVar5 == '\0') {
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x1f7,
                     (ushort *)L"[achievement-db], bind failed(pcdbid), query:%s, pcdbid:0x%I64x",
                     L"{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}",param_1,uVar10,uVar15,plVar16);
            uVar4 = Db_ReleaseTransaction(puVar3);
            uVar4 = uVar4 & 0xffffffffffffff00;
          }
          else {
            plVar16 = local_98 + 3;
            uVar15 = 0xfffffff1;
            uVar10 = CONCAT44((int)((ulonglong)uVar10 >> 0x20),5);
            uVar5 = DbTransaction_BindParam((longlong)puVar3,3,1);
            if ((char)uVar5 == '\0') {
              LogWrite(0,(ushort *)L"AchievementDB.cpp",0x1fc,
                       (ushort *)L"[achievement-db], bind failed(id), query:%s, pcdbid:0x%I64x",
                       L"{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}",param_1,uVar10,uVar15,plVar16);
              uVar4 = Db_ReleaseTransaction(puVar3);
              uVar4 = uVar4 & 0xffffffffffffff00;
            }
            else {
              plVar16 = local_98 + 4;
              uVar15 = 0xfffffff1;
              uVar10 = CONCAT44((int)((ulonglong)uVar10 >> 0x20),5);
              uVar5 = DbTransaction_BindParam((longlong)puVar3,4,1);
              if ((char)uVar5 == '\0') {
                LogWrite(0,(ushort *)L"AchievementDB.cpp",0x201,
                         (ushort *)
                         L"[achievement-db], bind failed(version), query:%s, pcdbid:0x%I64x",
                         L"{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}",param_1,uVar10,uVar15,plVar16
                        );
                uVar4 = Db_ReleaseTransaction(puVar3);
                uVar4 = uVar4 & 0xffffffffffffff00;
              }
              else {
                plVar16 = local_98 + 5;
                uVar15 = 0xffffffe7;
                uVar13 = CONCAT44((int)((ulonglong)uVar10 >> 0x20),0xfffffffb);
                uVar12 = 0;
                pwVar11 = (wchar_t *)local_98;
                uVar6 = 5;
                uVar10 = 1;
                uVar5 = DbTransaction_BindParam((longlong)puVar3,5,1);
                if ((char)uVar5 == '\0') {
                  LogWrite(0,(ushort *)L"AchievementDB.cpp",0x206,
                           (ushort *)
                           L"[achievement-db], bind failed(value), query:%s, pcdbid:0x%I64x",
                           L"{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}",param_1,uVar13,uVar15,
                           plVar16);
                  uVar4 = Db_ReleaseTransaction(puVar3);
                  uVar4 = uVar4 & 0xffffffffffffff00;
                }
                else {
                  uVar4 = 1;
                  iVar8 = 0;
                  if ((longlong)(param_2[1] - *param_2) >> 3 != 0) {
                    lVar9 = 0;
                    do {
                      plVar1 = *(longlong **)(lVar9 + *param_2);
                      if (*(char *)(*plVar1 + 0x21) == '\0') {
LAB_7ff6ce7046a4:
                        iVar8 = iVar8 + 1;
                        lVar9 = lVar9 + 8;
                      }
                      else {
                        local_98[0] = plVar1[1];
                        local_98[1] = 0;
                        local_98[2] = 0;
                        local_98[3] = 0;
                        local_98[4] = 0;
                        local_98[5] = 0;
                        uVar2 = DbTransaction_Execute((longlong)puVar3,uVar6,uVar10,pwVar11);
                        if ((char)uVar2 != '\0') {
                          uVar10 = 0;
                          goto LAB_7ff6ce7046a4;
                        }
                        pwVar11 = 
                        L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, register-id:%d, register-version:%d, register-value:%I64d"
                        ;
                        uVar10 = 0x226;
                        plVar16 = (longlong *)
                                  CONCAT44((int)((ulonglong)plVar16 >> 0x20),
                                           (int)*(short *)((longlong)plVar1 + 0x12));
                        uVar12 = uVar12 & 0xffffffff00000000;
                        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x226,
                                 (ushort *)
                                 L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, register-id:%d, register-version:%d, register-value:%I64d"
                                 ,L"{? = CALL dbo.usp_UpdateRegister(?,?,?,?)}",uVar12,param_1,
                                 (int)(short)plVar1[2],plVar16,plVar1[1]);
                        uVar4 = 0;
                        *(undefined1 *)((longlong)plVar1 + 0x14) = 2;
                        uVar6 = *param_2;
                        lVar7 = (longlong)(param_2[1] - uVar6) >> 3;
                        *(undefined8 *)(lVar9 + uVar6) = *(undefined8 *)((uVar6 - 8) + lVar7 * 8);
                        *(undefined8 *)((*param_2 - 8) + lVar7 * 8) = 0;
                        if (*param_2 != param_2[1]) {
                          param_2[1] = param_2[1] - 8;
                        }
                      }
                      uVar6 = (longlong)(param_2[1] - *param_2) >> 3;
                    } while ((ulonglong)(longlong)iVar8 < uVar6);
                  }
                  Db_ReleaseTransaction(puVar3);
                }
              }
            }
          }
        }
      }
    }
  }
  return uVar4;
}



// ===== sub_046F0  AchievementDB_InsertCompleted  size=1380 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong AchievementDB_InsertCompleted
                    (undefined8 param_1,ulonglong *param_2,wchar_t *param_3,undefined8 param_4)

{
  short sVar1;
  short sVar2;
  longlong *plVar3;
  ulonglong uVar4;
  undefined2 uVar5;
  uint *puVar6;
  ulonglong uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  __time64_t *_Time;
  longlong lVar10;
  int iVar11;
  wchar_t *fmt;
  longlong *plVar12;
  longlong lVar13;
  undefined1 auStack_128 [32];
  wchar_t *local_108;
  undefined8 local_100;
  undefined8 local_f8;
  int local_f0;
  undefined8 *local_e8;
  undefined8 local_e0;
  undefined2 local_d8;
  undefined2 local_d4;
  int local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined8 local_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 local_98;
  uint *local_90;
  undefined4 local_88;
  wchar_t local_80;
  short local_7e;
  undefined2 local_7c;
  undefined2 local_7a;
  undefined2 local_78;
  undefined2 local_76;
  undefined4 local_74;
  tm local_70;
  ulonglong local_48;
  
  local_98 = 0xfffffffffffffffe;
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_128;
  if (*param_2 == param_2[1]) {
    uVar7 = CONCAT71((int7)(param_2[1] >> 8),1);
  }
  else {
    local_c8 = param_1;
    puVar6 = Db_GetTransaction(1,param_2,param_3,param_4);
    local_88 = 10;
    local_90 = puVar6;
    if (puVar6 == (uint *)0x0) {
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x253,
               (ushort *)L"[achievement-db], get transaction failed");
      plVar3 = (longlong *)param_2[1];
      for (plVar12 = (longlong *)*param_2; plVar12 != plVar3; plVar12 = plVar12 + 1) {
        *(undefined1 *)(*plVar12 + 0x14) = 1;
      }
      uVar7 = (ulonglong)plVar3 & 0xffffffffffffff00;
    }
    else {
      uVar5 = DbTransaction_Prepare
                        ((longlong)puVar6,L"{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}",param_3,
                         param_4);
      if ((char)uVar5 == '\0') {
        local_108 = L"{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}";
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x25b,
                 (ushort *)L"[achievement-db], failed to prepare sql, query:%s");
        plVar3 = (longlong *)param_2[1];
        for (plVar12 = (longlong *)*param_2; plVar12 != plVar3; plVar12 = plVar12 + 1) {
          *(undefined1 *)(*plVar12 + 0x14) = 1;
        }
        uVar7 = Db_ReleaseTransaction(puVar6);
        uVar7 = uVar7 & 0xffffffffffffff00;
      }
      else {
        local_d0 = 0;
        local_d4 = 0;
        local_d8 = 0;
        local_a8 = 0;
        local_a0 = 0;
        local_c0 = 0;
        local_b0 = 0;
        local_b8 = 0;
        local_e8 = &local_a8;
        local_f0 = 4;
        local_f8._0_4_ = 4;
        local_100 = 0;
        local_108 = (wchar_t *)0x0;
        uVar8 = DbTransaction_BindParam((longlong)puVar6,1,4);
        if ((char)uVar8 == '\0') {
          local_100 = local_c8;
          local_108 = L"{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}";
          LogWrite(0,(ushort *)L"AchievementDB.cpp",0x26d,
                   (ushort *)L"[achievement-db], bind failed(retValue), query:%s, pcdbid:0x%I64x");
          uVar7 = Db_ReleaseTransaction(puVar6);
          uVar7 = uVar7 & 0xffffffffffffff00;
        }
        else {
          local_e8 = &local_a0;
          local_f0 = 0xffffffe7;
          local_f8._0_4_ = 0xfffffffb;
          local_100 = 0;
          local_108 = (wchar_t *)0x0;
          uVar8 = DbTransaction_BindParam((longlong)puVar6,2,1);
          if ((char)uVar8 == '\0') {
            local_100 = local_c8;
            local_108 = L"{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}";
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x272,
                     (ushort *)L"[achievement-db], bind failed(pcdbid), query:%s, pcdbid:0x%I64x");
            uVar7 = Db_ReleaseTransaction(puVar6);
            uVar7 = uVar7 & 0xffffffffffffff00;
          }
          else {
            local_e8 = &local_c0;
            local_f0 = 0xfffffff1;
            local_f8._0_4_ = 5;
            local_100 = 0;
            local_108 = (wchar_t *)0x0;
            uVar8 = DbTransaction_BindParam((longlong)puVar6,3,1);
            if ((char)uVar8 == '\0') {
              local_100 = local_c8;
              local_108 = L"{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}";
              LogWrite(0,(ushort *)L"AchievementDB.cpp",0x277,
                       (ushort *)L"[achievement-db], bind failed(id), query:%s, pcdbid:0x%I64x");
              uVar7 = Db_ReleaseTransaction(puVar6);
              uVar7 = uVar7 & 0xffffffffffffff00;
            }
            else {
              local_e8 = &local_b0;
              local_f0 = 0xfffffff1;
              local_f8._0_4_ = 5;
              local_100 = 0;
              local_108 = (wchar_t *)0x0;
              uVar8 = DbTransaction_BindParam((longlong)puVar6,4,1);
              if ((char)uVar8 == '\0') {
                local_100 = local_c8;
                local_108 = L"{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}";
                LogWrite(0,(ushort *)L"AchievementDB.cpp",0x27c,
                         (ushort *)L"[achievement-db], bind failed(step), query:%s, pcdbid:0x%I64x")
                ;
                uVar7 = Db_ReleaseTransaction(puVar6);
                uVar7 = uVar7 & 0xffffffffffffff00;
              }
              else {
                local_e8 = &local_b8;
                local_f0 = 0x5d;
                local_f8 = CONCAT44(local_f8._4_4_,0xb);
                local_100 = 0x13;
                local_108 = (wchar_t *)0x0;
                fmt = &local_80;
                uVar8 = 1;
                uVar9 = DbTransaction_BindParam((longlong)puVar6,5,1);
                if ((char)uVar9 == '\0') {
                  local_100 = local_c8;
                  local_108 = L"{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}";
                  LogWrite(0,(ushort *)L"AchievementDB.cpp",0x281,
                           (ushort *)
                           L"[achievement-db], bind failed(completed), query:%s, pcdbid:0x%I64x");
                  uVar7 = Db_ReleaseTransaction(puVar6);
                  uVar7 = uVar7 & 0xffffffffffffff00;
                }
                else {
                  uVar7 = 1;
                  iVar11 = 0;
                  if ((longlong)(param_2[1] - *param_2) >> 3 != 0) {
                    lVar13 = 0;
                    do {
                      lVar10 = *(longlong *)(lVar13 + *param_2);
                      local_d0 = 0;
                      local_d4 = *(undefined2 *)(lVar10 + 0x10);
                      local_d8 = *(undefined2 *)(lVar10 + 0x12);
                      local_a8 = 0;
                      local_a0 = 0;
                      local_c0 = 0;
                      local_b0 = 0;
                      local_b8 = 0;
                      _Time = (__time64_t *)(lVar10 + 8);
                      _localtime64_s(&local_70,_Time);
                      local_80 = (short)local_70.tm_year + L'ݬ';
                      local_7e = (short)local_70.tm_mon + 1;
                      local_7c = (undefined2)local_70.tm_mday;
                      local_7a = (undefined2)local_70.tm_hour;
                      local_78 = (undefined2)local_70.tm_min;
                      local_76 = (undefined2)local_70.tm_sec;
                      local_74 = 0;
                      uVar5 = DbTransaction_Execute((longlong)puVar6,_Time,uVar8,fmt);
                      if ((char)uVar5 == '\0') {
                        sVar1 = *(short *)(lVar10 + 0x12);
                        sVar2 = *(short *)(lVar10 + 0x10);
                        local_e0 = *(undefined8 *)(lVar10 + 8);
                        fmt = 
                        L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, achievement-id:%d, achievement-step:%d, completed:%I64d"
                        ;
                        uVar8 = 0x2a3;
LAB_7ff6ce704baa:
                        local_f0 = (int)sVar2;
                        local_e8 = (undefined8 *)CONCAT44(local_e8._4_4_,(int)sVar1);
                        local_f8 = local_c8;
                        local_100 = CONCAT44(local_100._4_4_,local_d0);
                        local_108 = L"{? = CALL dbo.usp_InsertCompleted(?,?,?,?)}";
                        LogWrite(0,(ushort *)L"AchievementDB.cpp",(int)uVar8,(ushort *)fmt);
                        uVar7 = 0;
                        *(undefined1 *)(lVar10 + 0x14) = 1;
                        uVar4 = *param_2;
                        lVar10 = (longlong)(param_2[1] - uVar4) >> 3;
                        *(undefined8 *)(lVar13 + uVar4) = *(undefined8 *)((uVar4 - 8) + lVar10 * 8);
                        *(undefined8 *)((*param_2 - 8) + lVar10 * 8) = 0;
                        if (*param_2 != param_2[1]) {
                          param_2[1] = param_2[1] - 8;
                        }
                      }
                      else {
                        if (local_d0 != 0) {
                          sVar1 = *(short *)(lVar10 + 0x12);
                          sVar2 = *(short *)(lVar10 + 0x10);
                          local_e0 = *(undefined8 *)(lVar10 + 8);
                          fmt = 
                          L"[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x, achievement-id:%d, achievement-step:%d, completed:%I64d"
                          ;
                          uVar8 = 0x2a8;
                          goto LAB_7ff6ce704baa;
                        }
                        iVar11 = iVar11 + 1;
                        lVar13 = lVar13 + 8;
                        uVar8 = 0;
                      }
                    } while ((ulonglong)(longlong)iVar11 <
                             (ulonglong)((longlong)(param_2[1] - *param_2) >> 3));
                  }
                  Db_ReleaseTransaction(puVar6);
                }
              }
            }
          }
        }
      }
    }
  }
  return uVar7;
}



// ===== sub_04C60  AchievementDB_UpdateCompleted  size=1380 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong AchievementDB_UpdateCompleted
                    (undefined8 param_1,ulonglong *param_2,wchar_t *param_3,undefined8 param_4)

{
  short sVar1;
  short sVar2;
  longlong *plVar3;
  ulonglong uVar4;
  undefined2 uVar5;
  uint *puVar6;
  ulonglong uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  __time64_t *_Time;
  longlong lVar10;
  int iVar11;
  wchar_t *fmt;
  longlong *plVar12;
  longlong lVar13;
  undefined1 auStack_128 [32];
  wchar_t *local_108;
  undefined8 local_100;
  undefined8 local_f8;
  int local_f0;
  undefined8 *local_e8;
  undefined8 local_e0;
  undefined2 local_d8;
  undefined2 local_d4;
  int local_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined8 local_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 local_98;
  uint *local_90;
  undefined4 local_88;
  wchar_t local_80;
  short local_7e;
  undefined2 local_7c;
  undefined2 local_7a;
  undefined2 local_78;
  undefined2 local_76;
  undefined4 local_74;
  tm local_70;
  ulonglong local_48;
  
  local_98 = 0xfffffffffffffffe;
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_128;
  if (*param_2 == param_2[1]) {
    uVar7 = CONCAT71((int7)(param_2[1] >> 8),1);
  }
  else {
    local_c8 = param_1;
    puVar6 = Db_GetTransaction(1,param_2,param_3,param_4);
    local_88 = 10;
    local_90 = puVar6;
    if (puVar6 == (uint *)0x0) {
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x2d0,
               (ushort *)L"[achievement-db], get transaction failed");
      plVar3 = (longlong *)param_2[1];
      for (plVar12 = (longlong *)*param_2; plVar12 != plVar3; plVar12 = plVar12 + 1) {
        *(undefined1 *)(*plVar12 + 0x14) = 2;
      }
      uVar7 = (ulonglong)plVar3 & 0xffffffffffffff00;
    }
    else {
      uVar5 = DbTransaction_Prepare
                        ((longlong)puVar6,L"{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}",param_3,
                         param_4);
      if ((char)uVar5 == '\0') {
        local_108 = L"{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}";
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x2d8,
                 (ushort *)L"[achievement-db], failed to prepare sql, query:%s");
        plVar3 = (longlong *)param_2[1];
        for (plVar12 = (longlong *)*param_2; plVar12 != plVar3; plVar12 = plVar12 + 1) {
          *(undefined1 *)(*plVar12 + 0x14) = 2;
        }
        uVar7 = Db_ReleaseTransaction(puVar6);
        uVar7 = uVar7 & 0xffffffffffffff00;
      }
      else {
        local_d0 = 0;
        local_d4 = 0;
        local_d8 = 0;
        local_a8 = 0;
        local_a0 = 0;
        local_c0 = 0;
        local_b0 = 0;
        local_b8 = 0;
        local_e8 = &local_a8;
        local_f0 = 4;
        local_f8._0_4_ = 4;
        local_100 = 0;
        local_108 = (wchar_t *)0x0;
        uVar8 = DbTransaction_BindParam((longlong)puVar6,1,4);
        if ((char)uVar8 == '\0') {
          local_100 = local_c8;
          local_108 = L"{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}";
          LogWrite(0,(ushort *)L"AchievementDB.cpp",0x2ea,
                   (ushort *)L"[achievement-db], bind failed(retValue), query:%s, pcdbid:0x%I64x");
          uVar7 = Db_ReleaseTransaction(puVar6);
          uVar7 = uVar7 & 0xffffffffffffff00;
        }
        else {
          local_e8 = &local_a0;
          local_f0 = 0xffffffe7;
          local_f8._0_4_ = 0xfffffffb;
          local_100 = 0;
          local_108 = (wchar_t *)0x0;
          uVar8 = DbTransaction_BindParam((longlong)puVar6,2,1);
          if ((char)uVar8 == '\0') {
            local_100 = local_c8;
            local_108 = L"{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}";
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x2ef,
                     (ushort *)L"[achievement-db], bind failed(pcdbid), query:%s, pcdbid:0x%I64x");
            uVar7 = Db_ReleaseTransaction(puVar6);
            uVar7 = uVar7 & 0xffffffffffffff00;
          }
          else {
            local_e8 = &local_c0;
            local_f0 = 0xfffffff1;
            local_f8._0_4_ = 5;
            local_100 = 0;
            local_108 = (wchar_t *)0x0;
            uVar8 = DbTransaction_BindParam((longlong)puVar6,3,1);
            if ((char)uVar8 == '\0') {
              local_100 = local_c8;
              local_108 = L"{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}";
              LogWrite(0,(ushort *)L"AchievementDB.cpp",0x2f4,
                       (ushort *)L"[achievement-db], bind failed(id), query:%s, pcdbid:0x%I64x");
              uVar7 = Db_ReleaseTransaction(puVar6);
              uVar7 = uVar7 & 0xffffffffffffff00;
            }
            else {
              local_e8 = &local_b0;
              local_f0 = 0xfffffff1;
              local_f8._0_4_ = 5;
              local_100 = 0;
              local_108 = (wchar_t *)0x0;
              uVar8 = DbTransaction_BindParam((longlong)puVar6,4,1);
              if ((char)uVar8 == '\0') {
                local_100 = local_c8;
                local_108 = L"{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}";
                LogWrite(0,(ushort *)L"AchievementDB.cpp",0x2f9,
                         (ushort *)L"[achievement-db], bind failed(step), query:%s, pcdbid:0x%I64x")
                ;
                uVar7 = Db_ReleaseTransaction(puVar6);
                uVar7 = uVar7 & 0xffffffffffffff00;
              }
              else {
                local_e8 = &local_b8;
                local_f0 = 0x5d;
                local_f8 = CONCAT44(local_f8._4_4_,0xb);
                local_100 = 0x13;
                local_108 = (wchar_t *)0x0;
                fmt = &local_80;
                uVar8 = 1;
                uVar9 = DbTransaction_BindParam((longlong)puVar6,5,1);
                if ((char)uVar9 == '\0') {
                  local_100 = local_c8;
                  local_108 = L"{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}";
                  LogWrite(0,(ushort *)L"AchievementDB.cpp",0x2fe,
                           (ushort *)
                           L"[achievement-db], bind failed(completed), query:%s, pcdbid:0x%I64x");
                  uVar7 = Db_ReleaseTransaction(puVar6);
                  uVar7 = uVar7 & 0xffffffffffffff00;
                }
                else {
                  uVar7 = 1;
                  iVar11 = 0;
                  if ((longlong)(param_2[1] - *param_2) >> 3 != 0) {
                    lVar13 = 0;
                    do {
                      lVar10 = *(longlong *)(lVar13 + *param_2);
                      local_d0 = 0;
                      local_d4 = *(undefined2 *)(lVar10 + 0x10);
                      local_d8 = *(undefined2 *)(lVar10 + 0x12);
                      local_a8 = 0;
                      local_a0 = 0;
                      local_c0 = 0;
                      local_b0 = 0;
                      local_b8 = 0;
                      _Time = (__time64_t *)(lVar10 + 8);
                      _localtime64_s(&local_70,_Time);
                      local_80 = (short)local_70.tm_year + L'ݬ';
                      local_7e = (short)local_70.tm_mon + 1;
                      local_7c = (undefined2)local_70.tm_mday;
                      local_7a = (undefined2)local_70.tm_hour;
                      local_78 = (undefined2)local_70.tm_min;
                      local_76 = (undefined2)local_70.tm_sec;
                      local_74 = 0;
                      uVar5 = DbTransaction_Execute((longlong)puVar6,_Time,uVar8,fmt);
                      if ((char)uVar5 == '\0') {
                        sVar1 = *(short *)(lVar10 + 0x12);
                        sVar2 = *(short *)(lVar10 + 0x10);
                        local_e0 = *(undefined8 *)(lVar10 + 8);
                        fmt = 
                        L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, achievement-id:%d, achievement-step:%d, completed:%I64d"
                        ;
                        uVar8 = 800;
LAB_7ff6ce70511a:
                        local_f0 = (int)sVar2;
                        local_e8 = (undefined8 *)CONCAT44(local_e8._4_4_,(int)sVar1);
                        local_f8 = local_c8;
                        local_100 = CONCAT44(local_100._4_4_,local_d0);
                        local_108 = L"{? = CALL dbo.usp_UpdateCompleted(?,?,?,?)}";
                        LogWrite(0,(ushort *)L"AchievementDB.cpp",(int)uVar8,(ushort *)fmt);
                        uVar7 = 0;
                        *(undefined1 *)(lVar10 + 0x14) = 2;
                        uVar4 = *param_2;
                        lVar10 = (longlong)(param_2[1] - uVar4) >> 3;
                        *(undefined8 *)(lVar13 + uVar4) = *(undefined8 *)((uVar4 - 8) + lVar10 * 8);
                        *(undefined8 *)((*param_2 - 8) + lVar10 * 8) = 0;
                        if (*param_2 != param_2[1]) {
                          param_2[1] = param_2[1] - 8;
                        }
                      }
                      else {
                        if (local_d0 != 0) {
                          sVar1 = *(short *)(lVar10 + 0x12);
                          sVar2 = *(short *)(lVar10 + 0x10);
                          local_e0 = *(undefined8 *)(lVar10 + 8);
                          fmt = 
                          L"[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x, achievement-id:%d, achievement-step:%d, completed:%I64d"
                          ;
                          uVar8 = 0x325;
                          goto LAB_7ff6ce70511a;
                        }
                        iVar11 = iVar11 + 1;
                        lVar13 = lVar13 + 8;
                        uVar8 = 0;
                      }
                    } while ((ulonglong)(longlong)iVar11 <
                             (ulonglong)((longlong)(param_2[1] - *param_2) >> 3));
                  }
                  Db_ReleaseTransaction(puVar6);
                }
              }
            }
          }
        }
      }
    }
  }
  return uVar7;
}



// ===== sub_051D0  AchievementDB_DeleteCompleted  size=773 =====

ulonglong AchievementDB_DeleteCompleted
                    (undefined8 param_1,undefined8 param_2,wchar_t *param_3,undefined8 param_4)

{
  undefined2 uVar1;
  uint *puVar2;
  ulonglong extraout_RAX;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  short *psVar7;
  short local_res10 [4];
  int local_res18;
  undefined8 local_res20;
  undefined8 in_stack_ffffffffffffff88;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined8 *puVar11;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  uint *local_40;
  undefined4 local_38;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff88 >> 0x20);
  local_res10[0] = (short)param_2;
  local_48 = 0xfffffffffffffffe;
  puVar2 = Db_GetTransaction(1,param_2,param_3,param_4);
  local_38 = 10;
  local_40 = puVar2;
  if (puVar2 == (uint *)0x0) {
    LogWrite(0,(ushort *)L"AchievementDB.cpp",0x349,
             (ushort *)
             L"[achievement-db], get transaction failed, query:%s, pcdbid:0x%I64x, achievement-id:%d"
             ,L"{? = CALL dbo.usp_DeleteCompleted(?,?)}",param_1,CONCAT44(uVar8,(int)local_res10[0])
            );
    uVar3 = extraout_RAX & 0xffffffffffffff00;
  }
  else {
    uVar1 = DbTransaction_Prepare
                      ((longlong)puVar2,L"{? = CALL dbo.usp_DeleteCompleted(?,?)}",param_3,param_4);
    if ((char)uVar1 == '\0') {
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x34f,
               (ushort *)
               L"[achievement-db], failed to prepare sql, query:%s, pcdbid:0x%I64x, achievement-id:%d"
               ,L"{? = CALL dbo.usp_DeleteCompleted(?,?)}",param_1,
               CONCAT44(uVar8,(int)local_res10[0]));
      uVar3 = Db_ReleaseTransaction(puVar2);
      uVar3 = uVar3 & 0xffffffffffffff00;
    }
    else {
      local_res18 = 0;
      local_res20 = 0;
      local_58 = 0;
      local_50 = 0;
      puVar11 = &local_res20;
      uVar9 = 4;
      uVar4 = DbTransaction_BindParam((longlong)puVar2,1,4);
      if ((char)uVar4 == '\0') {
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x35a,
                 (ushort *)
                 L"[achievement-db], bind failed(retValue), query:%s, pcdbid:0x%I64x, achievement-id:%d"
                 ,L"{? = CALL dbo.usp_DeleteCompleted(?,?)}",param_1,
                 CONCAT44(uVar8,(int)local_res10[0]),uVar9,puVar11);
        uVar3 = Db_ReleaseTransaction(puVar2);
        uVar3 = uVar3 & 0xffffffffffffff00;
      }
      else {
        puVar11 = &local_58;
        uVar9 = 0xffffffe7;
        uVar4 = DbTransaction_BindParam((longlong)puVar2,2,1);
        if ((char)uVar4 == '\0') {
          LogWrite(0,(ushort *)L"AchievementDB.cpp",0x35f,
                   (ushort *)
                   L"[achievement-db], bind failed(pcdbid), query:%s, pcdbid:0x%I64x, achievement-id:%d"
                   ,L"{? = CALL dbo.usp_DeleteCompleted(?,?)}",param_1,
                   CONCAT44(uVar8,(int)local_res10[0]),uVar9,puVar11);
          uVar3 = Db_ReleaseTransaction(puVar2);
          uVar3 = uVar3 & 0xffffffffffffff00;
        }
        else {
          puVar11 = &local_50;
          uVar10 = 0xfffffff1;
          uVar9 = 0;
          psVar7 = local_res10;
          uVar5 = 3;
          uVar6 = 1;
          uVar4 = DbTransaction_BindParam((longlong)puVar2,3,1);
          if ((char)uVar4 == '\0') {
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x364,
                     (ushort *)
                     L"[achievement-db], bind failed(id), query:%s, pcdbid:0x%I64x, achievement-id:%d"
                     ,L"{? = CALL dbo.usp_DeleteCompleted(?,?)}",param_1,
                     CONCAT44(uVar8,(int)local_res10[0]),uVar10,puVar11);
            uVar3 = Db_ReleaseTransaction(puVar2);
            uVar3 = uVar3 & 0xffffffffffffff00;
          }
          else {
            uVar1 = DbTransaction_Execute((longlong)puVar2,uVar5,uVar6,psVar7);
            if ((char)uVar1 == '\0') {
              LogWrite(0,(ushort *)L"AchievementDB.cpp",0x369,
                       (ushort *)
                       L"[achievement-db], execute transaction fail, query:%s, pcdbid:0x%I64x, achievement-id:%d"
                       ,L"{? = CALL dbo.usp_DeleteCompleted(?,?)}",CONCAT44(uVar9,local_res18),
                       param_1,(int)local_res10[0],puVar11);
              uVar3 = Db_ReleaseTransaction(puVar2);
              uVar3 = uVar3 & 0xffffffffffffff00;
            }
            else if (local_res18 == 0) {
              uVar4 = Db_ReleaseTransaction(puVar2);
              uVar3 = CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
            }
            else {
              LogWrite(0,(ushort *)L"AchievementDB.cpp",0x36e,
                       (ushort *)
                       L"[achievement-db], db error, query:%s, pcdbid:0x%I64x, achievement-id:%d",
                       L"{? = CALL dbo.usp_DeleteCompleted(?,?)}",CONCAT44(uVar9,local_res18),
                       param_1,(int)local_res10[0],puVar11);
              uVar3 = Db_ReleaseTransaction(puVar2);
              uVar3 = uVar3 & 0xffffffffffffff00;
            }
          }
        }
      }
    }
  }
  return uVar3;
}



// ===== sub_054E0  AchievementDB_UpdateTakeStepReward  size=1091 =====

ulonglong AchievementDB_UpdateTakeStepReward
                    (undefined8 param_1,ulonglong *param_2,wchar_t *param_3,undefined8 param_4)

{
  short sVar1;
  short sVar2;
  longlong *plVar3;
  undefined2 uVar4;
  uint *puVar5;
  ulonglong uVar6;
  undefined8 uVar7;
  ulonglong uVar8;
  longlong lVar9;
  longlong lVar10;
  undefined8 uVar11;
  wchar_t *fmt;
  longlong *plVar12;
  int iVar13;
  wchar_t local_res18 [4];
  int local_res20;
  undefined8 uVar14;
  undefined8 in_stack_ffffffffffffff58;
  undefined8 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined8 *puVar18;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  uint *local_60;
  undefined4 local_58;
  
  uVar17 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
  local_68 = 0xfffffffffffffffe;
  if (*param_2 == param_2[1]) {
    uVar6 = CONCAT71((int7)(param_2[1] >> 8),1);
  }
  else {
    puVar5 = Db_GetTransaction(1,param_2,param_3,param_4);
    local_58 = 10;
    local_60 = puVar5;
    if (puVar5 == (uint *)0x0) {
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x380,
               (ushort *)L"[achievement-db], get transaction failed");
      plVar3 = (longlong *)param_2[1];
      for (plVar12 = (longlong *)*param_2; plVar12 != plVar3; plVar12 = plVar12 + 1) {
        *(undefined1 *)(*plVar12 + 0x18) = 2;
      }
      uVar6 = (ulonglong)plVar3 & 0xffffffffffffff00;
    }
    else {
      uVar4 = DbTransaction_Prepare
                        ((longlong)puVar5,L"{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}",param_3,
                         param_4);
      if ((char)uVar4 == '\0') {
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x38a,
                 (ushort *)L"[achievement-db], failed to prepare sql, query:%s",
                 L"{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}");
        plVar3 = (longlong *)param_2[1];
        for (plVar12 = (longlong *)*param_2; plVar12 != plVar3; plVar12 = plVar12 + 1) {
          *(undefined1 *)(*plVar12 + 0x18) = 2;
        }
        uVar6 = Db_ReleaseTransaction(puVar5);
        uVar6 = uVar6 & 0xffffffffffffff00;
      }
      else {
        local_res20 = 0;
        local_res18[0] = L'\0';
        local_88 = 0;
        local_80 = 0;
        local_78 = 0;
        local_70 = 0;
        puVar18 = &local_88;
        uVar16 = 4;
        uVar11 = CONCAT44(uVar17,4);
        uVar7 = DbTransaction_BindParam((longlong)puVar5,1,4);
        if ((char)uVar7 == '\0') {
          LogWrite(0,(ushort *)L"AchievementDB.cpp",0x399,
                   (ushort *)L"[achievement-db], bind failed(retValue), query:%s, pcdbid:0x%I64x",
                   L"{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}",param_1,uVar11,uVar16,puVar18);
          uVar6 = Db_ReleaseTransaction(puVar5);
          uVar6 = uVar6 & 0xffffffffffffff00;
        }
        else {
          puVar18 = &local_80;
          uVar17 = 0xffffffe7;
          uVar11 = CONCAT44((int)((ulonglong)uVar11 >> 0x20),0xfffffffb);
          uVar7 = DbTransaction_BindParam((longlong)puVar5,2,1);
          if ((char)uVar7 == '\0') {
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x39e,
                     (ushort *)L"[achievement-db], bind failed(pcdbid), query:%s, pcdbid:0x%I64x",
                     L"{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}",param_1,uVar11,uVar17,puVar18
                    );
            uVar6 = Db_ReleaseTransaction(puVar5);
            uVar6 = uVar6 & 0xffffffffffffff00;
          }
          else {
            puVar18 = &local_78;
            uVar17 = 0xfffffff1;
            uVar11 = CONCAT44((int)((ulonglong)uVar11 >> 0x20),5);
            uVar7 = DbTransaction_BindParam((longlong)puVar5,3,1);
            if ((char)uVar7 == '\0') {
              LogWrite(0,(ushort *)L"AchievementDB.cpp",0x3a3,
                       (ushort *)L"[achievement-db], bind failed(id), query:%s, pcdbid:0x%I64x",
                       L"{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}",param_1,uVar11,uVar17,
                       puVar18);
              uVar6 = Db_ReleaseTransaction(puVar5);
              uVar6 = uVar6 & 0xffffffffffffff00;
            }
            else {
              puVar18 = &local_70;
              uVar17 = 0xfffffff1;
              uVar15 = CONCAT44((int)((ulonglong)uVar11 >> 0x20),5);
              uVar14 = 0;
              fmt = local_res18;
              uVar8 = 4;
              uVar11 = 1;
              uVar7 = DbTransaction_BindParam((longlong)puVar5,4,1);
              if ((char)uVar7 == '\0') {
                LogWrite(0,(ushort *)L"AchievementDB.cpp",0x3a8,
                         (ushort *)L"[achievement-db], bind failed(step), query:%s, pcdbid:0x%I64x",
                         L"{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}",param_1,uVar15,uVar17,
                         puVar18);
                uVar6 = Db_ReleaseTransaction(puVar5);
                uVar6 = uVar6 & 0xffffffffffffff00;
              }
              else {
                uVar6 = 1;
                iVar13 = 0;
                if ((longlong)(param_2[1] - *param_2) >> 3 != 0) {
                  lVar10 = 0;
                  do {
                    lVar9 = *(longlong *)(lVar10 + *param_2);
                    local_res20 = 0;
                    local_res18[0] = *(wchar_t *)(lVar9 + 0x12);
                    local_88 = 0;
                    local_80 = 0;
                    local_78 = 0;
                    local_70 = 0;
                    uVar4 = DbTransaction_Execute((longlong)puVar5,uVar8,uVar11,fmt);
                    if ((char)uVar4 == '\0') {
                      sVar1 = *(short *)(lVar9 + 0x12);
                      sVar2 = *(short *)(lVar9 + 0x10);
                      fmt = 
                      L"[achievement-db], execute transaction fail, query:%s, db-error-code:%d, pcdbid:0x%I64x, achievement-id:%d, reward-step:%d"
                      ;
                      uVar11 = 0x3bf;
LAB_7ff6ce705891:
                      puVar18 = (undefined8 *)CONCAT44((int)((ulonglong)puVar18 >> 0x20),(int)sVar1)
                      ;
                      uVar14 = CONCAT44((int)((ulonglong)uVar14 >> 0x20),local_res20);
                      LogWrite(0,(ushort *)L"AchievementDB.cpp",(int)uVar11,(ushort *)fmt,
                               L"{? = CALL dbo.usp_UpdateTakeStepReward(?,?,?)}",uVar14,param_1,
                               (int)sVar2,puVar18);
                      uVar6 = 0;
                      *(undefined1 *)(lVar9 + 0x18) = 2;
                      uVar8 = *param_2;
                      lVar9 = (longlong)(param_2[1] - uVar8) >> 3;
                      *(undefined8 *)(lVar10 + uVar8) = *(undefined8 *)((uVar8 - 8) + lVar9 * 8);
                      *(undefined8 *)((*param_2 - 8) + lVar9 * 8) = 0;
                      if (*param_2 != param_2[1]) {
                        param_2[1] = param_2[1] - 8;
                      }
                    }
                    else {
                      if (local_res20 != 0) {
                        sVar1 = *(short *)(lVar9 + 0x12);
                        sVar2 = *(short *)(lVar9 + 0x10);
                        fmt = 
                        L"[achievement-db], db error, query:%s, db-error-code:%d, pcdbid:0x%I64x, achievement-id:%d, reward-step:%d"
                        ;
                        uVar11 = 0x3c4;
                        goto LAB_7ff6ce705891;
                      }
                      iVar13 = iVar13 + 1;
                      lVar10 = lVar10 + 8;
                    }
                    uVar8 = (longlong)(param_2[1] - *param_2) >> 3;
                  } while ((ulonglong)(longlong)iVar13 < uVar8);
                }
                Db_ReleaseTransaction(puVar5);
              }
            }
          }
        }
      }
    }
  }
  return uVar6;
}



// ===== sub_05930  AchievementDB_DeleteRegistersAll  size=641 =====

ulonglong AchievementDB_DeleteRegistersAll
                    (undefined8 param_1,undefined8 param_2,wchar_t *param_3,undefined8 param_4)

{
  undefined2 uVar1;
  uint *puVar2;
  ulonglong extraout_RAX;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 *puVar7;
  undefined8 local_res8;
  int local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar9;
  undefined8 uVar8;
  undefined4 uVar10;
  undefined8 *puVar11;
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  local_res8 = param_1;
  puVar2 = Db_GetTransaction(1,param_2,param_3,param_4);
  if (puVar2 == (uint *)0x0) {
    LogWrite(0,(ushort *)L"AchievementDB.cpp",1000,
             (ushort *)L"[achievement-db], get transaction failed, query:%s, pcdbid:0x%I64x",
             L"{? = CALL dbo.usp_DeleteRegisterAll(?)}",local_res8);
    uVar3 = extraout_RAX & 0xffffffffffffff00;
  }
  else {
    uVar1 = DbTransaction_Prepare
                      ((longlong)puVar2,L"{? = CALL dbo.usp_DeleteRegisterAll(?)}",param_3,param_4);
    if ((char)uVar1 == '\0') {
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x3ee,
               (ushort *)L"[achievement-db], failed to prepare sql, query:%s, pcdbid:0x%I64x",
               L"{? = CALL dbo.usp_DeleteRegisterAll(?)}",local_res8);
      uVar3 = Db_ReleaseTransaction(puVar2);
      uVar3 = uVar3 & 0xffffffffffffff00;
    }
    else {
      local_res10 = 0;
      local_res18 = 0;
      local_res20 = 0;
      puVar11 = &local_res18;
      uVar10 = 4;
      uVar5 = CONCAT44(uVar9,4);
      uVar4 = DbTransaction_BindParam((longlong)puVar2,1,4);
      if ((char)uVar4 == '\0') {
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x3f9,
                 (ushort *)L"[achievement-db], bind failed(retValue), query:%s, pcdbid:0x%I64x",
                 L"{? = CALL dbo.usp_DeleteRegisterAll(?)}",local_res8,uVar5,uVar10,puVar11);
        uVar3 = Db_ReleaseTransaction(puVar2);
        uVar3 = uVar3 & 0xffffffffffffff00;
      }
      else {
        puVar11 = &local_res20;
        uVar10 = 0xffffffe7;
        uVar8 = CONCAT44((int)((ulonglong)uVar5 >> 0x20),0xfffffffb);
        uVar9 = 0;
        puVar7 = &local_res8;
        uVar5 = 2;
        uVar6 = 1;
        uVar4 = DbTransaction_BindParam((longlong)puVar2,2,1);
        if ((char)uVar4 == '\0') {
          LogWrite(0,(ushort *)L"AchievementDB.cpp",0x3fe,
                   (ushort *)L"[achievement-db], bind failed(pcdbid), query:%s, pcdbid:0x%I64x",
                   L"{? = CALL dbo.usp_DeleteRegisterAll(?)}",local_res8,uVar8,uVar10,puVar11);
          uVar3 = Db_ReleaseTransaction(puVar2);
          uVar3 = uVar3 & 0xffffffffffffff00;
        }
        else {
          uVar1 = DbTransaction_Execute((longlong)puVar2,uVar5,uVar6,puVar7);
          if ((char)uVar1 == '\0') {
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x403,
                     (ushort *)
                     L"[achievement-db], execute transaction fail, query:%s, pcdbid:0x%I64x",
                     L"{? = CALL dbo.usp_DeleteRegisterAll(?)}",CONCAT44(uVar9,local_res10),
                     local_res8,uVar10,puVar11);
            uVar3 = Db_ReleaseTransaction(puVar2);
            uVar3 = uVar3 & 0xffffffffffffff00;
          }
          else if (local_res10 == 0) {
            uVar4 = Db_ReleaseTransaction(puVar2);
            uVar3 = CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
          }
          else {
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x408,
                     (ushort *)L"[achievement-db], db error, query:%s, pcdbid:0x%I64x",
                     L"{? = CALL dbo.usp_DeleteRegisterAll(?)}",CONCAT44(uVar9,local_res10),
                     local_res8,uVar10,puVar11);
            uVar3 = Db_ReleaseTransaction(puVar2);
            uVar3 = uVar3 & 0xffffffffffffff00;
          }
        }
      }
    }
  }
  return uVar3;
}



// ===== sub_05BC0  AchievementDB_DeleteCompletedAll  size=641 =====

ulonglong AchievementDB_DeleteCompletedAll
                    (undefined8 param_1,undefined8 param_2,wchar_t *param_3,undefined8 param_4)

{
  undefined2 uVar1;
  uint *puVar2;
  ulonglong extraout_RAX;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 *puVar7;
  undefined8 local_res8;
  int local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar9;
  undefined8 uVar8;
  undefined4 uVar10;
  undefined8 *puVar11;
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  local_res8 = param_1;
  puVar2 = Db_GetTransaction(1,param_2,param_3,param_4);
  if (puVar2 == (uint *)0x0) {
    LogWrite(0,(ushort *)L"AchievementDB.cpp",0x416,
             (ushort *)L"[achievement-db], get transaction failed, query:%s, pcdbid:0x%I64x",
             L"{? = CALL dbo.usp_DeleteCompletedAll(?)}",local_res8);
    uVar3 = extraout_RAX & 0xffffffffffffff00;
  }
  else {
    uVar1 = DbTransaction_Prepare
                      ((longlong)puVar2,L"{? = CALL dbo.usp_DeleteCompletedAll(?)}",param_3,param_4)
    ;
    if ((char)uVar1 == '\0') {
      LogWrite(0,(ushort *)L"AchievementDB.cpp",0x41c,
               (ushort *)L"[achievement-db], failed to prepare sql, query:%s, pcdbid:0x%I64x",
               L"{? = CALL dbo.usp_DeleteCompletedAll(?)}",local_res8);
      uVar3 = Db_ReleaseTransaction(puVar2);
      uVar3 = uVar3 & 0xffffffffffffff00;
    }
    else {
      local_res10 = 0;
      local_res18 = 0;
      local_res20 = 0;
      puVar11 = &local_res18;
      uVar10 = 4;
      uVar5 = CONCAT44(uVar9,4);
      uVar4 = DbTransaction_BindParam((longlong)puVar2,1,4);
      if ((char)uVar4 == '\0') {
        LogWrite(0,(ushort *)L"AchievementDB.cpp",0x427,
                 (ushort *)L"[achievement-db], bind failed(retValue), query:%s, pcdbid:0x%I64x",
                 L"{? = CALL dbo.usp_DeleteCompletedAll(?)}",local_res8,uVar5,uVar10,puVar11);
        uVar3 = Db_ReleaseTransaction(puVar2);
        uVar3 = uVar3 & 0xffffffffffffff00;
      }
      else {
        puVar11 = &local_res20;
        uVar10 = 0xffffffe7;
        uVar8 = CONCAT44((int)((ulonglong)uVar5 >> 0x20),0xfffffffb);
        uVar9 = 0;
        puVar7 = &local_res8;
        uVar5 = 2;
        uVar6 = 1;
        uVar4 = DbTransaction_BindParam((longlong)puVar2,2,1);
        if ((char)uVar4 == '\0') {
          LogWrite(0,(ushort *)L"AchievementDB.cpp",0x42c,
                   (ushort *)L"[achievement-db], bind failed(pcdbid), query:%s, pcdbid:0x%I64x",
                   L"{? = CALL dbo.usp_DeleteCompletedAll(?)}",local_res8,uVar8,uVar10,puVar11);
          uVar3 = Db_ReleaseTransaction(puVar2);
          uVar3 = uVar3 & 0xffffffffffffff00;
        }
        else {
          uVar1 = DbTransaction_Execute((longlong)puVar2,uVar5,uVar6,puVar7);
          if ((char)uVar1 == '\0') {
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x431,
                     (ushort *)
                     L"[achievement-db], execute transaction fail, query:%s, pcdbid:0x%I64x",
                     L"{? = CALL dbo.usp_DeleteCompletedAll(?)}",CONCAT44(uVar9,local_res10),
                     local_res8,uVar10,puVar11);
            uVar3 = Db_ReleaseTransaction(puVar2);
            uVar3 = uVar3 & 0xffffffffffffff00;
          }
          else if (local_res10 == 0) {
            uVar4 = Db_ReleaseTransaction(puVar2);
            uVar3 = CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
          }
          else {
            LogWrite(0,(ushort *)L"AchievementDB.cpp",0x436,
                     (ushort *)L"[achievement-db], db error, query:%s, pcdbid:0x%I64x",
                     L"{? = CALL dbo.usp_DeleteCompletedAll(?)}",CONCAT44(uVar9,local_res10),
                     local_res8,uVar10,puVar11);
            uVar3 = Db_ReleaseTransaction(puVar2);
            uVar3 = uVar3 & 0xffffffffffffff00;
          }
        }
      }
    }
  }
  return uVar3;
}



// ===== sub_05E50  Vector_PushBack24  size=180 =====

void Vector_PushBack24(ulonglong *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  longlong lVar4;
  
  puVar3 = (undefined8 *)param_1[1];
  if ((param_2 < puVar3) && ((undefined8 *)*param_1 <= param_2)) {
    lVar4 = (longlong)param_2 - (longlong)*param_1;
    lVar4 = lVar4 / 6 + (lVar4 >> 0x3f);
    lVar4 = (lVar4 >> 2) - (lVar4 >> 0x3f);
    if (puVar3 == (undefined8 *)param_1[2]) {
      Vector_Reserve24((longlong *)param_1);
    }
    puVar3 = (undefined8 *)param_1[1];
    uVar1 = *param_1;
    if (puVar3 == (undefined8 *)0x0) goto LAB_7ff6ce705ef4;
    *puVar3 = *(undefined8 *)(uVar1 + lVar4 * 0x18);
    puVar3[1] = *(undefined8 *)(uVar1 + 8 + lVar4 * 0x18);
    uVar2 = *(undefined8 *)(uVar1 + 0x10 + lVar4 * 0x18);
  }
  else {
    if (puVar3 == (undefined8 *)param_1[2]) {
      Vector_Reserve24((longlong *)param_1);
    }
    puVar3 = (undefined8 *)param_1[1];
    if (puVar3 == (undefined8 *)0x0) goto LAB_7ff6ce705ef4;
    *puVar3 = *param_2;
    puVar3[1] = param_2[1];
    uVar2 = param_2[2];
  }
  puVar3[2] = uVar2;
LAB_7ff6ce705ef4:
  param_1[1] = param_1[1] + 0x18;
  return;
}



// ===== sub_05F10  Vector_Destroy24  size=62 =====

void Vector_Destroy24(longlong *param_1)

{
  if (*param_1 != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,*param_1,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  return;
}



// ===== sub_05F50  Vector_PushBack32  size=128 =====

void Vector_PushBack32(ulonglong *param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  puVar1 = (undefined8 *)param_1[1];
  if ((param_2 < puVar1) && (puVar2 = (undefined8 *)*param_1, puVar2 <= param_2)) {
    if (puVar1 == (undefined8 *)param_1[2]) {
      Vector_Reserve32((longlong *)param_1);
    }
    param_2 = (undefined8 *)
              (((longlong)param_2 - (longlong)puVar2 & 0xffffffffffffffe0U) + *param_1);
  }
  else if (puVar1 == (undefined8 *)param_1[2]) {
    Vector_Reserve32((longlong *)param_1);
  }
  puVar1 = (undefined8 *)param_1[1];
  if (puVar1 != (undefined8 *)0x0) {
    *puVar1 = *param_2;
    puVar1[1] = param_2[1];
    puVar1[2] = param_2[2];
    puVar1[3] = param_2[3];
  }
  param_1[1] = param_1[1] + 0x20;
  return;
}


