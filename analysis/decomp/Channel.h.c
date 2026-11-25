// #### module: Channel.h   (2 functions) ####

// ===== sub_25D60  FUN_7ff6ce725d60  size=87 =====

undefined8 FUN_7ff6ce725d60(longlong *param_1,char *param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  longlong *plVar2;
  undefined4 extraout_var;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  plVar2 = (longlong *)(**(code **)(*param_1 + 0x30))();
  if (plVar2 == (longlong *)0x0) {
    return 0;
  }
  Session_SendPacket((longlong)plVar2,param_2,(longlong)&local_res18);
  iVar1 = RefCnt_Release(plVar2,
                         L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\Channel.h"
                         ,0x34);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar1) >> 8),1);
}



// ===== sub_25DC0  FUN_7ff6ce725dc0  size=136 =====

void FUN_7ff6ce725dc0(longlong *param_1)

{
  longlong *plVar1;
  ulonglong uVar2;
  
  plVar1 = (longlong *)(**(code **)(*param_1 + 0x30))();
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*param_1 + 0x28))(param_1,0,0);
    EnterCriticalSection((LPCRITICAL_SECTION)(plVar1 + 3));
    uVar2 = Session_Close((longlong)plVar1,'\0');
    LeaveCriticalSection((LPCRITICAL_SECTION)(plVar1 + 3));
    if ((char)uVar2 != '\0') {
      Port_RemoveBySession((undefined4 *)plVar1[0x17],plVar1);
    }
    RefCnt_Release(plVar1,
                   L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\Channel.h"
                   ,0x34);
  }
  return;
}


