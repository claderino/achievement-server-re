// #### module: AchievementEvent.cpp   (10 functions) ####

// ===== sub_065F0  AchievementEvent_EscapeString  size=205 =====

undefined8
AchievementEvent_EscapeString(ushort *param_1,int param_2,longlong *param_3,undefined4 *param_4)

{
  ushort *puVar1;
  ushort uVar2;
  longlong lVar3;
  longlong *plVar4;
  ushort *puVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  
  plVar4 = DAT_7ff6ce7b7428;
  uVar7 = (ulonglong)param_2;
  lVar3 = *DAT_7ff6ce7b7428;
  *param_4 = 0;
  puVar5 = (ushort *)
           (**(code **)(lVar3 + 0x20))
                     (plVar4,(longlong)(param_2 * 2 + 1) * 2,L"AchievementEvent.cpp",0x26);
  *param_3 = (longlong)puVar5;
  uVar6 = 0;
  if (puVar5 != (ushort *)0x0) {
    puVar1 = param_1 + uVar7;
    for (; param_1 != puVar1; param_1 = param_1 + 1) {
      uVar2 = *param_1;
      uVar7 = (ulonglong)uVar2;
      if (uVar2 == 0x2c) {
        *puVar5 = 0x23;
LAB_7ff6ce706685:
        puVar5 = puVar5 + 1;
      }
      else {
        if (uVar2 != 0x23) {
          *puVar5 = uVar2;
          goto LAB_7ff6ce706685;
        }
        puVar5[0] = 0x23;
        puVar5[1] = 0x23;
        puVar5 = puVar5 + 2;
      }
    }
    *puVar5 = 0;
    uVar6 = CONCAT71((int7)(uVar7 >> 8),1);
    *param_4 = (int)((longlong)puVar5 - *param_3 >> 1);
  }
  return uVar6;
}



// ===== sub_15500  AchievementPcLoginEvent_Destroy  size=127 =====

void AchievementPcLoginEvent_Destroy(undefined8 *param_1)

{
  *param_1 = AchievementPcLoginEvent::vftable;
  if (param_1[0x11] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x11],L"AchievementEvent.cpp",0x49,0xfffffffffffffffe);
  }
  param_1[0x11] = 0;
  *(undefined2 *)(param_1 + 0x12) = 0;
  *param_1 = AchievementEvent::vftable;
  LOCK();
  DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + -1;
  UNLOCK();
  *param_1 = DynamicRefCntObj::vftable;
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_15580  AchievementPcLogoutEvent_Delete  size=23 =====

undefined8 * AchievementPcLogoutEvent_Delete(undefined8 *param_1)

{
  AchievementPcLogoutEvent_Destroy(param_1);
  return param_1;
}



// ===== sub_155A0  AchievementPcLogoutEvent_Destroy  size=118 =====

void AchievementPcLogoutEvent_Destroy(undefined8 *param_1)

{
  *param_1 = AchievementPcLogoutEvent::vftable;
  if (param_1[0xe] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0xe],L"AchievementEvent.cpp",0x49,0xfffffffffffffffe);
  }
  param_1[0xe] = 0;
  *(undefined2 *)(param_1 + 0xf) = 0;
  *param_1 = AchievementEvent::vftable;
  LOCK();
  DAT_7ff6ce7b77c0 = DAT_7ff6ce7b77c0 + -1;
  UNLOCK();
  *param_1 = DynamicRefCntObj::vftable;
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_15620  Pc_GetDbId  size=5 =====

undefined8 Pc_GetDbId(longlong param_1)

{
  return *(undefined8 *)(param_1 + 0x40);
}



// ===== sub_15630  RepeatPacketComposer_Compose  size=44 =====

void RepeatPacketComposer_Compose
               (longlong param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  Packet_ComposeAtV(param_1 + 8,(longlong *)(param_1 + 0x48),param_2,(longlong)&local_res18);
  return;
}



// ===== sub_15660  Pc_Construct  size=202 =====

undefined8 * Pc_Construct(undefined8 *param_1,undefined8 param_2)

{
  *(undefined4 *)((longlong)param_1 + 0xc) = 1;
  *(undefined4 *)(param_1 + 1) = 10;
  param_1[10] = param_2;
  param_1[2] = 0;
  *(undefined4 *)(param_1 + 3) = 0;
  *(undefined1 *)((longlong)param_1 + 0x34) = 0;
  param_1[5] = 0;
  param_1[4] = 0;
  *param_1 = Pc::vftable;
  *(undefined4 *)(param_1 + 6) = 0xffffffff;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  *(undefined2 *)((longlong)param_1 + 0xd2) = 0;
  *(undefined4 *)(param_1 + 0x19) = 0;
  *(undefined2 *)((longlong)param_1 + 0xcc) = 0xffff;
  *(undefined2 *)((longlong)param_1 + 0xce) = 0;
  *(undefined1 *)(param_1 + 0x1a) = 0;
  param_1[0xb] = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined2 *)((longlong)param_1 + 0x114) = 0;
  *(undefined1 *)((longlong)param_1 + 0x116) = 0;
  LOCK();
  DAT_7ff6ce7b7980 = DAT_7ff6ce7b7980 + 1;
  UNLOCK();
  LOCK();
  DAT_7ff6ce7b79c0 = DAT_7ff6ce7b79c0 + 1;
  UNLOCK();
  return param_1;
}



// ===== sub_15730  Pc_Delete  size=23 =====

undefined8 * Pc_Delete(undefined8 *param_1)

{
  Pc_Destroy(param_1);
  return param_1;
}



// ===== sub_15750  Pc_Destroy  size=253 =====

void Pc_Destroy(undefined8 *param_1)

{
  *param_1 = Pc::vftable;
  LOCK();
  DAT_7ff6ce7b7980 = DAT_7ff6ce7b7980 + -1;
  UNLOCK();
  if (param_1[0x15] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x15],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40,0xfffffffffffffffe);
  }
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  if (param_1[0x11] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0x11],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
  }
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  if (param_1[0xd] != 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1[0xd],
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
  }
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  *param_1 = Timer::vftable;
  param_1[5] = 0;
  param_1[4] = 0;
  *(undefined4 *)(param_1 + 6) = 0xffffffff;
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_15850  Pc_LoadFromDb  size=352 =====

ulonglong Pc_LoadFromDb(longlong param_1,ulonglong param_2,wchar_t *param_3,wchar_t *param_4,
                       wchar_t *param_5,undefined1 param_6,undefined1 param_7,byte param_8,
                       ushort param_9)

{
  ulonglong uVar1;
  longlong *plVar2;
  int iVar3;
  
  *(wchar_t **)(param_1 + 0x40) = param_3;
  *(ulonglong *)(param_1 + 0x38) = param_2;
  *(wchar_t **)(param_1 + 0x48) = param_4;
  *(ushort *)(param_1 + 0xcc) = param_9;
  iVar3 = 0;
  *(undefined4 *)(param_1 + 200) = 0;
  Pc_CopyName((wchar_t *)(param_1 + 0xd2),0xffffffffffffffff,L"%s",param_5);
  *(undefined1 *)(param_1 + 0x115) = param_7;
  *(undefined1 *)(param_1 + 0x114) = param_6;
  *(byte *)(param_1 + 0x116) = param_8;
  uVar1 = AchievementDB_LoadRegisters
                    (param_2,param_3,param_4,param_5,param_8,param_9,(ulonglong *)(param_1 + 0x68));
  if (((char)uVar1 == '\0') ||
     (uVar1 = AchievementDB_LoadCompleted
                        (param_3,(ulonglong)param_8,(wchar_t *)(param_1 + 0x88),
                         (ulonglong *)(param_1 + 0xa8)), (char)uVar1 == '\0')) {
    uVar1 = uVar1 & 0xffffffffffffff00;
  }
  else {
    *(undefined4 *)(param_1 + 200) = 0;
    plVar2 = *(longlong **)(param_1 + 0x90);
    if (*(longlong **)(param_1 + 0x88) != plVar2) {
      for (plVar2 = *(longlong **)(param_1 + 0x88); plVar2 != *(longlong **)(param_1 + 0x90);
          plVar2 = plVar2 + 3) {
        iVar3 = iVar3 + *(short *)(*plVar2 + 0xae);
        *(int *)(param_1 + 200) = iVar3;
      }
    }
    uVar1 = CONCAT71((int7)((ulonglong)plVar2 >> 8),1);
  }
  return uVar1;
}


