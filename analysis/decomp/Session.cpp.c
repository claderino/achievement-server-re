// #### module: Session.cpp   (18 functions) ####

// ===== sub_28F00  Session_ctor  size=404 =====

undefined8 * Session_ctor(undefined8 *param_1,undefined4 param_2,longlong *param_3)

{
  undefined4 uVar1;
  longlong lVar2;
  undefined8 uVar3;
  longlong *plVar4;
  undefined8 uVar5;
  
  uVar5 = 0xfffffffffffffffe;
  *(undefined4 *)((longlong)param_1 + 0xc) = 1;
  *(undefined4 *)(param_1 + 1) = 10;
  uVar3 = 0;
  param_1[2] = 0;
  *param_1 = &PTR_Session_DtorThunk_7ff6ce792da0;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 3));
  param_1[0x12] = &PTR_LAB_7ff6ce794a30;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  *(undefined4 *)(param_1 + 1) = 0x70a;
  param_1[0xd] = 0;
  param_1[0x1c] = 0;
  param_1[9] = 0;
  param_1[0x17] = 0;
  param_1[0x18] = 0;
  param_1[0x19] = 0;
  param_1[10] = 0;
  param_1[0xe] = 0;
  param_1[0x1d] = 0;
  *(undefined4 *)(param_1 + 0xf) = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  *(undefined4 *)(param_1 + 0x20) = 0;
  param_1[0x21] = 0;
  param_1[0x22] = 0;
  param_1[0x23] = 0;
  param_1[0x24] = 0;
  param_1[0x1e] = 0;
  param_1[0xc] = 0;
  param_1[0x1f] = 0;
  *(undefined2 *)(param_1 + 0xb) = 0;
  *(undefined1 *)((longlong)param_1 + 0x5a) = 0;
  *(undefined1 *)(param_1 + 0x1a) = 0;
  StaticPageMemory_Init((longlong)(param_1 + 0x12),(longlong)param_1,&PTR_PTR_7ff6ce7b06d8);
  if (param_3 != (longlong *)0x0) {
    lVar2 = (**(code **)*param_3)(param_3);
    if (lVar2 != 0) {
      lVar2 = param_1[0x12];
      uVar3 = (**(code **)*param_3)(param_3);
      uVar3 = (**(code **)(lVar2 + 0x18))(param_1 + 0x12,uVar3,L"source\\Session.cpp",0x45,uVar5);
    }
    plVar4 = (longlong *)(**(code **)(*param_3 + 8))(param_3,uVar3);
    param_1[0x1d] = plVar4;
    uVar1 = (**(code **)(*plVar4 + 0x20))(plVar4);
    *(undefined4 *)(param_1 + 0xf) = uVar1;
  }
  *(undefined4 *)(param_1 + 0xe) = param_2;
  return param_1;
}



// ===== sub_290A0  Session_ReleaseResources  size=575 =====

void Session_ReleaseResources
               (undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  int iVar3;
  longlong *plVar4;
  
  *param_1 = &PTR_Session_DtorThunk_7ff6ce792da0;
  if ((param_1[0x17] != 0) &&
     (plVar1 = *(longlong **)(param_1[0x17] + 0x70), plVar1 != (longlong *)0x0)) {
    (**(code **)(*plVar1 + 0x10))(plVar1,param_1,param_3,param_4,0xfffffffffffffffe);
  }
  lVar2 = param_1[8];
  if (lVar2 != 0) {
    if (*(SOCKET *)(lVar2 + 8) != 0xffffffffffffffff) {
      closesocket(*(SOCKET *)(lVar2 + 8));
      *(undefined8 *)(lVar2 + 8) = 0xffffffffffffffff;
    }
    param_1[8] = 0;
  }
  if ((longlong *)param_1[0x18] != (longlong *)0x0) {
    RefCnt_Release((longlong *)param_1[0x18],L"source\\Session.cpp",0x6f);
    param_1[0x18] = 0;
  }
  param_1[0x19] = 0;
  param_1[0x1c] = 0;
  if (param_1[9] != 0) {
    SessionSendBuffer_Clear(param_1[9]);
    param_1[9] = 0;
  }
  param_1[0x1b] = 0;
  plVar1 = (longlong *)param_1[0x1d];
  if (plVar1 != (longlong *)0x0) {
    if ((plVar1 < (longlong *)param_1[0x13]) ||
       (plVar4 = plVar1, (longlong *)param_1[0x14] <= plVar1)) {
      plVar4 = (longlong *)0x0;
    }
    (**(code **)(*plVar1 + 0x10))(plVar1,plVar4);
    param_1[0x1d] = 0;
  }
  plVar1 = (longlong *)param_1[0x1e];
  if (plVar1 != (longlong *)0x0) {
    if ((plVar1 < (longlong *)param_1[0x13]) ||
       (plVar4 = plVar1, (longlong *)param_1[0x14] <= plVar1)) {
      plVar4 = (longlong *)0x0;
    }
    (**(code **)(*plVar1 + 0x18))(plVar1,plVar4);
    param_1[0x1e] = 0;
  }
  if ((longlong *)param_1[0x1f] != (longlong *)0x0) {
    RefCnt_Release((longlong *)param_1[0x1f],L"source\\Session.cpp",0xb6);
    param_1[0x1f] = 0;
  }
  param_1[0x21] = 0;
  plVar1 = (longlong *)param_1[0x22];
  if (plVar1 != (longlong *)0x0) {
    iVar3 = (**(code **)*plVar1)(plVar1);
    if ((iVar3 == 0) || ((iVar3 != 1 && (((iVar3 == 2 || (iVar3 == 3)) || (iVar3 == 4)))))) {
      (**(code **)(*plVar1 + 0x30))(plVar1,0);
    }
    (**(code **)(param_1[0x12] + 0x38))(param_1 + 0x12,plVar1,L"source\\Session.cpp",0x50f);
    param_1[0x22] = 0;
  }
  plVar1 = (longlong *)param_1[0x23];
  if (plVar1 != (longlong *)0x0) {
    iVar3 = (**(code **)*plVar1)(plVar1);
    if ((iVar3 == 0) || ((iVar3 != 1 && (((iVar3 == 2 || (iVar3 == 3)) || (iVar3 == 4)))))) {
      (**(code **)(*plVar1 + 0x30))(plVar1,0);
    }
    (**(code **)(param_1[0x12] + 0x38))(param_1 + 0x12,plVar1,L"source\\Session.cpp",0x50f);
    param_1[0x23] = 0;
  }
  param_1[0x24] = 0;
  param_1[0xd] = 0;
  param_1[0x17] = 0;
  *(undefined4 *)((longlong)param_1 + 0x54) = 0;
  *(undefined4 *)((longlong)param_1 + 0x74) = 0;
  param_1[0x12] = &PTR_LAB_7ff6ce7949e0;
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 3));
  RefCntObject_Ctor(param_1);
  return;
}



// ===== sub_292E0  Session_Initialize  size=431 =====

ulonglong Session_Initialize(longlong param_1,undefined8 param_2,undefined8 param_3,
                            undefined4 param_4)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  
  puVar1 = (undefined8 *)(param_1 + 0x188);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *(undefined8 *)(param_1 + 400) = 0xffffffffffffffff;
    *(undefined4 *)(param_1 + 0x198) = 0;
    *puVar1 = &PTR_Connection_dtor_7ff6ce794f48;
    *(undefined2 *)(param_1 + 0x19c) = 0;
  }
  *(undefined8 **)(param_1 + 0x40) = puVar1;
  puVar1 = (undefined8 *)(param_1 + 0x1000);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *(undefined4 *)(param_1 + 0x1048) = 0;
    *puVar1 = &PTR_LAB_7ff6ce794d00;
    *(undefined8 *)(param_1 + 0x1008) = 0;
    *(undefined8 *)(param_1 + 0x1010) = 0;
    *(undefined8 *)(param_1 + 0x1018) = 0;
    *(undefined8 *)(param_1 + 0x1020) = 0;
    *(undefined8 *)(param_1 + 0x1028) = 0;
    *(undefined8 *)(param_1 + 0x1038) = 0;
    *(undefined8 *)(param_1 + 0x1040) = 0;
    *(undefined4 *)(param_1 + 0x1028) = 0x10;
    *(longlong *)(param_1 + 0x1030) = param_1;
  }
  puVar3 = (undefined8 *)(param_1 + 0x1a0);
  *(undefined8 **)(param_1 + 0xe0) = puVar1;
  if (puVar3 == (undefined8 *)0x0) {
    puVar3 = (undefined8 *)0x0;
  }
  else {
    *puVar3 = &PTR_PagePoolManager_Ctor_7ff6ce794cf8;
    *(undefined8 *)(param_1 + 0x1a8) = 0;
    *(undefined8 *)(param_1 + 0x1b0) = 0;
    *(undefined8 *)(param_1 + 0x1b8) = 0;
    *(undefined8 *)(param_1 + 0x1c0) = 0;
    *(undefined8 *)(param_1 + 0x1c8) = 0;
    *(undefined4 *)(param_1 + 0x1c8) = 0x12;
    *(longlong *)(param_1 + 0x1d0) = param_1;
    *(undefined8 *)(param_1 + 0x1d8) = 0;
    *(undefined8 *)(param_1 + 0x1e0) = *(undefined8 *)(param_1 + 0xe8);
    *(undefined8 *)(param_1 + 0x238) = 0;
    *(undefined8 *)(param_1 + 0x240) = 0;
    puVar1 = memset((void *)(param_1 + 0x1e8),0,0x50);
  }
  *(undefined8 **)(param_1 + 0x48) = puVar3;
  if ((((*(longlong *)(param_1 + 0x40) == 0) || (*(longlong *)(param_1 + 0xe0) == 0)) ||
      (puVar3 == (undefined8 *)0x0)) ||
     (puVar1 = (undefined8 *)SessionSendBuffer_Initialize((longlong)puVar3,param_1 + 0x800),
     (char)puVar1 == '\0')) {
    return (ulonglong)puVar1 & 0xffffffffffffff00;
  }
  *(undefined8 *)(param_1 + 0x68) = param_3;
  *(undefined8 *)(param_1 + 0xb8) = param_2;
  *(undefined8 *)(param_1 + 0x80) = 0;
  *(undefined8 *)(param_1 + 0x88) = 0;
  *(undefined4 *)(param_1 + 0x100) = param_4;
  *(undefined8 *)(param_1 + 0x108) = 0;
  *(undefined8 *)(param_1 + 0x110) = 0;
  *(undefined8 *)(param_1 + 0x118) = 0;
  *(undefined8 *)(param_1 + 0x120) = 0;
  uVar2 = (**(code **)(**(longlong **)(param_1 + 0xe8) + 0x18))();
  *(undefined2 *)(param_1 + 0x58) = 0;
  *(undefined1 *)(param_1 + 0x5a) = 0;
  *(undefined1 *)(param_1 + 0xd0) = 0;
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}



// ===== sub_29490  Session_OnAccept  size=577 =====

undefined8
Session_OnAccept(ULONG_PTR param_1,undefined4 *param_2,ulonglong param_3,undefined8 *param_4,
                in_addr param_5,short param_6,undefined4 param_7)

{
  byte *pbVar1;
  longlong *plVar2;
  longlong lVar3;
  SOCKET s;
  undefined8 uVar4;
  char cVar5;
  int iVar6;
  undefined8 uVar7;
  ulonglong extraout_RAX;
  ulonglong uVar8;
  ulonglong extraout_RAX_00;
  ULONGLONG UVar9;
  LPWSTR pWVar10;
  undefined8 extraout_RAX_01;
  ushort uVar11;
  undefined8 in_stack_ffffffffffffffa8;
  undefined4 uVar12;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar13;
  
  uVar12 = (undefined4)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
  uVar13 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  uVar7 = Session_Initialize(param_1,param_2,param_3,param_7);
  if ((char)uVar7 == '\0') {
    return uVar7;
  }
  plVar2 = *(longlong **)(*(longlong *)(param_1 + 0xb8) + 0x70);
  (**(code **)(*plVar2 + 8))(plVar2,param_1);
  uVar7 = Connection_Accept(*(longlong *)(param_1 + 0x40),param_1,(HANDLE)*param_4,(int)param_5.S_un
                            ,param_6);
  if ((char)uVar7 == '\0') {
    uVar7 = *(undefined8 *)(param_1 + 0x68);
    iVar6 = WSAGetLastError();
    LogWrite(0,(ushort *)L"source\\Session.cpp",0x1c0,
             (ushort *)L"[session], Connection::Accept failed, id:%I64x, this:%p, error:%d",uVar7,
             param_1,CONCAT44(uVar13,iVar6));
    uVar8 = extraout_RAX & 0xffffffffffffff00;
  }
  else {
    *param_4 = 0xffffffffffffffff;
    *(undefined4 *)(param_1 + 0x50) = 5;
    cVar5 = (**(code **)(**(longlong **)(param_2 + 0x1c) + 0x18))
                      (*(longlong **)(param_2 + 0x1c),param_1);
    if (cVar5 == '\0') {
      lVar3 = *(longlong *)(param_1 + 0x40);
      s = *(SOCKET *)(lVar3 + 8);
      if (s != 0xffffffffffffffff) {
        closesocket(s);
        *(undefined8 *)(lVar3 + 8) = 0xffffffffffffffff;
      }
      *(undefined4 *)(param_1 + 0x50) = 0;
      LogWrite(0,(ushort *)L"source\\Session.cpp",0x1cc,
               (ushort *)L"[session], OnAccept failed, id:%I64x, this:%p",
               *(undefined8 *)(param_1 + 0x68),param_1);
      uVar8 = extraout_RAX_00 & 0xffffffffffffff00;
    }
    else {
      if (*(longlong *)(param_2 + 0x1a) != 0) {
        UVar9 = GetTickCount64();
        *(ULONGLONG *)(param_1 + 0x80) = UVar9 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38);
        lVar3 = *(longlong *)(param_2 + 0x1a);
        uVar11 = (ushort)param_3 & 3;
        uVar8 = param_3 >> 2 & 0x3fffffff;
        pbVar1 = (byte *)(uVar8 + *(longlong *)(lVar3 + 0x18));
        *pbVar1 = *pbVar1 & ~(&DAT_7ff6ce757ec8)[(short)uVar11];
        pbVar1 = (byte *)(uVar8 + *(longlong *)(lVar3 + 0x18));
        *pbVar1 = *pbVar1 | '\x01' << (('\x03' - (char)uVar11) * '\x02' & 0x1fU);
        *(ulonglong *)(param_1 + 0x88) =
             CONCAT44((int)uVar8,CONCAT22((ushort)param_3,(short)(param_3 >> 0x20))) &
             0xffffffff0003ffff;
      }
      uVar13 = *param_2;
      uVar7 = *(undefined8 *)(*(longlong *)(param_1 + 0x40) + 8);
      uVar4 = *(undefined8 *)(param_1 + 0x68);
      pWVar10 = IpToWideString(param_5);
      LogWrite(1,(ushort *)L"source\\Session.cpp",0x1d7,
               (ushort *)
               L"[session], accepted from, port id: %u, session id:%I64x, this:%p, ip:%s, port:%d, socket:%p"
               ,CONCAT44(uVar12,uVar13),uVar4,param_1,pWVar10,(uint)(ushort)param_6,uVar7);
      uVar8 = CONCAT71((int7)((ulonglong)extraout_RAX_01 >> 8),1);
    }
  }
  return uVar8;
}



// ===== sub_296E0  Session_TryReconnect  size=510 =====

ulonglong Session_TryReconnect(longlong param_1)

{
  longlong lVar1;
  u_short uVar2;
  LPWSTR pWVar3;
  ulonglong extraout_RAX;
  ULONGLONG UVar4;
  ulonglong extraout_RAX_00;
  undefined8 uVar5;
  ulonglong extraout_RAX_01;
  uint uVar6;
  int line;
  wchar_t *fmt;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar7;
  longlong lVar8;
  
  uVar7 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  uVar5 = *(undefined8 *)(param_1 + 0x68);
  uVar2 = htons(*(u_short *)(*(longlong *)(param_1 + 0xd8) + 0x3a));
  pWVar3 = IpToWideString((in_addr)((_union_1248 *)(*(longlong *)(param_1 + 0xd8) + 0x3c))->S_un_b);
  uVar6 = (uint)uVar2;
  lVar8 = param_1;
  LogWrite(1,(ushort *)L"source\\Session.cpp",0x203,
           (ushort *)
           L"[session], trying to reconnect after %d msec, id:%I64x, this:%p, addr:(%s:%d)",
           CONCAT44(uVar7,5000),uVar5,param_1,pWVar3,uVar6);
  if (DAT_7ff6ce7b7795 == '\0') {
    fmt = L"[session], network module is terminated; cancel reconnect, id:%I64x, this:%p";
    line = 0x207;
  }
  else if ((*(int *)(param_1 + 0x54) == 2) && (*(longlong *)(param_1 + 0xf8) != 0)) {
    if (*(int *)(param_1 + 0x50) != 0) {
      LogWrite(0,(ushort *)L"source\\Session.cpp",0x213,
               (ushort *)
               L"[session], connect is alive; cannot reconnect, id:%I64x, this:%p, state:%d",
               *(undefined8 *)(param_1 + 0x68),param_1,
               CONCAT44((int)((ulonglong)lVar8 >> 0x20),*(int *)(param_1 + 0x50)),pWVar3,uVar6);
      return extraout_RAX & 0xffffffffffffff00;
    }
    if ((0 < *(longlong *)(*(longlong *)(param_1 + 0xd8) + 0x50)) &&
       (UVar4 = GetTickCount64(),
       (longlong)
       (*(longlong *)(*(longlong *)(param_1 + 0xd8) + 0x50) -
       (UVar4 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38))) < 1)) {
      LogWrite(1,(ushort *)L"source\\Session.cpp",0x219,
               (ushort *)L"[session], connect timeout, id:%I64x, this:%p",
               *(undefined8 *)(param_1 + 0x68),param_1,lVar8,pWVar3,uVar6);
      return extraout_RAX_00 & 0xffffffffffffff00;
    }
    lVar1 = DAT_7ff6ce7b7990;
    *(undefined4 *)(param_1 + 0x50) = 4;
    if (*(int *)(param_1 + 0x74) == 0) {
      uVar5 = Session_Connect(param_1);
      return uVar5;
    }
    uVar5 = TimerQueue_Add(*(longlong *)(lVar1 + 0x718),5000,*(longlong *)(param_1 + 0xf8));
    if ((char)uVar5 != '\0') {
      return CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
    }
    fmt = L"[session], reconnect failed; add to global timer error, id:%I64x, this:%p";
    line = 0x224;
  }
  else {
    fmt = L"[session], cannot reconnect session; option is not set or no timer, id:%I64x, this:%p";
    line = 0x20d;
  }
  LogWrite(0,(ushort *)L"source\\Session.cpp",line,(ushort *)fmt,*(undefined8 *)(param_1 + 0x68),
           param_1,lVar8,pWVar3,uVar6);
  return extraout_RAX_01 & 0xffffffffffffff00;
}



// ===== sub_298E0  Session_Connect  size=490 =====

ulonglong Session_Connect(longlong param_1)

{
  int *piVar1;
  longlong lVar2;
  u_short uVar3;
  int iVar4;
  ulonglong extraout_RAX;
  ulonglong extraout_RAX_00;
  undefined8 uVar5;
  LPWSTR pWVar6;
  ulonglong extraout_RAX_01;
  uint uVar7;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar8;
  undefined8 in_stack_ffffffffffffffd8;
  longlong lVar9;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  if (DAT_7ff6ce7b7795 == '\0') {
    LogWrite(0,(ushort *)L"source\\Session.cpp",0x23a,
             (ushort *)
             L"[session], network module is terminated; cancel reconnect, id:%I64x, this:%p",
             *(undefined8 *)(param_1 + 0x68),param_1);
    return extraout_RAX & 0xffffffffffffff00;
  }
  if (*(int *)(param_1 + 0x50) != 4) {
    LogWrite(0,(ushort *)L"source\\Session.cpp",0x240,
             (ushort *)L"[session], invalid state; cancel reconnect, id:%I64x, this:%p, state:%d",
             *(undefined8 *)(param_1 + 0x68),param_1,
             CONCAT44((int)((ulonglong)in_stack_ffffffffffffffd8 >> 0x20),*(int *)(param_1 + 0x50)))
    ;
    return extraout_RAX_00 & 0xffffffffffffff00;
  }
  piVar1 = (int *)(*(longlong *)(param_1 + 0xd8) + 0x58);
  *piVar1 = *piVar1 + 1;
  if (5 < *(int *)(*(longlong *)(param_1 + 0xd8) + 0x58)) {
    closesocket(*(SOCKET *)(*(longlong *)(param_1 + 0xd8) + 0x30));
    *(undefined8 *)(*(longlong *)(param_1 + 0xd8) + 0x30) = 0xffffffffffffffff;
    *(undefined4 *)(*(longlong *)(param_1 + 0xd8) + 0x58) = 0;
  }
  *(undefined4 *)(param_1 + 0x50) = 3;
  *(undefined1 *)(param_1 + 0x5a) = 1;
  *(undefined1 *)(*(longlong *)(param_1 + 0xd8) + 0x48) = 0;
  uVar5 = Connection_ConnectAndAssociate
                    (*(longlong *)(param_1 + 0x40),*(longlong *)(param_1 + 0xd8),
                     *(char *)(*(longlong *)(param_1 + 0xb8) + 0x12));
  if ((char)uVar5 != '\0') {
    return CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
  }
  uVar5 = *(undefined8 *)(param_1 + 0x68);
  uVar3 = htons(*(u_short *)(*(longlong *)(param_1 + 0xd8) + 0x3a));
  pWVar6 = IpToWideString((in_addr)((_union_1248 *)(*(longlong *)(param_1 + 0xd8) + 0x3c))->S_un_b);
  uVar7 = (uint)uVar3;
  lVar9 = param_1;
  LogWrite(1,(ushort *)L"source\\Session.cpp",0x254,
           (ushort *)
           L"[session], trying to reconnect after %d msec, id:%I64x, this:%p, addr:(%s:%d)",
           CONCAT44(uVar8,5000),uVar5,param_1,pWVar6,uVar7);
  lVar2 = DAT_7ff6ce7b7990;
  uVar8 = (undefined4)((ulonglong)lVar9 >> 0x20);
  *(undefined4 *)(param_1 + 0x50) = 4;
  *(undefined1 *)(param_1 + 0x5a) = 0;
  uVar5 = TimerQueue_Add(*(longlong *)(lVar2 + 0x718),5000,*(longlong *)(param_1 + 0xf8));
  if ((char)uVar5 == '\0') {
    uVar5 = *(undefined8 *)(param_1 + 0x68);
    iVar4 = WSAGetLastError();
    LogWrite(0,(ushort *)L"source\\Session.cpp",0x25a,
             (ushort *)
             L"[session], reconnect failed; add to global timer error, id:%I64x, this:%p, error:%d",
             uVar5,param_1,CONCAT44(uVar8,iVar4),pWVar6,uVar7);
    return extraout_RAX_01 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
}



// ===== sub_29AD0  Session_Close  size=469 =====

ulonglong Session_Close(longlong param_1,char param_2)

{
  longlong lVar1;
  SOCKET s;
  ulonglong uVar2;
  undefined8 uVar3;
  undefined8 extraout_RAX;
  ulonglong extraout_RAX_00;
  wchar_t *pwVar4;
  
  if ((*(int *)(param_1 + 0x50) == 2) || (param_2 != '\0')) {
    *(undefined4 *)(param_1 + 0x50) = 2;
LAB_7ff6ce729b28:
    lVar1 = *(longlong *)(param_1 + 0x40);
    s = *(SOCKET *)(lVar1 + 8);
    if (s != 0xffffffffffffffff) {
      closesocket(s);
      *(undefined8 *)(lVar1 + 8) = 0xffffffffffffffff;
    }
  }
  else {
    *(undefined4 *)(param_1 + 0x50) = 1;
    if (*(char *)(param_1 + 0x59) == '\0') goto LAB_7ff6ce729b28;
    LogWrite(1,(ushort *)L"source\\Session.cpp",0x281,
             (ushort *)L"[session], something remain to send, id:%I64x, this:%p",
             *(undefined8 *)(param_1 + 0x68),param_1);
  }
  if (*(int *)(param_1 + 0x50) == 4) {
    if (*(longlong **)(param_1 + 0xf8) != (longlong *)0x0) {
      uVar2 = TimerQueue_Remove(*(longlong *)(DAT_7ff6ce7b7990 + 0x718),
                                *(longlong **)(param_1 + 0xf8));
      pwVar4 = L"false";
      if ((char)uVar2 != '\0') {
        pwVar4 = L"true";
      }
      LogWrite(1,(ushort *)L"source\\Session.cpp",0x292,
               (ushort *)
               L"[session], close called; stop reconnect, id:%I64x, this:%p, state:%d, result:%s",
               *(undefined8 *)(param_1 + 0x68),param_1,*(undefined4 *)(param_1 + 0x50),pwVar4);
      return uVar2 & 0xff;
    }
  }
  else if ((((*(int *)(param_1 + 0x50) != 0) && (*(char *)(param_1 + 0x58) == '\0')) &&
           (*(char *)(param_1 + 0x59) == '\0')) &&
          ((*(char *)(param_1 + 0x5a) == '\0' &&
           (*(longlong *)(*(longlong *)(param_1 + 0x40) + 8) == -1)))) {
    *(undefined4 *)(*(longlong *)(param_1 + 0xe0) + 0x48) = 0;
    SessionSendBuffer_Clear(*(longlong *)(param_1 + 0x48));
    *(undefined4 *)(param_1 + 0x50) = 0;
    if (*(int *)(param_1 + 0x54) == 2) {
      uVar3 = Session_TryReconnect(param_1);
      if ((char)uVar3 != '\0') goto LAB_7ff6ce729c65;
    }
    LogWrite(1,(ushort *)L"source\\Session.cpp",0x2b1,
             (ushort *)L"[session], close called; remove session, id:%I64x, this:%p, state:%d",
             *(undefined8 *)(param_1 + 0x68),param_1,*(undefined4 *)(param_1 + 0x50));
    return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
  }
LAB_7ff6ce729c65:
  LogWrite(1,(ushort *)L"source\\Session.cpp",0x2b6,
           (ushort *)L"[session], close called; don\'t remove session, id:%I64x, this:%p, state:%d",
           *(undefined8 *)(param_1 + 0x68),param_1,*(undefined4 *)(param_1 + 0x50));
  return extraout_RAX_00 & 0xffffffffffffff00;
}



// ===== sub_29CB0  Session_StartRecvLocked  size=60 =====

ulonglong Session_StartRecvLocked(longlong param_1)

{
  ulonglong uVar1;
  
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
  uVar1 = Session_StartRecv(param_1);
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
  return uVar1 & 0xff;
}



// ===== sub_29CF0  Session_StartRecv  size=237 =====

ulonglong Session_StartRecv(longlong param_1)

{
  longlong lVar1;
  int iVar2;
  undefined8 uVar3;
  ulonglong extraout_RAX;
  ulonglong extraout_RAX_00;
  
  if (((*(int *)(param_1 + 0x50) != 5) || (*(longlong *)(*(longlong *)(param_1 + 0x40) + 8) == -1))
     || (lVar1 = *(longlong *)(param_1 + 0xe0), lVar1 == 0)) {
    LogWrite(1,(ushort *)L"source\\Session.cpp",0x2c8,
             (ushort *)L"[session], recv error, not connected, id:%I64x, this:%p, state:%d",
             *(undefined8 *)(param_1 + 0x68),param_1,*(int *)(param_1 + 0x50));
    return extraout_RAX_00 & 0xffffffffffffff00;
  }
  *(int *)(lVar1 + 0x38) = 0xfa8 - *(int *)(lVar1 + 0x48);
  *(ulonglong *)(lVar1 + 0x40) =
       (ulonglong)*(uint *)(*(longlong *)(param_1 + 0xe0) + 0x48) + 0x4c +
       *(longlong *)(param_1 + 0xe0);
  uVar3 = Connection_AsyncRecv(*(longlong *)(param_1 + 0x40),lVar1 + 8);
  if ((char)uVar3 == '\0') {
    uVar3 = *(undefined8 *)(param_1 + 0x68);
    iVar2 = WSAGetLastError();
    LogWrite(0,(ushort *)L"source\\Session.cpp",0x2d3,
             (ushort *)
             L"[session], recv error; Connection::AsyncRecv failed, id:%I64x, this:%p, error:%d",
             uVar3,param_1,iVar2);
    return extraout_RAX & 0xffffffffffffff00;
  }
  *(undefined1 *)(param_1 + 0x58) = 1;
  return CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
}



// ===== sub_29DE0  Session_HandleEvent  size=1025 =====

undefined8 Session_HandleEvent(longlong param_1,longlong param_2,int param_3)

{
  byte *pbVar1;
  undefined1 uVar2;
  longlong *plVar3;
  char cVar4;
  int iVar5;
  longlong extraout_RAX;
  longlong lVar6;
  undefined8 uVar7;
  longlong extraout_RAX_00;
  ulonglong extraout_RAX_01;
  ulonglong extraout_RAX_02;
  ulonglong uVar8;
  ulonglong extraout_RAX_03;
  ULONGLONG UVar9;
  ulonglong extraout_RAX_04;
  longlong extraout_RAX_05;
  ulonglong extraout_RAX_06;
  uint uVar10;
  int line;
  wchar_t *pwVar11;
  longlong lVar12;
  
  iVar5 = *(int *)(param_2 + 0x20);
  if (iVar5 == 3) {
    uVar2 = *(undefined1 *)(*(longlong *)(param_1 + 0xd8) + 0x48);
    uVar8 = Connection_CompleteAsyncConnect
                      (*(longlong *)(param_1 + 0x40),*(longlong *)(param_1 + 0xd8));
    if ((char)uVar8 == '\0') {
      uVar7 = *(undefined8 *)(param_1 + 0x68);
      param_3 = WSAGetLastError();
      pwVar11 = L"[session], CompleteAsyncConnect failed, id:%I64x, this:%p, error:%d";
      iVar5 = 0x324;
LAB_7ff6ce72a06e:
      LogWrite(0,(ushort *)L"source\\Session.cpp",iVar5,(ushort *)pwVar11,uVar7,param_1,param_3);
      return extraout_RAX_04 & 0xffffffffffffff00;
    }
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
    *(undefined4 *)(param_1 + 0x50) = 5;
    *(undefined8 *)(*(longlong *)(param_1 + 0xd8) + 0x50) = 0;
    *(int *)(param_1 + 0x74) = *(int *)(param_1 + 0x74) + 1;
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
    plVar3 = *(longlong **)(*(longlong *)(param_1 + 0xb8) + 0x70);
    cVar4 = (**(code **)(*plVar3 + 0x20))(plVar3,param_1,uVar2);
    if (cVar4 == '\0') {
      plVar3 = *(longlong **)(*(longlong *)(param_1 + 0xb8) + 0x70);
      (**(code **)(*plVar3 + 0x28))(plVar3,param_1,*(int *)(param_1 + 0x54) == 2);
      uVar7 = *(undefined8 *)(param_1 + 0x68);
      pwVar11 = L"[session], OnConnect failed, id:%I64x, this:%p";
      iVar5 = 0x332;
      goto LAB_7ff6ce729ed6;
    }
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
    uVar7 = Session_StartRecv(param_1);
    if ((char)uVar7 != '\0') {
      *(undefined1 *)(param_1 + 0x5a) = 0;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
    lVar6 = extraout_RAX_05;
    if ((char)uVar7 == '\0') {
      iVar5 = WSAGetLastError();
      plVar3 = *(longlong **)(*(longlong *)(param_1 + 0xb8) + 0x70);
      (**(code **)(*plVar3 + 0x28))(plVar3,param_1,*(int *)(param_1 + 0x54) == 2);
      LogWrite(0,(ushort *)L"source\\Session.cpp",0x342,
               (ushort *)L"[session], first recv error, id:%I64x, this:%p, error:%d",
               *(undefined8 *)(param_1 + 0x68),param_1,iVar5);
      return extraout_RAX_06 & 0xffffffffffffff00;
    }
  }
  else if (iVar5 == 0x10) {
    if (param_3 == 0) {
      uVar7 = *(undefined8 *)(param_1 + 0x68);
      pwVar11 = L"[session], recv zero; socket has closed, id:%I64x, this:%p";
      iVar5 = 0x2f8;
LAB_7ff6ce729ed6:
      LogWrite(0,(ushort *)L"source\\Session.cpp",iVar5,(ushort *)pwVar11,uVar7,param_1);
      return extraout_RAX_01 & 0xffffffffffffff00;
    }
    uVar10 = param_3 + *(int *)(*(longlong *)(param_1 + 0xe0) + 0x48);
    if ((0xfa8 < uVar10) || (*(uint *)(*(longlong *)(param_1 + 0xe0) + 0x48) = uVar10, uVar10 == 0))
    {
      uVar7 = *(undefined8 *)(param_1 + 0x68);
      pwVar11 = L"[session], invalid received size, id:%I64x, this:%p, bytes:%d";
      iVar5 = 0x2fd;
      goto LAB_7ff6ce72a06e;
    }
    uVar7 = Session_ProcessRecv(param_1);
    if ((char)uVar7 == '\0') {
      LogWrite(1,(ushort *)L"source\\Session.cpp",0x303,
               (ushort *)L"[session], handle packet failed, id:%I64x, this:%p",
               *(undefined8 *)(param_1 + 0x68),param_1);
      return extraout_RAX_02 & 0xffffffffffffff00;
    }
    uVar8 = Session_StartRecvLocked(param_1);
    if ((char)uVar8 == '\0') {
      uVar7 = *(undefined8 *)(param_1 + 0x68);
      iVar5 = WSAGetLastError();
      pwVar11 = L"[session], next recv error, id:%I64x, this:%p, error:%d";
      line = 0x308;
      goto LAB_7ff6ce729f8f;
    }
    lVar6 = *(longlong *)(param_1 + 0xb8);
    if (*(longlong *)(lVar6 + 0x68) != 0) {
      UVar9 = GetTickCount64();
      *(ULONGLONG *)(param_1 + 0x80) = UVar9 - *(longlong *)(DAT_7ff6ce7b7990 + 0x38);
      lVar6 = *(longlong *)(*(longlong *)(param_1 + 0xb8) + 0x68);
      uVar7 = *(undefined8 *)(param_1 + 0x88);
      lVar12 = (longlong)(int)((ulonglong)uVar7 >> 0x20);
      pbVar1 = (byte *)(lVar12 + *(longlong *)(lVar6 + 0x18));
      *pbVar1 = *pbVar1 & ~(&DAT_7ff6ce757ec8)[(short)((ulonglong)uVar7 >> 0x10)];
      pbVar1 = (byte *)(lVar12 + *(longlong *)(lVar6 + 0x18));
      *pbVar1 = *pbVar1 | '\x01' << (('\x03' - (char)((ulonglong)uVar7 >> 0x10)) * '\x02' & 0x1fU);
      return 1;
    }
  }
  else if (iVar5 == 0x12) {
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
    uVar7 = Session_OnSendComplete(param_1);
    LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
    lVar6 = extraout_RAX_00;
    if ((char)uVar7 == '\0') {
      uVar7 = *(undefined8 *)(param_1 + 0x68);
      iVar5 = WSAGetLastError();
      pwVar11 = L"[session], next send error, id:%I64x, this:%p, error:%d";
      line = 0x31a;
LAB_7ff6ce729f8f:
      LogWrite(1,(ushort *)L"source\\Session.cpp",line,(ushort *)pwVar11,uVar7,param_1,iVar5);
      return extraout_RAX_03 & 0xffffffffffffff00;
    }
  }
  else {
    lVar6 = param_1;
    LogWrite(0,(ushort *)L"source\\Session.cpp",0x34a,
             (ushort *)L"== CRASH == [session], invalid event, id:%I64x, this:%p, context:%d",
             *(undefined8 *)(param_1 + 0x68),param_1,iVar5);
    Assert_FailW((ushort *)L"source\\Session.cpp",0x34a,
                 (ushort *)L"== CRASH == [session], invalid event, id:%I64x, this:%p, context:%d",
                 *(undefined8 *)(param_1 + 0x68),param_1,
                 CONCAT44((int)((ulonglong)lVar6 >> 0x20),*(undefined4 *)(param_2 + 0x20)));
    lVar6 = extraout_RAX;
  }
  return CONCAT71((int7)((ulonglong)lVar6 >> 8),1);
}



// ===== sub_2A1F0  Session_OnFailedEvent  size=377 =====

void Session_OnFailedEvent(longlong *param_1,longlong param_2)

{
  byte *pbVar1;
  int iVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  longlong *plVar6;
  
  iVar2 = *(int *)(param_2 + 0x20);
  if (iVar2 == 3) {
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 3));
    *(undefined1 *)((longlong)param_1 + 0x5a) = 0;
  }
  else if (iVar2 == 0x10) {
    lVar3 = *(longlong *)(param_1[0x17] + 0x68);
    if (lVar3 != 0) {
      uVar4 = param_1[0xd] & 0xffffffffffff0003;
      uVar5 = (ulonglong)param_1[0xd] >> 2 & 0x3fffffff;
      pbVar1 = (byte *)(uVar5 + *(longlong *)(lVar3 + 0x18));
      *pbVar1 = *pbVar1 & ~(&DAT_7ff6ce757ec8)[(short)uVar4];
      pbVar1 = (byte *)(uVar5 + *(longlong *)(lVar3 + 0x18));
      *pbVar1 = *pbVar1 | '\0' << (('\x03' - (char)uVar4) * '\x02' & 0x1fU);
    }
    (**(code **)(**(longlong **)(param_1[0x17] + 0x70) + 0x28))
              (*(longlong **)(param_1[0x17] + 0x70),param_1,*(int *)((longlong)param_1 + 0x54) == 2)
    ;
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 3));
    *(undefined1 *)(param_1 + 0xb) = 0;
  }
  else {
    if (iVar2 != 0x12) {
      plVar6 = param_1;
      LogWrite(0,(ushort *)L"source\\Session.cpp",0x38c,
               (ushort *)L"== CRASH == [session], invalid event, id:%I64x, this:%p, context:%d",
               param_1[0xd],param_1,iVar2);
      Assert_FailW((ushort *)L"source\\Session.cpp",0x38c,
                   (ushort *)L"== CRASH == [session], invalid event, id:%I64x, this:%p, context:%d",
                   param_1[0xd],param_1,
                   CONCAT44((int)((ulonglong)plVar6 >> 0x20),*(undefined4 *)(param_2 + 0x20)));
      return;
    }
    EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 3));
    *(undefined1 *)((longlong)param_1 + 0x59) = 0;
    SessionSendBuffer_Clear(param_1[9]);
  }
  uVar4 = Session_Close((longlong)param_1,'\0');
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 3));
  if ((char)uVar4 != '\0') {
    Port_RemoveBySession((undefined4 *)param_1[0x17],param_1);
  }
  return;
}



// ===== sub_2A580  Session_GetPacketForSend  size=69 =====

undefined8 Session_GetPacketForSend(longlong param_1)

{
  if ((*(longlong *)(param_1 + 0xc0) == 0) || (*(char *)(param_1 + 0xd0) != '\0')) {
    return 0;
  }
  RefCnt_AddRef(*(longlong *)(param_1 + 0xc0),L"source\\Session.cpp",0x407);
  return *(undefined8 *)(param_1 + 0xc0);
}



// ===== sub_2A5D0  Session_SendFmt  size=34 =====

void Session_SendFmt(longlong param_1,char *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  Session_SendPacket(param_1,param_2,(longlong)&local_res18);
  return;
}



// ===== sub_2A600  Session_SendPacket  size=415 =====

void Session_SendPacket(longlong param_1,char *param_2,longlong param_3)

{
  short *psVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  undefined8 *local_res8;
  longlong local_40;
  short *local_38;
  undefined8 *local_30;
  undefined8 *local_28;
  
  if (param_2 == (char *)0x0) {
    LogWrite(0,(ushort *)L"source\\Session.cpp",0x46d,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Session.cpp",0x46d,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Session.cpp",0x46d,"");
  }
  local_38 = (short *)0x0;
  local_40 = 0;
  local_30 = (undefined8 *)0x0;
  local_28 = (undefined8 *)0x0;
  puVar2 = PacketBuffer_Acquire(*(uint **)(*(longlong *)ThreadLocalStoragePointer + 0x20));
  psVar1 = (short *)(puVar2 + 4);
  *psVar1 = 2;
  local_38 = psVar1;
  local_30 = puVar2;
  local_28 = puVar2;
  uVar3 = Packet_ComposeFields
                    ((float *)((longlong)puVar2 + 0x22),0xf9e,param_2,0xffffffffffffffff,param_3);
  if ((int)(uint)(ushort)(4000 - *psVar1) < (int)(short)uVar3) {
    LogWrite(0,(ushort *)L"source\\Packet.cpp",0xf6,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Packet.cpp",0xf6,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Packet.cpp",0xf6,"");
  }
  *psVar1 = *psVar1 + (short)uVar3;
  Packet_EncryptChain((longlong)puVar2,*(longlong **)(param_1 + 0x108),
                      *(longlong **)(param_1 + 0x120));
  local_res8 = puVar2;
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
  Session_Enqueue(param_1,(longlong *)&local_res8);
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x18));
  Packet_Release(&local_40);
  return;
}



// ===== sub_2A7A0  Session_NotifyPorts  size=55 =====

void Session_NotifyPorts(undefined8 *param_1)

{
  longlong lVar1;
  
  if ((*(int *)(param_1 + 0xe) - 1U < 0x18) &&
     (lVar1 = *(longlong *)(DAT_7ff6ce7b79d0 + 0x10 + (ulonglong)(*(int *)(param_1 + 0xe) - 1) * 8),
     lVar1 != 0)) {
    Port_RemoveSession(*(longlong **)(lVar1 + 0x58),param_1);
  }
  return;
}



// ===== sub_2A8B0  Session_Enqueue  size=243 =====

ulonglong Session_Enqueue(longlong param_1,longlong *param_2)

{
  undefined8 uVar1;
  int iVar2;
  longlong lVar3;
  undefined8 uVar4;
  ulonglong extraout_RAX;
  ulonglong extraout_RAX_00;
  
  if ((*(int *)(param_1 + 0x50) != 5) || (*(longlong *)(*(longlong *)(param_1 + 0x40) + 8) == -1)) {
    LogWrite(0,(ushort *)L"source\\Session.cpp",0x4e6,
             (ushort *)
             L"[session], cannot send packet; not connected, id:%I64x, this:%p, state:%d, socket:%I32x"
             ,*(undefined8 *)(param_1 + 0x68),param_1,*(int *)(param_1 + 0x50),
             *(undefined4 *)(*(longlong *)(param_1 + 0x40) + 8));
    return extraout_RAX_00 & 0xffffffffffffff00;
  }
  lVar3 = SessionSendBuffer_Add(*(longlong *)(param_1 + 0x48),param_2);
  uVar4 = 0;
  if (lVar3 != 0) {
    uVar4 = Connection_AsyncSend(*(longlong *)(param_1 + 0x40),lVar3);
    if ((char)uVar4 == '\0') {
      uVar4 = *(undefined8 *)(*(longlong *)(param_1 + 0x40) + 8);
      uVar1 = *(undefined8 *)(param_1 + 0x68);
      iVar2 = WSAGetLastError();
      LogWrite(0,(ushort *)L"source\\Session.cpp",0x4f0,
               (ushort *)
               L"[session], cannot send packet; async send failed, id:%I64x, this:%p, state:%d, socket:%I32x, error:%d"
               ,uVar1,param_1,*(undefined4 *)(param_1 + 0x50),(int)uVar4,iVar2);
      return extraout_RAX & 0xffffffffffffff00;
    }
    *(undefined1 *)(param_1 + 0x59) = 1;
  }
  return CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
}



// ===== sub_2A9B0  Session_FormatWide  size=38 =====

void Session_FormatWide(wchar_t *param_1,size_t param_2,wchar_t *param_3,undefined8 param_4)

{
  undefined8 local_res20;
  
  local_res20 = param_4;
  _vswprintf_c_l(param_1,param_2,param_3,(_locale_t)0x0,(va_list)&local_res20);
  return;
}



// ===== sub_2A9E0  Session_SendDaemonVersion  size=129 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void Session_SendDaemonVersion(longlong *param_1)

{
  longlong *plVar1;
  undefined8 uVar2;
  undefined1 auStack_848 [32];
  longlong *local_828;
  wchar_t local_818 [1024];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_848;
  plVar1 = DAT_7ff6ce7b7990 + 0xb;
  uVar2 = (**(code **)(*DAT_7ff6ce7b7990 + 0x20))();
  local_828 = plVar1;
  Session_FormatWide(local_818,0x400,L"%s %s",uVar2);
  (**(code **)(*param_1 + 0x68))(param_1,local_818);
  return;
}


