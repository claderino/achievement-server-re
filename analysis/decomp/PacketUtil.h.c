// #### module: PacketUtil.h   (6 functions) ####

// ===== sub_01040  PacketUtil_ctor  size=225 =====

void PacketUtil_ctor(longlong param_1,char *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  longlong lVar3;
  
  if ((param_2 == (char *)0x0) || (param_3 < 0)) {
    LogWrite(0,(ushort *)
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\PacketUtil.h"
             ,0x34,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)
                 L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\PacketUtil.h"
                 ,0x34,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\PacketUtil.h"
                 ,0x34,"");
  }
  lVar3 = -1;
  *(char **)(param_1 + 8) = param_2;
  do {
    if (lVar3 == 0) break;
    lVar3 = lVar3 + -1;
    cVar1 = *param_2;
    param_2 = param_2 + 1;
  } while (cVar1 != '\0');
  *(int *)(param_1 + 0x14) = param_3;
  iVar2 = ~(uint)lVar3 - 1;
  *(int *)(param_1 + 0x10) = iVar2;
  if (iVar2 <= param_3) {
    LogWrite(0,(ushort *)
               L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\PacketUtil.h"
             ,0x38,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailW((ushort *)
                 L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\PacketUtil.h"
                 ,0x38,(ushort *)L"== CRASH == ASSERT CRASH");
    Assert_FailA("e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\PacketUtil.h"
                 ,0x38,"");
  }
  return;
}



// ===== sub_01130  PacketUtil_AddIndex  size=4 =====

void PacketUtil_AddIndex(longlong param_1,int param_2)

{
  *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + param_2;
  return;
}



// ===== sub_01140  PacketUtil_SubIndex  size=4 =====

void PacketUtil_SubIndex(longlong param_1,int param_2)

{
  *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) - param_2;
  return;
}



// ===== sub_01150  PacketUtil_GetFormatEnd  size=9 =====

longlong PacketUtil_GetFormatEnd(longlong param_1)

{
  return (longlong)*(int *)(param_1 + 0x14) + *(longlong *)(param_1 + 8);
}



// ===== sub_01160  PacketUtil_GetIndex  size=4 =====

undefined4 PacketUtil_GetIndex(longlong param_1)

{
  return *(undefined4 *)(param_1 + 0x14);
}



// ===== sub_01170  PacketUtil_Reset  size=25 =====

void PacketUtil_Reset(longlong param_1)

{
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x3c) = 0xffffffff;
  *(undefined4 *)(param_1 + 0xa0) = 0xffffffff;
  return;
}


