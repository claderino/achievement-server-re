// #### module: BinaryDataFile.cpp   (7 functions) ####

// ===== sub_4A530  BinaryDataFile_LoadMemory  size=1072 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong BinaryDataFile_LoadMemory
                    (ulonglong *param_1,int param_2,undefined8 param_3,longlong param_4,int param_5,
                    char param_6,longlong *param_7)

{
  char cVar1;
  int iVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  undefined **ppuVar5;
  longlong *plVar6;
  ulonglong *puVar7;
  longlong lVar8;
  int iVar9;
  undefined8 *puVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  undefined1 auStack_138 [32];
  longlong local_118;
  longlong local_108;
  undefined8 local_100;
  undefined8 *local_f8;
  undefined8 *local_f0;
  undefined8 local_e8;
  ulonglong local_d8;
  ulonglong uStack_d0;
  undefined1 local_c8;
  undefined7 uStack_c7;
  undefined1 uStack_c0;
  undefined7 uStack_bf;
  undefined1 uStack_b8;
  uint uStack_b7;
  undefined4 uStack_b3;
  undefined7 uStack_af;
  undefined1 local_a8;
  undefined7 uStack_a7;
  ulonglong uStack_a0;
  ulonglong local_98;
  ulonglong uStack_90;
  undefined4 local_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 local_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 local_68;
  undefined2 local_64;
  undefined1 local_62;
  ulonglong local_58;
  
  local_e8 = 0xfffffffffffffffe;
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_138;
  uVar3 = local_58;
  if ((((param_1 != (ulonglong *)0x0) && (0 < param_2)) && (param_4 != 0)) && (0 < param_5)) {
    local_d8 = *param_1;
    uStack_d0 = param_1[1];
    local_c8 = (undefined1)param_1[2];
    uStack_c7 = (undefined7)(param_1[2] >> 8);
    uStack_c0 = (undefined1)param_1[3];
    uStack_bf = (undefined7)(param_1[3] >> 8);
    uVar3 = param_1[4];
    uStack_b8 = (undefined1)uVar3;
    uStack_b7 = (uint)(uVar3 >> 8);
    uStack_b3._0_3_ = (undefined3)(uVar3 >> 0x28);
    uStack_b3._3_1_ = (undefined1)param_1[5];
    uStack_af = (undefined7)(param_1[5] >> 8);
    uStack_a0 = param_1[7];
    local_a8 = (undefined1)param_1[6];
    uStack_a7 = (undefined7)(param_1[6] >> 8);
    local_98 = param_1[8];
    uStack_90 = param_1[9];
    local_88 = (undefined4)param_1[10];
    uStack_84 = *(undefined4 *)((longlong)param_1 + 0x54);
    uStack_80 = (undefined4)param_1[0xb];
    uStack_7c = *(undefined4 *)((longlong)param_1 + 0x5c);
    local_78 = (undefined4)param_1[0xc];
    uStack_74 = *(undefined4 *)((longlong)param_1 + 100);
    uStack_70 = (undefined4)param_1[0xd];
    uStack_6c = *(undefined4 *)((longlong)param_1 + 0x6c);
    local_68 = (undefined4)param_1[0xe];
    local_64 = *(undefined2 *)((longlong)param_1 + 0x74);
    local_62 = *(undefined1 *)((longlong)param_1 + 0x76);
    uVar3 = 0;
    if (param_6 == '\0') {
      _DAT_7ff6ce7a4120 = *param_1;
      uRam00007ff6ce7a4128 = param_1[1];
      _DAT_7ff6ce7a4130 = param_1[2];
      uRam00007ff6ce7a4138 = param_1[3];
      _DAT_7ff6ce7a4140 = param_1[4];
      uRam00007ff6ce7a4148 = (undefined1)param_1[5];
      DAT_7ff6ce7a4149._0_7_ = (undefined7)(param_1[5] >> 8);
      uRam00007ff6ce7a4158 = param_1[7];
      DAT_7ff6ce7a4149._7_1_ = (undefined1)param_1[6];
      uRam00007ff6ce7a4151 = (undefined7)(param_1[6] >> 8);
      _DAT_7ff6ce7a4160 = param_1[8];
      uRam00007ff6ce7a4168 = param_1[9];
      _DAT_7ff6ce7a4170 = (undefined4)param_1[10];
      uRam00007ff6ce7a4174 = *(undefined4 *)((longlong)param_1 + 0x54);
      uRam00007ff6ce7a4178 = (undefined4)param_1[0xb];
      uRam00007ff6ce7a417c = *(undefined4 *)((longlong)param_1 + 0x5c);
      _DAT_7ff6ce7a4180 = (undefined4)param_1[0xc];
      uRam00007ff6ce7a4184 = *(undefined4 *)((longlong)param_1 + 100);
      uRam00007ff6ce7a4188 = (undefined4)param_1[0xd];
      uRam00007ff6ce7a418c = *(undefined4 *)((longlong)param_1 + 0x6c);
      _DAT_7ff6ce7a4190 = (undefined4)param_1[0xe];
      _DAT_7ff6ce7a4194 = *(undefined2 *)((longlong)param_1 + 0x74);
      DAT_7ff6ce7a4196 = *(undefined1 *)((longlong)param_1 + 0x76);
    }
    else if (CONCAT17(DAT_7ff6ce7a4149._7_1_,(undefined7)DAT_7ff6ce7a4149) == 0)
    goto LAB_7ff6ce74a93a;
    iVar9 = param_2 + -0x77;
    uVar11 = 0x77;
    uVar3 = 0;
    if (((-1 < iVar9) && (uVar3 = local_d8, local_d8 == 0x424c534f42444154)) &&
       ((char)uStack_d0 == '\x05')) {
      local_108 = param_4;
      local_100 = param_3;
      if (((param_6 == '\0') && (CONCAT17(local_a8,uStack_af) != 0)) &&
         (CONCAT44(uStack_b3,uStack_b7) != 0)) {
        local_118 = CONCAT71(local_118._1_7_,1);
        uVar3 = (**(code **)(*param_7 + 0x30))(param_7);
        if ((char)uVar3 == '\0') goto LAB_7ff6ce74a93a;
        iVar9 = iVar9 - uStack_b7;
        uVar11 = uStack_b7 + 0x77;
        uVar3 = (ulonglong)uStack_b7;
        if (iVar9 < 0) goto LAB_7ff6ce74a93a;
      }
      uVar3 = CONCAT17(uStack_b8,uStack_bf);
      if ((uVar3 != 0) && (CONCAT17(uStack_c0,uStack_c7) != 0)) {
        uVar13 = 0;
        if (uVar3 != 0) {
          while( true ) {
            cVar1 = *(char *)((ulonglong)uVar11 + (longlong)param_1);
            uVar3 = (ulonglong)uVar11;
            if (iVar9 + -1 < 0) break;
            uVar3 = (ulonglong)(uVar11 + 1);
            if (iVar9 + -3 < 0) break;
            uVar3 = (ulonglong)(uVar11 + 3);
            if (iVar9 + -5 < 0) break;
            uVar4 = (ulonglong)(uVar11 + 7);
            uVar3 = (ulonglong)(uVar11 + 5);
            if (iVar9 + -7 < 0) break;
            iVar2 = *(int *)(uVar4 + (longlong)param_1);
            iVar9 = iVar9 + -0xb;
            uVar3 = uVar4;
            if (iVar9 < 0) break;
            iVar12 = 0;
            lVar8 = 0;
            if (0 < (longlong)param_5) {
              puVar7 = (ulonglong *)(param_4 + 8);
              do {
                uVar4 = *puVar7;
                if ((uVar4 != 0) &&
                   (*(short *)(uVar4 + 8) == *(short *)((ulonglong)(uVar11 + 1) + (longlong)param_1)
                   )) {
                  uVar4 = (ulonglong)iVar12;
                  puVar10 = (undefined8 *)(uVar4 * 0x60 + local_108);
                  if (puVar10 == (undefined8 *)0x0) break;
                  uVar4 = puVar10[1];
                  uVar3 = uVar4;
                  if ((*(short *)(uVar4 + 10) !=
                       *(short *)((ulonglong)(uVar11 + 3) + (longlong)param_1)) ||
                     (*(short *)(uVar4 + 0xc) !=
                      *(short *)((ulonglong)(uVar11 + 5) + (longlong)param_1)))
                  goto LAB_7ff6ce74a93a;
                  if (cVar1 == '\x01') {
                    ppuVar5 = DataReader_GetAllocator(0);
                    local_f8 = (undefined8 *)
                               (**(code **)*ppuVar5)(ppuVar5,0x58,L"src\\BinaryDataFile.cpp",0x20e);
                    local_f0 = local_f8;
                    if (local_f8 == (undefined8 *)0x0) {
                      plVar6 = (longlong *)0x0;
                    }
                    else {
                      plVar6 = AutoKeyTable_Constructor(local_f8);
                    }
                  }
                  else {
                    if (cVar1 != '\x02') break;
                    ppuVar5 = DataReader_GetAllocator(0);
                    local_f8 = (undefined8 *)
                               (**(code **)*ppuVar5)(ppuVar5,0x70,L"src\\BinaryDataFile.cpp",0x212);
                    local_f0 = local_f8;
                    if (local_f8 == (undefined8 *)0x0) {
                      plVar6 = (longlong *)0x0;
                    }
                    else {
                      plVar6 = AssociativeTable_Constructor(local_f8);
                    }
                  }
                  uVar4 = 0;
                  if (plVar6 != (longlong *)0x0) {
                    (**(code **)(*plVar6 + 0x60))(plVar6,puVar10[1]);
                    local_118 = (longlong)iVar9;
                    uVar4 = (**(code **)(*plVar6 + 0x20))
                                      (plVar6,local_100,puVar10,
                                       (ulonglong)(uVar11 + 0xb) + (longlong)param_1);
                    if ((char)uVar4 == '\0') {
                      (**(code **)*plVar6)(plVar6,0);
                      ppuVar5 = DataReader_GetAllocator(0);
                      uVar4 = (**(code **)(*ppuVar5 + 0x10))
                                        (ppuVar5,plVar6,L"src\\BinaryDataFile.cpp",0x22b);
                    }
                    else {
                      *puVar10 = plVar6;
                      *(undefined1 *)(puVar10 + 0xb) = 1;
                    }
                  }
                  break;
                }
                iVar12 = iVar12 + 1;
                lVar8 = lVar8 + 1;
                puVar7 = puVar7 + 0xc;
              } while (lVar8 < param_5);
            }
            uVar11 = uVar11 + 0xb + iVar2;
            iVar9 = iVar9 - iVar2;
            uVar3 = uVar4;
            if (iVar9 < 0) break;
            uVar13 = uVar13 + 1;
            uVar3 = (ulonglong)uVar13;
            if (CONCAT17(uStack_b8,uStack_bf) <= uVar3) goto LAB_7ff6ce74a936;
            param_4 = local_108;
          }
          goto LAB_7ff6ce74a93a;
        }
      }
LAB_7ff6ce74a936:
      return CONCAT71((int7)(uVar3 >> 8),1);
    }
  }
LAB_7ff6ce74a93a:
  return uVar3 & 0xffffffffffffff00;
}



// ===== sub_4A960  BinaryDataFile_LoadFile  size=1139 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong BinaryDataFile_LoadFile
                    (HANDLE param_1,int param_2,undefined8 param_3,longlong param_4,int param_5,
                    longlong *param_6)

{
  char cVar1;
  BOOL BVar2;
  undefined4 extraout_var;
  void *lpBuffer;
  ulonglong extraout_RAX;
  undefined **ppuVar3;
  longlong *plVar4;
  undefined8 extraout_RAX_00;
  ulonglong uVar5;
  longlong *plVar6;
  longlong *plVar7;
  int iVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  uint uVar11;
  undefined1 auStackY_148 [32];
  char local_118 [4];
  DWORD local_114;
  short local_110 [2];
  short local_10c [2];
  short local_108 [2];
  DWORD local_104;
  undefined8 *local_100;
  undefined8 local_f8;
  undefined8 *local_f0;
  undefined8 local_e8;
  ulonglong local_d8;
  char local_d0;
  undefined8 local_cf;
  longlong local_c7;
  ulonglong local_bf;
  longlong local_b7;
  longlong local_af;
  undefined8 local_a7;
  undefined2 local_9b;
  undefined8 local_99;
  undefined8 local_91;
  undefined8 local_89;
  undefined8 local_81;
  undefined8 local_79;
  undefined8 local_71;
  undefined8 local_69;
  ulonglong local_58;
  
  local_e8 = 0xfffffffffffffffe;
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_148;
  uVar5 = local_58;
  if (((param_1 != (HANDLE)0x0) && (param_4 != 0)) && (0 < param_5)) {
    uVar11 = 0;
    local_114 = 0;
    local_d8 = 0x424c534f42444154;
    local_d0 = '\x05';
    local_cf = 0;
    local_c7 = 0;
    local_bf = 0;
    local_b7 = 0;
    local_af = 0;
    local_a7 = 0;
    local_9b = 0;
    local_99 = 0;
    local_91 = 0;
    local_89 = 0;
    local_81 = 0;
    local_79 = 0;
    local_71 = 0;
    local_69 = 0;
    local_f8 = param_3;
    BVar2 = ReadFile(param_1,&local_d8,0x77,&local_114,(LPOVERLAPPED)0x0);
    uVar5 = CONCAT44(extraout_var,BVar2);
    if (((BVar2 != 0) && (uVar5 = local_d8, local_d8 == 0x424c534f42444154)) && (local_d0 == '\x05')
       ) {
      iVar8 = param_2 + -0x77;
      lpBuffer = operator_new__((longlong)(int)local_a7);
      uVar5 = 0;
      if (lpBuffer != (void *)0x0) {
        if ((local_af == 0) || (local_b7 == 0)) {
LAB_7ff6ce74aac4:
          if (((local_bf != 0) && (local_c7 != 0)) && (local_bf != 0)) {
            do {
              plVar4 = (longlong *)0x0;
              local_118[0] = '\0';
              local_108[0] = 0;
              local_110[0] = 0;
              local_10c[0] = 0;
              local_104 = 0;
              BVar2 = ReadFile(param_1,local_118,1,&local_114,(LPOVERLAPPED)0x0);
              if ((((BVar2 == 0) || (iVar8 + -1 < 0)) ||
                  (((BVar2 = ReadFile(param_1,local_108,2,&local_114,(LPOVERLAPPED)0x0), BVar2 == 0
                    || ((iVar8 + -3 < 0 ||
                        (BVar2 = ReadFile(param_1,local_110,2,&local_114,(LPOVERLAPPED)0x0),
                        BVar2 == 0)))) || (iVar8 + -5 < 0)))) ||
                 ((((BVar2 = ReadFile(param_1,local_10c,2,&local_114,(LPOVERLAPPED)0x0), BVar2 == 0
                    || (iVar8 + -7 < 0)) ||
                   (BVar2 = ReadFile(param_1,&local_104,4,&local_114,(LPOVERLAPPED)0x0), BVar2 == 0)
                   ) || (iVar8 + -0xb < 0)))) goto LAB_7ff6ce74aa96;
              if (0 < param_5) {
                plVar6 = (longlong *)(param_4 + 8);
                plVar7 = plVar4;
                plVar10 = plVar4;
                do {
                  if ((*plVar6 != 0) && (*(short *)(*plVar6 + 8) == local_108[0])) {
                    puVar9 = (undefined8 *)((longlong)(int)plVar10 * 0x60 + param_4);
                    if (puVar9 == (undefined8 *)0x0) break;
                    if ((*(short *)(puVar9[1] + 10) != local_110[0]) ||
                       (*(short *)(puVar9[1] + 0xc) != local_10c[0])) goto LAB_7ff6ce74aa96;
                    if (local_118[0] == '\x01') {
                      ppuVar3 = DataReader_GetAllocator(0);
                      local_100 = (undefined8 *)
                                  (**(code **)*ppuVar3)
                                            (ppuVar3,0x58,L"src\\BinaryDataFile.cpp",0x4c0);
                      local_f0 = local_100;
                      if (local_100 != (undefined8 *)0x0) {
                        plVar4 = AutoKeyTable_Constructor(local_100);
                      }
                    }
                    else {
                      if (local_118[0] != '\x02') break;
                      ppuVar3 = DataReader_GetAllocator(0);
                      local_100 = (undefined8 *)
                                  (**(code **)*ppuVar3)
                                            (ppuVar3,0x70,L"src\\BinaryDataFile.cpp",0x4c4);
                      local_f0 = local_100;
                      if (local_100 != (undefined8 *)0x0) {
                        plVar4 = AssociativeTable_Constructor(local_100);
                      }
                    }
                    if (plVar4 != (longlong *)0x0) {
                      (**(code **)(*plVar4 + 0x60))(plVar4,puVar9[1]);
                      BVar2 = ReadFile(param_1,lpBuffer,local_104,&local_114,(LPOVERLAPPED)0x0);
                      if (BVar2 == 0) goto LAB_7ff6ce74aa96;
                      cVar1 = (**(code **)(*plVar4 + 0x20))(plVar4,local_f8,puVar9,lpBuffer);
                      if (cVar1 == '\0') {
                        (**(code **)*plVar4)(plVar4,0);
                        ppuVar3 = DataReader_GetAllocator(0);
                        (**(code **)(*ppuVar3 + 0x10))
                                  (ppuVar3,plVar4,L"src\\BinaryDataFile.cpp",0x4e8);
                      }
                      else {
                        *puVar9 = plVar4;
                        *(undefined1 *)(puVar9 + 0xb) = 1;
                      }
                    }
                    break;
                  }
                  plVar10 = (longlong *)(ulonglong)((int)plVar10 + 1);
                  plVar7 = (longlong *)((longlong)plVar7 + 1);
                  plVar6 = plVar6 + 0xc;
                } while ((longlong)plVar7 < (longlong)param_5);
              }
              iVar8 = (iVar8 + -0xb) - local_104;
              if (iVar8 < 0) goto LAB_7ff6ce74aa96;
              uVar11 = uVar11 + 1;
            } while (uVar11 < local_bf);
          }
          operator_delete__(lpBuffer);
          return CONCAT71((int7)((ulonglong)extraout_RAX_00 >> 8),1);
        }
        BVar2 = ReadFile(param_1,lpBuffer,(DWORD)local_b7,&local_114,(LPOVERLAPPED)0x0);
        if ((BVar2 != 0) &&
           (cVar1 = (**(code **)(*param_6 + 0x30))(param_6,lpBuffer,(longlong)iVar8,local_af),
           cVar1 != '\0')) {
          iVar8 = iVar8 - (DWORD)local_b7;
          if (-1 < iVar8) goto LAB_7ff6ce74aac4;
        }
LAB_7ff6ce74aa96:
        operator_delete__(lpBuffer);
        uVar5 = extraout_RAX;
      }
    }
  }
  return uVar5 & 0xffffffffffffff00;
}



// ===== sub_4ADE0  BinaryDataFile_LoadMemoryWrapper  size=219 =====

ulonglong BinaryDataFile_LoadMemoryWrapper
                    (longlong *param_1,ulonglong *param_2,int param_3,undefined8 param_4,
                    longlong *param_5,int param_6,char param_7,longlong *param_8)

{
  int iVar1;
  ulonglong uVar2;
  longlong lVar3;
  
  lVar3 = (longlong)param_6;
  uVar2 = BinaryDataFile_LoadMemory
                    (param_2,param_3,param_4,(longlong)param_5,param_6,param_7,param_8);
  if ((char)uVar2 == '\0') {
    (**(code **)(*param_8 + 0x18))(param_8);
    if (0 < param_6) {
      do {
        *(undefined1 *)(param_5 + 0xb) = 0;
        if ((longlong *)*param_5 != (longlong *)0x0) {
          iVar1 = (**(code **)(*(longlong *)*param_5 + 8))();
          if (iVar1 - 1U < 2) {
            (**(code **)(*param_1 + 0x28))(param_1,param_5);
          }
        }
        param_5 = param_5 + 0xc;
        lVar3 = lVar3 + -1;
      } while (lVar3 != 0);
    }
  }
  return uVar2 & 0xff;
}



// ===== sub_4AEC0  BinaryDataFile_LoadFileWrapper  size=203 =====

ulonglong BinaryDataFile_LoadFileWrapper
                    (longlong *param_1,HANDLE param_2,int param_3,undefined8 param_4,
                    longlong *param_5,int param_6,undefined8 param_7,longlong *param_8)

{
  int iVar1;
  ulonglong uVar2;
  longlong lVar3;
  
  lVar3 = (longlong)param_6;
  uVar2 = BinaryDataFile_LoadFile(param_2,param_3,param_4,(longlong)param_5,param_6,param_8);
  if ((char)uVar2 == '\0') {
    (**(code **)(*param_8 + 0x18))(param_8);
    if (0 < param_6) {
      do {
        *(undefined1 *)(param_5 + 0xb) = 0;
        if ((longlong *)*param_5 != (longlong *)0x0) {
          iVar1 = (**(code **)(*(longlong *)*param_5 + 8))();
          if (iVar1 - 1U < 2) {
            (**(code **)(*param_1 + 0x28))(param_1,param_5);
          }
        }
        param_5 = param_5 + 0xc;
        lVar3 = lVar3 + -1;
      } while (lVar3 != 0);
    }
  }
  return uVar2 & 0xff;
}



// ===== sub_4AF90  BinaryDataFile_OpenMemory  size=517 =====

ulonglong BinaryDataFile_OpenMemory
                    (LPCWSTR param_1,char param_2,longlong *param_3,undefined8 param_4,
                    longlong *param_5,int param_6,longlong *param_7)

{
  DWORD DVar1;
  BOOL BVar2;
  uint7 uVar5;
  HANDLE hFile;
  undefined4 extraout_var;
  undefined **ppuVar3;
  ulonglong *lpBuffer;
  undefined4 extraout_var_00;
  ulonglong uVar4;
  undefined1 uStack0000000000000000;
  DWORD local_res8 [2];
  DWORD local_38 [4];
  
  uVar5 = (uint7)((ulonglong)&uStack0000000000000000 >> 8);
  if ((param_1 == (LPCWSTR)0x0) || (*param_1 == L'\0')) {
    return (ulonglong)uVar5 << 8;
  }
  if ((param_5 == (longlong *)0x0) || (param_6 < 1)) {
    uVar4 = (ulonglong)uVar5 << 8;
  }
  else {
    hFile = CreateFileW(param_1,0x80000000,1,(LPSECURITY_ATTRIBUTES)0x0,3,0x80,(HANDLE)0x0);
    if (hFile != (HANDLE)0xffffffffffffffff) {
      DVar1 = SetFilePointer(hFile,0,(PLONG)0x0,0);
      if (DVar1 != 0xffffffff) {
        local_res8[0] = 0;
        DVar1 = GetFileSize(hFile,local_res8);
        if (DVar1 != 0) {
          ppuVar3 = DataReader_GetAllocator(1);
          lpBuffer = (ulonglong *)
                     (**(code **)*ppuVar3)(ppuVar3,DVar1,L"src\\BinaryDataFile.cpp",0x6e);
          if (lpBuffer != (ulonglong *)0x0) {
            local_38[0] = 0;
            BVar2 = ReadFile(hFile,lpBuffer,DVar1,local_38,(LPOVERLAPPED)0x0);
            if (BVar2 != 0) {
              uVar4 = BinaryDataFile_LoadMemoryWrapper
                                (param_3,lpBuffer,DVar1,param_4,param_5,param_6,param_2,param_7);
              ppuVar3 = DataReader_GetAllocator(1);
              (**(code **)(*ppuVar3 + 0x10))(ppuVar3,lpBuffer,L"src\\BinaryDataFile.cpp",0x8f);
              CloseHandle(hFile);
              return uVar4 & 0xff;
            }
            ppuVar3 = DataReader_GetAllocator(1);
            (**(code **)(*ppuVar3 + 0x10))(ppuVar3,lpBuffer,L"src\\BinaryDataFile.cpp",0x7c);
          }
          BVar2 = CloseHandle(hFile);
          return CONCAT44(extraout_var_00,BVar2) & 0xffffffffffffff00;
        }
      }
      BVar2 = CloseHandle(hFile);
      hFile = (HANDLE)CONCAT44(extraout_var,BVar2);
    }
    uVar4 = (ulonglong)hFile & 0xffffffffffffff00;
  }
  return uVar4;
}



// ===== sub_4B1A0  BinaryDataFile_OpenFile  size=314 =====

ulonglong BinaryDataFile_OpenFile
                    (LPCWSTR param_1,undefined1 param_2,longlong *param_3,undefined8 param_4,
                    longlong *param_5,int param_6,longlong *param_7)

{
  DWORD DVar1;
  BOOL BVar2;
  uint7 uVar4;
  HANDLE hFile;
  undefined4 extraout_var;
  ulonglong uVar3;
  undefined1 uStack0000000000000000;
  DWORD local_res8 [2];
  undefined8 uVar5;
  
  uVar4 = (uint7)((ulonglong)&uStack0000000000000000 >> 8);
  if ((param_1 == (LPCWSTR)0x0) || (*param_1 == L'\0')) {
    return (ulonglong)uVar4 << 8;
  }
  if ((param_5 == (longlong *)0x0) || (param_6 < 1)) {
    uVar3 = (ulonglong)uVar4 << 8;
  }
  else {
    uVar5 = 0;
    hFile = CreateFileW(param_1,0x80000000,1,(LPSECURITY_ATTRIBUTES)0x0,3,0x80,(HANDLE)0x0);
    if (hFile != (HANDLE)0xffffffffffffffff) {
      DVar1 = SetFilePointer(hFile,0,(PLONG)0x0,0);
      if (DVar1 != 0xffffffff) {
        local_res8[0] = 0;
        DVar1 = GetFileSize(hFile,local_res8);
        if (DVar1 != 0) {
          uVar3 = BinaryDataFile_LoadFileWrapper
                            (param_3,hFile,DVar1,param_4,param_5,param_6,
                             CONCAT71((int7)((ulonglong)uVar5 >> 8),param_2),param_7);
          CloseHandle(hFile);
          return uVar3 & 0xff;
        }
      }
      BVar2 = CloseHandle(hFile);
      hFile = (HANDLE)CONCAT44(extraout_var,BVar2);
    }
    uVar3 = (ulonglong)hFile & 0xffffffffffffff00;
  }
  return uVar3;
}



// ===== sub_4B2E0  AssociativeIterator_Get  size=49 =====

undefined8 AssociativeIterator_Get(longlong *param_1)

{
  char cVar1;
  
  cVar1 = (**(code **)(*param_1 + 0x10))();
  if (cVar1 == '\0') {
    return 0;
  }
  return *(undefined8 *)(param_1[1] + 8 + (longlong)(int)param_1[2] * 0x10);
}


