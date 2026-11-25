// #### module: MemoryManager.h   (12 functions) ####

// ===== sub_2F880  FUN_7ff6ce72f880  size=62 =====

undefined1 FUN_7ff6ce72f880(void)

{
  LogWrite(0,(ushort *)
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
           ,0x70,(ushort *)L"== CRASH == [memory], do not use this function");
  Assert_FailW((ushort *)
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
               ,0x70,(ushort *)L"== CRASH == [memory], do not use this function");
  return 0;
}



// ===== sub_2F8C0  FUN_7ff6ce72f8c0  size=59 =====

void FUN_7ff6ce72f8c0(void)

{
  LogWrite(0,(ushort *)
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
           ,0x71,(ushort *)L"== CRASH == [memory], do not use this function");
  Assert_FailW((ushort *)
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
               ,0x71,(ushort *)L"== CRASH == [memory], do not use this function");
  return;
}



// ===== sub_2F900  FUN_7ff6ce72f900  size=62 =====

undefined8 FUN_7ff6ce72f900(void)

{
  LogWrite(0,(ushort *)
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
           ,0x75,(ushort *)L"== CRASH == [memory], do not use this function");
  Assert_FailW((ushort *)
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
               ,0x75,(ushort *)L"== CRASH == [memory], do not use this function");
  return 0;
}



// ===== sub_2F940  FUN_7ff6ce72f940  size=62 =====

undefined8 FUN_7ff6ce72f940(void)

{
  LogWrite(0,(ushort *)
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
           ,0x76,(ushort *)L"== CRASH == [memory], do not use this function");
  Assert_FailW((ushort *)
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
               ,0x76,(ushort *)L"== CRASH == [memory], do not use this function");
  return 0;
}



// ===== sub_2F980  FUN_7ff6ce72f980  size=62 =====

undefined8 FUN_7ff6ce72f980(void)

{
  LogWrite(0,(ushort *)
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
           ,0x77,(ushort *)L"== CRASH == [memory], do not use this function");
  Assert_FailW((ushort *)
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\MemoryManager.h"
               ,0x77,(ushort *)L"== CRASH == [memory], do not use this function");
  return 0;
}



// ===== sub_2F9C0  FUN_7ff6ce72f9c0  size=48 =====

undefined8 * FUN_7ff6ce72f9c0(undefined8 *param_1)

{
  *param_1 = &PTR_FUN_7ff6ce792dd0;
  HeapDestroy((HANDLE)param_1[1]);
  *param_1 = &PTR_LAB_7ff6ce7949e0;
  return param_1;
}



// ===== sub_2F9F0  FUN_7ff6ce72f9f0  size=51 =====

undefined4 FUN_7ff6ce72f9f0(longlong param_1,longlong param_2)

{
  BOOL in_EAX;
  undefined4 local_res10 [6];
  
  if (param_2 == 2) {
    local_res10[0] = 2;
    in_EAX = HeapSetInformation(*(HANDLE *)(param_1 + 8),HeapCompatibilityInformation,local_res10,4)
    ;
    if (in_EAX == 0) {
      return 0;
    }
  }
  return CONCAT31((int3)((uint)in_EAX >> 8),1);
}



// ===== sub_2FA30  FUN_7ff6ce72fa30  size=16 =====

void FUN_7ff6ce72fa30(longlong param_1,SIZE_T param_2)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72fa39. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  HeapAlloc(*(HANDLE *)(param_1 + 8),0,param_2);
  return;
}



// ===== sub_2FA40  FUN_7ff6ce72fa40  size=19 =====

void FUN_7ff6ce72fa40(longlong param_1,SIZE_T param_2)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72fa4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  HeapAlloc(*(HANDLE *)(param_1 + 8),8,param_2);
  return;
}



// ===== sub_2FA80  FUN_7ff6ce72fa80  size=39 =====

void FUN_7ff6ce72fa80(longlong param_1,longlong param_2,SIZE_T param_3)

{
  if (param_2 == 0) {
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72fa8e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    HeapAlloc(*(HANDLE *)(param_1 + 8),8,param_3);
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72faa0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  HeapReAlloc(*(HANDLE *)(param_1 + 8),8,param_2,param_3);
  return;
}



// ===== sub_2FAB0  FUN_7ff6ce72fab0  size=16 =====

void FUN_7ff6ce72fab0(longlong param_1,undefined8 param_2)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72fab9. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  HeapFree(*(undefined8 *)(param_1 + 8),0,param_2);
  return;
}



// ===== sub_2FAC0  FUN_7ff6ce72fac0  size=11 =====

void FUN_7ff6ce72fac0(longlong param_1)

{
                    /* WARNING: Could not recover jumptable at 0x7ff6ce72fac4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x20));
  return;
}


