// #### module: Connection.cpp   (7 functions) ####

// ===== sub_2A7E0  Session_OnSendComplete  size=202 =====

ulonglong Session_OnSendComplete(longlong param_1)

{
  uint uVar1;
  longlong lVar2;
  int err;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined4 extraout_var;
  ulonglong extraout_RAX;
  undefined4 local_res8 [8];
  
  uVar1 = *(uint *)(param_1 + 0x50);
  uVar3 = (ulonglong)uVar1;
  if (((uVar1 == 5) || (uVar1 == 1)) &&
     (uVar3 = *(ulonglong *)(param_1 + 0x40), *(longlong *)(uVar3 + 8) != -1)) {
    uVar3 = SessionSendBuffer_RemoveSent(*(longlong *)(param_1 + 0x48));
    if (uVar3 == 0) {
      if (*(int *)(param_1 + 0x50) != 1) {
        *(undefined1 *)(param_1 + 0x59) = 0;
        return 1;
      }
    }
    else {
      lVar2 = *(longlong *)(*(longlong *)(param_1 + 0x40) + 8);
      if (lVar2 != -1) {
        local_res8[0] = 0;
        uVar4 = WSASend(lVar2,*(undefined8 *)(*(longlong *)(uVar3 + 0x30) + 0x10),
                        *(undefined4 *)(*(longlong *)(uVar3 + 0x30) + 8),local_res8,0,uVar3,0);
        if ((int)uVar4 == -1) {
          err = WSAGetLastError();
          uVar4 = CONCAT44(extraout_var,err);
          if (err != 0x3e5) {
            LogWrite0((ushort *)L"source\\Connection.cpp",0xe1,err,(ushort *)L"WSASend()");
            return extraout_RAX & 0xffffffffffffff00;
          }
        }
        *(undefined1 *)(param_1 + 0x59) = 1;
        return CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
      }
    }
  }
  return uVar3 & 0xffffffffffffff00;
}



// ===== sub_305F0  Connection_Accept  size=338 =====

ulonglong Connection_Accept(longlong param_1,ULONG_PTR param_2,HANDLE param_3,int param_4,
                           short param_5)

{
  DWORD err;
  HANDLE pvVar1;
  ulonglong extraout_RAX;
  ulonglong extraout_RAX_00;
  ulonglong uVar2;
  undefined8 in_stack_ffffffffffffffd8;
  undefined4 uVar3;
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20);
  if (*(longlong *)(param_1 + 8) != -1) {
    LogWrite(0,(ushort *)L"source\\Connection.cpp",0x2e,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Connection.cpp",0x2e,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Connection.cpp",0x2e,"");
  }
  if (((param_3 == (HANDLE)0xffffffffffffffff) || (param_4 == 0)) ||
     (pvVar1 = (HANDLE)0x0, param_5 == 0)) {
    Assert_FailW((ushort *)L"source\\Connection.cpp",0x32,
                 (ushort *)
                 L"[connection], Accept failed, invalid parameter SOCKET:0x%I64x, ipaddress:%d, port:%d"
                 ,param_3,CONCAT44(uVar3,param_4),(uint)(ushort)param_5);
    LogWrite(0,(ushort *)L"source\\Connection.cpp",0x32,
             (ushort *)
             L"[connection], Accept failed, invalid parameter SOCKET:0x%I64x, ipaddress:%d, port:%d"
             ,param_3,param_4,(uint)(ushort)param_5);
    uVar2 = extraout_RAX_00;
  }
  else {
    if (DAT_7ff6ce7b79d0 != 0) {
      pvVar1 = *(HANDLE *)(DAT_7ff6ce7b79d0 + 0xd8);
    }
    pvVar1 = CreateIoCompletionPort(param_3,pvVar1,param_2,0);
    if (pvVar1 != (HANDLE)0x0) {
      *(HANDLE *)(param_1 + 8) = param_3;
      *(int *)(param_1 + 0x10) = param_4;
      *(short *)(param_1 + 0x14) = param_5;
      return CONCAT71((int7)((ulonglong)pvVar1 >> 8),1);
    }
    err = GetLastError();
    LogWrite0((ushort *)L"source\\Connection.cpp",0x39,err,(ushort *)L"CreateIoCompletionPort");
    uVar2 = extraout_RAX;
  }
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_30750  Connection_ConnectAndAssociate  size=481 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong Connection_ConnectAndAssociate(longlong param_1,longlong param_2,char param_3)

{
  u_short uVar1;
  DWORD err;
  int iVar2;
  HANDLE FileHandle;
  HANDLE pvVar3;
  undefined4 extraout_var;
  ulonglong uVar4;
  undefined4 extraout_var_00;
  undefined4 extraout_var_01;
  undefined8 extraout_RAX;
  undefined8 uVar5;
  undefined1 auStack_78 [32];
  undefined8 local_58;
  LPWSTR local_50;
  longlong local_48;
  int local_38 [2];
  undefined1 local_30 [8];
  char local_28 [8];
  ulonglong local_20;
  
  local_20 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_78;
  if (*(longlong *)(param_1 + 8) != -1) {
    LogWrite(0,(ushort *)L"source\\Connection.cpp",0x67,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Connection.cpp",0x67,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Connection.cpp",0x67,"");
  }
  if (*(longlong *)(param_2 + 0x30) == -1) {
    FileHandle = (HANDLE)Connection_CreateConnectSocket(param_3);
    if (FileHandle != (HANDLE)0xffffffffffffffff) {
      if (DAT_7ff6ce7b79d0 == 0) {
        pvVar3 = (HANDLE)0x0;
      }
      else {
        pvVar3 = *(HANDLE *)(DAT_7ff6ce7b79d0 + 0xd8);
      }
      pvVar3 = CreateIoCompletionPort(FileHandle,pvVar3,*(ULONG_PTR *)(param_2 + 0x28),0);
      if (pvVar3 != (HANDLE)0x0) {
        *(HANDLE *)(param_2 + 0x30) = FileHandle;
        goto LAB_7ff6ce73083d;
      }
      err = GetLastError();
      LogWrite0((ushort *)L"source\\Connection.cpp",0x7a,err,(ushort *)L"CreateIoCompletionPort");
      iVar2 = closesocket((SOCKET)FileHandle);
      FileHandle = (HANDLE)CONCAT44(extraout_var,iVar2);
    }
    uVar4 = (ulonglong)FileHandle & 0xffffffffffffff00;
  }
  else {
LAB_7ff6ce73083d:
    local_50 = (LPWSTR)0x0;
    local_58 = (ulonglong)local_58._4_4_ << 0x20;
    local_48 = param_2;
    iVar2 = (*DAT_7ff6ce7b79f8)(*(undefined8 *)(param_2 + 0x30),param_2 + 0x38,0x10);
    if ((iVar2 == 0) && (iVar2 = WSAGetLastError(), iVar2 != 0x3e5)) {
      LogWrite0((ushort *)L"source\\Connection.cpp",0x8a,iVar2,(ushort *)L"ConnectEx()");
      iVar2 = closesocket(*(SOCKET *)(param_2 + 0x30));
      *(undefined8 *)(param_2 + 0x30) = 0xffffffffffffffff;
      return CONCAT44(extraout_var_00,iVar2) & 0xffffffffffffff00;
    }
    local_38[0] = 0x10;
    local_30._0_2_ = 0;
    local_30[2] = '\0';
    local_30[3] = '\0';
    local_30[4] = '\0';
    local_30[5] = '\0';
    local_30[6] = '\0';
    local_30[7] = '\0';
    local_28[0] = '\0';
    local_28[1] = '\0';
    local_28[2] = '\0';
    local_28[3] = '\0';
    local_28[4] = '\0';
    local_28[5] = '\0';
    local_28[6] = '\0';
    local_28[7] = '\0';
    iVar2 = getsockname(*(SOCKET *)(param_2 + 0x30),(sockaddr *)local_30,local_38);
    uVar5 = CONCAT44(extraout_var_01,iVar2);
    if (iVar2 != -1) {
      uVar1 = htons(local_30._2_2_);
      local_50 = IpToWideString((in_addr)local_30._4_4_);
      local_48 = CONCAT44(local_48._4_4_,(uint)uVar1);
      local_58 = param_1;
      LogWrite(1,(ushort *)L"source\\Connection.cpp",0x97,
               (ushort *)L"[session], test, reconnect, this:%p, addr:(%s:%d)");
      uVar5 = extraout_RAX;
    }
    uVar4 = CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
  }
  return uVar4;
}



// ===== sub_30940  Connection_CompleteAsyncConnect  size=178 =====

ulonglong Connection_CompleteAsyncConnect(longlong param_1,longlong param_2)

{
  u_short uVar1;
  int iVar2;
  undefined4 extraout_var_00;
  undefined6 extraout_var;
  
  iVar2 = setsockopt(*(SOCKET *)(param_2 + 0x30),0xffff,0x7010,(char *)0x0,0);
  if (iVar2 == -1) {
    iVar2 = WSAGetLastError();
    LogWrite0((ushort *)L"source\\Connection.cpp",0xa1,iVar2,(ushort *)L"setsocketopt()");
    iVar2 = closesocket(*(SOCKET *)(param_2 + 0x30));
    *(undefined8 *)(param_2 + 0x30) = 0xffffffffffffffff;
    return CONCAT44(extraout_var_00,iVar2) & 0xffffffffffffff00;
  }
  *(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_2 + 0x30);
  *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(param_2 + 0x3c);
  uVar1 = htons(*(u_short *)(param_2 + 0x3a));
  *(u_short *)(param_1 + 0x14) = uVar1;
  *(undefined8 *)(param_2 + 0x50) = 0;
  *(undefined1 *)(param_2 + 0x48) = 1;
  *(undefined8 *)(param_2 + 0x30) = 0xffffffffffffffff;
  return CONCAT71((int7)(CONCAT62(extraout_var,uVar1) >> 8),1);
}



// ===== sub_30A00  Connection_AsyncRecv  size=126 =====

ulonglong Connection_AsyncRecv(longlong param_1,longlong param_2)

{
  int err;
  undefined8 uVar1;
  undefined4 extraout_var;
  ulonglong extraout_RAX;
  undefined4 local_res8 [4];
  undefined4 local_res18 [4];
  
  if (*(longlong *)(param_1 + 8) == -1) {
LAB_7ff6ce730a70:
    return param_2 & 0xffffffffffffff00;
  }
  local_res18[0] = 0;
  local_res8[0] = 0;
  uVar1 = WSARecv(*(longlong *)(param_1 + 8),param_2 + 0x30,1,local_res18,local_res8,param_2,0);
  if ((int)uVar1 == -1) {
    err = WSAGetLastError();
    uVar1 = CONCAT44(extraout_var,err);
    if (err != 0x3e5) {
      LogWrite0((ushort *)L"source\\Connection.cpp",0xbe,err,(ushort *)L"WSARecv()");
      param_2 = extraout_RAX;
      goto LAB_7ff6ce730a70;
    }
  }
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}



// ===== sub_30A80  Connection_AsyncSend  size=122 =====

ulonglong Connection_AsyncSend(longlong param_1,longlong param_2)

{
  int err;
  undefined8 uVar1;
  undefined4 extraout_var;
  ulonglong extraout_RAX;
  undefined4 local_res8 [8];
  
  if (*(longlong *)(param_1 + 8) == -1) {
LAB_7ff6ce730aec:
    return param_2 & 0xffffffffffffff00;
  }
  local_res8[0] = 0;
  uVar1 = WSASend(*(longlong *)(param_1 + 8),*(undefined8 *)(*(longlong *)(param_2 + 0x30) + 0x10),
                  *(undefined4 *)(*(longlong *)(param_2 + 0x30) + 8),local_res8,0,param_2,0);
  if ((int)uVar1 == -1) {
    err = WSAGetLastError();
    uVar1 = CONCAT44(extraout_var,err);
    if (err != 0x3e5) {
      LogWrite0((ushort *)L"source\\Connection.cpp",0xe1,err,(ushort *)L"WSASend()");
      param_2 = extraout_RAX;
      goto LAB_7ff6ce730aec;
    }
  }
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}



// ===== sub_30B00  Connection_CreateConnectSocket  size=386 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

SOCKET Connection_CreateConnectSocket(char param_1)

{
  int iVar1;
  SOCKET s;
  int line;
  wchar_t *api;
  undefined1 auStackY_58 [32];
  char local_28 [8];
  sockaddr local_20;
  ulonglong local_10;
  
  local_10 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_58;
  s = WSASocketW(2,1,6);
  if (s == 0xffffffffffffffff) {
    iVar1 = WSAGetLastError();
    LogWrite0((ushort *)L"source\\Connection.cpp",0xfb,iVar1,(ushort *)L"WSASocket()");
    return 0xffffffffffffffff;
  }
  local_28[0] = '\0';
  local_28[1] = '\0';
  local_28[2] = '\0';
  local_28[3] = '\0';
  setsockopt(s,0xffff,0x1002,local_28,4);
  setsockopt(s,0xffff,0x1001,local_28,4);
  if (param_1 == '\0') {
    local_28[4] = '\0';
    local_28[5] = '\0';
    local_28[6] = '\0';
    local_28[7] = '\0';
    iVar1 = setsockopt(s,6,1,local_28 + 4,4);
    if (iVar1 == -1) {
      iVar1 = WSAGetLastError();
      api = L"setsockopt(), setup TCP_NODELAY opt failed";
      line = 0x108;
      goto LAB_7ff6ce730c08;
    }
  }
  local_20.sa_data[6] = '\0';
  local_20.sa_data[7] = '\0';
  local_20.sa_data[8] = '\0';
  local_20.sa_data[9] = '\0';
  local_20.sa_data[10] = '\0';
  local_20.sa_data[0xb] = '\0';
  local_20.sa_data[0xc] = '\0';
  local_20.sa_data[0xd] = '\0';
  local_20.sa_family = 2;
  local_20.sa_data[0] = '\0';
  local_20.sa_data[1] = '\0';
  local_20.sa_data[2] = '\0';
  local_20.sa_data[3] = '\0';
  local_20.sa_data[4] = '\0';
  local_20.sa_data[5] = '\0';
  iVar1 = bind(s,&local_20,0x10);
  if (iVar1 != -1) {
    return s;
  }
  iVar1 = WSAGetLastError();
  api = L"bind()";
  line = 0x114;
LAB_7ff6ce730c08:
  LogWrite0((ushort *)L"source\\Connection.cpp",line,iVar1,(ushort *)api);
  closesocket(s);
  return 0xffffffffffffffff;
}


