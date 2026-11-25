// #### module: AutoKeyTable.cpp   (45 functions) ####

// ===== sub_064A0  Stl_CopyTriples  size=66 =====

undefined8 * Stl_CopyTriples(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 3) {
    if (param_3 != (undefined8 *)0x0) {
      *param_3 = *param_1;
      param_3[1] = param_1[1];
      param_3[2] = param_1[2];
    }
    param_3 = param_3 + 3;
  }
  return param_3;
}



// ===== sub_064F0  Stl_CopyQuads  size=74 =====

undefined8 * Stl_CopyQuads(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 4) {
    if (param_3 != (undefined8 *)0x0) {
      *param_3 = *param_1;
      param_3[1] = param_1[1];
      param_3[2] = param_1[2];
      param_3[3] = param_1[3];
    }
    param_3 = param_3 + 4;
  }
  return param_3;
}



// ===== sub_06540  DynamicRefCntObj_Dtor0  size=15 =====

void DynamicRefCntObj_Dtor0(undefined8 *param_1)

{
  *param_1 = DynamicRefCntObj::vftable;
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_06550  DynamicRefCntObj_Dtor  size=33 =====

undefined8 * DynamicRefCntObj_Dtor(undefined8 *param_1)

{
  *param_1 = DynamicRefCntObj::vftable;
  RefCntObject_Ctor(param_1);
  return param_1;
}



// ===== sub_06575  DynamicRefCntObj_Unreachable  size=1 =====

void DynamicRefCntObj_Unreachable(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}



// ===== sub_06580  AchievementEvent_VtableDestructor  size=51 =====

undefined8 * AchievementEvent_VtableDestructor(undefined8 *param_1)

{
  *param_1 = AchievementEvent::vftable;
  LOCK();
  DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + -1;
  UNLOCK();
  *param_1 = DynamicRefCntObj::vftable;
  RefCntObject_Ctor(param_1);
  return param_1;
}



// ===== sub_065C0  AchievementEvent_VtableDelete  size=33 =====

void AchievementEvent_VtableDelete(undefined8 *param_1)

{
  *param_1 = AchievementEvent::vftable;
  LOCK();
  DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + -1;
  UNLOCK();
  *param_1 = DynamicRefCntObj::vftable;
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_090C0  PointerVector_Resize  size=140 =====

void PointerVector_Resize(longlong *param_1,ulonglong param_2)

{
  undefined8 *_Dst;
  undefined8 *_Src;
  ulonglong uVar1;
  undefined8 local_18 [2];
  
  _Src = (undefined8 *)param_1[1];
  local_18[0] = 0;
  uVar1 = (longlong)_Src - *param_1 >> 3;
  if (uVar1 < param_2) {
    PointerVector_InsertGrow(param_1,_Src,param_2 - uVar1,local_18);
    return;
  }
  if ((param_2 < uVar1) && (_Dst = (undefined8 *)(*param_1 + param_2 * 8), _Dst != _Src)) {
    memmove(_Dst,_Src,0);
    param_1[1] = (longlong)_Dst;
  }
  return;
}



// ===== sub_09150  PointerVector_Clear  size=84 =====

void PointerVector_Clear(undefined8 *param_1)

{
  void *_Dst;
  
  _Dst = (void *)*param_1;
  if (_Dst != (void *)param_1[1]) {
    memmove(_Dst,(void *)param_1[1],0);
    param_1[1] = _Dst;
  }
  return;
}



// ===== sub_091B0  RedBlackTree_EraseRange  size=218 =====

undefined8 *
RedBlackTree_EraseRange(longlong param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 local_res8;
  longlong *local_res18;
  
  if ((param_3 == (longlong *)**(longlong **)(param_1 + 8)) &&
     (param_4 == *(longlong **)(param_1 + 8))) {
    AchievementEventManager_ClearPcMap(param_1);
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
    MapTwo_Erase(param_1,&local_res8,param_3);
    param_3 = local_res18;
  }
  *param_2 = param_3;
  return param_2;
}



// ===== sub_09290  RedBlackTree_Destroy  size=101 =====

void RedBlackTree_Destroy(undefined8 param_1,longlong *param_2)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_2 + 0x29);
  while (cVar1 == '\0') {
    RedBlackTree_Destroy(param_1,(longlong *)param_2[2]);
    plVar2 = (longlong *)*param_2;
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_2,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    param_2 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x29);
  }
  return;
}



// ===== sub_09300  RedBlackTree_FreeNode  size=31 =====

void RedBlackTree_FreeNode(longlong param_1)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce70931b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 8),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
  return;
}



// ===== sub_09320  PointerVector_InsertGrow  size=584 =====

void PointerVector_InsertGrow
               (longlong *param_1,undefined8 *param_2,ulonglong param_3,undefined8 *param_4)

{
  ulonglong uVar1;
  longlong lVar2;
  undefined8 uVar3;
  code *pcVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  longlong lVar7;
  ulonglong uVar8;
  undefined8 *local_res18 [2];
  
  if (param_3 != 0) {
    puVar5 = (undefined8 *)param_1[1];
    lVar7 = (longlong)puVar5 - *param_1 >> 3;
    if (0x1fffffffffffffffU - lVar7 < param_3) {
      std::_Xlength_error("vector<T> too long");
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    uVar1 = lVar7 + param_3;
    uVar8 = param_1[2] - *param_1 >> 3;
    if (uVar8 < uVar1) {
      if (0x1fffffffffffffff - (uVar8 >> 1) < uVar8) {
        uVar8 = 0;
      }
      else {
        uVar8 = uVar8 + (uVar8 >> 1);
      }
      if (uVar8 < uVar1) {
        uVar8 = uVar1;
      }
      puVar5 = (undefined8 *)
               (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                         (DAT_7ff6ce7b7428,uVar8 * 8,
                          L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                          ,0x3c,0xfffffffffffffffe);
      lVar7 = (longlong)param_2 - *param_1 >> 3;
      local_res18[0] = puVar5;
      Vector_CopyQword(puVar5 + lVar7,param_3,param_4);
      Vector_CopyRangeQword((undefined8 *)*param_1,param_2,puVar5);
      Vector_CopyRangeQword(param_2,(undefined8 *)param_1[1],puVar5 + lVar7 + param_3);
      lVar7 = *param_1;
      lVar2 = param_1[1];
      if (lVar7 != 0) {
        (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                  (DAT_7ff6ce7b7428,lVar7,
                   L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                   ,0x40);
      }
      param_1[2] = (longlong)(puVar5 + uVar8);
      param_1[1] = (longlong)(puVar5 + param_3 + (lVar2 - lVar7 >> 3));
      *param_1 = (longlong)puVar5;
    }
    else if ((ulonglong)((longlong)puVar5 - (longlong)param_2 >> 3) < param_3) {
      puVar6 = (undefined8 *)*param_4;
      local_res18[0] = puVar6;
      Vector_CopyRangeQword(param_2,puVar5,param_2 + param_3);
      Vector_CopyQword((undefined8 *)param_1[1],param_3 - (param_1[1] - (longlong)param_2 >> 3),
                       local_res18);
      param_1[1] = param_1[1] + param_3 * 8;
      lVar7 = param_1[1];
      for (; param_2 != (undefined8 *)(lVar7 + param_3 * -8); param_2 = param_2 + 1) {
        *param_2 = puVar6;
      }
    }
    else {
      uVar3 = *param_4;
      puVar6 = Vector_CopyRangeQword(puVar5 + -param_3,puVar5,puVar5);
      param_1[1] = (longlong)puVar6;
      lVar7 = (longlong)(puVar5 + -param_3) - (longlong)param_2 >> 3;
      memmove(puVar5 + -lVar7,param_2,lVar7 * 8);
      puVar5 = param_2;
      if (param_2 != param_2 + param_3) {
        do {
          *puVar5 = uVar3;
          puVar5 = puVar5 + 1;
        } while (puVar5 != param_2 + param_3);
      }
    }
  }
  return;
}



// ===== sub_44640  WideString_Clear  size=88 =====

void WideString_Clear(undefined8 *param_1)

{
  undefined8 uVar1;
  undefined **ppuVar2;
  
  if (7 < (ulonglong)param_1[3]) {
    uVar1 = *param_1;
    ppuVar2 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar2 + 0x10))
              (ppuVar2,uVar1,
               L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
               ,0x4c);
  }
  param_1[3] = 7;
  param_1[2] = 0;
  *(undefined2 *)param_1 = 0;
  return;
}



// ===== sub_4D240  AutoKeyTable_ClearBuffers  size=116 =====

void AutoKeyTable_ClearBuffers(longlong param_1)

{
  undefined **ppuVar1;
  
  if (*(longlong *)(param_1 + 0x40) != 0) {
    ppuVar1 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar1 + 0x10))
              (ppuVar1,*(undefined8 *)(param_1 + 0x40),L"src\\AutoKeyTable.cpp",0x2b);
    *(undefined8 *)(param_1 + 0x40) = 0;
  }
  if (*(longlong *)(param_1 + 0x48) != 0) {
    ppuVar1 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar1 + 0x10))
              (ppuVar1,*(undefined8 *)(param_1 + 0x48),L"src\\AutoKeyTable.cpp",0x31);
    *(undefined8 *)(param_1 + 0x48) = 0;
  }
  *(undefined8 *)(param_1 + 0x50) = 0;
  return;
}



// ===== sub_4D2C0  AutoKeyTable_PackStrings  size=337 =====

void AutoKeyTable_PackStrings
               (longlong param_1,longlong *param_2,longlong param_3,undefined1 param_4)

{
  int iVar1;
  undefined **ppuVar2;
  void *_Dst;
  longlong lVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined4 local_res8 [2];
  
  if (*(char *)(param_1 + 0x10) != '\0') {
    uVar5 = 0;
    iVar6 = 0;
    uVar4 = 0;
    if (*(longlong *)(param_1 + 0x38) != 0) {
      lVar3 = 0;
      do {
        if (*(longlong *)(*(longlong *)(param_1 + 0x18) + lVar3) != 0) {
          iVar1 = (**(code **)(*param_2 + 0x28))
                            (param_2,*(undefined8 *)(*(longlong *)(param_1 + 0x18) + lVar3),
                             *(undefined8 *)(param_3 + 8));
          iVar6 = iVar6 + iVar1;
        }
        uVar4 = uVar4 + 1;
        lVar3 = lVar3 + 8;
      } while ((ulonglong)uVar4 < *(ulonglong *)(param_1 + 0x38));
      if (0 < iVar6) {
        if (*(longlong *)(param_1 + 0x48) != 0) {
          ppuVar2 = DataReader_GetAllocator(0);
          (**(code **)(*ppuVar2 + 0x10))
                    (ppuVar2,*(undefined8 *)(param_1 + 0x48),L"src\\AutoKeyTable.cpp",0x85);
        }
        ppuVar2 = DataReader_GetAllocator(0);
        _Dst = (void *)(**(code **)*ppuVar2)(ppuVar2,(longlong)iVar6,L"src\\AutoKeyTable.cpp",0x88);
        *(void **)(param_1 + 0x48) = _Dst;
        *(int *)(param_1 + 0x54) = iVar6;
        memset(_Dst,0,(longlong)iVar6);
        local_res8[0] = 0;
        if (*(longlong *)(param_1 + 0x38) != 0) {
          lVar3 = 0;
          do {
            if (*(longlong *)(*(longlong *)(param_1 + 0x18) + lVar3) != 0) {
              (**(code **)(*param_2 + 0x30))
                        (param_2,*(undefined8 *)(*(longlong *)(param_1 + 0x18) + lVar3),
                         *(undefined8 *)(param_3 + 8),*(undefined8 *)(param_1 + 0x48),local_res8,
                         param_4);
            }
            uVar5 = uVar5 + 1;
            lVar3 = lVar3 + 8;
          } while ((ulonglong)uVar5 < *(ulonglong *)(param_1 + 0x38));
        }
      }
    }
  }
  return;
}



// ===== sub_4D420  AutoKeyTable_GetInfo  size=203 =====

void AutoKeyTable_GetInfo(longlong *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  longlong *plVar2;
  int iVar3;
  uint uVar4;
  
  uVar1 = (**(code **)(*param_1 + 8))();
  iVar3 = 0;
  uVar4 = 0;
  *param_2 = uVar1;
  param_2[1] = (int)param_1[7];
  if (param_1[7] != 0) {
    plVar2 = (longlong *)param_1[3];
    do {
      if (*plVar2 != 0) {
        iVar3 = iVar3 + 1;
      }
      uVar4 = uVar4 + 1;
      plVar2 = plVar2 + 1;
    } while ((ulonglong)uVar4 < (ulonglong)param_1[7]);
  }
  param_2[2] = iVar3;
  if (iVar3 < 1) {
    param_2[3] = 0;
  }
  else {
    param_2[3] = (uint)*(ushort *)(*(longlong *)(param_1[3] + 8) + 4);
  }
  param_2[4] = (int)param_1[10];
  param_2[5] = *(undefined4 *)((longlong)param_1 + 0x54);
  if (param_1[7] != 0) {
    PointerArray_Serialize((int *)param_1[3],param_1[7] << 3,(undefined8 *)(param_2 + 6));
  }
  if (0 < (int)param_1[10]) {
    PointerArray_Serialize
              ((int *)param_1[8],(longlong)(int)param_1[10],(undefined8 *)(param_2 + 10));
  }
  if (0 < *(int *)((longlong)param_1 + 0x54)) {
    PointerArray_Serialize
              ((int *)param_1[9],(longlong)*(int *)((longlong)param_1 + 0x54),
               (undefined8 *)(param_2 + 10));
  }
  return;
}



// ===== sub_4D510  AutoKeyTable_FindIteratorByRecord  size=279 =====

undefined8 * AutoKeyTable_FindIteratorByRecord(longlong param_1,longlong param_2)

{
  ulonglong uVar1;
  longlong lVar2;
  undefined **ppuVar3;
  undefined8 *puVar4;
  int iVar5;
  longlong *plVar6;
  uint uVar7;
  ulonglong uVar8;
  
  if ((param_2 == 0) || (uVar1 = *(ulonglong *)(param_1 + 0x38), uVar1 < 2)) {
    return (undefined8 *)0x0;
  }
  uVar8 = 1;
  if (1 < uVar1) {
    plVar6 = *(longlong **)(param_1 + 0x18);
    do {
      plVar6 = plVar6 + 1;
      uVar7 = (int)uVar8 + 1;
      uVar8 = (ulonglong)uVar7;
      if (*plVar6 == param_2) {
        if (uVar1 <= uVar8) goto LAB_7ff6ce74d5ba;
        plVar6 = *(longlong **)(param_1 + 0x18) + (int)uVar7;
        goto LAB_7ff6ce74d5a7;
      }
    } while (uVar8 < uVar1);
  }
  goto LAB_7ff6ce74d562;
  while( true ) {
    uVar8 = (ulonglong)((int)uVar8 + 1);
    plVar6 = plVar6 + 1;
    if (uVar1 <= uVar8) break;
LAB_7ff6ce74d5a7:
    if (*plVar6 != 0) break;
  }
LAB_7ff6ce74d5ba:
  if (uVar1 <= uVar8) {
    return (undefined8 *)0x0;
  }
LAB_7ff6ce74d562:
  ppuVar3 = DataReader_GetAllocator(1);
  puVar4 = (undefined8 *)(**(code **)*ppuVar3)(ppuVar3,0x20,L"src\\AutoKeyTable.cpp",0x4a5);
  if (puVar4 == (undefined8 *)0x0) {
    puVar4 = (undefined8 *)0x0;
  }
  else {
    *puVar4 = &PTR_AutoKeyIterator_Get_7ff6ce7536f0;
  }
  plVar6 = (longlong *)(param_1 + 0x18);
  *(undefined4 *)(puVar4 + 2) = 1;
  puVar4[1] = plVar6;
  lVar2 = *(longlong *)(*plVar6 + 8);
  while ((lVar2 == 0 && ((ulonglong)*(uint *)(puVar4 + 2) < *(ulonglong *)(param_1 + 0x38)))) {
    iVar5 = *(uint *)(puVar4 + 2) + 1;
    *(int *)(puVar4 + 2) = iVar5;
    lVar2 = *(longlong *)(*plVar6 + (longlong)iVar5 * 8);
  }
  *(int *)((longlong)puVar4 + 0x14) = (int)uVar8;
  *(undefined4 *)(puVar4 + 3) = *(undefined4 *)(param_1 + 0x38);
  return puVar4;
}



// ===== sub_4D630  AutoKeyTable_ReleaseIterator  size=66 =====

void AutoKeyTable_ReleaseIterator(undefined8 param_1,undefined8 *param_2)

{
  undefined **ppuVar1;
  
  if (param_2 != (undefined8 *)0x0) {
    *param_2 = &PTR_AutoKeyIterator_Get_7ff6ce7536f0;
    ppuVar1 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar1 + 0x10))(ppuVar1,param_2,L"src\\AutoKeyTable.cpp",0x4bd);
  }
  return;
}



// ===== sub_4D680  AutoKeyTable_CreateIterator  size=172 =====

undefined8 * AutoKeyTable_CreateIterator(longlong param_1)

{
  ulonglong uVar1;
  undefined **ppuVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  ulonglong uVar5;
  
  uVar1 = *(ulonglong *)(param_1 + 0x38);
  if (uVar1 < 2) {
    return (undefined8 *)0x0;
  }
  uVar5 = 1;
  if (1 < uVar1) {
    plVar4 = *(longlong **)(param_1 + 0x18);
    do {
      plVar4 = plVar4 + 1;
      if (*plVar4 != 0) break;
      uVar5 = (ulonglong)((int)uVar5 + 1);
    } while (uVar5 < uVar1);
  }
  if (uVar5 == uVar1) {
    return (undefined8 *)0x0;
  }
  ppuVar2 = DataReader_GetAllocator(1);
  puVar3 = (undefined8 *)(**(code **)*ppuVar2)(ppuVar2,0x20,L"src\\AutoKeyTable.cpp",0x47e);
  if (puVar3 != (undefined8 *)0x0) {
    *puVar3 = &PTR_AutoKeyIterator_Get_7ff6ce7536f0;
  }
  *(int *)(puVar3 + 2) = (int)uVar5;
  *(int *)((longlong)puVar3 + 0x14) = (int)uVar5;
  puVar3[1] = param_1 + 0x18;
  *(undefined4 *)(puVar3 + 3) = *(undefined4 *)(param_1 + 0x38);
  return puVar3;
}



// ===== sub_4D730  PointerArray_Fill  size=46 =====

void PointerArray_Fill(undefined8 *param_1,longlong param_2,undefined8 *param_3)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (param_1 != (undefined8 *)0x0) {
      *param_1 = *param_3;
    }
    param_1 = param_1 + 1;
  }
  return;
}



// ===== sub_4D760  PointerArray_Copy  size=50 =====

undefined8 * PointerArray_Copy(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    if (param_3 != (undefined8 *)0x0) {
      *param_3 = *param_1;
    }
    param_3 = param_3 + 1;
  }
  return param_3;
}



// ===== sub_4D7A0  PointerVector_Free  size=78 =====

void PointerVector_Free(longlong *param_1)

{
  longlong lVar1;
  undefined **ppuVar2;
  
  lVar1 = *param_1;
  if (lVar1 != 0) {
    ppuVar2 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar2 + 0x10))
              (ppuVar2,lVar1,
               L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
               ,0x4c);
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  return;
}



// ===== sub_4D7F0  AutoKeyTable_Constructor  size=86 =====

undefined8 * AutoKeyTable_Constructor(undefined8 *param_1)

{
  BaseTable_Initialize(param_1);
  *param_1 = &PTR_AutoKeyTable_DeletingDestructor_7ff6ce7537b0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  AutoKeyTable_ClearBuffers((longlong)param_1);
  return param_1;
}



// ===== sub_4D850  AutoKeyTable_Destructor  size=117 =====

void AutoKeyTable_Destructor(undefined8 *param_1)

{
  longlong lVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  
  uVar3 = 0xfffffffffffffffe;
  *param_1 = &PTR_AutoKeyTable_DeletingDestructor_7ff6ce7537b0;
  AutoKeyTable_ClearBuffers((longlong)param_1);
  lVar1 = param_1[3];
  if (lVar1 != 0) {
    ppuVar2 = DataReader_GetAllocator(0);
    (**(code **)(*ppuVar2 + 0x10))
              (ppuVar2,lVar1,
               L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
               ,0x4c,uVar3);
  }
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  BaseTable_Constructor(param_1);
  return;
}



// ===== sub_4D8D0  AutoKeyTable_DeletingDestructor  size=47 =====

undefined8 * AutoKeyTable_DeletingDestructor(undefined8 *param_1,uint param_2)

{
  AutoKeyTable_Destructor(param_1);
  if ((param_2 & 1) != 0) {
    AchievementEvent_NoopHandler();
  }
  return param_1;
}



// ===== sub_4D900  PointerVector_GrowAux  size=251 =====

void PointerVector_GrowAux(longlong *param_1,ulonglong param_2)

{
  longlong lVar1;
  longlong lVar2;
  code *pcVar3;
  undefined **ppuVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  undefined1 uVar7;
  undefined8 uVar8;
  
  uVar8 = 0xfffffffffffffffe;
  if (0x1fffffffffffffff < param_2) {
    std::_Xlength_error("vector<T> too long");
    pcVar3 = (code *)swi(3);
    (*pcVar3)();
    return;
  }
  if ((ulonglong)(param_1[2] - *param_1 >> 3) < param_2) {
    ppuVar4 = DataReader_GetAllocator(0);
    puVar5 = (undefined8 *)
             (**(code **)*ppuVar4)
                       (ppuVar4,param_2 * 8,
                        L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                        ,0x48);
    uVar7 = 0;
    uVar6 = 0;
    PointerArray_Copy((undefined8 *)*param_1,(undefined8 *)param_1[1],puVar5);
    lVar1 = *param_1;
    lVar2 = param_1[1];
    if (lVar1 != 0) {
      ppuVar4 = DataReader_GetAllocator(0);
      (**(code **)(*ppuVar4 + 0x10))
                (ppuVar4,lVar1,
                 L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                 ,0x4c,uVar6,uVar7,uVar8);
    }
    param_1[2] = (longlong)(puVar5 + param_2);
    param_1[1] = (longlong)(puVar5 + (lVar2 - lVar1 >> 3));
    *param_1 = (longlong)puVar5;
  }
  return;
}



// ===== sub_4DA00  PointerVector_InsertAux  size=746 =====

void PointerVector_InsertAux
               (longlong *param_1,longlong *param_2,ulonglong param_3,longlong *param_4)

{
  code *pcVar1;
  undefined **ppuVar2;
  undefined8 *puVar3;
  longlong lVar4;
  longlong lVar5;
  ulonglong uVar6;
  longlong *plVar7;
  longlong local_res18 [2];
  undefined8 uVar8;
  undefined1 uVar9;
  ulonglong uVar10;
  undefined8 *puVar11;
  
  if (param_3 != 0) {
    puVar11 = (undefined8 *)param_1[1];
    lVar4 = (longlong)puVar11 - *param_1 >> 3;
    if (0x1fffffffffffffffU - lVar4 < param_3) {
      std::_Xlength_error("vector<T> too long");
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
    uVar10 = lVar4 + param_3;
    uVar6 = param_1[2] - *param_1 >> 3;
    if (uVar6 < uVar10) {
      if (0x1fffffffffffffff - (uVar6 >> 1) < uVar6) {
        uVar6 = 0;
      }
      else {
        uVar6 = uVar6 + (uVar6 >> 1);
      }
      if (uVar6 < uVar10) {
        uVar6 = uVar10;
      }
      uVar10 = uVar6;
      ppuVar2 = DataReader_GetAllocator(0);
      local_res18[0] = uVar6 * 8;
      puVar3 = (undefined8 *)
               (**(code **)*ppuVar2)
                         (ppuVar2,local_res18[0],
                          L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                          ,0x48);
      lVar4 = (longlong)param_2 - *param_1 >> 3;
      puVar11 = puVar3;
      PointerArray_Fill(puVar3 + lVar4,param_3,param_4);
      PointerArray_Copy((undefined8 *)*param_1,param_2,puVar3);
      uVar9 = 0;
      uVar8 = 0;
      PointerArray_Copy(param_2,(undefined8 *)param_1[1],puVar3 + lVar4 + param_3);
      lVar4 = *param_1;
      lVar5 = param_1[1];
      if (lVar4 != 0) {
        ppuVar2 = DataReader_GetAllocator(0);
        (**(code **)(*ppuVar2 + 0x10))
                  (ppuVar2,lVar4,
                   L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                   ,0x4c,uVar8,uVar9,uVar10,puVar11);
      }
      param_1[2] = local_res18[0] + (longlong)puVar3;
      param_1[1] = (longlong)(puVar3 + param_3 + (lVar5 - lVar4 >> 3));
      *param_1 = (longlong)puVar3;
    }
    else if ((ulonglong)((longlong)puVar11 - (longlong)param_2 >> 3) < param_3) {
      lVar4 = *param_4;
      local_res18[0] = lVar4;
      PointerArray_Copy(param_2,puVar11,param_2 + param_3);
      PointerArray_Fill((undefined8 *)param_1[1],param_3 - (param_1[1] - (longlong)param_2 >> 3),
                        local_res18);
      param_1[1] = param_1[1] + param_3 * 8;
      lVar5 = param_1[1];
      for (; param_2 != (longlong *)(lVar5 + param_3 * -8); param_2 = param_2 + 1) {
        *param_2 = lVar4;
      }
    }
    else {
      lVar4 = *param_4;
      puVar3 = PointerArray_Copy(puVar11 + -param_3,puVar11,puVar11);
      param_1[1] = (longlong)puVar3;
      lVar5 = (longlong)(puVar11 + -param_3) - (longlong)param_2 >> 3;
      memmove(puVar11 + -lVar5,param_2,lVar5 * 8);
      plVar7 = param_2;
      if (param_2 != param_2 + param_3) {
        do {
          *plVar7 = lVar4;
          plVar7 = plVar7 + 1;
        } while (plVar7 != param_2 + param_3);
      }
    }
  }
  return;
}



// ===== sub_4DCF0  AutoKeyTable_ClearAux  size=135 =====

void AutoKeyTable_ClearAux(longlong *param_1,ulonglong param_2,longlong param_3)

{
  longlong *_Dst;
  longlong *_Src;
  ulonglong uVar1;
  longlong local_res18 [2];
  
  _Src = (longlong *)param_1[1];
  uVar1 = (longlong)_Src - *param_1 >> 3;
  local_res18[0] = param_3;
  if (uVar1 < param_2) {
    PointerVector_InsertAux(param_1,_Src,param_2 - uVar1,local_res18);
    return;
  }
  if ((param_2 < uVar1) && (_Dst = (longlong *)(*param_1 + param_2 * 8), _Dst != _Src)) {
    memmove(_Dst,_Src,0);
    param_1[1] = (longlong)_Dst;
  }
  return;
}



// ===== sub_4DD80  PointerVector_ReserveAux  size=192 =====

void PointerVector_ReserveAux(longlong *param_1,ulonglong param_2)

{
  void *_Dst;
  longlong local_res10;
  
  if (param_2 != 0) {
    if (param_1[4] == 0) {
      PointerVector_GrowAux(param_1,param_2);
      _Dst = (void *)*param_1;
      local_res10 = 0;
      if (_Dst != (void *)param_1[1]) {
        memmove(_Dst,(void *)param_1[1],0);
        param_1[1] = (longlong)_Dst;
      }
      PointerVector_InsertAux(param_1,(longlong *)*param_1,param_2,&local_res10);
      param_1[4] = param_2;
      return;
    }
    if ((ulonglong)param_1[4] < param_2) {
      PointerVector_GrowAux(param_1,param_2);
      AutoKeyTable_ClearAux(param_1,param_2,0);
      param_1[4] = param_2;
    }
  }
  return;
}



// ===== sub_4DE40  AutoKeyTable_PrepareRecords  size=363 =====

undefined8
AutoKeyTable_PrepareRecords(longlong param_1,undefined8 param_2,longlong *param_3,longlong param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  void *pvVar4;
  undefined **ppuVar5;
  ulonglong uVar6;
  int iVar7;
  longlong lVar8;
  undefined1 local_res8 [4];
  ushort local_resc;
  
  AutoKeyTable_ClearBuffers(param_1);
  iVar7 = 0;
  uVar6 = 1;
  if (0 < *(int *)(param_4 + 0x40)) {
    lVar8 = 0;
    do {
      plVar2 = *(longlong **)(lVar8 + *(longlong *)(param_4 + 0x38));
      if ((plVar2 != (longlong *)0x0) &&
         (plVar2 = (longlong *)(**(code **)(*plVar2 + 0x10))(), plVar2 != (longlong *)0x0)) {
        for (plVar2 = (longlong *)(**(code **)(*plVar2 + 8))(plVar2); plVar2 != (longlong *)0x0;
            plVar2 = (longlong *)(**(code **)(*plVar2 + 0x10))(plVar2)) {
          plVar3 = (longlong *)(**(code **)(*plVar2 + 0x58))(plVar2);
          cVar1 = (**(code **)(*plVar3 + 8))(plVar3);
          if (cVar1 == '\0') break;
          cVar1 = (**(code **)(*param_3 + 0x10))
                            (param_3,plVar2,*(undefined8 *)(param_4 + 8),local_res8);
          if (cVar1 < '\0') {
            local_resc = 6;
          }
          *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x50) + (uint)local_resc;
          if (*(char *)(param_1 + 0x11) != '\0') {
            *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x50) + 8;
          }
          uVar6 = uVar6 + 1;
        }
      }
      iVar7 = iVar7 + 1;
      lVar8 = lVar8 + 8;
    } while (iVar7 < *(int *)(param_4 + 0x40));
  }
  pvVar4 = (void *)PointerVector_ReserveAux((longlong *)(param_1 + 0x18),uVar6);
  if (0 < *(int *)(param_1 + 0x50)) {
    ppuVar5 = DataReader_GetAllocator(0);
    pvVar4 = (void *)(**(code **)*ppuVar5)
                               (ppuVar5,(longlong)*(int *)(param_1 + 0x50),L"src\\AutoKeyTable.cpp",
                                0x69);
    *(void **)(param_1 + 0x40) = pvVar4;
    pvVar4 = memset(pvVar4,0,(longlong)*(int *)(param_1 + 0x50));
  }
  return CONCAT71((int7)((ulonglong)pvVar4 >> 8),1);
}



// ===== sub_4DFB0  AutoKeyTable_LoadXml  size=571 =====

ulonglong AutoKeyTable_LoadXml
                    (longlong param_1,undefined8 param_2,longlong *param_3,longlong param_4,
                    undefined8 param_5)

{
  char cVar1;
  int iVar2;
  ulonglong uVar3;
  longlong *plVar4;
  longlong *plVar5;
  undefined8 uVar6;
  undefined1 *puVar7;
  longlong lVar8;
  undefined1 *puVar9;
  int iVar10;
  ulonglong local_48;
  ulonglong local_40;
  longlong local_38;
  
  uVar3 = AutoKeyTable_PrepareRecords(param_1,param_2,param_3,param_4);
  if ((char)uVar3 == '\0') {
    return uVar3;
  }
  iVar10 = *(int *)(param_1 + 0x50);
  if (iVar10 < 1) {
    return uVar3 & 0xffffffffffffff00;
  }
  puVar9 = *(undefined1 **)(param_1 + 0x40);
  local_48 = 1;
  local_40 = 0;
  if (0 < *(int *)(param_4 + 0x40)) {
    local_38 = 0;
    do {
      lVar8 = local_38;
      iVar2 = (int)local_40;
      plVar4 = *(longlong **)(local_38 + *(longlong *)(param_4 + 0x38));
      if (((plVar4 != (longlong *)0x0) &&
          (plVar4 = (longlong *)(**(code **)(*plVar4 + 0x10))(), plVar4 != (longlong *)0x0)) &&
         (plVar4 = (longlong *)(**(code **)(*plVar4 + 8))(plVar4), plVar4 != (longlong *)0x0)) {
        do {
          plVar5 = (longlong *)(**(code **)(*plVar4 + 0x58))(plVar4);
          cVar1 = (**(code **)(*plVar5 + 8))();
          if (cVar1 == '\0') break;
          puVar7 = puVar9;
          iVar2 = iVar10;
          if (*(char *)(param_1 + 0x11) != '\0') {
            puVar7 = puVar9 + 8;
            iVar2 = iVar10 + -8;
          }
          if (iVar2 < 1) break;
          *puVar7 = 0xff;
          *(undefined2 *)(puVar7 + 2) = 0xffff;
          *(undefined2 *)(puVar7 + 4) = 6;
          cVar1 = (**(code **)(*param_3 + 0x20))
                            (param_3,plVar4,*(undefined8 *)(param_4 + 8),puVar7,(longlong)iVar2,
                             param_5,&local_48);
          if (-1 < cVar1) {
            if (((*(code **)(param_4 + 0x30) == (code *)0x0) ||
                (cVar1 = (**(code **)(param_4 + 0x30))(puVar7), cVar1 != '\0')) &&
               ((local_48 < *(ulonglong *)(param_1 + 0x38) &&
                (*(longlong *)(*(longlong *)(param_1 + 0x18) + local_48 * 8) == 0)))) {
              *(undefined1 **)(*(longlong *)(param_1 + 0x18) + local_48 * 8) = puVar7;
            }
            else {
              if (*(char *)(param_1 + 0x10) != '\0') {
                (**(code **)(*param_3 + 0x38))(param_3,puVar7,*(undefined8 *)(param_4 + 8));
              }
              *puVar7 = 0xff;
              *(undefined2 *)(puVar7 + 2) = 0xffff;
              *(undefined2 *)(puVar7 + 4) = 6;
            }
          }
          puVar9 = puVar9 + *(ushort *)(puVar7 + 4);
          iVar10 = iVar10 - (uint)*(ushort *)(puVar7 + 4);
          if (*(char *)(param_1 + 0x11) != '\0') {
            puVar9 = puVar9 + 8;
            iVar10 = iVar10 + -8;
          }
          local_48 = local_48 + 1;
          plVar4 = (longlong *)(**(code **)(*plVar4 + 0x10))(plVar4);
        } while (plVar4 != (longlong *)0x0);
        iVar2 = (int)local_40;
        lVar8 = local_38;
      }
      local_40 = (ulonglong)(iVar2 + 1U);
      local_38 = lVar8 + 8;
    } while ((int)(iVar2 + 1U) < *(int *)(param_4 + 0x40));
  }
  uVar6 = AutoKeyTable_PackStrings(param_1,param_3,param_4,0);
  return CONCAT71((int7)((ulonglong)uVar6 >> 8),1);
}



// ===== sub_4E1F0  AutoKeyTable_LoadBinary  size=607 =====

ulonglong AutoKeyTable_LoadBinary
                    (longlong param_1,longlong *param_2,longlong param_3,ulonglong *param_4,
                    ulonglong param_5)

{
  ulonglong uVar1;
  ulonglong in_RAX;
  ulonglong uVar2;
  undefined **ppuVar3;
  void *pvVar4;
  char *pcVar5;
  ulonglong uVar6;
  uint uVar7;
  ulonglong uVar8;
  char *pcVar9;
  longlong lVar10;
  uint uVar11;
  int iVar12;
  
  if (param_4 == (ulonglong *)0x0) {
    return in_RAX & 0xffffffffffffff00;
  }
  uVar2 = AutoKeyTable_ClearBuffers(param_1);
  uVar1 = *param_4;
  if (7 < param_5) {
    uVar2 = (ulonglong)(uint)param_4[1];
    *(uint *)(param_1 + 0x50) = (uint)param_4[1];
    if (0xb < param_5) {
      uVar2 = (ulonglong)*(uint *)((longlong)param_4 + 0xc);
      *(uint *)(param_1 + 0x54) = *(uint *)((longlong)param_4 + 0xc);
      if (0xf < param_5) {
        uVar2 = param_4[2];
        pvVar4 = (void *)0x0;
        uVar8 = 0x11;
        if (param_5 < 0x11) {
LAB_7ff6ce74e320:
          return (ulonglong)pvVar4 & 0xffffffffffffff00;
        }
        if (0 < *(int *)(param_1 + 0x50)) {
          ppuVar3 = DataReader_GetAllocator(0);
          pvVar4 = (void *)(**(code **)*ppuVar3)
                                     (ppuVar3,(longlong)*(int *)(param_1 + 0x50),
                                      L"src\\AutoKeyTable.cpp",0x2ee);
          *(void **)(param_1 + 0x40) = pvVar4;
          memset(pvVar4,0,(longlong)*(int *)(param_1 + 0x50));
          pvVar4 = memmove(*(void **)(param_1 + 0x40),(void *)((longlong)param_4 + 0x11),
                           (longlong)*(int *)(param_1 + 0x50));
          uVar8 = (longlong)*(int *)(param_1 + 0x50) + 0x11;
          if (param_5 < uVar8) goto LAB_7ff6ce74e320;
        }
        if (0 < *(int *)(param_1 + 0x54)) {
          ppuVar3 = DataReader_GetAllocator(0);
          pvVar4 = (void *)(**(code **)*ppuVar3)
                                     (ppuVar3,(longlong)*(int *)(param_1 + 0x54),
                                      L"src\\AutoKeyTable.cpp",0x2fe);
          *(void **)(param_1 + 0x48) = pvVar4;
          memset(pvVar4,0,(longlong)*(int *)(param_1 + 0x54));
          pvVar4 = memmove(*(void **)(param_1 + 0x48),(void *)((longlong)param_4 + uVar8),
                           (longlong)*(int *)(param_1 + 0x54));
          if (param_5 < (longlong)*(int *)(param_1 + 0x54) + uVar8) goto LAB_7ff6ce74e320;
        }
        pcVar9 = *(char **)(param_1 + 0x40);
        if ((pcVar9 == (char *)0x0) || (uVar1 == 0)) {
          return CONCAT71((int7)((ulonglong)pvVar4 >> 8),1);
        }
        iVar12 = *(int *)(param_1 + 0x50);
        uVar8 = 1;
        PointerVector_ReserveAux((longlong *)(param_1 + 0x18),uVar1);
        uVar7 = 0;
        uVar11 = 0;
        if (uVar1 != 0) {
          uVar6 = 0;
          do {
            pcVar5 = pcVar9;
            if (*(char *)(param_1 + 0x11) != '\0') {
              pcVar5 = pcVar9 + 8;
            }
            if (((*pcVar5 != -1) && (uVar8 < *(ulonglong *)(param_1 + 0x38))) &&
               (*(longlong *)(*(longlong *)(param_1 + 0x18) + uVar8 * 8) == 0)) {
              *(char **)(*(longlong *)(param_1 + 0x18) + uVar8 * 8) = pcVar5;
            }
            if (uVar6 != uVar1 - 1) {
              pcVar9 = pcVar9 + *(ushort *)(pcVar5 + 4);
              iVar12 = iVar12 - (uint)*(ushort *)(pcVar5 + 4);
              if (*(char *)(param_1 + 0x11) != '\0') {
                pcVar9 = pcVar9 + 8;
                iVar12 = iVar12 + -8;
              }
              uVar8 = uVar8 + 1;
            }
            uVar11 = uVar11 + 1;
            uVar6 = (ulonglong)uVar11;
          } while (uVar6 < uVar1);
        }
        uVar8 = *(ulonglong *)(param_1 + 0x38);
        if ((uVar8 != uVar1) || (iVar12 != 0)) {
          return uVar8 & 0xffffffffffffff00;
        }
        *(char *)(param_1 + 0x10) = (char)uVar2;
        if (((char)uVar2 != '\0') && (uVar8 != 0)) {
          lVar10 = 0;
          do {
            if (*(longlong *)(lVar10 + *(longlong *)(param_1 + 0x18)) != 0) {
              (**(code **)(*param_2 + 0x48))
                        (param_2,*(undefined8 *)(lVar10 + *(longlong *)(param_1 + 0x18)),
                         *(undefined8 *)(param_3 + 8),*(undefined8 *)(param_1 + 0x48),1);
            }
            uVar7 = uVar7 + 1;
            lVar10 = lVar10 + 8;
            uVar8 = (ulonglong)uVar7;
          } while (uVar8 < *(ulonglong *)(param_1 + 0x38));
        }
        return CONCAT71((int7)(uVar8 >> 8),1);
      }
    }
  }
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_4E450  PointerArray_Serialize  size=134 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong PointerArray_Serialize(int *param_1,longlong param_2,undefined8 *param_3)

{
  undefined8 uVar1;
  undefined1 auStack_a8 [32];
  uint local_88 [24];
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_a8;
  if (((param_1 == (int *)0x0) || (param_2 == 0)) || (param_3 == (undefined8 *)0x0)) {
    local_28 = local_28 & 0xffffffffffffff00;
  }
  else {
    *param_3 = 0;
    param_3[1] = 0;
    MD5_Init((undefined8 *)local_88);
    MD5_Update(local_88,param_1,(uint)param_2);
    uVar1 = MD5_Final(local_88,(undefined1 *)param_3);
    local_28 = CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
  }
  return local_28;
}



// ===== sub_4E4E0  VsnwprintfHelper  size=122 =====

int VsnwprintfHelper(short *param_1,ulonglong param_2,longlong param_3)

{
  short sVar1;
  short *psVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  
  iVar3 = 0;
  if ((param_2 == 0) || (0x7fffffff < param_2)) {
    iVar3 = -0x7ff8ffa9;
  }
  if (iVar3 < 0) {
    return iVar3;
  }
  iVar3 = 0;
  if (param_2 != 0) {
    lVar5 = 0x7ffffffe - param_2;
    lVar4 = param_3 - (longlong)param_1;
    psVar2 = param_1;
    while ((param_1 = psVar2, lVar5 + param_2 != 0 &&
           (sVar1 = *(short *)(lVar4 + (longlong)param_1), sVar1 != 0))) {
      *param_1 = sVar1;
      param_2 = param_2 - 1;
      psVar2 = param_1 + 1;
      if (param_2 == 0) {
        *param_1 = 0;
        return -0x7ff8ff86;
      }
    }
    if (param_2 != 0) goto LAB_7ff6ce74e551;
  }
  param_1 = param_1 + -1;
  iVar3 = -0x7ff8ff86;
LAB_7ff6ce74e551:
  *param_1 = 0;
  return iVar3;
}



// ===== sub_4E560  WideString_CopyHelper  size=25 =====

undefined8 WideString_CopyHelper(short *param_1,int param_2,longlong param_3)

{
  int iVar1;
  undefined4 extraout_var;
  
  iVar1 = VsnwprintfHelper(param_1,(longlong)(param_2 + 1),param_3);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar1) >> 8),-1 < iVar1);
}



// ===== sub_4E580  WideString_Length  size=81 =====

ulonglong WideString_Length(short *param_1)

{
  longlong lVar1;
  int iVar2;
  ulonglong uVar3;
  
  if (param_1 == (short *)0x0) {
    iVar2 = -0x7ff8ffa9;
  }
  else {
    iVar2 = 0;
    lVar1 = 0x7fffffff;
    do {
      if (*param_1 == 0) {
        if (lVar1 == 0) {
          iVar2 = -0x7ff8ffa9;
          uVar3 = 0;
        }
        else {
          uVar3 = 0x7fffffff - lVar1;
        }
        goto LAB_7ff6ce74e5ba;
      }
      param_1 = param_1 + 1;
      lVar1 = lVar1 + -1;
    } while (lVar1 != 0);
    iVar2 = -0x7ff8ffa9;
    uVar3 = 0;
LAB_7ff6ce74e5ba:
    if (-1 < iVar2) goto LAB_7ff6ce74e5be;
  }
  uVar3 = 0;
  if (iVar2 < 0) {
    return 0;
  }
LAB_7ff6ce74e5be:
  return uVar3 & 0xffffffff;
}



// ===== sub_4E5E0  BaseTable_Constructor  size=11 =====

void BaseTable_Constructor(undefined8 *param_1)

{
  *param_1 = DrTable::vftable;
  return;
}



// ===== sub_4E5F0  Table_FindByAlias  size=195 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 Table_FindByAlias(longlong *param_1,undefined8 param_2,longlong *param_3)

{
  undefined8 *puVar1;
  char cVar2;
  undefined8 uVar3;
  undefined1 auStack_218 [32];
  undefined8 local_1f8;
  undefined8 local_1e8 [2];
  wchar_t local_1d8;
  undefined1 local_1d6 [414];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_218;
  puVar1 = (undefined8 *)param_1[1];
  if (puVar1 != (undefined8 *)0x0) {
    local_1d8 = L'\0';
    memset(local_1d6,0,400);
    local_1f8 = param_2;
    ElReader_Vsnwprintf(&local_1d8,0xc9,L"%s:%s",*puVar1);
    local_1e8[0] = 0;
    cVar2 = (**(code **)(*param_3 + 8))(param_3,&local_1d8,local_1e8);
    if (cVar2 != '\0') {
      uVar3 = (**(code **)(*param_1 + 0x70))(param_1,local_1e8[0]);
      return uVar3;
    }
  }
  return 0;
}



// ===== sub_4E6C0  BaseTable_Initialize  size=28 =====

undefined8 * BaseTable_Initialize(undefined8 *param_1)

{
  param_1[1] = 0;
  *(undefined2 *)(param_1 + 2) = 0;
  *param_1 = &PTR_BaseTable_Destructor_7ff6ce7538c0;
  return param_1;
}



// ===== sub_4E6E0  BaseTable_Destructor  size=38 =====

undefined8 * BaseTable_Destructor(undefined8 *param_1,byte param_2)

{
  *param_1 = DrTable::vftable;
  if ((param_2 & 1) != 0) {
    AchievementEvent_NoopHandler();
  }
  return param_1;
}



// ===== sub_4E710  MD5_Compress  size=2142 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void MD5_Compress(longlong param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int *local_a8 [4];
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)local_a8;
  uVar11 = *(uint *)(param_1 + 0xc);
  uVar10 = *(uint *)(param_1 + 0x10);
  local_a8[0] = param_2;
  if (((ulonglong)param_2 & 3) != 0) {
    local_88 = *(undefined8 *)param_2;
    uStack_80 = *(undefined8 *)(param_2 + 2);
    local_78 = *(undefined8 *)(param_2 + 4);
    uStack_70 = *(undefined8 *)(param_2 + 6);
    local_a8[0] = (int *)&local_88;
    local_68 = *(undefined8 *)(param_2 + 8);
    uStack_60 = *(undefined8 *)(param_2 + 10);
    local_58 = *(undefined8 *)(param_2 + 0xc);
    uStack_50 = *(undefined8 *)(param_2 + 0xe);
  }
  iVar1 = local_a8[0][5];
  iVar2 = local_a8[0][7];
  uVar9 = (~uVar11 & *(uint *)(param_1 + 0x14) | uVar10 & uVar11) + *local_a8[0] + -0x28955b88 +
          *(int *)(param_1 + 8);
  uVar8 = (uVar9 * 0x80 | uVar9 >> 0x19) + uVar11;
  uVar9 = (~uVar8 & uVar10 | uVar11 & uVar8) + local_a8[0][1] + -0x173848aa +
          *(uint *)(param_1 + 0x14);
  uVar9 = (uVar9 * 0x1000 | uVar9 >> 0x14) + uVar8;
  uVar10 = (~uVar9 & uVar11 | uVar9 & uVar8) + local_a8[0][2] + 0x242070db + uVar10;
  uVar10 = (uVar10 >> 0xf | uVar10 * 0x20000) + uVar9;
  uVar11 = (~uVar10 & uVar8 | uVar9 & uVar10) + local_a8[0][3] + -0x3e423112 + uVar11;
  uVar11 = (uVar11 >> 10 | uVar11 * 0x400000) + uVar10;
  uVar8 = (~uVar11 & uVar9 | uVar10 & uVar11) + local_a8[0][4] + -0xa83f051 + uVar8;
  uVar8 = (uVar8 * 0x80 | uVar8 >> 0x19) + uVar11;
  uVar9 = (~uVar8 & uVar10 | uVar11 & uVar8) + iVar1 + 0x4787c62a + uVar9;
  uVar9 = (uVar9 * 0x1000 | uVar9 >> 0x14) + uVar8;
  uVar10 = (~uVar9 & uVar11 | uVar9 & uVar8) + local_a8[0][6] + -0x57cfb9ed + uVar10;
  uVar10 = (uVar10 >> 0xf | uVar10 * 0x20000) + uVar9;
  uVar11 = (~uVar10 & uVar8 | uVar9 & uVar10) + iVar2 + -0x2b96aff + uVar11;
  iVar3 = local_a8[0][10];
  iVar4 = local_a8[0][0xc];
  iVar5 = local_a8[0][0xd];
  uVar11 = (uVar11 >> 10 | uVar11 * 0x400000) + uVar10;
  uVar8 = (~uVar11 & uVar9 | uVar10 & uVar11) + local_a8[0][8] + 0x698098d8 + uVar8;
  uVar8 = (uVar8 * 0x80 | uVar8 >> 0x19) + uVar11;
  uVar9 = (~uVar8 & uVar10 | uVar11 & uVar8) + local_a8[0][9] + -0x74bb0851 + uVar9;
  uVar9 = (uVar9 * 0x1000 | uVar9 >> 0x14) + uVar8;
  uVar10 = (~uVar9 & uVar11 | uVar9 & uVar8) + iVar3 + -0xa44f + uVar10;
  uVar10 = (uVar10 >> 0xf | uVar10 * 0x20000) + uVar9;
  iVar6 = local_a8[0][0xe];
  uVar11 = (~uVar10 & uVar8 | uVar9 & uVar10) + local_a8[0][0xb] + -0x76a32842 + uVar11;
  uVar11 = (uVar11 >> 10 | uVar11 * 0x400000) + uVar10;
  uVar8 = (~uVar11 & uVar9 | uVar10 & uVar11) + iVar4 + 0x6b901122 + uVar8;
  uVar8 = (uVar8 * 0x80 | uVar8 >> 0x19) + uVar11;
  uVar9 = (~uVar8 & uVar10 | uVar11 & uVar8) + iVar5 + -0x2678e6d + uVar9;
  uVar9 = (uVar9 * 0x1000 | uVar9 >> 0x14) + uVar8;
  uVar10 = (~uVar9 & uVar11 | uVar9 & uVar8) + iVar6 + -0x5986bc72 + uVar10;
  iVar7 = local_a8[0][0xf];
  uVar10 = (uVar10 >> 0xf | uVar10 * 0x20000) + uVar9;
  uVar11 = (~uVar10 & uVar8 | uVar9 & uVar10) + iVar7 + 0x49b40821 + uVar11;
  uVar11 = (uVar11 >> 10 | uVar11 * 0x400000) + uVar10;
  uVar8 = (~uVar9 & uVar10 | uVar9 & uVar11) + local_a8[0][1] + -0x9e1da9e + uVar8;
  uVar8 = (uVar8 * 0x20 | uVar8 >> 0x1b) + uVar11;
  uVar9 = (~uVar10 & uVar11 | uVar10 & uVar8) + local_a8[0][6] + -0x3fbf4cc0 + uVar9;
  uVar9 = (uVar9 * 0x200 | uVar9 >> 0x17) + uVar8;
  uVar10 = (~uVar11 & uVar8 | uVar9 & uVar11) + local_a8[0][0xb] + 0x265e5a51 + uVar10;
  uVar10 = (uVar10 * 0x4000 | uVar10 >> 0x12) + uVar9;
  uVar11 = (~uVar8 & uVar9 | uVar10 & uVar8) + *local_a8[0] + -0x16493856 + uVar11;
  uVar11 = (uVar11 >> 0xc | uVar11 * 0x100000) + uVar10;
  uVar8 = (~uVar9 & uVar10 | uVar9 & uVar11) + iVar1 + -0x29d0efa3 + uVar8;
  uVar8 = (uVar8 * 0x20 | uVar8 >> 0x1b) + uVar11;
  uVar9 = (~uVar10 & uVar11 | uVar10 & uVar8) + iVar3 + 0x2441453 + uVar9;
  uVar9 = (uVar9 * 0x200 | uVar9 >> 0x17) + uVar8;
  uVar10 = (~uVar11 & uVar8 | uVar9 & uVar11) + iVar7 + -0x275e197f + uVar10;
  uVar10 = (uVar10 * 0x4000 | uVar10 >> 0x12) + uVar9;
  uVar11 = (~uVar8 & uVar9 | uVar10 & uVar8) + local_a8[0][4] + -0x182c0438 + uVar11;
  uVar11 = (uVar11 >> 0xc | uVar11 * 0x100000) + uVar10;
  uVar8 = (~uVar9 & uVar10 | uVar9 & uVar11) + local_a8[0][9] + 0x21e1cde6 + uVar8;
  uVar8 = (uVar8 * 0x20 | uVar8 >> 0x1b) + uVar11;
  uVar9 = (~uVar10 & uVar11 | uVar10 & uVar8) + iVar6 + -0x3cc8f82a + uVar9;
  uVar9 = (uVar9 * 0x200 | uVar9 >> 0x17) + uVar8;
  uVar10 = (~uVar11 & uVar8 | uVar9 & uVar11) + local_a8[0][3] + -0xb2af279 + uVar10;
  uVar10 = (uVar10 * 0x4000 | uVar10 >> 0x12) + uVar9;
  uVar11 = (~uVar8 & uVar9 | uVar10 & uVar8) + local_a8[0][8] + 0x455a14ed + uVar11;
  uVar11 = (uVar11 >> 0xc | uVar11 * 0x100000) + uVar10;
  uVar8 = (~uVar9 & uVar10 | uVar9 & uVar11) + iVar5 + -0x561c16fb + uVar8;
  uVar8 = (uVar8 * 0x20 | uVar8 >> 0x1b) + uVar11;
  uVar9 = (~uVar10 & uVar11 | uVar10 & uVar8) + local_a8[0][2] + -0x3105c08 + uVar9;
  uVar9 = (uVar9 * 0x200 | uVar9 >> 0x17) + uVar8;
  uVar10 = (~uVar11 & uVar8 | uVar9 & uVar11) + iVar2 + 0x676f02d9 + uVar10;
  uVar10 = (uVar10 * 0x4000 | uVar10 >> 0x12) + uVar9;
  uVar11 = (~uVar8 & uVar9 | uVar10 & uVar8) + iVar4 + -0x72d5b376 + uVar11;
  uVar11 = (uVar11 >> 0xc | uVar11 * 0x100000) + uVar10;
  uVar8 = (uVar9 ^ uVar10 ^ uVar11) + iVar1 + -0x5c6be + uVar8;
  uVar8 = (uVar8 * 0x10 | uVar8 >> 0x1c) + uVar11;
  uVar9 = (uVar10 ^ uVar11 ^ uVar8) + local_a8[0][8] + -0x788e097f + uVar9;
  uVar9 = (uVar9 * 0x800 | uVar9 >> 0x15) + uVar8;
  uVar10 = (uVar9 ^ uVar11 ^ uVar8) + local_a8[0][0xb] + 0x6d9d6122 + uVar10;
  uVar10 = (uVar10 * 0x10000 | uVar10 >> 0x10) + uVar9;
  uVar11 = (uVar9 ^ uVar10 ^ uVar8) + iVar6 + -0x21ac7f4 + uVar11;
  uVar11 = (uVar11 >> 9 | uVar11 * 0x800000) + uVar10;
  uVar8 = (uVar9 ^ uVar10 ^ uVar11) + local_a8[0][1] + -0x5b4115bc + uVar8;
  uVar8 = (uVar8 * 0x10 | uVar8 >> 0x1c) + uVar11;
  uVar9 = (uVar10 ^ uVar11 ^ uVar8) + local_a8[0][4] + 0x4bdecfa9 + uVar9;
  uVar9 = (uVar9 * 0x800 | uVar9 >> 0x15) + uVar8;
  uVar10 = (uVar9 ^ uVar11 ^ uVar8) + iVar2 + -0x944b4a0 + uVar10;
  uVar10 = (uVar10 * 0x10000 | uVar10 >> 0x10) + uVar9;
  uVar11 = (uVar9 ^ uVar10 ^ uVar8) + iVar3 + -0x41404390 + uVar11;
  uVar11 = (uVar11 >> 9 | uVar11 * 0x800000) + uVar10;
  uVar8 = (uVar9 ^ uVar10 ^ uVar11) + iVar5 + 0x289b7ec6 + uVar8;
  uVar8 = (uVar8 * 0x10 | uVar8 >> 0x1c) + uVar11;
  uVar9 = (uVar10 ^ uVar11 ^ uVar8) + *local_a8[0] + -0x155ed806 + uVar9;
  uVar9 = (uVar9 * 0x800 | uVar9 >> 0x15) + uVar8;
  uVar10 = (uVar9 ^ uVar11 ^ uVar8) + local_a8[0][3] + -0x2b10cf7b + uVar10;
  uVar10 = (uVar10 * 0x10000 | uVar10 >> 0x10) + uVar9;
  uVar11 = (uVar9 ^ uVar10 ^ uVar8) + local_a8[0][6] + 0x4881d05 + uVar11;
  uVar11 = (uVar11 >> 9 | uVar11 * 0x800000) + uVar10;
  uVar8 = (uVar9 ^ uVar10 ^ uVar11) + local_a8[0][9] + -0x262b2fc7 + uVar8;
  uVar8 = (uVar8 * 0x10 | uVar8 >> 0x1c) + uVar11;
  uVar9 = (uVar10 ^ uVar11 ^ uVar8) + iVar4 + -0x1924661b + uVar9;
  uVar9 = (uVar9 * 0x800 | uVar9 >> 0x15) + uVar8;
  uVar10 = (uVar9 ^ uVar11 ^ uVar8) + iVar7 + 0x1fa27cf8 + uVar10;
  uVar10 = (uVar10 * 0x10000 | uVar10 >> 0x10) + uVar9;
  uVar11 = (uVar9 ^ uVar10 ^ uVar8) + local_a8[0][2] + -0x3b53a99b + uVar11;
  uVar11 = (uVar11 >> 9 | uVar11 * 0x800000) + uVar10;
  uVar8 = ((~uVar9 | uVar11) ^ uVar10) + *local_a8[0] + -0xbd6ddbc + uVar8;
  uVar8 = (uVar8 * 0x40 | uVar8 >> 0x1a) + uVar11;
  uVar9 = ((~uVar10 | uVar8) ^ uVar11) + iVar2 + 0x432aff97 + uVar9;
  uVar9 = (uVar9 * 0x400 | uVar9 >> 0x16) + uVar8;
  uVar10 = ((~uVar11 | uVar9) ^ uVar8) + iVar6 + -0x546bdc59 + uVar10;
  uVar10 = (uVar10 * 0x8000 | uVar10 >> 0x11) + uVar9;
  uVar11 = ((~uVar8 | uVar10) ^ uVar9) + iVar1 + -0x36c5fc7 + uVar11;
  uVar11 = (uVar11 >> 0xb | uVar11 * 0x200000) + uVar10;
  uVar8 = ((~uVar9 | uVar11) ^ uVar10) + iVar4 + 0x655b59c3 + uVar8;
  uVar8 = (uVar8 * 0x40 | uVar8 >> 0x1a) + uVar11;
  uVar9 = ((~uVar10 | uVar8) ^ uVar11) + local_a8[0][3] + -0x70f3336e + uVar9;
  uVar9 = (uVar9 * 0x400 | uVar9 >> 0x16) + uVar8;
  uVar10 = ((~uVar11 | uVar9) ^ uVar8) + iVar3 + -0x100b83 + uVar10;
  uVar10 = (uVar10 * 0x8000 | uVar10 >> 0x11) + uVar9;
  uVar11 = ((~uVar8 | uVar10) ^ uVar9) + local_a8[0][1] + -0x7a7ba22f + uVar11;
  uVar11 = (uVar11 >> 0xb | uVar11 * 0x200000) + uVar10;
  uVar8 = ((~uVar9 | uVar11) ^ uVar10) + local_a8[0][8] + 0x6fa87e4f + uVar8;
  uVar8 = (uVar8 * 0x40 | uVar8 >> 0x1a) + uVar11;
  uVar9 = ((~uVar10 | uVar8) ^ uVar11) + iVar7 + -0x1d31920 + uVar9;
  uVar9 = (uVar9 * 0x400 | uVar9 >> 0x16) + uVar8;
  uVar10 = ((~uVar11 | uVar9) ^ uVar8) + local_a8[0][6] + -0x5cfebcec + uVar10;
  uVar10 = (uVar10 * 0x8000 | uVar10 >> 0x11) + uVar9;
  uVar11 = ((~uVar8 | uVar10) ^ uVar9) + iVar5 + 0x4e0811a1 + uVar11;
  uVar11 = (uVar11 >> 0xb | uVar11 * 0x200000) + uVar10;
  uVar8 = ((~uVar9 | uVar11) ^ uVar10) + local_a8[0][4] + -0x8ac817e + uVar8;
  uVar8 = (uVar8 * 0x40 | uVar8 >> 0x1a) + uVar11;
  uVar9 = ((~uVar10 | uVar8) ^ uVar11) + local_a8[0][0xb] + -0x42c50dcb + uVar9;
  uVar9 = (uVar9 * 0x400 | uVar9 >> 0x16) + uVar8;
  uVar10 = ((~uVar11 | uVar9) ^ uVar8) + local_a8[0][2] + 0x2ad7d2bb + uVar10;
  uVar10 = (uVar10 * 0x8000 | uVar10 >> 0x11) + uVar9;
  uVar11 = ((~uVar8 | uVar10) ^ uVar9) + local_a8[0][9] + -0x14792c6f + uVar11;
  *(uint *)(param_1 + 8) = *(int *)(param_1 + 8) + uVar8;
  *(uint *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + uVar10;
  *(uint *)(param_1 + 0xc) = (uVar11 >> 0xb | uVar11 * 0x200000) + *(int *)(param_1 + 0xc) + uVar10;
  *(uint *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + uVar9;
  return;
}



// ===== sub_4EF70  MD5_Init  size=34 =====

void MD5_Init(undefined8 *param_1)

{
  *(undefined4 *)(param_1 + 1) = 0x67452301;
  *(undefined4 *)((longlong)param_1 + 0xc) = 0xefcdab89;
  *(undefined4 *)(param_1 + 2) = 0x98badcfe;
  *(undefined4 *)((longlong)param_1 + 0x14) = 0x10325476;
  *param_1 = 0;
  return;
}



// ===== sub_4EFA0  MD5_Update  size=242 =====

void MD5_Update(uint *param_1,int *param_2,uint param_3)

{
  uint uVar1;
  ulonglong uVar2;
  uint uVar3;
  
  if (0 < (int)param_3) {
    uVar3 = *param_1;
    *param_1 = *param_1 + param_3 * 8;
    uVar3 = uVar3 >> 3 & 0x3f;
    param_1[1] = param_1[1] + ((int)param_3 >> 0x1d);
    if (*param_1 < param_3 * 8) {
      param_1[1] = param_1[1] + 1;
    }
    if (uVar3 != 0) {
      if ((int)(uVar3 + param_3) < 0x41) {
        uVar1 = param_3;
      }
      else {
        uVar1 = 0x40 - uVar3;
      }
      memmove((void *)((longlong)(int)uVar3 + 0x18 + (longlong)param_1),param_2,(longlong)(int)uVar1
             );
      if ((int)(uVar1 + uVar3) < 0x40) {
        return;
      }
      param_2 = (int *)((longlong)param_2 + (longlong)(int)uVar1);
      param_3 = param_3 - uVar1;
      MD5_Compress((longlong)param_1,(int *)(param_1 + 6));
    }
    if (0x3f < (int)param_3) {
      uVar2 = (ulonglong)(param_3 >> 6);
      param_3 = param_3 + (param_3 >> 6) * -0x40;
      do {
        MD5_Compress((longlong)param_1,param_2);
        param_2 = param_2 + 0x10;
        uVar2 = uVar2 - 1;
      } while (uVar2 != 0);
    }
    if (param_3 != 0) {
      memmove(param_1 + 6,param_2,(longlong)(int)param_3);
    }
  }
  return;
}



// ===== sub_4F0A0  MD5_Final  size=620 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void MD5_Final(uint *param_1,undefined1 *param_2)

{
  uint uVar1;
  longlong lVar2;
  ulonglong uVar3;
  uint uVar4;
  int *piVar5;
  longlong lVar6;
  int iVar7;
  uint uVar8;
  undefined1 auStack_68 [32];
  undefined4 local_48;
  undefined1 local_44;
  undefined1 local_43;
  undefined1 local_42;
  undefined1 local_41;
  ulonglong local_40;
  
  local_40 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_68;
  uVar4 = *param_1;
  local_48._0_1_ = (undefined1)uVar4;
  uVar1 = param_1[1];
  local_48._1_1_ = (undefined1)(uVar4 >> 8);
  local_48._2_1_ = (undefined1)(uVar4 >> 0x10);
  local_48._3_1_ = (undefined1)(uVar4 >> 0x18);
  local_44 = (undefined1)uVar1;
  uVar4 = (-(*param_1 >> 3) - 9 & 0x3f) + 1;
  uVar8 = *param_1 >> 3 & 0x3f;
  local_43 = (undefined1)(uVar1 >> 8);
  local_41 = (undefined1)(uVar1 >> 0x18);
  piVar5 = (int *)&DAT_7ff6ce753970;
  local_42 = (undefined1)(uVar1 >> 0x10);
  if (uVar4 != 0) {
    *param_1 = *param_1 + uVar4 * 8;
    param_1[1] = param_1[1];
    if (*param_1 < uVar4 * 8) {
      param_1[1] = param_1[1] + 1;
    }
    if (uVar8 != 0) {
      if (uVar8 + uVar4 < 0x41) {
        uVar1 = uVar4;
      }
      else {
        uVar1 = 0x40 - uVar8;
      }
      memmove((void *)((longlong)(int)uVar8 + 0x18 + (longlong)param_1),&DAT_7ff6ce753970,
              (longlong)(int)uVar1);
      if ((int)(uVar1 + uVar8) < 0x40) goto LAB_7ff6ce74f1ed;
      piVar5 = (int *)(&DAT_7ff6ce753970 + (int)uVar1);
      uVar4 = uVar4 - uVar1;
      MD5_Compress((longlong)param_1,(int *)(param_1 + 6));
    }
    if (0x3f < (int)uVar4) {
      uVar3 = (ulonglong)(uVar4 >> 6);
      uVar4 = uVar4 + (uVar4 >> 6) * -0x40;
      do {
        MD5_Compress((longlong)param_1,piVar5);
        piVar5 = piVar5 + 0x10;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
    }
    if (uVar4 != 0) {
      memmove(param_1 + 6,piVar5,(longlong)(int)uVar4);
    }
  }
LAB_7ff6ce74f1ed:
  uVar4 = *param_1;
  uVar1 = uVar4 + 0x40;
  piVar5 = &local_48;
  uVar8 = 8;
  *param_1 = uVar1;
  uVar4 = uVar4 >> 3 & 0x3f;
  if (uVar1 < 0x40) {
    param_1[1] = param_1[1] + 1;
  }
  if (uVar4 != 0) {
    if (uVar4 + 8 < 0x41) {
      iVar7 = 8;
    }
    else {
      iVar7 = 0x40 - uVar4;
    }
    memmove((void *)((longlong)(int)uVar4 + 0x18 + (longlong)param_1),&local_48,(longlong)iVar7);
    if ((int)(iVar7 + uVar4) < 0x40) goto LAB_7ff6ce74f2a7;
    piVar5 = (int *)(auStack_68 + (longlong)iVar7 + 0x20);
    uVar8 = 8 - iVar7;
    MD5_Compress((longlong)param_1,(int *)(param_1 + 6));
    if (0x3f < (int)uVar8) {
      uVar3 = (ulonglong)(uVar8 >> 6);
      uVar8 = uVar8 + (uVar8 >> 6) * -0x40;
      do {
        MD5_Compress((longlong)param_1,piVar5);
        piVar5 = piVar5 + 0x10;
        uVar3 = uVar3 - 1;
      } while (uVar3 != 0);
    }
    if (uVar8 == 0) goto LAB_7ff6ce74f2a7;
  }
  memmove(param_1 + 6,piVar5,(longlong)(int)uVar8);
LAB_7ff6ce74f2a7:
  lVar6 = 0;
  uVar4 = 0;
  do {
    uVar1 = uVar4 + 1;
    lVar2 = lVar6 >> 2;
    lVar6 = lVar6 + 1;
    *param_2 = (char)(param_1[lVar2 + 2] >> (sbyte)((uVar4 & 3) << 3));
    param_2 = param_2 + 1;
    uVar4 = uVar1;
  } while ((int)uVar1 < 0x10);
  return;
}


