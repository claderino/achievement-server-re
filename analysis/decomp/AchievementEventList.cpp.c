// #### module: AchievementEventList.cpp   (11 functions) ####

// ===== sub_067A0  AchievementEventList_PushBack  size=253 =====

void AchievementEventList_PushBack(longlong *param_1,longlong param_2)

{
  longlong *plVar1;
  
  if (param_2 == 0) {
    LogWrite(0,(ushort *)L"AchievementEventList.cpp",0x1b,
             (ushort *)
             L"== CRASH == [achievement-event-list], cannot pushback item node; item is NULL");
    Assert_FailW((ushort *)L"AchievementEventList.cpp",0x1b,
                 (ushort *)
                 L"== CRASH == [achievement-event-list], cannot pushback item node; item is NULL");
    return;
  }
  plVar1 = (longlong *)(param_2 + 0x48 + (longlong)*(int *)((longlong)param_1 + 0x14) * 0x10);
  if ((*(longlong *)(param_2 + 0x48 + (longlong)*(int *)((longlong)param_1 + 0x14) * 0x10) != 0) ||
     (plVar1[1] != 0)) {
    LogWrite(0,(ushort *)L"AchievementEventList.cpp",0x22,
             (ushort *)
             L"== CRASH == [achievement-event-list], cannot pushback item node; invalid item node");
    Assert_FailW((ushort *)L"AchievementEventList.cpp",0x22,
                 (ushort *)
                 L"== CRASH == [achievement-event-list], cannot pushback item node; invalid item node"
                );
    return;
  }
  RefCnt_AddRef(param_2,L"AchievementEventList.cpp",0x26);
  if (*param_1 == 0) {
    *(int *)(param_1 + 2) = (int)param_1[2] + 1;
    *param_1 = (longlong)plVar1;
    param_1[1] = (longlong)plVar1;
    return;
  }
  *plVar1 = param_1[1];
  *(longlong **)(param_1[1] + 8) = plVar1;
  plVar1[1] = 0;
  *(int *)(param_1 + 2) = (int)param_1[2] + 1;
  param_1[1] = (longlong)plVar1;
  return;
}



// ===== sub_068A0  AchievementEventList_Clear  size=368 =====

void AchievementEventList_Clear(longlong *param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  int iVar7;
  DWORD DVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  longlong *plVar11;
  wchar_t *in_stack_ffffffffffffffc8;
  undefined4 uVar12;
  
  lVar6 = *param_1;
  while (lVar6 != 0) {
    lVar5 = *(longlong *)(lVar6 + 8);
    plVar10 = (longlong *)(lVar6 - (int)param_1[3]);
    lVar6 = lVar5;
    if (*(int *)((longlong)plVar10 + 0xc) < 1) {
      uVar12 = 0x7ff6;
      plVar11 = plVar10;
      LogWrite(0,(ushort *)
                 L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
               ,0xa7,(ushort *)
                     L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
               ,plVar10,*(int *)((longlong)plVar10 + 0xc),
               CONCAT44((int)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20),(int)plVar10[1]),
               L"AchievementEventList.cpp",0xac);
      in_stack_ffffffffffffffc8 = L"AchievementEventList.cpp";
      Assert_FailW((ushort *)
                   L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                   ,0xa7,(ushort *)
                         L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                   ,plVar10,CONCAT44((int)((ulonglong)plVar11 >> 0x20),
                                     *(undefined4 *)((longlong)plVar10 + 0xc)),(int)plVar10[1],
                   L"AchievementEventList.cpp",CONCAT44(uVar12,0xac));
    }
    else {
      LOCK();
      piVar1 = (int *)((longlong)plVar10 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      piVar1 = (int *)plVar10[2];
      if (((piVar1 != (int *)0x0) && (*piVar1 == 0)) && (*(longlong *)(piVar1 + 4) != 0)) {
        LOCK();
        piVar2 = piVar1 + 1;
        iVar4 = *piVar2;
        *piVar2 = *piVar2 + 1;
        UNLOCK();
        iVar7 = iVar4 + 1;
        if ((0 < iVar7) && (iVar7 <= piVar1[2])) {
          puVar9 = (undefined8 *)((longlong)iVar4 * 0x20 + *(longlong *)(piVar1 + 4));
          *puVar9 = DAT_7ff6ce7b79c8;
          DVar8 = GetCurrentThreadId();
          puVar9[1] = L"AchievementEventList.cpp";
          *(undefined4 *)(puVar9 + 2) = 0xac;
          *(short *)(puVar9 + 3) = (short)(iVar3 + -1);
          *(undefined1 *)((longlong)puVar9 + 0x1a) = 2;
          *(DWORD *)((longlong)puVar9 + 0x14) = DVar8;
        }
      }
      if (iVar3 + -1 == 0) {
        (**(code **)(*plVar10 + 8))(plVar10,L"AchievementEventList.cpp",0xac);
      }
    }
  }
  *(undefined4 *)(param_1 + 2) = 0;
  *param_1 = 0;
  param_1[1] = 0;
  return;
}



// ===== sub_06A10  Thread_Construct  size=11 =====

void Thread_Construct(undefined8 *param_1)

{
  *param_1 = Thread::vftable;
  return;
}



// ===== sub_06A30  Thread_Stop  size=5 =====

void Thread_Stop(longlong param_1)

{
  *(undefined1 *)(param_1 + 0x28) = 0;
  return;
}



// ===== sub_06A40  Thread_Delete  size=14 =====

undefined8 * Thread_Delete(undefined8 *param_1)

{
  *param_1 = Thread::vftable;
  return param_1;
}



// ===== sub_06A50  Thread_CloseHandle  size=36 =====

void Thread_CloseHandle(undefined8 *param_1)

{
  if ((HANDLE)*param_1 != (HANDLE)0x0) {
    CloseHandle((HANDLE)*param_1);
    *param_1 = 0;
  }
  return;
}



// ===== sub_06A90  Thread_GetName  size=8 =====

wchar_t * Thread_GetName(void)

{
  return L"achievement-event";
}



// ===== sub_06AA0  AchievementEventThread_Construct  size=706 =====

undefined8 *
AchievementEventThread_Construct
          (undefined8 *param_1,undefined8 param_2,undefined2 param_3,ulonglong param_4)

{
  HANDLE pvVar1;
  undefined8 uVar2;
  
  uVar2 = 0xfffffffffffffffe;
  param_1[1] = 0;
  *(undefined1 *)(param_1 + 5) = 0;
  param_1[3] = 300;
  param_1[2] = 0;
  param_1[4] = 0;
  *param_1 = AchievementEventThread::vftable;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
  param_1[0xd] = 0;
  *(undefined4 *)(param_1 + 0xe) = 0x48;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0x11] = 0;
  *(undefined4 *)(param_1 + 0x12) = 0x48;
  param_1[0xf] = 0;
  param_1[0x10] = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  param_1[0x15] = param_2;
  *(undefined2 *)(param_1 + 0x16) = param_3;
  param_1[0x19] = 0;
  uVar2 = (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                    (DAT_7ff6ce7b7428,0x30,
                     L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                     ,0x3c,uVar2);
  param_1[0x18] = uVar2;
  *(undefined8 *)uVar2 = uVar2;
  *(undefined8 *)(param_1[0x18] + 8) = param_1[0x18];
  *(undefined8 *)(param_1[0x18] + 0x10) = param_1[0x18];
  *(undefined1 *)(param_1[0x18] + 0x28) = 1;
  *(undefined1 *)(param_1[0x18] + 0x29) = 1;
  param_1[0x1b] = 0;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  param_1[0x1f] = 0;
  param_1[0x20] = 0;
  param_1[0x21] = 0;
  param_1[0x25] = &PTR_TimerQueue_DestroyThunk_7ff6ce791b50;
  InitializeCriticalSectionAndSpinCount((LPCRITICAL_SECTION)(param_1 + 0x27),4000);
  param_1[0x2f] = 0;
  param_1[0x30] = 0;
  param_1[0x31] = 0;
  *(undefined1 *)(param_1 + 0x33) = 0;
  *(undefined4 *)(param_1 + 0x26) = 0;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  param_1[0x2d] = 0;
  *(undefined4 *)(param_1 + 0x2e) = 0;
  param_1[0x25] = PcUpdateQueue::vftable;
  param_1[0x34] = 0;
  param_1[0x35] = 0;
  param_1[0x36] = 0;
  param_1[0x38] = 0;
  param_1[0x39] = 0;
  param_1[0x3a] = 0;
  param_1[0x3c] = 0;
  param_1[0x3d] = 0;
  param_1[0x3e] = 0;
  param_1[0x40] = 0;
  param_1[0x41] = 0;
  param_1[0x42] = 0;
  param_1[0x44] = 0;
  param_1[0x45] = 0;
  param_1[0x46] = 0;
  PointerVector_Resize(param_1 + 0x1b,param_4 + 1);
  Vector_Grow8(param_1 + 0x1f,param_4);
  *(undefined4 *)(param_1 + 0x23) = 0;
  param_1[0x24] = 0;
  Vector_Grow8(param_1 + 0x34,0x44d);
  Vector_Grow8(param_1 + 0x38,0x44d);
  Vector_Grow8(param_1 + 0x3c,0x2af9);
  Vector_Grow8(param_1 + 0x40,0x2af9);
  pvVar1 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
  param_1[0x13] = pvVar1;
  TimerQueue_Init((longlong)(param_1 + 0x25),100,6000);
  return param_1;
}



// ===== sub_06D70  AchievementEventThread_Delete  size=23 =====

undefined8 * AchievementEventThread_Delete(undefined8 *param_1)

{
  AchievementEventThread_Destroy(param_1);
  return param_1;
}



// ===== sub_06D90  Thread_Destroy  size=79 =====

void Thread_Destroy(longlong param_1)

{
  undefined8 local_res10 [3];
  
  RedBlackTree_EraseRange
            (param_1,local_res10,(longlong *)**(longlong **)(param_1 + 8),
             *(longlong **)(param_1 + 8));
                    /* WARNING: Could not recover jumptable at 0x7ff6ce706ddb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 8),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
  return;
}



// ===== sub_06DF0  AchievementEventThread_Destroy  size=581 =====

void AchievementEventThread_Destroy(undefined8 *param_1)

{
  undefined8 local_res18 [2];
  
  *param_1 = AchievementEventThread::vftable;
  if (param_1[0x44] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x44],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40,0xfffffffffffffffe);
  }
  param_1[0x44] = 0;
  param_1[0x45] = 0;
  param_1[0x46] = 0;
  if (param_1[0x40] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x40],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
  }
  param_1[0x40] = 0;
  param_1[0x41] = 0;
  param_1[0x42] = 0;
  if (param_1[0x3c] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x3c],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
  }
  param_1[0x3c] = 0;
  param_1[0x3d] = 0;
  param_1[0x3e] = 0;
  if (param_1[0x38] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x38],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
  }
  param_1[0x38] = 0;
  param_1[0x39] = 0;
  param_1[0x3a] = 0;
  if (param_1[0x34] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x34],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
  }
  param_1[0x34] = 0;
  param_1[0x35] = 0;
  param_1[0x36] = 0;
  TimerQueue_Destroy(param_1 + 0x25);
  if (param_1[0x1f] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x1f],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
  }
  param_1[0x1f] = 0;
  param_1[0x20] = 0;
  param_1[0x21] = 0;
  if (param_1[0x1b] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x1b],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
  }
  param_1[0x1b] = 0;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  RedBlackTree_EraseRange
            ((longlong)(param_1 + 0x17),local_res18,*(longlong **)param_1[0x18],
             (longlong *)param_1[0x18]);
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,param_1[0x18],
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
  if ((HANDLE)param_1[0x13] != (HANDLE)0x0) {
    CloseHandle((HANDLE)param_1[0x13]);
    param_1[0x13] = 0;
  }
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
  *param_1 = Thread::vftable;
  return;
}


