// #### module: SessionBuffer.cpp   (8 functions) ####

// ===== sub_2E300  SessionSendBuffer_ctor  size=255 =====

undefined8 * SessionSendBuffer_ctor(undefined8 *param_1,undefined4 param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  
  uVar3 = 0xfffffffffffffffe;
  *(undefined4 *)((longlong)param_1 + 0xc) = 1;
  *(undefined4 *)(param_1 + 1) = 10;
  param_1[2] = 0;
  *param_1 = &PTR_SessionSendBuffer_dtor_7ff6ce794268;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 6));
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 0xf));
  param_1[0xb] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xc] = (longlong)DAT_7ff6ce7b7638;
  puVar1 = param_1 + 0x14;
  *puVar1 = 0;
  puVar2 = (undefined8 *)
           (**(code **)(*DAT_7ff6ce7b7428 + 0x18))
                     (DAT_7ff6ce7b7428,0x10,
                      L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\StlMemory.h"
                      ,0x3c,uVar3);
  *puVar1 = puVar2;
  if (puVar2 != (undefined8 *)0x0) {
    *puVar2 = 0;
    puVar2[1] = 0;
  }
  *(undefined8 **)*puVar1 = puVar1;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  param_1[0x18] = 0;
  *(undefined4 *)(param_1 + 1) = 0x80a;
  *(undefined4 *)(param_1 + 3) = param_2;
  *(undefined2 *)((longlong)param_1 + 0x1c) = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  PagePoolManager_Init(param_1 + 0xb,0x2000);
  return param_1;
}



// ===== sub_2E400  SessionSendBuffer_dtor  size=23 =====

undefined8 * SessionSendBuffer_dtor(undefined8 *param_1)

{
  SessionPool_dtor(param_1);
  return param_1;
}



// ===== sub_2FE10  SessionSendBuffer_Add  size=409 =====

longlong SessionSendBuffer_Add(longlong param_1,longlong *param_2)

{
  undefined4 uVar1;
  longlong lVar2;
  longlong lVar3;
  char *pcVar4;
  longlong lVar5;
  undefined8 local_res18;
  undefined8 in_stack_ffffffffffffffe8;
  
  lVar5 = 0;
  if (param_2 == (longlong *)0x0) {
    LogWrite(0,(ushort *)L"source\\SessionBuffer.cpp",0x5e,
             (ushort *)
             L"== CRASH == [session], send parameter is invalid, count %d, pbufferList: %p",
             CONCAT44((int)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20),1),0);
    Assert_FailW((ushort *)L"source\\SessionBuffer.cpp",0x5e,
                 (ushort *)
                 L"== CRASH == [session], send parameter is invalid, count %d, pbufferList: %p",1,0)
    ;
    return 0;
  }
  local_res18 = 0;
  if (*(longlong *)(param_1 + 0x98) == 0) {
    pcVar4 = (char *)(param_1 + 0x48);
  }
  else {
    pcVar4 = *(char **)(*(longlong *)(param_1 + 0x98) + 0x20);
  }
  for (lVar2 = *param_2; lVar2 != 0; lVar2 = *(longlong *)(lVar2 + 0xfd0)) {
    if (*(uint *)(pcVar4 + 4) <= *(int *)(pcVar4 + 8) + 1U) {
      SessionSendBuffer_Grow(pcVar4);
    }
    RefCnt_AddRef(lVar2,L"source\\SessionBuffer.cpp",0x74);
    lVar3 = *(longlong *)(lVar2 + 0xfc8);
    if (lVar3 == 0) {
      lVar3 = lVar2 + 0x20;
    }
    uVar1 = (**(code **)(**(longlong **)(param_1 + 0x40) + 0x30))
                      (*(longlong **)(param_1 + 0x40),0,lVar2 + 0x18,0xfa8,lVar3,&local_res18);
    *(undefined4 *)(*(longlong *)(pcVar4 + 0x10) + (ulonglong)*(uint *)(pcVar4 + 8) * 0x10) = uVar1;
    *(undefined8 *)(*(longlong *)(pcVar4 + 0x10) + 8 + (ulonglong)*(uint *)(pcVar4 + 8) * 0x10) =
         local_res18;
    *(longlong *)(*(longlong *)(pcVar4 + 0x18) + (ulonglong)*(uint *)(pcVar4 + 8) * 8) = lVar2;
    *(int *)(pcVar4 + 8) = *(int *)(pcVar4 + 8) + 1;
  }
  if ((*(longlong *)(param_1 + 0x98) == 0) && (*(int *)(pcVar4 + 8) != 0)) {
    *(char **)(param_1 + 0x98) = pcVar4;
    *(char **)(param_1 + 0x38) = pcVar4;
    lVar5 = param_1 + 8;
  }
  lVar3 = (ulonglong)*(uint *)(param_1 + 0x78) + (ulonglong)*(uint *)(param_1 + 0x50);
  lVar2 = *(longlong *)(param_1 + 0xa0);
  if (*(longlong *)(param_1 + 0xa0) < lVar3) {
    lVar2 = lVar3;
  }
  *(longlong *)(param_1 + 0xa0) = lVar2;
  return lVar5;
}



// ===== sub_2FFB0  SessionSendBuffer_RemoveSent  size=434 =====

longlong SessionSendBuffer_RemoveSent(longlong param_1)

{
  longlong lVar1;
  undefined4 in_EDX;
  undefined4 uVar2;
  longlong lVar3;
  longlong lVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined8 uVar7;
  undefined8 in_stack_ffffffffffffffe0;
  
  uVar5 = 0;
  if (*(longlong *)(param_1 + 0x98) == 0) {
    lVar4 = *(longlong *)(param_1 + 0x38);
    if (lVar4 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined4 *)(lVar4 + 8);
    }
    uVar7 = *(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x68);
    LogWrite(0,(ushort *)L"source\\SessionBuffer.cpp",0xa3,
             (ushort *)
             L"== CRASH == [session], cannot remove send buffer; curSendingList is NULL, session-id:%I64X, sent-size:%u, context-buffer:0x%p, context-buffer-count:%d"
             ,uVar7,CONCAT44((int)((ulonglong)in_stack_ffffffffffffffe0 >> 0x20),in_EDX),lVar4,uVar2
            );
    lVar3 = *(longlong *)(param_1 + 0x38);
    if (lVar3 != 0) {
      uVar5 = *(undefined4 *)(lVar3 + 8);
    }
    Assert_FailW((ushort *)L"source\\SessionBuffer.cpp",0xa3,
                 (ushort *)
                 L"== CRASH == [session], cannot remove send buffer; curSendingList is NULL, session-id:%I64X, sent-size:%u, context-buffer:0x%p, context-buffer-count:%d"
                 ,*(undefined8 *)(*(longlong *)(param_1 + 0x30) + 0x68),
                 CONCAT44((int)((ulonglong)uVar7 >> 0x20),in_EDX),lVar3,
                 CONCAT44((int)((ulonglong)lVar4 >> 0x20),uVar5));
    return 0;
  }
  uVar6 = 0;
  if (*(int *)(*(longlong *)(param_1 + 0x98) + 8) != 0) {
    lVar3 = 0;
    lVar4 = 0;
    do {
      lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x98) + 0x18);
      if (*(longlong *)(lVar1 + lVar4) != 0) {
        RefCnt_Release(*(longlong **)(lVar1 + lVar4),L"source\\SessionBuffer.cpp",0xaf);
      }
      uVar6 = uVar6 + 1;
      lVar3 = lVar3 + 0x10;
      *(undefined8 *)(lVar4 + *(longlong *)(*(longlong *)(param_1 + 0x98) + 0x18)) = 0;
      *(undefined8 *)(*(longlong *)(*(longlong *)(param_1 + 0x98) + 0x10) + -8 + lVar3) = 0;
      *(undefined4 *)(*(longlong *)(*(longlong *)(param_1 + 0x98) + 0x10) + -0x10 + lVar3) = 0;
      lVar4 = lVar4 + 8;
    } while (uVar6 < *(uint *)(*(longlong *)(param_1 + 0x98) + 8));
  }
  *(undefined4 *)(*(longlong *)(param_1 + 0x98) + 8) = 0;
  lVar4 = *(longlong *)(*(longlong *)(param_1 + 0x98) + 0x20);
  if (*(int *)(lVar4 + 8) == 0) {
    *(undefined8 *)(param_1 + 0x98) = 0;
    *(undefined8 *)(param_1 + 0x38) = 0;
    return 0;
  }
  *(longlong *)(param_1 + 0x98) = lVar4;
  *(longlong *)(param_1 + 0x38) = lVar4;
  return param_1 + 8;
}



// ===== sub_30170  SessionSendBuffer_Initialize  size=155 =====

ulonglong SessionSendBuffer_Initialize(longlong param_1,longlong param_2)

{
  uint uVar1;
  ulonglong extraout_RAX;
  longlong lVar2;
  uint uVar3;
  
  uVar3 = 0;
  lVar2 = param_1 + 0x50;
  do {
    if (*(int *)(lVar2 + -4) != 0) {
      LogWrite(0,(ushort *)L"source\\SessionBuffer.cpp",0xd8,
               (ushort *)L"== CRASH == [session], SessionSendBuffer Initialize error");
      Assert_FailW((ushort *)L"source\\SessionBuffer.cpp",0xd8,
                   (ushort *)L"== CRASH == [session], SessionSendBuffer Initialize error");
      return extraout_RAX & 0xffffffffffffff00;
    }
    uVar1 = uVar3 - 1;
    *(longlong *)(lVar2 + 8) = param_2;
    *(longlong *)(lVar2 + 0x10) = param_2 + 0x2a0;
    uVar3 = uVar3 + 1;
    *(undefined1 *)(lVar2 + -8) = 0;
    *(undefined8 *)(lVar2 + -4) = 0x2a;
    param_2 = param_2 + 0x3f0;
    *(ulonglong *)(lVar2 + 0x18) = param_1 + 0x48 + (ulonglong)(uVar1 & 1) * 0x28;
    lVar2 = lVar2 + 0x28;
  } while (uVar3 < 2);
  return 1;
}



// ===== sub_30210  SessionSendBuffer_Clear  size=185 =====

void SessionSendBuffer_Clear(longlong param_1)

{
  longlong *plVar1;
  uint uVar2;
  
  plVar1 = (longlong *)(param_1 + 0x60);
  uVar2 = 0;
  do {
    SessionSendBuffer_ReleasePackets(param_1 + 0x48 + (longlong)(int)uVar2 * 0x28);
    if ((char)plVar1[-3] != '\0') {
      if (plVar1[-1] != 0) {
        (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                  (&PTR_PTR_7ff6ce7b06d8,plVar1[-1],L"source\\SessionBuffer.cpp",0xff);
        plVar1[-1] = 0;
      }
      if (*plVar1 != 0) {
        (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x38))
                  (&PTR_PTR_7ff6ce7b06d8,*plVar1,L"source\\SessionBuffer.cpp",0x104);
        *plVar1 = 0;
      }
      *(undefined4 *)((longlong)plVar1 + -0x14) = 0;
      *(undefined1 *)(plVar1 + -3) = 0;
    }
    uVar2 = uVar2 + 1;
    plVar1 = plVar1 + 5;
  } while (uVar2 < 2);
  *(undefined8 *)(param_1 + 0x98) = 0;
  return;
}



// ===== sub_302D0  SessionSendBuffer_Grow  size=368 =====

void SessionSendBuffer_Grow(char *param_1)

{
  uint uVar1;
  void *_Src;
  void *_Src_00;
  uint uVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  
  uVar1 = *(uint *)(param_1 + 4);
  uVar4 = (ulonglong)uVar1;
  if (*param_1 != '\0') {
    *(uint *)(param_1 + 4) = uVar1 * 2;
    uVar3 = (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x30))
                      (&PTR_PTR_7ff6ce7b06d8,*(undefined8 *)(param_1 + 0x10),
                       (ulonglong)(uVar1 * 2) << 4,uVar4 << 4,L"source\\SessionBuffer.cpp",0x131);
    *(undefined8 *)(param_1 + 0x10) = uVar3;
    uVar3 = (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x30))
                      (&PTR_PTR_7ff6ce7b06d8,*(undefined8 *)(param_1 + 0x18),
                       (ulonglong)*(uint *)(param_1 + 4) << 3,uVar4 * 8,L"source\\SessionBuffer.cpp"
                       ,0x132);
    *(undefined8 *)(param_1 + 0x18) = uVar3;
    return;
  }
  uVar2 = 2;
  _Src = *(void **)(param_1 + 0x10);
  _Src_00 = *(void **)(param_1 + 0x18);
  param_1[4] = '\x02';
  param_1[5] = '\0';
  param_1[6] = '\0';
  param_1[7] = '\0';
  if (2 < uVar1 * 2) {
    do {
      uVar2 = uVar2 * 2;
      *(uint *)(param_1 + 4) = uVar2;
    } while (uVar2 < uVar1 * 2);
  }
  *param_1 = '\x01';
  uVar3 = (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x20))
                    (&PTR_PTR_7ff6ce7b06d8,(ulonglong)*(uint *)(param_1 + 4) << 4,
                     L"source\\SessionBuffer.cpp",0x121);
  *(undefined8 *)(param_1 + 0x10) = uVar3;
  uVar3 = (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x20))
                    (&PTR_PTR_7ff6ce7b06d8,(ulonglong)*(uint *)(param_1 + 4) << 3,
                     L"source\\SessionBuffer.cpp",0x122);
  *(undefined8 *)(param_1 + 0x18) = uVar3;
  if (_Src != (void *)0x0) {
    memmove(*(void **)(param_1 + 0x10),_Src,uVar4 << 4);
  }
  if (_Src_00 != (void *)0x0) {
    memmove(*(void **)(param_1 + 0x18),_Src_00,uVar4 << 3);
  }
  return;
}



// ===== sub_30440  SessionSendBuffer_ReleasePackets  size=353 =====

void SessionSendBuffer_ReleasePackets(longlong param_1)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  longlong lVar4;
  uint uVar5;
  longlong *plVar6;
  wchar_t *in_stack_ffffffffffffffc8;
  undefined4 uVar7;
  
  if (*(longlong *)(param_1 + 0x18) != 0) {
    uVar5 = 0;
    if (*(int *)(param_1 + 8) != 0) {
      lVar4 = 0;
      do {
        if (*(longlong *)(lVar4 + *(longlong *)(param_1 + 0x18)) != 0) {
          plVar3 = *(longlong **)(lVar4 + *(longlong *)(param_1 + 0x18));
          if (*(int *)((longlong)plVar3 + 0xc) < 1) {
            uVar7 = 0x7ff6;
            plVar6 = plVar3;
            LogWrite(0,(ushort *)
                       L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                     ,0xa7,(ushort *)
                           L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                     ,plVar3,*(int *)((longlong)plVar3 + 0xc),
                     CONCAT44((int)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20),(int)plVar3[1]),
                     L"source\\SessionBuffer.cpp",0x141);
            in_stack_ffffffffffffffc8 = L"source\\SessionBuffer.cpp";
            Assert_FailW((ushort *)
                         L"e:\\dailybuild01\\achievementdaemon-garena-0.0.210\\depot\\branch\\210grn\\program\\server\\bloodlib\\include\\RefCntObject.h"
                         ,0xa7,(ushort *)
                               L"== CRASH == [ref obj], cannot remove reference count, this:0x%p, ref:%d, tag:0x%08x, file:%s, line:%d"
                         ,plVar3,CONCAT44((int)((ulonglong)plVar6 >> 0x20),
                                          *(undefined4 *)((longlong)plVar3 + 0xc)),(int)plVar3[1],
                         L"source\\SessionBuffer.cpp",CONCAT44(uVar7,0x141));
          }
          else {
            LOCK();
            piVar1 = (int *)((longlong)plVar3 + 0xc);
            iVar2 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if ((uint *)plVar3[2] != (uint *)0x0) {
              RefCntHistory_Add((uint *)plVar3[2],(short)(iVar2 + -1),L"source\\SessionBuffer.cpp",
                                0x141,2);
            }
            if (iVar2 + -1 == 0) {
              (**(code **)(*plVar3 + 8))(plVar3,L"source\\SessionBuffer.cpp",0x141);
            }
          }
          *(undefined8 *)(lVar4 + *(longlong *)(param_1 + 0x18)) = 0;
        }
        uVar5 = uVar5 + 1;
        lVar4 = lVar4 + 8;
      } while (uVar5 < *(uint *)(param_1 + 8));
    }
    *(undefined4 *)(param_1 + 8) = 0;
  }
  return;
}


