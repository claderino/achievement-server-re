// #### module: DataReaderLib_StlMemory.h   (21 functions) ####

// ===== sub_013D0  RefCntObject_Ctor  size=133 =====

void RefCntObject_Ctor(undefined8 *param_1)

{
  undefined8 *puVar1;
  
  *param_1 = RefCntObject::vftable;
  *(uint *)(param_1 + 1) = *(uint *)(param_1 + 1) | 0xf0;
  if (*(int *)((longlong)param_1 + 0xc) != 0) {
    puVar1 = param_1;
    LogWrite(0,(ushort *)
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
             ,0x7f,(ushort *)
                   L"== CRASH == [ref obj], destructring with not zero reference count, this:0x%p, ref:%d, tag:0x%08x"
             ,param_1,*(int *)((longlong)param_1 + 0xc),*(undefined4 *)(param_1 + 1));
    Assert_FailW((ushort *)
                 L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                 ,0x7f,(ushort *)
                       L"== CRASH == [ref obj], destructring with not zero reference count, this:0x%p, ref:%d, tag:0x%08x"
                 ,param_1,CONCAT44((int)((ulonglong)puVar1 >> 0x20),
                                   *(undefined4 *)((longlong)param_1 + 0xc)),
                 *(undefined4 *)(param_1 + 1));
  }
  param_1[2] = 0;
  return;
}



// ===== sub_01460  RefCntObject_DeleteOperator  size=93 =====

void RefCntObject_DeleteOperator(undefined8 param_1)

{
  undefined4 in_EDX;
  undefined8 uVar1;
  
  uVar1 = param_1;
  LogWrite(0,(ushort *)
             L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
           ,0x89,(ushort *)
                 L"== CRASH == [ref obj], DO NOT USE DELETE on RefCntObject, file:%s, line:%d",
           param_1);
  Assert_FailW((ushort *)
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
               ,0x89,(ushort *)
                     L"== CRASH == [ref obj], DO NOT USE DELETE on RefCntObject, file:%s, line:%d",
               param_1,CONCAT44((int)((ulonglong)uVar1 >> 0x20),in_EDX));
  return;
}



// ===== sub_014C0  RefCnt_Release  size=240 =====

int RefCnt_Release(longlong *param_1,undefined8 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  undefined8 in_stack_ffffffffffffffd8;
  undefined8 uVar4;
  
  if (*(int *)((longlong)param_1 + 0xc) < 1) {
    plVar3 = param_1;
    uVar4 = param_2;
    LogWrite(0,(ushort *)
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
             ,0xa7,(ushort *)
                   L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
             ,param_1,*(int *)((longlong)param_1 + 0xc),
             CONCAT44((int)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20),(int)param_1[1]),param_2,
             param_3);
    Assert_FailW((ushort *)
                 L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                 ,0xa7,(ushort *)
                       L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                 ,param_1,CONCAT44((int)((ulonglong)plVar3 >> 0x20),
                                   *(undefined4 *)((longlong)param_1 + 0xc)),(int)param_1[1],param_2
                 ,CONCAT44((int)((ulonglong)uVar4 >> 0x20),param_3));
    return 0;
  }
  LOCK();
  piVar1 = (int *)((longlong)param_1 + 0xc);
  iVar2 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  iVar2 = iVar2 + -1;
  if ((uint *)param_1[2] != (uint *)0x0) {
    RefCntHistory_Add((uint *)param_1[2],(short)iVar2,param_2,param_3,2);
  }
  if (iVar2 == 0) {
    (**(code **)(*param_1 + 8))(param_1,param_2,param_3);
  }
  return iVar2;
}



// ===== sub_015B0  RefCntObject_ReleaseVtblThunk  size=16 =====

void RefCntObject_ReleaseVtblThunk(longlong *param_1,undefined8 param_2,undefined4 param_3)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce7015bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 0x10))(param_1,param_1,param_2,param_3);
  return;
}



// ===== sub_015C0  RefCntObject_DelayedReleaseThunk  size=29 =====

void RefCntObject_DelayedReleaseThunk(longlong param_1)

{
  if (*(int **)(param_1 + 0x10) != (int *)0x0) {
    RefCntHistory_Dump(*(int **)(param_1 + 0x10),param_1);
  }
  return;
}



// ===== sub_015E0  RefCntObject_DtorWithFree  size=69 =====

void RefCntObject_DtorWithFree
               (undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4)

{
  (**(code **)*param_1)(param_1,0);
                    /* WARNING: Could not recover jumptable at 0x7ff6ce701621. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))(DAT_7ff6ce7b7428,param_2,param_3,param_4);
  return;
}



// ===== sub_01630  Timer_CtorInline  size=32 =====

void Timer_CtorInline(undefined8 *param_1)

{
  *(undefined4 *)(param_1 + 6) = 0xffffffff;
  *param_1 = Timer::vftable;
  param_1[5] = 0;
  param_1[4] = 0;
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_01650  Timer_GetTypeId  size=6 =====

undefined8 Timer_GetTypeId(void)

{
  return 5;
}



// ===== sub_01660  Timer_Ctor  size=50 =====

undefined8 * Timer_Ctor(undefined8 *param_1)

{
  *(undefined4 *)(param_1 + 6) = 0xffffffff;
  *param_1 = Timer::vftable;
  param_1[5] = 0;
  param_1[4] = 0;
  RefCntObject_Ctor(param_1);
  return param_1;
}



// ===== sub_016B0  AchievementCounterSet_Dtor  size=71 =====

undefined8 * AchievementCounterSet_Dtor(undefined8 *param_1)

{
  int iVar1;
  
  *param_1 = CounterSet::vftable;
  if (param_1[1] != 0) {
    iVar1 = (*DAT_7ff6ce7cf920)(DAT_7ff6ce7cf8f0);
    if (iVar1 == 0) {
      param_1[1] = 0;
      return param_1;
    }
  }
  return param_1;
}



// ===== sub_01700  Daemon_GetLogTag  size=8 =====

wchar_t * Daemon_GetLogTag(void)

{
  return L"achievement-daemon";
}



// ===== sub_01710  Daemon_GetName  size=8 =====

wchar_t * Daemon_GetName(void)

{
  return L"AchievementDaemon";
}



// ===== sub_01720  Daemon_GetServiceName  size=8 =====

wchar_t * Daemon_GetServiceName(void)

{
  return L"BnS AchievementDaemon";
}



// ===== sub_01730  Daemon_GetDescription  size=8 =====

wchar_t * Daemon_GetDescription(void)

{
  return L"Blade&Soul OuterWorld AchievementDaemon";
}



// ===== sub_01740  Daemon_GetTimerInterval  size=6 =====

undefined8 Daemon_GetTimerInterval(void)

{
  return 1000;
}



// ===== sub_01750  Daemon_GetTimerMaxTime  size=6 =====

undefined8 Daemon_GetTimerMaxTime(void)

{
  return 0x14;
}



// ===== sub_01760  Daemon_GetMaxThreadCount  size=6 =====

undefined8 Daemon_GetMaxThreadCount(void)

{
  return 0x81;
}



// ===== sub_01770  FlushTimer_Callback  size=74 =====

undefined8 FlushTimer_Callback(longlong param_1)

{
  undefined8 uVar1;
  
  GameChannelMgr_CheckPingTimeout
            (*(LPCRITICAL_SECTION *)(DAT_7ff6ce7b77a8 + 0x758),
             (longlong)*(int *)(*(longlong *)(DAT_7ff6ce7b77a8 + 0x728) + 0x44));
  uVar1 = TimerQueue_Add(*(longlong *)(DAT_7ff6ce7b7990 + 0x718),3000,param_1);
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}



// ===== sub_017C0  UpdatePerfCounter_GetCounterId  size=6 =====

undefined8 UpdatePerfCounter_GetCounterId(void)

{
  return 0x82;
}



// ===== sub_017D0  UpdatePerfCounter_OnTimer  size=56 =====

undefined8 UpdatePerfCounter_OnTimer(longlong param_1)

{
  undefined8 uVar1;
  
  PerfCounters_SetValues(DAT_7ff6ce7b77a8);
  uVar1 = TimerQueue_Add(*(longlong *)(DAT_7ff6ce7b77a8 + 0x718),1000,param_1);
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}



// ===== sub_066C0  RefCnt_AddRef  size=222 =====

int RefCnt_AddRef(longlong param_1,undefined8 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  undefined8 in_stack_ffffffffffffffd8;
  undefined8 uVar4;
  
  if (*(int *)(param_1 + 0xc) < 1) {
    lVar3 = param_1;
    uVar4 = param_2;
    LogWrite(0,(ushort *)
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\RefCntObject.h"
             ,0x92,(ushort *)
                   L"== CRASH == [ref obj], cannot add reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
             ,param_1,*(int *)(param_1 + 0xc),
             CONCAT44((int)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20),
                      *(undefined4 *)(param_1 + 8)),param_2,param_3);
    Assert_FailW((ushort *)
                 L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\RefCntObject.h"
                 ,0x92,(ushort *)
                       L"== CRASH == [ref obj], cannot add reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                 ,param_1,CONCAT44((int)((ulonglong)lVar3 >> 0x20),*(undefined4 *)(param_1 + 0xc)),
                 *(undefined4 *)(param_1 + 8),param_2,
                 CONCAT44((int)((ulonglong)uVar4 >> 0x20),param_3));
    return 0;
  }
  LOCK();
  piVar1 = (int *)(param_1 + 0xc);
  iVar2 = *piVar1;
  *piVar1 = *piVar1 + 1;
  UNLOCK();
  if (*(uint **)(param_1 + 0x10) != (uint *)0x0) {
    RefCntHistory_Add(*(uint **)(param_1 + 0x10),(short)iVar2 + 1,param_2,param_3,1);
  }
  return iVar2 + 1;
}


