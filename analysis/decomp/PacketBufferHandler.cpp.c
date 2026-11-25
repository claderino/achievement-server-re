// #### module: PacketBufferHandler.cpp   (4 functions) ####

// ===== sub_25200  TrustedPacketBufferHandler_Create  size=80 =====

undefined8 * TrustedPacketBufferHandler_Create(undefined8 param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  
  if (param_2 != (undefined8 *)0x0) {
    *param_2 = TrustedPacketBufferHandler::vftable;
    return param_2;
  }
  puVar1 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,8,L"source\\PacketBufferHandler.cpp");
  if (puVar1 == (undefined8 *)0x0) {
    return (undefined8 *)0x0;
  }
  *puVar1 = TrustedPacketBufferHandler::vftable;
  return puVar1;
}



// ===== sub_25250  TrustedPacketBufferHandler_Destroy  size=44 =====

void TrustedPacketBufferHandler_Destroy(undefined8 param_1,longlong param_2)

{
  if (param_2 == 0) {
    (**(code **)(*DAT_7ff6ce7b7428 + 0x38))
              (DAT_7ff6ce7b7428,param_1,L"source\\PacketBufferHandler.cpp",0x2e);
  }
  return;
}



// ===== sub_25280  TrustedPacketBufferHandler_Validate  size=181 =====

int TrustedPacketBufferHandler_Validate
              (undefined8 param_1,longlong param_2,short *param_3,int param_4,undefined8 param_5,
              undefined8 *param_6)

{
  short sVar1;
  undefined8 uVar2;
  
  if (1 < param_4) {
    sVar1 = *param_3;
    if ((sVar1 < 2) || (4000 < sVar1)) {
      uVar2 = *(undefined8 *)(param_2 + 0x68);
      LogWrite(0,(ushort *)L"source\\PacketBufferHandler.cpp",0x3f,
               (ushort *)
               L"== CRASH == [session], TrustedPacketBufferHandler; invalid packet size, id:%I64X, header->size:%d"
               ,uVar2,(int)sVar1);
      Assert_FailW((ushort *)L"source\\PacketBufferHandler.cpp",0x3f,
                   (ushort *)
                   L"== CRASH == [session], TrustedPacketBufferHandler; invalid packet size, id:%I64X, header->size:%d"
                   ,*(undefined8 *)(param_2 + 0x68),
                   CONCAT44((int)((ulonglong)uVar2 >> 0x20),(int)*param_3));
      return -1;
    }
    if (sVar1 <= param_4) {
      if (param_6 != (undefined8 *)0x0) {
        *param_6 = param_3;
      }
      return (int)*param_3;
    }
  }
  return 0;
}



// ===== sub_25340  PacketBuffer_GetSize  size=22 =====

int PacketBuffer_GetSize(void)

{
  short *in_stack_00000028;
  undefined8 *in_stack_00000030;
  
  if (in_stack_00000030 != (undefined8 *)0x0) {
    *in_stack_00000030 = in_stack_00000028;
  }
  return (int)*in_stack_00000028;
}


