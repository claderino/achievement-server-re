// #### module: DataReaderImpl.cpp   (29 functions) ####

// ===== sub_3CFC0  DataReader_CreateElReader  size=79 =====

undefined8 * DataReader_CreateElReader(void)

{
  undefined **ppuVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  
  uVar3 = 0xfffffffffffffffe;
  ppuVar1 = DataReader_GetAllocator(0);
  puVar2 = (undefined8 *)(**(code **)*ppuVar1)(ppuVar1,0x28,L"src\\DataReaderImpl.cpp",0x39,uVar3);
  if (puVar2 == (undefined8 *)0x0) {
    puVar2 = (undefined8 *)0x0;
  }
  else {
    puVar2 = ElReader_Constructor(puVar2);
  }
  return puVar2;
}



// ===== sub_3D010  DataReader_CreateAliasMap  size=79 =====

undefined8 * DataReader_CreateAliasMap(void)

{
  undefined **ppuVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  
  uVar3 = 0xfffffffffffffffe;
  ppuVar1 = DataReader_GetAllocator(0);
  puVar2 = (undefined8 *)(**(code **)*ppuVar1)(ppuVar1,0x48,L"src\\DataReaderImpl.cpp",0x4c,uVar3);
  if (puVar2 == (undefined8 *)0x0) {
    puVar2 = (undefined8 *)0x0;
  }
  else {
    puVar2 = AliasMap_Constructor(puVar2);
  }
  return puVar2;
}



// ===== sub_3D060  DataReader_CreateQuestTable  size=79 =====

undefined8 * DataReader_CreateQuestTable(void)

{
  undefined **ppuVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  
  uVar3 = 0xfffffffffffffffe;
  ppuVar1 = DataReader_GetAllocator(0);
  puVar2 = (undefined8 *)(**(code **)*ppuVar1)(ppuVar1,0x28,L"src\\DataReaderImpl.cpp",0x5f,uVar3);
  if (puVar2 == (undefined8 *)0x0) {
    puVar2 = (undefined8 *)0x0;
  }
  else {
    puVar2 = QuestTable_Constructor(puVar2);
  }
  return puVar2;
}



// ===== sub_3D0B0  DataReader_DestroyQuestTable  size=70 =====

void DataReader_DestroyQuestTable(undefined8 param_1,longlong *param_2)

{
  undefined8 *puVar1;
  undefined **ppuVar2;
  
  puVar1 = (undefined8 *)*param_2;
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,0);
    ppuVar2 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar2 + 0x10))(ppuVar2,*param_2,L"src\\DataReaderImpl.cpp",0x69);
    *param_2 = 0;
  }
  return;
}



// ===== sub_3D100  DataReader_LoadXml  size=458 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1
DataReader_LoadXml(longlong *param_1,undefined8 param_2,longlong param_3,longlong param_4,
                  int param_5,longlong *param_6,char param_7)

{
  undefined1 uVar1;
  char cVar2;
  wchar_t *pwVar3;
  longlong *plVar4;
  longlong lVar5;
  int iVar6;
  longlong lVar7;
  undefined1 auStackY_e8 [32];
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  ulonglong local_58;
  
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_e8;
  if (param_4 == 0) {
    uVar1 = 0;
  }
  else {
    lVar7 = (longlong)param_5;
    cVar2 = (**(code **)(*param_1 + 0x38))(param_1,param_2,param_4,param_5);
    uVar1 = 0;
    if (cVar2 != '\0') {
      if (0 < param_5) {
        plVar4 = (longlong *)(param_4 + 0x38);
        do {
          if (((plVar4[-6] != 0) && (plVar4[-7] != 0)) && (*plVar4 != 0)) {
            iVar6 = 0;
            if (0 < (int)plVar4[1]) {
              lVar5 = 0;
              do {
                if (*(longlong **)(lVar5 + *plVar4) != (longlong *)0x0) {
                  pwVar3 = (wchar_t *)(**(code **)(**(longlong **)(lVar5 + *plVar4) + 0x10))();
                  local_a8 = 0;
                  local_a0 = 0;
                  local_98 = 0;
                  local_90 = 0;
                  local_88 = 0;
                  local_80 = 0;
                  local_78 = 0;
                  local_70 = 0;
                  local_68 = 0;
                  ElReader_ReadColumnRequired
                            (param_3,pwVar3,&PTR_u_version_7ff6ce752c10,(longlong)&local_a8,param_6,
                             '\0');
                }
                iVar6 = iVar6 + 1;
                lVar5 = lVar5 + 8;
              } while (iVar6 < (int)plVar4[1]);
            }
            (**(code **)(*(longlong *)plVar4[-7] + 0x10))
                      ((longlong *)plVar4[-7],param_2,param_3,plVar4 + -7);
          }
          plVar4 = plVar4 + 0xc;
          lVar7 = lVar7 + -1;
        } while (lVar7 != 0);
      }
      if (param_7 != '\0') {
        (**(code **)(*param_6 + 0x28))(param_6);
      }
      uVar1 = 1;
    }
  }
  return uVar1;
}



// ===== sub_3D2D0  DataReader_InternalCtorA  size=11 =====

void DataReader_InternalCtorA(undefined8 *param_1)

{
  *param_1 = &PTR_DataReader_InternalDtorA_7ff6ce7528a8;
  return;
}



// ===== sub_3D2E0  DataReader_LoadBinaryPairA  size=188 =====

ulonglong DataReader_LoadBinaryPairA
                    (longlong *param_1,LPCWSTR param_2,LPCWSTR param_3,undefined8 param_4,
                    longlong *param_5,int param_6,longlong *param_7)

{
  ulonglong uVar1;
  
  uVar1 = BinaryDataFile_OpenMemory(param_2,'\0',param_1,param_4,param_5,param_6,param_7);
  if ((char)uVar1 == '\0') {
LAB_7ff6ce73d34a:
    uVar1 = uVar1 & 0xffffffffffffff00;
  }
  else {
    if (param_3 != (LPCWSTR)0x0) {
      uVar1 = BinaryDataFile_OpenMemory(param_3,'\x01',param_1,param_4,param_5,param_6,param_7);
      if ((char)uVar1 == '\0') goto LAB_7ff6ce73d34a;
    }
    uVar1 = CONCAT71((int7)(uVar1 >> 8),1);
  }
  return uVar1;
}



// ===== sub_3D3A0  DataReader_LoadBinaryPairB  size=188 =====

ulonglong DataReader_LoadBinaryPairB
                    (longlong *param_1,LPCWSTR param_2,LPCWSTR param_3,undefined8 param_4,
                    longlong *param_5,int param_6,longlong *param_7)

{
  ulonglong uVar1;
  
  uVar1 = BinaryDataFile_OpenFile(param_2,0,param_1,param_4,param_5,param_6,param_7);
  if ((char)uVar1 == '\0') {
LAB_7ff6ce73d40a:
    uVar1 = uVar1 & 0xffffffffffffff00;
  }
  else {
    if (param_3 != (LPCWSTR)0x0) {
      uVar1 = BinaryDataFile_OpenFile(param_3,1,param_1,param_4,param_5,param_6,param_7);
      if ((char)uVar1 == '\0') goto LAB_7ff6ce73d40a;
    }
    uVar1 = CONCAT71((int7)(uVar1 >> 8),1);
  }
  return uVar1;
}



// ===== sub_3D460  DataReader_LoadBinaryForward  size=76 =====

void DataReader_LoadBinaryForward
               (longlong *param_1,ulonglong *param_2,int param_3,undefined8 param_4,
               longlong *param_5,int param_6,char param_7,longlong *param_8)

{
  BinaryDataFile_LoadMemoryWrapper(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
  return;
}



// ===== sub_3D4B0  DataReader_ReleaseDocuments  size=147 =====

void DataReader_ReleaseDocuments(undefined8 param_1,longlong *param_2,longlong *param_3)

{
  undefined **ppuVar1;
  longlong lVar2;
  int iVar3;
  
  if (*param_3 != 0) {
    iVar3 = 0;
    if (0 < (int)param_3[1]) {
      lVar2 = 0;
      do {
        (**(code **)(*param_2 + 0x40))(param_2,*(undefined8 *)(*param_3 + lVar2));
        iVar3 = iVar3 + 1;
        lVar2 = lVar2 + 8;
      } while (iVar3 < (int)param_3[1]);
    }
    ppuVar1 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar1 + 0x10))(ppuVar1,*param_3,L"src\\DataReaderImpl.cpp",0x2ab);
    *param_3 = 0;
    *(undefined4 *)(param_3 + 1) = 0;
  }
  return;
}



// ===== sub_3D550  DataReader_DebugPrintf  size=119 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void DataReader_DebugPrintf(void)

{
  wchar_t *in_stack_00000028;
  char cStack0000000000000030;
  undefined1 auStackY_858 [32];
  wchar_t local_828 [1032];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_858;
  _vsnwprintf_s(local_828,0x401,0x400,in_stack_00000028,&cStack0000000000000030);
  wprintf(L"{%s} %s\r\n");
  return;
}



// ===== sub_3D5D0  DataReader_ManagerCtor  size=14 =====

undefined8 * DataReader_ManagerCtor(undefined8 *param_1)

{
  *param_1 = &PTR_DataReader_CreateElReader_7ff6ce7528c0;
  return param_1;
}



// ===== sub_3D5E0  DataReader_DestroyElReader  size=80 =====

void DataReader_DestroyElReader(undefined8 param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  undefined **ppuVar2;
  
  puVar1 = (undefined8 *)*param_2;
  if (puVar1 != (undefined8 *)0x0) {
    ElReader_InternalDtor(puVar1);
    ppuVar2 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar2 + 0x10))(ppuVar2,puVar1,L"src\\DataReaderImpl.cpp",0x45);
    *param_2 = 0;
  }
  return;
}



// ===== sub_3D630  DataReader_DestroyAliasMap  size=80 =====

void DataReader_DestroyAliasMap(undefined8 param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  undefined **ppuVar2;
  
  puVar1 = (undefined8 *)*param_2;
  if (puVar1 != (undefined8 *)0x0) {
    AliasMap_Destructor(puVar1);
    ppuVar2 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar2 + 0x10))(ppuVar2,puVar1,L"src\\DataReaderImpl.cpp",0x58);
    *param_2 = 0;
  }
  return;
}



// ===== sub_3D680  DataReader_FinalizeTableForward  size=58 =====

void DataReader_FinalizeTableForward
               (undefined8 param_1,longlong *param_2,undefined8 param_3,undefined8 param_4,
               undefined8 param_5,undefined8 param_6)

{
  (**(code **)(*param_2 + 0x18))(param_2,param_3,param_4,param_5,param_6);
  return;
}



// ===== sub_3D6C0  DataReader_InternalDtorA  size=38 =====

undefined8 * DataReader_InternalDtorA(undefined8 *param_1,byte param_2)

{
  *param_1 = &PTR_DataReader_InternalDtorA_7ff6ce7528a8;
  if ((param_2 & 1) != 0) {
    AchievementEvent_NoopHandler();
  }
  return param_1;
}



// ===== sub_3D6F0  DataReader_FinalizeTables  size=197 =====

ulonglong DataReader_FinalizeTables
                    (undefined8 param_1,longlong *param_2,undefined8 param_3,longlong param_4,
                    int param_5,undefined8 param_6,longlong *param_7)

{
  ulonglong in_RAX;
  longlong *plVar1;
  longlong lVar2;
  
  if (param_4 == 0) {
    return in_RAX & 0xffffffffffffff00;
  }
  lVar2 = (longlong)param_5;
  if (0 < lVar2) {
    plVar1 = (longlong *)(param_4 + 0x38);
    do {
      if (plVar1[-6] != 0) {
        if (plVar1[-7] != 0) {
          if ((char)plVar1[4] == '\0') {
            if (*plVar1 == 0) goto LAB_7ff6ce73d78d;
            (**(code **)(*param_7 + 8))(param_7,plVar1[-7],param_2,param_3,plVar1 + -7,param_6);
          }
          in_RAX = DataReader_ReleaseDocuments(param_1,param_2,plVar1);
        }
      }
LAB_7ff6ce73d78d:
      plVar1 = plVar1 + 0xc;
      lVar2 = lVar2 + -1;
    } while (lVar2 != 0);
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}



// ===== sub_3D7C0  DataReader_LoadTables  size=905 =====

ulonglong DataReader_LoadTables
                    (undefined8 param_1,longlong *param_2,longlong param_3,int param_4,
                    undefined8 param_5,undefined1 param_6,longlong *param_7)

{
  int iVar1;
  uint uVar2;
  ulonglong in_RAX;
  undefined **ppuVar3;
  longlong lVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong lVar7;
  undefined8 uVar8;
  longlong lVar9;
  longlong *plVar10;
  uint uVar11;
  int iVar12;
  uint local_res18 [4];
  
  lVar9 = (longlong)param_4;
  if (param_3 != 0) {
    uVar11 = 0x1000;
    ppuVar3 = DataReader_GetAllocator(1);
    lVar4 = (**(code **)*ppuVar3)(ppuVar3,0x1000,L"src\\DataReaderImpl.cpp",0x214);
    in_RAX = 0;
    if (lVar4 != 0) {
      if (0 < param_4) {
        plVar10 = (longlong *)(param_3 + 0x38);
        do {
          if ((plVar10[-6] != 0) && ((char)plVar10[4] == '\0')) {
            DataReader_ReleaseDocuments(param_1,param_2,plVar10);
            if (plVar10[-7] == 0) {
              if (*(char *)(plVar10[-6] + 0x28) == '\0') {
                ppuVar3 = DataReader_GetAllocator(0);
                puVar5 = (undefined8 *)
                         (**(code **)*ppuVar3)(ppuVar3,0x70,L"src\\DataReaderImpl.cpp",0x24e);
                if (puVar5 == (undefined8 *)0x0) {
                  plVar6 = (longlong *)0x0;
                }
                else {
                  plVar6 = AssociativeTable_Constructor(puVar5);
                }
              }
              else {
                ppuVar3 = DataReader_GetAllocator(0);
                puVar5 = (undefined8 *)
                         (**(code **)*ppuVar3)(ppuVar3,0x58,L"src\\DataReaderImpl.cpp",0x24b);
                if (puVar5 == (undefined8 *)0x0) {
                  plVar6 = (longlong *)0x0;
                }
                else {
                  plVar6 = AutoKeyTable_Constructor(puVar5);
                }
              }
              if (plVar6 != (longlong *)0x0) {
                plVar10[-7] = (longlong)plVar6;
                (**(code **)(*plVar6 + 0x60))(plVar6,plVar10[-6]);
                (**(code **)(*plVar6 + 0x78))(plVar6,param_6);
              }
              if (plVar10[-7] == 0) goto LAB_7ff6ce73dafe;
            }
            iVar12 = 8;
            ppuVar3 = DataReader_GetAllocator(1);
            puVar5 = (undefined8 *)
                     (**(code **)*ppuVar3)(ppuVar3,0x40,L"src\\DataReaderImpl.cpp",0x261);
            *plVar10 = (longlong)puVar5;
            if (puVar5 != (undefined8 *)0x0) {
              *puVar5 = 0;
              puVar5[1] = 0;
              puVar5[2] = 0;
              puVar5[3] = 0;
              puVar5[4] = 0;
              puVar5[5] = 0;
              puVar5[6] = 0;
              puVar5[7] = 0;
              plVar6 = (longlong *)(**(code **)(*param_2 + 0x20))(param_2);
              iVar1 = (**(code **)*plVar6)(plVar6,plVar10[-5],plVar10[-4],(char)plVar10[-3]);
              if (iVar1 == 0) {
LAB_7ff6ce73d9e0:
                do {
                  uVar2 = (**(code **)(*plVar6 + 0x10))(plVar6);
                  if (uVar11 < uVar2) {
                    do {
                      uVar11 = uVar11 * 2;
                      uVar2 = (**(code **)(*plVar6 + 0x10))(plVar6);
                    } while (uVar11 < uVar2);
                    ppuVar3 = DataReader_GetAllocator(1);
                    lVar4 = (**(code **)(*ppuVar3 + 8))
                                      (ppuVar3,lVar4,uVar11,L"src\\DataReaderImpl.cpp",0x285);
                  }
                  local_res18[0] = uVar11;
                  iVar1 = (**(code **)(*plVar6 + 8))(plVar6,lVar4,local_res18);
                  if (iVar1 == 0) {
                    if (iVar12 <= (int)plVar10[1]) {
                      do {
                        iVar12 = iVar12 * 2;
                        ppuVar3 = DataReader_GetAllocator(1);
                        lVar7 = (**(code **)(*ppuVar3 + 8))
                                          (ppuVar3,*plVar10,(longlong)iVar12 << 3,
                                           L"src\\DataReaderImpl.cpp",0x28c);
                        *plVar10 = lVar7;
                      } while (iVar12 <= (int)plVar10[1]);
                    }
                    lVar7 = *param_2;
                    uVar8 = (**(code **)(*plVar6 + 0x18))(plVar6);
                    uVar8 = (**(code **)(lVar7 + 0x38))(param_2,lVar4,local_res18[0],uVar8);
                    *(undefined8 *)(*plVar10 + (longlong)(int)plVar10[1] * 8) = uVar8;
                    if (*(longlong *)(*plVar10 + (longlong)(int)plVar10[1] * 8) != 0) {
                      *(int *)(plVar10 + 1) = (int)plVar10[1] + 1;
                    }
                  }
                  iVar1 = (**(code **)(*plVar6 + 0x20))(plVar6);
                } while (iVar1 == 0);
                (**(code **)(*plVar6 + 0x28))(plVar6);
              }
              else if (param_7 != (longlong *)0x0) {
                plVar6 = (longlong *)(**(code **)(*param_7 + 0x20))();
                iVar1 = (**(code **)*plVar6)(plVar6,plVar10[-5],plVar10[-4],(char)plVar10[-3]);
                if (iVar1 == 0) goto LAB_7ff6ce73d9e0;
              }
            }
          }
LAB_7ff6ce73dafe:
          plVar10 = plVar10 + 0xc;
          lVar9 = lVar9 + -1;
        } while (lVar9 != 0);
      }
      ppuVar3 = DataReader_GetAllocator(1);
      uVar8 = (**(code **)(*ppuVar3 + 0x10))(ppuVar3,lVar4,L"src\\DataReaderImpl.cpp",0x29f);
      return CONCAT71((int7)((ulonglong)uVar8 >> 8),1);
    }
  }
  return in_RAX & 0xffffffffffffff00;
}



// ===== sub_3DB50  DataReader_GetHeap0  size=94 =====

undefined ** DataReader_GetHeap0(void)

{
  if ((DAT_7ff6ce7b67a8 & 1) == 0) {
    DAT_7ff6ce7b67a8 = DAT_7ff6ce7b67a8 | 1;
    DataReader_HeapConstructor(&PTR_PTR_7ff6ce7b6798);
    PTR_PTR_7ff6ce7b6798 = (undefined *)&PTR_LAB_7ff6ce752888;
    atexit(FUN_7ff6ce751990);
  }
  return &PTR_PTR_7ff6ce7b6798;
}



// ===== sub_3DBB0  DataReader_GetHeap1  size=94 =====

undefined ** DataReader_GetHeap1(void)

{
  if ((DAT_7ff6ce7b67c0 & 1) == 0) {
    DAT_7ff6ce7b67c0 = DAT_7ff6ce7b67c0 | 1;
    DataReader_HeapConstructor(&PTR_PTR_7ff6ce7b67b0);
    PTR_PTR_7ff6ce7b67b0 = (undefined *)&PTR_LAB_7ff6ce752888;
    atexit(FUN_7ff6ce7519a0);
  }
  return &PTR_PTR_7ff6ce7b67b0;
}



// ===== sub_3DC10  DataReader_SetupImpl  size=136 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
DataReader_SetupImpl(undefined4 param_1,undefined *param_2,undefined **param_3,undefined **param_4)

{
  ulonglong uVar1;
  
  if (param_2 == (undefined *)0x0) {
    if ((DAT_7ff6ce7b6790 & 1) == 0) {
      DAT_7ff6ce7b6790 = DAT_7ff6ce7b6790 | 1;
      _DAT_7ff6ce7b6788 = &PTR_DataReader_DebugPrintf_7ff6ce7529d0;
    }
    param_2 = &DAT_7ff6ce7b6788;
  }
  DAT_7ff6ce7a4000 = param_1;
  PTR_PTR_7ff6ce7b6780 = param_2;
  if (param_3 == (undefined **)0x0) {
    param_3 = DataReader_GetHeap0();
  }
  if (param_4 == (undefined **)0x0) {
    param_4 = DataReader_GetHeap1();
  }
  DataReader_SetHeap(0,(undefined *)param_3);
  uVar1 = DataReader_SetHeap(1,(undefined *)param_4);
  return CONCAT71((int7)(uVar1 >> 8),1);
}



// ===== sub_3DCA0  DataReader_FinalizeTablesWrapper  size=70 =====

void DataReader_FinalizeTablesWrapper
               (undefined8 param_1,longlong *param_2,undefined8 param_3,longlong param_4,int param_5
               ,undefined8 param_6)

{
  undefined **local_18;
  undefined8 local_10;
  
  local_10 = 0xfffffffffffffffe;
  local_18 = &PTR_DataReader_InternalDtorA_7ff6ce752a20;
  DataReader_FinalizeTables(param_1,param_2,param_3,param_4,param_5,param_6,(longlong *)&local_18);
  return;
}



// ===== sub_3DCF0  DataReader_SetHeap  size=25 =====

ulonglong DataReader_SetHeap(uint param_1,undefined *param_2)

{
  ulonglong in_RAX;
  
  if (param_1 < 2) {
    (&PTR_PTR_7ff6ce7b67c8)[(int)param_1] = param_2;
    return CONCAT71((int7)(int3)(param_1 >> 8),1);
  }
  return in_RAX & 0xffffffffffffff00;
}



// ===== sub_3DD10  DataReader_HeapDestructor  size=21 =====

void DataReader_HeapDestructor(undefined8 *param_1)

{
  *param_1 = &PTR_LAB_7ff6ce752ad0;
                    /* WARNING: Could not recover jumptable at 0x7ff6ce73dd1e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  HeapDestroy((HANDLE)param_1[1]);
  return;
}



// ===== sub_3DD50  DataReader_HeapConstructor  size=53 =====

undefined8 * DataReader_HeapConstructor(undefined8 *param_1)

{
  HANDLE pvVar1;
  
  param_1[1] = 0;
  *param_1 = &PTR_LAB_7ff6ce752ad0;
  pvVar1 = HeapCreate(0,0,0);
  param_1[1] = pvVar1;
  return param_1;
}



// ===== sub_3DD90  DataReader_HeapDeletingDestructor  size=62 =====

undefined8 * DataReader_HeapDeletingDestructor(undefined8 *param_1,uint param_2)

{
  *param_1 = &PTR_LAB_7ff6ce752ad0;
  HeapDestroy((HANDLE)param_1[1]);
  if ((param_2 & 1) != 0) {
    AchievementEvent_NoopHandler();
  }
  return param_1;
}



// ===== sub_3DDD0  DataReader_GetAllocator  size=33 =====

undefined ** DataReader_GetAllocator(uint param_1)

{
  undefined **ppuVar1;
  
  if (param_1 < 2) {
    ppuVar1 = (undefined **)(&PTR_PTR_7ff6ce7b67c8)[(int)param_1];
    if (ppuVar1 == (undefined **)0x0) {
      ppuVar1 = DataReader_GetHeap0();
      return ppuVar1;
    }
  }
  else {
    ppuVar1 = (undefined **)0x0;
  }
  return ppuVar1;
}



// ===== sub_3DE00  ElReader_InternalDtor  size=11 =====

void ElReader_InternalDtor(undefined8 *param_1)

{
  *param_1 = &PTR_ElReader_Initialize_7ff6ce752d90;
  return;
}



// ===== sub_3DE10  ElReader_ElementSize  size=710 =====

int ElReader_ElementSize(undefined8 param_1,char *param_2,longlong param_3)

{
  char cVar1;
  longlong lVar2;
  uint uVar3;
  ulonglong uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  int *piVar7;
  longlong lVar8;
  longlong lVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int *piVar13;
  int iVar14;
  int iVar15;
  longlong lVar16;
  int iVar17;
  longlong lVar18;
  
  if (((param_2 == (char *)0x0) || (*param_2 == -1)) || (*(short *)(param_2 + 4) == 0)) {
    return 0;
  }
  iVar12 = 0;
  iVar17 = 0;
  lVar18 = (longlong)*param_2 * 0x38 + *(longlong *)(param_3 + 0x10);
  plVar5 = *(longlong **)(lVar18 + 0x10);
  if (0 < (short)plVar5[3]) {
    lVar8 = 0;
    do {
      if (((*(char *)(lVar18 + 8) == '\x01') || (*(char *)(lVar8 + 0x11 + *plVar5) == '\0')) &&
         (lVar9 = *plVar5, *(char *)(lVar8 + 0x45 + lVar9) == '\0')) {
        cVar1 = *(char *)(lVar8 + 0x10 + lVar9);
        if (cVar1 == '\a') {
          iVar10 = 0;
          lVar16 = 0;
          if ('\0' < *(char *)(lVar8 + 0x12 + lVar9)) {
            do {
              uVar4 = WideString_Length(*(short **)
                                         (param_2 +
                                         (ulonglong)*(ushort *)(lVar8 + 0x48 + lVar9) +
                                         (ulonglong)*(ushort *)(lVar8 + 0x4a + lVar9) * lVar16));
              iVar10 = iVar10 + 1;
              lVar16 = lVar16 + 1;
              iVar12 = iVar12 + 2 + (int)uVar4 * 2;
            } while (iVar10 < *(char *)(lVar8 + 0x12 + lVar9));
          }
        }
        else if (cVar1 == '\x1a') {
          iVar11 = (int)*(char *)(lVar8 + 0x12 + lVar9);
          iVar14 = 0;
          iVar15 = 0;
          iVar10 = 0;
          lVar16 = 0;
          if (1 < iVar11) {
            uVar6 = (ulonglong)*(ushort *)(lVar8 + 0x48 + lVar9);
            uVar4 = (ulonglong)*(ushort *)(lVar8 + 0x4a + lVar9);
            lVar2 = uVar4 * 2;
            piVar13 = (int *)(param_2 + uVar6);
            piVar7 = (int *)(param_2 + uVar6 + uVar4);
            uVar3 = (iVar11 - 2U >> 1) + 1;
            uVar4 = (ulonglong)uVar3;
            iVar10 = uVar3 * 2;
            lVar16 = uVar4 * 2;
            do {
              iVar14 = iVar14 + *piVar13;
              iVar15 = iVar15 + *piVar7;
              piVar13 = (int *)((longlong)piVar13 + lVar2);
              piVar7 = (int *)((longlong)piVar7 + lVar2);
              uVar4 = uVar4 - 1;
            } while (uVar4 != 0);
          }
          if (iVar10 < iVar11) {
            iVar12 = iVar12 + *(int *)(param_2 +
                                      (ulonglong)*(ushort *)(lVar8 + 0x48 + lVar9) +
                                      (ulonglong)*(ushort *)(lVar8 + 0x4a + lVar9) * lVar16);
          }
          iVar12 = iVar12 + iVar15 + iVar14;
        }
      }
      plVar5 = *(longlong **)(lVar18 + 0x10);
      iVar17 = iVar17 + 1;
      lVar8 = lVar8 + 0x58;
    } while (iVar17 < (short)plVar5[3]);
  }
  if (-1 < *(short *)(param_2 + 2)) {
    iVar17 = 0;
    lVar9 = *(longlong *)(*(longlong *)(lVar18 + 0x10) + 8);
    lVar16 = (longlong)*(short *)(param_2 + 2) * 0x20;
    lVar8 = lVar16 + lVar9;
    if (0 < *(short *)(lVar16 + 0x18 + lVar9)) {
      lVar9 = 0;
      do {
        lVar8 = *(longlong *)(lVar8 + 8);
        if (*(char *)(lVar9 + 0x45 + lVar8) == '\0') {
          cVar1 = *(char *)(lVar9 + 0x10 + lVar8);
          if (cVar1 == '\a') {
            iVar10 = 0;
            lVar16 = 0;
            if ('\0' < *(char *)(lVar9 + 0x12 + lVar8)) {
              do {
                uVar4 = WideString_Length(*(short **)
                                           (param_2 +
                                           (ulonglong)*(ushort *)(lVar9 + 0x48 + lVar8) +
                                           (ulonglong)*(ushort *)(lVar9 + 0x4a + lVar8) * lVar16));
                iVar10 = iVar10 + 1;
                lVar16 = lVar16 + 1;
                iVar12 = iVar12 + 2 + (int)uVar4 * 2;
              } while (iVar10 < *(char *)(lVar9 + 0x12 + lVar8));
            }
          }
          else if (cVar1 == '\x1a') {
            iVar11 = (int)*(char *)(lVar9 + 0x12 + lVar8);
            iVar14 = 0;
            iVar15 = 0;
            iVar10 = 0;
            lVar16 = 0;
            if (1 < iVar11) {
              uVar6 = (ulonglong)*(ushort *)(lVar9 + 0x48 + lVar8);
              uVar4 = (ulonglong)*(ushort *)(lVar9 + 0x4a + lVar8);
              lVar2 = uVar4 * 2;
              piVar13 = (int *)(param_2 + uVar6);
              piVar7 = (int *)(param_2 + uVar6 + uVar4);
              uVar3 = (iVar11 - 2U >> 1) + 1;
              uVar4 = (ulonglong)uVar3;
              iVar10 = uVar3 * 2;
              lVar16 = uVar4 * 2;
              do {
                iVar14 = iVar14 + *piVar13;
                iVar15 = iVar15 + *piVar7;
                piVar13 = (int *)((longlong)piVar13 + lVar2);
                piVar7 = (int *)((longlong)piVar7 + lVar2);
                uVar4 = uVar4 - 1;
              } while (uVar4 != 0);
            }
            if (iVar10 < iVar11) {
              iVar12 = iVar12 + *(int *)(param_2 +
                                        (ulonglong)*(ushort *)(lVar9 + 0x48 + lVar8) +
                                        (ulonglong)*(ushort *)(lVar9 + 0x4a + lVar8) * lVar16);
            }
            iVar12 = iVar12 + iVar15 + iVar14;
          }
        }
        iVar17 = iVar17 + 1;
        lVar9 = lVar9 + 0x58;
        lVar8 = (longlong)*(short *)(param_2 + 2) * 0x20 +
                *(longlong *)(*(longlong *)(lVar18 + 0x10) + 8);
      } while (iVar17 < *(short *)(lVar8 + 0x18));
    }
  }
  return iVar12;
}


