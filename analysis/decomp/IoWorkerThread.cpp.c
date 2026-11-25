// #### module: IoWorkerThread.cpp   (2 functions) ####

// ===== sub_2F4A0  IoWorkerThread_Init  size=153 =====

undefined1 IoWorkerThread_Init(longlong param_1,int param_2,undefined8 param_3)

{
  if (param_2 < 1) {
    LogWrite(0,(ushort *)L"source\\IoWorkerThread.cpp",0x28,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\IoWorkerThread.cpp",0x28,(ushort *)L"== CRASH == ASSERT CRASH")
    ;
    Assert_FailA("source\\IoWorkerThread.cpp",0x28,"");
  }
  *(undefined8 *)(param_1 + 0x38) = param_3;
  *(code **)(param_1 + 0x40) = AchievementDaemon_CheckEventObjectId;
  *(int *)(param_1 + 0x30) = param_2;
  return 1;
}



// ===== sub_2F560  IoWorkerThread_Run  size=761 =====

void IoWorkerThread_Run(longlong param_1)

{
  longlong lVar1;
  HANDLE CompletionPort;
  longlong *plVar2;
  longlong *plVar3;
  LPOVERLAPPED p_Var4;
  char cVar5;
  int iVar6;
  __time64_t _Var7;
  wchar_t *fmt;
  DWORD local_res8 [2];
  longlong *local_res10;
  LPOVERLAPPED local_res18 [2];
  
  plVar2 = DAT_7ff6ce7b79e0;
  lVar1 = *(longlong *)ThreadLocalStoragePointer;
  *(undefined4 *)(lVar1 + 0x10) = *(undefined4 *)(param_1 + 0x30);
  local_res8[0] = 0;
  local_res18[0] = (LPOVERLAPPED)0x0;
  local_res10 = (longlong *)0x0;
  CompletionPort = *(HANDLE *)(*(longlong *)(param_1 + 0x38) + 0xd8);
  LogBuffer_InitTLS();
  PacketBuffer_TLS_Init();
  _Var7 = _time64((__time64_t *)0x0);
  srand(*(int *)(param_1 + 0x30) + (int)_Var7);
  iVar6 = GetQueuedCompletionStatus
                    (CompletionPort,local_res8,(PULONG_PTR)&local_res10,local_res18,1000);
  cVar5 = *(char *)(param_1 + 0x28);
  *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(*(longlong *)(param_1 + 0x20) + 0x18);
  do {
    if (cVar5 == '\0') {
      fmt = L"[worker], run flag has off; stop, id: %d";
      iVar6 = 0x59;
LAB_7ff6ce72f7fc:
      LogWrite(1,(ushort *)L"source\\IoWorkerThread.cpp",iVar6,(ushort *)fmt,
               *(undefined4 *)(lVar1 + 0x10));
      LogWrite(1,(ushort *)L"source\\IoWorkerThread.cpp",0x87,(ushort *)L"[worker], stopped, id: %d"
               ,*(undefined4 *)(lVar1 + 0x10));
      return;
    }
    if (iVar6 == 0) {
      if ((local_res10 == (longlong *)0x0) || (local_res18[0] == (LPOVERLAPPED)0x0)) {
        iVar6 = WSAGetLastError();
        if (iVar6 != 0x102) {
          LogWrite(1,(ushort *)L"source\\IoWorkerThread.cpp",0x82,
                   (ushort *)L"[worker], IOCP error, error: %d",iVar6);
        }
      }
      else {
        RefCnt_AddRef((longlong)local_res10,L"source\\IoWorkerThread.cpp",0x79);
        p_Var4 = local_res18[0];
        plVar3 = local_res10;
        if ((*(int *)(DAT_7ff6ce7b7990 + 0x20) < 0) || (2 < *(int *)(DAT_7ff6ce7b7990 + 0x20))) {
          iVar6 = (**(code **)(*local_res10 + 0x20))(local_res10);
          if (iVar6 == 2) {
            Listener_OnFailedEvent((longlong)plVar3,(longlong)p_Var4);
          }
          else if (iVar6 == 3) {
            Session_OnFailedEvent(plVar3,(longlong)p_Var4);
          }
          (**(code **)(param_1 + 0x40))(plVar3);
        }
        RefCnt_Release(local_res10,L"source\\IoWorkerThread.cpp",0x7b);
      }
    }
    else {
      if (local_res10 == plVar2) {
        fmt = L"[worker], catch terminiate event, id: %d";
        iVar6 = 0x62;
        goto LAB_7ff6ce72f7fc;
      }
      if (local_res10 != (longlong *)0x0) {
        RefCnt_AddRef((longlong)local_res10,L"source\\IoWorkerThread.cpp",0x6a);
        cVar5 = (**(code **)(*local_res10 + 0x28))(local_res10,local_res18[0],local_res8[0]);
        if (cVar5 == '\0') {
          LogWrite(1,(ushort *)L"source\\IoWorkerThread.cpp",0x6d,
                   (ushort *)L"[worker], event object handle failed, id: %d",
                   *(undefined4 *)(lVar1 + 0x10));
          p_Var4 = local_res18[0];
          plVar3 = local_res10;
          if ((*(int *)(DAT_7ff6ce7b7990 + 0x20) < 0) || (2 < *(int *)(DAT_7ff6ce7b7990 + 0x20))) {
            iVar6 = (**(code **)(*local_res10 + 0x20))(local_res10);
            if (iVar6 == 2) {
              Listener_OnFailedEvent((longlong)plVar3,(longlong)p_Var4);
            }
            else if (iVar6 == 3) {
              Session_OnFailedEvent(plVar3,(longlong)p_Var4);
            }
            (**(code **)(param_1 + 0x40))(plVar3);
          }
        }
        RefCnt_Release(local_res10,L"source\\IoWorkerThread.cpp",0x70);
      }
    }
    iVar6 = GetQueuedCompletionStatus
                      (CompletionPort,local_res8,(PULONG_PTR)&local_res10,local_res18,1000);
    *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(*(longlong *)(param_1 + 0x20) + 0x18);
    cVar5 = *(char *)(param_1 + 0x28);
  } while( true );
}


