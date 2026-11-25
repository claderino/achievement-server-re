// #### module: FragmentPacket.cpp   (5 functions) ####

// ===== sub_011D0  FragmentPacketSplitter_AddBuffer  size=278 =====

ulonglong FragmentPacketSplitter_AddBuffer(longlong param_1,short *param_2,short *param_3)

{
  short sVar1;
  int *piVar2;
  undefined4 *puVar3;
  ulonglong extraout_RAX;
  ulonglong extraout_RAX_00;
  ulonglong extraout_RAX_01;
  
  if (*(short *)(param_1 + 8) == 0) {
    LogWrite(0,(ushort *)L"..\\Packet\\FragmentPacket.cpp",0x39,
             (ushort *)L"== CRASH == [fragment-packet-splitter], add buffer; command is null");
    Assert_FailW((ushort *)L"..\\Packet\\FragmentPacket.cpp",0x39,
                 (ushort *)L"== CRASH == [fragment-packet-splitter], add buffer; command is null");
    return extraout_RAX & 0xffffffffffffff00;
  }
  if (param_3 == (short *)0x0) {
    LogWrite(0,(ushort *)L"..\\Packet\\FragmentPacket.cpp",0x3f,
             (ushort *)L"== CRASH == [fragment-packet-splitter], add buffer; newHeader is null");
    Assert_FailW((ushort *)L"..\\Packet\\FragmentPacket.cpp",0x3f,
                 (ushort *)L"== CRASH == [fragment-packet-splitter], add buffer; newHeader is null")
    ;
    return extraout_RAX_00 & 0xffffffffffffff00;
  }
  *(longlong *)(param_1 + 0x18) = (longlong)*param_3 + 2 + (longlong)param_3;
  *(short *)((longlong)*param_3 + (longlong)param_3) = *(short *)(param_1 + 8);
  **(undefined4 **)(param_1 + 0x18) = 0xffffffff;
  *param_3 = *param_3 + 6;
  piVar2 = *(int **)(param_1 + 0x10);
  if (piVar2 == (int *)0x0) {
    puVar3 = *(undefined4 **)(param_1 + 0x18);
    *(undefined4 **)(param_1 + 0x10) = puVar3;
    *puVar3 = 0;
    return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
  }
  if (param_2 == (short *)0x0) {
    LogWrite(0,(ushort *)L"..\\Packet\\FragmentPacket.cpp",0x51,
             (ushort *)L"== CRASH == [fragment-packet-splitter], add buffer; prev header is null");
    Assert_FailW((ushort *)L"..\\Packet\\FragmentPacket.cpp",0x51,
                 (ushort *)
                 L"== CRASH == [fragment-packet-splitter], add buffer; prev header is null");
    return extraout_RAX_01 & 0xffffffffffffff00;
  }
  sVar1 = *param_2;
  *piVar2 = *piVar2 + sVar1 + -8;
  return CONCAT71((uint7)(uint3)((uint)(sVar1 + -8) >> 8),1);
}



// ===== sub_012F0  FragmentPacketSplitter_Finalize  size=112 =====

ulonglong FragmentPacketSplitter_Finalize(longlong param_1,short *param_2)

{
  int *piVar1;
  undefined4 *puVar2;
  ulonglong extraout_RAX;
  
  if ((*(short *)(param_1 + 8) == 0) || (piVar1 = *(int **)(param_1 + 0x10), piVar1 == (int *)0x0))
  {
    LogWrite(0,(ushort *)L"..\\Packet\\FragmentPacket.cpp",0x5f,
             (ushort *)
             L"== CRASH == [fragment-packet-splitter], finalize; command or total size is 0");
    Assert_FailW((ushort *)L"..\\Packet\\FragmentPacket.cpp",0x5f,
                 (ushort *)
                 L"== CRASH == [fragment-packet-splitter], finalize; command or total size is 0");
    return extraout_RAX & 0xffffffffffffff00;
  }
  *piVar1 = *piVar1 + *param_2 + -8;
  puVar2 = *(undefined4 **)(param_1 + 0x18);
  if (puVar2 != *(undefined4 **)(param_1 + 0x10)) {
    *puVar2 = 0;
  }
  *(undefined8 *)(param_1 + 0x10) = 0;
  return CONCAT71((int7)((ulonglong)puVar2 >> 8),1);
}



// ===== sub_01360  FragmentPacketSplitter_Clear  size=11 =====

void FragmentPacketSplitter_Clear(longlong param_1)

{
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  return;
}



// ===== sub_01370  Packet_ReleaseThunk  size=9 =====

void Packet_ReleaseThunk(longlong param_1)

{
  Packet_Release((longlong *)(param_1 + 8));
  return;
}



// ===== sub_01380  Stmt_Release  size=65 =====

void Stmt_Release(longlong *param_1)

{
  if (*param_1 != 0) {
    if ((int)param_1[1] != 10) {
      SQLSetStmtAttrW(*(undefined8 *)(*param_1 + 0x10),0,(longlong)(int)param_1[1],0);
    }
    Db_ReleaseTransaction((uint *)*param_1);
    *param_1 = 0;
  }
  return;
}


