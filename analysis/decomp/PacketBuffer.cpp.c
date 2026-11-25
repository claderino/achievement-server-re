// #### module: PacketBuffer.cpp   (12 functions) ####

// ===== sub_26990  Packet_ComposeFields  size=808 =====

ulonglong Packet_ComposeFields
                    (float *param_1,uint param_2,char *param_3,ulonglong param_4,longlong param_5)

{
  float *pfVar1;
  char cVar2;
  undefined8 *puVar3;
  short *_Src;
  void *pvVar4;
  size_t _Size;
  short sVar5;
  ulonglong uVar6;
  longlong lVar7;
  int line;
  short *psVar8;
  short *psVar9;
  char *pcVar10;
  float *pfVar11;
  float *pfVar12;
  float *pfVar13;
  
  pfVar13 = (float *)((ulonglong)param_2 + (longlong)param_1);
  if (param_4 == 0) {
    uVar6 = 0xffffffffffffffff;
    pcVar10 = param_3;
    do {
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      cVar2 = *pcVar10;
      pcVar10 = pcVar10 + 1;
    } while (cVar2 != '\0');
    param_4 = ~uVar6 - 1;
  }
  pfVar12 = param_1;
  if (*param_3 != '\0') {
    psVar8 = (short *)(param_5 + -8);
    pcVar10 = param_3;
    pfVar11 = param_1;
    do {
      pfVar12 = pfVar11;
      if (param_4 <= (ulonglong)((longlong)pcVar10 - (longlong)param_3)) break;
      psVar9 = psVar8;
      switch(*pcVar10) {
      case ';':
        break;
      default:
        LogWrite(0,(ushort *)L"source\\PacketBuffer.cpp",0xb1,(ushort *)L"Unknown type %C",
                 (int)*pcVar10);
        LogWrite(0,(ushort *)L"source\\PacketBuffer.cpp",0xb2,(ushort *)L"== CRASH == ASSERT CRASH")
        ;
        Assert_FailW((ushort *)L"source\\PacketBuffer.cpp",0xb2,
                     (ushort *)L"== CRASH == ASSERT CRASH");
        line = 0xb2;
        goto LAB_7ff6ce726c9b;
      case 'C':
      case 'E':
      case 'U':
      case 'h':
      case 'u':
        pfVar12 = (float *)((longlong)pfVar11 + 2);
        if (pfVar13 < pfVar12) goto LAB_7ff6ce726beb;
        psVar9 = psVar8 + 4;
        *(short *)pfVar11 = psVar8[4];
        break;
      case 'K':
      case 'b':
        sVar5 = psVar8[8];
        pvVar4 = *(void **)(psVar8 + 4);
        psVar9 = psVar8 + 8;
        pfVar12 = (float *)((longlong)sVar5 + 2U + (longlong)pfVar11);
        if (pfVar13 < pfVar12) goto LAB_7ff6ce726beb;
        *(short *)pfVar11 = sVar5;
        memmove((short *)((longlong)pfVar11 + 2),pvVar4,(longlong)sVar5);
        break;
      case 'P':
        if ((float *)((longlong)pfVar11 + 1U) <= pfVar13) {
          pfVar1 = (float *)((longlong)pfVar11 + 3);
          *(char *)pfVar11 = (char)psVar8[4];
          if (pfVar1 <= pfVar13) {
            psVar9 = psVar8 + 0x10;
            *(short *)((longlong)pfVar11 + 1U) = psVar8[8];
            sVar5 = *psVar9;
            pvVar4 = *(void **)(psVar8 + 0xc);
            pfVar12 = (float *)((longlong)sVar5 + 2U + (longlong)pfVar1);
            if (pfVar12 <= pfVar13) {
              *(short *)pfVar1 = sVar5;
              memmove((undefined1 *)((longlong)pfVar11 + 5),pvVar4,(longlong)sVar5);
              break;
            }
          }
        }
LAB_7ff6ce726beb:
        LogWrite(0,(ushort *)L"source\\PacketBuffer.cpp",0xbc,(ushort *)L"Compose overflow.");
        LogWrite(0,(ushort *)L"source\\PacketBuffer.cpp",0xbd,(ushort *)L"== CRASH == ASSERT CRASH")
        ;
        Assert_FailW((ushort *)L"source\\PacketBuffer.cpp",0xbd,
                     (ushort *)L"== CRASH == ASSERT CRASH");
        line = 0xbd;
LAB_7ff6ce726c9b:
        Assert_FailA("source\\PacketBuffer.cpp",line,"");
        return 0;
      case 'Q':
      case 'c':
        pfVar12 = (float *)((longlong)pfVar11 + 1);
        if (pfVar13 < pfVar12) goto LAB_7ff6ce726beb;
        psVar9 = psVar8 + 4;
        *(char *)pfVar11 = (char)psVar8[4];
        break;
      case 'd':
      case 'i':
        pfVar12 = pfVar11 + 1;
        if (pfVar13 < pfVar12) goto LAB_7ff6ce726beb;
        psVar9 = psVar8 + 4;
        *pfVar11 = *(float *)(psVar8 + 4);
        break;
      case 'f':
        pfVar12 = pfVar11 + 1;
        if (pfVar13 < pfVar12) goto LAB_7ff6ce726beb;
        psVar9 = psVar8 + 4;
        *pfVar11 = (float)*(double *)(psVar8 + 4);
        break;
      case 'o':
        pfVar12 = pfVar11 + 4;
        if (pfVar13 < pfVar12) goto LAB_7ff6ce726beb;
        puVar3 = *(undefined8 **)(psVar8 + 4);
        psVar9 = psVar8 + 4;
        *(undefined8 *)pfVar11 = *puVar3;
        *(undefined8 *)(pfVar11 + 2) = puVar3[1];
        break;
      case 'q':
        pfVar12 = pfVar11 + 2;
        if (pfVar13 < pfVar12) goto LAB_7ff6ce726beb;
        psVar9 = psVar8 + 4;
        *(undefined8 *)pfVar11 = *(undefined8 *)(psVar8 + 4);
        break;
      case 's':
        _Src = *(short **)(psVar8 + 4);
        lVar7 = -1;
        psVar9 = psVar8 + 4;
        psVar8 = _Src;
        do {
          if (lVar7 == 0) break;
          lVar7 = lVar7 + -1;
          sVar5 = *psVar8;
          psVar8 = psVar8 + 1;
        } while (sVar5 != 0);
        sVar5 = ~(ushort)lVar7 - 1;
        _Size = (longlong)sVar5 * 2;
        pfVar12 = (float *)(_Size + 2 + (longlong)pfVar11);
        if (pfVar13 < pfVar12) goto LAB_7ff6ce726beb;
        *(short *)pfVar11 = sVar5;
        memmove((short *)((longlong)pfVar11 + 2),_Src,_Size);
      }
      pcVar10 = pcVar10 + 1;
      psVar8 = psVar9;
      pfVar11 = pfVar12;
    } while (*pcVar10 != '\0');
  }
  return (longlong)pfVar12 - (longlong)param_1 & 0xffff;
}



// ===== sub_26D20  Packet_DecomposeFields  size=1047 =====

ulonglong Packet_DecomposeFields
                    (short *param_1,uint param_2,char *param_3,ulonglong param_4,longlong param_5)

{
  char cVar1;
  short sVar2;
  short sVar3;
  undefined8 *puVar4;
  undefined2 *_Dst;
  short *psVar5;
  char *pcVar6;
  short *psVar7;
  short sVar8;
  longlong lVar9;
  ulonglong uVar10;
  short *psVar11;
  short *psVar12;
  short *psVar13;
  char *pcVar14;
  undefined8 *puVar15;
  int iVar16;
  size_t _Size;
  wchar_t *pwVar17;
  
  psVar13 = (short *)((ulonglong)param_2 + (longlong)param_1);
  if (param_4 == 0) {
    uVar10 = 0xffffffffffffffff;
    pcVar14 = param_3;
    do {
      if (uVar10 == 0) break;
      uVar10 = uVar10 - 1;
      cVar1 = *pcVar14;
      pcVar14 = pcVar14 + 1;
    } while (cVar1 != '\0');
    param_4 = ~uVar10 - 1;
  }
  psVar12 = param_1;
  if (*param_3 != '\0') {
    puVar15 = (undefined8 *)(param_5 + -8);
    psVar11 = param_1;
    pcVar14 = param_3;
    do {
      psVar12 = psVar11;
      if (param_4 <= (ulonglong)((longlong)pcVar14 - (longlong)param_3)) break;
      switch(*pcVar14) {
      case ';':
        break;
      default:
        LogWrite(0,(ushort *)L"source\\PacketBuffer.cpp",0x193,(ushort *)L"Unknown type %C",
                 (int)*pcVar14);
        return 0;
      case 'C':
      case 'E':
      case 'U':
      case 'h':
      case 'u':
        psVar12 = psVar11 + 1;
        if (psVar13 < psVar12) {
LAB_7ff6ce7270fa:
          pwVar17 = L"Decompose overflow.";
          iVar16 = 0x19d;
LAB_7ff6ce727062:
          LogWrite(0,(ushort *)L"source\\PacketBuffer.cpp",iVar16,(ushort *)pwVar17);
          return 0;
        }
        puVar4 = puVar15 + 1;
        puVar15 = puVar15 + 1;
        *(short *)*puVar4 = *psVar11;
        break;
      case 'K':
      case 'b':
        if (psVar13 < psVar11 + 1) goto LAB_7ff6ce7270fa;
        sVar2 = *psVar11;
        puVar4 = puVar15 + 1;
        psVar5 = (short *)puVar15[2];
        puVar15 = puVar15 + 2;
        if (sVar2 < 0) {
          pwVar17 = L"src size underflow";
          iVar16 = 300;
LAB_7ff6ce727034:
          LogWrite(0,(ushort *)L"source\\PacketBuffer.cpp",iVar16,(ushort *)pwVar17);
          return 0;
        }
        if (*psVar5 < sVar2) {
          pwVar17 = L"not enough buffer";
          iVar16 = 0x131;
          goto LAB_7ff6ce727034;
        }
        psVar12 = (short *)((longlong)sVar2 + 2U + (longlong)psVar11);
        if (psVar13 < psVar12) {
          pwVar17 = L"buffer overflow";
          iVar16 = 0x136;
          goto LAB_7ff6ce727034;
        }
        memmove((void *)*puVar4,psVar11 + 1,(longlong)sVar2);
        *psVar5 = sVar2;
        break;
      case 'P':
        if (psVar13 < (short *)((longlong)psVar11 + 5U)) goto LAB_7ff6ce7270fa;
        pcVar6 = (char *)puVar15[1];
        sVar8 = *psVar11;
        puVar4 = puVar15 + 3;
        sVar2 = *(short *)((longlong)psVar11 + 1);
        sVar3 = *(short *)((longlong)psVar11 + 3);
        psVar5 = (short *)puVar15[2];
        puVar15 = puVar15 + 4;
        psVar7 = (short *)*puVar15;
        if ((char)sVar8 < '\x01') {
          pwVar17 = L"invalid property type id";
          iVar16 = 0x150;
          goto LAB_7ff6ce727034;
        }
        if (sVar2 < 0) {
          pwVar17 = L"src count underflow";
          iVar16 = 0x155;
          goto LAB_7ff6ce727034;
        }
        if (sVar3 < 0) {
          pwVar17 = L"src size underflow";
          iVar16 = 0x15a;
          goto LAB_7ff6ce727034;
        }
        if (*psVar7 < sVar3) {
          pwVar17 = L"not enough buffer";
          iVar16 = 0x15f;
          goto LAB_7ff6ce727034;
        }
        _Size = (size_t)sVar3;
        if (psVar13 < (short *)((longlong)psVar11 + _Size + 4)) {
          pwVar17 = L"buffer overflow";
          iVar16 = 0x164;
          goto LAB_7ff6ce727034;
        }
        memmove((void *)*puVar4,*(void **)((longlong)psVar11 + 5U),_Size);
        psVar12 = (short *)((longlong)psVar11 + _Size + 5);
        *pcVar6 = (char)sVar8;
        *psVar7 = sVar3;
        *psVar5 = sVar2;
        break;
      case 'Q':
      case 'c':
        psVar12 = (short *)((longlong)psVar11 + 1);
        if (psVar13 < psVar12) goto LAB_7ff6ce7270fa;
        puVar4 = puVar15 + 1;
        puVar15 = puVar15 + 1;
        *(char *)*puVar4 = (char)*psVar11;
        break;
      case 'd':
      case 'f':
      case 'i':
        psVar12 = psVar11 + 2;
        if (psVar13 < psVar12) goto LAB_7ff6ce7270fa;
        puVar4 = puVar15 + 1;
        puVar15 = puVar15 + 1;
        *(undefined4 *)*puVar4 = *(undefined4 *)psVar11;
        break;
      case 'o':
        psVar12 = psVar11 + 8;
        if (psVar13 < psVar12) goto LAB_7ff6ce7270fa;
        puVar4 = (undefined8 *)puVar15[1];
        puVar15 = puVar15 + 1;
        *puVar4 = *(undefined8 *)psVar11;
        puVar4[1] = *(undefined8 *)(psVar11 + 4);
        break;
      case 'q':
        psVar12 = psVar11 + 4;
        if (psVar13 < psVar12) goto LAB_7ff6ce7270fa;
        puVar4 = puVar15 + 1;
        puVar15 = puVar15 + 1;
        *(undefined8 *)*puVar4 = *(undefined8 *)psVar11;
        break;
      case 's':
        if (psVar13 < psVar11 + 1) goto LAB_7ff6ce7270fa;
        sVar2 = *psVar11;
        _Dst = (undefined2 *)puVar15[1];
        sVar3 = *(short *)(puVar15 + 2);
        puVar15 = puVar15 + 2;
        *_Dst = 0;
        if (sVar2 < 0) {
          pwVar17 = L"length underflow";
          iVar16 = 0x10c;
          goto LAB_7ff6ce727062;
        }
        if ((int)sVar3 < sVar2 + 1) {
          pwVar17 = L"string buffer is too small";
          iVar16 = 0x111;
          goto LAB_7ff6ce727062;
        }
        lVar9 = (longlong)sVar2;
        psVar12 = psVar11 + lVar9 + 1;
        if (psVar13 < psVar12) {
          pwVar17 = L"length overflow";
          iVar16 = 0x116;
          goto LAB_7ff6ce727034;
        }
        memmove(_Dst,psVar11 + 1,lVar9 * 2);
        _Dst[lVar9] = 0;
      }
      pcVar14 = pcVar14 + 1;
      psVar11 = psVar12;
    } while (*pcVar14 != '\0');
  }
  return (longlong)psVar12 - (longlong)param_1 & 0xffff;
}



// ===== sub_271A0  Packet_EncryptChain  size=261 =====

undefined8 Packet_EncryptChain(longlong param_1,longlong *param_2,longlong *param_3)

{
  int iVar1;
  ulonglong in_RAX;
  ulonglong extraout_RAX;
  int iVar2;
  undefined1 local_res10 [8];
  uint local_res20 [2];
  int local_28 [4];
  
  if (param_2 != (longlong *)0x0) {
    local_res10[0] = 0;
    for (; param_1 != 0; param_1 = *(longlong *)(param_1 + 0xfd0)) {
      if (*(longlong *)(param_1 + 0xfc8) == 0) {
        local_res20[0] = 0xfa2;
        iVar2 = (int)*(short *)(param_1 + 0x20);
        if (param_3 != (longlong *)0x0) {
          local_28[0] = iVar2 + -2;
          iVar1 = (**(code **)(*param_3 + 8))(param_3,param_1 + 0x22,local_28,local_res10);
          if (iVar1 == 0) {
            iVar2 = local_28[0] + 2;
          }
        }
        iVar2 = (**(code **)(*param_2 + 0x20))
                          (param_2,param_1 + 0x1e,local_res20,iVar2,local_res10[0]);
        if (iVar2 != 0) {
          LogWrite(0,(ushort *)L"source\\PacketBuffer.cpp",0x3c7,
                   (ushort *)L"PacketBuffer, cannot ecrypt packet, error-code:%d",iVar2);
          return extraout_RAX & 0xffffffffffffff00;
        }
        in_RAX = (ulonglong)local_res20[0];
        *(longlong *)(param_1 + 0xfc8) = param_1 + 0x1e;
        *(uint *)(param_1 + 0xfc0) = local_res20[0];
      }
    }
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}



// ===== sub_272D0  PacketBuffer_Acquire  size=200 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * PacketBuffer_Acquire(uint *param_1)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  if (*(longlong *)(param_1 + 2) == 0) {
    if (*param_1 != 0) {
      LogWrite(0,(ushort *)L"source\\PacketBuffer.cpp",0x407,(ushort *)&DAT_7ff6ce791a10,*param_1);
      Assert_FailW((ushort *)L"source\\PacketBuffer.cpp",0x407,(ushort *)&DAT_7ff6ce791a10,
                   (ulonglong)*param_1);
    }
    puVar2 = PacketBufferPool_AllocBatch();
    *param_1 = 0x10;
    *(undefined8 **)(param_1 + 2) = puVar2;
  }
  puVar2 = *(undefined8 **)(param_1 + 2);
  uVar1 = puVar2[0x1fa];
  *param_1 = *param_1 - 1;
  *(undefined8 *)(param_1 + 2) = uVar1;
  puVar2[0x1fa] = 0;
  LOCK();
  *(int *)((longlong)puVar2 + 0xc) = *(int *)((longlong)puVar2 + 0xc) + 1;
  UNLOCK();
  *(undefined4 *)((longlong)puVar2 + 0xc) = 1;
  puVar2[2] = 0;
  *puVar2 = &PTR_Thread_Destroy_7ff6ce791a90;
  *(undefined4 *)(puVar2 + 1) = 0x50a;
  *(undefined4 *)(puVar2 + 0x1f8) = 0;
  puVar2[0x1f9] = 0;
  puVar2[3] = 0;
  *(undefined2 *)(puVar2 + 4) = 0;
  puVar2[0x1fa] = 0;
  LOCK();
  _DAT_7ff6ce7b7a80 = _DAT_7ff6ce7b7a80 + 1;
  UNLOCK();
  return puVar2;
}



// ===== sub_274A0  PacketBuffer_TLS_Init  size=107 =====

void PacketBuffer_TLS_Init(void)

{
  longlong lVar1;
  undefined4 *puVar2;
  
  lVar1 = *(longlong *)ThreadLocalStoragePointer;
  if (*(longlong *)(lVar1 + 0x20) == 0) {
    puVar2 = (undefined4 *)
             (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                       (&PTR_PTR_7ff6ce7b06d8,0x10,L"source\\PacketBuffer.cpp",0x448);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0;
      *(undefined8 *)(puVar2 + 2) = 0;
    }
    *(undefined4 **)(lVar1 + 0x20) = puVar2;
  }
  PacketBuffer_TLS_GlobalInit();
  return;
}



// ===== sub_27510  PacketBuffer_TLS_GlobalInit  size=164 =====

void PacketBuffer_TLS_GlobalInit(void)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  if (DAT_7ff6ce7b7a10 == (ulonglong *)0x0) {
    uVar3 = 0x400;
    do {
      uVar3 = uVar3 * 2;
    } while (uVar3 < 0xfd8);
    puVar1 = (ulonglong *)
             (**(code **)(PTR_PTR_7ff6ce7b06d8 + 0x18))
                       (&PTR_PTR_7ff6ce7b06d8,0x48,L"source\\PacketBuffer.cpp",0x460);
    if (puVar1 == (ulonglong *)0x0) {
      puVar1 = (ulonglong *)0x0;
    }
    else {
      InitializeCriticalSection((LPCRITICAL_SECTION)(puVar1 + 4));
      uVar2 = (ulonglong)DAT_7ff6ce7b7638;
      *puVar1 = 0;
      puVar1[2] = 0;
      puVar1[3] = 0;
      puVar1[1] = uVar2;
    }
    DAT_7ff6ce7b7a10 = puVar1;
    PagePoolManager_Init(puVar1,uVar3);
  }
  return;
}



// ===== sub_275C0  PacketBufferPool_AllocBatch  size=387 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * PacketBufferPool_AllocBatch(void)

{
  longlong *plVar1;
  LPVOID pvVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf960);
  puVar5 = DAT_7ff6ce7b7a18;
  puVar6 = (undefined8 *)0x0;
  for (iVar3 = 0; (DAT_7ff6ce7b7a18 != (undefined8 *)0x0 && (iVar3 < 0x10)); iVar3 = iVar3 + 1) {
    puVar6 = DAT_7ff6ce7b7a18;
    DAT_7ff6ce7b7a18 = (undefined8 *)DAT_7ff6ce7b7a18[0x1fa];
  }
  _DAT_7ff6ce7b7a20 = _DAT_7ff6ce7b7a20 - iVar3;
  if (DAT_7ff6ce7b7a18 != (undefined8 *)0x0) {
    puVar6[0x1fa] = 0;
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf960);
  if (iVar3 < 0x10) {
    uVar7 = (ulonglong)(0x10 - iVar3);
    do {
      plVar1 = DAT_7ff6ce7b7a10;
      EnterCriticalSection((LPCRITICAL_SECTION)(DAT_7ff6ce7b7a10 + 4));
      if ((ulonglong)plVar1[3] <= (ulonglong)plVar1[2]) {
        pvVar2 = VirtualAlloc((LPVOID)0x0,plVar1[1],0x3000,4);
        plVar1[2] = (longlong)pvVar2;
        plVar1[3] = (longlong)pvVar2 + plVar1[1];
      }
      puVar4 = (undefined8 *)plVar1[2];
      plVar1[2] = (longlong)puVar4 + *plVar1;
      LeaveCriticalSection((LPCRITICAL_SECTION)(plVar1 + 4));
      if (puVar4 == (undefined8 *)0x0) {
        puVar4 = (undefined8 *)0x0;
      }
      else {
        *(undefined4 *)((longlong)puVar4 + 0xc) = 1;
        puVar4[2] = 0;
        *puVar4 = &PTR_Thread_Destroy_7ff6ce791a90;
        *(undefined4 *)(puVar4 + 1) = 0x50a;
        *(undefined4 *)(puVar4 + 0x1f8) = 0;
        puVar4[0x1f9] = 0;
        puVar4[3] = 0;
        *(undefined2 *)(puVar4 + 4) = 0;
        puVar4[0x1fa] = 0;
      }
      LOCK();
      *(int *)((longlong)puVar4 + 0xc) = *(int *)((longlong)puVar4 + 0xc) + -1;
      UNLOCK();
      if (puVar6 == (undefined8 *)0x0) {
        puVar5 = puVar4;
      }
      else {
        puVar6[0x1fa] = puVar4;
      }
      LOCK();
      _DAT_7ff6ce7b7a40 = _DAT_7ff6ce7b7a40 + 1;
      UNLOCK();
      uVar7 = uVar7 - 1;
      puVar6 = puVar4;
    } while (uVar7 != 0);
  }
  return puVar5;
}



// ===== sub_288A0  PacketBufferPool_Release  size=230 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void PacketBufferPool_Release(int *param_1,undefined8 *param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  int iVar4;
  undefined8 *puVar5;
  
  LOCK();
  _DAT_7ff6ce7b7b00 = _DAT_7ff6ce7b7b00 + -1;
  UNLOCK();
  (**(code **)*param_2)(param_2,0);
  param_2[4] = *(undefined8 *)(param_1 + 2);
  *param_1 = *param_1 + 1;
  *(undefined8 **)(param_1 + 2) = param_2;
  if (0x200 < *param_1) {
    puVar5 = (undefined8 *)0x0;
    if (0 < *param_1 / 2) {
      uVar3 = (ulonglong)(uint)(*param_1 / 2);
      do {
        puVar5 = param_2;
        uVar3 = uVar3 - 1;
        param_2 = (undefined8 *)puVar5[4];
      } while (uVar3 != 0);
    }
    puVar5[4] = 0;
    iVar4 = 1;
    *param_1 = *param_1 / 2;
    lVar1 = param_2[4];
    puVar5 = param_2;
    while (lVar1 != 0) {
      puVar5 = (undefined8 *)puVar5[4];
      iVar4 = iVar4 + 1;
      lVar1 = puVar5[4];
    }
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf988);
    _DAT_7ff6ce7b7a88 = _DAT_7ff6ce7b7a88 + iVar4;
    puVar2 = param_2;
    puVar5[4] = DAT_7ff6ce7b7a50;
    DAT_7ff6ce7b7a50 = puVar2;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_7ff6ce7cf988);
  }
  return;
}



// ===== sub_2B3C0  FreePacketThread_ctor  size=172 =====

undefined8 * FreePacketThread_ctor(undefined8 *param_1)

{
  longlong *plVar1;
  undefined8 *puVar2;
  HANDLE pvVar3;
  
  param_1[3] = 0x3c;
  *param_1 = &PTR_FreePacketThread_Destroy_7ff6ce793878;
  param_1[1] = 0;
  *(undefined1 *)(param_1 + 5) = 0;
  param_1[2] = 0;
  param_1[4] = 0;
  param_1[6] = 0;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 7));
  pvVar3 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
  plVar1 = param_1 + 0xc;
  param_1[6] = pvVar3;
  param_1[0xe] = 0;
  *(undefined4 *)(param_1 + 0xf) = 0;
  param_1[0xd] = plVar1;
  param_1[0x12] = 0;
  *(undefined4 *)(param_1 + 0x13) = 0;
  param_1[0x11] = plVar1;
  puVar2 = param_1 + 0x10;
  *plVar1 = (longlong)puVar2;
  *puVar2 = puVar2;
  plVar1 = param_1 + 0x14;
  puVar2 = param_1 + 0x18;
  param_1[0x16] = 0;
  *(undefined4 *)(param_1 + 0x17) = 0;
  *puVar2 = puVar2;
  *plVar1 = (longlong)puVar2;
  param_1[0x15] = plVar1;
  param_1[0x1a] = 0;
  *(undefined4 *)(param_1 + 0x1b) = 0;
  param_1[0x19] = plVar1;
  return param_1;
}



// ===== sub_2B470  FreePacketThread_Destroy  size=107 =====

undefined8 * FreePacketThread_Destroy(undefined8 *param_1)

{
  *param_1 = &PTR_FreePacketThread_Destroy_7ff6ce793878;
  PipeCommandList_Clear(param_1 + 0xc);
  PipeCommandList_Clear(param_1 + 0x14);
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 7));
  if ((HANDLE)param_1[6] != (HANDLE)0x0) {
    CloseHandle((HANDLE)param_1[6]);
    param_1[6] = 0;
  }
  *param_1 = Thread::vftable;
  return param_1;
}



// ===== sub_2B4E0  FreePacketThread_dtor  size=104 =====

void FreePacketThread_dtor(undefined8 *param_1)

{
  *param_1 = &PTR_FreePacketThread_Destroy_7ff6ce793878;
  PipeCommandList_Clear(param_1 + 0xc);
  PipeCommandList_Clear(param_1 + 0x14);
  DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 7));
  if ((HANDLE)param_1[6] != (HANDLE)0x0) {
    CloseHandle((HANDLE)param_1[6]);
    param_1[6] = 0;
  }
  *param_1 = Thread::vftable;
  return;
}



// ===== sub_2B550  FreePacketThread_Run  size=270 =====

void FreePacketThread_Run(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  
  LogBuffer_InitTLS();
  PacketBuffer_TLS_Init();
  if (*(char *)(param_1 + 0x28) != '\0') {
    plVar1 = (longlong *)(param_1 + 0x60);
    lVar2 = param_1 + 0x80;
    do {
      if (*(HANDLE *)(param_1 + 0x30) != (HANDLE)0x0) {
        WaitForSingleObject(*(HANDLE *)(param_1 + 0x30),1000);
      }
      *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(*(longlong *)(param_1 + 0x20) + 0x18);
      EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x38));
      if (*plVar1 != lVar2) {
        **(longlong **)(param_1 + 200) = *plVar1;
        *(undefined8 *)(*plVar1 + 8) = *(undefined8 *)(param_1 + 200);
        **(longlong **)(param_1 + 0x88) = param_1 + 0xc0;
        *(undefined8 *)(param_1 + 200) = *(undefined8 *)(param_1 + 0x88);
        *(undefined8 *)(param_1 + 0x70) = 0;
        *(undefined4 *)(param_1 + 0x78) = 0;
        *(longlong **)(param_1 + 0x68) = plVar1;
        *plVar1 = lVar2;
        *(undefined8 *)(param_1 + 0x90) = 0;
        *(undefined4 *)(param_1 + 0x98) = 0;
        *(longlong **)(param_1 + 0x88) = plVar1;
        *(longlong *)lVar2 = lVar2;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x38));
      PipeCommandProcessor_ProcessCommands((undefined8 *)(param_1 + 0xa0));
      PipeCommandList_Clear((longlong *)(param_1 + 0xa0));
    } while (*(char *)(param_1 + 0x28) != '\0');
  }
  return;
}


