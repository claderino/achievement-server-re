// #### module: Listener.cpp   (9 functions) ####

// ===== sub_30C90  Listener_dtor  size=99 =====

longlong * Listener_dtor(longlong *param_1)

{
  SOCKET s;
  
  *param_1 = (longlong)&PTR_Listener_dtor_7ff6ce7951f0;
  LOCK();
  s = param_1[4];
  param_1[4] = 0xffffffffffffffff;
  UNLOCK();
  if (s != 0xffffffffffffffff) {
    closesocket(s);
    param_1[3] = 0;
    RefCnt_Release(param_1,L"source\\Listener.cpp",0x71);
  }
  RefCntObject_Ctor(param_1);
  return param_1;
}



// ===== sub_30D00  Listener_Initialize  size=664 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong Listener_Initialize(longlong *param_1,longlong param_2,HANDLE param_3,u_short param_4)

{
  u_short uVar1;
  int iVar2;
  int iVar3;
  DWORD err;
  SOCKET s;
  ulonglong extraout_RAX;
  undefined4 extraout_var;
  HANDLE pvVar4;
  ulonglong uVar5;
  undefined8 uVar6;
  longlong *plVar7;
  wchar_t *pwVar8;
  undefined1 auStackY_88 [32];
  char local_58 [8];
  sockaddr local_50;
  ulonglong local_40;
  
  local_40 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_88;
  if (param_1[4] != -1) {
    LogWrite(0,(ushort *)L"source\\Listener.cpp",0x22,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Listener.cpp",0x22,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Listener.cpp",0x22,"");
  }
  iVar2 = 0;
  s = WSASocketW(2,1,6,0);
  if (s == 0xffffffffffffffff) {
    iVar2 = WSAGetLastError();
    LogWrite0((ushort *)L"source\\Listener.cpp",0x29,iVar2,(ushort *)L"WSASocket()");
    uVar5 = extraout_RAX;
    goto LAB_7ff6ce730ee1;
  }
  local_50.sa_family = 2;
  local_50.sa_data[0] = '\0';
  local_50.sa_data[1] = '\0';
  local_50.sa_data[2] = '\0';
  local_50.sa_data[3] = '\0';
  local_50.sa_data[4] = '\0';
  local_50.sa_data[5] = '\0';
  local_50.sa_data[6] = '\0';
  local_50.sa_data[7] = '\0';
  local_50.sa_data[8] = '\0';
  local_50.sa_data[9] = '\0';
  local_50.sa_data[10] = '\0';
  local_50.sa_data[0xb] = '\0';
  local_50.sa_data[0xc] = '\0';
  local_50.sa_data[0xd] = '\0';
  uVar1 = htons(param_4);
  local_50.sa_data[0] = (char)uVar1;
  local_50.sa_data[1] = (char)(uVar1 >> 8);
  iVar3 = bind(s,&local_50,0x10);
  if (iVar3 == -1) {
    iVar2 = WSAGetLastError();
    pwVar8 = L"bind()";
    iVar3 = 0x34;
LAB_7ff6ce730e21:
    LogWrite0((ushort *)L"source\\Listener.cpp",iVar3,iVar2,(ushort *)pwVar8);
    iVar2 = closesocket(s);
    uVar5 = CONCAT44(extraout_var,iVar2);
    goto LAB_7ff6ce730ee1;
  }
  if (*(char *)(param_2 + 0x12) == '\0') {
    local_58[0] = '\x01';
    local_58[1] = '\0';
    local_58[2] = '\0';
    local_58[3] = '\0';
    iVar3 = setsockopt(s,6,1,local_58,4);
    if (iVar3 == -1) {
      iVar2 = WSAGetLastError();
      pwVar8 = L"setsockopt(), TCP_NODELAY, TRUE";
      iVar3 = 0x3e;
      goto LAB_7ff6ce730e21;
    }
  }
  param_1[4] = s;
  param_1[3] = param_2;
  RefCnt_AddRef((longlong)param_1,L"source\\Listener.cpp",0x47);
  pvVar4 = CreateIoCompletionPort((HANDLE)param_1[4],param_3,(ULONG_PTR)param_1,0);
  if (pvVar4 == (HANDLE)0x0) {
    err = GetLastError();
    pwVar8 = L"CreateIoCompletionPort()";
    iVar2 = 0x4b;
LAB_7ff6ce730ecd:
    LogWrite0((ushort *)L"source\\Listener.cpp",iVar2,err,(ushort *)pwVar8);
  }
  else {
    iVar3 = listen(param_1[4],0x80);
    if (iVar3 == -1) {
      err = WSAGetLastError();
      pwVar8 = L"bind()";
      iVar2 = 0x52;
      goto LAB_7ff6ce730ecd;
    }
    plVar7 = param_1 + 10;
    while( true ) {
      memset(param_1 + (longlong)iVar2 * 0x19 + 5,0,200);
      *(undefined4 *)(plVar7 + -1) = 2;
      *(int *)plVar7 = iVar2;
      plVar7[1] = -1;
      *(undefined4 *)((longlong)plVar7 + 0x94) = 0x20;
      *(undefined4 *)(plVar7 + 0x13) = 0x20;
      uVar6 = Listener_PostAccept((longlong)param_1,iVar2);
      if ((char)uVar6 == '\0') break;
      iVar2 = iVar2 + 1;
      plVar7 = plVar7 + 0x19;
      if (0x7f < iVar2) {
        return CONCAT71((int7)((ulonglong)uVar6 >> 8),1);
      }
    }
  }
  uVar5 = Listener_CloseListenSocket(param_1);
LAB_7ff6ce730ee1:
  return uVar5 & 0xffffffffffffff00;
}



// ===== sub_30FA0  Listener_CloseListenSocket  size=64 =====

void Listener_CloseListenSocket(longlong *param_1)

{
  SOCKET s;
  
  LOCK();
  s = param_1[4];
  param_1[4] = 0xffffffffffffffff;
  UNLOCK();
  if (s != 0xffffffffffffffff) {
    closesocket(s);
    param_1[3] = 0;
    RefCnt_Release(param_1,L"source\\Listener.cpp",0x71);
  }
  return;
}



// ===== sub_30FE0  Listener_OnAccept  size=173 =====

undefined8 Listener_OnAccept(longlong param_1,longlong param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  
  if ((param_2 == 0) || (*(int *)(param_2 + 0x20) != 2)) {
    LogWrite(0,(ushort *)L"source\\Listener.cpp",0x77,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Listener.cpp",0x77,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Listener.cpp",0x77,"");
  }
  uVar1 = Listener_CompleteAccept(param_1,param_2);
  if (((char)uVar1 == '\0') && (*(SOCKET *)(param_2 + 0x30) != 0xffffffffffffffff)) {
    closesocket(*(SOCKET *)(param_2 + 0x30));
    *(undefined8 *)(param_2 + 0x30) = 0xffffffffffffffff;
  }
  *(undefined8 *)(param_2 + 0x30) = 0xffffffffffffffff;
  uVar2 = Listener_PostAccept(param_1,*(int *)(param_2 + 0x28));
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}



// ===== sub_31090  Listener_OnFailedEvent  size=135 =====

undefined8 Listener_OnFailedEvent(longlong param_1,longlong param_2)

{
  undefined4 uVar1;
  int err;
  undefined8 uVar2;
  
  uVar1 = **(undefined4 **)(param_1 + 0x18);
  err = WSAGetLastError();
  LogWrite0((ushort *)L"source\\Listener.cpp",0x90,err,
            (ushort *)
            L"[listener], handle failed event received, port:%d, id:%u, socket:%I64x, internal:%I64x"
            ,uVar1,*(undefined4 *)(param_2 + 0x28),*(undefined8 *)(param_2 + 0x30),
            *(undefined8 *)param_2);
  closesocket(*(SOCKET *)(param_2 + 0x30));
  *(undefined8 *)(param_2 + 0x30) = 0xffffffffffffffff;
  uVar2 = Listener_PostAccept(param_1,*(int *)(param_2 + 0x28));
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}



// ===== sub_31120  Listener_PostAccept  size=281 =====

ulonglong Listener_PostAccept(longlong param_1,int param_2)

{
  int iVar1;
  longlong lVar2;
  ulonglong extraout_RAX;
  undefined8 uVar3;
  undefined4 extraout_var;
  undefined4 extraout_var_00;
  longlong lVar4;
  undefined4 local_res10 [6];
  
  lVar4 = (longlong)param_2 * 200;
  if (*(longlong *)(lVar4 + 0x58 + param_1) == -1) {
    lVar2 = WSASocketW(2,1,6,0,0,1);
    *(longlong *)(lVar4 + 0x58 + param_1) = lVar2;
    if (lVar2 == -1) {
      iVar1 = WSAGetLastError();
      LogWrite0((ushort *)L"source\\Listener.cpp",0xa0,iVar1,(ushort *)L"WSASocket()");
      return extraout_RAX & 0xffffffffffffff00;
    }
  }
  local_res10[0] = 0;
  uVar3 = (*DAT_7ff6ce7b79e8)(*(undefined8 *)(param_1 + 0x20),
                              *(undefined8 *)(lVar4 + 0x58 + param_1),lVar4 + 0x60 + param_1,0,0x20,
                              0x20,local_res10,lVar4 + 0x28 + param_1);
  if ((int)uVar3 == 0) {
    iVar1 = WSAGetLastError();
    uVar3 = CONCAT44(extraout_var,iVar1);
    if (iVar1 != 0x3e5) {
      LogWrite0((ushort *)L"source\\Listener.cpp",0xae,iVar1,(ushort *)L"AcceptEx()");
      iVar1 = closesocket(*(SOCKET *)(lVar4 + 0x58 + param_1));
      *(undefined8 *)(lVar4 + 0x58 + param_1) = 0xffffffffffffffff;
      return CONCAT44(extraout_var_00,iVar1) & 0xffffffffffffff00;
    }
  }
  return CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
}



// ===== sub_31240  Listener_CompleteAccept  size=713 =====

ulonglong Listener_CompleteAccept(longlong param_1,longlong param_2)

{
  undefined4 *puVar1;
  u_short uVar2;
  int iVar3;
  ulonglong extraout_RAX;
  ulonglong extraout_RAX_00;
  longlong *plVar4;
  LPWSTR pWVar5;
  ulonglong extraout_RAX_01;
  undefined8 uVar6;
  uint7 extraout_var;
  undefined4 extraout_var_00;
  char local_res8 [8];
  undefined1 local_res10 [8];
  undefined1 local_res18 [8];
  longlong local_res20;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar8;
  undefined1 *puVar7;
  undefined8 in_stack_ffffffffffffffb0;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined1 local_38 [24];
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffb0 >> 0x20);
  if ((param_2 == 0) || (0x7f < *(uint *)(param_2 + 0x28))) {
    LogWrite(0,(ushort *)L"source\\Listener.cpp",0xba,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Listener.cpp",0xba,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Listener.cpp",0xba,"");
  }
  puVar1 = *(undefined4 **)(param_1 + 0x18);
  if (*(char *)(puVar1 + 4) == '\0') {
    LogWrite(0,(ushort *)L"source\\Listener.cpp",0xbe,
             (ushort *)L"[listener], port is not opened, id:%d, port:%d",CONCAT44(uVar8,*puVar1),
             CONCAT44(uVar9,(uint)*(ushort *)(puVar1 + 1)));
    return extraout_RAX & 0xffffffffffffff00;
  }
  iVar3 = setsockopt(*(SOCKET *)(param_2 + 0x30),0xffff,0x700b,(char *)(param_1 + 0x20),8);
  if (iVar3 == -1) {
    iVar3 = WSAGetLastError();
    LogWrite0((ushort *)L"source\\Listener.cpp",0xc5,iVar3,(ushort *)L"setsockopt()");
    return extraout_RAX_00 & 0xffffffffffffff00;
  }
  local_res8[0] = '\0';
  local_res8[1] = '\0';
  local_res8[2] = '\0';
  local_res8[3] = '\0';
  setsockopt(*(SOCKET *)(param_1 + 0x58),0xffff,0x1002,local_res8,4);
  setsockopt(*(SOCKET *)(param_1 + 0x58),0xffff,0x1001,local_res8,4);
  plVar4 = &local_res20;
  puVar7 = local_38;
  (*DAT_7ff6ce7b79f0)(param_2 + 0x38,*(undefined4 *)(param_2 + 0xb8),*(undefined4 *)(param_2 + 0xbc)
                      ,*(undefined4 *)(param_2 + 0xc0),puVar7,local_res18,plVar4,local_res10);
  uVar10 = (undefined4)((ulonglong)plVar4 >> 0x20);
  uVar9 = (undefined4)((ulonglong)puVar7 >> 0x20);
  uVar8 = *(undefined4 *)(*(longlong *)(param_1 + 0x18) + 0x14);
  uVar2 = htons(*(u_short *)(local_res20 + 2));
  plVar4 = Port_CreateSession(*(undefined4 **)(param_1 + 0x18),(undefined8 *)(param_2 + 0x30),
                              (in_addr)((_union_1248 *)(local_res20 + 4))->S_un_b,uVar2,uVar8);
  if (plVar4 == (longlong *)0x0) {
    uVar8 = **(undefined4 **)(param_1 + 0x18);
    uVar2 = htons(*(u_short *)(local_res20 + 2));
    pWVar5 = IpToWideString((in_addr)((_union_1248 *)(local_res20 + 4))->S_un_b);
    LogWrite(0,(ushort *)L"source\\Listener.cpp",0xe0,
             (ushort *)L"[listener], cannot make new session, port:%d, remote-address:(%s:%d)",
             CONCAT44(uVar9,uVar8),pWVar5,CONCAT44(uVar10,(uint)uVar2));
    return extraout_RAX_01 & 0xffffffffffffff00;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(plVar4 + 3));
  uVar6 = Session_StartRecv((longlong)plVar4);
  LeaveCriticalSection((LPCRITICAL_SECTION)(plVar4 + 3));
  if ((char)uVar6 == '\0') {
    RefCnt_Release(plVar4,L"source\\Listener.cpp",0xe6);
    Port_RemoveBySession(*(undefined4 **)(param_1 + 0x18),plVar4);
    return (ulonglong)extraout_var << 8;
  }
  iVar3 = RefCnt_Release(plVar4,L"source\\Listener.cpp",0xeb);
  return CONCAT71((int7)(CONCAT44(extraout_var_00,iVar3) >> 8),1);
}



// ===== sub_31510  Unverified_31510  size=6 =====

undefined8 Unverified_31510(void)

{
  return 0x14;
}



// ===== sub_31520  Unverified_RoundedSize  size=18 =====

int Unverified_RoundedSize(longlong param_1,int param_2)

{
  return ((*(int *)(param_1 + 0x18) + -1 + param_2) / *(int *)(param_1 + 0x18)) *
         *(int *)(param_1 + 0x1c);
}


