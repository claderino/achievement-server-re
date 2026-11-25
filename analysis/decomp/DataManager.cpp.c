// #### module: DataManager.cpp   (32 functions) ####

// ===== sub_0E770  DataManager_InitInstance  size=656 =====

longlong DataManager_InitInstance(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  wchar_t *_Str2;
  longlong lVar3;
  undefined8 uVar4;
  longlong *local_res18;
  longlong local_res20;
  longlong local_28 [3];
  longlong local_10;
  
  local_28[1] = 0xfffffffffffffffe;
  lVar3 = DAT_7ff6ce7b77c8;
  if (DAT_7ff6ce7b77c8 == 0) {
    PTR_DataReader_GetInterfaceVersion_7ff6ce7b6d98 = DataReader_GetInterfaceVersion;
    PTR_DataReader_Setup_7ff6ce7b6da0 = DataReader_Setup;
    PTR_DataReader_Cleanup_7ff6ce7b6da8 = DataReader_Cleanup;
    PTR_DataReader_Create_7ff6ce7b6db0 = DataReader_Create;
    PTR_DataReader_Destroy_7ff6ce7b6db8 = DataReader_Destroy;
    _Str2 = (wchar_t *)DataReader_GetInterfaceVersion();
    iVar2 = _wcsicmp(L"32",_Str2);
    if (iVar2 == 0) {
      cVar1 = (*(code *)PTR_DataReader_Setup_7ff6ce7b6da0)(param_1,&PTR_vftable_7ff6ce7b00d0,0,0);
      if (cVar1 == '\0') {
        LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x90,
                 (ushort *)L"[datamanager], InitInstance, datareader setup failed");
      }
      else {
        lVar3 = 0;
        local_res18 = (longlong *)0x0;
        local_res18 = (longlong *)(*(code *)PTR_DataReader_Create_7ff6ce7b6db0)();
        if (local_res18 != (longlong *)0x0) {
          local_28[0] = 0;
          local_res20 = 0;
          local_28[0] = (**(code **)(*local_res18 + 0x10))();
          if ((local_28[0] == 0) || (local_res20 = (**(code **)*local_res18)(), local_res20 == 0)) {
            LogWrite(0,(ushort *)L"data\\DataManager.cpp",0xa5,
                     (ushort *)L"[datamanager], InitInstance, aliasmap & elreader creation failed");
            (**(code **)(*local_res18 + 0x18))(local_res18,local_28);
            (**(code **)(*local_res18 + 8))(local_res18,&local_res20);
            (*(code *)PTR_DataReader_Destroy_7ff6ce7b6db8)(&local_res18);
            (*(code *)PTR_DataReader_Cleanup_7ff6ce7b6da8)();
            PTR_DataReader_GetInterfaceVersion_7ff6ce7b6d98 = (undefined *)0x0;
            PTR_DataReader_Setup_7ff6ce7b6da0 = (undefined *)0x0;
            PTR_DataReader_Cleanup_7ff6ce7b6da8 = (undefined *)0x0;
            PTR_DataReader_Create_7ff6ce7b6db0 = (undefined *)0x0;
            PTR_DataReader_Destroy_7ff6ce7b6db8 = (undefined *)0x0;
          }
          local_28[2] = (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                                  (DAT_7ff6ce7b7428,0x1f68,L"data\\DataManager.cpp",0xad);
          if (local_28[2] != 0) {
            local_10 = local_28[2];
            lVar3 = DataManager_Ctor(local_28[2],local_res18,local_28[0],local_res20);
          }
          return lVar3;
        }
        LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x99,
                 (ushort *)L"[datamanager], InitInstance, datareader creation failed");
        (*(code *)PTR_DataReader_Cleanup_7ff6ce7b6da8)();
      }
    }
    else {
      uVar4 = (*(code *)PTR_DataReader_GetInterfaceVersion_7ff6ce7b6d98)();
      LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x88,
               (ushort *)
               L"[datamanager], InitInstance, datareader version invalid, loaded:%s, required:%s",
               uVar4,&DAT_7ff6ce774250);
    }
    PTR_DataReader_GetInterfaceVersion_7ff6ce7b6d98 = (undefined *)0x0;
    PTR_DataReader_Setup_7ff6ce7b6da0 = (undefined *)0x0;
    PTR_DataReader_Cleanup_7ff6ce7b6da8 = (undefined *)0x0;
    PTR_DataReader_Create_7ff6ce7b6db0 = (undefined *)0x0;
    PTR_DataReader_Destroy_7ff6ce7b6db8 = (undefined *)0x0;
    lVar3 = 0;
  }
  return lVar3;
}



// ===== sub_0EA00  DataManager_DtorAliasVector  size=79 =====

void DataManager_DtorAliasVector(longlong param_1)

{
  undefined8 local_res10 [3];
  
  MapOne_DestroyRange(param_1,local_res10,(longlong *)**(longlong **)(param_1 + 8),
                      *(longlong **)(param_1 + 8));
                    /* WARNING: Could not recover jumptable at 0x7ff6ce70ea4b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 8),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
  return;
}



// ===== sub_0EA50  DataManager_DtorRegisterVector  size=79 =====

void DataManager_DtorRegisterVector(longlong param_1)

{
  undefined8 local_res10 [3];
  
  MapZero_DestroyRange
            (param_1,local_res10,(longlong *)**(longlong **)(param_1 + 8),
             *(longlong **)(param_1 + 8));
                    /* WARNING: Could not recover jumptable at 0x7ff6ce70ea9b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,*(undefined8 *)(param_1 + 8),
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
  return;
}



// ===== sub_0EAA0  DataManager_Ctor  size=2118 =====

longlong DataManager_Ctor(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  wchar_t *_Dst;
  undefined8 uVar1;
  undefined8 *puVar2;
  int iVar3;
  longlong lVar4;
  undefined4 *puVar5;
  
  *(undefined8 *)(param_1 + 8) = param_2;
  *(undefined8 *)(param_1 + 0x10) = param_3;
  *(undefined8 *)(param_1 + 0x18) = param_4;
  puVar2 = (undefined8 *)(param_1 + 0x20);
  iVar3 = 0x15;
  do {
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0;
    puVar2[5] = 0;
    *(undefined4 *)((longlong)puVar2 + 0x5c) = 0;
    puVar2 = puVar2 + 0xc;
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  *(undefined8 *)(param_1 + 0xe80) = 0;
  *(undefined8 *)(param_1 + 0xe98) = 0;
  uVar1 = (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                    (DAT_7ff6ce7b7428,0x28,
                     L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                    );
  *(undefined8 *)(param_1 + 0xe90) = uVar1;
  *(undefined8 *)uVar1 = uVar1;
  *(longlong *)(*(longlong *)(param_1 + 0xe90) + 8) = *(longlong *)(param_1 + 0xe90);
  *(longlong *)(*(longlong *)(param_1 + 0xe90) + 0x10) = *(longlong *)(param_1 + 0xe90);
  *(undefined1 *)(*(longlong *)(param_1 + 0xe90) + 0x20) = 1;
  *(undefined1 *)(*(longlong *)(param_1 + 0xe90) + 0x21) = 1;
  *(undefined8 *)(param_1 + 0xeb8) = 0;
  uVar1 = (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                    (DAT_7ff6ce7b7428,0x30,
                     L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                    );
  *(undefined8 *)(param_1 + 0xeb0) = uVar1;
  *(undefined8 *)uVar1 = uVar1;
  *(longlong *)(*(longlong *)(param_1 + 0xeb0) + 8) = *(longlong *)(param_1 + 0xeb0);
  *(longlong *)(*(longlong *)(param_1 + 0xeb0) + 0x10) = *(longlong *)(param_1 + 0xeb0);
  *(undefined1 *)(*(longlong *)(param_1 + 0xeb0) + 0x28) = 1;
  *(undefined1 *)(*(longlong *)(param_1 + 0xeb0) + 0x29) = 1;
  lVar4 = 0x38;
  _eh_vector_constructor_iterator_
            ((void *)(param_1 + 0xec8),0x20,0x38,MapNodeAllocator_Ctor,
             DataManager_DtorRegisterVector);
  _eh_vector_constructor_iterator_
            ((void *)(param_1 + 0x15c8),0x20,0x38,MapNodeAllocator_Ctor,
             DataManager_DtorRegisterVector);
  _Dst = (wchar_t *)(param_1 + 0x864);
  DAT_7ff6ce7b77c8 = param_1;
  swprintf_s(_Dst,0x104,L"%s");
  swprintf_s((wchar_t *)(param_1 + 0xa6c),0x104,L"%s\\zone\\*");
  swprintf_s((wchar_t *)(param_1 + 0xc74),0x104,L"%s\\quest");
  puVar5 = (undefined4 *)(param_1 + 0x1e88);
  puVar2 = (undefined8 *)(param_1 + 0x1cc8);
  do {
    *puVar2 = 0;
    *puVar5 = 0;
    puVar2 = puVar2 + 1;
    puVar5 = puVar5 + 1;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  *(undefined4 *)(param_1 + 0x860) = 0x16;
  memset((void *)(param_1 + 0x20),0,0x840);
  *(undefined8 *)(param_1 + 0x80) = 0;
  *(undefined ***)(param_1 + 0x88) = &PTR_u_achievement_7ff6ce76be10;
  *(wchar_t **)(param_1 + 0x90) = _Dst;
  *(wchar_t **)(param_1 + 0x98) = L"AchievementData*.xml";
  *(undefined1 *)(param_1 + 0xa0) = 0;
  *(undefined2 **)(param_1 + 0xa8) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0xb0) = 0;
  *(undefined8 *)(param_1 + 0xb8) = 0;
  *(undefined4 *)(param_1 + 0xc0) = 0;
  *(undefined8 *)(param_1 + 0xe0) = 0;
  *(undefined ***)(param_1 + 0xe8) = &PTR_u_achievement_register_7ff6ce76b6a0;
  *(wchar_t **)(param_1 + 0xf0) = _Dst;
  *(wchar_t **)(param_1 + 0xf8) = L"AchievementRegisterData*.xml";
  *(undefined1 *)(param_1 + 0x100) = 0;
  *(undefined2 **)(param_1 + 0x108) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x110) = 0;
  *(undefined8 *)(param_1 + 0x118) = 0;
  *(undefined4 *)(param_1 + 0x120) = 0;
  *(undefined8 *)(param_1 + 0x140) = 0;
  *(undefined ***)(param_1 + 0x148) = &PTR_u_bossnpc_7ff6ce768350;
  *(wchar_t **)(param_1 + 0x150) = _Dst;
  *(wchar_t **)(param_1 + 0x158) = L"BossNpcData*.xml";
  *(undefined1 *)(param_1 + 0x160) = 0;
  *(undefined2 **)(param_1 + 0x168) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x170) = 0;
  *(undefined8 *)(param_1 + 0x178) = 0;
  *(undefined4 *)(param_1 + 0x180) = 0;
  *(undefined8 *)(param_1 + 0x200) = 0;
  *(undefined ***)(param_1 + 0x208) = &PTR_u_effect_7ff6ce767f70;
  *(wchar_t **)(param_1 + 0x210) = _Dst;
  *(wchar_t **)(param_1 + 0x218) = L"EffectData*.xml";
  *(undefined1 *)(param_1 + 0x220) = 0;
  *(undefined2 **)(param_1 + 0x228) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x230) = 0;
  *(undefined8 *)(param_1 + 0x238) = 0;
  *(undefined4 *)(param_1 + 0x240) = 0;
  *(undefined8 *)(param_1 + 0x260) = 0;
  *(undefined ***)(param_1 + 0x268) = &PTR_u_faction_7ff6ce764360;
  *(wchar_t **)(param_1 + 0x270) = _Dst;
  *(wchar_t **)(param_1 + 0x278) = L"FactionData*.xml";
  *(undefined1 *)(param_1 + 0x280) = 0;
  *(undefined2 **)(param_1 + 0x288) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x290) = 0;
  *(undefined8 *)(param_1 + 0x298) = 0;
  *(undefined4 *)(param_1 + 0x2a0) = 0;
  *(undefined8 *)(param_1 + 0x2c0) = 0;
  *(undefined ***)(param_1 + 0x2c8) = &PTR_u_fielditem_7ff6ce764120;
  *(wchar_t **)(param_1 + 0x2d0) = _Dst;
  *(wchar_t **)(param_1 + 0x2d8) = L"FielditemData*.xml";
  *(undefined1 *)(param_1 + 0x2e0) = 0;
  *(undefined2 **)(param_1 + 0x2e8) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x2f0) = 0;
  *(undefined8 *)(param_1 + 0x2f8) = 0;
  *(undefined4 *)(param_1 + 0x300) = 0;
  *(undefined8 *)(param_1 + 800) = 0;
  *(undefined ***)(param_1 + 0x328) = &PTR_u_filter_7ff6ce763f30;
  *(wchar_t **)(param_1 + 0x330) = _Dst;
  *(wchar_t **)(param_1 + 0x338) = L"FilterData*.xml";
  *(undefined1 *)(param_1 + 0x340) = 0;
  *(undefined2 **)(param_1 + 0x348) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x350) = 0;
  *(undefined8 *)(param_1 + 0x358) = 0;
  *(undefined4 *)(param_1 + 0x360) = 0;
  *(undefined8 *)(param_1 + 0x3e0) = 0;
  *(undefined ***)(param_1 + 1000) = &PTR_u_item_7ff6ce763690;
  *(wchar_t **)(param_1 + 0x3f0) = _Dst;
  *(wchar_t **)(param_1 + 0x3f8) =
       L"WeaponData*.xml;CostumeData*.xml;GroceryData*.xml;GemData*.xml;AccessoryData*.xml;EnchantData*.xml;QuestItemData*.xml"
  ;
  *(undefined1 *)(param_1 + 0x400) = 0;
  *(undefined2 **)(param_1 + 0x408) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x410) = 0;
  *(undefined8 *)(param_1 + 0x418) = 0;
  *(undefined4 *)(param_1 + 0x420) = 0;
  *(undefined8 *)(param_1 + 0x380) = 0;
  *(undefined ***)(param_1 + 0x388) = &PTR_u_item_brand_7ff6ce763820;
  *(wchar_t **)(param_1 + 0x390) = _Dst;
  *(wchar_t **)(param_1 + 0x398) = L"ItemBrandData*.xml";
  *(undefined1 *)(param_1 + 0x3a0) = 0;
  *(undefined2 **)(param_1 + 0x3a8) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x3b0) = 0;
  *(undefined8 *)(param_1 + 0x3b8) = 0;
  *(undefined4 *)(param_1 + 0x3c0) = 0;
  *(undefined8 *)(param_1 + 0x440) = 0;
  *(undefined ***)(param_1 + 0x448) = &PTR_u_itemtransformrecipe_7ff6ce763070;
  *(wchar_t **)(param_1 + 0x450) = _Dst;
  *(wchar_t **)(param_1 + 0x458) = L"ItemTransformRecipeData*.xml";
  *(undefined1 *)(param_1 + 0x460) = 0;
  *(undefined2 **)(param_1 + 0x468) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x470) = 0;
  *(undefined8 *)(param_1 + 0x478) = 0;
  *(undefined4 *)(param_1 + 0x480) = 0;
  *(undefined8 *)(param_1 + 0x4a0) = 0;
  *(undefined ***)(param_1 + 0x4a8) = &PTR_DAT_7ff6ce762f30;
  *(wchar_t **)(param_1 + 0x4b0) = _Dst;
  *(wchar_t **)(param_1 + 0x4b8) = L"NpcData*.xml";
  *(undefined1 *)(param_1 + 0x4c0) = 0;
  *(undefined2 **)(param_1 + 0x4c8) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x4d0) = 0;
  *(undefined8 *)(param_1 + 0x4d8) = 0;
  *(undefined4 *)(param_1 + 0x4e0) = 0;
  *(undefined8 *)(param_1 + 0x560) = 0;
  *(undefined ***)(param_1 + 0x568) = &PTR_u_skill3_7ff6ce7618d0;
  *(wchar_t **)(param_1 + 0x570) = _Dst;
  *(wchar_t **)(param_1 + 0x578) = L"Skill3Data*.xml";
  *(undefined1 *)(param_1 + 0x580) = 0;
  *(undefined2 **)(param_1 + 0x588) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x590) = 0;
  *(undefined8 *)(param_1 + 0x598) = 0;
  *(undefined4 *)(param_1 + 0x5a0) = 0;
  *(undefined8 *)(param_1 + 0x5c0) = 0;
  *(undefined ***)(param_1 + 0x5c8) = &PTR_u_skill_inheritance_7ff6ce761680;
  *(wchar_t **)(param_1 + 0x5d0) = _Dst;
  *(wchar_t **)(param_1 + 0x5d8) = L"SkillInheritanceData*.xml";
  *(undefined1 *)(param_1 + 0x5e0) = 0;
  *(undefined2 **)(param_1 + 0x5e8) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x5f0) = 0;
  *(undefined8 *)(param_1 + 0x5f8) = 0;
  *(undefined4 *)(param_1 + 0x600) = 0;
  *(undefined8 *)(param_1 + 0x6e0) = 0;
  *(undefined ***)(param_1 + 0x6e8) = &PTR_u_skillvariation3_7ff6ce761180;
  *(wchar_t **)(param_1 + 0x6f0) = _Dst;
  *(wchar_t **)(param_1 + 0x6f8) = L"SkillVariation3Data*.xml";
  *(undefined1 *)(param_1 + 0x700) = 0;
  *(undefined2 **)(param_1 + 0x708) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x710) = 0;
  *(undefined8 *)(param_1 + 0x718) = 0;
  *(undefined4 *)(param_1 + 0x720) = 0;
  *(undefined8 *)(param_1 + 0x620) = 0;
  *(undefined ***)(param_1 + 0x628) = &PTR_u_skill_training_room_group_7ff6ce7614f0;
  *(wchar_t **)(param_1 + 0x630) = _Dst;
  *(wchar_t **)(param_1 + 0x638) = L"SkillTrainingRoomGroupData*.xml";
  *(undefined1 *)(param_1 + 0x640) = 0;
  *(undefined2 **)(param_1 + 0x648) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x650) = 0;
  *(undefined8 *)(param_1 + 0x658) = 0;
  *(undefined4 *)(param_1 + 0x660) = 0;
  *(undefined8 *)(param_1 + 0x680) = 0;
  *(undefined ***)(param_1 + 0x688) = &PTR_u_skill_training_room_subject_7ff6ce761300;
  *(wchar_t **)(param_1 + 0x690) = _Dst;
  *(wchar_t **)(param_1 + 0x698) = L"SkillTrainingRoomSubjectData*.xml";
  *(undefined1 *)(param_1 + 0x6a0) = 0;
  *(undefined2 **)(param_1 + 0x6a8) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x6b0) = 0;
  *(undefined8 *)(param_1 + 0x6b8) = 0;
  *(undefined4 *)(param_1 + 0x6c0) = 0;
  *(undefined8 *)(param_1 + 0x740) = 0;
  *(undefined ***)(param_1 + 0x748) = &PTR_u_teleport_7ff6ce760f90;
  *(wchar_t **)(param_1 + 0x750) = _Dst;
  *(wchar_t **)(param_1 + 0x758) = L"TeleportData*.xml";
  *(undefined1 *)(param_1 + 0x760) = 0;
  *(undefined2 **)(param_1 + 0x768) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x770) = 0;
  *(undefined8 *)(param_1 + 0x778) = 0;
  *(undefined4 *)(param_1 + 0x780) = 0;
  *(undefined8 *)(param_1 + 0x7a0) = 0;
  *(undefined ***)(param_1 + 0x7a8) = &PTR_u_tendency_field_7ff6ce760d50;
  *(wchar_t **)(param_1 + 0x7b0) = _Dst;
  *(wchar_t **)(param_1 + 0x7b8) = L"TendencyFieldData*.xml";
  *(undefined1 *)(param_1 + 0x7c0) = 0;
  *(undefined2 **)(param_1 + 0x7c8) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 2000) = 0;
  *(undefined8 *)(param_1 + 0x7d8) = 0;
  *(undefined4 *)(param_1 + 0x7e0) = 0;
  *(undefined8 *)(param_1 + 0x800) = 0;
  *(undefined ***)(param_1 + 0x808) = &PTR_u_zoneenv2_7ff6ce760bc0;
  *(wchar_t **)(param_1 + 0x810) = _Dst;
  *(wchar_t **)(param_1 + 0x818) = L"ZoneEnv2Data*.xml";
  *(undefined1 *)(param_1 + 0x820) = 0;
  *(undefined2 **)(param_1 + 0x828) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x830) = 0;
  *(undefined8 *)(param_1 + 0x838) = 0;
  *(undefined4 *)(param_1 + 0x840) = 0;
  uVar1 = (**(code **)(**(longlong **)(param_1 + 8) + 0x20))();
  *(undefined8 *)(param_1 + 0xe80) = uVar1;
  *(undefined8 *)(param_1 + 0x500) = uVar1;
  *(undefined ***)(param_1 + 0x508) = &PTR_u_quest_7ff6ce762c90;
  *(wchar_t **)(param_1 + 0x510) = (wchar_t *)(param_1 + 0xc74);
  *(wchar_t **)(param_1 + 0x518) = L"QuestData*.xml";
  *(undefined1 *)(param_1 + 0x520) = 0;
  *(undefined2 **)(param_1 + 0x528) = &DAT_7ff6ce753aac;
  *(undefined8 *)(param_1 + 0x530) = 0;
  *(undefined8 *)(param_1 + 0x538) = 0;
  *(undefined4 *)(param_1 + 0x540) = 0;
  return param_1;
}



// ===== sub_0F2F0  DataManager_LoadAllXml  size=600 =====

ulonglong DataManager_LoadAllXml(longlong param_1)

{
  char cVar1;
  HMODULE hModule;
  FARPROC pFVar2;
  FARPROC pFVar3;
  undefined8 *puVar4;
  undefined **ppuVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  ulonglong extraout_RAX;
  longlong *plVar8;
  longlong lVar9;
  bool bVar10;
  undefined8 in_stack_ffffffffffffffc8;
  wchar_t *pwVar11;
  
  hModule = LoadLibraryW(L"XmlReader_sv64.dll");
  if (hModule == (HMODULE)0x0) {
    LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x13e,
             (ushort *)L"failed to load xml reader library., module:%s",L"XmlReader_sv64.dll");
    return extraout_RAX & 0xffffffffffffff00;
  }
  GetProcAddress(hModule,"GetInterfaceVersion");
  pFVar2 = GetProcAddress(hModule,"CreateXmlReader");
  pFVar3 = GetProcAddress(hModule,"DestroyXmlReader");
  puVar4 = (undefined8 *)(*pFVar2)();
  cVar1 = (**(code **)*puVar4)(puVar4,0,0,0);
  if (cVar1 == '\0') {
    pwVar11 = L"XmlReader_sv64.dll";
    LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x148,
             (ushort *)L"failed to initialize xml reader, module:%s",L"XmlReader_sv64.dll");
  }
  else {
    lVar9 = 0x16;
    pwVar11 = (wchar_t *)CONCAT71((int7)((ulonglong)in_stack_ffffffffffffffc8 >> 8),1);
    cVar1 = (**(code **)**(undefined8 **)(param_1 + 0x18))
                      (*(undefined8 **)(param_1 + 0x18),&DAT_7ff6ce7aa4f0,0x16,0,pwVar11);
    if (cVar1 == '\0') {
      LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x14d,(ushort *)L"failed to setup elreader");
    }
    else {
      plVar8 = (longlong *)(param_1 + 0x20);
      pwVar11 = (wchar_t *)
                CONCAT44((int)((ulonglong)pwVar11 >> 0x20),*(undefined4 *)(param_1 + 0x860));
      cVar1 = (**(code **)(**(longlong **)(param_1 + 8) + 0x30))
                        (*(longlong **)(param_1 + 8),puVar4,*(undefined8 *)(param_1 + 0x18),plVar8,
                         pwVar11,*(undefined8 *)(param_1 + 0x10),1,0);
      if (cVar1 == '\0') {
        LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x152,(ushort *)L"failed to load alias");
      }
      else {
        pwVar11 = (wchar_t *)
                  CONCAT44((int)((ulonglong)pwVar11 >> 0x20),*(undefined4 *)(param_1 + 0x860));
        cVar1 = (**(code **)(**(longlong **)(param_1 + 8) + 0x40))
                          (*(longlong **)(param_1 + 8),puVar4,*(undefined8 *)(param_1 + 0x18),plVar8
                           ,pwVar11,*(undefined8 *)(param_1 + 0x10));
        if (cVar1 == '\0') {
          LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x157,(ushort *)L"failed to load table");
        }
        else {
          do {
            ppuVar5 = &PTR_vftable_7ff6ce7b00d8;
            if (*plVar8 != 0) {
              ppuVar5 = (undefined **)*plVar8;
            }
            lVar9 = lVar9 + -1;
            *plVar8 = (longlong)ppuVar5;
            plVar8 = plVar8 + 0xc;
          } while (lVar9 != 0);
        }
      }
    }
  }
  uVar6 = DataManager_LinkAchievementsToRegisters();
  uVar7 = DataManager_ValidateRegistersAndBuildIndices(param_1);
  bVar10 = ((byte)uVar6 & 1 & (byte)uVar7) != 0;
  if (!bVar10) {
    LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x161,(ushort *)L"failed to construct data",
             pwVar11);
  }
  (*pFVar3)(puVar4);
  FreeLibrary(hModule);
  return (ulonglong)bVar10;
}



// ===== sub_0F550  DataManager_LinkAchievementsToRegisters  size=1251 =====

undefined8 DataManager_LinkAchievementsToRegisters(void)

{
  char cVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  longlong lVar5;
  longlong *plVar6;
  ulonglong uVar7;
  longlong lVar8;
  byte bVar9;
  int iVar10;
  undefined8 *puVar11;
  uint uVar12;
  short sVar13;
  longlong *plVar14;
  undefined8 local_res8;
  undefined8 in_stack_ffffffffffffff88;
  undefined8 uVar15;
  undefined8 in_stack_ffffffffffffff90;
  undefined8 uVar16;
  undefined8 in_stack_ffffffffffffff98;
  undefined8 in_stack_ffffffffffffffa0;
  longlong *local_48;
  longlong *local_38;
  
  plVar6 = (longlong *)DAT_7ff6ce7b77c8[0x10];
  plVar2 = (longlong *)0x0;
  if (plVar6 != (longlong *)0x0) {
    plVar2 = (longlong *)(**(code **)(*plVar6 + 0x88))(plVar6);
    local_48 = plVar6;
  }
  while ((plVar2 != (longlong *)0x0 &&
         (cVar1 = (**(code **)(*plVar2 + 0x10))(plVar2), cVar1 != '\0'))) {
    lVar3 = (**(code **)*plVar2)(plVar2);
    if ((lVar3 != 0) && (*(char *)(lVar3 + 0x18) != '\0')) {
      local_res8._0_4_ = (uint)*(ushort *)(lVar3 + 8);
      local_res8._0_5_ = CONCAT14(*(undefined1 *)(lVar3 + 0xc),(uint)local_res8);
      local_res8 = (ulonglong)(uint5)local_res8;
      iVar10 = (int)*(short *)(lVar3 + 10);
      uVar7 = local_res8;
      while (iVar10 = iVar10 + -1, 0 < iVar10) {
        local_res8._4_4_ = (undefined4)(uVar7 >> 0x20);
        local_res8._0_2_ = (undefined2)uVar7;
        local_res8._0_4_ = CONCAT22((short)iVar10,(undefined2)local_res8);
        lVar3 = (**(code **)(*(longlong *)DAT_7ff6ce7b77c8[0x10] + 0x70))
                          ((longlong *)DAT_7ff6ce7b77c8[0x10],local_res8);
        uVar7 = local_res8;
        if (lVar3 != 0) {
          *(undefined1 *)(lVar3 + 0x18) = 1;
        }
      }
    }
    (**(code **)(*plVar2 + 8))(plVar2);
  }
  plVar6 = (longlong *)DAT_7ff6ce7b77c8[0x10];
  plVar14 = (longlong *)0x0;
  if (plVar6 == (longlong *)0x0) {
    plVar4 = DAT_7ff6ce7b77c8;
  }
  else {
    plVar14 = (longlong *)(**(code **)(*plVar6 + 0x88))(plVar6);
    plVar4 = plVar14;
    local_38 = plVar6;
  }
  do {
    uVar12 = 0;
    if ((plVar14 == (longlong *)0x0) ||
       (plVar4 = (longlong *)(**(code **)(*plVar14 + 0x10))(plVar14), (char)plVar4 == '\0')) {
      if (plVar14 != (longlong *)0x0) {
        plVar4 = (longlong *)(**(code **)(*local_38 + 0x90))(local_38,plVar14);
      }
      if (plVar2 != (longlong *)0x0) {
        plVar4 = (longlong *)(**(code **)(*local_48 + 0x90))(local_48,plVar2);
      }
      return CONCAT71((int7)((ulonglong)plVar4 >> 8),1);
    }
    lVar3 = (**(code **)*plVar14)(plVar14);
    if ((lVar3 != 0) && (*(char *)(lVar3 + 0x18) == '\0')) {
      puVar11 = (undefined8 *)(lVar3 + 0x20);
      do {
        lVar5 = (**(code **)(*(longlong *)DAT_7ff6ce7b77c8[0x1c] + 0x70))
                          ((longlong *)DAT_7ff6ce7b77c8[0x1c],*puVar11);
        if (lVar5 == 0) break;
        if (*(short *)(lVar5 + 2) == 0) {
          in_stack_ffffffffffffff90 = *(undefined8 *)(lVar3 + 0x10);
          in_stack_ffffffffffffff88 = *(undefined8 *)(lVar5 + 0x10);
          LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x1bf,
                   (ushort *)
                   L"[datamanager], invalid reference, achievement-register null type, register:%s, achievement:%s"
                   ,in_stack_ffffffffffffff88,in_stack_ffffffffffffff90);
        }
        if (*(char *)(lVar3 + 0xc) != *(char *)(lVar5 + 10)) {
          uVar16 = CONCAT44((int)((ulonglong)in_stack_ffffffffffffff98 >> 0x20),
                            (int)*(char *)(lVar5 + 10));
          uVar15 = *(undefined8 *)(lVar3 + 0x10);
          LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x1c6,
                   (ushort *)
                   L"== CRASH == [datamanager], not match job between achievement and achievement-register, register:%s, achievement:%s, register-job:%d, achievement-job:%d"
                   ,*(undefined8 *)(lVar5 + 0x10),uVar15,uVar16,
                   CONCAT44((int)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20),
                            (int)*(char *)(lVar3 + 0xc)));
          Assert_FailW((ushort *)L"data\\DataManager.cpp",0x1c6,
                       (ushort *)
                       L"== CRASH == [datamanager], not match job between achievement and achievement-register, register:%s, achievement:%s, register-job:%d, achievement-job:%d"
                       ,*(undefined8 *)(lVar5 + 0x10),*(undefined8 *)(lVar3 + 0x10),
                       CONCAT44((int)((ulonglong)uVar15 >> 0x20),(int)*(char *)(lVar5 + 10)),
                       CONCAT44((int)((ulonglong)uVar16 >> 0x20),(int)*(char *)(lVar3 + 0xc)));
          uVar7 = (**(code **)(*local_38 + 0x90))(local_38,plVar14);
          goto LAB_7ff6ce70f943;
        }
        iVar10 = 0;
        lVar8 = 0;
        plVar6 = (longlong *)(lVar5 + 0x28);
        do {
          if (*plVar6 == 0) {
            *(undefined8 *)(lVar5 + 0x28 + lVar8 * 8) = *(undefined8 *)(lVar3 + 8);
            *(byte *)(lVar5 + 0x23) = *(byte *)(lVar5 + 0x23) | *(byte *)(lVar3 + 100);
            break;
          }
          iVar10 = iVar10 + 1;
          lVar8 = lVar8 + 1;
          plVar6 = plVar6 + 1;
        } while (lVar8 < 8);
        if (iVar10 == 8) {
          LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x1d8,
                   (ushort *)
                   L"== CRASH == [datamanager], too many achievement register, register:%s, achievement:%s"
                   ,*(undefined8 *)(lVar5 + 0x10),*(undefined8 *)(lVar3 + 0x10));
          Assert_FailW((ushort *)L"data\\DataManager.cpp",0x1d8,
                       (ushort *)
                       L"== CRASH == [datamanager], too many achievement register, register:%s, achievement:%s"
                       ,*(undefined8 *)(lVar5 + 0x10),*(undefined8 *)(lVar3 + 0x10));
          uVar7 = (**(code **)(*local_38 + 0x90))(local_38,plVar14);
          goto LAB_7ff6ce70f943;
        }
        uVar12 = uVar12 + 1;
        puVar11 = puVar11 + 1;
      } while (uVar12 < 5);
      sVar13 = 0;
      local_res8._0_4_ = (uint)*(ushort *)(lVar3 + 8);
      local_res8._0_5_ = CONCAT14(*(undefined1 *)(lVar3 + 0xc),(uint)local_res8);
      local_res8 = (ulonglong)(uint5)local_res8;
      uVar7 = local_res8;
      for (iVar10 = (int)*(short *)(lVar3 + 10); 0 < iVar10; iVar10 = iVar10 + -1) {
        local_res8._4_4_ = (undefined4)(uVar7 >> 0x20);
        local_res8._0_2_ = (undefined2)uVar7;
        local_res8._0_4_ = CONCAT22((short)iVar10,(undefined2)local_res8);
        lVar5 = (**(code **)(*(longlong *)DAT_7ff6ce7b77c8[0x10] + 0x70))
                          ((longlong *)DAT_7ff6ce7b77c8[0x10],local_res8);
        if ((lVar5 != 0) && (*(char *)(lVar5 + 0x18) == '\0')) {
          sVar13 = sVar13 + *(short *)(lVar5 + 0xac);
        }
        uVar7 = local_res8;
      }
      *(short *)(lVar3 + 0xae) = sVar13;
      *(undefined1 *)(lVar3 + 0x90) = 0;
      if (0 < *(longlong *)(lVar3 + 0x88)) {
        *(undefined1 *)(lVar3 + 0x90) = 2;
      }
      bVar9 = 0 < *(longlong *)(lVar3 + 0x88);
      uVar12 = 0;
      plVar6 = (longlong *)(lVar3 + 0x70);
      do {
        if (*plVar6 != 0) {
          *(undefined1 *)(lVar3 + 0x90) = 1;
          bVar9 = bVar9 + 1;
          break;
        }
        uVar12 = uVar12 + 1;
        plVar6 = plVar6 + 1;
      } while (uVar12 < 2);
      if (1 < bVar9) {
        uVar16 = CONCAT44((int)((ulonglong)in_stack_ffffffffffffff90 >> 0x20),
                          (int)*(short *)(lVar3 + 10));
        uVar15 = CONCAT44((int)((ulonglong)in_stack_ffffffffffffff88 >> 0x20),
                          (int)*(short *)(lVar3 + 8));
        LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x208,
                 (ushort *)
                 L"== CRASH == [datamanager], loadHiddenFieldFromAchievement, duplicate reward, achievement-id:%d, step:%d, job:%d, alias:%s"
                 ,uVar15,uVar16,
                 CONCAT44((int)((ulonglong)in_stack_ffffffffffffff98 >> 0x20),
                          (int)*(char *)(lVar3 + 0xc)),*(undefined8 *)(lVar3 + 0x10));
        Assert_FailW((ushort *)L"data\\DataManager.cpp",0x208,
                     (ushort *)
                     L"== CRASH == [datamanager], loadHiddenFieldFromAchievement, duplicate reward, achievement-id:%d, step:%d, job:%d, alias:%s"
                     ,(ulonglong)(uint)(int)*(short *)(lVar3 + 8),
                     CONCAT44((int)((ulonglong)uVar15 >> 0x20),(int)*(short *)(lVar3 + 10)),
                     CONCAT44((int)((ulonglong)uVar16 >> 0x20),(int)*(char *)(lVar3 + 0xc)),
                     *(undefined8 *)(lVar3 + 0x10));
        uVar7 = (**(code **)(*local_38 + 0x90))(local_38,plVar14);
LAB_7ff6ce70f943:
        if (plVar2 != (longlong *)0x0) {
          uVar7 = (**(code **)(*local_48 + 0x90))(local_48,plVar2);
        }
        return uVar7 & 0xffffffffffffff00;
      }
    }
    plVar4 = (longlong *)(**(code **)(*plVar14 + 8))(plVar14);
  } while( true );
}



// ===== sub_0FA40  DataManager_ValidateRegistersAndBuildIndices  size=1866 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 DataManager_ValidateRegistersAndBuildIndices(longlong param_1)

{
  char cVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong *plVar5;
  uint uVar6;
  undefined8 *puVar7;
  longlong lVar8;
  longlong *plVar9;
  int *piVar10;
  int iVar11;
  bool bVar12;
  wchar_t *msg;
  undefined8 *puVar13;
  longlong lVar14;
  undefined1 auStackY_198 [32];
  longlong *local_150;
  longlong *local_148;
  longlong *local_140;
  undefined8 local_138;
  longlong local_130;
  longlong local_128;
  undefined8 local_120;
  longlong local_118 [28];
  ulonglong local_38;
  
  local_120 = 0xfffffffffffffffe;
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_198;
  plVar4 = (longlong *)DAT_7ff6ce7b77c8[0x1c];
  local_148 = (longlong *)0x0;
  local_128 = param_1;
  plVar3 = local_148;
  plVar5 = local_140;
  if (plVar4 != (longlong *)0x0) {
    local_140 = plVar4;
    local_148 = (longlong *)(**(code **)(*plVar4 + 0x88))(plVar4);
    plVar3 = local_148;
    plVar5 = plVar4;
  }
  do {
    if ((plVar3 == (longlong *)0x0) ||
       (cVar1 = (**(code **)(*plVar3 + 0x10))(plVar3), cVar1 == '\0')) {
      if (plVar3 != (longlong *)0x0) {
        (**(code **)(*plVar5 + 0x90))(plVar5,plVar3);
      }
      plVar4 = (longlong *)DAT_7ff6ce7b77c8[0xb8];
      plVar3 = (longlong *)0x0;
      lVar2 = local_128;
      if (plVar4 != (longlong *)0x0) {
        plVar3 = (longlong *)(**(code **)(*plVar4 + 0x88))(plVar4);
        lVar2 = local_128;
        local_150 = plVar4;
      }
      while ((plVar3 != (longlong *)0x0 &&
             (cVar1 = (**(code **)(*plVar3 + 0x10))(plVar3), cVar1 != '\0'))) {
        lVar14 = (**(code **)*plVar3)(plVar3);
        if (lVar14 != 0) {
          local_138 = CONCAT44(*(undefined4 *)(lVar14 + 8),*(undefined4 *)(lVar14 + 0x10));
          plVar4 = MapNode0_Ctor(lVar2 + 0xe88,(undefined4 *)&local_138);
          puVar13 = *(undefined8 **)(lVar2 + 0xe90);
          bVar12 = true;
          if (*(char *)((longlong)puVar13[1] + 0x21) == '\0') {
            puVar7 = (undefined8 *)puVar13[1];
            do {
              puVar13 = puVar7;
              bVar12 = (int)plVar4[3] < *(int *)(puVar13 + 3);
              if (bVar12) {
                puVar7 = (undefined8 *)*puVar13;
              }
              else {
                puVar7 = (undefined8 *)puVar13[2];
              }
            } while (*(char *)((longlong)puVar7 + 0x21) == '\0');
          }
          MapOne_Insert(lVar2 + 0xe88,&local_148,bVar12,puVar13,plVar4);
        }
        (**(code **)(*plVar3 + 8))(plVar3);
      }
      if (plVar3 != (longlong *)0x0) {
        (**(code **)(*local_150 + 0x90))(local_150,plVar3);
      }
      plVar4 = (longlong *)DAT_7ff6ce7b77c8[0xdc];
      plVar3 = (longlong *)0x0;
      if (plVar4 == (longlong *)0x0) {
        plVar4 = local_150;
      }
      else {
        plVar3 = (longlong *)(**(code **)(*plVar4 + 0x88))(plVar4);
        local_150 = plVar4;
      }
      while ((plVar3 != (longlong *)0x0 &&
             (cVar1 = (**(code **)(*plVar3 + 0x10))(plVar3), cVar1 != '\0'))) {
        lVar14 = (**(code **)*plVar3)(plVar3);
        if (lVar14 != 0) {
          local_138 = CONCAT44(local_138._4_4_,*(undefined4 *)(lVar14 + 8));
          local_130 = lVar14;
          plVar5 = MapNode1_Ctor(lVar2 + 0xea8,(undefined4 *)&local_138);
          puVar13 = *(undefined8 **)(lVar2 + 0xeb0);
          bVar12 = true;
          if (*(char *)((longlong)puVar13[1] + 0x29) == '\0') {
            puVar7 = (undefined8 *)puVar13[1];
            do {
              puVar13 = puVar7;
              bVar12 = (int)plVar5[3] < *(int *)(puVar13 + 3);
              if (bVar12) {
                puVar7 = (undefined8 *)*puVar13;
              }
              else {
                puVar7 = (undefined8 *)puVar13[2];
              }
            } while (*(char *)((longlong)puVar7 + 0x29) == '\0');
          }
          MapTwo_Insert(lVar2 + 0xea8,&local_148,bVar12,puVar13,plVar5);
        }
        (**(code **)(*plVar3 + 8))(plVar3);
      }
      if (plVar3 != (longlong *)0x0) {
        (**(code **)(*plVar4 + 0x90))(plVar4,plVar3);
      }
      uVar6 = 0;
      plVar4 = local_118;
      plVar3 = local_150;
      do {
        *(undefined4 *)plVar4 = 0;
        plVar5 = (longlong *)DAT_7ff6ce7b77c8[0x1c];
        plVar9 = (longlong *)0x0;
        if (plVar5 != (longlong *)0x0) {
          plVar9 = (longlong *)(**(code **)(*plVar5 + 0x88))();
          local_150 = plVar5;
          plVar3 = plVar5;
        }
        while ((plVar9 != (longlong *)0x0 &&
               (cVar1 = (**(code **)(*plVar9 + 0x10))(plVar9), cVar1 != '\0'))) {
          lVar14 = (**(code **)*plVar9)(plVar9);
          if (lVar14 == 0) {
            if (uVar6 == (int)_DAT_00000002) {
              lVar14 = 0;
              goto LAB_7ff6ce71000e;
            }
          }
          else {
LAB_7ff6ce71000e:
            piVar10 = (int *)((longlong)local_118 + (longlong)*(short *)(lVar14 + 2) * 4);
            *piVar10 = *piVar10 + 1;
          }
          (**(code **)(*plVar9 + 8))(plVar9);
        }
        if (plVar9 != (longlong *)0x0) {
          (**(code **)(*plVar3 + 0x90))(plVar3,plVar9);
        }
        uVar6 = uVar6 + 1;
        plVar4 = (longlong *)((longlong)plVar4 + 4);
        if (0x37 < uVar6) {
          uVar6 = 0;
          piVar10 = (int *)(lVar2 + 0x1e88);
          plVar3 = (longlong *)(lVar2 + 0x1cc8);
          plVar4 = (longlong *)((longlong)local_118 - local_128);
          local_148 = plVar4;
          do {
            lVar2 = (**(code **)(*DAT_7ff6ce7b7428 + 0x20))
                              (DAT_7ff6ce7b7428,
                               (longlong)*(int *)((longlong)(plVar4 + -0x3d1) + (longlong)piVar10)
                               << 3,L"data\\DataManager.cpp",0x2cf);
            *plVar3 = lVar2;
            *piVar10 = 0;
            plVar4 = (longlong *)DAT_7ff6ce7b77c8[0x1c];
            plVar5 = DAT_7ff6ce7b77c8;
            lVar2 = local_128;
            plVar9 = (longlong *)0x0;
            if (plVar4 != (longlong *)0x0) {
              plVar5 = (longlong *)(**(code **)(*plVar4 + 0x88))();
              lVar2 = local_128;
              local_150 = plVar4;
              plVar9 = plVar5;
            }
            while ((plVar9 != (longlong *)0x0 &&
                   (plVar5 = (longlong *)(**(code **)(*plVar9 + 0x10))(plVar9), (char)plVar5 != '\0'
                   ))) {
              lVar14 = (**(code **)*plVar9)(plVar9);
              if ((lVar14 != 0) && (uVar6 == (int)*(short *)(lVar14 + 2))) {
                local_138 = lVar14;
                DataManager_BuildRegisterIndex(lVar2,&local_138);
                *(longlong *)(*plVar3 + (longlong)*piVar10 * 8) = lVar14;
                *piVar10 = *piVar10 + 1;
              }
              plVar5 = (longlong *)(**(code **)(*plVar9 + 8))(plVar9);
            }
            plVar4 = local_148;
            if (plVar9 != (longlong *)0x0) {
              plVar5 = (longlong *)(**(code **)(*local_150 + 0x90))(local_150,plVar9);
            }
            uVar6 = uVar6 + 1;
            plVar3 = plVar3 + 1;
            piVar10 = piVar10 + 1;
          } while (uVar6 < 0x38);
          return CONCAT71((int7)((ulonglong)plVar5 >> 8),1);
        }
      } while( true );
    }
    lVar2 = (**(code **)*plVar3)(plVar3);
    if ((lVar2 != 0) && (-1 < *(short *)(lVar2 + 2))) {
      if (*(short *)(lVar2 + 2) == 0x34) {
        *(undefined1 *)(lVar2 + 0x22) = 1;
      }
      else if (*(char *)(lVar2 + 0x22) != '\0') {
        LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x236,
                 (ushort *)
                 L"[datamanager], cannot set increment-from-client; invalid subtype, alias:%s, id:%d, subtype:%d"
                );
        *(undefined1 *)(lVar2 + 0x22) = 0;
      }
      if (((*(short *)(lVar2 + 2) == 0x13) || ((int)*(short *)(lVar2 + 2) - 0x2fU < 5)) &&
         (*(char *)(lVar2 + 0x21) != '\0')) {
        LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x249,
                 (ushort *)
                 L"[datamanager], cannot set persistant; invalid subtype, alias:%s, id:%d, subtype:%s"
                );
        *(undefined1 *)(lVar2 + 0x21) = 0;
      }
      if (*(short *)(lVar2 + 2) == 0x35) {
        if (*(char *)(lVar2 + 0x68) == '\0') {
          LogWrite(0,(ushort *)L"data\\DataManager.cpp",600,
                   (ushort *)
                   L"== CRASH == [datamanager], party-battle-win-count, %s, invalid party-battle-type(none), check achievementregisterdata.xml"
                  );
          msg = 
          L"== CRASH == [datamanager], party-battle-win-count, %s, invalid party-battle-type(none), check achievementregisterdata.xml"
          ;
          iVar11 = 600;
          goto LAB_7ff6ce70fc24;
        }
      }
      else if ((*(short *)(lVar2 + 2) == 0x36) && (*(char *)(lVar2 + 0x68) == '\0')) {
        LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x263,
                 (ushort *)
                 L"== CRASH == [datamanager], party-battle-challenge-count, %s, invalid party-battle-type(none), check achievementregisterdata.xml"
                );
        msg = 
        L"== CRASH == [datamanager], party-battle-challenge-count, %s, invalid party-battle-type(none), check achievementregisterdata.xml"
        ;
        iVar11 = 0x263;
LAB_7ff6ce70fc24:
        Assert_FailW((ushort *)L"data\\DataManager.cpp",iVar11,(ushort *)msg,
                     *(undefined8 *)(lVar2 + 0x10));
      }
      if (*(short *)(lVar2 + 2) == 0x37) {
        iVar11 = 0;
        plVar4 = (longlong *)(lVar2 + 0x28);
        lVar14 = 8;
        plVar9 = plVar4;
        do {
          if (*plVar9 != 0) {
            iVar11 = iVar11 + 1;
          }
          if (1 < iVar11) {
            LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x278,
                     (ushort *)
                     L"== CRASH == [datamanager], register sub type SkillTrainingSubjectComplete referred one achievement, alias:%s, check achievementregisterdata.xml"
                    );
            Assert_FailW((ushort *)L"data\\DataManager.cpp",0x278,
                         (ushort *)
                         L"== CRASH == [datamanager], register sub type SkillTrainingSubjectComplete referred one achievement, alias:%s, check achievementregisterdata.xml"
                         ,*(undefined8 *)(lVar2 + 0x10));
          }
          plVar9 = plVar9 + 1;
          lVar14 = lVar14 + -1;
        } while (lVar14 != 0);
        if (*(longlong *)(lVar2 + 0x68) == 0) {
          LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x281,
                   (ushort *)
                   L"== CRASH == [datamanager], achievementRegister(skill-training-subject-complete) must have skill-training-room-group!, alias:%s"
                  );
          Assert_FailW((ushort *)L"data\\DataManager.cpp",0x281,
                       (ushort *)
                       L"== CRASH == [datamanager], achievementRegister(skill-training-subject-complete) must have skill-training-room-group!, alias:%s"
                       ,*(undefined8 *)(lVar2 + 0x10));
        }
        else {
          lVar14 = (**(code **)(*(longlong *)DAT_7ff6ce7b77c8[0xc4] + 0x70))();
          if (lVar14 == 0) {
            LogWrite(0,(ushort *)L"data\\DataManager.cpp",0x288,
                     (ushort *)
                     L"== CRASH == [datamanager], achievementRegister(skill-training-subject-complete) invalid skill-training-room-group!, alias:%s, group:%I64d"
                    );
            Assert_FailW((ushort *)L"data\\DataManager.cpp",0x288,
                         (ushort *)
                         L"== CRASH == [datamanager], achievementRegister(skill-training-subject-complete) invalid skill-training-room-group!, alias:%s, group:%I64d"
                         ,*(undefined8 *)(lVar2 + 0x10));
          }
          else {
            uVar6 = 0;
            lVar8 = 0;
            do {
              if (*plVar4 != 0) {
                *(undefined8 *)(lVar14 + 0x50) = *(undefined8 *)(lVar2 + 0x28 + lVar8 * 8);
                break;
              }
              uVar6 = uVar6 + 1;
              lVar8 = lVar8 + 1;
              plVar4 = plVar4 + 1;
            } while (uVar6 < 8);
          }
        }
      }
    }
    (**(code **)(*plVar3 + 8))(plVar3);
  } while( true );
}



// ===== sub_10190  DataManager_BuildRegisterIndex  size=1349 =====

undefined8 DataManager_BuildRegisterIndex(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 uVar3;
  uint uVar4;
  ulonglong *puVar5;
  longlong local_38;
  undefined8 uStack_30;
  longlong local_28;
  ulonglong uStack_20;
  
  lVar2 = *param_2;
  uVar3 = 0;
  local_38 = lVar2;
  local_28 = lVar2;
  switch(*(short *)(lVar2 + 2) + -1) {
  case 0:
    if (*(ulonglong *)(lVar2 + 0x68) != 0) {
      uStack_30 = uStack_30 & 0xffffffff00000000;
      uVar3 = DataManager_IndexInsert
                        (param_1,(longlong)*(short *)(lVar2 + 2) * 0x20 + 0xec8 + param_1,
                         *(ulonglong *)(lVar2 + 0x68),&local_38);
      return CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    }
    goto LAB_7ff6ce7106b5;
  case 1:
    uVar4 = 0;
    puVar5 = (ulonglong *)(lVar2 + 0x68);
    do {
      if (*puVar5 != 0) {
        uStack_30 = CONCAT44(uStack_30._4_4_,uVar4);
        uStack_20 = uStack_30;
        local_38 = lVar2;
        local_28 = lVar2;
        uVar3 = DataManager_IndexInsert
                          (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0xec8 + param_1,
                           *puVar5,&local_28);
      }
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
    } while (uVar4 < 8);
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  default:
    return 0;
  case 5:
    uVar4 = 0;
    puVar5 = (ulonglong *)(lVar2 + 0x68);
    do {
      if (*puVar5 != 0) {
        uStack_30 = CONCAT44(uStack_30._4_4_,uVar4);
        uStack_20 = uStack_30;
        local_38 = lVar2;
        local_28 = lVar2;
        uVar3 = DataManager_IndexInsert
                          (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0xec8 + param_1,
                           *puVar5,&local_28);
      }
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
    } while (uVar4 < 8);
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  case 6:
    uVar4 = 0;
    puVar5 = (ulonglong *)(lVar2 + 0x68);
    do {
      if (*puVar5 != 0) {
        uStack_30 = CONCAT44(uStack_30._4_4_,uVar4);
        uStack_20 = uStack_30;
        local_38 = lVar2;
        local_28 = lVar2;
        uVar3 = DataManager_IndexInsert
                          (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0xec8 + param_1,
                           *puVar5,&local_28);
      }
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
    } while (uVar4 < 8);
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  case 9:
    uVar3 = DataManager_IndexInsertRanges
                      (param_1,(longlong)*(short *)(lVar2 + 2) * 0x20 + 0xec8 + param_1,lVar2,
                       (int *)(lVar2 + 0x68),(char *)(lVar2 + 0x88),*(char *)(lVar2 + 0x90),
                       *(char *)(lVar2 + 0x91));
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  case 10:
    uStack_30 = (ulonglong)uStack_30._4_4_ << 0x20;
    uStack_20 = uStack_30;
    DataManager_IndexInsert
              (param_1,(longlong)*(short *)(lVar2 + 2) * 0x20 + 0xec8 + param_1,
               *(ulonglong *)(lVar2 + 0x68),&local_28);
    uVar3 = DataManager_IndexInsertRanges
                      (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0x15c8 + param_1,lVar2,
                       (int *)(lVar2 + 0x70),(char *)(lVar2 + 0x90),*(char *)(lVar2 + 0x98),
                       *(char *)(lVar2 + 0x99));
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  case 0xd:
    lVar2 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x2c0) + 0x70))
                      (*(longlong **)(DAT_7ff6ce7b77c8 + 0x2c0),*(undefined8 *)(lVar2 + 0x68));
    uVar3 = 0;
    if (lVar2 != 0) {
      puVar5 = (ulonglong *)(lVar2 + 0x18);
      lVar2 = 4;
      do {
        local_38 = *param_2;
        uStack_30 = uStack_30 & 0xffffffff00000000;
        uStack_20 = uStack_30;
        local_28 = local_38;
        uVar3 = DataManager_IndexInsert
                          (param_1,(longlong)*(short *)(local_38 + 2) * 0x20 + 0xec8 + param_1,
                           *puVar5,&local_28);
        puVar5 = puVar5 + 1;
        lVar2 = lVar2 + -1;
      } while (lVar2 != 0);
      return CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    }
    goto LAB_7ff6ce7106b5;
  case 0xe:
    uStack_30 = (ulonglong)uStack_30._4_4_ << 0x20;
    uStack_20 = uStack_30;
    uVar3 = DataManager_IndexInsert
                      (param_1,(longlong)*(short *)(lVar2 + 2) * 0x20 + 0xec8 + param_1,
                       *(ulonglong *)(lVar2 + 0x68),&local_28);
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  case 0x13:
    uVar4 = 0;
    puVar5 = (ulonglong *)(lVar2 + 0x68);
    do {
      if (*puVar5 != 0) {
        uStack_30 = CONCAT44(uStack_30._4_4_,uVar4);
        uStack_20 = uStack_30;
        local_38 = lVar2;
        local_28 = lVar2;
        uVar3 = DataManager_IndexInsert
                          (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0xec8 + param_1,
                           *puVar5,&local_28);
      }
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
    } while (uVar4 < 8);
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  case 0x18:
    uVar4 = 0;
    puVar5 = (ulonglong *)(lVar2 + 0x68);
    do {
      if (*puVar5 != 0) {
        uStack_30 = CONCAT44(uStack_30._4_4_,uVar4);
        uStack_20 = uStack_30;
        local_38 = lVar2;
        local_28 = lVar2;
        uVar3 = DataManager_IndexInsert
                          (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0xec8 + param_1,
                           *puVar5,&local_28);
      }
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
    } while (uVar4 < 8);
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  case 0x19:
    uVar4 = 0;
    puVar5 = (ulonglong *)(lVar2 + 0x68);
    do {
      if (*puVar5 != 0) {
        uStack_30 = CONCAT44(uStack_30._4_4_,uVar4);
        uStack_20 = uStack_30;
        local_38 = lVar2;
        local_28 = lVar2;
        uVar3 = DataManager_IndexInsert
                          (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0xec8 + param_1,
                           *puVar5,&local_28);
      }
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
    } while (uVar4 < 8);
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  case 0x1a:
    uVar4 = 0;
    puVar5 = (ulonglong *)(lVar2 + 0x68);
    do {
      if (*puVar5 != 0) {
        uStack_30 = CONCAT44(uStack_30._4_4_,uVar4);
        uStack_20 = uStack_30;
        local_38 = lVar2;
        local_28 = lVar2;
        uVar3 = DataManager_IndexInsert
                          (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0xec8 + param_1,
                           *puVar5,&local_28);
      }
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
    } while (uVar4 < 8);
    goto LAB_7ff6ce7106b5;
  case 0x20:
    uVar4 = 0;
    puVar5 = (ulonglong *)(lVar2 + 0x68);
    do {
      if (*puVar5 != 0) {
        uStack_30 = CONCAT44(uStack_30._4_4_,uVar4);
        uStack_20 = uStack_30;
        local_38 = lVar2;
        local_28 = lVar2;
        uVar3 = DataManager_IndexInsert
                          (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0xec8 + param_1,
                           *puVar5,&local_28);
      }
      uVar4 = uVar4 + 1;
      puVar5 = puVar5 + 1;
    } while (uVar4 < 8);
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
    break;
  case 0x36:
    lVar1 = (**(code **)(**(longlong **)(DAT_7ff6ce7b77c8 + 0x620) + 0x70))
                      (*(longlong **)(DAT_7ff6ce7b77c8 + 0x620),*(undefined8 *)(lVar2 + 0x68));
    uVar3 = 0;
    if (lVar1 != 0) {
      uVar4 = 0;
      puVar5 = (ulonglong *)(lVar1 + 0x10);
      do {
        if (*puVar5 != 0) {
          uStack_30 = CONCAT44(uStack_30._4_4_,uVar4);
          uStack_20 = uStack_30;
          local_38 = lVar2;
          local_28 = lVar2;
          lVar1 = DataManager_IndexInsert
                            (param_1,(longlong)*(short *)(*param_2 + 2) * 0x20 + 0xec8 + param_1,
                             *puVar5,&local_28);
        }
        uVar4 = uVar4 + 1;
        puVar5 = puVar5 + 1;
      } while (uVar4 < 8);
      return CONCAT71((int7)((ulonglong)lVar1 >> 8),1);
    }
LAB_7ff6ce7106b5:
    uVar3 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
  }
  return uVar3;
}



// ===== sub_10750  DataManager_IndexInsert  size=401 =====

void DataManager_IndexInsert(longlong param_1,longlong param_2,ulonglong param_3,longlong *param_4)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  bool bVar8;
  undefined8 local_res8;
  ulonglong local_28;
  longlong local_20;
  longlong local_18;
  
  local_20 = *param_4;
  lVar5 = (longlong)*(short *)(local_20 + 2) * 0x20;
  puVar7 = *(undefined8 **)(lVar5 + 0xed0 + param_1);
  cVar1 = *(char *)((longlong)puVar7[1] + 0x31);
  puVar3 = puVar7;
  puVar2 = (undefined8 *)puVar7[1];
  while (cVar1 == '\0') {
    if ((ulonglong)puVar2[3] < param_3) {
      puVar6 = (undefined8 *)puVar2[2];
      puVar2 = puVar3;
    }
    else {
      if ((*(char *)((longlong)puVar7 + 0x31) != '\0') && (param_3 < (ulonglong)puVar2[3])) {
        puVar7 = puVar2;
      }
      puVar6 = (undefined8 *)*puVar2;
    }
    puVar3 = puVar2;
    puVar2 = puVar6;
    cVar1 = *(char *)((longlong)puVar6 + 0x31);
  }
  if (*(char *)((longlong)puVar7 + 0x31) == '\0') {
    puVar2 = (undefined8 *)*puVar7;
  }
  else {
    puVar2 = *(undefined8 **)(*(longlong *)(lVar5 + 0xed0 + param_1) + 8);
  }
  cVar1 = *(char *)((longlong)puVar2 + 0x31);
  while (cVar1 == '\0') {
    if (param_3 < (ulonglong)puVar2[3]) {
      puVar6 = (undefined8 *)*puVar2;
      puVar7 = puVar2;
    }
    else {
      puVar6 = (undefined8 *)puVar2[2];
    }
    puVar2 = puVar6;
    cVar1 = *(char *)((longlong)puVar6 + 0x31);
  }
  if (puVar3 != puVar7) {
    do {
      if ((*(longlong *)(local_20 + 8) == *(longlong *)(puVar3[4] + 8)) &&
         ((int)param_4[1] == *(int *)(puVar3 + 5))) {
        return;
      }
      if (*(char *)((longlong)puVar3 + 0x31) == '\0') {
        puVar2 = (undefined8 *)puVar3[2];
        if (*(char *)((longlong)puVar2 + 0x31) == '\0') {
          cVar1 = *(char *)((longlong)*puVar2 + 0x31);
          puVar3 = puVar2;
          puVar2 = (undefined8 *)*puVar2;
          while (cVar1 == '\0') {
            cVar1 = *(char *)((longlong)*puVar2 + 0x31);
            puVar3 = puVar2;
            puVar2 = (undefined8 *)*puVar2;
          }
        }
        else {
          cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
          puVar6 = (undefined8 *)puVar3[1];
          puVar2 = puVar3;
          while ((puVar3 = puVar6, cVar1 == '\0' && (puVar2 == (undefined8 *)puVar3[2]))) {
            cVar1 = *(char *)((longlong)puVar3[1] + 0x31);
            puVar6 = (undefined8 *)puVar3[1];
            puVar2 = puVar3;
          }
        }
      }
    } while (puVar3 != puVar7);
  }
  local_18 = param_4[1];
  local_28 = param_3;
  plVar4 = MapNode2_Ctor(param_2,&local_28);
  puVar7 = *(undefined8 **)(param_2 + 8);
  bVar8 = true;
  if (*(char *)((longlong)puVar7[1] + 0x31) == '\0') {
    puVar3 = (undefined8 *)puVar7[1];
    do {
      puVar7 = puVar3;
      bVar8 = (ulonglong)plVar4[3] < (ulonglong)puVar7[3];
      if (bVar8) {
        puVar3 = (undefined8 *)*puVar7;
      }
      else {
        puVar3 = (undefined8 *)puVar7[2];
      }
    } while (*(char *)((longlong)puVar3 + 0x31) == '\0');
  }
  MapZero_Insert(param_2,&local_res8,bVar8,puVar7,plVar4);
  return;
}



// ===== sub_108F0  DataManager_IndexInsertRanges  size=701 =====

void DataManager_IndexInsertRanges
               (longlong param_1,longlong param_2,longlong param_3,int *param_4,char *param_5,
               char param_6,char param_7)

{
  char cVar1;
  int iVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  longlong local_38;
  
  local_38 = 8;
  do {
    iVar2 = *param_4;
    if (iVar2 != 0) {
      if (param_6 == '\0') {
        DataManager_IndexInsertRangeUnfiltered(param_1,param_2,param_3,iVar2);
        if (*param_5 != '\0') {
          puVar5 = *(undefined8 **)(param_1 + 0xe90);
          puVar6 = puVar5;
          if (*(char *)((longlong)puVar5[1] + 0x21) == '\0') {
            puVar3 = (undefined8 *)puVar5[1];
            do {
              if (*(int *)(puVar3 + 3) < *param_4) {
                puVar4 = (undefined8 *)puVar3[2];
              }
              else {
                if ((*(char *)((longlong)puVar6 + 0x21) != '\0') &&
                   (*param_4 < *(int *)(puVar3 + 3))) {
                  puVar6 = puVar3;
                }
                puVar4 = (undefined8 *)*puVar3;
                puVar5 = puVar3;
              }
              puVar3 = puVar4;
            } while (*(char *)((longlong)puVar4 + 0x21) == '\0');
          }
          if (*(char *)((longlong)puVar6 + 0x21) == '\0') {
            puVar3 = (undefined8 *)*puVar6;
          }
          else {
            puVar3 = *(undefined8 **)(*(longlong *)(param_1 + 0xe90) + 8);
          }
          if (*(char *)((longlong)puVar3 + 0x21) == '\0') {
            do {
              if (*param_4 < *(int *)(puVar3 + 3)) {
                puVar4 = (undefined8 *)*puVar3;
                puVar6 = puVar3;
              }
              else {
                puVar4 = (undefined8 *)puVar3[2];
              }
              puVar3 = puVar4;
            } while (*(char *)((longlong)puVar4 + 0x21) == '\0');
          }
          while (puVar5 != puVar6) {
            DataManager_IndexInsertRangeUnfiltered
                      (param_1,param_2,param_3,*(int *)((longlong)puVar5 + 0x1c));
            if (*(char *)((longlong)puVar5 + 0x21) == '\0') {
              puVar3 = (undefined8 *)puVar5[2];
              if (*(char *)((longlong)puVar3 + 0x21) == '\0') {
                cVar1 = *(char *)((longlong)*puVar3 + 0x21);
                puVar5 = puVar3;
                puVar3 = (undefined8 *)*puVar3;
                while (cVar1 == '\0') {
                  cVar1 = *(char *)((longlong)*puVar3 + 0x21);
                  puVar5 = puVar3;
                  puVar3 = (undefined8 *)*puVar3;
                }
              }
              else {
                cVar1 = *(char *)((longlong)puVar5[1] + 0x21);
                puVar4 = (undefined8 *)puVar5[1];
                puVar3 = puVar5;
                while ((puVar5 = puVar4, cVar1 == '\0' && (puVar3 == (undefined8 *)puVar5[2]))) {
                  cVar1 = *(char *)((longlong)puVar5[1] + 0x21);
                  puVar4 = (undefined8 *)puVar5[1];
                  puVar3 = puVar5;
                }
              }
            }
          }
        }
      }
      else {
        DataManager_IndexInsertRangeFiltered(param_1,param_2,param_3,iVar2,param_6,param_7);
        if (*param_5 != '\0') {
          puVar5 = *(undefined8 **)(param_1 + 0xe90);
          puVar6 = puVar5;
          if (*(char *)((longlong)puVar5[1] + 0x21) == '\0') {
            puVar3 = (undefined8 *)puVar5[1];
            do {
              if (*(int *)(puVar3 + 3) < *param_4) {
                puVar4 = (undefined8 *)puVar3[2];
              }
              else {
                if ((*(char *)((longlong)puVar6 + 0x21) != '\0') &&
                   (*param_4 < *(int *)(puVar3 + 3))) {
                  puVar6 = puVar3;
                }
                puVar4 = (undefined8 *)*puVar3;
                puVar5 = puVar3;
              }
              puVar3 = puVar4;
            } while (*(char *)((longlong)puVar4 + 0x21) == '\0');
          }
          if (*(char *)((longlong)puVar6 + 0x21) == '\0') {
            puVar3 = (undefined8 *)*puVar6;
          }
          else {
            puVar3 = *(undefined8 **)(*(longlong *)(param_1 + 0xe90) + 8);
          }
          if (*(char *)((longlong)puVar3 + 0x21) == '\0') {
            do {
              if (*param_4 < *(int *)(puVar3 + 3)) {
                puVar4 = (undefined8 *)*puVar3;
                puVar6 = puVar3;
              }
              else {
                puVar4 = (undefined8 *)puVar3[2];
              }
              puVar3 = puVar4;
            } while (*(char *)((longlong)puVar4 + 0x21) == '\0');
          }
          while (puVar5 != puVar6) {
            DataManager_IndexInsertRangeFiltered
                      (param_1,param_2,param_3,*(int *)((longlong)puVar5 + 0x1c),param_6,param_7);
            if (*(char *)((longlong)puVar5 + 0x21) == '\0') {
              puVar3 = (undefined8 *)puVar5[2];
              if (*(char *)((longlong)puVar3 + 0x21) == '\0') {
                cVar1 = *(char *)((longlong)*puVar3 + 0x21);
                puVar5 = puVar3;
                puVar3 = (undefined8 *)*puVar3;
                while (cVar1 == '\0') {
                  cVar1 = *(char *)((longlong)*puVar3 + 0x21);
                  puVar5 = puVar3;
                  puVar3 = (undefined8 *)*puVar3;
                }
              }
              else {
                cVar1 = *(char *)((longlong)puVar5[1] + 0x21);
                puVar4 = (undefined8 *)puVar5[1];
                puVar3 = puVar5;
                while ((puVar5 = puVar4, cVar1 == '\0' && (puVar3 == (undefined8 *)puVar5[2]))) {
                  cVar1 = *(char *)((longlong)puVar5[1] + 0x21);
                  puVar4 = (undefined8 *)puVar5[1];
                  puVar3 = puVar5;
                }
              }
            }
          }
        }
      }
    }
    param_5 = param_5 + 1;
    param_4 = param_4 + 1;
    local_38 = local_38 + -1;
  } while (local_38 != 0);
  return;
}



// ===== sub_10BB0  DataManager_IndexInsertRangeUnfiltered  size=319 =====

void DataManager_IndexInsertRangeUnfiltered
               (longlong param_1,longlong param_2,longlong param_3,int param_4)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  uint uStack_2c;
  longlong local_28;
  longlong lStack_20;
  
  puVar5 = *(undefined8 **)(param_1 + 0xeb0);
  cVar1 = *(char *)((longlong)puVar5[1] + 0x29);
  puVar2 = puVar5;
  puVar4 = (undefined8 *)puVar5[1];
  while (cVar1 == '\0') {
    if (*(int *)(puVar4 + 3) < param_4) {
      puVar3 = (undefined8 *)puVar4[2];
      puVar4 = puVar2;
    }
    else {
      if ((*(char *)((longlong)puVar5 + 0x29) != '\0') && (param_4 < *(int *)(puVar4 + 3))) {
        puVar5 = puVar4;
      }
      puVar3 = (undefined8 *)*puVar4;
    }
    puVar2 = puVar4;
    puVar4 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x29);
  }
  if (*(char *)((longlong)puVar5 + 0x29) == '\0') {
    puVar4 = (undefined8 *)*puVar5;
  }
  else {
    puVar4 = *(undefined8 **)(*(longlong *)(param_1 + 0xeb0) + 8);
  }
  cVar1 = *(char *)((longlong)puVar4 + 0x29);
  while (cVar1 == '\0') {
    if (param_4 < *(int *)(puVar4 + 3)) {
      puVar3 = (undefined8 *)*puVar4;
      puVar5 = puVar4;
    }
    else {
      puVar3 = (undefined8 *)puVar4[2];
    }
    puVar4 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x29);
  }
  while (puVar2 != puVar5) {
    lStack_20 = (ulonglong)uStack_2c << 0x20;
    local_28 = param_3;
    DataManager_IndexInsert(param_1,param_2,*(ulonglong *)(puVar2[4] + 8),&local_28);
    if (*(char *)((longlong)puVar2 + 0x29) == '\0') {
      puVar4 = (undefined8 *)puVar2[2];
      if (*(char *)((longlong)puVar4 + 0x29) == '\0') {
        cVar1 = *(char *)((longlong)*puVar4 + 0x29);
        puVar2 = puVar4;
        puVar4 = (undefined8 *)*puVar4;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar4 + 0x29);
          puVar2 = puVar4;
          puVar4 = (undefined8 *)*puVar4;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar2[1] + 0x29);
        puVar3 = (undefined8 *)puVar2[1];
        puVar4 = puVar2;
        while ((puVar2 = puVar3, cVar1 == '\0' && (puVar4 == (undefined8 *)puVar2[2]))) {
          cVar1 = *(char *)((longlong)puVar2[1] + 0x29);
          puVar3 = (undefined8 *)puVar2[1];
          puVar4 = puVar2;
        }
      }
    }
  }
  return;
}



// ===== sub_10CF0  DataManager_IndexInsertRangeFiltered  size=358 =====

void DataManager_IndexInsertRangeFiltered
               (longlong param_1,longlong param_2,longlong param_3,int param_4,char param_5,
               char param_6)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  uint uStack_3c;
  longlong local_38;
  longlong lStack_30;
  
  puVar5 = *(undefined8 **)(param_1 + 0xeb0);
  cVar1 = *(char *)((longlong)puVar5[1] + 0x29);
  puVar4 = puVar5;
  puVar3 = (undefined8 *)puVar5[1];
  while (cVar1 == '\0') {
    if (*(int *)(puVar3 + 3) < param_4) {
      puVar2 = (undefined8 *)puVar3[2];
      puVar3 = puVar4;
    }
    else {
      if ((*(char *)((longlong)puVar5 + 0x29) != '\0') && (param_4 < *(int *)(puVar3 + 3))) {
        puVar5 = puVar3;
      }
      puVar2 = (undefined8 *)*puVar3;
    }
    puVar4 = puVar3;
    puVar3 = puVar2;
    cVar1 = *(char *)((longlong)puVar2 + 0x29);
  }
  if (*(char *)((longlong)puVar5 + 0x29) == '\0') {
    puVar3 = (undefined8 *)*puVar5;
  }
  else {
    puVar3 = *(undefined8 **)(*(longlong *)(param_1 + 0xeb0) + 8);
  }
  cVar1 = *(char *)((longlong)puVar3 + 0x29);
  while (cVar1 == '\0') {
    if (param_4 < *(int *)(puVar3 + 3)) {
      puVar2 = (undefined8 *)*puVar3;
      puVar5 = puVar3;
    }
    else {
      puVar2 = (undefined8 *)puVar3[2];
    }
    puVar3 = puVar2;
    cVar1 = *(char *)((longlong)puVar2 + 0x29);
  }
  if (puVar4 != puVar5) {
    do {
      if (param_6 <= *(char *)((longlong)param_5 + 0xf + puVar4[4])) {
        lStack_30 = (ulonglong)uStack_3c << 0x20;
        local_38 = param_3;
        DataManager_IndexInsert(param_1,param_2,*(ulonglong *)(puVar4[4] + 8),&local_38);
      }
      if (*(char *)((longlong)puVar4 + 0x29) == '\0') {
        puVar3 = (undefined8 *)puVar4[2];
        if (*(char *)((longlong)puVar3 + 0x29) == '\0') {
          cVar1 = *(char *)((longlong)*puVar3 + 0x29);
          puVar4 = puVar3;
          puVar3 = (undefined8 *)*puVar3;
          while (cVar1 == '\0') {
            cVar1 = *(char *)((longlong)*puVar3 + 0x29);
            puVar4 = puVar3;
            puVar3 = (undefined8 *)*puVar3;
          }
        }
        else {
          cVar1 = *(char *)((longlong)puVar4[1] + 0x29);
          puVar2 = (undefined8 *)puVar4[1];
          puVar3 = puVar4;
          while ((puVar4 = puVar2, cVar1 == '\0' && (puVar3 == (undefined8 *)puVar4[2]))) {
            cVar1 = *(char *)((longlong)puVar4[1] + 0x29);
            puVar2 = (undefined8 *)puVar4[1];
            puVar3 = puVar4;
          }
        }
      }
    } while (puVar4 != puVar5);
  }
  return;
}



// ===== sub_10E60  MapNodeAllocator_Ctor  size=95 =====

longlong MapNodeAllocator_Ctor(longlong param_1)

{
  undefined8 uVar1;
  
  *(undefined8 *)(param_1 + 0x10) = 0;
  uVar1 = (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                    (DAT_7ff6ce7b7428,0x38,
                     L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                    );
  *(undefined8 *)(param_1 + 8) = uVar1;
  *(undefined8 *)uVar1 = uVar1;
  *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
  *(longlong *)(*(longlong *)(param_1 + 8) + 0x10) = *(longlong *)(param_1 + 8);
  *(undefined1 *)(*(longlong *)(param_1 + 8) + 0x30) = 1;
  *(undefined1 *)(*(longlong *)(param_1 + 8) + 0x31) = 1;
  return param_1;
}



// ===== sub_10EC0  MapZero_DestroyRange  size=218 =====

undefined8 *
MapZero_DestroyRange(longlong param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 local_res8;
  longlong *local_res18;
  
  if ((param_3 == (longlong *)**(longlong **)(param_1 + 8)) &&
     (param_4 == *(longlong **)(param_1 + 8))) {
    MapZero_Clear(param_1);
    *param_2 = **(undefined8 **)(param_1 + 8);
    return param_2;
  }
  while (param_3 != param_4) {
    local_res18 = param_3;
    if (*(char *)((longlong)param_3 + 0x31) == '\0') {
      local_res18 = (longlong *)param_3[2];
      if (*(char *)((longlong)local_res18 + 0x31) == '\0') {
        cVar1 = *(char *)(*local_res18 + 0x31);
        plVar2 = (longlong *)*local_res18;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar2 + 0x31);
          local_res18 = plVar2;
          plVar2 = (longlong *)*plVar2;
        }
      }
      else {
        cVar1 = *(char *)(param_3[1] + 0x31);
        plVar3 = (longlong *)param_3[1];
        plVar2 = param_3;
        while ((local_res18 = plVar3, cVar1 == '\0' && (plVar2 == (longlong *)local_res18[2]))) {
          cVar1 = *(char *)(local_res18[1] + 0x31);
          plVar3 = (longlong *)local_res18[1];
          plVar2 = local_res18;
        }
      }
    }
    MapZero_Erase(param_1,&local_res8,param_3);
    param_3 = local_res18;
  }
  *param_2 = param_3;
  return param_2;
}



// ===== sub_10FA0  MapOne_DestroyRange  size=218 =====

undefined8 *
MapOne_DestroyRange(longlong param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 local_res8;
  longlong *local_res18;
  
  if ((param_3 == (longlong *)**(longlong **)(param_1 + 8)) &&
     (param_4 == *(longlong **)(param_1 + 8))) {
    MapOne_Clear(param_1);
    *param_2 = **(undefined8 **)(param_1 + 8);
    return param_2;
  }
  while (param_3 != param_4) {
    local_res18 = param_3;
    if (*(char *)((longlong)param_3 + 0x21) == '\0') {
      local_res18 = (longlong *)param_3[2];
      if (*(char *)((longlong)local_res18 + 0x21) == '\0') {
        cVar1 = *(char *)(*local_res18 + 0x21);
        plVar2 = (longlong *)*local_res18;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar2 + 0x21);
          local_res18 = plVar2;
          plVar2 = (longlong *)*plVar2;
        }
      }
      else {
        cVar1 = *(char *)(param_3[1] + 0x21);
        plVar3 = (longlong *)param_3[1];
        plVar2 = param_3;
        while ((local_res18 = plVar3, cVar1 == '\0' && (plVar2 == (longlong *)local_res18[2]))) {
          cVar1 = *(char *)(local_res18[1] + 0x21);
          plVar3 = (longlong *)local_res18[1];
          plVar2 = local_res18;
        }
      }
    }
    MapOne_Erase(param_1,&local_res8,param_3);
    param_3 = local_res18;
  }
  *param_2 = param_3;
  return param_2;
}



// ===== sub_11080  MapZero_Erase  size=879 =====

undefined8 * MapZero_Erase(longlong param_1,undefined8 *param_2,longlong *param_3)

{
  char cVar1;
  longlong lVar2;
  code *pcVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong *plVar10;
  
  if (*(char *)((longlong)param_3 + 0x31) != '\0') {
    std::_Xout_of_range("invalid map/set<T> iterator");
    pcVar3 = (code *)swi(3);
    puVar5 = (undefined8 *)(*pcVar3)();
    return puVar5;
  }
  plVar8 = (longlong *)param_3[2];
  plVar9 = param_3 + 2;
  if (*(char *)((longlong)plVar8 + 0x31) == '\0') {
    cVar1 = *(char *)(*plVar8 + 0x31);
    plVar7 = (longlong *)*plVar8;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar7 + 0x31);
      plVar8 = plVar7;
      plVar7 = (longlong *)*plVar7;
    }
  }
  else {
    cVar1 = *(char *)(param_3[1] + 0x31);
    plVar10 = (longlong *)param_3[1];
    plVar7 = param_3;
    while ((plVar8 = plVar10, cVar1 == '\0' && (plVar7 == (longlong *)plVar8[2]))) {
      cVar1 = *(char *)(plVar8[1] + 0x31);
      plVar10 = (longlong *)plVar8[1];
      plVar7 = plVar8;
    }
  }
  plVar7 = (longlong *)*param_3;
  if (*(char *)((longlong)plVar7 + 0x31) == '\0') {
    if (*(char *)(*plVar9 + 0x31) == '\0') {
      plVar10 = (longlong *)plVar8[2];
      if (plVar8 != param_3) {
        plVar7[1] = (longlong)plVar8;
        *plVar8 = *param_3;
        if (plVar8 == (longlong *)*plVar9) {
          plVar7 = plVar8;
        }
        else {
          plVar7 = (longlong *)plVar8[1];
          if (*(char *)((longlong)plVar10 + 0x31) == '\0') {
            plVar10[1] = (longlong)plVar7;
          }
          *plVar7 = (longlong)plVar10;
          plVar8[2] = *plVar9;
          *(longlong **)(*plVar9 + 8) = plVar8;
        }
        if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        }
        else {
          plVar9 = (longlong *)param_3[1];
          if ((longlong *)*plVar9 == param_3) {
            *plVar9 = (longlong)plVar8;
          }
          else {
            plVar9[2] = (longlong)plVar8;
          }
        }
        plVar8[1] = param_3[1];
        lVar2 = plVar8[6];
        *(char *)(plVar8 + 6) = (char)param_3[6];
        *(char *)(param_3 + 6) = (char)lVar2;
        goto LAB_7ff6ce71124f;
      }
    }
    else {
      plVar10 = plVar7;
    }
  }
  else {
    plVar10 = (longlong *)*plVar9;
  }
  plVar7 = (longlong *)param_3[1];
  if (*(char *)((longlong)plVar10 + 0x31) == '\0') {
    plVar10[1] = (longlong)plVar7;
  }
  if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
    *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar10;
  }
  else if ((longlong *)*plVar7 == param_3) {
    *plVar7 = (longlong)plVar10;
  }
  else {
    plVar7[2] = (longlong)plVar10;
  }
  if ((longlong *)**(longlong **)(param_1 + 8) == param_3) {
    if (*(char *)((longlong)plVar10 + 0x31) == '\0') {
      cVar1 = *(char *)(*plVar10 + 0x31);
      plVar9 = (longlong *)*plVar10;
      plVar6 = plVar10;
      while (plVar4 = plVar9, cVar1 == '\0') {
        plVar9 = (longlong *)*plVar4;
        cVar1 = *(char *)((longlong)plVar9 + 0x31);
        plVar6 = plVar4;
      }
    }
    else {
      plVar6 = plVar7;
    }
    **(longlong **)(param_1 + 8) = (longlong)plVar6;
  }
  lVar2 = *(longlong *)(param_1 + 8);
  if (*(longlong **)(lVar2 + 0x10) == param_3) {
    if (*(char *)((longlong)plVar10 + 0x31) == '\0') {
      cVar1 = *(char *)(plVar10[2] + 0x31);
      plVar9 = (longlong *)plVar10[2];
      plVar6 = plVar10;
      while (plVar4 = plVar9, cVar1 == '\0') {
        plVar9 = (longlong *)plVar4[2];
        cVar1 = *(char *)((longlong)plVar9 + 0x31);
        plVar6 = plVar4;
      }
      *(longlong **)(lVar2 + 0x10) = plVar6;
    }
    else {
      *(longlong **)(lVar2 + 0x10) = plVar7;
    }
  }
LAB_7ff6ce71124f:
  if ((char)param_3[6] == '\x01') {
    if (plVar10 != *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
      do {
        plVar9 = plVar7;
        if ((char)plVar10[6] != '\x01') break;
        plVar7 = (longlong *)*plVar9;
        if (plVar10 == plVar7) {
          plVar7 = (longlong *)plVar9[2];
          if ((char)plVar7[6] == '\0') {
            *(undefined1 *)(plVar7 + 6) = 1;
            *(undefined1 *)(plVar9 + 6) = 0;
            MapTree_RotateLeft(param_1,(longlong)plVar9);
            plVar7 = (longlong *)plVar9[2];
          }
          if (*(char *)((longlong)plVar7 + 0x31) == '\0') {
            if ((*(char *)(*plVar7 + 0x30) != '\x01') || (*(char *)(plVar7[2] + 0x30) != '\x01')) {
              if (*(char *)(plVar7[2] + 0x30) == '\x01') {
                *(undefined1 *)(*plVar7 + 0x30) = 1;
                *(undefined1 *)(plVar7 + 6) = 0;
                MapTree_RotateRight(param_1,plVar7);
                plVar7 = (longlong *)plVar9[2];
              }
              *(char *)(plVar7 + 6) = (char)plVar9[6];
              *(undefined1 *)(plVar9 + 6) = 1;
              *(undefined1 *)(plVar7[2] + 0x30) = 1;
              MapTree_RotateLeft(param_1,(longlong)plVar9);
              break;
            }
LAB_7ff6ce711340:
            *(undefined1 *)(plVar7 + 6) = 0;
          }
        }
        else {
          if ((char)plVar7[6] == '\0') {
            *(undefined1 *)(plVar7 + 6) = 1;
            *(undefined1 *)(plVar9 + 6) = 0;
            MapTree_RotateRight(param_1,plVar9);
            plVar7 = (longlong *)*plVar9;
          }
          if (*(char *)((longlong)plVar7 + 0x31) == '\0') {
            if ((*(char *)(plVar7[2] + 0x30) == '\x01') && (*(char *)(*plVar7 + 0x30) == '\x01'))
            goto LAB_7ff6ce711340;
            if (*(char *)(*plVar7 + 0x30) == '\x01') {
              *(undefined1 *)(plVar7[2] + 0x30) = 1;
              *(undefined1 *)(plVar7 + 6) = 0;
              MapTree_RotateLeft(param_1,(longlong)plVar7);
              plVar7 = (longlong *)*plVar9;
            }
            *(char *)(plVar7 + 6) = (char)plVar9[6];
            *(undefined1 *)(plVar9 + 6) = 1;
            *(undefined1 *)(*plVar7 + 0x30) = 1;
            MapTree_RotateRight(param_1,plVar9);
            break;
          }
        }
        plVar7 = (longlong *)plVar9[1];
        plVar10 = plVar9;
      } while (plVar9 != *(longlong **)(*(longlong *)(param_1 + 8) + 8));
    }
    *(undefined1 *)(plVar10 + 6) = 1;
  }
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,param_3,
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
  if (*(longlong *)(param_1 + 0x10) != 0) {
    *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
  }
  *param_2 = plVar8;
  return param_2;
}



// ===== sub_113F0  MapZero_Clear  size=135 =====

void MapZero_Clear(longlong param_1)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  plVar2 = *(longlong **)(*(longlong *)(param_1 + 8) + 8);
  cVar1 = *(char *)((longlong)plVar2 + 0x31);
  while (cVar1 == '\0') {
    MapTwo_Clear(param_1,(longlong *)plVar2[2]);
    plVar3 = (longlong *)*plVar2;
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,plVar2,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    plVar2 = plVar3;
    cVar1 = *(char *)((longlong)plVar3 + 0x31);
  }
  *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
  *(undefined8 *)*(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_1 + 8);
  *(longlong *)(*(longlong *)(param_1 + 8) + 0x10) = *(longlong *)(param_1 + 8);
  *(undefined8 *)(param_1 + 0x10) = 0;
  return;
}



// ===== sub_11480  MapOne_Erase  size=879 =====

undefined8 * MapOne_Erase(longlong param_1,undefined8 *param_2,longlong *param_3)

{
  char cVar1;
  longlong lVar2;
  code *pcVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong *plVar10;
  
  if (*(char *)((longlong)param_3 + 0x21) != '\0') {
    std::_Xout_of_range("invalid map/set<T> iterator");
    pcVar3 = (code *)swi(3);
    puVar5 = (undefined8 *)(*pcVar3)();
    return puVar5;
  }
  plVar8 = (longlong *)param_3[2];
  plVar9 = param_3 + 2;
  if (*(char *)((longlong)plVar8 + 0x21) == '\0') {
    cVar1 = *(char *)(*plVar8 + 0x21);
    plVar7 = (longlong *)*plVar8;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar7 + 0x21);
      plVar8 = plVar7;
      plVar7 = (longlong *)*plVar7;
    }
  }
  else {
    cVar1 = *(char *)(param_3[1] + 0x21);
    plVar10 = (longlong *)param_3[1];
    plVar7 = param_3;
    while ((plVar8 = plVar10, cVar1 == '\0' && (plVar7 == (longlong *)plVar8[2]))) {
      cVar1 = *(char *)(plVar8[1] + 0x21);
      plVar10 = (longlong *)plVar8[1];
      plVar7 = plVar8;
    }
  }
  plVar7 = (longlong *)*param_3;
  if (*(char *)((longlong)plVar7 + 0x21) == '\0') {
    if (*(char *)(*plVar9 + 0x21) == '\0') {
      plVar10 = (longlong *)plVar8[2];
      if (plVar8 != param_3) {
        plVar7[1] = (longlong)plVar8;
        *plVar8 = *param_3;
        if (plVar8 == (longlong *)*plVar9) {
          plVar7 = plVar8;
        }
        else {
          plVar7 = (longlong *)plVar8[1];
          if (*(char *)((longlong)plVar10 + 0x21) == '\0') {
            plVar10[1] = (longlong)plVar7;
          }
          *plVar7 = (longlong)plVar10;
          plVar8[2] = *plVar9;
          *(longlong **)(*plVar9 + 8) = plVar8;
        }
        if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        }
        else {
          plVar9 = (longlong *)param_3[1];
          if ((longlong *)*plVar9 == param_3) {
            *plVar9 = (longlong)plVar8;
          }
          else {
            plVar9[2] = (longlong)plVar8;
          }
        }
        plVar8[1] = param_3[1];
        lVar2 = plVar8[4];
        *(char *)(plVar8 + 4) = (char)param_3[4];
        *(char *)(param_3 + 4) = (char)lVar2;
        goto LAB_7ff6ce71164f;
      }
    }
    else {
      plVar10 = plVar7;
    }
  }
  else {
    plVar10 = (longlong *)*plVar9;
  }
  plVar7 = (longlong *)param_3[1];
  if (*(char *)((longlong)plVar10 + 0x21) == '\0') {
    plVar10[1] = (longlong)plVar7;
  }
  if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
    *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar10;
  }
  else if ((longlong *)*plVar7 == param_3) {
    *plVar7 = (longlong)plVar10;
  }
  else {
    plVar7[2] = (longlong)plVar10;
  }
  if ((longlong *)**(longlong **)(param_1 + 8) == param_3) {
    if (*(char *)((longlong)plVar10 + 0x21) == '\0') {
      cVar1 = *(char *)(*plVar10 + 0x21);
      plVar9 = (longlong *)*plVar10;
      plVar6 = plVar10;
      while (plVar4 = plVar9, cVar1 == '\0') {
        plVar9 = (longlong *)*plVar4;
        cVar1 = *(char *)((longlong)plVar9 + 0x21);
        plVar6 = plVar4;
      }
    }
    else {
      plVar6 = plVar7;
    }
    **(longlong **)(param_1 + 8) = (longlong)plVar6;
  }
  lVar2 = *(longlong *)(param_1 + 8);
  if (*(longlong **)(lVar2 + 0x10) == param_3) {
    if (*(char *)((longlong)plVar10 + 0x21) == '\0') {
      cVar1 = *(char *)(plVar10[2] + 0x21);
      plVar9 = (longlong *)plVar10[2];
      plVar6 = plVar10;
      while (plVar4 = plVar9, cVar1 == '\0') {
        plVar9 = (longlong *)plVar4[2];
        cVar1 = *(char *)((longlong)plVar9 + 0x21);
        plVar6 = plVar4;
      }
      *(longlong **)(lVar2 + 0x10) = plVar6;
    }
    else {
      *(longlong **)(lVar2 + 0x10) = plVar7;
    }
  }
LAB_7ff6ce71164f:
  if ((char)param_3[4] == '\x01') {
    if (plVar10 != *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
      do {
        plVar9 = plVar7;
        if ((char)plVar10[4] != '\x01') break;
        plVar7 = (longlong *)*plVar9;
        if (plVar10 == plVar7) {
          plVar7 = (longlong *)plVar9[2];
          if ((char)plVar7[4] == '\0') {
            *(undefined1 *)(plVar7 + 4) = 1;
            *(undefined1 *)(plVar9 + 4) = 0;
            MapTree_RotateLeft2(param_1,(longlong)plVar9);
            plVar7 = (longlong *)plVar9[2];
          }
          if (*(char *)((longlong)plVar7 + 0x21) == '\0') {
            if ((*(char *)(*plVar7 + 0x20) != '\x01') || (*(char *)(plVar7[2] + 0x20) != '\x01')) {
              if (*(char *)(plVar7[2] + 0x20) == '\x01') {
                *(undefined1 *)(*plVar7 + 0x20) = 1;
                *(undefined1 *)(plVar7 + 4) = 0;
                MapTree_RotateRight2(param_1,plVar7);
                plVar7 = (longlong *)plVar9[2];
              }
              *(char *)(plVar7 + 4) = (char)plVar9[4];
              *(undefined1 *)(plVar9 + 4) = 1;
              *(undefined1 *)(plVar7[2] + 0x20) = 1;
              MapTree_RotateLeft2(param_1,(longlong)plVar9);
              break;
            }
LAB_7ff6ce711740:
            *(undefined1 *)(plVar7 + 4) = 0;
          }
        }
        else {
          if ((char)plVar7[4] == '\0') {
            *(undefined1 *)(plVar7 + 4) = 1;
            *(undefined1 *)(plVar9 + 4) = 0;
            MapTree_RotateRight2(param_1,plVar9);
            plVar7 = (longlong *)*plVar9;
          }
          if (*(char *)((longlong)plVar7 + 0x21) == '\0') {
            if ((*(char *)(plVar7[2] + 0x20) == '\x01') && (*(char *)(*plVar7 + 0x20) == '\x01'))
            goto LAB_7ff6ce711740;
            if (*(char *)(*plVar7 + 0x20) == '\x01') {
              *(undefined1 *)(plVar7[2] + 0x20) = 1;
              *(undefined1 *)(plVar7 + 4) = 0;
              MapTree_RotateLeft2(param_1,(longlong)plVar7);
              plVar7 = (longlong *)*plVar9;
            }
            *(char *)(plVar7 + 4) = (char)plVar9[4];
            *(undefined1 *)(plVar9 + 4) = 1;
            *(undefined1 *)(*plVar7 + 0x20) = 1;
            MapTree_RotateRight2(param_1,plVar9);
            break;
          }
        }
        plVar7 = (longlong *)plVar9[1];
        plVar10 = plVar9;
      } while (plVar9 != *(longlong **)(*(longlong *)(param_1 + 8) + 8));
    }
    *(undefined1 *)(plVar10 + 4) = 1;
  }
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,param_3,
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
  if (*(longlong *)(param_1 + 0x10) != 0) {
    *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
  }
  *param_2 = plVar8;
  return param_2;
}



// ===== sub_117F0  MapOne_Clear  size=135 =====

void MapOne_Clear(longlong param_1)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  plVar2 = *(longlong **)(*(longlong *)(param_1 + 8) + 8);
  cVar1 = *(char *)((longlong)plVar2 + 0x21);
  while (cVar1 == '\0') {
    MapZero_DestroyRecursive(param_1,(longlong *)plVar2[2]);
    plVar3 = (longlong *)*plVar2;
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,plVar2,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    plVar2 = plVar3;
    cVar1 = *(char *)((longlong)plVar3 + 0x21);
  }
  *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
  *(undefined8 *)*(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_1 + 8);
  *(longlong *)(*(longlong *)(param_1 + 8) + 0x10) = *(longlong *)(param_1 + 8);
  *(undefined8 *)(param_1 + 0x10) = 0;
  return;
}



// ===== sub_11880  MapTwo_Erase  size=879 =====

undefined8 * MapTwo_Erase(longlong param_1,undefined8 *param_2,longlong *param_3)

{
  char cVar1;
  longlong lVar2;
  code *pcVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong *plVar10;
  
  if (*(char *)((longlong)param_3 + 0x29) != '\0') {
    std::_Xout_of_range("invalid map/set<T> iterator");
    pcVar3 = (code *)swi(3);
    puVar5 = (undefined8 *)(*pcVar3)();
    return puVar5;
  }
  plVar8 = (longlong *)param_3[2];
  plVar9 = param_3 + 2;
  if (*(char *)((longlong)plVar8 + 0x29) == '\0') {
    cVar1 = *(char *)(*plVar8 + 0x29);
    plVar7 = (longlong *)*plVar8;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar7 + 0x29);
      plVar8 = plVar7;
      plVar7 = (longlong *)*plVar7;
    }
  }
  else {
    cVar1 = *(char *)(param_3[1] + 0x29);
    plVar10 = (longlong *)param_3[1];
    plVar7 = param_3;
    while ((plVar8 = plVar10, cVar1 == '\0' && (plVar7 == (longlong *)plVar8[2]))) {
      cVar1 = *(char *)(plVar8[1] + 0x29);
      plVar10 = (longlong *)plVar8[1];
      plVar7 = plVar8;
    }
  }
  plVar7 = (longlong *)*param_3;
  if (*(char *)((longlong)plVar7 + 0x29) == '\0') {
    if (*(char *)(*plVar9 + 0x29) == '\0') {
      plVar10 = (longlong *)plVar8[2];
      if (plVar8 != param_3) {
        plVar7[1] = (longlong)plVar8;
        *plVar8 = *param_3;
        if (plVar8 == (longlong *)*plVar9) {
          plVar7 = plVar8;
        }
        else {
          plVar7 = (longlong *)plVar8[1];
          if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
            plVar10[1] = (longlong)plVar7;
          }
          *plVar7 = (longlong)plVar10;
          plVar8[2] = *plVar9;
          *(longlong **)(*plVar9 + 8) = plVar8;
        }
        if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        }
        else {
          plVar9 = (longlong *)param_3[1];
          if ((longlong *)*plVar9 == param_3) {
            *plVar9 = (longlong)plVar8;
          }
          else {
            plVar9[2] = (longlong)plVar8;
          }
        }
        plVar8[1] = param_3[1];
        lVar2 = plVar8[5];
        *(char *)(plVar8 + 5) = (char)param_3[5];
        *(char *)(param_3 + 5) = (char)lVar2;
        goto LAB_7ff6ce711a4f;
      }
    }
    else {
      plVar10 = plVar7;
    }
  }
  else {
    plVar10 = (longlong *)*plVar9;
  }
  plVar7 = (longlong *)param_3[1];
  if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
    plVar10[1] = (longlong)plVar7;
  }
  if (*(longlong **)(*(longlong *)(param_1 + 8) + 8) == param_3) {
    *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar10;
  }
  else if ((longlong *)*plVar7 == param_3) {
    *plVar7 = (longlong)plVar10;
  }
  else {
    plVar7[2] = (longlong)plVar10;
  }
  if ((longlong *)**(longlong **)(param_1 + 8) == param_3) {
    if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
      cVar1 = *(char *)(*plVar10 + 0x29);
      plVar9 = (longlong *)*plVar10;
      plVar6 = plVar10;
      while (plVar4 = plVar9, cVar1 == '\0') {
        plVar9 = (longlong *)*plVar4;
        cVar1 = *(char *)((longlong)plVar9 + 0x29);
        plVar6 = plVar4;
      }
    }
    else {
      plVar6 = plVar7;
    }
    **(longlong **)(param_1 + 8) = (longlong)plVar6;
  }
  lVar2 = *(longlong *)(param_1 + 8);
  if (*(longlong **)(lVar2 + 0x10) == param_3) {
    if (*(char *)((longlong)plVar10 + 0x29) == '\0') {
      cVar1 = *(char *)(plVar10[2] + 0x29);
      plVar9 = (longlong *)plVar10[2];
      plVar6 = plVar10;
      while (plVar4 = plVar9, cVar1 == '\0') {
        plVar9 = (longlong *)plVar4[2];
        cVar1 = *(char *)((longlong)plVar9 + 0x29);
        plVar6 = plVar4;
      }
      *(longlong **)(lVar2 + 0x10) = plVar6;
    }
    else {
      *(longlong **)(lVar2 + 0x10) = plVar7;
    }
  }
LAB_7ff6ce711a4f:
  if ((char)param_3[5] == '\x01') {
    if (plVar10 != *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
      do {
        plVar9 = plVar7;
        if ((char)plVar10[5] != '\x01') break;
        plVar7 = (longlong *)*plVar9;
        if (plVar10 == plVar7) {
          plVar7 = (longlong *)plVar9[2];
          if ((char)plVar7[5] == '\0') {
            *(undefined1 *)(plVar7 + 5) = 1;
            *(undefined1 *)(plVar9 + 5) = 0;
            RedBlackTree_RotateLeft(param_1,(longlong)plVar9);
            plVar7 = (longlong *)plVar9[2];
          }
          if (*(char *)((longlong)plVar7 + 0x29) == '\0') {
            if ((*(char *)(*plVar7 + 0x28) != '\x01') || (*(char *)(plVar7[2] + 0x28) != '\x01')) {
              if (*(char *)(plVar7[2] + 0x28) == '\x01') {
                *(undefined1 *)(*plVar7 + 0x28) = 1;
                *(undefined1 *)(plVar7 + 5) = 0;
                StdTreeRotateLeft(param_1,plVar7);
                plVar7 = (longlong *)plVar9[2];
              }
              *(char *)(plVar7 + 5) = (char)plVar9[5];
              *(undefined1 *)(plVar9 + 5) = 1;
              *(undefined1 *)(plVar7[2] + 0x28) = 1;
              RedBlackTree_RotateLeft(param_1,(longlong)plVar9);
              break;
            }
LAB_7ff6ce711b40:
            *(undefined1 *)(plVar7 + 5) = 0;
          }
        }
        else {
          if ((char)plVar7[5] == '\0') {
            *(undefined1 *)(plVar7 + 5) = 1;
            *(undefined1 *)(plVar9 + 5) = 0;
            StdTreeRotateLeft(param_1,plVar9);
            plVar7 = (longlong *)*plVar9;
          }
          if (*(char *)((longlong)plVar7 + 0x29) == '\0') {
            if ((*(char *)(plVar7[2] + 0x28) == '\x01') && (*(char *)(*plVar7 + 0x28) == '\x01'))
            goto LAB_7ff6ce711b40;
            if (*(char *)(*plVar7 + 0x28) == '\x01') {
              *(undefined1 *)(plVar7[2] + 0x28) = 1;
              *(undefined1 *)(plVar7 + 5) = 0;
              RedBlackTree_RotateLeft(param_1,(longlong)plVar7);
              plVar7 = (longlong *)*plVar9;
            }
            *(char *)(plVar7 + 5) = (char)plVar9[5];
            *(undefined1 *)(plVar9 + 5) = 1;
            *(undefined1 *)(*plVar7 + 0x28) = 1;
            StdTreeRotateLeft(param_1,plVar9);
            break;
          }
        }
        plVar7 = (longlong *)plVar9[1];
        plVar10 = plVar9;
      } while (plVar9 != *(longlong **)(*(longlong *)(param_1 + 8) + 8));
    }
    *(undefined1 *)(plVar10 + 5) = 1;
  }
  (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
            (DAT_7ff6ce7b7428,param_3,
             L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
             ,0x40);
  if (*(longlong *)(param_1 + 0x10) != 0) {
    *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
  }
  *param_2 = plVar8;
  return param_2;
}



// ===== sub_11BF0  MapTwo_Clear  size=101 =====

void MapTwo_Clear(undefined8 param_1,longlong *param_2)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_2 + 0x31);
  while (cVar1 == '\0') {
    MapTwo_Clear(param_1,(longlong *)param_2[2]);
    plVar2 = (longlong *)*param_2;
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_2,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    param_2 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x31);
  }
  return;
}



// ===== sub_11C60  MapTree_RotateLeft  size=86 =====

void MapTree_RotateLeft(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = *(longlong **)(param_2 + 0x10);
  *(longlong *)(param_2 + 0x10) = *plVar1;
  if (*(char *)(*plVar1 + 0x31) == '\0') {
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



// ===== sub_11CC0  MapTree_RotateRight  size=90 =====

void MapTree_RotateRight(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  longlong *plVar2;
  
  lVar1 = *param_2;
  *param_2 = *(longlong *)(lVar1 + 0x10);
  if (*(char *)(*(longlong *)(lVar1 + 0x10) + 0x31) == '\0') {
    *(longlong **)(*(longlong *)(lVar1 + 0x10) + 8) = param_2;
  }
  *(longlong *)(lVar1 + 8) = param_2[1];
  if (param_2 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
    *(longlong *)(*(longlong *)(param_1 + 8) + 8) = lVar1;
    *(longlong **)(lVar1 + 0x10) = param_2;
    param_2[1] = lVar1;
    return;
  }
  plVar2 = (longlong *)param_2[1];
  if (param_2 == (longlong *)plVar2[2]) {
    plVar2[2] = lVar1;
    *(longlong **)(lVar1 + 0x10) = param_2;
    param_2[1] = lVar1;
    return;
  }
  *plVar2 = lVar1;
  *(longlong **)(lVar1 + 0x10) = param_2;
  param_2[1] = lVar1;
  return;
}



// ===== sub_11D20  MapZero_DestroyRecursive  size=101 =====

void MapZero_DestroyRecursive(undefined8 param_1,longlong *param_2)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_2 + 0x21);
  while (cVar1 == '\0') {
    MapZero_DestroyRecursive(param_1,(longlong *)param_2[2]);
    plVar2 = (longlong *)*param_2;
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_2,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    param_2 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x21);
  }
  return;
}



// ===== sub_11D90  MapTree_RotateLeft2  size=86 =====

void MapTree_RotateLeft2(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = *(longlong **)(param_2 + 0x10);
  *(longlong *)(param_2 + 0x10) = *plVar1;
  if (*(char *)(*plVar1 + 0x21) == '\0') {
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



// ===== sub_11DF0  MapTree_RotateRight2  size=90 =====

void MapTree_RotateRight2(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  longlong *plVar2;
  
  lVar1 = *param_2;
  *param_2 = *(longlong *)(lVar1 + 0x10);
  if (*(char *)(*(longlong *)(lVar1 + 0x10) + 0x21) == '\0') {
    *(longlong **)(*(longlong *)(lVar1 + 0x10) + 8) = param_2;
  }
  *(longlong *)(lVar1 + 8) = param_2[1];
  if (param_2 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
    *(longlong *)(*(longlong *)(param_1 + 8) + 8) = lVar1;
    *(longlong **)(lVar1 + 0x10) = param_2;
    param_2[1] = lVar1;
    return;
  }
  plVar2 = (longlong *)param_2[1];
  if (param_2 == (longlong *)plVar2[2]) {
    plVar2[2] = lVar1;
    *(longlong **)(lVar1 + 0x10) = param_2;
    param_2[1] = lVar1;
    return;
  }
  *plVar2 = lVar1;
  *(longlong **)(lVar1 + 0x10) = param_2;
  param_2[1] = lVar1;
  return;
}



// ===== sub_11E50  MapZero_Insert  size=674 =====

undefined8 *
MapZero_Insert(longlong param_1,undefined8 *param_2,char param_3,undefined8 *param_4,
              longlong *param_5)

{
  char cVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  
  if (0xaaaaaaaaaaaaaa8 < *(ulonglong *)(param_1 + 0x10)) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_5,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    std::_Xlength_error("map/set<T> too long");
    pcVar3 = (code *)swi(3);
    puVar4 = (undefined8 *)(*pcVar3)();
    return puVar4;
  }
  *(ulonglong *)(param_1 + 0x10) = *(ulonglong *)(param_1 + 0x10) + 1;
  param_5[1] = (longlong)param_4;
  if (param_4 == *(undefined8 **)(param_1 + 8)) {
    (*(undefined8 **)(param_1 + 8))[1] = param_5;
    **(undefined8 **)(param_1 + 8) = param_5;
    lVar5 = *(longlong *)(param_1 + 8);
  }
  else {
    if (param_3 != '\0') {
      *param_4 = param_5;
      if (param_4 == (undefined8 *)**(longlong **)(param_1 + 8)) {
        **(longlong **)(param_1 + 8) = (longlong)param_5;
      }
      goto LAB_7ff6ce711eee;
    }
    param_4[2] = param_5;
    lVar5 = *(longlong *)(param_1 + 8);
    if (param_4 != *(undefined8 **)(lVar5 + 0x10)) goto LAB_7ff6ce711eee;
  }
  *(longlong **)(lVar5 + 0x10) = param_5;
LAB_7ff6ce711eee:
  cVar1 = *(char *)(param_5[1] + 0x30);
  plVar7 = param_5;
  do {
    if (cVar1 != '\0') {
      lVar5 = *(longlong *)(param_1 + 8);
      *param_2 = param_5;
      *(undefined1 *)(*(longlong *)(lVar5 + 8) + 0x30) = 1;
      return param_2;
    }
    plVar6 = (longlong *)plVar7[1];
    plVar8 = (longlong *)plVar6[1];
    if (plVar6 == (longlong *)*plVar8) {
      lVar5 = plVar8[2];
      if (*(char *)(lVar5 + 0x30) == '\0') goto LAB_7ff6ce711ff2;
      if (plVar7 == (longlong *)plVar6[2]) {
        plVar7 = (longlong *)plVar6[2];
        plVar6[2] = *plVar7;
        if (*(char *)(*plVar7 + 0x31) == '\0') {
          *(longlong **)(*plVar7 + 8) = plVar6;
        }
        plVar7[1] = plVar6[1];
        if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar7;
        }
        else {
          plVar8 = (longlong *)plVar6[1];
          if (plVar6 == (longlong *)*plVar8) {
            *plVar8 = (longlong)plVar7;
          }
          else {
            plVar8[2] = (longlong)plVar7;
          }
        }
        *plVar7 = (longlong)plVar6;
        plVar6[1] = (longlong)plVar7;
        plVar7 = plVar6;
      }
      *(undefined1 *)(plVar7[1] + 0x30) = 1;
      *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x30) = 0;
      plVar6 = *(longlong **)(plVar7[1] + 8);
      plVar8 = (longlong *)*plVar6;
      *plVar6 = plVar8[2];
      if (*(char *)(plVar8[2] + 0x31) == '\0') {
        *(longlong **)(plVar8[2] + 8) = plVar6;
      }
      plVar8[1] = plVar6[1];
      if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
        *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        plVar8[2] = (longlong)plVar6;
      }
      else {
        plVar2 = (longlong *)plVar6[1];
        if (plVar6 == (longlong *)plVar2[2]) {
          plVar2[2] = (longlong)plVar8;
          plVar8[2] = (longlong)plVar6;
        }
        else {
          *plVar2 = (longlong)plVar8;
          plVar8[2] = (longlong)plVar6;
        }
      }
LAB_7ff6ce7120c8:
      plVar6[1] = (longlong)plVar8;
    }
    else {
      lVar5 = *plVar8;
      if (*(char *)(lVar5 + 0x30) != '\0') {
        if (plVar7 == (longlong *)*plVar6) {
          lVar5 = *plVar6;
          *plVar6 = *(longlong *)(lVar5 + 0x10);
          if (*(char *)(*(longlong *)(lVar5 + 0x10) + 0x31) == '\0') {
            *(longlong **)(*(longlong *)(lVar5 + 0x10) + 8) = plVar6;
          }
          *(longlong *)(lVar5 + 8) = plVar6[1];
          if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
            *(longlong *)(*(longlong *)(param_1 + 8) + 8) = lVar5;
          }
          else {
            plVar7 = (longlong *)plVar6[1];
            if (plVar6 == (longlong *)plVar7[2]) {
              plVar7[2] = lVar5;
            }
            else {
              *plVar7 = lVar5;
            }
          }
          *(longlong **)(lVar5 + 0x10) = plVar6;
          plVar6[1] = lVar5;
          plVar7 = plVar6;
        }
        *(undefined1 *)(plVar7[1] + 0x30) = 1;
        *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x30) = 0;
        plVar6 = *(longlong **)(plVar7[1] + 8);
        plVar8 = (longlong *)plVar6[2];
        plVar6[2] = *plVar8;
        if (*(char *)(*plVar8 + 0x31) == '\0') {
          *(longlong **)(*plVar8 + 8) = plVar6;
        }
        plVar8[1] = plVar6[1];
        if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        }
        else {
          puVar4 = (undefined8 *)plVar6[1];
          if (plVar6 == (longlong *)*puVar4) {
            *puVar4 = plVar8;
          }
          else {
            puVar4[2] = plVar8;
          }
        }
        *plVar8 = (longlong)plVar6;
        goto LAB_7ff6ce7120c8;
      }
LAB_7ff6ce711ff2:
      *(undefined1 *)(plVar6 + 6) = 1;
      *(undefined1 *)(lVar5 + 0x30) = 1;
      *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x30) = 0;
      plVar7 = *(longlong **)(plVar7[1] + 8);
    }
    cVar1 = *(char *)(plVar7[1] + 0x30);
  } while( true );
}



// ===== sub_12100  MapOne_Insert  size=674 =====

undefined8 *
MapOne_Insert(longlong param_1,undefined8 *param_2,char param_3,undefined8 *param_4,
             longlong *param_5)

{
  char cVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  
  if (0x1ffffffffffffffd < *(ulonglong *)(param_1 + 0x10)) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_5,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    std::_Xlength_error("map/set<T> too long");
    pcVar3 = (code *)swi(3);
    puVar4 = (undefined8 *)(*pcVar3)();
    return puVar4;
  }
  *(ulonglong *)(param_1 + 0x10) = *(ulonglong *)(param_1 + 0x10) + 1;
  param_5[1] = (longlong)param_4;
  if (param_4 == *(undefined8 **)(param_1 + 8)) {
    (*(undefined8 **)(param_1 + 8))[1] = param_5;
    **(undefined8 **)(param_1 + 8) = param_5;
    lVar5 = *(longlong *)(param_1 + 8);
  }
  else {
    if (param_3 != '\0') {
      *param_4 = param_5;
      if (param_4 == (undefined8 *)**(longlong **)(param_1 + 8)) {
        **(longlong **)(param_1 + 8) = (longlong)param_5;
      }
      goto LAB_7ff6ce71219e;
    }
    param_4[2] = param_5;
    lVar5 = *(longlong *)(param_1 + 8);
    if (param_4 != *(undefined8 **)(lVar5 + 0x10)) goto LAB_7ff6ce71219e;
  }
  *(longlong **)(lVar5 + 0x10) = param_5;
LAB_7ff6ce71219e:
  cVar1 = *(char *)(param_5[1] + 0x20);
  plVar7 = param_5;
  do {
    if (cVar1 != '\0') {
      lVar5 = *(longlong *)(param_1 + 8);
      *param_2 = param_5;
      *(undefined1 *)(*(longlong *)(lVar5 + 8) + 0x20) = 1;
      return param_2;
    }
    plVar6 = (longlong *)plVar7[1];
    plVar8 = (longlong *)plVar6[1];
    if (plVar6 == (longlong *)*plVar8) {
      lVar5 = plVar8[2];
      if (*(char *)(lVar5 + 0x20) == '\0') goto LAB_7ff6ce7122a2;
      if (plVar7 == (longlong *)plVar6[2]) {
        plVar7 = (longlong *)plVar6[2];
        plVar6[2] = *plVar7;
        if (*(char *)(*plVar7 + 0x21) == '\0') {
          *(longlong **)(*plVar7 + 8) = plVar6;
        }
        plVar7[1] = plVar6[1];
        if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar7;
        }
        else {
          plVar8 = (longlong *)plVar6[1];
          if (plVar6 == (longlong *)*plVar8) {
            *plVar8 = (longlong)plVar7;
          }
          else {
            plVar8[2] = (longlong)plVar7;
          }
        }
        *plVar7 = (longlong)plVar6;
        plVar6[1] = (longlong)plVar7;
        plVar7 = plVar6;
      }
      *(undefined1 *)(plVar7[1] + 0x20) = 1;
      *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x20) = 0;
      plVar6 = *(longlong **)(plVar7[1] + 8);
      plVar8 = (longlong *)*plVar6;
      *plVar6 = plVar8[2];
      if (*(char *)(plVar8[2] + 0x21) == '\0') {
        *(longlong **)(plVar8[2] + 8) = plVar6;
      }
      plVar8[1] = plVar6[1];
      if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
        *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        plVar8[2] = (longlong)plVar6;
      }
      else {
        plVar2 = (longlong *)plVar6[1];
        if (plVar6 == (longlong *)plVar2[2]) {
          plVar2[2] = (longlong)plVar8;
          plVar8[2] = (longlong)plVar6;
        }
        else {
          *plVar2 = (longlong)plVar8;
          plVar8[2] = (longlong)plVar6;
        }
      }
LAB_7ff6ce712378:
      plVar6[1] = (longlong)plVar8;
    }
    else {
      lVar5 = *plVar8;
      if (*(char *)(lVar5 + 0x20) != '\0') {
        if (plVar7 == (longlong *)*plVar6) {
          lVar5 = *plVar6;
          *plVar6 = *(longlong *)(lVar5 + 0x10);
          if (*(char *)(*(longlong *)(lVar5 + 0x10) + 0x21) == '\0') {
            *(longlong **)(*(longlong *)(lVar5 + 0x10) + 8) = plVar6;
          }
          *(longlong *)(lVar5 + 8) = plVar6[1];
          if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
            *(longlong *)(*(longlong *)(param_1 + 8) + 8) = lVar5;
          }
          else {
            plVar7 = (longlong *)plVar6[1];
            if (plVar6 == (longlong *)plVar7[2]) {
              plVar7[2] = lVar5;
            }
            else {
              *plVar7 = lVar5;
            }
          }
          *(longlong **)(lVar5 + 0x10) = plVar6;
          plVar6[1] = lVar5;
          plVar7 = plVar6;
        }
        *(undefined1 *)(plVar7[1] + 0x20) = 1;
        *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x20) = 0;
        plVar6 = *(longlong **)(plVar7[1] + 8);
        plVar8 = (longlong *)plVar6[2];
        plVar6[2] = *plVar8;
        if (*(char *)(*plVar8 + 0x21) == '\0') {
          *(longlong **)(*plVar8 + 8) = plVar6;
        }
        plVar8[1] = plVar6[1];
        if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        }
        else {
          puVar4 = (undefined8 *)plVar6[1];
          if (plVar6 == (longlong *)*puVar4) {
            *puVar4 = plVar8;
          }
          else {
            puVar4[2] = plVar8;
          }
        }
        *plVar8 = (longlong)plVar6;
        goto LAB_7ff6ce712378;
      }
LAB_7ff6ce7122a2:
      *(undefined1 *)(plVar6 + 4) = 1;
      *(undefined1 *)(lVar5 + 0x20) = 1;
      *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x20) = 0;
      plVar7 = *(longlong **)(plVar7[1] + 8);
    }
    cVar1 = *(char *)(plVar7[1] + 0x20);
  } while( true );
}



// ===== sub_123B0  MapTwo_Insert  size=674 =====

undefined8 *
MapTwo_Insert(longlong param_1,undefined8 *param_2,char param_3,undefined8 *param_4,
             longlong *param_5)

{
  char cVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  
  if (0xffffffffffffffd < *(ulonglong *)(param_1 + 0x10)) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_5,
               L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
               ,0x40);
    std::_Xlength_error("map/set<T> too long");
    pcVar3 = (code *)swi(3);
    puVar4 = (undefined8 *)(*pcVar3)();
    return puVar4;
  }
  *(ulonglong *)(param_1 + 0x10) = *(ulonglong *)(param_1 + 0x10) + 1;
  param_5[1] = (longlong)param_4;
  if (param_4 == *(undefined8 **)(param_1 + 8)) {
    (*(undefined8 **)(param_1 + 8))[1] = param_5;
    **(undefined8 **)(param_1 + 8) = param_5;
    lVar5 = *(longlong *)(param_1 + 8);
  }
  else {
    if (param_3 != '\0') {
      *param_4 = param_5;
      if (param_4 == (undefined8 *)**(longlong **)(param_1 + 8)) {
        **(longlong **)(param_1 + 8) = (longlong)param_5;
      }
      goto LAB_7ff6ce71244e;
    }
    param_4[2] = param_5;
    lVar5 = *(longlong *)(param_1 + 8);
    if (param_4 != *(undefined8 **)(lVar5 + 0x10)) goto LAB_7ff6ce71244e;
  }
  *(longlong **)(lVar5 + 0x10) = param_5;
LAB_7ff6ce71244e:
  cVar1 = *(char *)(param_5[1] + 0x28);
  plVar7 = param_5;
  do {
    if (cVar1 != '\0') {
      lVar5 = *(longlong *)(param_1 + 8);
      *param_2 = param_5;
      *(undefined1 *)(*(longlong *)(lVar5 + 8) + 0x28) = 1;
      return param_2;
    }
    plVar6 = (longlong *)plVar7[1];
    plVar8 = (longlong *)plVar6[1];
    if (plVar6 == (longlong *)*plVar8) {
      lVar5 = plVar8[2];
      if (*(char *)(lVar5 + 0x28) == '\0') goto LAB_7ff6ce712552;
      if (plVar7 == (longlong *)plVar6[2]) {
        plVar7 = (longlong *)plVar6[2];
        plVar6[2] = *plVar7;
        if (*(char *)(*plVar7 + 0x29) == '\0') {
          *(longlong **)(*plVar7 + 8) = plVar6;
        }
        plVar7[1] = plVar6[1];
        if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar7;
        }
        else {
          plVar8 = (longlong *)plVar6[1];
          if (plVar6 == (longlong *)*plVar8) {
            *plVar8 = (longlong)plVar7;
          }
          else {
            plVar8[2] = (longlong)plVar7;
          }
        }
        *plVar7 = (longlong)plVar6;
        plVar6[1] = (longlong)plVar7;
        plVar7 = plVar6;
      }
      *(undefined1 *)(plVar7[1] + 0x28) = 1;
      *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x28) = 0;
      plVar6 = *(longlong **)(plVar7[1] + 8);
      plVar8 = (longlong *)*plVar6;
      *plVar6 = plVar8[2];
      if (*(char *)(plVar8[2] + 0x29) == '\0') {
        *(longlong **)(plVar8[2] + 8) = plVar6;
      }
      plVar8[1] = plVar6[1];
      if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
        *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        plVar8[2] = (longlong)plVar6;
      }
      else {
        plVar2 = (longlong *)plVar6[1];
        if (plVar6 == (longlong *)plVar2[2]) {
          plVar2[2] = (longlong)plVar8;
          plVar8[2] = (longlong)plVar6;
        }
        else {
          *plVar2 = (longlong)plVar8;
          plVar8[2] = (longlong)plVar6;
        }
      }
LAB_7ff6ce712628:
      plVar6[1] = (longlong)plVar8;
    }
    else {
      lVar5 = *plVar8;
      if (*(char *)(lVar5 + 0x28) != '\0') {
        if (plVar7 == (longlong *)*plVar6) {
          lVar5 = *plVar6;
          *plVar6 = *(longlong *)(lVar5 + 0x10);
          if (*(char *)(*(longlong *)(lVar5 + 0x10) + 0x29) == '\0') {
            *(longlong **)(*(longlong *)(lVar5 + 0x10) + 8) = plVar6;
          }
          *(longlong *)(lVar5 + 8) = plVar6[1];
          if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
            *(longlong *)(*(longlong *)(param_1 + 8) + 8) = lVar5;
          }
          else {
            plVar7 = (longlong *)plVar6[1];
            if (plVar6 == (longlong *)plVar7[2]) {
              plVar7[2] = lVar5;
            }
            else {
              *plVar7 = lVar5;
            }
          }
          *(longlong **)(lVar5 + 0x10) = plVar6;
          plVar6[1] = lVar5;
          plVar7 = plVar6;
        }
        *(undefined1 *)(plVar7[1] + 0x28) = 1;
        *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x28) = 0;
        plVar6 = *(longlong **)(plVar7[1] + 8);
        plVar8 = (longlong *)plVar6[2];
        plVar6[2] = *plVar8;
        if (*(char *)(*plVar8 + 0x29) == '\0') {
          *(longlong **)(*plVar8 + 8) = plVar6;
        }
        plVar8[1] = plVar6[1];
        if (plVar6 == *(longlong **)(*(longlong *)(param_1 + 8) + 8)) {
          *(longlong **)(*(longlong *)(param_1 + 8) + 8) = plVar8;
        }
        else {
          puVar4 = (undefined8 *)plVar6[1];
          if (plVar6 == (longlong *)*puVar4) {
            *puVar4 = plVar8;
          }
          else {
            puVar4[2] = plVar8;
          }
        }
        *plVar8 = (longlong)plVar6;
        goto LAB_7ff6ce712628;
      }
LAB_7ff6ce712552:
      *(undefined1 *)(plVar6 + 5) = 1;
      *(undefined1 *)(lVar5 + 0x28) = 1;
      *(undefined1 *)(*(longlong *)(plVar7[1] + 8) + 0x28) = 0;
      plVar7 = *(longlong **)(plVar7[1] + 8);
    }
    cVar1 = *(char *)(plVar7[1] + 0x28);
  } while( true );
}



// ===== sub_12660  MapNode0_Ctor  size=123 =====

undefined8 * MapNode0_Ctor(longlong param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x28,
                      L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                      ,0x3c,0xfffffffffffffffe);
  *puVar2 = *(undefined8 *)(param_1 + 8);
  puVar2[1] = *(undefined8 *)(param_1 + 8);
  puVar2[2] = *(undefined8 *)(param_1 + 8);
  *(undefined2 *)(puVar2 + 4) = 0;
  uVar1 = param_2[1];
  if (puVar2 + 3 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar2 + 3) = *param_2;
    *(undefined4 *)((longlong)puVar2 + 0x1c) = uVar1;
  }
  return puVar2;
}



// ===== sub_126E0  MapNode1_Ctor  size=125 =====

undefined8 * MapNode1_Ctor(longlong param_1,undefined4 *param_2)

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
  uVar1 = *(undefined8 *)(param_2 + 2);
  if (puVar2 + 3 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar2 + 3) = *param_2;
    puVar2[4] = uVar1;
  }
  return puVar2;
}



// ===== sub_12760  MapNode2_Ctor  size=135 =====

undefined8 * MapNode2_Ctor(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  
  puVar3 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x38,
                      L"E:\\DailyBuild01\\AchievementDaemon-GARENA-0.0.210\\depot\\Branch\\210GRN\\Program\\Server\\BloodLib\\include\\StlMemory.h"
                      ,0x3c,0xfffffffffffffffe);
  *puVar3 = *(undefined8 *)(param_1 + 8);
  puVar3[1] = *(undefined8 *)(param_1 + 8);
  puVar3[2] = *(undefined8 *)(param_1 + 8);
  *(undefined2 *)(puVar3 + 6) = 0;
  uVar1 = param_2[1];
  uVar2 = param_2[2];
  if (puVar3 + 3 != (undefined8 *)0x0) {
    puVar3[3] = *param_2;
    puVar3[4] = uVar1;
    puVar3[5] = uVar2;
  }
  return puVar3;
}


