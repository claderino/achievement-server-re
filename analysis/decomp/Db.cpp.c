// #### module: Db.cpp   (16 functions) ####

// ===== sub_1FAC0  Db_Init  size=376 =====

undefined8 Db_Init(wchar_t *param_1)

{
  wchar_t wVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  wchar_t *_Dest;
  wchar_t *pwVar4;
  ulonglong uVar5;
  
  if (param_1 == (wchar_t *)0x0) {
    LogWrite(0,(ushort *)L"source\\Db.cpp",0x29,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Db.cpp",0x29,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Db.cpp",0x29,"");
  }
  if (DAT_7ff6ce7b7818 != (undefined8 *)0x0) {
    LogWrite(0,(ushort *)L"source\\Db.cpp",0x2a,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)L"source\\Db.cpp",0x2a,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("source\\Db.cpp",0x2a,"");
  }
  if (DAT_7ff6ce7b7988 == 0) {
    uVar2 = DbEnv_Init();
    if ((char)uVar2 == '\0') {
      return uVar2;
    }
  }
  puVar3 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))(DAT_7ff6ce7b7428,0x38,L"source\\Db.cpp");
  if (puVar3 == (undefined8 *)0x0) {
    puVar3 = (undefined8 *)0x0;
  }
  else {
    InitializeCriticalSection((LPCRITICAL_SECTION)(puVar3 + 1));
    *puVar3 = 0;
    puVar3[6] = 0;
  }
  DAT_7ff6ce7b7818 = puVar3;
  puVar3[6] = 0;
  uVar5 = 0xffffffffffffffff;
  pwVar4 = param_1;
  do {
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    wVar1 = *pwVar4;
    pwVar4 = pwVar4 + 1;
  } while (wVar1 != L'\0');
  _Dest = (wchar_t *)
          (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                    (&PTR_PTR_7ff6ce7b06d8,~uVar5 * 2,L"source\\Db.cpp",0x35);
  uVar5 = 0xffffffffffffffff;
  *DAT_7ff6ce7b7818 = _Dest;
  pwVar4 = param_1;
  do {
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    wVar1 = *pwVar4;
    pwVar4 = pwVar4 + 1;
  } while (wVar1 != L'\0');
  pwVar4 = wcsncpy(_Dest,param_1,~uVar5);
  return CONCAT71((int7)((ulonglong)pwVar4 >> 8),1);
}



// ===== sub_1FC40  Db_GetTransaction  size=311 =====

uint * Db_GetTransaction(uint param_1,undefined8 param_2,wchar_t *param_3,undefined8 param_4)

{
  longlong lVar1;
  uint *puVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  
  uVar4 = (ulonglong)param_1;
  if ((0x27 < param_1 - 1) || (*(longlong *)(&DAT_7ff6ce7b7810 + uVar4 * 8) == 0)) {
    LogWrite(0,(ushort *)L"source\\Db.cpp",0x55,(ushort *)L"Invalid DB ID, %d, %p",param_1,
             *(undefined8 *)(&DAT_7ff6ce7b7810 + uVar4 * 8));
    return (uint *)0x0;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar4 * 8) + 8));
  lVar1 = *(longlong *)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar4 * 8) + 0x30);
  puVar2 = (uint *)0x0;
  if (lVar1 != 0) {
    puVar2 = *(uint **)(lVar1 + 0x20);
    if (*(uint **)(puVar2 + 8) == puVar2) {
      *(undefined8 *)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar4 * 8) + 0x30) = 0;
    }
    else {
      *(uint **)(lVar1 + 0x20) = *(uint **)(puVar2 + 8);
    }
    puVar2[8] = 0;
    puVar2[9] = 0;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar4 * 8) + 8));
  if (puVar2 == (uint *)0x0) {
    param_4 = 0x60;
    param_3 = L"source\\Db.cpp";
    puVar2 = (uint *)(**(code **)(*DAT_7ff6ce7b7428 + 0x18))(DAT_7ff6ce7b7428,0x28);
    if (puVar2 == (uint *)0x0) {
      puVar2 = (uint *)0x0;
    }
    else {
      *puVar2 = param_1;
      puVar2[2] = 0;
      puVar2[3] = 0;
      puVar2[4] = 0;
      puVar2[5] = 0;
      *(undefined2 *)(puVar2 + 6) = 0;
      puVar2[8] = 0;
      puVar2[9] = 0;
    }
  }
  uVar3 = DbConnection_EnsureConnected
                    ((longlong)puVar2,**(undefined8 **)(&DAT_7ff6ce7b7810 + uVar4 * 8),param_3,
                     param_4);
  if ((char)uVar3 == '\0') {
    Db_ReleaseTransaction(puVar2);
    puVar2 = (uint *)0x0;
  }
  return puVar2;
}



// ===== sub_1FD80  Db_ReleaseTransaction  size=207 =====

void Db_ReleaseTransaction(uint *param_1)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (param_1 != (uint *)0x0) {
    uVar2 = (ulonglong)*param_1;
    EnterCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar2 * 8) + 8));
    if (*(longlong *)(param_1 + 4) != 0) {
      SQLFreeStmt(*(longlong *)(param_1 + 4),0);
      if ((char)param_1[6] != '\0') {
        SQLFreeStmt(*(undefined8 *)(param_1 + 4),2);
        *(undefined1 *)(param_1 + 6) = 0;
      }
      if (*(char *)((longlong)param_1 + 0x19) != '\0') {
        SQLFreeStmt(*(undefined8 *)(param_1 + 4),3);
        *(undefined1 *)((longlong)param_1 + 0x19) = 0;
      }
    }
    lVar1 = *(longlong *)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar2 * 8) + 0x30);
    if (lVar1 == 0) {
      *(uint **)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar2 * 8) + 0x30) = param_1;
      *(longlong *)(*(longlong *)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar2 * 8) + 0x30) + 0x20) =
           *(longlong *)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar2 * 8) + 0x30);
    }
    else {
      *(undefined8 *)(param_1 + 8) = *(undefined8 *)(lVar1 + 0x20);
      *(uint **)(*(longlong *)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar2 * 8) + 0x30) + 0x20) =
           param_1;
      *(uint **)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar2 * 8) + 0x30) = param_1;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)(*(longlong *)(&DAT_7ff6ce7b7810 + uVar2 * 8) + 8));
  }
  return;
}



// ===== sub_1FE50  Db_LogDiagnostics  size=364 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void Db_LogDiagnostics(undefined2 param_1,undefined8 param_2,wchar_t *param_3,va_list param_4)

{
  short sVar1;
  int iVar2;
  short sVar3;
  undefined1 auStackY_8c8 [32];
  undefined1 local_880 [24];
  wchar_t local_868 [1040];
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_8c8;
  if ((param_3 != (wchar_t *)0x0) &&
     (iVar2 = _vswprintf_c_l(local_868,0x200,param_3,(_locale_t)0x0,param_4), iVar2 < 1)) {
    local_868[0] = L'\0';
  }
  sVar3 = 1;
  sVar1 = SQLGetDiagRecW(param_1,param_2,1,local_880);
  while ((sVar1 != 100 && (sVar3 = sVar3 + 1, sVar1 != -1))) {
    LogWrite(0,(ushort *)L"source\\Db.cpp",0xba,(ushort *)L"%s: [%d] %s, %s");
    sVar1 = SQLGetDiagRecW(param_1,param_2,sVar3,local_880);
  }
  return;
}



// ===== sub_1FFC0  Db_LogEnvError  size=54 =====

void Db_LogEnvError(wchar_t *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  Db_LogDiagnostics(1,DAT_7ff6ce7b7988,param_1,(va_list)&local_res10);
  return;
}



// ===== sub_20000  DbEnv_Init  size=223 =====

undefined8 DbEnv_Init(void)

{
  short sVar1;
  undefined8 in_RAX;
  ulonglong extraout_RAX;
  ulonglong uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  
  if (DAT_7ff6ce7b7988 != 0) {
    return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
  }
  sVar1 = SQLAllocHandle(1,0,&DAT_7ff6ce7b7988);
  if ((sVar1 != 0) && (sVar1 != 1)) {
    LogWrite(0,(ushort *)L"source\\Db.cpp",0xcf,(ushort *)L"SQLAllocHandle(SQL_HANDLE_ENV)");
    return extraout_RAX & 0xffffffffffffff00;
  }
  uVar4 = 0;
  uVar3 = 3;
  sVar1 = SQLSetEnvAttr(DAT_7ff6ce7b7988,200);
  if ((sVar1 == 0) || (sVar1 == 1)) {
    return 1;
  }
  uVar2 = Db_LogEnvError(L"SQLSetEnvAttr(SQL_ATTR_ODBC_VERSION, %d)",3,uVar3,uVar4);
  if (DAT_7ff6ce7b7988 != 0) {
    uVar2 = SQLFreeHandle(1);
    DAT_7ff6ce7b7988 = 0;
  }
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_200E0  DbTransaction_Prepare  size=163 =====

ushort DbTransaction_Prepare
                 (longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  ushort extraout_AX;
  short sVar1;
  ushort uVar2;
  int line;
  wchar_t *fmt;
  
  if (*(longlong *)(param_1 + 0x10) == 0) {
    fmt = L"DbTransaction::Prepare(), Not initialized";
    line = 0x147;
  }
  else {
    if (*(char *)(param_1 + 0x19) == '\0') {
      sVar1 = SQLPrepareW(*(longlong *)(param_1 + 0x10),param_2,0xfffffffd);
      if ((sVar1 == 0) || (sVar1 == 1)) {
        *(undefined1 *)(param_1 + 0x19) = 1;
        return CONCAT11((char)((ushort)sVar1 >> 8),1);
      }
      uVar2 = DbTransaction_LogError(param_1,L"SQLPrepare(%s)",param_2,param_4);
      return uVar2 & 0xff00;
    }
    fmt = L"DbTransaction::Prepare(), Already called";
    line = 0x14b;
  }
  LogWrite(0,(ushort *)L"source\\Db.cpp",line,(ushort *)fmt);
  return extraout_AX & 0xff00;
}



// ===== sub_20190  DbTransaction_BindParam  size=319 =====

ulonglong DbTransaction_BindParam(longlong param_1,ulonglong param_2,ulonglong param_3)

{
  ulonglong extraout_RAX;
  undefined8 uVar1;
  ulonglong uVar2;
  int line;
  wchar_t *fmt;
  
  if (*(longlong *)(param_1 + 0x10) == 0) {
    fmt = L"DbTransaction::BindParam(), Not initialized";
    line = 0x175;
  }
  else {
    if (*(char *)(param_1 + 0x19) != '\0') {
      uVar1 = SQLBindParameter();
      if (((short)uVar1 == 0) || ((short)uVar1 == 1)) {
        uVar2 = CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
      }
      else {
        uVar2 = DbTransaction_LogError
                          (param_1,L"SQLBindParameter(%d, %d, %d, %d, %d, %d, %p, %d, %p)",
                           param_2 & 0xffffffff,param_3 & 0xffffffff);
        uVar2 = uVar2 & 0xffffffffffffff00;
      }
      return uVar2;
    }
    fmt = L"DbTransaction::BindParam(), Not prepared";
    line = 0x179;
  }
  LogWrite(0,(ushort *)L"source\\Db.cpp",line,(ushort *)fmt);
  return extraout_RAX & 0xffffffffffffff00;
}



// ===== sub_202D0  DbTransaction_Execute  size=113 =====

ushort DbTransaction_Execute
                 (longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  short sVar1;
  ushort uVar2;
  ushort extraout_AX;
  
  if ((*(longlong *)(param_1 + 0x10) == 0) || (*(char *)(param_1 + 0x19) == '\0')) {
    LogWrite(0,(ushort *)L"source\\Db.cpp",0x19f,
             (ushort *)L"DbTransaction::Execute(), Not initialized");
    return extraout_AX & 0xff00;
  }
  sVar1 = SQLExecute();
  if ((sVar1 == 0) || (sVar1 == 1)) {
    return CONCAT11((char)((ushort)sVar1 >> 8),1);
  }
  uVar2 = DbTransaction_LogError(param_1,L"SQLExecute()",param_3,param_4);
  return uVar2 & 0xff00;
}



// ===== sub_20350  DbTransaction_Fetch  size=133 =====

undefined8
DbTransaction_Fetch(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  short sVar1;
  undefined8 uVar2;
  
  if (*(longlong *)(param_1 + 0x10) == 0) {
    LogWrite(0,(ushort *)L"source\\Db.cpp",0x1b1,
             (ushort *)L"DbTransaction::Fetch(), Not initialized");
    return 0xffffffff;
  }
  sVar1 = SQLFetch();
  uVar2 = 0xffffffff;
  if ((sVar1 == -1) || (uVar2 = 1, sVar1 == 1)) {
    DbTransaction_LogError(param_1,L"SQLFetch()",param_3,param_4);
  }
  else if (sVar1 != 0) {
    return 0;
  }
  return uVar2;
}



// ===== sub_203E0  DbConnection_EnsureConnected  size=175 =====

ulonglong DbConnection_EnsureConnected
                    (longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  ushort uVar1;
  undefined8 in_RAX;
  ulonglong uVar2;
  undefined6 extraout_var;
  longlong lVar3;
  int local_res8 [2];
  
  lVar3 = DAT_7ff6ce7b7988;
  if (*(longlong *)(param_1 + 8) != 0) {
    param_4 = 4;
    in_RAX = SQLGetConnectAttrW(*(longlong *)(param_1 + 8),0x4b9,local_res8,4,0);
    if (((short)in_RAX != 0) || (local_res8[0] == 1)) {
      in_RAX = DbConnection_Close(param_1);
    }
  }
  if (*(longlong *)(param_1 + 8) != 0) {
LAB_7ff6ce72047d:
    return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
  }
  uVar2 = DbConnection_Connect(param_1,lVar3,param_2,param_4);
  if ((char)uVar2 != '\0') {
    uVar1 = DbConnection_InitStatement(param_1,lVar3,param_2,param_4);
    in_RAX = CONCAT62(extraout_var,uVar1);
    if ((char)uVar1 != '\0') goto LAB_7ff6ce72047d;
    uVar2 = DbConnection_Close(param_1);
  }
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_20490  DbConnection_Connect  size=270 =====

ulonglong DbConnection_Connect
                    (longlong param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  short sVar1;
  undefined8 in_RAX;
  ulonglong extraout_RAX;
  ulonglong uVar2;
  longlong lVar3;
  undefined8 uVar4;
  
  if (param_2 == 0) {
    LogWrite(0,(ushort *)L"source\\Db.cpp",0x1fc,
             (ushort *)L"DbConnection::connect(%p), Environment is not initialized",0);
    return extraout_RAX & 0xffffffffffffff00;
  }
  if (*(longlong *)(param_1 + 8) == 0) {
    lVar3 = param_1 + 8;
    sVar1 = SQLAllocHandle(2);
    if ((sVar1 == 0) || (sVar1 == 1)) {
      uVar4 = 0xfffffffd;
      sVar1 = SQLDriverConnectW(*(undefined8 *)(param_1 + 8),0,param_3,0xfffffffd,0,0,0,0);
      if ((sVar1 == 0) || (sVar1 == 1)) {
        uVar2 = 1;
      }
      else {
        DbConnection_LogError(param_1,L"SQLDriverConnect()",param_3,uVar4);
        uVar2 = SQLFreeHandle(2,*(undefined8 *)(param_1 + 8));
        *(undefined8 *)(param_1 + 8) = 0;
        uVar2 = uVar2 & 0xffffffffffffff00;
      }
    }
    else {
      uVar2 = Db_LogEnvError(L"SQLAllocHandle(SQL_HANDLE_DBC, %p)",param_2,lVar3,param_4);
      uVar2 = uVar2 & 0xffffffffffffff00;
    }
  }
  else {
    uVar2 = CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
  }
  return uVar2;
}



// ===== sub_205A0  DbConnection_Close  size=143 =====

void DbConnection_Close(longlong param_1)

{
  if (*(longlong *)(param_1 + 0x10) != 0) {
    SQLFreeStmt(*(longlong *)(param_1 + 0x10),0);
    if (*(char *)(param_1 + 0x18) != '\0') {
      SQLFreeStmt(*(undefined8 *)(param_1 + 0x10),2);
      *(undefined1 *)(param_1 + 0x18) = 0;
    }
    if (*(char *)(param_1 + 0x19) != '\0') {
      SQLFreeStmt(*(undefined8 *)(param_1 + 0x10),3);
      *(undefined1 *)(param_1 + 0x19) = 0;
    }
    SQLFreeHandle(3,*(undefined8 *)(param_1 + 0x10));
    *(undefined8 *)(param_1 + 0x10) = 0;
  }
  if (*(longlong *)(param_1 + 8) != 0) {
    SQLDisconnect();
    SQLFreeHandle(2,*(undefined8 *)(param_1 + 8));
    *(undefined8 *)(param_1 + 8) = 0;
  }
  return;
}



// ===== sub_20630  DbConnection_InitStatement  size=178 =====

ushort DbConnection_InitStatement
                 (longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined2 in_AX;
  undefined1 uVar3;
  ushort extraout_AX;
  short sVar1;
  ushort uVar2;
  undefined1 extraout_AH;
  
  uVar3 = (undefined1)((ushort)in_AX >> 8);
  if (*(longlong *)(param_1 + 8) == 0) {
    LogWrite(0,(ushort *)L"source\\Db.cpp",0x226,
             (ushort *)L"DbConnection::initStatement(), Connection is not initialized");
    return extraout_AX & 0xff00;
  }
  if (*(longlong *)(param_1 + 0x10) == 0) {
    sVar1 = SQLAllocHandle(3,*(longlong *)(param_1 + 8),param_1 + 0x10);
    if ((sVar1 != 0) && (sVar1 != 1)) {
      uVar2 = DbConnection_LogError
                        (param_1,L"SQLAllocHandle(SQL_HANDLE_STMT, %p)",*(undefined8 *)(param_1 + 8)
                         ,param_4);
      return uVar2 & 0xff00;
    }
    SQLSetStmtAttrW(*(undefined8 *)(param_1 + 0x10),7);
    SQLSetStmtAttrW(*(undefined8 *)(param_1 + 0x10),0,10);
    uVar3 = extraout_AH;
  }
  return CONCAT11(uVar3,1);
}



// ===== sub_206F0  DbConnection_LogError  size=46 =====

void DbConnection_LogError(longlong param_1,wchar_t *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  Db_LogDiagnostics(2,*(undefined8 *)(param_1 + 8),param_2,(va_list)&local_res18);
  return;
}



// ===== sub_20720  DbTransaction_LogError  size=46 =====

void DbTransaction_LogError(longlong param_1,wchar_t *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  Db_LogDiagnostics(3,*(undefined8 *)(param_1 + 0x10),param_2,(va_list)&local_res18);
  return;
}


