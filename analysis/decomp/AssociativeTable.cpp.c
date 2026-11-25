// #### module: AssociativeTable.cpp   (36 functions) ####

// ===== sub_09570  RedBlackTree_RotateLeft  size=86 =====

void RedBlackTree_RotateLeft(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = *(longlong **)(param_2 + 0x10);
  *(longlong *)(param_2 + 0x10) = *plVar1;
  if (*(char *)(*plVar1 + 0x29) == '\0') {
    *(longlong *)(*plVar1 + 8) = param_2;
  }
  plVar1[1] = *(longlong *)(param_2 + 8);
  if (param_2 == *(longlong *)(*(longlong *)(param_1 + 8) + 8)) {
    *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar1;
    *plVar1 = param_2;
    *(longlong **)(param_2 + 8) = plVar1;
    return;
  }
  plVar2 = *(longlong **)(param_2 + 8);
  if (param_2 == *plVar2) {
    *plVar2 = (longlong)plVar1;
    *plVar1 = param_2;
    *(longlong **)(param_2 + 8) = plVar1;
    return;
  }
  plVar2[2] = (longlong)plVar1;
  *plVar1 = param_2;
  *(longlong **)(param_2 + 8) = plVar1;
  return;
}



// ===== sub_095D0  RedBlackTree_InsertHint  size=527 =====

undefined8 *
RedBlackTree_InsertHint(longlong param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  longlong *plVar10;
  undefined8 local_18 [2];
  
  if (*(longlong *)(param_1 + 0x10) == 0) {
    MapTwo_Insert(param_1,param_2,'\x01',*(undefined8 **)(param_1 + 8),param_4);
    return param_2;
  }
  plVar2 = *(longlong **)(param_1 + 8);
  if (param_3 == (longlong *)*plVar2) {
    if (param_4[3] < param_3[3]) {
      MapTwo_Insert(param_1,param_2,'\x01',param_3,param_4);
      return param_2;
    }
  }
  else {
    if (param_3 == plVar2) {
      if ((longlong)((undefined8 *)plVar2[2])[3] < param_4[3]) {
        MapTwo_Insert(param_1,param_2,'\0',(undefined8 *)plVar2[2],param_4);
        return param_2;
      }
      goto LAB_7ff6ce7097bb;
    }
    lVar3 = param_4[3];
    lVar4 = param_3[3];
    lVar5 = lVar4 - lVar3;
    plVar9 = param_3;
    if (lVar3 < lVar4) {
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
      if (plVar10[3] < lVar3) {
        if (*(char *)(plVar10[2] + 0x29) != '\0') goto LAB_7ff6ce7097a5;
        goto LAB_7ff6ce70970f;
      }
      lVar4 = param_3[3];
      lVar5 = lVar4 - lVar3;
    }
    if (SBORROW8(lVar4,lVar3) != lVar5 < 0) {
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
      if ((plVar9 == plVar2) || (lVar3 < plVar9[3])) {
        if (*(char *)(param_3[2] + 0x29) != '\0') {
          plVar10 = param_3;
LAB_7ff6ce7097a5:
          MapTwo_Insert(param_1,param_2,'\0',plVar10,param_4);
          return param_2;
        }
LAB_7ff6ce70970f:
        MapTwo_Insert(param_1,param_2,'\x01',plVar9,param_4);
        return param_2;
      }
    }
  }
LAB_7ff6ce7097bb:
  puVar8 = RedBlackTree_LowerBoundInsert(param_1,local_18,param_4);
  *param_2 = *puVar8;
  return param_2;
}



// ===== sub_097E0  RedBlackTree_LowerBoundInsert  size=298 =====

undefined8 * RedBlackTree_LowerBoundInsert(longlong param_1,undefined8 *param_2,longlong *param_3)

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
      bVar6 = param_3[3] < plVar7[3];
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
      goto LAB_7ff6ce709847;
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
  if (param_3[3] <= plVar4[3]) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_3,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    *param_2 = plVar4;
    *(undefined1 *)(param_2 + 1) = 0;
    return param_2;
  }
LAB_7ff6ce709847:
  puVar5 = MapTwo_Insert(param_1,&local_res8,bVar6,plVar7,param_3);
  *(undefined1 *)(param_2 + 1) = 1;
  *param_2 = *puVar5;
  return param_2;
}



// ===== sub_09910  RedBlackTree_NodeConstructorA  size=130 =====

undefined8 * RedBlackTree_NodeConstructorA(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x30,
                      L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                      ,0x3c,0xfffffffffffffffe);
  *puVar2 = *(undefined8 *)(param_1 + 8);
  puVar2[1] = *(undefined8 *)(param_1 + 8);
  puVar2[2] = *(undefined8 *)(param_1 + 8);
  *(undefined2 *)(puVar2 + 5) = 0;
  uVar1 = param_2[1];
  if (puVar2 + 3 != (undefined8 *)0x0) {
    puVar2[3] = *param_2;
    puVar2[4] = uVar1;
  }
  return puVar2;
}



// ===== sub_099A0  RedBlackTree_NodeConstructorB  size=127 =====

undefined8 * RedBlackTree_NodeConstructorB(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x30,
                      L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                      ,0x3c,0xfffffffffffffffe);
  *puVar2 = *(undefined8 *)(param_1 + 8);
  puVar2[1] = *(undefined8 *)(param_1 + 8);
  puVar2[2] = *(undefined8 *)(param_1 + 8);
  *(undefined2 *)(puVar2 + 5) = 0;
  uVar1 = param_2[1];
  if (puVar2 + 3 != (undefined8 *)0x0) {
    puVar2[3] = *param_2;
    puVar2[4] = uVar1;
  }
  return puVar2;
}



// ===== sub_45980  RedBlackTree_EraseRangeAlias  size=250 =====

undefined8 *
RedBlackTree_EraseRangeAlias
          (longlong param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 local_res8;
  longlong *local_res18;
  
  plVar2 = *(longlong **)(param_1 + 8);
  if ((param_3 == (longlong *)*plVar2) && (param_4 == plVar2)) {
    RedBlackTree_DestroyAlias(param_1,(longlong *)plVar2[1]);
    *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
    *(undefined8 *)*(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_1 + 8);
    *(longlong *)(*(longlong *)(param_1 + 8) + 0x10) = *(longlong *)(param_1 + 8);
    *(undefined8 *)(param_1 + 0x10) = 0;
    *param_2 = **(undefined8 **)(param_1 + 8);
    return param_2;
  }
  while (param_3 != param_4) {
    local_res18 = param_3;
    if (*(char *)((longlong)param_3 + 0x49) == '\0') {
      local_res18 = (longlong *)param_3[2];
      if (*(char *)((longlong)local_res18 + 0x49) == '\0') {
        cVar1 = *(char *)(*local_res18 + 0x49);
        plVar2 = (longlong *)*local_res18;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar2 + 0x49);
          local_res18 = plVar2;
          plVar2 = (longlong *)*plVar2;
        }
      }
      else {
        cVar1 = *(char *)(param_3[1] + 0x49);
        plVar3 = (longlong *)param_3[1];
        plVar2 = param_3;
        while ((local_res18 = plVar3, cVar1 == '\0' && (plVar2 == (longlong *)local_res18[2]))) {
          cVar1 = *(char *)(local_res18[1] + 0x49);
          plVar3 = (longlong *)local_res18[1];
          plVar2 = local_res18;
        }
      }
    }
    RedBlackTree_EraseAlias(param_1,&local_res8,param_3);
    param_3 = local_res18;
  }
  *param_2 = param_3;
  return param_2;
}



// ===== sub_464D0  RedBlackTree_ClearAlias  size=88 =====

void RedBlackTree_ClearAlias(longlong param_1)

{
  undefined8 uVar1;
  undefined **ppuVar2;
  undefined8 local_res10 [3];
  
  RedBlackTree_EraseRangeAlias
            (param_1,local_res10,(longlong *)**(longlong **)(param_1 + 8),
             *(longlong **)(param_1 + 8));
  uVar1 = *(undefined8 *)(param_1 + 8);
  ppuVar2 = DataReader_GetAllocator(1);
                    /* WARNING: Could not recover jumptable at 0x7ff6ce746524. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*ppuVar2 + 0x10))
            (ppuVar2,uVar1,
             L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
             ,0x4c);
  return;
}



// ===== sub_465F0  RedBlackTree_InitAlias  size=101 =====

longlong RedBlackTree_InitAlias(longlong param_1)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  
  *(undefined8 *)(param_1 + 0x10) = 0;
  ppuVar1 = DataReader_GetAllocator(1);
  uVar2 = (**(code **)*ppuVar1)
                    (ppuVar1,0x50,
                     L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                    );
  *(undefined8 *)(param_1 + 8) = uVar2;
  *(undefined8 *)uVar2 = uVar2;
  *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
  *(longlong *)(*(longlong *)(param_1 + 8) + 0x10) = *(longlong *)(param_1 + 8);
  *(undefined1 *)(*(longlong *)(param_1 + 8) + 0x48) = 1;
  *(undefined1 *)(*(longlong *)(param_1 + 8) + 0x49) = 1;
  return param_1;
}



// ===== sub_46660  AliasMap_Constructor  size=57 =====

undefined8 * AliasMap_Constructor(undefined8 *param_1)

{
  *param_1 = &PTR_LAB_7ff6ce753310;
  RedBlackTree_InitAlias((longlong)(param_1 + 1));
  param_1[7] = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  param_1[6] = 0;
  *(undefined2 *)(param_1 + 5) = 0;
  return param_1;
}



// ===== sub_4B350  AssociativeTable_Clear  size=126 =====

void AssociativeTable_Clear(longlong param_1)

{
  undefined **ppuVar1;
  
  (*(code *)**(undefined8 **)(param_1 + 0x18))();
  if (*(longlong *)(param_1 + 0x58) != 0) {
    ppuVar1 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar1 + 0x10))
              (ppuVar1,*(undefined8 *)(param_1 + 0x58),L"src\\AssociativeTable.cpp",0x2a);
    *(undefined8 *)(param_1 + 0x58) = 0;
  }
  if (*(longlong *)(param_1 + 0x60) != 0) {
    ppuVar1 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar1 + 0x10))
              (ppuVar1,*(undefined8 *)(param_1 + 0x60),L"src\\AssociativeTable.cpp",0x30);
    *(undefined8 *)(param_1 + 0x60) = 0;
  }
  *(undefined8 *)(param_1 + 0x68) = 0;
  return;
}



// ===== sub_4B3D0  AssociativeTable_PrepareRecords  size=328 =====

undefined8
AssociativeTable_PrepareRecords
          (longlong param_1,undefined8 param_2,longlong *param_3,longlong param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  void *pvVar4;
  undefined **ppuVar5;
  longlong lVar6;
  longlong lVar7;
  int iVar8;
  undefined1 local_res8 [4];
  ushort local_resc;
  
  AssociativeTable_Clear(param_1);
  lVar6 = 0;
  iVar8 = 0;
  if (0 < *(int *)(param_4 + 0x40)) {
    lVar7 = 0;
    do {
      plVar2 = *(longlong **)(lVar7 + *(longlong *)(param_4 + 0x38));
      if ((plVar2 != (longlong *)0x0) &&
         (plVar2 = (longlong *)(**(code **)(*plVar2 + 0x10))(), plVar2 != (longlong *)0x0)) {
        for (plVar2 = (longlong *)(**(code **)(*plVar2 + 8))(plVar2); plVar2 != (longlong *)0x0;
            plVar2 = (longlong *)(**(code **)(*plVar2 + 0x10))(plVar2)) {
          plVar3 = (longlong *)(**(code **)(*plVar2 + 0x58))(plVar2);
          cVar1 = (**(code **)(*plVar3 + 8))(plVar3);
          if (cVar1 == '\0') break;
          cVar1 = (**(code **)(*param_3 + 0x10))
                            (param_3,plVar2,*(undefined8 *)(param_4 + 8),local_res8);
          if (-1 < cVar1) {
            *(int *)(param_1 + 0x68) = *(int *)(param_1 + 0x68) + (uint)local_resc;
            if (*(char *)(param_1 + 0x11) != '\0') {
              *(int *)(param_1 + 0x68) = *(int *)(param_1 + 0x68) + 8;
            }
          }
          lVar6 = lVar6 + 1;
        }
      }
      iVar8 = iVar8 + 1;
      lVar7 = lVar7 + 8;
    } while (iVar8 < *(int *)(param_4 + 0x40));
  }
  pvVar4 = (void *)(**(code **)(*(longlong *)(param_1 + 0x18) + 8))(param_1 + 0x18,lVar6);
  if (0 < *(int *)(param_1 + 0x68)) {
    ppuVar5 = DataReader_GetAllocator(0);
    pvVar4 = (void *)(**(code **)*ppuVar5)
                               (ppuVar5,(longlong)*(int *)(param_1 + 0x68),
                                L"src\\AssociativeTable.cpp",0x66);
    *(void **)(param_1 + 0x58) = pvVar4;
    pvVar4 = memset(pvVar4,0,(longlong)*(int *)(param_1 + 0x68));
  }
  return CONCAT71((int7)((ulonglong)pvVar4 >> 8),1);
}



// ===== sub_4B520  AssociativeTable_LoadXmlFlat  size=220 =====

undefined8
AssociativeTable_LoadXmlFlat
          (undefined8 param_1,undefined8 param_2,longlong *param_3,longlong param_4,
          undefined8 param_5)

{
  longlong in_RAX;
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  int iVar4;
  
  iVar4 = 0;
  if (0 < *(int *)(param_4 + 0x40)) {
    lVar3 = 0;
    do {
      in_RAX = *(longlong *)(param_4 + 0x38);
      if (*(longlong **)(in_RAX + lVar3) != (longlong *)0x0) {
        plVar1 = (longlong *)(**(code **)(**(longlong **)(in_RAX + lVar3) + 0x10))();
        in_RAX = 0;
        if (plVar1 != (longlong *)0x0) {
          for (plVar1 = (longlong *)(**(code **)(*plVar1 + 8))(plVar1); in_RAX = 0,
              plVar1 != (longlong *)0x0; plVar1 = (longlong *)(**(code **)(*plVar1 + 0x10))(plVar1))
          {
            plVar2 = (longlong *)(**(code **)(*plVar1 + 0x58))(plVar1);
            in_RAX = (**(code **)(*plVar2 + 8))(plVar2);
            if ((char)in_RAX == '\0') break;
            (**(code **)(*param_3 + 8))(param_3,plVar1,*(undefined8 *)(param_4 + 8),param_5,0);
          }
        }
      }
      iVar4 = iVar4 + 1;
      lVar3 = lVar3 + 8;
    } while (iVar4 < *(int *)(param_4 + 0x40));
  }
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}



// ===== sub_4B600  AssociativeTable_GetInfo  size=175 =====

void AssociativeTable_GetInfo(longlong *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  
  uVar1 = (**(code **)(*param_1 + 8))();
  *param_2 = uVar1;
  uVar1 = (**(code **)(param_1[3] + 0x20))();
  param_2[1] = uVar1;
  param_2[2] = uVar1;
  if ((int)param_1[10] < 1) {
    param_2[3] = 0;
  }
  else {
    param_2[3] = (uint)*(ushort *)(*(longlong *)(param_1[9] + 8) + 4);
  }
  param_2[4] = (int)param_1[0xd];
  param_2[5] = *(undefined4 *)((longlong)param_1 + 0x6c);
  if (((char)param_1[8] != '\0') && (0 < (int)param_1[10])) {
    PointerArray_Serialize
              ((int *)param_1[9],(longlong)(int)param_1[10] << 4,(undefined8 *)(param_2 + 6));
  }
  if (0 < (int)param_1[0xd]) {
    PointerArray_Serialize
              ((int *)param_1[0xb],(longlong)(int)param_1[0xd],(undefined8 *)(param_2 + 10));
  }
  if (0 < *(int *)((longlong)param_1 + 0x6c)) {
    PointerArray_Serialize
              ((int *)param_1[0xc],(longlong)*(int *)((longlong)param_1 + 0x6c),
               (undefined8 *)(param_2 + 10));
  }
  return;
}



// ===== sub_4B6C0  AssociativeTable_FindIteratorByRecord  size=172 =====

undefined8 * AssociativeTable_FindIteratorByRecord(longlong param_1,longlong param_2)

{
  longlong lVar1;
  undefined **ppuVar2;
  undefined8 *puVar3;
  int iVar4;
  
  if ((param_2 == 0) || (*(int *)(param_1 + 0x50) < 1)) {
    return (undefined8 *)0x0;
  }
  ppuVar2 = DataReader_GetAllocator(1);
  puVar3 = (undefined8 *)(**(code **)*ppuVar2)(ppuVar2,0x18,L"src\\AssociativeTable.cpp",0x3a4);
  if (puVar3 == (undefined8 *)0x0) {
    puVar3 = (undefined8 *)0x0;
  }
  else {
    *puVar3 = &PTR_AssociativeIterator_Get_7ff6ce753510;
  }
  lVar1 = *(longlong *)(param_1 + 0x48);
  *(undefined4 *)(puVar3 + 2) = 0;
  puVar3[1] = lVar1;
  iVar4 = *(int *)(param_1 + 0x50);
  *(int *)((longlong)puVar3 + 0x14) = iVar4;
  if (0 < iVar4) {
    do {
      if (*(longlong *)(lVar1 + 8 + (longlong)*(int *)(puVar3 + 2) * 0x10) == param_2) {
        return puVar3;
      }
      iVar4 = *(int *)(puVar3 + 2) + 1;
      *(int *)(puVar3 + 2) = iVar4;
    } while (iVar4 < *(int *)((longlong)puVar3 + 0x14));
  }
  return puVar3;
}



// ===== sub_4B770  AssociativeTable_ReleaseIterator  size=66 =====

void AssociativeTable_ReleaseIterator(undefined8 param_1,undefined8 *param_2)

{
  undefined **ppuVar1;
  
  if (param_2 != (undefined8 *)0x0) {
    *param_2 = &PTR_AssociativeIterator_Get_7ff6ce753510;
    ppuVar1 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar1 + 0x10))(ppuVar1,param_2,L"src\\AssociativeTable.cpp",0x3cf);
  }
  return;
}



// ===== sub_4B7D0  AssociativeIndex_FreeNode  size=51 =====

void AssociativeIndex_FreeNode(longlong param_1)

{
  undefined8 uVar1;
  undefined **ppuVar2;
  
  uVar1 = *(undefined8 *)(param_1 + 8);
  ppuVar2 = DataReader_GetAllocator(1);
                    /* WARNING: Could not recover jumptable at 0x7ff6ce74b7ff. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*ppuVar2 + 0x10))
            (ppuVar2,uVar1,
             L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
             ,0x4c);
  return;
}



// ===== sub_4B810  AssociativeTable_CreateIterator  size=102 =====

undefined8 * AssociativeTable_CreateIterator(longlong param_1)

{
  undefined8 uVar1;
  undefined **ppuVar2;
  undefined8 *puVar3;
  
  if (*(int *)(param_1 + 0x50) == 0) {
    return (undefined8 *)0x0;
  }
  ppuVar2 = DataReader_GetAllocator(1);
  puVar3 = (undefined8 *)(**(code **)*ppuVar2)(ppuVar2,0x18,L"src\\AssociativeTable.cpp",0x381);
  if (puVar3 != (undefined8 *)0x0) {
    *puVar3 = &PTR_AssociativeIterator_Get_7ff6ce753510;
  }
  uVar1 = *(undefined8 *)(param_1 + 0x48);
  *(undefined4 *)(puVar3 + 2) = 0;
  puVar3[1] = uVar1;
  *(undefined4 *)((longlong)puVar3 + 0x14) = *(undefined4 *)(param_1 + 0x50);
  return puVar3;
}



// ===== sub_4B880  AssociativeIndex_DestroyTree  size=108 =====

void AssociativeIndex_DestroyTree(undefined8 param_1,longlong *param_2)

{
  char cVar1;
  longlong *plVar2;
  undefined **ppuVar3;
  
  cVar1 = *(char *)((longlong)param_2 + 0x29);
  while (cVar1 == '\0') {
    AssociativeIndex_DestroyTree(param_1,(longlong *)param_2[2]);
    plVar2 = (longlong *)*param_2;
    ppuVar3 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar3 + 0x10))
              (ppuVar3,param_2,
               L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
               ,0x4c);
    param_2 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x29);
  }
  return;
}



// ===== sub_4B8F0  AssociativeIndex_Erase  size=886 =====

undefined8 * AssociativeIndex_Erase(longlong param_1,undefined8 *param_2,longlong *param_3)

{
  char cVar1;
  longlong lVar2;
  code *pcVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  undefined **ppuVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *plVar11;
  
  if (*(char *)((longlong)param_3 + 0x29) != '\0') {
    std::_Xout_of_range("invalid map/set<T> iterator");
    pcVar3 = (code *)swi(3);
    puVar5 = (undefined8 *)(*pcVar3)();
    return puVar5;
  }
  plVar9 = (longlong *)param_3[2];
  plVar10 = param_3 + 2;
  if (*(char *)((longlong)plVar9 + 0x29) == '\0') {
    cVar1 = *(char *)(*plVar9 + 0x29);
    plVar8 = (longlong *)*plVar9;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar8 + 0x29);
      plVar9 = plVar8;
      plVar8 = (longlong *)*plVar8;
    }
  }
  else {
    cVar1 = *(char *)(param_3[1] + 0x29);
    plVar11 = (longlong *)param_3[1];
    plVar8 = param_3;
    while ((plVar9 = plVar11, cVar1 == '\0' && (plVar8 == (longlong *)plVar9[2]))) {
      cVar1 = *(char *)(plVar9[1] + 0x29);
      plVar11 = (longlong *)plVar9[1];
      plVar8 = plVar9;
    }
  }
  plVar8 = (longlong *)*param_3;
  if (*(char *)((longlong)plVar8 + 0x29) == '\0') {
    if (*(char *)(*plVar10 + 0x29) == '\0') {
      plVar11 = (longlong *)plVar9[2];
      if (plVar9 != param_3) {
        plVar8[1] = (longlong)plVar9;
        *plVar9 = *param_3;
        if (plVar9 == (longlong *)*plVar10) {
          plVar8 = plVar9;
        }
        else {
          plVar8 = (longlong *)plVar9[1];
          if (*(char *)((longlong)plVar11 + 0x29) == '\0') {
            plVar11[1] = (longlong)plVar8;
          }
          *plVar8 = (longlong)plVar11;
          plVar9[2] = *plVar10;
          *(longlong **)(*plVar10 + 8) = plVar9;
        }
        if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar9;
        }
        else {
          plVar10 = (longlong *)param_3[1];
          if ((longlong *)*plVar10 == param_3) {
            *plVar10 = (longlong)plVar9;
          }
          else {
            plVar10[2] = (longlong)plVar9;
          }
        }
        plVar9[1] = param_3[1];
        lVar2 = plVar9[5];
        *(char *)(plVar9 + 5) = (char)param_3[5];
        *(char *)(param_3 + 5) = (char)lVar2;
        goto LAB_7ff6ce74babf;
      }
    }
    else {
      plVar11 = plVar8;
    }
  }
  else {
    plVar11 = (longlong *)*plVar10;
  }
  plVar8 = (longlong *)param_3[1];
  if (*(char *)((longlong)plVar11 + 0x29) == '\0') {
    plVar11[1] = (longlong)plVar8;
  }
  if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
    *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar11;
  }
  else if ((longlong *)*plVar8 == param_3) {
    *plVar8 = (longlong)plVar11;
  }
  else {
    plVar8[2] = (longlong)plVar11;
  }
  if ((longlong *)**(longlong **)(param_1 + 8) == param_3) {
    if (*(char *)((longlong)plVar11 + 0x29) == '\0') {
      cVar1 = *(char *)(*plVar11 + 0x29);
      plVar10 = (longlong *)*plVar11;
      plVar7 = plVar11;
      while (plVar4 = plVar10, cVar1 == '\0') {
        plVar10 = (longlong *)*plVar4;
        cVar1 = *(char *)((longlong)plVar10 + 0x29);
        plVar7 = plVar4;
      }
    }
    else {
      plVar7 = plVar8;
    }
    **(longlong **)(param_1 + 8) = (longlong)plVar7;
  }
  lVar2 = *(longlong *)(param_1 + 8);
  if (*(longlong **)(lVar2 + 0x10) == param_3) {
    if (*(char *)((longlong)plVar11 + 0x29) == '\0') {
      cVar1 = *(char *)(plVar11[2] + 0x29);
      plVar10 = (longlong *)plVar11[2];
      plVar7 = plVar11;
      while (plVar4 = plVar10, cVar1 == '\0') {
        plVar10 = (longlong *)plVar4[2];
        cVar1 = *(char *)((longlong)plVar10 + 0x29);
        plVar7 = plVar4;
      }
      *(longlong **)(lVar2 + 0x10) = plVar7;
    }
    else {
      *(longlong **)(lVar2 + 0x10) = plVar8;
    }
  }
LAB_7ff6ce74babf:
  if ((char)param_3[5] == '\x01') {
    if (plVar11 != *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
      do {
        plVar10 = plVar8;
        if ((char)plVar11[5] != '\x01') break;
        plVar8 = (longlong *)*plVar10;
        if (plVar11 == plVar8) {
          plVar8 = (longlong *)plVar10[2];
          if ((char)plVar8[5] == '\0') {
            *(undefined1 *)(plVar8 + 5) = 1;
            *(undefined1 *)(plVar10 + 5) = 0;
            RedBlackTree_RotateLeft(param_1,(longlong)plVar10);
            plVar8 = (longlong *)plVar10[2];
          }
          if (*(char *)((longlong)plVar8 + 0x29) == '\0') {
            if ((*(char *)(*plVar8 + 0x28) != '\x01') || (*(char *)(plVar8[2] + 0x28) != '\x01')) {
              if (*(char *)(plVar8[2] + 0x28) == '\x01') {
                *(undefined1 *)(*plVar8 + 0x28) = 1;
                *(undefined1 *)(plVar8 + 5) = 0;
                StdTreeRotateLeft(param_1,plVar8);
                plVar8 = (longlong *)plVar10[2];
              }
              *(char *)(plVar8 + 5) = (char)plVar10[5];
              *(undefined1 *)(plVar10 + 5) = 1;
              *(undefined1 *)(plVar8[2] + 0x28) = 1;
              RedBlackTree_RotateLeft(param_1,(longlong)plVar10);
              break;
            }
LAB_7ff6ce74bbb0:
            *(undefined1 *)(plVar8 + 5) = 0;
          }
        }
        else {
          if ((char)plVar8[5] == '\0') {
            *(undefined1 *)(plVar8 + 5) = 1;
            *(undefined1 *)(plVar10 + 5) = 0;
            StdTreeRotateLeft(param_1,plVar10);
            plVar8 = (longlong *)*plVar10;
          }
          if (*(char *)((longlong)plVar8 + 0x29) == '\0') {
            if ((*(char *)(plVar8[2] + 0x28) == '\x01') && (*(char *)(*plVar8 + 0x28) == '\x01'))
            goto LAB_7ff6ce74bbb0;
            if (*(char *)(*plVar8 + 0x28) == '\x01') {
              *(undefined1 *)(plVar8[2] + 0x28) = 1;
              *(undefined1 *)(plVar8 + 5) = 0;
              RedBlackTree_RotateLeft(param_1,(longlong)plVar8);
              plVar8 = (longlong *)*plVar10;
            }
            *(char *)(plVar8 + 5) = (char)plVar10[5];
            *(undefined1 *)(plVar10 + 5) = 1;
            *(undefined1 *)(*plVar8 + 0x28) = 1;
            StdTreeRotateLeft(param_1,plVar10);
            break;
          }
        }
        plVar8 = (longlong *)plVar10[1];
        plVar11 = plVar10;
      } while (plVar10 != *(longlong **)(*(longlong *)(param_1 + 8) + 8));
    }
    *(undefined1 *)(plVar11 + 5) = 1;
  }
  ppuVar6 = DataReader_GetAllocator(1);
  (**(code **)(*ppuVar6 + 0x10))
            (ppuVar6,param_3,
             L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
             ,0x4c);
  if (*(longlong *)(param_1 + 0x10) != 0) {
    *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
  }
  *param_2 = plVar9;
  return param_2;
}



// ===== sub_4BD70  AssociativeIndex_Initialize  size=421 =====

void AssociativeIndex_Initialize(longlong param_1)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong *plVar4;
  undefined **ppuVar5;
  void *_Dst;
  longlong *plVar6;
  longlong lVar7;
  
  *(undefined1 *)(param_1 + 0x28) = 0;
  if (*(longlong *)(param_1 + 0x30) != 0) {
    ppuVar5 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar5 + 0x10))
              (ppuVar5,*(undefined8 *)(param_1 + 0x30),L"src\\AssociativeTable.cpp",0x442);
  }
  if (*(longlong *)(param_1 + 0x18) != 0) {
    *(int *)(param_1 + 0x38) = (int)*(longlong *)(param_1 + 0x18);
    ppuVar5 = DataReader_GetAllocator(0);
    _Dst = (void *)(**(code **)*ppuVar5)
                             (ppuVar5,(longlong)*(int *)(param_1 + 0x38) << 4,
                              L"src\\AssociativeTable.cpp",1099);
    *(void **)(param_1 + 0x30) = _Dst;
    memset(_Dst,0,(longlong)*(int *)(param_1 + 0x38) << 4);
    plVar2 = *(longlong **)(param_1 + 0x10);
    plVar6 = (longlong *)*plVar2;
    if (plVar6 != plVar2) {
      lVar7 = 0;
      do {
        *(longlong *)(lVar7 + *(longlong *)(param_1 + 0x30)) = plVar6[3];
        *(longlong *)(lVar7 + 8 + *(longlong *)(param_1 + 0x30)) = plVar6[4];
        if (*(char *)((longlong)plVar6 + 0x29) == '\0') {
          plVar3 = (longlong *)plVar6[2];
          if (*(char *)((longlong)plVar3 + 0x29) == '\0') {
            cVar1 = *(char *)(*plVar3 + 0x29);
            plVar6 = plVar3;
            plVar3 = (longlong *)*plVar3;
            while (cVar1 == '\0') {
              cVar1 = *(char *)(*plVar3 + 0x29);
              plVar6 = plVar3;
              plVar3 = (longlong *)*plVar3;
            }
          }
          else {
            cVar1 = *(char *)(plVar6[1] + 0x29);
            plVar4 = (longlong *)plVar6[1];
            plVar3 = plVar6;
            while ((plVar6 = plVar4, cVar1 == '\0' && (plVar3 == (longlong *)plVar6[2]))) {
              cVar1 = *(char *)(plVar6[1] + 0x29);
              plVar4 = (longlong *)plVar6[1];
              plVar3 = plVar6;
            }
          }
        }
        lVar7 = lVar7 + 0x10;
      } while (plVar6 != plVar2);
    }
    plVar2 = *(longlong **)(*(longlong *)(param_1 + 0x10) + 8);
    cVar1 = *(char *)((longlong)plVar2 + 0x29);
    while (cVar1 == '\0') {
      AssociativeIndex_DestroyTree(param_1 + 8,(longlong *)plVar2[2]);
      plVar6 = (longlong *)*plVar2;
      ppuVar5 = DataReader_GetAllocator(1);
      (**(code **)(*ppuVar5 + 0x10))
                (ppuVar5,plVar2,
                 L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                 ,0x4c);
      plVar2 = plVar6;
      cVar1 = *(char *)((longlong)plVar6 + 0x29);
    }
    *(longlong *)(*(longlong *)(param_1 + 0x10) + 8) = *(longlong *)(param_1 + 0x10);
    *(undefined8 *)*(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(param_1 + 0x10);
    *(longlong *)(*(longlong *)(param_1 + 0x10) + 0x10) = *(longlong *)(param_1 + 0x10);
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined1 *)(param_1 + 0x28) = 1;
  }
  return;
}



// ===== sub_4BF80  AssociativeTable_Finalize  size=462 =====

void AssociativeTable_Finalize(longlong param_1,longlong *param_2,longlong param_3)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  int iVar9;
  undefined **ppuVar10;
  void *_Dst;
  longlong *plVar11;
  int iVar12;
  undefined4 local_res8 [2];
  
  if (*(char *)(param_1 + 0x10) != '\0') {
    plVar2 = *(longlong **)(param_1 + 0x28);
    iVar12 = 0;
    plVar11 = (longlong *)*plVar2;
    if (plVar11 != plVar2) {
      do {
        iVar9 = (**(code **)(*param_2 + 0x28))(param_2,plVar11[4],*(undefined8 *)(param_3 + 8));
        iVar12 = iVar12 + iVar9;
        if (*(char *)((longlong)plVar11 + 0x29) == '\0') {
          plVar3 = (longlong *)plVar11[2];
          if (*(char *)((longlong)plVar3 + 0x29) == '\0') {
            cVar1 = *(char *)(*plVar3 + 0x29);
            plVar11 = plVar3;
            plVar3 = (longlong *)*plVar3;
            while (cVar1 == '\0') {
              cVar1 = *(char *)(*plVar3 + 0x29);
              plVar11 = plVar3;
              plVar3 = (longlong *)*plVar3;
            }
          }
          else {
            cVar1 = *(char *)(plVar11[1] + 0x29);
            plVar7 = (longlong *)plVar11[1];
            plVar3 = plVar11;
            while ((plVar11 = plVar7, cVar1 == '\0' && (plVar3 == (longlong *)plVar11[2]))) {
              cVar1 = *(char *)(plVar11[1] + 0x29);
              plVar7 = (longlong *)plVar11[1];
              plVar3 = plVar11;
            }
          }
        }
      } while (plVar11 != plVar2);
      if (0 < iVar12) {
        if (*(longlong *)(param_1 + 0x60) != 0) {
          ppuVar10 = DataReader_GetAllocator(0);
          (**(code **)(*ppuVar10 + 0x10))
                    (ppuVar10,*(undefined8 *)(param_1 + 0x60),L"src\\AssociativeTable.cpp",0x8c);
        }
        ppuVar10 = DataReader_GetAllocator(0);
        _Dst = (void *)(**(code **)*ppuVar10)
                                 (ppuVar10,(longlong)iVar12,L"src\\AssociativeTable.cpp",0x8f);
        *(void **)(param_1 + 0x60) = _Dst;
        *(int *)(param_1 + 0x6c) = iVar12;
        memset(_Dst,0,(longlong)iVar12);
        puVar4 = *(undefined8 **)(param_1 + 0x28);
        local_res8[0] = 0;
        puVar5 = (undefined8 *)*puVar4;
        while (puVar5 != puVar4) {
          (**(code **)(*param_2 + 0x30))
                    (param_2,puVar5[4],*(undefined8 *)(param_3 + 8),*(undefined8 *)(param_1 + 0x60),
                     local_res8,0);
          if (*(char *)((longlong)puVar5 + 0x29) == '\0') {
            puVar6 = (undefined8 *)puVar5[2];
            if (*(char *)((longlong)puVar6 + 0x29) == '\0') {
              cVar1 = *(char *)((longlong)*puVar6 + 0x29);
              puVar5 = puVar6;
              puVar6 = (undefined8 *)*puVar6;
              while (cVar1 == '\0') {
                cVar1 = *(char *)((longlong)*puVar6 + 0x29);
                puVar5 = puVar6;
                puVar6 = (undefined8 *)*puVar6;
              }
            }
            else {
              cVar1 = *(char *)((longlong)puVar5[1] + 0x29);
              puVar8 = (undefined8 *)puVar5[1];
              puVar6 = puVar5;
              while ((puVar5 = puVar8, cVar1 == '\0' && (puVar6 == (undefined8 *)puVar5[2]))) {
                cVar1 = *(char *)((longlong)puVar5[1] + 0x29);
                puVar8 = (undefined8 *)puVar5[1];
                puVar6 = puVar5;
              }
            }
          }
        }
      }
    }
    AssociativeIndex_Initialize(param_1 + 0x18);
  }
  return;
}



// ===== sub_4C150  AssociativeTable_LoadXml  size=574 =====

ulonglong AssociativeTable_LoadXml
                    (longlong param_1,undefined8 param_2,longlong *param_3,longlong param_4,
                    undefined8 param_5)

{
  char cVar1;
  int iVar2;
  ulonglong uVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 uVar7;
  char *pcVar8;
  char *pcVar9;
  int iVar10;
  int local_38;
  longlong local_30;
  
  uVar3 = AssociativeTable_PrepareRecords(param_1,param_2,param_3,param_4);
  if ((char)uVar3 == '\0') {
    return uVar3;
  }
  iVar10 = *(int *)(param_1 + 0x68);
  if (iVar10 < 1) {
    return uVar3 & 0xffffffffffffff00;
  }
  pcVar9 = *(char **)(param_1 + 0x58);
  local_38 = 0;
  if (0 < *(int *)(param_4 + 0x40)) {
    local_30 = 0;
    do {
      plVar4 = *(longlong **)(local_30 + *(longlong *)(param_4 + 0x38));
      if ((plVar4 != (longlong *)0x0) &&
         (plVar4 = (longlong *)(**(code **)(*plVar4 + 0x10))(), plVar4 != (longlong *)0x0)) {
        for (plVar4 = (longlong *)(**(code **)(*plVar4 + 8))(plVar4); plVar4 != (longlong *)0x0;
            plVar4 = (longlong *)(**(code **)(*plVar4 + 0x10))(plVar4)) {
          plVar5 = (longlong *)(**(code **)(*plVar4 + 0x58))(plVar4);
          cVar1 = (**(code **)(*plVar5 + 8))(plVar5);
          if (cVar1 == '\0') break;
          pcVar8 = pcVar9;
          iVar2 = iVar10;
          if (*(char *)(param_1 + 0x11) != '\0') {
            pcVar8 = pcVar9 + 8;
            iVar2 = iVar10 + -8;
          }
          if (iVar2 < 1) break;
          cVar1 = (**(code **)(*param_3 + 0x20))
                            (param_3,plVar4,*(undefined8 *)(param_4 + 8),pcVar8,(longlong)iVar2,
                             param_5,0);
          if (-1 < cVar1) {
            uVar7 = *(undefined8 *)
                     (pcVar8 + *(ushort *)
                                (*(longlong *)
                                  ((longlong)*pcVar8 * 0x38 + 0x10 +
                                  *(longlong *)(*(longlong *)(param_4 + 8) + 0x10)) + 0x1e));
            if ((*(code **)(param_4 + 0x30) == (code *)0x0) ||
               (cVar1 = (**(code **)(param_4 + 0x30))(pcVar8), cVar1 != '\0')) {
              lVar6 = (**(code **)(*(longlong *)(param_1 + 0x18) + 0x10))
                                (param_1 + 0x18,uVar7,pcVar8);
              if (lVar6 == 0) {
                lVar6 = (**(code **)(*(longlong *)(param_1 + 0x18) + 0x18))(param_1 + 0x18,uVar7);
                if ((lVar6 != 0) && (*(char *)(param_1 + 0x10) != '\0')) {
                  (**(code **)(*param_3 + 0x38))(param_3,pcVar8,*(undefined8 *)(param_4 + 8));
                }
              }
              else {
                pcVar9 = pcVar9 + *(ushort *)(pcVar8 + 4);
                iVar10 = iVar10 - (uint)*(ushort *)(pcVar8 + 4);
                if (*(char *)(param_1 + 0x11) != '\0') {
                  pcVar9 = pcVar9 + 8;
                  iVar10 = iVar10 + -8;
                }
              }
            }
          }
        }
      }
      local_38 = local_38 + 1;
      local_30 = local_30 + 8;
    } while (local_38 < *(int *)(param_4 + 0x40));
  }
  uVar7 = AssociativeTable_Finalize(param_1,param_3,param_4);
  return CONCAT71((int7)((ulonglong)uVar7 >> 8),1);
}



// ===== sub_4C390  AssociativeTable_LoadBinary  size=540 =====

ulonglong AssociativeTable_LoadBinary
                    (longlong param_1,longlong *param_2,longlong param_3,uint *param_4,
                    ulonglong param_5)

{
  uint uVar1;
  uint uVar2;
  ulonglong in_RAX;
  void *pvVar3;
  undefined **ppuVar4;
  longlong lVar5;
  ulonglong uVar6;
  char *pcVar7;
  int iVar8;
  char *pcVar9;
  ulonglong uVar10;
  
  if (param_4 == (uint *)0x0) {
    return in_RAX & 0xffffffffffffff00;
  }
  pvVar3 = (void *)AssociativeTable_Clear(param_1);
  uVar1 = *param_4;
  uVar6 = (ulonglong)uVar1;
  if (3 < param_5) {
    pvVar3 = (void *)(ulonglong)param_4[1];
    *(uint *)(param_1 + 0x68) = param_4[1];
    if (7 < param_5) {
      pvVar3 = (void *)(ulonglong)param_4[2];
      *(uint *)(param_1 + 0x6c) = param_4[2];
      if (0xb < param_5) {
        uVar10 = 0xd;
        uVar2 = param_4[3];
        if (param_5 < 0xd) {
LAB_7ff6ce74c4c2:
          return (ulonglong)pvVar3 & 0xffffffffffffff00;
        }
        if (0 < *(int *)(param_1 + 0x68)) {
          ppuVar4 = DataReader_GetAllocator(0);
          pvVar3 = (void *)(**(code **)*ppuVar4)
                                     (ppuVar4,(longlong)*(int *)(param_1 + 0x68),
                                      L"src\\AssociativeTable.cpp",0x1b7);
          *(void **)(param_1 + 0x58) = pvVar3;
          memset(pvVar3,0,(longlong)*(int *)(param_1 + 0x68));
          pvVar3 = memmove(*(void **)(param_1 + 0x58),(void *)((longlong)param_4 + 0xd),
                           (longlong)*(int *)(param_1 + 0x68));
          uVar10 = (longlong)*(int *)(param_1 + 0x68) + 0xd;
          if (param_5 < uVar10) goto LAB_7ff6ce74c4c2;
        }
        if (0 < *(int *)(param_1 + 0x6c)) {
          ppuVar4 = DataReader_GetAllocator(0);
          pvVar3 = (void *)(**(code **)*ppuVar4)
                                     (ppuVar4,(longlong)*(int *)(param_1 + 0x6c),
                                      L"src\\AssociativeTable.cpp",0x1c7);
          *(void **)(param_1 + 0x60) = pvVar3;
          memset(pvVar3,0,(longlong)*(int *)(param_1 + 0x6c));
          pvVar3 = memmove(*(void **)(param_1 + 0x60),(void *)(uVar10 + (longlong)param_4),
                           (longlong)*(int *)(param_1 + 0x6c));
          if (param_5 < (longlong)*(int *)(param_1 + 0x6c) + uVar10) goto LAB_7ff6ce74c4c2;
        }
        pcVar9 = *(char **)(param_1 + 0x58);
        if ((pcVar9 != (char *)0x0) && (0 < (int)uVar1)) {
          pvVar3 = (void *)(**(code **)(*(longlong *)(param_1 + 0x18) + 8))
                                     (param_1 + 0x18,(longlong)(int)uVar1);
          if (0 < (int)uVar1) {
            do {
              pcVar7 = pcVar9;
              if (*(char *)(param_1 + 0x11) != '\0') {
                pcVar7 = pcVar9 + 8;
              }
              lVar5 = (**(code **)(*(longlong *)(param_1 + 0x18) + 0x10))
                                (param_1 + 0x18,
                                 *(undefined8 *)
                                  (pcVar7 + *(ushort *)
                                             (*(longlong *)
                                               ((longlong)*pcVar7 * 0x38 + 0x10 +
                                               *(longlong *)(*(longlong *)(param_3 + 8) + 0x10)) +
                                             0x1e)),pcVar7);
              pvVar3 = (void *)0x0;
              if (lVar5 != 0) {
                pvVar3 = (void *)(ulonglong)*(ushort *)(pcVar7 + 4);
                pcVar9 = pcVar9 + (longlong)pvVar3;
                if (*(char *)(param_1 + 0x11) != '\0') {
                  pcVar9 = pcVar9 + 8;
                }
              }
              uVar6 = uVar6 - 1;
            } while (uVar6 != 0);
          }
          *(char *)(param_1 + 0x10) = (char)uVar2;
          if ((char)uVar2 != '\0') {
            pvVar3 = (void *)AssociativeIndex_Initialize(param_1 + 0x18);
            iVar8 = 0;
            if (0 < *(int *)(param_1 + 0x50)) {
              lVar5 = 0;
              do {
                pvVar3 = (void *)(**(code **)(*param_2 + 0x48))
                                           (param_2,*(undefined8 *)
                                                     (lVar5 + 8 + *(longlong *)(param_1 + 0x48)),
                                            *(undefined8 *)(param_3 + 8),
                                            *(undefined8 *)(param_1 + 0x60),1);
                iVar8 = iVar8 + 1;
                lVar5 = lVar5 + 0x10;
              } while (iVar8 < *(int *)(param_1 + 0x50));
            }
          }
        }
        return CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
      }
    }
  }
  return (ulonglong)pvVar3 & 0xffffffffffffff00;
}



// ===== sub_4C5B0  AssociativeIndex_Destructor  size=163 =====

void AssociativeIndex_Destructor(undefined8 *param_1)

{
  undefined **ppuVar1;
  undefined8 local_res10 [3];
  undefined8 uVar2;
  
  uVar2 = 0xfffffffffffffffe;
  *param_1 = &PTR_AchievementEvent_NoopHandler_7ff6ce7535b0;
  if (param_1[6] != 0) {
    ppuVar1 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar1 + 0x10))(ppuVar1,param_1[6],L"src\\AssociativeTable.cpp",0x3f7,uVar2);
    param_1[6] = 0;
    *(undefined1 *)(param_1 + 5) = 0;
  }
  RedBlackTree_DestroyAux
            ((longlong)(param_1 + 1),local_res10,*(longlong **)param_1[2],(longlong *)param_1[2]);
  uVar2 = param_1[2];
  ppuVar1 = DataReader_GetAllocator(1);
                    /* WARNING: Could not recover jumptable at 0x7ff6ce74c64f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*ppuVar1 + 0x10))
            (ppuVar1,uVar2,
             L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
             ,0x4c);
  return;
}



// ===== sub_4C660  AssociativeIndex_Insert  size=690 =====

undefined8 *
AssociativeIndex_Insert
          (longlong param_1,undefined8 *param_2,char param_3,undefined8 *param_4,longlong *param_5)

{
  char cVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined **ppuVar4;
  undefined8 *puVar5;
  longlong lVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  
  if (0xffffffffffffffd < *(ulonglong *)(param_1 + 0x10)) {
    ppuVar4 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar4 + 0x10))
              (ppuVar4,param_5,
               L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
               ,0x4c);
    std::_Xlength_error("map/set<T> too long");
    pcVar3 = (code *)swi(3);
    puVar5 = (undefined8 *)(*pcVar3)();
    return puVar5;
  }
  *(ulonglong *)(param_1 + 0x10) = *(ulonglong *)(param_1 + 0x10) + 1;
  param_5[1] = (longlong)param_4;
  if (param_4 == *(undefined8 **)(param_1 + 8)) {
    (*(undefined8 **)(param_1 + 8))[1] = param_5;
    **(undefined8 **)(param_1 + 8) = param_5;
    lVar6 = *(longlong *)(param_1 + 8);
  }
  else {
    if (param_3 != '\0') {
      *param_4 = param_5;
      if (param_4 == (undefined8 *)**(longlong **)(param_1 + 8)) {
        **(longlong **)(param_1 + 8) = (longlong)param_5;
      }
      goto LAB_7ff6ce74c705;
    }
    param_4[2] = param_5;
    lVar6 = *(longlong *)(param_1 + 8);
    if (param_4 != *(undefined8 **)(lVar6 + 0x10)) goto LAB_7ff6ce74c705;
  }
  *(longlong **)(lVar6 + 0x10) = param_5;
LAB_7ff6ce74c705:
  cVar1 = *(char *)(param_5[1] + 0x28);
  plVar8 = param_5;
  do {
    if (cVar1 != '\0') {
      lVar6 = *(longlong *)(param_1 + 8);
      *param_2 = param_5;
      *(undefined1 *)(*(longlong *)(lVar6 + 8) + 0x28) = 1;
      return param_2;
    }
    plVar7 = (longlong *)plVar8[1];
    plVar9 = (longlong *)plVar7[1];
    if (plVar7 == (longlong *)*plVar9) {
      lVar6 = plVar9[2];
      if (*(char *)(lVar6 + 0x28) != '\0') {
        if (plVar8 == (longlong *)plVar7[2]) {
          plVar8 = (longlong *)plVar7[2];
          plVar7[2] = *plVar8;
          if (*(char *)(*plVar8 + 0x29) == '\0') {
            *(longlong **)(*plVar8 + 8) = plVar7;
          }
          plVar8[1] = plVar7[1];
          if (plVar7 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
            *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
          }
          else {
            plVar9 = (longlong *)plVar7[1];
            if (plVar7 == (longlong *)*plVar9) {
              *plVar9 = (longlong)plVar8;
            }
            else {
              plVar9[2] = (longlong)plVar8;
            }
          }
          *plVar8 = (longlong)plVar7;
          plVar7[1] = (longlong)plVar8;
          plVar8 = plVar7;
        }
        *(undefined1 *)(plVar8[1] + 0x28) = 1;
        *(undefined1 *)(*(longlong *)(plVar8[1] + 8) + 0x28) = 0;
        plVar7 = *(longlong **)(plVar8[1] + 8);
        plVar9 = (longlong *)*plVar7;
        *plVar7 = plVar9[2];
        if (*(char *)(plVar9[2] + 0x29) == '\0') {
          *(longlong **)(plVar9[2] + 8) = plVar7;
        }
        plVar9[1] = plVar7[1];
        if (plVar7 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar9;
          plVar9[2] = (longlong)plVar7;
        }
        else {
          plVar2 = (longlong *)plVar7[1];
          if (plVar7 == (longlong *)plVar2[2]) {
            plVar2[2] = (longlong)plVar9;
            plVar9[2] = (longlong)plVar7;
          }
          else {
            *plVar2 = (longlong)plVar9;
            plVar9[2] = (longlong)plVar7;
          }
        }
        goto LAB_7ff6ce74c8e8;
      }
LAB_7ff6ce74c812:
      *(undefined1 *)(plVar7 + 5) = 1;
      *(undefined1 *)(lVar6 + 0x28) = 1;
      *(undefined1 *)(*(longlong *)(plVar8[1] + 8) + 0x28) = 0;
      plVar8 = *(longlong **)(plVar8[1] + 8);
    }
    else {
      lVar6 = *plVar9;
      if (*(char *)(lVar6 + 0x28) == '\0') goto LAB_7ff6ce74c812;
      if (plVar8 == (longlong *)*plVar7) {
        lVar6 = *plVar7;
        *plVar7 = *(longlong *)(lVar6 + 0x10);
        if (*(char *)(*(longlong *)(lVar6 + 0x10) + 0x29) == '\0') {
          *(longlong **)(*(longlong *)(lVar6 + 0x10) + 8) = plVar7;
        }
        *(longlong *)(lVar6 + 8) = plVar7[1];
        if (plVar7 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong *)(*(longlong *)(param_1 + 8) + 8) = lVar6;
        }
        else {
          plVar8 = (longlong *)plVar7[1];
          if (plVar7 == (longlong *)plVar8[2]) {
            plVar8[2] = lVar6;
          }
          else {
            *plVar8 = lVar6;
          }
        }
        *(longlong **)(lVar6 + 0x10) = plVar7;
        plVar7[1] = lVar6;
        plVar8 = plVar7;
      }
      *(undefined1 *)(plVar8[1] + 0x28) = 1;
      *(undefined1 *)(*(longlong *)(plVar8[1] + 8) + 0x28) = 0;
      plVar7 = *(longlong **)(plVar8[1] + 8);
      plVar9 = (longlong *)plVar7[2];
      plVar7[2] = *plVar9;
      if (*(char *)(*plVar9 + 0x29) == '\0') {
        *(longlong **)(*plVar9 + 8) = plVar7;
      }
      plVar9[1] = plVar7[1];
      if (plVar7 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
        *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar9;
      }
      else {
        puVar5 = (undefined8 *)plVar7[1];
        if (plVar7 == (longlong *)*puVar5) {
          *puVar5 = plVar9;
        }
        else {
          puVar5[2] = plVar9;
        }
      }
      *plVar9 = (longlong)plVar7;
LAB_7ff6ce74c8e8:
      plVar7[1] = (longlong)plVar9;
    }
    cVar1 = *(char *)(plVar8[1] + 0x28);
  } while( true );
}



// ===== sub_4C920  AssociativeIndex_Find  size=342 =====

undefined8 *
AssociativeIndex_Find(longlong param_1,undefined8 *param_2,longlong *param_3,char param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  undefined **ppuVar6;
  longlong *plVar7;
  bool bVar8;
  undefined8 local_res8;
  
  plVar7 = *(longlong **)(param_1 + 8);
  bVar8 = true;
  if (*(char *)(plVar7[1] + 0x29) == '\0') {
    plVar4 = (longlong *)plVar7[1];
    do {
      plVar7 = plVar4;
      if (param_4 == '\0') {
        bVar8 = (ulonglong)param_3[3] < (ulonglong)plVar7[3];
      }
      else {
        bVar8 = (ulonglong)param_3[3] <= (ulonglong)plVar7[3];
      }
      if (bVar8 == false) {
        plVar4 = (longlong *)plVar7[2];
      }
      else {
        plVar4 = (longlong *)*plVar7;
      }
    } while (*(char *)((longlong)plVar4 + 0x29) == '\0');
  }
  plVar4 = plVar7;
  if (bVar8 != false) {
    if (plVar7 == (longlong *)**(longlong **)(param_1 + 8)) {
      bVar8 = true;
      goto LAB_7ff6ce74c996;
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
  if ((ulonglong)param_3[3] <= (ulonglong)plVar4[3]) {
    ppuVar6 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar6 + 0x10))
              (ppuVar6,param_3,
               L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
               ,0x4c);
    *param_2 = plVar4;
    *(undefined1 *)(param_2 + 1) = 0;
    return param_2;
  }
LAB_7ff6ce74c996:
  puVar5 = AssociativeIndex_Insert(param_1,&local_res8,bVar8,plVar7,param_3);
  *(undefined1 *)(param_2 + 1) = 1;
  *param_2 = *puVar5;
  return param_2;
}



// ===== sub_4CB40  AssociativeIndex_Clear  size=530 =====

undefined8 *
AssociativeIndex_Clear(longlong param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  char cVar1;
  longlong *plVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  longlong *plVar9;
  undefined8 local_18 [2];
  
  if (*(longlong *)(param_1 + 0x10) == 0) {
    AssociativeIndex_Insert(param_1,param_2,'\x01',*(undefined8 **)(param_1 + 8),param_4);
    return param_2;
  }
  plVar2 = *(longlong **)(param_1 + 8);
  if (param_3 == (longlong *)*plVar2) {
    if ((ulonglong)param_4[3] < (ulonglong)param_3[3]) {
      AssociativeIndex_Insert(param_1,param_2,'\x01',param_3,param_4);
      return param_2;
    }
  }
  else {
    if (param_3 == plVar2) {
      if ((ulonglong)((undefined8 *)plVar2[2])[3] < (ulonglong)param_4[3]) {
        AssociativeIndex_Insert(param_1,param_2,'\0',(undefined8 *)plVar2[2],param_4);
        return param_2;
      }
      goto LAB_7ff6ce74cd2b;
    }
    uVar3 = param_4[3];
    uVar4 = param_3[3];
    plVar8 = param_3;
    if (uVar3 < uVar4) {
      if (*(char *)((longlong)param_3 + 0x29) == '\0') {
        plVar9 = (longlong *)*param_3;
        if (*(char *)((longlong)plVar9 + 0x29) == '\0') {
          cVar1 = *(char *)(plVar9[2] + 0x29);
          plVar6 = (longlong *)plVar9[2];
          while (cVar1 == '\0') {
            cVar1 = *(char *)(plVar6[2] + 0x29);
            plVar9 = plVar6;
            plVar6 = (longlong *)plVar6[2];
          }
        }
        else {
          cVar1 = *(char *)(param_3[1] + 0x29);
          plVar6 = (longlong *)param_3[1];
          plVar9 = param_3;
          while ((plVar5 = plVar6, cVar1 == '\0' && (plVar9 == (longlong *)*plVar5))) {
            cVar1 = *(char *)(plVar5[1] + 0x29);
            plVar6 = (longlong *)plVar5[1];
            plVar9 = plVar5;
          }
          if (*(char *)((longlong)plVar9 + 0x29) == '\0') {
            plVar9 = plVar5;
          }
        }
      }
      else {
        plVar9 = (longlong *)param_3[2];
      }
      if ((ulonglong)plVar9[3] < uVar3) {
        if (*(char *)(plVar9[2] + 0x29) != '\0') goto LAB_7ff6ce74cd15;
        goto LAB_7ff6ce74cc7f;
      }
      uVar4 = param_3[3];
    }
    if (uVar4 < uVar3) {
      if (*(char *)((longlong)param_3 + 0x29) == '\0') {
        plVar8 = (longlong *)param_3[2];
        if (*(char *)((longlong)plVar8 + 0x29) == '\0') {
          cVar1 = *(char *)(*plVar8 + 0x29);
          plVar9 = (longlong *)*plVar8;
          while (cVar1 == '\0') {
            cVar1 = *(char *)(*plVar9 + 0x29);
            plVar8 = plVar9;
            plVar9 = (longlong *)*plVar9;
          }
        }
        else {
          cVar1 = *(char *)(param_3[1] + 0x29);
          plVar6 = (longlong *)param_3[1];
          plVar9 = param_3;
          while ((plVar8 = plVar6, cVar1 == '\0' && (plVar9 == (longlong *)plVar8[2]))) {
            cVar1 = *(char *)(plVar8[1] + 0x29);
            plVar6 = (longlong *)plVar8[1];
            plVar9 = plVar8;
          }
        }
      }
      if ((plVar8 == plVar2) || (uVar3 < (ulonglong)plVar8[3])) {
        if (*(char *)(param_3[2] + 0x29) != '\0') {
          plVar9 = param_3;
LAB_7ff6ce74cd15:
          AssociativeIndex_Insert(param_1,param_2,'\0',plVar9,param_4);
          return param_2;
        }
LAB_7ff6ce74cc7f:
        AssociativeIndex_Insert(param_1,param_2,'\x01',plVar8,param_4);
        return param_2;
      }
    }
  }
LAB_7ff6ce74cd2b:
  puVar7 = AssociativeIndex_Find(param_1,local_18,param_4,'\0');
  *param_2 = *puVar7;
  return param_2;
}



// ===== sub_4CD60  AssociativeIndex_NodeConstructor  size=136 =====

undefined8 * AssociativeIndex_NodeConstructor(longlong param_1,undefined8 *param_2)

{
  undefined **ppuVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  
  uVar3 = 0xfffffffffffffffe;
  ppuVar1 = DataReader_GetAllocator(1);
  puVar2 = (undefined8 *)
           (**(code **)*ppuVar1)
                     (ppuVar1,0x30,
                      L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                      ,0x48,uVar3);
  *puVar2 = *(undefined8 *)(param_1 + 8);
  puVar2[1] = *(undefined8 *)(param_1 + 8);
  puVar2[2] = *(undefined8 *)(param_1 + 8);
  *(undefined2 *)(puVar2 + 5) = 0;
  if (puVar2 + 3 != (undefined8 *)0x0) {
    puVar2[3] = *param_2;
    puVar2[4] = param_2[1];
  }
  return puVar2;
}



// ===== sub_4CE60  AssociativeIndex_FindOrInsert  size=272 =====

longlong AssociativeIndex_FindOrInsert(longlong param_1,ulonglong param_2,longlong param_3)

{
  char cVar1;
  longlong *plVar2;
  longlong **pplVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong *local_res8;
  longlong *local_res20;
  ulonglong local_18 [2];
  
  plVar5 = (longlong *)(*(longlong **)(param_1 + 0x10))[1];
  cVar1 = *(char *)((longlong)plVar5 + 0x29);
  local_res8 = *(longlong **)(param_1 + 0x10);
  while (cVar1 == '\0') {
    if ((ulonglong)plVar5[3] < param_2) {
      plVar2 = (longlong *)plVar5[2];
      plVar5 = local_res8;
    }
    else {
      plVar2 = (longlong *)*plVar5;
    }
    local_res8 = plVar5;
    plVar5 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x29);
  }
  plVar5 = *(longlong **)(param_1 + 0x10);
  if ((local_res8 == plVar5) || (param_2 < (ulonglong)local_res8[3])) {
    local_res20 = plVar5;
    pplVar3 = &local_res20;
  }
  else {
    pplVar3 = &local_res8;
  }
  if (*pplVar3 != *(longlong **)(param_1 + 0x10)) {
    if ((*pplVar3)[4] == 0) {
      return 0;
    }
    return 0;
  }
  cVar1 = *(char *)(plVar5[1] + 0x29);
  plVar2 = plVar5;
  plVar6 = (longlong *)plVar5[1];
  while (cVar1 == '\0') {
    if ((ulonglong)plVar6[3] < param_2) {
      plVar4 = (longlong *)plVar6[2];
      plVar6 = plVar2;
    }
    else {
      plVar4 = (longlong *)*plVar6;
    }
    plVar2 = plVar6;
    plVar6 = plVar4;
    cVar1 = *(char *)((longlong)plVar4 + 0x29);
  }
  if ((plVar2 == plVar5) || (param_2 < (ulonglong)plVar2[3])) {
    local_18[1] = 0;
    local_18[0] = param_2;
    plVar5 = AssociativeIndex_NodeConstructor(param_1 + 8,local_18);
    AssociativeIndex_Clear(param_1 + 8,&local_res8,plVar2,plVar5);
    plVar2 = local_res8;
  }
  plVar2[4] = param_3;
  return param_3;
}



// ===== sub_4CF70  AssociativeTable_Constructor  size=101 =====

undefined8 * AssociativeTable_Constructor(undefined8 *param_1)

{
  BaseTable_Initialize(param_1);
  *param_1 = &PTR_AssociativeTable_Destructor_7ff6ce753630;
  param_1[3] = &PTR_AchievementEvent_NoopHandler_7ff6ce7535b0;
  RedBlackTree_ClearAux((longlong)(param_1 + 4));
  *(undefined1 *)(param_1 + 8) = 0;
  param_1[9] = 0;
  *(undefined4 *)(param_1 + 10) = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  AssociativeTable_Clear((longlong)param_1);
  return param_1;
}



// ===== sub_4D010  AssociativeTable_GetType  size=6 =====

undefined8 AssociativeTable_GetType(void)

{
  return 2;
}



// ===== sub_4D020  AssociativeTable_Destructor  size=90 =====

undefined8 * AssociativeTable_Destructor(undefined8 *param_1,uint param_2)

{
  *param_1 = &PTR_AssociativeTable_Destructor_7ff6ce753630;
  AssociativeTable_Clear((longlong)param_1);
  AssociativeIndex_Destructor(param_1 + 3);
  BaseTable_Constructor(param_1);
  if ((param_2 & 1) != 0) {
    AchievementEvent_NoopHandler();
  }
  return param_1;
}



// ===== sub_4D0A0  AssociativeTable_LoadXmlAuto  size=227 =====

undefined8
AssociativeTable_LoadXmlAuto
          (undefined8 param_1,undefined8 param_2,longlong *param_3,longlong param_4,
          undefined8 param_5)

{
  longlong in_RAX;
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  int iVar4;
  longlong local_res20;
  
  iVar4 = 0;
  local_res20 = 1;
  if (0 < *(int *)(param_4 + 0x40)) {
    lVar3 = 0;
    do {
      in_RAX = *(longlong *)(param_4 + 0x38);
      if (*(longlong **)(in_RAX + lVar3) != (longlong *)0x0) {
        plVar1 = (longlong *)(**(code **)(**(longlong **)(in_RAX + lVar3) + 0x10))();
        in_RAX = 0;
        if (plVar1 != (longlong *)0x0) {
          for (plVar1 = (longlong *)(**(code **)(*plVar1 + 8))(plVar1); in_RAX = 0,
              plVar1 != (longlong *)0x0; plVar1 = (longlong *)(**(code **)(*plVar1 + 0x10))(plVar1))
          {
            plVar2 = (longlong *)(**(code **)(*plVar1 + 0x58))(plVar1);
            in_RAX = (**(code **)(*plVar2 + 8))(plVar2);
            if ((char)in_RAX == '\0') break;
            (**(code **)(*param_3 + 8))
                      (param_3,plVar1,*(undefined8 *)(param_4 + 8),param_5,&local_res20);
            local_res20 = local_res20 + 1;
          }
        }
      }
      iVar4 = iVar4 + 1;
      lVar3 = lVar3 + 8;
    } while (iVar4 < *(int *)(param_4 + 0x40));
  }
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}



// ===== sub_4D190  Stub_ReturnOne  size=3 =====

undefined1 Stub_ReturnOne(void)

{
  return 1;
}



// ===== sub_4D1A0  Heap1_FreeAux  size=47 =====

void Heap1_FreeAux(undefined8 param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  
  ppuVar1 = DataReader_GetAllocator(0);
                    /* WARNING: Could not recover jumptable at 0x7ff6ce74d1cb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*ppuVar1 + 0x10))
            (ppuVar1,param_2,
             L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
             ,0x4c);
  return;
}



// ===== sub_4D1D0  AutoKeyIterator_Get  size=48 =====

undefined8 AutoKeyIterator_Get(longlong *param_1)

{
  char cVar1;
  
  cVar1 = (**(code **)(*param_1 + 0x10))();
  if (cVar1 == '\0') {
    return 0;
  }
  return *(undefined8 *)(*(longlong *)param_1[1] + (longlong)*(int *)((longlong)param_1 + 0x14) * 8)
  ;
}


