// #### module: LogNetwork.cpp   (2 functions) ####

// ===== sub_01B30  AchievementDaemon_InitLog  size=457 =====

undefined8
AchievementDaemon_InitLog(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  longlong lVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  
  uVar10 = 0xfffffffffffffffe;
  uVar4 = (**(code **)(*DAT_7ff6ce7b7990 + 0x10))();
  puVar5 = (undefined8 *)LoadConfigViaXmlReader(uVar4,param_2,param_3,param_4);
  *(undefined8 **)(param_1 + 0x728) = puVar5;
  if (puVar5 == (undefined8 *)0x0) {
    return 0;
  }
  SetCurrentDirectoryW((LPCWSTR)*puVar5);
  lVar2 = DAT_7ff6ce7b7808;
  uVar8 = 0x105;
  uVar9 = 3;
  iVar1 = *(int *)(*(longlong *)(param_1 + 0x728) + 0x40);
  if (-1 < iVar1) {
    uVar3 = 0x105;
    if (1 < iVar1) {
      if (iVar1 != 2) goto LAB_7ff6ce701b9e;
      uVar3 = 0x147;
    }
    uVar8 = uVar3;
    uVar9 = 7;
  }
LAB_7ff6ce701b9e:
  *(undefined4 *)(DAT_7ff6ce7b7808 + 0x218) = uVar9;
  *(undefined4 *)(lVar2 + 0x21c) = uVar8;
  CrashHandler_SetLogPath(*(wchar_t **)(*(longlong *)(param_1 + 0x728) + 0x10));
  puVar6 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x508,L"AchievementDaemon.cpp",0x97,uVar10);
  puVar5 = (undefined8 *)0x0;
  if (puVar6 != (undefined8 *)0x0) {
    puVar5 = LogFile_Create(puVar6,*(wchar_t **)(*(longlong *)(param_1 + 0x728) + 0x10),
                            *(undefined4 *)(*(longlong *)(param_1 + 0x728) + 0x30));
  }
  *(undefined8 **)(param_1 + 0x730) = puVar5;
  puVar5[0xe] = 0;
  *(undefined4 *)(puVar5 + 0xf) = 0;
  *(undefined1 *)(*(longlong *)(param_1 + 0x730) + 0x71) = 1;
  *(undefined1 *)(*(longlong *)(param_1 + 0x730) + 0x70) = 1;
  *(undefined1 *)(*(longlong *)(param_1 + 0x730) + 0x73) = 1;
  *(undefined1 *)(*(longlong *)(param_1 + 0x730) + 0x75) = 1;
  *(undefined1 *)(*(longlong *)(param_1 + 8) + 0x72) = 0;
  if (DAT_7ff6ce7b7a08 == (longlong *)0x0) {
    puVar5 = (undefined8 *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x168,L"source\\LogNetwork.cpp",0x29);
    plVar7 = (longlong *)0x0;
    if (puVar5 != (undefined8 *)0x0) {
      plVar7 = LogNetwork_Create(puVar5);
    }
    DAT_7ff6ce7b7a08 = plVar7;
  }
  *(undefined1 *)((longlong)DAT_7ff6ce7b7a08 + 0x72) = 0;
  Log_AddMedia(*(longlong **)(param_1 + 8));
  Log_AddMedia(*(longlong **)(param_1 + 0x730));
  if (DAT_7ff6ce7b7a08 == (longlong *)0x0) {
    puVar5 = (undefined8 *)
             (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                       (DAT_7ff6ce7b7428,0x168,L"source\\LogNetwork.cpp",0x29);
    plVar7 = (longlong *)0x0;
    if (puVar5 != (undefined8 *)0x0) {
      plVar7 = LogNetwork_Create(puVar5);
    }
    DAT_7ff6ce7b7a08 = plVar7;
  }
  uVar4 = Log_AddMedia(DAT_7ff6ce7b7a08);
  return CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
}



// ===== sub_254F0  LogNetwork_ReleaseConnections  size=412 =====

void LogNetwork_ReleaseConnections(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  longlong *plVar5;
  int iVar6;
  DWORD DVar7;
  undefined8 *puVar8;
  longlong lVar9;
  int iVar10;
  longlong *plVar11;
  wchar_t *in_stack_ffffffffffffffc8;
  undefined4 uVar12;
  
  EnterCriticalSection((LPCRITICAL_SECTION)(DAT_7ff6ce7b7a08 + 0xc0));
  lVar9 = 0xe8;
  *(undefined4 *)(DAT_7ff6ce7b7a08 + 0xb8) = 0;
  do {
    plVar5 = *(longlong **)(DAT_7ff6ce7b7a08 + lVar9);
    if (plVar5 != (longlong *)0x0) {
      *(undefined8 *)(DAT_7ff6ce7b7a08 + lVar9) = 0;
      if (*(int *)((longlong)plVar5 + 0xc) < 1) {
        uVar12 = 0x7ff6;
        plVar11 = plVar5;
        LogWrite(0,(ushort *)
                   L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                 ,0xa7,(ushort *)
                       L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                 ,plVar5,*(int *)((longlong)plVar5 + 0xc),
                 CONCAT44((int)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20),(int)plVar5[1]),
                 L"source\\LogNetwork.cpp",0x37);
        in_stack_ffffffffffffffc8 = L"source\\LogNetwork.cpp";
        Assert_FailW((ushort *)
                     L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                     ,0xa7,(ushort *)
                           L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                     ,plVar5,CONCAT44((int)((ulonglong)plVar11 >> 0x20),
                                      *(undefined4 *)((longlong)plVar5 + 0xc)),(int)plVar5[1],
                     L"source\\LogNetwork.cpp",CONCAT44(uVar12,0x37));
      }
      else {
        LOCK();
        piVar1 = (int *)((longlong)plVar5 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        piVar1 = (int *)plVar5[2];
        iVar10 = iVar3 + -1;
        if (((piVar1 != (int *)0x0) && (*piVar1 == 0)) && (*(longlong *)(piVar1 + 4) != 0)) {
          LOCK();
          piVar2 = piVar1 + 1;
          iVar4 = *piVar2;
          *piVar2 = *piVar2 + 1;
          UNLOCK();
          iVar6 = iVar4 + 1;
          if ((0 < iVar6) && (iVar6 <= piVar1[2])) {
            puVar8 = (undefined8 *)((longlong)iVar4 * 0x20 + *(longlong *)(piVar1 + 4));
            *puVar8 = DAT_7ff6ce7b79c8;
            DVar7 = GetCurrentThreadId();
            puVar8[1] = L"source\\LogNetwork.cpp";
            *(undefined4 *)(puVar8 + 2) = 0x37;
            *(short *)(puVar8 + 3) = (short)iVar10;
            *(undefined1 *)((longlong)puVar8 + 0x1a) = 2;
            *(DWORD *)((longlong)puVar8 + 0x14) = DVar7;
          }
        }
        if (iVar10 == 0) {
          (**(code **)(*plVar5 + 8))(plVar5,L"source\\LogNetwork.cpp",iVar3 + 0x36);
        }
      }
    }
    lVar9 = lVar9 + 8;
  } while (lVar9 < 0x168);
                    /* WARNING: Could not recover jumptable at 0x7ff6ce725685. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection((LPCRITICAL_SECTION)(DAT_7ff6ce7b7a08 + 0xc0));
  return;
}


