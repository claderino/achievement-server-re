// #### module: Timer.cpp   (23 functions) ####

// ===== sub_05FD0  Vector_Reserve24  size=182 =====

void Vector_Reserve24(longlong *param_1)

{
  code *pcVar1;
  longlong lVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  
  lVar2 = param_1[1] - *param_1;
  lVar2 = lVar2 / 6 + (lVar2 >> 0x3f);
  uVar4 = (lVar2 >> 2) - (lVar2 >> 0x3f);
  if (0xaaaaaaaaaaaaaa9 < uVar4) {
    std::_Xlength_error("vector<T> too long");
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  uVar4 = uVar4 + 1;
  uVar3 = (param_1[2] - *param_1) / 0x18;
  if (uVar3 < uVar4) {
    if (0xaaaaaaaaaaaaaaa - (uVar3 >> 1) < uVar3) {
      uVar3 = 0;
      if (uVar4 != 0) {
        uVar3 = uVar4;
      }
      Vector_Grow24(param_1,uVar3);
      return;
    }
    uVar3 = uVar3 + (uVar3 >> 1);
    if (uVar3 < uVar4) {
      uVar3 = uVar4;
    }
    Vector_Grow24(param_1,uVar3);
  }
  return;
}



// ===== sub_06090  Vector_Reserve32  size=137 =====

void Vector_Reserve32(longlong *param_1)

{
  code *pcVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  uVar3 = param_1[1] - *param_1 >> 5;
  if (0x7fffffffffffffe < uVar3) {
    std::_Xlength_error("vector<T> too long");
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  uVar3 = uVar3 + 1;
  uVar2 = param_1[2] - *param_1 >> 5;
  if (uVar2 < uVar3) {
    if (0x7ffffffffffffff - (uVar2 >> 1) < uVar2) {
      uVar2 = 0;
      if (uVar3 != 0) {
        uVar2 = uVar3;
      }
      Vector_Grow32(param_1,uVar2);
      return;
    }
    uVar2 = uVar2 + (uVar2 >> 1);
    if (uVar2 < uVar3) {
      uVar2 = uVar3;
    }
    Vector_Grow32(param_1,uVar2);
  }
  return;
}



// ===== sub_06120  Vector_Reserve8  size=137 =====

void Vector_Reserve8(longlong *param_1)

{
  code *pcVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  uVar3 = param_1[1] - *param_1 >> 3;
  if (0x1ffffffffffffffe < uVar3) {
    std::_Xlength_error("vector<T> too long");
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  uVar3 = uVar3 + 1;
  uVar2 = param_1[2] - *param_1 >> 3;
  if (uVar2 < uVar3) {
    if (0x1fffffffffffffff - (uVar2 >> 1) < uVar2) {
      uVar2 = 0;
      if (uVar3 != 0) {
        uVar2 = uVar3;
      }
      Vector_Grow8(param_1,uVar2);
      return;
    }
    uVar2 = uVar2 + (uVar2 >> 1);
    if (uVar2 < uVar3) {
      uVar2 = uVar3;
    }
    Vector_Grow8(param_1,uVar2);
  }
  return;
}



// ===== sub_061B0  Vector_Grow24  size=288 =====

void Vector_Grow24(longlong *param_1,ulonglong param_2)

{
  longlong lVar1;
  code *pcVar2;
  undefined8 *puVar3;
  longlong lVar4;
  
  if (0xaaaaaaaaaaaaaaa < param_2) {
    std::_Xlength_error("vector<T> too long");
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
  if ((ulonglong)((param_1[2] - *param_1) / 0x18) < param_2) {
    puVar3 = (undefined8 *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,param_2 * 0x18,
                        L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                        ,0x3c,0xfffffffffffffffe);
    Stl_CopyTriples((undefined8 *)*param_1,(undefined8 *)param_1[1],puVar3);
    lVar1 = *param_1;
    lVar4 = (param_1[1] - lVar1) / 6 + (param_1[1] - lVar1 >> 0x3f);
    if (lVar1 != 0) {
      (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                (DAT_7ff6ce7b7428,lVar1,
                 L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                 ,0x40);
    }
    param_1[2] = (longlong)(puVar3 + param_2 * 3);
    param_1[1] = (longlong)(puVar3 + ((lVar4 >> 2) - (lVar4 >> 0x3f)) * 3);
    *param_1 = (longlong)puVar3;
  }
  return;
}



// ===== sub_062D0  Vector_Grow32  size=223 =====

void Vector_Grow32(longlong *param_1,ulonglong param_2)

{
  longlong lVar1;
  longlong lVar2;
  code *pcVar3;
  undefined8 *puVar4;
  
  if (0x7ffffffffffffff < param_2) {
    std::_Xlength_error("vector<T> too long");
    pcVar3 = (code *)swi(3);
    (*pcVar3)();
    return;
  }
  if ((ulonglong)(param_1[2] - *param_1 >> 5) < param_2) {
    puVar4 = (undefined8 *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,param_2 * 0x20,
                        L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                        ,0x3c,0xfffffffffffffffe);
    Stl_CopyQuads((undefined8 *)*param_1,(undefined8 *)param_1[1],puVar4);
    lVar1 = *param_1;
    lVar2 = param_1[1];
    if (lVar1 != 0) {
      (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                (DAT_7ff6ce7b7428,lVar1,
                 L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                 ,0x40);
    }
    param_1[2] = (longlong)(puVar4 + param_2 * 4);
    param_1[1] = (lVar2 - lVar1 & 0xffffffffffffffe0U) + (longlong)puVar4;
    *param_1 = (longlong)puVar4;
  }
  return;
}



// ===== sub_063B0  Vector_Grow8  size=225 =====

void Vector_Grow8(longlong *param_1,ulonglong param_2)

{
  longlong lVar1;
  longlong lVar2;
  code *pcVar3;
  undefined8 *puVar4;
  
  if (0x1fffffffffffffff < param_2) {
    std::_Xlength_error("vector<T> too long");
    pcVar3 = (code *)swi(3);
    (*pcVar3)();
    return;
  }
  if ((ulonglong)(param_1[2] - *param_1 >> 3) < param_2) {
    puVar4 = (undefined8 *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,param_2 * 8,
                        L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                        ,0x3c,0xfffffffffffffffe);
    Vector_CopyRangeQword((undefined8 *)*param_1,(undefined8 *)param_1[1],puVar4);
    lVar1 = *param_1;
    lVar2 = param_1[1];
    if (lVar1 != 0) {
      (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
                (DAT_7ff6ce7b7428,lVar1,
                 L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                 ,0x40);
    }
    param_1[2] = (longlong)(puVar4 + param_2);
    param_1[1] = (longlong)(puVar4 + (lVar2 - lVar1 >> 3));
    *param_1 = (longlong)puVar4;
  }
  return;
}



// ===== sub_09A20  Vector_CopyQword  size=46 =====

void Vector_CopyQword(undefined8 *param_1,longlong param_2,undefined8 *param_3)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (param_1 != (undefined8 *)0x0) {
      *param_1 = *param_3;
    }
    param_1 = param_1 + 1;
  }
  return;
}



// ===== sub_09A50  Vector_CopyRangeQword  size=50 =====

undefined8 * Vector_CopyRangeQword(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    if (param_3 != (undefined8 *)0x0) {
      *param_3 = *param_1;
    }
    param_3 = param_3 + 1;
  }
  return param_3;
}



// ===== sub_09A90  AchievementLog_GetTag  size=8 =====

wchar_t * AchievementLog_GetTag(void)

{
  return L"achievement-log";
}



// ===== sub_27C40  TimerQueue_Destroy  size=290 =====

void TimerQueue_Destroy(undefined8 *param_1)

{
  longlong lVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  uint uVar5;
  undefined8 uVar6;
  
  uVar6 = 0xfffffffffffffffe;
  *param_1 = &PTR_TimerQueue_DestroyThunk_7ff6ce791b50;
  TimerQueue_HeapClear((longlong)param_1);
  if (param_1[8] != 0) {
    uVar5 = 0;
    if (*(int *)(param_1 + 7) != 0) {
      lVar4 = 0;
      do {
        lVar1 = param_1[8];
        while (plVar2 = *(longlong **)(lVar4 + 8 + lVar1), plVar2 != (longlong *)0x0) {
          lVar3 = plVar2[4];
          *(longlong *)(lVar4 + 8 + lVar1) = lVar3;
          if (lVar3 == 0) {
            *(undefined8 *)(lVar4 + 0x10 + lVar1) = 0;
          }
          plVar2[5] = 0;
          plVar2[4] = 0;
          *(undefined4 *)(plVar2 + 6) = 0xffffffff;
          (**(code **)(*plVar2 + 0x40))(plVar2);
          RefCnt_Release(plVar2,L"source\\Timer.cpp",0x138);
        }
        uVar5 = uVar5 + 1;
        lVar4 = lVar4 + 0x18;
      } while (uVar5 < *(uint *)(param_1 + 7));
    }
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[8],L"source\\Timer.cpp",0x23,uVar6);
    param_1[8] = 0;
  }
  if (param_1[10] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[10],
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
               ,0x40);
  }
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
                    /* WARNING: Could not recover jumptable at 0x7ff6ce727d5b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 2));
  return;
}



// ===== sub_27D70  TimerQueue_Init  size=217 =====

undefined8 TimerQueue_Init(longlong param_1,undefined4 param_2,uint param_3)

{
  longlong lVar1;
  uint uVar2;
  longlong lVar3;
  
  if (*(longlong *)(param_1 + 0x40) != 0) {
    LogWrite(0,(ushort *)L"source\\Timer.cpp",0x29,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Timer.cpp",0x29,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Timer.cpp",0x29,"");
  }
  *(undefined4 *)(param_1 + 8) = param_2;
  *(uint *)(param_1 + 0x38) = param_3;
  lVar1 = (**(code **)(*DAT_7ff6ce7b7428 + 0x20))
                    (DAT_7ff6ce7b7428,(ulonglong)param_3 * 0x18,L"source\\Timer.cpp",0x2e);
  uVar2 = 0;
  *(longlong *)(param_1 + 0x40) = lVar1;
  if (*(int *)(param_1 + 0x38) != 0) {
    lVar3 = 0;
    do {
      lVar1 = *(longlong *)(param_1 + 0x40);
      *(uint *)(lVar3 + lVar1) = uVar2;
      uVar2 = uVar2 + 1;
      lVar3 = lVar3 + 0x18;
    } while (uVar2 < *(uint *)(param_1 + 0x38));
  }
  *(undefined4 *)(param_1 + 0x48) = 0;
  return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
}



// ===== sub_27E50  TimerQueue_Update  size=406 =====

void TimerQueue_Update(longlong param_1,longlong param_2)

{
  uint uVar1;
  longlong lVar2;
  undefined8 uVar3;
  longlong lVar4;
  longlong *plVar5;
  ulonglong uVar6;
  longlong lVar7;
  
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  uVar6 = (ulonglong)(*(int *)(param_1 + 0x48) + 1) % (ulonglong)*(uint *)(param_1 + 0x38);
  *(int *)(param_1 + 0x48) = (int)uVar6;
  if (param_2 == 0) {
    TimerBucket_FireAll(*(longlong *)(param_1 + 0x40) + uVar6 * 0x18);
  }
  else {
    lVar2 = *(longlong *)(param_1 + 0x40);
    uVar3 = *(undefined8 *)(lVar2 + 0x10 + uVar6 * 0x18);
    lVar4 = *(longlong *)(lVar2 + 8 + uVar6 * 0x18);
    *(undefined8 *)(lVar2 + 0x10 + uVar6 * 0x18) = 0;
    *(undefined8 *)(param_2 + 0x10) = uVar3;
    uVar1 = *(uint *)(param_1 + 0x48);
    *(longlong *)(param_2 + 8) = lVar4;
    *(undefined8 *)(*(longlong *)(param_1 + 0x40) + 8 + (ulonglong)uVar1 * 0x18) = 0;
    for (; lVar4 != 0; lVar4 = *(longlong *)(lVar4 + 0x20)) {
      *(undefined4 *)(lVar4 + 0x30) = 0xffffffff;
    }
  }
  if (*(longlong *)(param_1 + 0x50) != *(longlong *)(param_1 + 0x58)) {
    do {
      plVar5 = (longlong *)**(undefined8 **)(param_1 + 0x50);
      if (*(int *)(DAT_7ff6ce7b7990 + 0x40) + *(int *)(param_1 + 0x38) <= (int)plVar5[6]) break;
      if (8 < (longlong)
              (*(longlong *)(param_1 + 0x58) - (longlong)*(undefined8 **)(param_1 + 0x50) &
              0xfffffffffffffff8U)) {
        TimerQueue_HeapSiftDown(*(undefined8 **)(param_1 + 0x50),*(longlong *)(param_1 + 0x58));
      }
      if (*(longlong *)(param_1 + 0x50) != *(longlong *)(param_1 + 0x58)) {
        *(longlong *)(param_1 + 0x58) = *(longlong *)(param_1 + 0x58) + -8;
      }
      if (*(char *)((longlong)plVar5 + 0x34) != '\0') {
        lVar7 = plVar5[3];
        *(undefined1 *)((longlong)plVar5 + 0x34) = 0;
        uVar6 = (ulonglong)((*(uint *)(param_1 + 0x38) - 1) + *(int *)(param_1 + 0x48)) %
                (ulonglong)*(uint *)(param_1 + 0x38);
        lVar2 = *(longlong *)(param_1 + 0x40);
        lVar4 = *(longlong *)(lVar2 + 0x10 + uVar6 * 0x18);
        if (lVar4 == 0) {
          *(longlong **)(lVar2 + 8 + uVar6 * 0x18) = plVar5;
        }
        else {
          *(longlong **)(lVar4 + 0x20) = plVar5;
          plVar5[5] = *(longlong *)(lVar2 + 0x10 + uVar6 * 0x18);
        }
        *(longlong **)(lVar2 + 0x10 + uVar6 * 0x18) = plVar5;
        *(int *)(plVar5 + 3) = (int)lVar7;
        *(undefined4 *)(plVar5 + 6) = *(undefined4 *)(lVar2 + uVar6 * 0x18);
        RefCnt_AddRef((longlong)plVar5,L"source\\Timer.cpp",0x120);
      }
      RefCnt_Release(plVar5,L"source\\Timer.cpp",0x72);
    } while (*(longlong *)(param_1 + 0x50) != *(longlong *)(param_1 + 0x58));
  }
                    /* WARNING: Could not recover jumptable at 0x7ff6ce727fdf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  return;
}



// ===== sub_27FF0  TimerQueue_Add  size=283 =====

undefined8 TimerQueue_Add(longlong param_1,int param_2,longlong param_3)

{
  undefined4 uVar1;
  longlong lVar2;
  longlong lVar3;
  ulonglong uVar4;
  uint uVar5;
  undefined8 extraout_RAX;
  
  if ((param_3 == 0) || (-1 < *(int *)(param_3 + 0x30))) {
    LogWrite(0,(ushort *)L"source\\Timer.cpp",0x9b,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Timer.cpp",0x9b,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Timer.cpp",0x9b,"");
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  uVar5 = param_2 / *(int *)(param_1 + 8);
  if (uVar5 < *(uint *)(param_1 + 0x38)) {
    uVar1 = *(undefined4 *)(DAT_7ff6ce7b7990 + 0x40);
    lVar2 = *(longlong *)(param_1 + 0x40);
    uVar4 = (ulonglong)(*(int *)(param_1 + 0x48) + uVar5) % (ulonglong)*(uint *)(param_1 + 0x38);
    lVar3 = *(longlong *)(lVar2 + 0x10 + uVar4 * 0x18);
    if (lVar3 == 0) {
      *(longlong *)(lVar2 + 8 + uVar4 * 0x18) = param_3;
    }
    else {
      *(longlong *)(lVar3 + 0x20) = param_3;
      *(undefined8 *)(param_3 + 0x28) = *(undefined8 *)(lVar2 + 0x10 + uVar4 * 0x18);
    }
    *(longlong *)(lVar2 + 0x10 + uVar4 * 0x18) = param_3;
    *(undefined4 *)(param_3 + 0x18) = uVar1;
    *(undefined4 *)(param_3 + 0x30) = *(undefined4 *)(lVar2 + uVar4 * 0x18);
    RefCnt_AddRef(param_3,L"source\\Timer.cpp",0x120);
  }
  else {
    TimerQueue_HeapPush(param_1,uVar5,param_3);
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}



// ===== sub_28110  TimerQueue_Remove  size=236 =====

ulonglong TimerQueue_Remove(longlong param_1,longlong *param_2)

{
  int iVar1;
  ulonglong extraout_RAX;
  ulonglong uVar2;
  undefined8 extraout_RAX_00;
  
  if (param_2 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"source\\Timer.cpp",0xb7,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Timer.cpp",0xb7,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Timer.cpp",0xb7,"");
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
  iVar1 = (int)param_2[6];
  if (iVar1 < 0) {
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
    LogWrite(1,(ushort *)L"source\\Timer.cpp",0xc4,
             (ushort *)L"TimerQueue::Remove() Error, timer index = %d",iVar1);
    uVar2 = extraout_RAX & 0xffffffffffffff00;
  }
  else {
    if (iVar1 < *(int *)(param_1 + 0x38)) {
      TimerBucket_Remove(*(longlong *)(param_1 + 0x40) + (longlong)iVar1 * 0x18,param_2);
    }
    else {
      *(undefined1 *)((longlong)param_2 + 0x34) = 0;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x10));
    uVar2 = CONCAT71((int7)((ulonglong)extraout_RAX_00 >> 8),1);
  }
  return uVar2;
}



// ===== sub_28200  TimerBucket_Remove  size=103 =====

void TimerBucket_Remove(longlong param_1,longlong *param_2)

{
  if (*(longlong **)(param_1 + 8) == param_2) {
    *(longlong *)(param_1 + 8) = param_2[4];
  }
  if (*(longlong **)(param_1 + 0x10) == param_2) {
    *(longlong *)(param_1 + 0x10) = param_2[5];
  }
  if (param_2[4] != 0) {
    *(longlong *)(param_2[4] + 0x28) = param_2[5];
  }
  if (param_2[5] != 0) {
    *(longlong *)(param_2[5] + 0x20) = param_2[4];
  }
  *(undefined4 *)(param_2 + 6) = 0xffffffff;
  param_2[5] = 0;
  param_2[4] = 0;
  RefCnt_Release(param_2,L"source\\Timer.cpp",0x130);
  return;
}



// ===== sub_28270  TimerBucket_FireAll  size=109 =====

void TimerBucket_FireAll(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  
  while (plVar1 = *(longlong **)(param_1 + 8), plVar1 != (longlong *)0x0) {
    lVar2 = plVar1[4];
    *(longlong *)(param_1 + 8) = lVar2;
    if (lVar2 == 0) {
      *(undefined8 *)(param_1 + 0x10) = 0;
    }
    plVar1[5] = 0;
    plVar1[4] = 0;
    *(undefined4 *)(plVar1 + 6) = 0xffffffff;
    (**(code **)(*plVar1 + 0x40))(plVar1);
    RefCnt_Release(plVar1,L"source\\Timer.cpp",0x138);
  }
  return;
}



// ===== sub_282E0  TimerQueue_HeapPush  size=276 =====

void TimerQueue_HeapPush(longlong param_1,int param_2,longlong param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  longlong local_res18 [2];
  
  lVar3 = DAT_7ff6ce7b7990;
  *(undefined4 *)(param_3 + 0x18) = *(undefined4 *)(DAT_7ff6ce7b7990 + 0x40);
  *(int *)(param_3 + 0x30) = param_2 + *(int *)(lVar3 + 0x40);
  *(undefined1 *)(param_3 + 0x34) = 1;
  local_res18[0] = param_3;
  RefCnt_AddRef(param_3,L"source\\Timer.cpp",0x146);
  plVar1 = *(longlong **)(param_1 + 0x58);
  if ((local_res18 < plVar1) && (plVar2 = *(longlong **)(param_1 + 0x50), plVar2 <= local_res18)) {
    if (plVar1 == *(longlong **)(param_1 + 0x60)) {
      Vector_GrowPointer((longlong *)(param_1 + 0x50));
    }
    if (*(undefined8 **)(param_1 + 0x58) != (undefined8 *)0x0) {
      **(undefined8 **)(param_1 + 0x58) =
           *(undefined8 *)
            (*(longlong *)(param_1 + 0x50) + ((longlong)local_res18 - (longlong)plVar2 >> 3) * 8);
    }
  }
  else {
    if (plVar1 == *(longlong **)(param_1 + 0x60)) {
      Vector_GrowPointer((longlong *)(param_1 + 0x50));
    }
    if (*(longlong **)(param_1 + 0x58) != (longlong *)0x0) {
      **(longlong **)(param_1 + 0x58) = param_3;
    }
  }
  *(longlong *)(param_1 + 0x58) = *(longlong *)(param_1 + 0x58) + 8;
  lVar3 = *(longlong *)(param_1 + 0x50);
  lVar4 = *(longlong *)(param_1 + 0x58);
  if ((lVar3 != lVar4) && (lVar7 = (lVar4 + -8) - lVar3 >> 3, 0 < lVar7)) {
    lVar4 = *(longlong *)(lVar4 + -8);
    do {
      lVar6 = (lVar7 + -1) / 2;
      lVar5 = *(longlong *)(lVar3 + lVar6 * 8);
      if (*(int *)(lVar5 + 0x30) <= *(int *)(lVar4 + 0x30)) break;
      *(longlong *)(lVar3 + lVar7 * 8) = lVar5;
      lVar7 = lVar6;
    } while (0 < lVar6);
    *(longlong *)(lVar3 + lVar7 * 8) = lVar4;
  }
  return;
}



// ===== sub_28400  TimerQueue_HeapClear  size=132 =====

void TimerQueue_HeapClear(longlong param_1)

{
  undefined8 *puVar1;
  longlong *plVar2;
  
  if (*(longlong *)(param_1 + 0x50) != *(longlong *)(param_1 + 0x58)) {
    do {
      puVar1 = *(undefined8 **)(param_1 + 0x50);
      plVar2 = (longlong *)*puVar1;
      if (8 < (longlong)(*(longlong *)(param_1 + 0x58) - (longlong)puVar1 & 0xfffffffffffffff8U)) {
        TimerQueue_HeapSiftDown(puVar1,*(longlong *)(param_1 + 0x58));
      }
      if (*(longlong *)(param_1 + 0x50) != *(longlong *)(param_1 + 0x58)) {
        *(longlong *)(param_1 + 0x58) = *(longlong *)(param_1 + 0x58) + -8;
      }
      RefCnt_Release(plVar2,L"source\\Timer.cpp",0x156);
    } while (*(longlong *)(param_1 + 0x50) != *(longlong *)(param_1 + 0x58));
  }
  return;
}



// ===== sub_28490  Vector_GrowPointer  size=137 =====

void Vector_GrowPointer(longlong *param_1)

{
  code *pcVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  uVar3 = param_1[1] - *param_1 >> 3;
  if (0x1ffffffffffffffe < uVar3) {
    std::_Xlength_error("vector<T> too long");
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  uVar3 = uVar3 + 1;
  uVar2 = param_1[2] - *param_1 >> 3;
  if (uVar2 < uVar3) {
    if (0x1fffffffffffffff - (uVar2 >> 1) < uVar2) {
      uVar2 = 0;
      if (uVar3 != 0) {
        uVar2 = uVar3;
      }
      StdVectorReserve(param_1,uVar2);
      return;
    }
    uVar2 = uVar2 + (uVar2 >> 1);
    if (uVar2 < uVar3) {
      uVar2 = uVar3;
    }
    StdVectorReserve(param_1,uVar2);
  }
  return;
}



// ===== sub_28520  TimerQueue_HeapSiftDown  size=169 =====

void TimerQueue_HeapSiftDown(undefined8 *param_1,longlong param_2)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  bool bVar6;
  
  lVar1 = *(longlong *)(param_2 + -8);
  *(undefined8 *)(param_2 + -8) = *param_1;
  lVar2 = 2;
  lVar3 = 0;
  lVar5 = (param_2 - (longlong)param_1) + -8 >> 3;
  bVar6 = lVar5 == 2;
  lVar4 = lVar3;
  if (2 < lVar5) {
    do {
      lVar3 = lVar2;
      if (*(int *)(param_1[lVar2 + -1] + 0x30) < *(int *)(param_1[lVar2] + 0x30)) {
        lVar3 = lVar2 + -1;
      }
      param_1[lVar4] = param_1[lVar3];
      lVar2 = lVar3 * 2 + 2;
      bVar6 = lVar2 == lVar5;
      lVar4 = lVar3;
    } while (lVar2 < lVar5);
  }
  if (bVar6) {
    param_1[lVar3] = param_1[lVar5 + -1];
    lVar3 = lVar5 + -1;
  }
  while (0 < lVar3) {
    lVar2 = (lVar3 + -1) / 2;
    if (*(int *)(param_1[lVar2] + 0x30) <= *(int *)(lVar1 + 0x30)) break;
    param_1[lVar3] = param_1[lVar2];
    lVar3 = lVar2;
  }
  param_1[lVar3] = lVar1;
  return;
}



// ===== sub_285E0  LogBuffer_Create  size=44 =====

undefined8 * LogBuffer_Create(undefined8 *param_1)

{
  *param_1 = &PTR_LogBuffer_Create_7ff6ce791c10;
  param_1[3] = &PTR_LogBuffer_AddRef_7ff6ce791c30;
  RefCntObject_Ctor(param_1);
  return param_1;
}



// ===== sub_28610  LogBuffer_SetHeader  size=87 =====

void LogBuffer_SetHeader(longlong param_1,undefined4 param_2,undefined8 param_3,undefined4 param_4)

{
  GetLocalTime((LPSYSTEMTIME)(param_1 + 0x68));
  *(undefined4 *)(param_1 + 0x78) = param_2;
  *(undefined4 *)(param_1 + 0x88) = param_4;
  *(undefined8 *)(param_1 + 0x80) = param_3;
  *(undefined2 *)(param_1 + 0x8e) = 0;
  return;
}



// ===== sub_28690  LogBuffer_AddRef  size=33 =====

undefined4 LogBuffer_AddRef(longlong param_1)

{
  int iVar1;
  
  iVar1 = RefCnt_AddRef(param_1 + -0x18,L"source\\LogBuffer.cpp",100);
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}


