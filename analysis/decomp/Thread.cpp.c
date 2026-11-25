// #### module: Thread.cpp   (8 functions) ####

// ===== sub_26500  ThreadManager_Finalize  size=119 =====

void ThreadManager_Finalize(uint *param_1)

{
  ThreadManager_StopAll(param_1,2000);
  if (*(longlong *)(param_1 + 2) != 0) {
    (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
              (&PTR_PTR_7ff6ce7b06d8,*(longlong *)(param_1 + 2),L"source\\Thread.cpp",0x2c);
    param_1[2] = 0;
    param_1[3] = 0;
  }
  if (*(longlong *)(param_1 + 4) != 0) {
    (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
              (&PTR_PTR_7ff6ce7b06d8,*(longlong *)(param_1 + 4),L"source\\Thread.cpp",0x31);
    param_1[4] = 0;
    param_1[5] = 0;
  }
  return;
}



// ===== sub_26580  ThreadManager_Init  size=112 =====

ulonglong ThreadManager_Init(uint *param_1,uint param_2)

{
  ulonglong in_RAX;
  undefined8 uVar1;
  
  if (*param_1 == 0) {
    *param_1 = param_2;
    uVar1 = (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x20))
                      (&PTR_PTR_7ff6ce7b06d8,(ulonglong)param_2 << 3,L"source\\Thread.cpp",0x3b);
    *(undefined8 *)(param_1 + 2) = uVar1;
    uVar1 = (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x20))
                      (&PTR_PTR_7ff6ce7b06d8,(ulonglong)*param_1 << 3,L"source\\Thread.cpp",0x3c);
    *(undefined8 *)(param_1 + 4) = uVar1;
    return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
  }
  return in_RAX & 0xffffffffffffff00;
}



// ===== sub_265F0  ThreadManager_Start  size=267 =====

ulonglong ThreadManager_Start(uint *param_1,void *param_2,ulonglong *param_3)

{
  uint uVar1;
  longlong *in_RAX;
  uintptr_t uVar2;
  ulonglong uVar3;
  uint uVar4;
  ulonglong uVar5;
  uint local_res10 [2];
  
  if (((param_2 == (void *)0x0) || (in_RAX = *(longlong **)(param_1 + 2), in_RAX == (longlong *)0x0)
      ) || (uVar1 = *param_1, uVar1 <= param_1[1])) {
    return (ulonglong)in_RAX & 0xffffffffffffff00;
  }
  uVar4 = 0;
  if (uVar1 != 0) {
    do {
      if (*in_RAX == 0) break;
      uVar4 = uVar4 + 1;
      in_RAX = in_RAX + 1;
    } while (uVar4 < uVar1);
  }
  if (uVar1 <= uVar4) {
    return (ulonglong)in_RAX & 0xffffffffffffff00;
  }
  uVar5 = (ulonglong)uVar4;
  *(void **)(*(longlong *)(param_1 + 2) + uVar5 * 8) = param_2;
  *(uint **)(*(longlong *)(*(longlong *)(param_1 + 2) + uVar5 * 8) + 0x20) = param_1;
  uVar2 = _beginthreadex((void *)0x0,0,Thread_ThreadProc,param_2,0,local_res10);
  *(uintptr_t *)(*(longlong *)(param_1 + 4) + uVar5 * 8) = uVar2;
  uVar3 = *(ulonglong *)(param_1 + 4);
  if (*(longlong *)(uVar3 + uVar5 * 8) == 0) {
    *(undefined8 *)(*(longlong *)(*(longlong *)(param_1 + 2) + uVar5 * 8) + 0x20) = 0;
    *(undefined8 *)(*(longlong *)(param_1 + 2) + uVar5 * 8) = 0;
    uVar3 = *(ulonglong *)(param_1 + 4);
    *(undefined8 *)(uVar3 + uVar5 * 8) = 0;
    uVar3 = uVar3 & 0xffffffffffffff00;
  }
  else {
    LOCK();
    param_1[1] = param_1[1] + 1;
    UNLOCK();
    if (param_3 != (ulonglong *)0x0) {
      uVar3 = (ulonglong)local_res10[0];
      *param_3 = uVar3;
    }
    uVar3 = CONCAT71((int7)(uVar3 >> 8),1);
  }
  return uVar3;
}



// ===== sub_26700  ThreadManager_Stop  size=157 =====

ulonglong ThreadManager_Stop(uint *param_1,longlong param_2,DWORD param_3,char param_4,char param_5)

{
  ulonglong in_RAX;
  ulonglong uVar1;
  uint uVar2;
  ulonglong *puVar3;
  
  uVar2 = 0;
  if (*param_1 != 0) {
    puVar3 = *(ulonglong **)(param_1 + 2);
    do {
      if ((*puVar3 != 0) && (in_RAX = *puVar3, *(longlong *)(in_RAX + 8) == param_2)) {
        if ((-1 < (int)uVar2) &&
           (((*(ulonglong **)(param_1 + 2))[(int)uVar2] != 0 &&
            (in_RAX = *(ulonglong *)(param_1 + 4),
            *(longlong *)(in_RAX + (longlong)(int)uVar2 * 8) != 0)))) {
          uVar1 = ThreadManager_StopOne((longlong)param_1,uVar2,param_3,param_4,param_5);
          return uVar1;
        }
        break;
      }
      uVar2 = uVar2 + 1;
      puVar3 = puVar3 + 1;
    } while (uVar2 < *param_1);
  }
  return in_RAX & 0xffffffffffffff00;
}



// ===== sub_267A0  ThreadManager_StopAll  size=201 =====

void ThreadManager_StopAll(uint *param_1,DWORD param_2)

{
  DWORD DVar1;
  uint uVar2;
  longlong lVar3;
  
  uVar2 = 0;
  if (*param_1 != 0) {
    lVar3 = 0;
    do {
      if (*(longlong *)(lVar3 + *(longlong *)(param_1 + 2)) != 0) {
        (**(code **)(**(longlong **)(lVar3 + *(longlong *)(param_1 + 2)) + 0x20))();
      }
      uVar2 = uVar2 + 1;
      lVar3 = lVar3 + 8;
    } while (uVar2 < *param_1);
  }
  uVar2 = 0;
  if (*param_1 != 0) {
    lVar3 = 0;
    do {
      if (*(longlong *)(lVar3 + *(longlong *)(param_1 + 2)) != 0) {
        (**(code **)(**(longlong **)(lVar3 + *(longlong *)(param_1 + 2)) + 0x20))();
        DVar1 = WaitForSingleObject(*(HANDLE *)(*(longlong *)(param_1 + 4) + lVar3),param_2);
        if (DVar1 != 0) {
          TerminateThread(*(HANDLE *)(*(longlong *)(param_1 + 4) + lVar3),0);
        }
        *(undefined8 *)(lVar3 + *(longlong *)(param_1 + 2)) = 0;
        LOCK();
        param_1[1] = param_1[1] - 1;
        UNLOCK();
      }
      uVar2 = uVar2 + 1;
      lVar3 = lVar3 + 8;
    } while (uVar2 < *param_1);
  }
  return;
}



// ===== sub_26870  ThreadManager_StopOne  size=138 =====

ulonglong ThreadManager_StopOne
                    (longlong param_1,int param_2,DWORD param_3,char param_4,char param_5)

{
  DWORD DVar1;
  BOOL BVar2;
  undefined4 extraout_var;
  undefined4 extraout_var_00;
  ulonglong uVar3;
  longlong lVar4;
  
  lVar4 = (longlong)param_2;
  (**(code **)(**(longlong **)(*(longlong *)(param_1 + 8) + lVar4 * 8) + 0x20))();
  DVar1 = WaitForSingleObject(*(HANDLE *)(*(longlong *)(param_1 + 0x10) + lVar4 * 8),param_3);
  uVar3 = CONCAT44(extraout_var,DVar1);
  if (DVar1 != 0) {
    if (param_4 == '\0') {
      return uVar3 & 0xffffffffffffff00;
    }
    BVar2 = TerminateThread(*(HANDLE *)(*(longlong *)(param_1 + 0x10) + lVar4 * 8),0);
    uVar3 = CONCAT44(extraout_var_00,BVar2);
  }
  if (param_5 != '\0') {
    uVar3 = *(ulonglong *)(param_1 + 8);
    *(undefined8 *)(uVar3 + lVar4 * 8) = 0;
    LOCK();
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + -1;
    UNLOCK();
  }
  return CONCAT71((int7)(uVar3 >> 8),1);
}



// ===== sub_26900  Thread_ThreadProc  size=92 =====

undefined8 Thread_ThreadProc(longlong *param_1)

{
  DWORD DVar1;
  
  if (param_1 != (longlong *)0x0) {
    *(longlong **)(*(longlong *)ThreadLocalStoragePointer + 0x28) = param_1;
    DVar1 = GetCurrentThreadId();
    param_1[1] = (ulonglong)DVar1;
    *(undefined1 *)(param_1 + 5) = 1;
    param_1[2] = *(longlong *)(param_1[4] + 0x18);
    (**(code **)(*param_1 + 0x18))(param_1);
    *(undefined1 *)(param_1 + 5) = 0;
  }
  return 0;
}



// ===== sub_26960  Thread_Destroy  size=48 =====

undefined8 * Thread_Destroy(undefined8 *param_1)

{
  *param_1 = &PTR_Thread_Destroy_7ff6ce791a90;
  *(undefined4 *)(param_1 + 0x1f8) = 0;
  param_1[0x1f9] = 0;
  RefCntObject_Ctor(param_1);
  return param_1;
}


