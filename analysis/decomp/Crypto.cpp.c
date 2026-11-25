// #### module: Crypto.cpp   (94 functions) ####

// ===== sub_0E6F0  DataLogger_Log  size=117 =====

void DataLogger_Log(undefined8 param_1,int param_2,undefined8 param_3,undefined4 param_4,
                   wchar_t *param_5,char param_6)

{
  if (param_2 == 0) {
    DataLogger_LogV(2,param_3,param_4,param_5,&param_6);
  }
  else {
    if (param_2 == 1) {
      DataLogger_LogV(1,param_3,param_4,param_5,&param_6);
      return;
    }
    if (param_2 == 2) {
      DataLogger_LogV(0,param_3,param_4,param_5,&param_6);
      return;
    }
  }
  return;
}



// ===== sub_31540  FUN_7ff6ce731540  size=385 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce731540(void *param_1,int param_2)

{
  longlong lVar1;
  int iVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  longlong lVar6;
  longlong lVar7;
  int iVar8;
  int iVar9;
  undefined1 auStack_78 [32];
  undefined4 local_58;
  undefined2 local_54;
  undefined1 local_50 [32];
  ulonglong local_30;
  
  local_30 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_78;
  if (param_2 < 1) {
    local_30 = local_30 & 0xffffffffffffff00;
  }
  else {
    if ((DAT_7ff6ce7b7ac8 == (undefined8 *)0x0) &&
       ((uVar3 = FUN_7ff6ce731f50(), (char)uVar3 == '\0' || (DAT_7ff6ce7b7ac8 == (undefined8 *)0x0))
       )) {
      iVar9 = 0;
    }
    else {
      iVar9 = *(int *)(DAT_7ff6ce7b7ac8 + 1);
    }
    iVar8 = 0;
    lVar6 = 0;
    puVar5 = DAT_7ff6ce7b7ac8;
    if (0 < iVar9) {
      lVar7 = 0;
      do {
        if (puVar5 == (undefined8 *)0x0) {
          uVar3 = FUN_7ff6ce731f50();
          if ((char)uVar3 == '\0') goto LAB_7ff6ce731638;
          puVar5 = DAT_7ff6ce7b7ac8;
          if (DAT_7ff6ce7b7ac8 != (undefined8 *)0x0) goto LAB_7ff6ce7315ee;
        }
        else {
LAB_7ff6ce7315ee:
          if ((-1 < lVar6) && (iVar8 < *(int *)(puVar5 + 1))) {
            lVar1 = puVar5[2];
            local_58 = *(undefined4 *)(lVar1 + lVar7);
            local_54 = *(undefined2 *)(lVar1 + 4 + lVar7);
            uVar4 = FUN_7ff6ce7319a0((ulonglong)*(uint *)(lVar1 + 8 + lVar7),&local_58,
                                     (longlong)local_50);
            if (((int)uVar4 == 0) &&
               (iVar2 = memcmp(local_50,param_1,(longlong)param_2), puVar5 = DAT_7ff6ce7b7ac8,
               iVar2 == 0)) break;
LAB_7ff6ce731638:
            puVar5 = DAT_7ff6ce7b7ac8;
          }
        }
        lVar6 = lVar6 + 1;
        iVar8 = iVar8 + 1;
        lVar7 = lVar7 + 0xc;
      } while (lVar6 < iVar9);
    }
    if (puVar5 != (undefined8 *)0x0) {
      (**(code **)*puVar5)(puVar5,0);
      free(DAT_7ff6ce7b7ac8);
      DAT_7ff6ce7b7ac8 = (undefined8 *)0x0;
    }
    local_30 = (ulonglong)(iVar8 < iVar9);
  }
  return local_30;
}



// ===== sub_316D0  FUN_7ff6ce7316d0  size=675 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
FUN_7ff6ce7316d0(ulonglong param_1,short *param_2,int param_3,void *param_4,uint *param_5,
                undefined1 *param_6)

{
  undefined8 uVar1;
  ulonglong uVar2;
  int iVar3;
  uint uVar4;
  undefined1 uStack0000000000000000;
  undefined1 auStackY_2d8 [32];
  uint local_278;
  int local_274 [3];
  ulonglong local_268;
  undefined1 local_260 [40];
  undefined1 local_238 [512];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_2d8;
  local_278 = 0x20;
  local_274[1] = 0x200;
  if (param_5 == (uint *)0x0) {
    uVar4 = 0;
  }
  else {
    uVar4 = *param_5;
  }
  if (param_2 == (short *)0x0) {
    return 2;
  }
  if (param_3 < 1000) {
    return 3;
  }
  uVar1 = FUN_7ff6ce731be0(param_2,param_3,local_274,&local_268,local_260,&local_278,param_6,param_4
                           ,param_5,local_238,(uint *)(local_274 + 1));
  switch((int)uVar1) {
  case 0:
    if (local_274[0] == 0x11) {
      iVar3 = 0;
      if (*param_5 == 0) {
        iVar3 = 9;
      }
    }
    else {
      iVar3 = 5;
    }
    if (iVar3 == 0) {
      if ((local_268 != 0x9679f76f) && (local_268 <= param_1)) {
        if (param_4 != (void *)0x0) {
          memset(param_4,0,(longlong)(int)uVar4);
        }
        return 10;
      }
      if ((&uStack0000000000000000 == (undefined1 *)0x260) ||
         (uVar2 = FUN_7ff6ce731540(local_260,local_278), (char)uVar2 == '\0')) {
        if (param_4 != (void *)0x0) {
          memset(param_4,0,(longlong)(int)uVar4);
        }
        return 9;
      }
      if (local_274[0] == 0x11) {
        return 0;
      }
      if (param_4 == (void *)0x0) {
        return 0;
      }
      memset(param_4,0,(longlong)(int)*param_5);
      return 0;
    }
    if (iVar3 == 5) goto switchD_7ff6ce7317b6_caseD_2;
    if (iVar3 == 8) goto switchD_7ff6ce7317b6_caseD_8;
    if (iVar3 == 9) goto switchD_7ff6ce7317b6_caseD_9;
    break;
  case 2:
  case 5:
  case 6:
  case 7:
switchD_7ff6ce7317b6_caseD_2:
    if (param_4 != (void *)0x0) {
      memset(param_4,0,(longlong)(int)uVar4);
    }
    return 4;
  case 3:
    if (param_4 != (void *)0x0) {
      memset(param_4,0,(longlong)(int)uVar4);
    }
    return 5;
  case 8:
switchD_7ff6ce7317b6_caseD_8:
    if (param_4 != (void *)0x0) {
      memset(param_4,0,(longlong)(int)uVar4);
    }
    return 6;
  case 9:
switchD_7ff6ce7317b6_caseD_9:
    if (param_4 != (void *)0x0) {
      memset(param_4,0,(longlong)(int)uVar4);
    }
    return 7;
  }
  if (param_4 != (void *)0x0) {
    memset(param_4,0,(longlong)(int)uVar4);
  }
  return 1;
}



// ===== sub_319A0  FUN_7ff6ce7319a0  size=574 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_7ff6ce7319a0(undefined8 param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  undefined1 auStackY_268 [32];
  int local_218;
  uint local_214;
  undefined **local_210;
  undefined1 local_208;
  undefined8 local_200;
  undefined **local_1f8;
  undefined4 local_1f0;
  undefined1 local_1ec;
  uint local_88;
  char acStack_84 [4];
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined4 local_68;
  undefined1 local_64;
  undefined1 local_60 [24];
  uint local_48 [12];
  ulonglong local_18;
  
  local_200 = 0xfffffffffffffffe;
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_268;
  if (param_3 == 0) {
    uVar3 = 1;
  }
  else {
    local_208 = 0;
    local_210 = Ripemd160::vftable;
    local_80 = 0;
    local_78 = 0;
    local_70 = 0;
    local_68 = 0;
    local_64 = 0;
    _local_88 = 0x56484341;
    sprintf_s(acStack_84,0x10,"%03d.%03d.%03d.%03d");
    sprintf_s((char *)((longlong)&local_78 + 3),0x12,"%02X:%02X:%02X:%02X:%02X:%02X");
    local_218 = 0x14;
    uVar2 = FUN_7ff6ce734430(&local_210,&local_88,0x24,(longlong)local_60,&local_218);
    if ((char)uVar2 == '\0') {
      uVar3 = 2;
    }
    else {
      local_1f0 = 0;
      local_1ec = 0;
      local_1f8 = Aes128::vftable;
      local_214 = 0x30;
      FUN_7ff6ce7347e0();
      cVar1 = (*(code *)PTR_FUN_7ff6ce7b7650)(&local_1f8,local_60,local_218,0);
      if (cVar1 == '\0') {
        uVar3 = 2;
      }
      else {
        cVar1 = (*(code *)PTR_FUN_7ff6ce7b7658)(&local_1f8,&local_88,0x24,local_48);
        if (cVar1 == '\0') {
          uVar3 = 2;
        }
        else {
          local_218 = 0x20;
          uVar2 = FUN_7ff6ce734430(&local_210,local_48,local_214,param_3,&local_218);
          if ((char)uVar2 == '\0') {
            uVar3 = 2;
          }
          else {
            uVar3 = 0;
          }
        }
      }
    }
  }
  return uVar3;
}



// ===== sub_31BE0  FUN_7ff6ce731be0  size=868 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
FUN_7ff6ce731be0(short *param_1,int param_2,undefined4 *param_3,undefined8 *param_4,void *param_5,
                uint *param_6,undefined1 *param_7,void *param_8,uint *param_9,void *param_10,
                uint *param_11)

{
  uint *puVar1;
  char cVar2;
  int iVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  undefined1 auStackY_a08 [32];
  int local_9d8 [2];
  void *local_9d0;
  uint *local_9c8;
  undefined8 *local_9c0;
  undefined **local_9b8;
  undefined1 local_9b0;
  undefined4 *local_9a8;
  uint *local_9a0;
  void *local_998;
  undefined8 local_990;
  undefined **local_988;
  undefined4 local_980;
  longlong local_978;
  int local_96c;
  int local_800 [130];
  undefined8 local_5f8 [66];
  undefined1 local_3e8 [32];
  uint local_3c8;
  uint local_3c4;
  uint local_3c0;
  undefined1 local_3b8 [32];
  undefined8 local_398;
  undefined4 local_390;
  undefined1 local_38c [836];
  ulonglong local_48;
  
  local_990 = 0xfffffffffffffffe;
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_a08;
  local_9d0 = param_5;
  local_9c8 = param_6;
  local_998 = param_10;
  local_9a0 = param_11;
  if ((((param_2 == 1000) &&
       ((param_10 == (void *)0x0 || ((param_11 != (uint *)0x0 && (0xff < (int)*param_11)))))) &&
      ((param_5 == (void *)0x0 || ((param_6 != (uint *)0x0 && (0x1f < (int)*param_6)))))) &&
     ((param_8 == (void *)0x0 || ((param_9 != (uint *)0x0 && (299 < (int)*param_9)))))) {
    local_9b0 = 0;
    local_9b8 = Ripemd160::vftable;
    puVar1 = (uint *)(param_1 + 0x34);
    if (*param_1 == -0x314f) {
      if (param_1[1] == 6) {
        *param_7 = (char)param_1[0x12];
        local_9d8[0] = 0x20;
        local_9c0 = param_4;
        local_9a8 = param_3;
        uVar5 = FUN_7ff6ce734430(&local_9b8,puVar1,0x380,(longlong)local_3e8,local_9d8);
        if ((char)uVar5 == '\0') {
          uVar4 = 4;
        }
        else {
          iVar3 = memcmp(param_1 + 2,local_3e8,(longlong)local_9d8[0]);
          if (iVar3 == 0) {
            local_9d8[0] = 0x380;
            FUN_7ff6ce732330(&local_988);
            local_988 = RsaPublic::vftable;
            cVar2 = (**(code **)(local_978 + 8))(&local_978,0x400);
            if ((((cVar2 != '\0') &&
                 (uVar4 = FUN_7ff6ce734af0(local_5f8,&DAT_7ff6ce75e604,0x80), (char)uVar4 != '\0'))
                && (local_980 = 0, 0 < local_96c)) &&
               ((puVar1 != (uint *)0x0 &&
                (uVar4 = FUN_7ff6ce732810((longlong)&local_988,local_800,puVar1,0x380,
                                          (longlong)&local_3c8,local_9d8), (char)uVar4 != '\0')))) {
              if (local_3c8 == 0) {
                return 7;
              }
              if (local_3c4 == 0) {
                return 8;
              }
              local_9d8[0] = 0x20;
              uVar5 = FUN_7ff6ce734430(&local_9b8,(uint *)&local_398,600,(longlong)local_3e8,
                                       local_9d8);
              if (((char)uVar5 != '\0') &&
                 (iVar3 = memcmp(local_3b8,local_3e8,(longlong)local_9d8[0]), iVar3 == 0)) {
                *local_9c0 = local_398;
                *local_9a8 = local_390;
                if (local_998 != (void *)0x0) {
                  memmove(local_998,local_38c,(ulonglong)local_3c8);
                  *local_9a0 = local_3c8;
                }
                if (local_9d0 != (void *)0x0) {
                  memmove(local_9d0,local_38c + local_3c8,(ulonglong)local_3c4);
                  *local_9c8 = local_3c4;
                }
                if ((param_8 != (void *)0x0) &&
                   (memset(param_8,0,(longlong)(int)*param_9), local_3c0 != 0)) {
                  memmove(param_8,local_38c + local_3c8 + local_3c4,(ulonglong)local_3c0);
                  *param_9 = local_3c0;
                }
                return 0;
              }
            }
            uVar4 = 6;
          }
          else {
            uVar4 = 4;
          }
        }
      }
      else {
        uVar4 = 3;
      }
    }
    else {
      uVar4 = 2;
    }
  }
  else {
    uVar4 = 1;
  }
  return uVar4;
}



// ===== sub_31F50  FUN_7ff6ce731f50  size=139 =====

ulonglong FUN_7ff6ce731f50(void)

{
  int iVar1;
  ulonglong in_RAX;
  undefined4 extraout_var;
  ulonglong extraout_RAX;
  
  if (DAT_7ff6ce7b7ac8 != (undefined8 *)0x0) {
    return in_RAX & 0xffffffffffffff00;
  }
  DAT_7ff6ce7b7ac8 = malloc(0x18);
  *DAT_7ff6ce7b7ac8 = NIC::vftable;
  *(undefined4 *)(DAT_7ff6ce7b7ac8 + 1) = 0;
  *(undefined4 *)((longlong)DAT_7ff6ce7b7ac8 + 0xc) = 0xffffffff;
  DAT_7ff6ce7b7ac8[2] = 0;
  iVar1 = FUN_7ff6ce732020();
  if ((iVar1 < 0) || (iVar1 == 0)) {
    (**(code **)*DAT_7ff6ce7b7ac8)(DAT_7ff6ce7b7ac8,0);
    free(DAT_7ff6ce7b7ac8);
    DAT_7ff6ce7b7ac8 = (undefined8 *)0x0;
    return extraout_RAX & 0xffffffffffffff00;
  }
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar1) >> 8),1);
}



// ===== sub_31FE0  FUN_7ff6ce731fe0  size=51 =====

undefined8 * FUN_7ff6ce731fe0(undefined8 *param_1)

{
  *param_1 = NIC::vftable;
  if ((void *)param_1[2] != (void *)0x0) {
    free((void *)param_1[2]);
    param_1[2] = 0;
  }
  return param_1;
}



// ===== sub_32020  FUN_7ff6ce732020  size=583 =====

undefined4 FUN_7ff6ce732020(void)

{
  undefined8 *puVar1;
  longlong lVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined8 *_Memory;
  longlong lVar6;
  void *pvVar7;
  uint uVar8;
  char *pcVar9;
  uint uVar10;
  uint local_res8 [2];
  
  lVar2 = DAT_7ff6ce7b7ac8;
  local_res8[0] = 0x2c0;
  _Memory = malloc(0x2c0);
  iVar4 = GetAdaptersInfo(_Memory,local_res8);
  if (iVar4 == 0x6f) {
    _Memory = realloc(_Memory,(ulonglong)local_res8[0]);
  }
  iVar4 = GetAdaptersInfo(_Memory,local_res8);
  puVar1 = _Memory;
  if (iVar4 != 0) {
    free(_Memory);
    return 0xffffffff;
  }
  while( true ) {
    if (puVar1 == (undefined8 *)0x0) {
      free(_Memory);
      return *(undefined4 *)(lVar2 + 8);
    }
    lVar6 = (longlong)(*(int *)(lVar2 + 8) + 1);
    if (*(void **)(lVar2 + 0x10) == (void *)0x0) {
      pvVar7 = malloc(lVar6 * 0xc);
    }
    else {
      pvVar7 = realloc(*(void **)(lVar2 + 0x10),lVar6 * 0xc);
    }
    *(void **)(lVar2 + 0x10) = pvVar7;
    if (pvVar7 == (void *)0x0) break;
    iVar4 = *(int *)(lVar2 + 8);
    *(undefined8 *)((longlong)pvVar7 + (longlong)iVar4 * 0xc) = 0;
    *(undefined4 *)((longlong)pvVar7 + (longlong)iVar4 * 0xc + 8) = 0;
    if (*(int *)((longlong)puVar1 + 0x194) != 6) break;
    pcVar9 = (char *)(puVar1 + 0x38);
    uVar10 = 0;
    *(undefined1 *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 8) * 0xc) =
         *(undefined1 *)(puVar1 + 0x33);
    uVar8 = 0;
    *(undefined1 *)(*(longlong *)(lVar2 + 0x10) + 1 + (longlong)*(int *)(lVar2 + 8) * 0xc) =
         *(undefined1 *)((longlong)puVar1 + 0x199);
    *(undefined1 *)(*(longlong *)(lVar2 + 0x10) + 2 + (longlong)*(int *)(lVar2 + 8) * 0xc) =
         *(undefined1 *)((longlong)puVar1 + 0x19a);
    *(undefined1 *)(*(longlong *)(lVar2 + 0x10) + 3 + (longlong)*(int *)(lVar2 + 8) * 0xc) =
         *(undefined1 *)((longlong)puVar1 + 0x19b);
    *(undefined1 *)(*(longlong *)(lVar2 + 0x10) + 4 + (longlong)*(int *)(lVar2 + 8) * 0xc) =
         *(undefined1 *)((longlong)puVar1 + 0x19c);
    *(undefined1 *)(*(longlong *)(lVar2 + 0x10) + 5 + (longlong)*(int *)(lVar2 + 8) * 0xc) =
         *(undefined1 *)((longlong)puVar1 + 0x19d);
    cVar3 = *pcVar9;
    if (cVar3 != '\0') {
      iVar4 = 0x18;
      do {
        if (iVar4 < 0) break;
        if (cVar3 == '.') {
          uVar10 = uVar10 | (uVar8 & 0xff) << ((byte)iVar4 & 0x1f);
          uVar8 = 0;
          iVar4 = iVar4 + -8;
        }
        else {
          iVar5 = isdigit((int)cVar3);
          if (iVar5 == 0) {
            uVar8 = 0xffffffff;
            goto LAB_7ff6ce7321f3;
          }
          uVar8 = *pcVar9 + -0x30 + uVar8 * 10;
        }
        cVar3 = pcVar9[1];
        pcVar9 = pcVar9 + 1;
      } while (cVar3 != '\0');
    }
    uVar8 = uVar8 | uVar10;
LAB_7ff6ce7321f3:
    *(uint *)(*(longlong *)(lVar2 + 0x10) + 8 + (longlong)*(int *)(lVar2 + 8) * 0xc) = uVar8;
    *(int *)(lVar2 + 8) = *(int *)(lVar2 + 8) + 1;
    puVar1 = (undefined8 *)*puVar1;
  }
  free(_Memory);
  return 0xffffffff;
}



// ===== sub_32270  FUN_7ff6ce732270  size=48 =====

undefined4 * FUN_7ff6ce732270(undefined4 *param_1)

{
  *param_1 = 1;
  param_1[1] = 1;
  memset(param_1 + 2,0,0x200);
  return param_1;
}



// ===== sub_322A0  FUN_7ff6ce7322a0  size=17 =====

void FUN_7ff6ce7322a0(longlong param_1)

{
  memset((void *)(param_1 + 8),0,0x200);
  return;
}



// ===== sub_322C0  FUN_7ff6ce7322c0  size=108 =====

ulonglong FUN_7ff6ce7322c0(void)

{
  int iVar1;
  __time64_t _Var2;
  ulonglong uVar3;
  
  iVar1 = DAT_7ff6ce7b7b08;
  LOCK();
  DAT_7ff6ce7b7b08 = DAT_7ff6ce7b7b08 + 1;
  UNLOCK();
  if (1 < iVar1 + 1) {
    return CONCAT71((uint7)(uint3)((uint)(iVar1 + 1) >> 8),1);
  }
  _Var2 = _time64((__time64_t *)0x0);
  srand((uint)_Var2);
  FUN_7ff6ce7347e0();
  uVar3 = FUN_7ff6ce738850();
  if ((char)uVar3 != '\0') {
    uVar3 = FUN_7ff6ce738850();
    if ((char)uVar3 != '\0') {
      uVar3 = FUN_7ff6ce738970(*(undefined8 **)(*(longlong *)ThreadLocalStoragePointer + 8));
      return uVar3;
    }
  }
  return uVar3 & 0xffffffffffffff00;
}



// ===== sub_32330  FUN_7ff6ce732330  size=328 =====

undefined8 * FUN_7ff6ce732330(undefined8 *param_1)

{
  int iVar1;
  ulonglong uVar2;
  
  *param_1 = Rsa::vftable;
  *(undefined4 *)(param_1 + 1) = 0;
  *(undefined1 *)((longlong)param_1 + 0xc) = 0;
  param_1[3] = 0;
  param_1[2] = OaepEncoder::vftable;
  *(undefined1 *)(param_1 + 5) = 0;
  param_1[4] = Ripemd128::vftable;
  *(undefined8 *)((longlong)param_1 + 0x34) = 0;
  *(undefined8 *)((longlong)param_1 + 0x3c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x44) = 0;
  *(undefined8 *)((longlong)param_1 + 0x4c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x54) = 0;
  *(undefined8 *)((longlong)param_1 + 0x5c) = 0;
  *(undefined8 *)((longlong)param_1 + 100) = 0;
  *(undefined8 *)((longlong)param_1 + 0x6c) = 0;
  *(undefined4 *)(param_1 + 6) = 0;
  param_1[0xf] = 0;
  memset(param_1 + 0x10,0,0x100);
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined4 *)(param_1 + 0x31) = 1;
  *(undefined4 *)((longlong)param_1 + 0x18c) = 1;
  memset(param_1 + 0x32,0,0x200);
  *(undefined4 *)(param_1 + 0x72) = 1;
  *(undefined4 *)((longlong)param_1 + 0x394) = 1;
  memset(param_1 + 0x73,0,0x200);
  *(undefined4 *)(param_1 + 0x31) = 1;
  *(undefined4 *)((longlong)param_1 + 0x18c) = 1;
  memset(param_1 + 0x32,0,0x200);
  iVar1 = 0x3f;
  uVar2 = 0x8000000000000000;
  do {
    if ((uVar2 & 0x10001) != 0) break;
    iVar1 = iVar1 + -1;
    uVar2 = uVar2 >> 1;
  } while (0 < iVar1);
  param_1[0x32] = 0x10001;
  *(int *)((longlong)param_1 + 0x18c) = iVar1 + 1;
  return param_1;
}



// ===== sub_32480  FUN_7ff6ce732480  size=6 =====

undefined8 FUN_7ff6ce732480(void)

{
  return 0x41;
}



// ===== sub_32490  FUN_7ff6ce732490  size=882 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce732490(longlong *param_1,int *param_2,undefined1 *param_3,int param_4,
                          void *param_5,int *param_6)

{
  undefined1 *puVar1;
  uint uVar2;
  ulonglong uVar3;
  uint *puVar4;
  undefined1 *puVar5;
  int iVar6;
  size_t _Size;
  int iVar7;
  int iVar8;
  longlong lVar9;
  void *pvVar10;
  undefined1 auStack_7e8 [32];
  uint *local_7c8;
  undefined8 local_7c0;
  undefined4 local_7b8;
  uint local_7a8 [2];
  void *local_7a0;
  int *local_798;
  undefined8 local_790;
  int local_788;
  uint local_784 [131];
  int local_578;
  int local_574;
  undefined1 local_570 [520];
  int local_368 [2];
  undefined1 local_360 [520];
  undefined1 local_158 [128];
  undefined1 local_d8 [128];
  ulonglong local_58;
  
  local_790 = 0xfffffffffffffffe;
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_7e8;
  local_7a0 = param_5;
  local_798 = param_6;
  uVar3 = (**(code **)(*param_1 + 0x28))();
  if (*param_6 < (int)uVar3) {
    *(undefined4 *)(param_1 + 1) = 4;
    uVar3 = uVar3 & 0xffffffffffffff00;
  }
  else {
    puVar1 = param_3 + param_4;
    local_788 = 1;
    local_784[0] = 1;
    memset(local_784 + 1,0,0x200);
    local_578 = 1;
    local_574 = 1;
    memset(local_570,0,0x200);
    pvVar10 = param_5;
    if (param_3 < puVar1) {
      do {
        iVar7 = (int)puVar1 - (int)param_3;
        iVar8 = (int)param_1[3];
        if (iVar7 < iVar8) {
          memset(local_158,0,0x80);
          memmove(local_158,param_3,(longlong)iVar7);
          puVar5 = local_158;
          iVar8 = iVar7;
        }
        else {
          puVar5 = param_3;
        }
        local_7a8[0] = 0x80;
        local_7b8 = 0;
        local_7c0 = 0;
        local_7c8 = local_7a8;
        (**(code **)(param_1[2] + 0x10))(param_1 + 2,puVar5,iVar8,local_d8);
        uVar2 = local_7a8[0];
        _Size = (size_t)(int)local_7a8[0];
        if ((-1 < (int)local_7a8[0]) && (local_7a8[0] < 0x201)) {
          memset(local_784 + 1,0,0x200);
          local_788 = 1;
          memmove(local_784 + 1,local_d8,_Size);
          iVar7 = (int)(uVar2 * 8 + 0x18) >> 5;
          iVar6 = 0x20;
          local_784[0] = iVar7 << 5;
          iVar7 = iVar7 + -1;
          lVar9 = (longlong)iVar7;
          if (-1 < iVar7) {
            do {
              if (iVar6 != 0x20) break;
              iVar6 = 0;
              puVar4 = &DAT_7ff6ce75e360;
              do {
                if ((*puVar4 & local_784[lVar9 + 1]) != 0) break;
                iVar6 = iVar6 + 1;
                puVar4 = puVar4 + 1;
              } while ((longlong)puVar4 < 0x7ff6ce75e3e0);
              local_784[0] = local_784[0] - iVar6;
              lVar9 = lVar9 + -1;
            } while (-1 < lVar9);
          }
          if (local_784[0] == 0) {
            local_784[0] = 1;
            local_788 = 1;
          }
        }
        if ((int)(*(int *)((longlong)param_1 + 0x394) + 0x1fU & 0xffffffe0) < 0x801) {
          if ((param_2[1] == 0) || (*param_2 != -1)) {
            FUN_7ff6ce736b10(&local_578,&local_788,(longlong)param_2,(int *)(param_1 + 0x72));
          }
          else {
            local_368[0] = 1;
            local_368[1] = 1;
            memset(local_360,0,0x200);
            FUN_7ff6ce734bf0(local_368,&local_788,(int *)(param_1 + 0x72));
            *param_2 = -*param_2;
            FUN_7ff6ce736b10(&local_578,&local_788,(longlong)param_2,(int *)(param_1 + 0x72));
            if (param_2 != &local_578) {
              *param_2 = -*param_2;
            }
          }
        }
        if ((param_5 == (void *)0x0) ||
           (iVar7 = local_574 + 7 >> 3, *(int *)((longlong)param_1 + 0x1c) < iVar7)) {
          iVar7 = 0;
        }
        else {
          memmove(param_5,local_570,(longlong)iVar7);
        }
        if (iVar7 < *(int *)((longlong)param_1 + 0x1c)) {
          puVar5 = (undefined1 *)((longlong)iVar7 + (longlong)param_5);
          do {
            *puVar5 = 0;
            iVar7 = iVar7 + 1;
            puVar5 = puVar5 + 1;
          } while (iVar7 < *(int *)((longlong)param_1 + 0x1c));
        }
        pvVar10 = (void *)((longlong)param_5 + (longlong)iVar7);
        param_3 = param_3 + iVar8;
        param_5 = pvVar10;
      } while (param_3 < puVar1);
      param_5 = local_7a0;
    }
    *local_798 = (int)pvVar10 - (int)param_5;
    *(undefined4 *)(param_1 + 1) = 0;
    uVar3 = CONCAT71((int7)((ulonglong)local_798 >> 8),1);
  }
  return uVar3;
}



// ===== sub_32810  FUN_7ff6ce732810  size=850 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce732810(longlong param_1,int *param_2,void *param_3,int param_4,longlong param_5,
                          int *param_6)

{
  uint uVar1;
  int iVar2;
  void *pvVar3;
  uint *puVar4;
  undefined1 *puVar5;
  ulonglong uVar6;
  int iVar7;
  longlong lVar8;
  undefined1 auStack_748 [32];
  int *local_728;
  int local_718 [2];
  longlong local_710;
  void *local_708;
  undefined8 local_700;
  int local_6f8;
  uint local_6f4 [131];
  int local_4e8;
  int local_4e4;
  undefined1 local_4e0 [520];
  int local_2d8 [2];
  undefined1 local_2d0 [520];
  undefined1 local_c8 [128];
  ulonglong local_48;
  
  local_700 = 0xfffffffffffffffe;
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_748;
  iVar2 = *(int *)(param_1 + 0x1c);
  uVar6 = (longlong)param_4 / (longlong)iVar2 & 0xffffffff;
  if ((param_4 % iVar2 == 0) && (*(int *)(param_1 + 0x18) * (param_4 / iVar2) <= *param_6)) {
    local_710 = param_5 + *param_6;
    local_6f8 = 1;
    local_6f4[0] = 1;
    local_708 = (void *)((longlong)param_4 + (longlong)param_3);
    memset(local_6f4 + 1,0,0x200);
    local_4e8 = 1;
    local_4e4 = 1;
    pvVar3 = memset(local_4e0,0,0x200);
    *param_6 = 0;
    if (param_3 < (void *)((longlong)param_4 + (longlong)param_3)) {
      do {
        uVar1 = *(uint *)(param_1 + 0x1c);
        if (((param_3 != (void *)0x0) && (-1 < (int)uVar1)) && (uVar1 < 0x201)) {
          memset(local_6f4 + 1,0,0x200);
          local_6f8 = 1;
          memmove(local_6f4 + 1,param_3,(longlong)(int)uVar1);
          iVar2 = (int)(uVar1 * 8 + 0x18) >> 5;
          iVar7 = 0x20;
          local_6f4[0] = iVar2 << 5;
          iVar2 = iVar2 + -1;
          lVar8 = (longlong)iVar2;
          if (-1 < iVar2) {
            do {
              if (iVar7 != 0x20) break;
              iVar7 = 0;
              puVar4 = &DAT_7ff6ce75e360;
              do {
                if ((*puVar4 & local_6f4[lVar8 + 1]) != 0) break;
                iVar7 = iVar7 + 1;
                puVar4 = puVar4 + 1;
              } while ((longlong)puVar4 < 0x7ff6ce75e3e0);
              local_6f4[0] = local_6f4[0] - iVar7;
              lVar8 = lVar8 + -1;
            } while (-1 < lVar8);
          }
          if (local_6f4[0] == 0) {
            local_6f4[0] = 1;
            local_6f8 = 1;
          }
        }
        if ((int)(*(int *)(param_1 + 0x394) + 0x1fU & 0xffffffe0) < 0x801) {
          if ((param_2[1] == 0) || (*param_2 != -1)) {
            FUN_7ff6ce736b10(&local_4e8,&local_6f8,(longlong)param_2,(int *)(param_1 + 0x390));
          }
          else {
            local_2d8[0] = 1;
            local_2d8[1] = 1;
            memset(local_2d0,0,0x200);
            FUN_7ff6ce734bf0(local_2d8,&local_6f8,(int *)(param_1 + 0x390));
            *param_2 = -*param_2;
            FUN_7ff6ce736b10(&local_4e8,&local_6f8,(longlong)param_2,(int *)(param_1 + 0x390));
            if (param_2 != &local_4e8) {
              *param_2 = -*param_2;
            }
          }
        }
        iVar2 = local_4e4 + 7 >> 3;
        if (iVar2 < 0x81) {
          memmove(local_c8,local_4e0,(longlong)iVar2);
        }
        else {
          iVar2 = 0;
        }
        if (iVar2 < *(int *)(param_1 + 0x1c)) {
          iVar7 = *(int *)(param_1 + 0x1c);
          puVar5 = local_c8 + iVar2;
          do {
            *puVar5 = 0;
            iVar2 = iVar2 + 1;
            puVar5 = puVar5 + 1;
          } while (iVar2 < iVar7);
        }
        local_718[0] = (int)local_710 - (int)param_5;
        local_728 = local_718;
        uVar6 = (**(code **)(*(longlong *)(param_1 + 0x10) + 0x18))
                          ((longlong *)(param_1 + 0x10),local_c8,iVar2,param_5);
        if ((char)uVar6 == '\0') {
          *(undefined4 *)(param_1 + 8) = 0x11;
          goto LAB_7ff6ce732b36;
        }
        *param_6 = *param_6 + local_718[0];
        param_5 = param_5 + local_718[0];
        pvVar3 = (void *)(longlong)*(int *)(param_1 + 0x1c);
        param_3 = (void *)((longlong)param_3 + (longlong)pvVar3);
      } while (param_3 < local_708);
    }
    *(undefined4 *)(param_1 + 8) = 0;
    uVar6 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  else {
    *(undefined4 *)(param_1 + 8) = 4;
LAB_7ff6ce732b36:
    uVar6 = uVar6 & 0xffffffffffffff00;
  }
  return uVar6;
}



// ===== sub_32B70  FUN_7ff6ce732b70  size=166 =====

undefined8 * FUN_7ff6ce732b70(undefined8 *param_1)

{
  *param_1 = RsaPublic::vftable;
  memset(param_1 + 0x73,0,0x200);
  memset(param_1 + 0x32,0,0x200);
  memset(param_1 + 0x10,0,0x100);
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined8 *)((longlong)param_1 + 0x34) = 0;
  *(undefined8 *)((longlong)param_1 + 0x3c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x44) = 0;
  *(undefined8 *)((longlong)param_1 + 0x4c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x54) = 0;
  *(undefined8 *)((longlong)param_1 + 0x5c) = 0;
  *(undefined8 *)((longlong)param_1 + 100) = 0;
  *(undefined8 *)((longlong)param_1 + 0x6c) = 0;
  *(undefined4 *)(param_1 + 6) = 0;
  param_1[0xf] = 0;
  param_1[4] = Ripemd128::vftable;
  param_1[3] = 0;
  param_1[2] = CryptoEncoder::vftable;
  return param_1;
}



// ===== sub_32C20  FUN_7ff6ce732c20  size=163 =====

void FUN_7ff6ce732c20(undefined8 *param_1)

{
  *param_1 = RsaPublic::vftable;
  memset(param_1 + 0x73,0,0x200);
  memset(param_1 + 0x32,0,0x200);
  memset(param_1 + 0x10,0,0x100);
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined8 *)((longlong)param_1 + 0x34) = 0;
  *(undefined8 *)((longlong)param_1 + 0x3c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x44) = 0;
  *(undefined8 *)((longlong)param_1 + 0x4c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x54) = 0;
  *(undefined8 *)((longlong)param_1 + 0x5c) = 0;
  *(undefined8 *)((longlong)param_1 + 100) = 0;
  *(undefined8 *)((longlong)param_1 + 0x6c) = 0;
  *(undefined4 *)(param_1 + 6) = 0;
  param_1[0xf] = 0;
  param_1[4] = Ripemd128::vftable;
  param_1[3] = 0;
  param_1[2] = CryptoEncoder::vftable;
  return;
}



// ===== sub_32CD0  FUN_7ff6ce732cd0  size=202 =====

undefined8 FUN_7ff6ce732cd0(longlong param_1,uint *param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  
  uVar2 = param_4;
  if (param_4 == 0) {
    uVar2 = 0x200;
  }
  uVar3 = (ulonglong)(param_4 - 0x40);
  if (param_4 - 0x40 < 0x3c1) {
    uVar1 = param_4 & 0x8000003f;
    if ((int)uVar1 < 0) {
      uVar1 = (uVar1 - 1 | 0xffffffc0) + 1;
    }
    uVar3 = (ulonglong)uVar1;
    if (((uVar1 == 0) && (param_2 != (uint *)0x0)) &&
       (uVar2 = ((int)(uVar2 + 7) >> 3) + 4, uVar3 = (ulonglong)uVar2, (int)uVar2 <= param_3)) {
      uVar4 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10,param_4);
      if ((char)uVar4 == '\0') {
        *(undefined4 *)(param_1 + 8) = 6;
        return uVar4;
      }
      uVar4 = FUN_7ff6ce734af0((undefined8 *)(param_1 + 0x390),param_2 + 1,*param_2);
      if ((char)uVar4 == '\0') {
        *(undefined4 *)(param_1 + 8) = 5;
        return uVar4;
      }
      *(undefined4 *)(param_1 + 8) = 0;
      return CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
    }
  }
  *(undefined4 *)(param_1 + 8) = 3;
  return uVar3 & 0xffffffffffffff00;
}



// ===== sub_32DA0  FUN_7ff6ce732da0  size=94 =====

ulonglong FUN_7ff6ce732da0(longlong *param_1,undefined1 *param_2,int param_3,void *param_4,
                          int *param_5)

{
  ulonglong in_RAX;
  ulonglong uVar1;
  
  if (*(int *)((longlong)param_1 + 0x1c) < 1) {
    *(undefined4 *)(param_1 + 1) = 8;
    return in_RAX & 0xffffffffffffff00;
  }
  if (((param_2 == (undefined1 *)0x0) || (param_4 == (void *)0x0)) ||
     (in_RAX = 0, param_5 == (int *)0x0)) {
    *(undefined4 *)(param_1 + 1) = 3;
    return in_RAX & 0xffffffffffffff00;
  }
  uVar1 = FUN_7ff6ce732490(param_1,(int *)(param_1 + 0x31),param_2,param_3,param_4,param_5);
  return uVar1;
}



// ===== sub_32E00  FUN_7ff6ce732e00  size=94 =====

ulonglong FUN_7ff6ce732e00(longlong param_1,void *param_2,int param_3,longlong param_4,int *param_5)

{
  ulonglong in_RAX;
  ulonglong uVar1;
  
  if (*(int *)(param_1 + 0x1c) < 1) {
    *(undefined4 *)(param_1 + 8) = 8;
    return in_RAX & 0xffffffffffffff00;
  }
  if (((param_2 == (void *)0x0) || (param_4 == 0)) || (in_RAX = 0, param_5 == (int *)0x0)) {
    *(undefined4 *)(param_1 + 8) = 3;
    return in_RAX & 0xffffffffffffff00;
  }
  uVar1 = FUN_7ff6ce732810(param_1,(int *)(param_1 + 0x188),param_2,param_3,param_4,param_5);
  return uVar1;
}



// ===== sub_32E60  FUN_7ff6ce732e60  size=5553 =====

void FUN_7ff6ce732e60(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  
  uVar21 = param_2[3];
  uVar18 = param_2[1];
  uVar17 = param_2[2];
  iVar1 = *param_1;
  iVar2 = param_1[1];
  uVar19 = (uVar21 ^ uVar17 ^ uVar18) + *param_2 + iVar1;
  uVar19 = (uVar19 * 0x800 | uVar19 >> 0x15) + param_2[4];
  uVar17 = uVar17 << 10 | uVar17 >> 0x16;
  uVar20 = (uVar17 ^ uVar18 ^ uVar19) + iVar2 + param_2[4];
  iVar3 = param_1[2];
  uVar20 = (uVar20 * 0x4000 | uVar20 >> 0x12) + uVar21;
  uVar18 = uVar18 << 10 | uVar18 >> 0x16;
  uVar21 = (uVar20 ^ uVar18 ^ uVar19) + iVar3 + uVar21;
  iVar4 = param_1[3];
  uVar22 = (uVar21 * 0x8000 | uVar21 >> 0x11) + uVar17;
  uVar19 = uVar19 * 0x400 | uVar19 >> 0x16;
  iVar5 = param_1[4];
  uVar17 = (uVar20 ^ uVar22 ^ uVar19) + iVar4 + uVar17;
  uVar23 = (uVar17 * 0x1000 | uVar17 >> 0x14) + uVar18;
  uVar17 = uVar20 * 0x400 | uVar20 >> 0x16;
  iVar6 = param_1[5];
  uVar18 = (uVar17 ^ uVar22 ^ uVar23) + iVar5 + uVar18;
  uVar21 = (uVar18 * 0x20 | uVar18 >> 0x1b) + uVar19;
  uVar20 = uVar22 * 0x400 | uVar22 >> 0x16;
  iVar7 = param_1[6];
  uVar19 = (uVar20 ^ uVar23 ^ uVar21) + iVar6 + uVar19;
  uVar18 = (uVar19 * 0x100 | uVar19 >> 0x18) + uVar17;
  uVar22 = uVar23 * 0x400 | uVar23 >> 0x16;
  iVar8 = param_1[7];
  uVar17 = (uVar22 ^ uVar21 ^ uVar18) + iVar7 + uVar17;
  uVar17 = (uVar17 * 0x80 | uVar17 >> 0x19) + uVar20;
  uVar21 = uVar21 * 0x400 | uVar21 >> 0x16;
  iVar9 = param_1[10];
  iVar10 = param_1[0xc];
  iVar11 = param_1[0xe];
  iVar12 = param_1[0xf];
  iVar13 = param_1[8];
  uVar20 = (uVar17 ^ uVar21 ^ uVar18) + iVar8 + uVar20;
  uVar19 = (uVar20 * 0x200 | uVar20 >> 0x17) + uVar22;
  uVar18 = uVar18 * 0x400 | uVar18 >> 0x16;
  iVar14 = param_1[9];
  uVar22 = (uVar17 ^ uVar19 ^ uVar18) + iVar13 + uVar22;
  uVar20 = (uVar22 * 0x800 | uVar22 >> 0x15) + uVar21;
  uVar17 = uVar17 * 0x400 | uVar17 >> 0x16;
  uVar21 = (uVar17 ^ uVar19 ^ uVar20) + iVar14 + uVar21;
  uVar23 = (uVar21 * 0x2000 | uVar21 >> 0x13) + uVar18;
  uVar19 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar18 = (uVar19 ^ uVar20 ^ uVar23) + iVar9 + uVar18;
  iVar15 = param_1[0xb];
  uVar21 = (uVar18 * 0x4000 | uVar18 >> 0x12) + uVar17;
  uVar22 = uVar20 * 0x400 | uVar20 >> 0x16;
  iVar16 = param_1[0xd];
  uVar17 = (uVar22 ^ uVar23 ^ uVar21) + iVar15 + uVar17;
  uVar25 = (uVar17 * 0x8000 | uVar17 >> 0x11) + uVar19;
  uVar20 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar19 = (uVar25 ^ uVar20 ^ uVar21) + iVar10 + uVar19;
  uVar18 = (uVar19 * 0x40 | uVar19 >> 0x1a) + uVar22;
  uVar17 = uVar21 * 0x400 | uVar21 >> 0x16;
  uVar22 = (uVar25 ^ uVar18 ^ uVar17) + iVar16 + uVar22;
  uVar19 = (uVar22 * 0x80 | uVar22 >> 0x19) + uVar20;
  uVar21 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar20 = (uVar21 ^ uVar18 ^ uVar19) + iVar11 + uVar20;
  uVar22 = (uVar20 * 0x200 | uVar20 >> 0x17) + uVar17;
  uVar18 = uVar18 * 0x400 | uVar18 >> 0x16;
  uVar17 = (uVar18 ^ uVar19 ^ uVar22) + iVar12 + uVar17;
  uVar20 = (uVar17 * 0x100 | uVar17 >> 0x18) + uVar21;
  uVar17 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar21 = (~uVar20 & uVar17 | uVar22 & uVar20) + iVar8 + 0x5a827999 + uVar21;
  uVar19 = (uVar21 * 0x80 | uVar21 >> 0x19) + uVar18;
  uVar21 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = (~uVar19 & uVar21 | uVar19 & uVar20) + iVar5 + 0x5a827999 + uVar18;
  uVar22 = (uVar18 * 0x40 | uVar18 >> 0x1a) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = (~uVar22 & uVar18 | uVar19 & uVar22) + iVar16 + 0x5a827999 + uVar17;
  uVar20 = (uVar17 * 0x100 | uVar17 >> 0x18) + uVar21;
  uVar17 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar21 = (~uVar20 & uVar17 | uVar22 & uVar20) + iVar2 + 0x5a827999 + uVar21;
  uVar23 = (uVar21 * 0x2000 | uVar21 >> 0x13) + uVar18;
  uVar21 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = (~uVar23 & uVar21 | uVar20 & uVar23) + iVar9 + 0x5a827999 + uVar18;
  uVar22 = (uVar18 * 0x800 | uVar18 >> 0x15) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = (~uVar22 & uVar18 | uVar23 & uVar22) + iVar7 + 0x5a827999 + uVar17;
  uVar19 = (uVar17 * 0x200 | uVar17 >> 0x17) + uVar21;
  uVar17 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar21 = (~uVar19 & uVar17 | uVar19 & uVar22) + iVar12 + 0x5a827999 + uVar21;
  uVar20 = (uVar21 * 0x80 | uVar21 >> 0x19) + uVar18;
  uVar21 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = (~uVar20 & uVar21 | uVar19 & uVar20) + iVar4 + 0x5a827999 + uVar18;
  uVar23 = (uVar18 * 0x8000 | uVar18 >> 0x11) + uVar17;
  uVar18 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar17 = (~uVar23 & uVar18 | uVar20 & uVar23) + iVar10 + 0x5a827999 + uVar17;
  uVar19 = (uVar17 * 0x80 | uVar17 >> 0x19) + uVar21;
  uVar17 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar21 = (~uVar19 & uVar17 | uVar23 & uVar19) + iVar1 + 0x5a827999 + uVar21;
  uVar22 = (uVar21 * 0x1000 | uVar21 >> 0x14) + uVar18;
  uVar21 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar18 = (~uVar22 & uVar21 | uVar19 & uVar22) + iVar14 + 0x5a827999 + uVar18;
  uVar20 = (uVar18 * 0x8000 | uVar18 >> 0x11) + uVar17;
  uVar18 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar17 = (~uVar20 & uVar18 | uVar20 & uVar22) + iVar6 + 0x5a827999 + uVar17;
  uVar19 = (uVar17 * 0x200 | uVar17 >> 0x17) + uVar21;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar21 = (~uVar19 & uVar17 | uVar20 & uVar19) + iVar3 + 0x5a827999 + uVar21;
  uVar22 = (uVar21 * 0x800 | uVar21 >> 0x15) + uVar18;
  uVar21 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = (~uVar22 & uVar21 | uVar19 & uVar22) + iVar11 + 0x5a827999 + uVar18;
  uVar20 = (uVar18 * 0x80 | uVar18 >> 0x19) + uVar17;
  uVar18 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar17 = (~uVar20 & uVar18 | uVar22 & uVar20) + iVar15 + 0x5a827999 + uVar17;
  uVar23 = (uVar17 * 0x2000 | uVar17 >> 0x13) + uVar21;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar21 = (~uVar23 & uVar17 | uVar20 & uVar23) + iVar13 + 0x5a827999 + uVar21;
  uVar22 = (uVar21 * 0x1000 | uVar21 >> 0x14) + uVar18;
  uVar21 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = ((~uVar23 | uVar22) ^ uVar21) + iVar4 + 0x6ed9eba1 + uVar18;
  uVar19 = (uVar18 * 0x800 | uVar18 >> 0x15) + uVar17;
  uVar18 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar17 = ((~uVar22 | uVar19) ^ uVar18) + iVar9 + 0x6ed9eba1 + uVar17;
  uVar20 = (uVar17 * 0x2000 | uVar17 >> 0x13) + uVar21;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar21 = ((~uVar19 | uVar20) ^ uVar17) + iVar11 + 0x6ed9eba1 + uVar21;
  uVar22 = (uVar21 * 0x40 | uVar21 >> 0x1a) + uVar18;
  uVar21 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar18 = ((~uVar20 | uVar22) ^ uVar21) + iVar5 + 0x6ed9eba1 + uVar18;
  uVar19 = (uVar18 * 0x80 | uVar18 >> 0x19) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar22 | uVar19) ^ uVar18) + iVar14 + 0x6ed9eba1 + uVar17;
  uVar20 = (uVar17 * 0x4000 | uVar17 >> 0x12) + uVar21;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar21 = ((~uVar19 | uVar20) ^ uVar17) + iVar12 + 0x6ed9eba1 + uVar21;
  uVar22 = (uVar21 * 0x200 | uVar21 >> 0x17) + uVar18;
  uVar21 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar18 = ((~uVar20 | uVar22) ^ uVar21) + iVar13 + 0x6ed9eba1 + uVar18;
  uVar19 = (uVar18 * 0x2000 | uVar18 >> 0x13) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar22 | uVar19) ^ uVar18) + iVar2 + 0x6ed9eba1 + uVar17;
  uVar20 = (uVar17 * 0x8000 | uVar17 >> 0x11) + uVar21;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar21 = ((~uVar19 | uVar20) ^ uVar17) + iVar3 + 0x6ed9eba1 + uVar21;
  uVar22 = (uVar21 * 0x4000 | uVar21 >> 0x12) + uVar18;
  uVar21 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar18 = ((~uVar20 | uVar22) ^ uVar21) + iVar8 + 0x6ed9eba1 + uVar18;
  uVar19 = (uVar18 * 0x100 | uVar18 >> 0x18) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar22 | uVar19) ^ uVar18) + iVar1 + 0x6ed9eba1 + uVar17;
  uVar23 = (uVar17 * 0x2000 | uVar17 >> 0x13) + uVar21;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar21 = ((~uVar19 | uVar23) ^ uVar17) + iVar7 + 0x6ed9eba1 + uVar21;
  uVar20 = (uVar21 * 0x40 | uVar21 >> 0x1a) + uVar18;
  uVar21 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar18 = ((~uVar23 | uVar20) ^ uVar21) + iVar16 + 0x6ed9eba1 + uVar18;
  uVar19 = (uVar18 * 0x20 | uVar18 >> 0x1b) + uVar17;
  uVar18 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar17 = ((~uVar20 | uVar19) ^ uVar18) + iVar15 + 0x6ed9eba1 + uVar17;
  uVar22 = (uVar17 * 0x1000 | uVar17 >> 0x14) + uVar21;
  uVar17 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar21 = ((~uVar19 | uVar22) ^ uVar17) + iVar6 + 0x6ed9eba1 + uVar21;
  uVar23 = (uVar21 * 0x80 | uVar21 >> 0x19) + uVar18;
  uVar21 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar18 = ((~uVar22 | uVar23) ^ uVar21) + iVar10 + 0x6ed9eba1 + uVar18;
  uVar25 = (uVar18 * 0x20 | uVar18 >> 0x1b) + uVar17;
  uVar18 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar17 = (~uVar18 & uVar23 | uVar25 & uVar18) + iVar2 + -0x70e44324 + uVar17;
  uVar20 = (uVar17 * 0x800 | uVar17 >> 0x15) + uVar21;
  uVar17 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar21 = (~uVar17 & uVar25 | uVar17 & uVar20) + iVar14 + -0x70e44324 + uVar21;
  uVar19 = (uVar21 * 0x1000 | uVar21 >> 0x14) + uVar18;
  uVar21 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar18 = (~uVar21 & uVar20 | uVar21 & uVar19) + iVar15 + -0x70e44324 + uVar18;
  uVar22 = (uVar18 * 0x4000 | uVar18 >> 0x12) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = (~uVar18 & uVar19 | uVar18 & uVar22) + iVar9 + -0x70e44324 + uVar17;
  uVar23 = (uVar17 * 0x8000 | uVar17 >> 0x11) + uVar21;
  uVar17 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar21 = (~uVar17 & uVar22 | uVar23 & uVar17) + iVar1 + -0x70e44324 + uVar21;
  uVar25 = (uVar21 * 0x4000 | uVar21 >> 0x12) + uVar18;
  uVar21 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = (~uVar21 & uVar23 | uVar25 & uVar21) + iVar13 + -0x70e44324 + uVar18;
  uVar20 = (uVar18 * 0x8000 | uVar18 >> 0x11) + uVar17;
  uVar18 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar17 = (~uVar18 & uVar25 | uVar18 & uVar20) + iVar10 + -0x70e44324 + uVar17;
  uVar19 = (uVar17 * 0x200 | uVar17 >> 0x17) + uVar21;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar21 = (~uVar17 & uVar20 | uVar17 & uVar19) + iVar5 + -0x70e44324 + uVar21;
  uVar22 = (uVar21 * 0x100 | uVar21 >> 0x18) + uVar18;
  uVar21 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = (~uVar21 & uVar19 | uVar21 & uVar22) + iVar16 + -0x70e44324 + uVar18;
  uVar23 = (uVar18 * 0x200 | uVar18 >> 0x17) + uVar17;
  uVar18 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar17 = (~uVar18 & uVar22 | uVar23 & uVar18) + iVar4 + -0x70e44324 + uVar17;
  uVar19 = (uVar17 * 0x4000 | uVar17 >> 0x12) + uVar21;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar21 = (~uVar17 & uVar23 | uVar19 & uVar17) + iVar8 + -0x70e44324 + uVar21;
  uVar20 = (uVar21 * 0x20 | uVar21 >> 0x1b) + uVar18;
  uVar21 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar18 = (~uVar21 & uVar19 | uVar21 & uVar20) + iVar12 + -0x70e44324 + uVar18;
  uVar23 = (uVar18 * 0x40 | uVar18 >> 0x1a) + uVar17;
  uVar18 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar17 = (~uVar18 & uVar20 | uVar18 & uVar23) + iVar11 + -0x70e44324 + uVar17;
  uVar19 = (uVar17 * 0x100 | uVar17 >> 0x18) + uVar21;
  uVar17 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar21 = (~uVar17 & uVar23 | uVar17 & uVar19) + iVar6 + -0x70e44324 + uVar21;
  uVar22 = (uVar21 * 0x40 | uVar21 >> 0x1a) + uVar18;
  uVar21 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar18 = (~uVar21 & uVar19 | uVar22 & uVar21) + iVar7 + -0x70e44324 + uVar18;
  uVar23 = (uVar18 * 0x20 | uVar18 >> 0x1b) + uVar17;
  uVar18 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar17 = (~uVar18 & uVar22 | uVar23 & uVar18) + iVar3 + -0x70e44324 + uVar17;
  uVar20 = (uVar17 * 0x1000 | uVar17 >> 0x14) + uVar21;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar21 = ((~uVar17 | uVar23) ^ uVar20) + iVar5 + -0x56ac02b2 + uVar21;
  uVar19 = (uVar21 * 0x200 | uVar21 >> 0x17) + uVar18;
  uVar21 = uVar23 * 0x400 | uVar23 >> 0x16;
  uVar18 = ((~uVar21 | uVar20) ^ uVar19) + iVar1 + -0x56ac02b2 + uVar18;
  uVar22 = (uVar18 * 0x8000 | uVar18 >> 0x11) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar18 | uVar19) ^ uVar22) + iVar6 + -0x56ac02b2 + uVar17;
  uVar20 = (uVar17 * 0x20 | uVar17 >> 0x1b) + uVar21;
  uVar17 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar21 = ((~uVar17 | uVar22) ^ uVar20) + iVar14 + -0x56ac02b2 + uVar21;
  uVar19 = (uVar21 * 0x800 | uVar21 >> 0x15) + uVar18;
  uVar21 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = ((~uVar21 | uVar20) ^ uVar19) + iVar8 + -0x56ac02b2 + uVar18;
  uVar22 = (uVar18 * 0x40 | uVar18 >> 0x1a) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar18 | uVar19) ^ uVar22) + iVar10 + -0x56ac02b2 + uVar17;
  uVar20 = (uVar17 * 0x100 | uVar17 >> 0x18) + uVar21;
  uVar17 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar21 = ((~uVar17 | uVar22) ^ uVar20) + iVar3 + -0x56ac02b2 + uVar21;
  uVar19 = (uVar21 * 0x2000 | uVar21 >> 0x13) + uVar18;
  uVar21 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = ((~uVar21 | uVar20) ^ uVar19) + iVar9 + -0x56ac02b2 + uVar18;
  uVar22 = (uVar18 * 0x1000 | uVar18 >> 0x14) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar18 | uVar19) ^ uVar22) + iVar11 + -0x56ac02b2 + uVar17;
  uVar20 = (uVar17 * 0x20 | uVar17 >> 0x1b) + uVar21;
  uVar17 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar21 = ((~uVar17 | uVar22) ^ uVar20) + iVar2 + -0x56ac02b2 + uVar21;
  uVar19 = (uVar21 * 0x1000 | uVar21 >> 0x14) + uVar18;
  uVar21 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = ((~uVar21 | uVar20) ^ uVar19) + iVar4 + -0x56ac02b2 + uVar18;
  uVar22 = (uVar18 * 0x2000 | uVar18 >> 0x13) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar18 | uVar19) ^ uVar22) + iVar13 + -0x56ac02b2 + uVar17;
  uVar20 = (uVar17 * 0x4000 | uVar17 >> 0x12) + uVar21;
  uVar17 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar21 = ((~uVar17 | uVar22) ^ uVar20) + iVar15 + -0x56ac02b2 + uVar21;
  uVar19 = (uVar21 * 0x800 | uVar21 >> 0x15) + uVar18;
  uVar21 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = ((~uVar21 | uVar20) ^ uVar19) + iVar7 + -0x56ac02b2 + uVar18;
  uVar27 = (uVar18 * 0x100 | uVar18 >> 0x18) + uVar17;
  uVar29 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar29 | uVar19) ^ uVar27) + iVar12 + -0x56ac02b2 + uVar17;
  uVar23 = (uVar17 * 0x20 | uVar17 >> 0x1b) + uVar21;
  uVar28 = uVar19 * 0x400 | uVar19 >> 0x16;
  uVar21 = ((~uVar28 | uVar27) ^ uVar23) + iVar16 + -0x56ac02b2 + uVar21;
  uVar17 = param_2[3];
  uVar19 = param_2[2];
  uVar20 = param_2[1];
  uVar18 = ((~uVar17 | uVar19) ^ uVar20) + iVar6 + 0x50a28be6 + *param_2;
  uVar22 = (uVar18 * 0x100 | uVar18 >> 0x18) + param_2[4];
  uVar19 = uVar19 << 10 | uVar19 >> 0x16;
  uVar18 = ((~uVar19 | uVar20) ^ uVar22) + iVar11 + 0x50a28be6 + param_2[4];
  uVar25 = (uVar18 * 0x200 | uVar18 >> 0x17) + uVar17;
  uVar18 = uVar20 << 10 | uVar20 >> 0x16;
  uVar17 = ((~uVar18 | uVar22) ^ uVar25) + iVar8 + 0x50a28be6 + uVar17;
  uVar24 = (uVar17 * 0x200 | uVar17 >> 0x17) + uVar19;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar19 = ((~uVar17 | uVar25) ^ uVar24) + iVar1 + 0x50a28be6 + uVar19;
  uVar26 = (uVar19 * 0x800 | uVar19 >> 0x15) + uVar18;
  uVar19 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar18 = ((~uVar19 | uVar24) ^ uVar26) + iVar14 + 0x50a28be6 + uVar18;
  uVar20 = (uVar18 * 0x2000 | uVar18 >> 0x13) + uVar17;
  uVar18 = uVar24 * 0x400 | uVar24 >> 0x16;
  uVar17 = ((~uVar18 | uVar26) ^ uVar20) + iVar3 + 0x50a28be6 + uVar17;
  uVar22 = (uVar17 * 0x8000 | uVar17 >> 0x11) + uVar19;
  uVar17 = uVar26 * 0x400 | uVar26 >> 0x16;
  uVar19 = ((~uVar17 | uVar20) ^ uVar22) + iVar15 + 0x50a28be6 + uVar19;
  uVar25 = (uVar19 * 0x8000 | uVar19 >> 0x11) + uVar18;
  uVar19 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = ((~uVar19 | uVar22) ^ uVar25) + iVar5 + 0x50a28be6 + uVar18;
  uVar20 = (uVar18 * 0x20 | uVar18 >> 0x1b) + uVar17;
  uVar18 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar17 = ((~uVar18 | uVar25) ^ uVar20) + iVar16 + 0x50a28be6 + uVar17;
  uVar22 = (uVar17 * 0x80 | uVar17 >> 0x19) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = ((~uVar17 | uVar20) ^ uVar22) + iVar7 + 0x50a28be6 + uVar19;
  uVar25 = (uVar19 * 0x80 | uVar19 >> 0x19) + uVar18;
  uVar19 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = ((~uVar19 | uVar22) ^ uVar25) + iVar12 + 0x50a28be6 + uVar18;
  uVar20 = (uVar18 * 0x100 | uVar18 >> 0x18) + uVar17;
  uVar18 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar17 = ((~uVar18 | uVar25) ^ uVar20) + iVar13 + 0x50a28be6 + uVar17;
  uVar22 = (uVar17 * 0x800 | uVar17 >> 0x15) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = ((~uVar17 | uVar20) ^ uVar22) + iVar2 + 0x50a28be6 + uVar19;
  uVar25 = (uVar19 * 0x4000 | uVar19 >> 0x12) + uVar18;
  uVar19 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = ((~uVar19 | uVar22) ^ uVar25) + iVar9 + 0x50a28be6 + uVar18;
  uVar20 = (uVar18 * 0x4000 | uVar18 >> 0x12) + uVar17;
  uVar18 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar17 = ((~uVar18 | uVar25) ^ uVar20) + iVar4 + 0x50a28be6 + uVar17;
  uVar22 = (uVar17 * 0x1000 | uVar17 >> 0x14) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = ((~uVar17 | uVar20) ^ uVar22) + iVar10 + 0x50a28be6 + uVar19;
  uVar25 = (uVar19 * 0x40 | uVar19 >> 0x1a) + uVar18;
  uVar19 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = (~uVar19 & uVar22 | uVar19 & uVar25) + iVar7 + 0x5c4dd124 + uVar18;
  uVar20 = (uVar18 * 0x200 | uVar18 >> 0x17) + uVar17;
  uVar18 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar17 = (~uVar18 & uVar25 | uVar20 & uVar18) + iVar15 + 0x5c4dd124 + uVar17;
  uVar22 = (uVar17 * 0x2000 | uVar17 >> 0x13) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = (~uVar17 & uVar20 | uVar22 & uVar17) + iVar4 + 0x5c4dd124 + uVar19;
  uVar25 = (uVar19 * 0x8000 | uVar19 >> 0x11) + uVar18;
  uVar19 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = (~uVar19 & uVar22 | uVar19 & uVar25) + iVar8 + 0x5c4dd124 + uVar18;
  uVar24 = (uVar18 * 0x80 | uVar18 >> 0x19) + uVar17;
  uVar18 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar17 = (~uVar18 & uVar25 | uVar18 & uVar24) + iVar1 + 0x5c4dd124 + uVar17;
  uVar26 = (uVar17 * 0x1000 | uVar17 >> 0x14) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = (~uVar17 & uVar24 | uVar17 & uVar26) + iVar16 + 0x5c4dd124 + uVar19;
  uVar20 = (uVar19 * 0x100 | uVar19 >> 0x18) + uVar18;
  uVar19 = uVar24 * 0x400 | uVar24 >> 0x16;
  uVar18 = (~uVar19 & uVar26 | uVar20 & uVar19) + iVar6 + 0x5c4dd124 + uVar18;
  uVar22 = (uVar18 * 0x200 | uVar18 >> 0x17) + uVar17;
  uVar18 = uVar26 * 0x400 | uVar26 >> 0x16;
  uVar17 = (~uVar18 & uVar20 | uVar22 & uVar18) + iVar9 + 0x5c4dd124 + uVar17;
  uVar25 = (uVar17 * 0x800 | uVar17 >> 0x15) + uVar19;
  uVar17 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar19 = (~uVar17 & uVar22 | uVar17 & uVar25) + iVar11 + 0x5c4dd124 + uVar19;
  uVar24 = (uVar19 * 0x80 | uVar19 >> 0x19) + uVar18;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = (~uVar19 & uVar25 | uVar19 & uVar24) + iVar12 + 0x5c4dd124 + uVar18;
  uVar22 = (uVar18 * 0x80 | uVar18 >> 0x19) + uVar17;
  uVar18 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar17 = (~uVar18 & uVar24 | uVar18 & uVar22) + iVar13 + 0x5c4dd124 + uVar17;
  uVar20 = (uVar17 * 0x1000 | uVar17 >> 0x14) + uVar19;
  uVar17 = uVar24 * 0x400 | uVar24 >> 0x16;
  uVar19 = (~uVar17 & uVar22 | uVar20 & uVar17) + iVar10 + 0x5c4dd124 + uVar19;
  uVar25 = (uVar19 * 0x80 | uVar19 >> 0x19) + uVar18;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = (~uVar19 & uVar20 | uVar25 & uVar19) + iVar5 + 0x5c4dd124 + uVar18;
  uVar22 = (uVar18 * 0x40 | uVar18 >> 0x1a) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = (~uVar18 & uVar25 | uVar18 & uVar22) + iVar14 + 0x5c4dd124 + uVar17;
  uVar20 = (uVar17 * 0x8000 | uVar17 >> 0x11) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = (~uVar17 & uVar22 | uVar17 & uVar20) + iVar2 + 0x5c4dd124 + uVar19;
  uVar25 = (uVar19 * 0x2000 | uVar19 >> 0x13) + uVar18;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = (~uVar19 & uVar20 | uVar19 & uVar25) + iVar3 + 0x5c4dd124 + uVar18;
  uVar22 = (uVar18 * 0x800 | uVar18 >> 0x15) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar25 | uVar22) ^ uVar18) + iVar12 + 0x6d703ef3 + uVar17;
  uVar20 = (uVar17 * 0x200 | uVar17 >> 0x17) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = ((~uVar22 | uVar20) ^ uVar17) + iVar6 + 0x6d703ef3 + uVar19;
  uVar25 = (uVar19 * 0x80 | uVar19 >> 0x19) + uVar18;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = ((~uVar20 | uVar25) ^ uVar19) + iVar2 + 0x6d703ef3 + uVar18;
  uVar22 = (uVar18 * 0x8000 | uVar18 >> 0x11) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar25 | uVar22) ^ uVar18) + iVar4 + 0x6d703ef3 + uVar17;
  uVar20 = (uVar17 * 0x800 | uVar17 >> 0x15) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = ((~uVar22 | uVar20) ^ uVar17) + iVar8 + 0x6d703ef3 + uVar19;
  uVar25 = (uVar19 * 0x100 | uVar19 >> 0x18) + uVar18;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = ((~uVar20 | uVar25) ^ uVar19) + iVar11 + 0x6d703ef3 + uVar18;
  uVar22 = (uVar18 * 0x40 | uVar18 >> 0x1a) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar25 | uVar22) ^ uVar18) + iVar7 + 0x6d703ef3 + uVar17;
  uVar20 = (uVar17 * 0x40 | uVar17 >> 0x1a) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = ((~uVar22 | uVar20) ^ uVar17) + iVar14 + 0x6d703ef3 + uVar19;
  uVar25 = (uVar19 * 0x4000 | uVar19 >> 0x12) + uVar18;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = ((~uVar20 | uVar25) ^ uVar19) + iVar15 + 0x6d703ef3 + uVar18;
  uVar22 = (uVar18 * 0x1000 | uVar18 >> 0x14) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = ((~uVar25 | uVar22) ^ uVar18) + iVar13 + 0x6d703ef3 + uVar17;
  uVar24 = (uVar17 * 0x2000 | uVar17 >> 0x13) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = ((~uVar22 | uVar24) ^ uVar17) + iVar10 + 0x6d703ef3 + uVar19;
  uVar25 = (uVar19 * 0x20 | uVar19 >> 0x1b) + uVar18;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = ((~uVar24 | uVar25) ^ uVar19) + iVar3 + 0x6d703ef3 + uVar18;
  uVar20 = (uVar18 * 0x4000 | uVar18 >> 0x12) + uVar17;
  uVar18 = uVar24 * 0x400 | uVar24 >> 0x16;
  uVar17 = ((~uVar25 | uVar20) ^ uVar18) + iVar9 + 0x6d703ef3 + uVar17;
  uVar22 = (uVar17 * 0x2000 | uVar17 >> 0x13) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = ((~uVar20 | uVar22) ^ uVar17) + iVar1 + 0x6d703ef3 + uVar19;
  uVar25 = (uVar19 * 0x2000 | uVar19 >> 0x13) + uVar18;
  uVar19 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = ((~uVar22 | uVar25) ^ uVar19) + iVar5 + 0x6d703ef3 + uVar18;
  uVar24 = (uVar18 * 0x80 | uVar18 >> 0x19) + uVar17;
  uVar18 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar17 = ((~uVar25 | uVar24) ^ uVar18) + iVar16 + 0x6d703ef3 + uVar17;
  uVar26 = (uVar17 * 0x20 | uVar17 >> 0x1b) + uVar19;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar19 = (~uVar26 & uVar17 | uVar24 & uVar26) + iVar13 + 0x7a6d76e9 + uVar19;
  uVar20 = (uVar19 * 0x8000 | uVar19 >> 0x11) + uVar18;
  uVar19 = uVar24 * 0x400 | uVar24 >> 0x16;
  uVar18 = (~uVar20 & uVar19 | uVar26 & uVar20) + iVar7 + 0x7a6d76e9 + uVar18;
  uVar22 = (uVar18 * 0x20 | uVar18 >> 0x1b) + uVar17;
  uVar18 = uVar26 * 0x400 | uVar26 >> 0x16;
  uVar17 = (~uVar22 & uVar18 | uVar20 & uVar22) + iVar5 + 0x7a6d76e9 + uVar17;
  uVar25 = (uVar17 * 0x100 | uVar17 >> 0x18) + uVar19;
  uVar17 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar19 = (~uVar25 & uVar17 | uVar22 & uVar25) + iVar2 + 0x7a6d76e9 + uVar19;
  uVar24 = (uVar19 * 0x800 | uVar19 >> 0x15) + uVar18;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = (~uVar24 & uVar19 | uVar24 & uVar25) + iVar4 + 0x7a6d76e9 + uVar18;
  uVar26 = (uVar18 * 0x4000 | uVar18 >> 0x12) + uVar17;
  uVar18 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar17 = (~uVar26 & uVar18 | uVar24 & uVar26) + iVar15 + 0x7a6d76e9 + uVar17;
  uVar20 = (uVar17 * 0x4000 | uVar17 >> 0x12) + uVar19;
  uVar17 = uVar24 * 0x400 | uVar24 >> 0x16;
  uVar19 = (~uVar20 & uVar17 | uVar26 & uVar20) + iVar12 + 0x7a6d76e9 + uVar19;
  uVar22 = (uVar19 * 0x40 | uVar19 >> 0x1a) + uVar18;
  uVar19 = uVar26 * 0x400 | uVar26 >> 0x16;
  uVar18 = (~uVar22 & uVar19 | uVar20 & uVar22) + iVar1 + 0x7a6d76e9 + uVar18;
  uVar25 = (uVar18 * 0x4000 | uVar18 >> 0x12) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = (~uVar25 & uVar18 | uVar22 & uVar25) + iVar6 + 0x7a6d76e9 + uVar17;
  uVar20 = (uVar17 * 0x40 | uVar17 >> 0x1a) + uVar19;
  uVar17 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar19 = (~uVar20 & uVar17 | uVar20 & uVar25) + iVar10 + 0x7a6d76e9 + uVar19;
  uVar24 = (uVar19 * 0x200 | uVar19 >> 0x17) + uVar18;
  uVar19 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar18 = (~uVar24 & uVar19 | uVar20 & uVar24) + iVar3 + 0x7a6d76e9 + uVar18;
  uVar22 = (uVar18 * 0x1000 | uVar18 >> 0x14) + uVar17;
  uVar18 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = (~uVar22 & uVar18 | uVar24 & uVar22) + iVar16 + 0x7a6d76e9 + uVar17;
  uVar20 = (uVar17 * 0x200 | uVar17 >> 0x17) + uVar19;
  uVar17 = uVar24 * 0x400 | uVar24 >> 0x16;
  uVar19 = (~uVar20 & uVar17 | uVar22 & uVar20) + iVar14 + 0x7a6d76e9 + uVar19;
  uVar24 = (uVar19 * 0x1000 | uVar19 >> 0x14) + uVar18;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar18 = (~uVar24 & uVar19 | uVar20 & uVar24) + iVar8 + 0x7a6d76e9 + uVar18;
  uVar25 = (uVar18 * 0x20 | uVar18 >> 0x1b) + uVar17;
  uVar20 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar17 = (~uVar25 & uVar20 | uVar25 & uVar24) + iVar9 + 0x7a6d76e9 + uVar17;
  uVar22 = (uVar17 * 0x8000 | uVar17 >> 0x11) + uVar19;
  uVar24 = uVar24 * 0x400 | uVar24 >> 0x16;
  uVar19 = (~uVar22 & uVar24 | uVar25 & uVar22) + iVar11 + 0x7a6d76e9 + uVar19;
  uVar18 = (uVar19 * 0x100 | uVar19 >> 0x18) + uVar20;
  uVar25 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar20 = (uVar25 ^ uVar22 ^ uVar18) + iVar10 + uVar20;
  uVar17 = (uVar20 * 0x100 | uVar20 >> 0x18) + uVar24;
  uVar19 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar24 = (uVar19 ^ uVar18 ^ uVar17) + iVar12 + uVar24;
  uVar20 = (uVar24 * 0x20 | uVar24 >> 0x1b) + uVar25;
  uVar18 = uVar18 * 0x400 | uVar18 >> 0x16;
  uVar25 = (uVar18 ^ uVar17 ^ uVar20) + iVar9 + uVar25;
  uVar25 = (uVar25 * 0x1000 | uVar25 >> 0x14) + uVar19;
  uVar17 = uVar17 * 0x400 | uVar17 >> 0x16;
  uVar19 = (uVar25 ^ uVar17 ^ uVar20) + iVar5 + uVar19;
  uVar22 = (uVar19 * 0x200 | uVar19 >> 0x17) + uVar18;
  uVar19 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar18 = (uVar25 ^ uVar22 ^ uVar19) + iVar2 + uVar18;
  uVar20 = (uVar18 * 0x1000 | uVar18 >> 0x14) + uVar17;
  uVar25 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar17 = (uVar25 ^ uVar22 ^ uVar20) + iVar6 + uVar17;
  uVar18 = (uVar17 * 0x20 | uVar17 >> 0x1b) + uVar19;
  uVar22 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar19 = (uVar22 ^ uVar20 ^ uVar18) + iVar13 + uVar19;
  uVar17 = (uVar19 * 0x4000 | uVar19 >> 0x12) + uVar25;
  uVar20 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar25 = (uVar20 ^ uVar18 ^ uVar17) + iVar8 + uVar25;
  uVar25 = (uVar25 * 0x40 | uVar25 >> 0x1a) + uVar22;
  uVar18 = uVar18 * 0x400 | uVar18 >> 0x16;
  uVar22 = (uVar25 ^ uVar18 ^ uVar17) + iVar7 + uVar22;
  uVar22 = (uVar22 * 0x100 | uVar22 >> 0x18) + uVar20;
  uVar19 = uVar17 * 0x400 | uVar17 >> 0x16;
  uVar20 = (uVar25 ^ uVar22 ^ uVar19) + iVar3 + uVar20;
  uVar24 = (uVar20 * 0x2000 | uVar20 >> 0x13) + uVar18;
  uVar17 = uVar25 * 0x400 | uVar25 >> 0x16;
  uVar18 = (uVar17 ^ uVar22 ^ uVar24) + iVar16 + uVar18;
  uVar20 = (uVar18 * 0x40 | uVar18 >> 0x1a) + uVar19;
  uVar25 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar19 = (uVar25 ^ uVar24 ^ uVar20) + iVar11 + uVar19;
  uVar22 = (uVar19 * 0x20 | uVar19 >> 0x1b) + uVar17;
  uVar19 = uVar24 * 0x400 | uVar24 >> 0x16;
  uVar17 = (uVar19 ^ uVar20 ^ uVar22) + iVar1 + uVar17;
  uVar18 = (uVar17 * 0x8000 | uVar17 >> 0x11) + uVar25;
  uVar17 = uVar20 * 0x400 | uVar20 >> 0x16;
  uVar25 = (uVar18 ^ uVar17 ^ uVar22) + iVar4 + uVar25;
  uVar25 = (uVar25 * 0x2000 | uVar25 >> 0x13) + uVar19;
  uVar20 = uVar22 * 0x400 | uVar22 >> 0x16;
  uVar19 = (uVar18 ^ uVar25 ^ uVar20) + iVar14 + uVar19;
  uVar19 = (uVar19 * 0x800 | uVar19 >> 0x15) + uVar17;
  uVar18 = uVar18 * 0x400 | uVar18 >> 0x16;
  uVar17 = (uVar18 ^ uVar25 ^ uVar19) + iVar15 + uVar17;
  iVar1 = param_2[1];
  param_2[1] = (uVar27 * 0x400 | uVar27 >> 0x16) + param_2[2] + uVar18;
  param_2[2] = param_2[3] + uVar20 + uVar28;
  param_2[3] = param_2[4] + (uVar17 * 0x800 | uVar17 >> 0x15) + uVar20 + uVar29;
  iVar2 = *param_2;
  *param_2 = (uVar25 * 0x400 | uVar25 >> 0x16) + iVar1 + uVar23;
  param_2[4] = iVar2 + uVar19 + (uVar21 * 0x40 | uVar21 >> 0x1a) + uVar29;
  return;
}



// ===== sub_34420  FUN_7ff6ce734420  size=11 =====

void FUN_7ff6ce734420(undefined8 *param_1)

{
  *param_1 = Ripemd160::vftable;
  return;
}



// ===== sub_34430  FUN_7ff6ce734430  size=694 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce734430(undefined8 param_1,uint *param_2,uint param_3,longlong param_4,
                          int *param_5)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  longlong lVar5;
  uint *puVar6;
  ulonglong uVar7;
  longlong lVar8;
  undefined1 *puVar9;
  uint uVar10;
  undefined1 auStack_b8 [32];
  uint local_98 [8];
  uint local_78 [16];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_b8;
  if ((((param_2 == (uint *)0x0) || (param_4 == 0)) || (param_5 == (int *)0x0)) || (*param_5 < 0x14)
     ) {
    local_38 = local_38 & 0xffffffffffffff00;
  }
  else {
    memset(local_98 + 8,0,0x40);
    local_98[0] = 0x67452301;
    local_98[1] = 0xefcdab89;
    local_98[2] = 0x98badcfe;
    local_98[3] = 0x10325476;
    local_98[4] = 0xc3d2e1f0;
    if (0x3f < (int)param_3) {
      uVar7 = (ulonglong)((param_3 - 0x40 >> 6) + 1);
      do {
        lVar8 = 0;
        puVar6 = param_2;
        do {
          lVar5 = lVar8 + 4;
          param_2 = puVar6 + 4;
          bVar4 = *(byte *)((longlong)puVar6 + 6);
          local_98[lVar8 + 8] = *puVar6;
          bVar1 = *(byte *)((longlong)puVar6 + 10);
          local_98[lVar8 + 9] =
               CONCAT31(CONCAT21(CONCAT11(*(byte *)((longlong)puVar6 + 7),bVar4),
                                 *(byte *)((longlong)puVar6 + 5)),(byte)puVar6[1]);
          bVar4 = *(byte *)((longlong)puVar6 + 0xe);
          local_98[lVar8 + 10] =
               CONCAT31(CONCAT21(CONCAT11(*(byte *)((longlong)puVar6 + 0xb),bVar1),
                                 *(byte *)((longlong)puVar6 + 9)),(byte)puVar6[2]);
          local_98[lVar8 + 0xb] =
               CONCAT31(CONCAT21(CONCAT11(*(byte *)((longlong)puVar6 + 0xf),bVar4),
                                 *(byte *)((longlong)puVar6 + 0xd)),(byte)puVar6[3]);
          lVar8 = lVar5;
          puVar6 = param_2;
        } while (lVar5 < 0x10);
        FUN_7ff6ce732e60((int *)(local_98 + 8),(int *)local_98);
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
    }
    memset(local_98 + 8,0,0x40);
    uVar10 = 0;
    if ((param_3 & 0x3f) != 0) {
      lVar8 = 0;
      do {
        uVar2 = *param_2;
        uVar3 = uVar10 & 3;
        lVar5 = lVar8 >> 2;
        uVar10 = uVar10 + 1;
        param_2 = (uint *)((longlong)param_2 + 1);
        lVar8 = lVar8 + 1;
        local_98[lVar5 + 8] = (uint)(byte)uVar2 << (sbyte)(uVar3 << 3);
      } while ((int)uVar10 < (int)(param_3 & 0x3f));
    }
    local_98[(ulonglong)((uint)((longlong)(ulonglong)param_3 >> 2) & 0xf) + 8] =
         local_98[(ulonglong)((uint)((longlong)(ulonglong)param_3 >> 2) & 0xf) + 8] ^
         1 << ((byte)param_3 & 3) * '\b' + 7;
    if (0x37 < (param_3 & 0x3f)) {
      FUN_7ff6ce732e60((int *)(local_98 + 8),(int *)local_98);
      memset(local_98 + 8,0,0x40);
    }
    local_78[0xe] = param_3 * 8;
    local_78[0xf] = (int)param_3 >> 0x1d;
    FUN_7ff6ce732e60((int *)(local_98 + 8),(int *)local_98);
    *param_5 = 0x14;
    lVar5 = 5;
    lVar8 = 0;
    puVar9 = (undefined1 *)(param_4 + 1);
    do {
      uVar10 = local_98[lVar8 >> 2];
      puVar9[-1] = (char)local_98[lVar8 >> 2];
      *puVar9 = (char)(uVar10 >> 8);
      lVar5 = lVar5 + -1;
      bVar4 = (byte)(uVar10 >> 0x18);
      puVar9[2] = bVar4;
      puVar9[1] = (char)(uVar10 >> 0x10);
      lVar8 = lVar8 + 4;
      puVar9 = puVar9 + 4;
    } while (lVar5 != 0);
    local_38 = CONCAT71((uint7)bVar4,1);
  }
  return local_38;
}



// ===== sub_346F0  FUN_7ff6ce7346f0  size=6 =====

undefined8 FUN_7ff6ce7346f0(void)

{
  return 0x10;
}



// ===== sub_34700  FUN_7ff6ce734700  size=7 =====

uint FUN_7ff6ce734700(undefined8 param_1,int param_2)

{
  return param_2 + 0xfU & 0xfffffff0;
}



// ===== sub_34710  FUN_7ff6ce734710  size=61 =====

void FUN_7ff6ce734710(undefined8 *param_1)

{
  *param_1 = Aes128::vftable;
  memset(param_1 + 2,0,0xb0);
  memset(param_1 + 0x18,0,0xb0);
  return;
}



// ===== sub_34750  FUN_7ff6ce734750  size=51 =====

void FUN_7ff6ce734750(longlong param_1)

{
  memset((void *)(param_1 + 0x10),0,0xb0);
  memset((void *)(param_1 + 0xc0),0,0xb0);
  return;
}



// ===== sub_347A0  FUN_7ff6ce7347a0  size=25 =====

void FUN_7ff6ce7347a0(void)

{
  (*(code *)PTR_FUN_7ff6ce7b7658)();
  return;
}



// ===== sub_347C0  FUN_7ff6ce7347c0  size=25 =====

void FUN_7ff6ce7347c0(void)

{
  (*(code *)PTR_FUN_7ff6ce7b7660)();
  return;
}



// ===== sub_347E0  FUN_7ff6ce7347e0  size=166 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x7ff6ce73480f) */

void FUN_7ff6ce7347e0(void)

{
  longlong lVar1;
  code *pcVar2;
  
  lVar1 = cpuid_Version_info(1);
  if (PTR_FUN_7ff6ce7b7650 == (undefined *)0x0) {
    if ((*(uint *)(lVar1 + 0xc) >> 0x19 & 1) == 0) {
      PTR_FUN_7ff6ce7b7650 = FUN_7ff6ce73a1c0;
      PTR_FUN_7ff6ce7b7658 = FUN_7ff6ce73a210;
      pcVar2 = ElReader_UnusedTransformWords;
    }
    else {
      PTR_FUN_7ff6ce7b7650 = FUN_7ff6ce73a3f0;
      PTR_FUN_7ff6ce7b7658 = FUN_7ff6ce73a540;
      pcVar2 = FUN_7ff6ce73a680;
    }
    PTR_FUN_7ff6ce7b7660 = pcVar2;
  }
  return;
}



// ===== sub_34890  FUN_7ff6ce734890  size=181 =====

void FUN_7ff6ce734890(longlong *param_1)

{
  char cVar1;
  int iVar2;
  longlong *_Dst;
  size_t _Size;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  cVar1 = *(char *)((longlong)param_1 + 0xc);
  iVar2 = (**(code **)(*param_1 + 0x10))();
  if (iVar2 == 3) {
    *param_1 = (longlong)Aes128::vftable;
    memset(param_1 + 2,0,0xb0);
    _Dst = param_1 + 0x18;
    _Size = 0xb0;
  }
  else {
    if (iVar2 != 4) {
      if ((iVar2 != 0x41) && (iVar2 != 0x51)) {
        return;
      }
      (**(code **)(*param_1 + 0x40))(param_1,0);
      goto LAB_7ff6ce73492b;
    }
    *param_1 = (longlong)Blowfish::vftable;
    *(undefined4 *)(param_1 + 2) = 0xffffffff;
    memset((void *)((longlong)param_1 + 0x14),0,0x48);
    _Dst = (longlong *)((longlong)param_1 + 0x5c);
    _Size = 0x1000;
  }
  memset(_Dst,0,_Size);
LAB_7ff6ce73492b:
  if (cVar1 != '\0') {
    free(param_1);
  }
  return;
}



// ===== sub_34950  FUN_7ff6ce734950  size=123 =====

void FUN_7ff6ce734950(undefined4 *param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  longlong lVar3;
  uint *puVar4;
  
  iVar2 = 0x20;
  param_1[1] = param_2 << 5;
  lVar3 = (longlong)(param_2 + -1);
  if (-1 < param_2 + -1) {
    puVar4 = param_1 + lVar3 + 2;
    do {
      if (iVar2 != 0x20) break;
      iVar2 = 0;
      puVar1 = &DAT_7ff6ce75e360;
      do {
        if ((*puVar1 & *puVar4) != 0) break;
        puVar1 = puVar1 + 1;
        iVar2 = iVar2 + 1;
      } while ((longlong)puVar1 < 0x7ff6ce75e3e0);
      param_1[1] = param_1[1] - iVar2;
      puVar4 = puVar4 + -1;
      lVar3 = lVar3 + -1;
    } while (-1 < lVar3);
  }
  if (param_1[1] == 0) {
    param_1[1] = 1;
    *param_1 = 1;
  }
  return;
}



// ===== sub_349D0  FUN_7ff6ce7349d0  size=60 =====

void FUN_7ff6ce7349d0(int *param_1,int *param_2,int param_3)

{
  longlong lVar1;
  int *piVar2;
  
  if (param_2 != param_1) {
    *param_1 = *param_2 * param_3;
    param_1[1] = param_2[1];
    lVar1 = 0x40;
    piVar2 = param_1 + 2;
    do {
      lVar1 = lVar1 + -1;
      *piVar2 = *(int *)(((longlong)param_2 - (longlong)param_1) + (longlong)piVar2);
      piVar2[1] = *(int *)(((longlong)param_2 - (longlong)param_1) + -4 + (longlong)(piVar2 + 2));
      piVar2 = piVar2 + 2;
    } while (lVar1 != 0);
  }
  return;
}



// ===== sub_34A10  FUN_7ff6ce734a10  size=209 =====

void FUN_7ff6ce734a10(int *param_1,ulonglong param_2)

{
  int iVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  *param_1 = 1;
  param_1[1] = 1;
  if (-1 < (longlong)param_2) {
    memset(param_1 + 2,0,0x200);
    if (param_2 != 0) {
      uVar3 = 0x8000000000000000;
      iVar1 = 0x3f;
      do {
        if ((param_2 & uVar3) != 0) break;
        iVar1 = iVar1 + -1;
        uVar3 = uVar3 >> 1;
      } while (0 < iVar1);
      param_1[2] = (int)param_2;
      param_1[1] = iVar1 + 1;
      param_1[3] = (int)(param_2 >> 0x20);
    }
    return;
  }
  memset(param_1 + 2,0,0x200);
  uVar3 = -param_2;
  if (uVar3 != 0) {
    uVar2 = 0x8000000000000000;
    iVar1 = 0x3f;
    do {
      if ((uVar3 & uVar2) != 0) break;
      iVar1 = iVar1 + -1;
      uVar2 = uVar2 >> 1;
    } while (0 < iVar1);
    param_1[2] = (int)uVar3;
    param_1[1] = iVar1 + 1;
    param_1[3] = (int)(uVar3 >> 0x20);
  }
  *param_1 = -*param_1;
  return;
}



// ===== sub_34AF0  FUN_7ff6ce734af0  size=146 =====

undefined8 FUN_7ff6ce734af0(undefined8 *param_1,void *param_2,uint param_3)

{
  ulonglong in_RAX;
  undefined8 uVar1;
  
  if (((param_2 == (void *)0x0) || ((int)param_3 < 0)) || (0x200 < param_3)) {
    return in_RAX & 0xffffffffffffff00;
  }
  memset(param_1 + 1,0,0x200);
  *param_1 = 1;
  memmove(param_1 + 1,param_2,(longlong)(int)param_3);
  uVar1 = FUN_7ff6ce734950((undefined4 *)param_1,(int)(param_3 * 8 + 0x18) >> 5);
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}



// ===== sub_34B90  FUN_7ff6ce734b90  size=87 =====

undefined8 FUN_7ff6ce734b90(longlong param_1,longlong param_2)

{
  int iVar1;
  undefined8 uVar2;
  uint *puVar3;
  longlong lVar4;
  ulonglong uVar5;
  
  iVar1 = *(int *)(param_2 + 4);
  if (*(int *)(param_1 + 4) < iVar1) {
    return 0xffffffff;
  }
  if (iVar1 < *(int *)(param_1 + 4)) {
    return 1;
  }
  iVar1 = (iVar1 + 0x1f >> 5) + -1;
  lVar4 = (longlong)iVar1;
  if (-1 < iVar1) {
    puVar3 = (uint *)(param_2 + 8 + lVar4 * 4);
    do {
      uVar5 = (ulonglong)*(uint *)((param_1 - param_2) + (longlong)puVar3);
      if (uVar5 != *puVar3) {
        uVar2 = 1;
        if ((longlong)(uVar5 - *puVar3) < 0) {
          uVar2 = 0xffffffff;
        }
        return uVar2;
      }
      puVar3 = puVar3 + -1;
      lVar4 = lVar4 + -1;
    } while (-1 < lVar4);
  }
  return 0;
}



// ===== sub_34BF0  FUN_7ff6ce734bf0  size=3739 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce734bf0(int *param_1,int *param_2,int *param_3)

{
  uint uVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  ulonglong uVar6;
  undefined8 uVar7;
  void *pvVar8;
  uint *puVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  uint *puVar13;
  uint *puVar14;
  int iVar15;
  uint uVar16;
  uint uVar17;
  ulonglong uVar18;
  uint uVar19;
  uint uVar20;
  undefined1 auStack_ef8 [32];
  int *local_ed8;
  int *local_ed0;
  uint *local_ec8;
  undefined8 local_ec0;
  uint local_eb8;
  uint local_eb4;
  uint local_eb0 [130];
  uint local_ca8;
  uint local_ca4;
  uint local_ca0 [130];
  uint local_a98;
  uint local_a94;
  uint local_a90 [130];
  uint local_888;
  uint local_884;
  uint local_880 [130];
  uint local_678;
  uint local_674;
  int local_670 [130];
  int local_468;
  uint local_464;
  undefined1 local_460 [520];
  uint local_258;
  uint local_254;
  undefined8 local_250 [65];
  ulonglong local_48;
  
  local_ec0 = 0xfffffffffffffffe;
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_ef8;
  uVar1 = param_3[1];
  local_ed8 = param_2;
  local_ed0 = param_3;
  local_ec8 = (uint *)param_1;
  if ((uVar1 == 0) || ((param_3[2] & 1U) != 0)) {
    local_678 = 1;
    local_674 = 1;
    memset(local_670,0,0x200);
    local_464 = 1;
    memset(local_460,0,0x200);
    memset(local_a90,0,0x200);
    memset(local_880,0,0x200);
    local_ca8 = 1;
    local_ca4 = 1;
    memset(local_ca0,0,0x200);
    memset(local_eb0,0,0x200);
    local_258 = 1;
    memset(local_250,0,0x200);
    uVar18 = 0x8000000000000000;
    uVar6 = 0x8000000000000000;
    iVar15 = 0x3f;
    iVar4 = 0x3f;
    do {
      if ((uVar6 & 1) != 0) break;
      iVar4 = iVar4 + -1;
      uVar6 = uVar6 >> 1;
    } while (0 < iVar4);
    local_254 = iVar4 + 1;
    local_250[0] = 1;
    if ((uint *)param_3 != &local_678) {
      local_678 = *param_3;
      local_674 = uVar1;
      memmove(local_670,param_3 + 2,0x200);
    }
    if ((param_2 != (int *)0x0) && (param_2 != &local_468)) {
      local_464 = param_2[1];
      memmove(local_460,param_2 + 2,0x200);
    }
    uVar3 = local_674;
    uVar1 = local_678;
    local_468 = 1;
    local_a98 = local_678;
    local_a94 = local_674;
    memmove(local_a90,local_670,0x200);
    local_888 = 1;
    local_884 = local_464;
    memmove(local_880,local_460,0x200);
    local_eb8 = 1;
    memset(local_eb0,0,0x200);
    do {
      if ((uVar18 & 1) != 0) break;
      iVar15 = iVar15 + -1;
      uVar18 = uVar18 >> 1;
    } while (0 < iVar15);
    local_eb4 = iVar15 + 1;
    pvVar8 = (void *)(ulonglong)local_eb4;
    local_eb0[0] = 1;
    local_eb0[1] = 0;
    uVar17 = local_a94;
    uVar19 = local_a98;
    uVar16 = local_884;
    uVar20 = local_888;
LAB_7ff6ce734e90:
    if ((uVar17 != 0) && (pvVar8 = (void *)0x0, (local_a90[0] & 1) == 0)) {
      if (((int)uVar17 < 2) || (((uVar19 == 1 && (uVar17 == 1)) && (local_a90[0] == 0)))) {
        local_a98 = 1;
        local_a94 = 1;
        memset(local_a90,0,0x200);
LAB_7ff6ce734f8e:
        uVar19 = local_a98;
      }
      else {
        if (uVar17 == 2) {
          FUN_7ff6ce734a10((int *)&local_a98,(longlong)(int)uVar19);
          goto LAB_7ff6ce734f8e;
        }
        local_a90[0] = local_a90[0] >> 1;
        lVar11 = (longlong)((int)(uVar17 + 0x1f) >> 5);
        lVar10 = 1;
        if (1 < lVar11) {
          puVar9 = local_a90;
          lVar10 = lVar11 + -1;
          do {
            puVar9 = puVar9 + 1;
            puVar9[-1] = puVar9[-1] + *puVar9 * -0x80000000;
            *puVar9 = *puVar9 >> 1;
            lVar10 = lVar10 + -1;
          } while (lVar10 != 0);
          lVar10 = lVar11;
          uVar17 = local_a94;
          uVar19 = local_a98;
        }
        uVar5 = uVar17 & 0x8000001f;
        if ((int)uVar5 < 0) {
          uVar5 = (uVar5 - 1 | 0xffffffe0) + 1;
        }
        if (uVar5 == 1) {
          local_a90[lVar10] = 0;
          uVar17 = local_a94;
          uVar19 = local_a98;
        }
        local_a94 = uVar17 - 1;
      }
      uVar17 = local_a94;
      if ((local_ca4 == 0) || (((byte)local_ca0[0] & 1) != 1)) {
LAB_7ff6ce7350bb:
        if ((1 < (int)local_ca4) && (((local_ca8 != 1 || (local_ca4 != 1)) || (local_ca0[0] != 0))))
        {
          if (local_ca4 == 2) {
            pvVar8 = (void *)FUN_7ff6ce734a10((int *)&local_ca8,(longlong)(int)local_ca8);
          }
          else {
            local_ca0[0] = local_ca0[0] >> 1;
            lVar11 = (longlong)((int)(local_ca4 + 0x1f) >> 5);
            lVar10 = 1;
            if (1 < lVar11) {
              puVar9 = local_ca0;
              lVar12 = lVar11 + -1;
              do {
                puVar9 = puVar9 + 1;
                puVar9[-1] = puVar9[-1] + *puVar9 * -0x80000000;
                *puVar9 = *puVar9 >> 1;
                lVar12 = lVar12 + -1;
                lVar10 = lVar11;
              } while (lVar12 != 0);
            }
            uVar5 = local_ca4 & 0x8000001f;
            if ((int)uVar5 < 0) {
              uVar5 = (uVar5 - 1 | 0xffffffe0) + 1;
            }
            pvVar8 = (void *)(ulonglong)uVar5;
            if (uVar5 == 1) {
              local_ca0[lVar10] = 0;
            }
            local_ca4 = local_ca4 - 1;
          }
          goto LAB_7ff6ce734e90;
        }
      }
      else if (uVar3 != 0) {
        if (((uVar1 != 1) || (uVar3 != 1)) || (local_670[0] != 0)) {
          if (((local_ca8 == 1) && (local_ca4 == 1)) && (local_ca0[0] == 0)) {
            local_ca8 = -uVar1;
            local_ca4 = uVar3;
            memmove(local_ca0,local_670,0x200);
          }
          else if (local_ca8 == uVar1) {
            uVar7 = FUN_7ff6ce734b90((longlong)&local_ca8,(longlong)&local_678);
            if ((int)uVar7 == 0) {
              local_ca8 = 1;
              local_ca4 = 1;
              memset(local_ca0,0,0x200);
            }
            else {
              if ((int)uVar7 < 1) {
                uVar5 = -uVar1;
                puVar9 = &local_ca8;
                puVar13 = &local_678;
              }
              else {
                puVar9 = &local_678;
                puVar13 = &local_ca8;
                uVar5 = local_ca8;
              }
              FUN_7ff6ce7385e0(&local_ca8,(longlong)puVar13,(longlong)puVar9,uVar5);
            }
          }
          else {
            FUN_7ff6ce738490(&local_ca8,(longlong)&local_ca8,(longlong)&local_678,local_ca8);
          }
        }
        goto LAB_7ff6ce7350bb;
      }
      local_ca8 = 1;
      local_ca4 = 1;
      pvVar8 = memset(local_ca0,0,0x200);
      goto LAB_7ff6ce734e90;
    }
    while ((uVar16 != 0 && (pvVar8 = (void *)0x0, (local_880[0] & 1) == 0))) {
      if (((int)uVar16 < 2) || (((uVar20 == 1 && (uVar16 == 1)) && (local_880[0] == 0)))) {
        local_888 = 1;
        local_884 = 1;
        memset(local_880,0,0x200);
LAB_7ff6ce7352b0:
        uVar20 = local_888;
      }
      else {
        if (uVar16 == 2) {
          FUN_7ff6ce734a10((int *)&local_888,(longlong)(int)uVar20);
          goto LAB_7ff6ce7352b0;
        }
        local_880[0] = local_880[0] >> 1;
        lVar11 = (longlong)((int)(uVar16 + 0x1f) >> 5);
        lVar10 = 1;
        if (1 < lVar11) {
          puVar9 = local_880;
          lVar10 = lVar11 + -1;
          do {
            puVar9 = puVar9 + 1;
            puVar9[-1] = puVar9[-1] + *puVar9 * -0x80000000;
            *puVar9 = *puVar9 >> 1;
            lVar10 = lVar10 + -1;
          } while (lVar10 != 0);
          lVar10 = lVar11;
          uVar16 = local_884;
          uVar20 = local_888;
        }
        uVar5 = uVar16 & 0x8000001f;
        if ((int)uVar5 < 0) {
          uVar5 = (uVar5 - 1 | 0xffffffe0) + 1;
        }
        if (uVar5 == 1) {
          local_880[lVar10] = 0;
          uVar16 = local_884;
          uVar20 = local_888;
        }
        local_884 = uVar16 - 1;
      }
      uVar16 = local_884;
      if ((local_eb4 == 0) || (((byte)local_eb0[0] & 1) != 1)) {
LAB_7ff6ce7353ba:
        if (((int)local_eb4 < 2) || (((local_eb8 == 1 && (local_eb4 == 1)) && (local_eb0[0] == 0))))
        goto LAB_7ff6ce73546c;
        if (local_eb4 == 2) {
          pvVar8 = (void *)FUN_7ff6ce734a10((int *)&local_eb8,(longlong)(int)local_eb8);
        }
        else {
          local_eb0[0] = local_eb0[0] >> 1;
          lVar11 = (longlong)((int)(local_eb4 + 0x1f) >> 5);
          lVar10 = 1;
          if (1 < lVar11) {
            puVar9 = local_eb0;
            lVar12 = lVar11 + -1;
            do {
              puVar9 = puVar9 + 1;
              puVar9[-1] = puVar9[-1] + *puVar9 * -0x80000000;
              *puVar9 = *puVar9 >> 1;
              lVar12 = lVar12 + -1;
              lVar10 = lVar11;
            } while (lVar12 != 0);
          }
          uVar5 = local_eb4 & 0x8000001f;
          if ((int)uVar5 < 0) {
            uVar5 = (uVar5 - 1 | 0xffffffe0) + 1;
          }
          pvVar8 = (void *)(ulonglong)uVar5;
          if (uVar5 == 1) {
            local_eb0[lVar10] = 0;
          }
          local_eb4 = local_eb4 - 1;
        }
      }
      else {
        if (uVar3 != 0) {
          if (((uVar1 != 1) || (uVar3 != 1)) || (local_670[0] != 0)) {
            if (((local_eb8 == 1) && (local_eb4 == 1)) && (local_eb0[0] == 0)) {
              local_eb8 = -uVar1;
              local_eb4 = uVar3;
              memmove(local_eb0,local_670,0x200);
            }
            else if (local_eb8 == uVar1) {
              uVar7 = FUN_7ff6ce734b90((longlong)&local_eb8,(longlong)&local_678);
              if ((int)uVar7 == 0) {
                local_eb8 = 1;
                local_eb4 = 1;
                memset(local_eb0,0,0x200);
              }
              else {
                if ((int)uVar7 < 1) {
                  uVar5 = -uVar1;
                  puVar9 = &local_eb8;
                  puVar13 = &local_678;
                }
                else {
                  puVar9 = &local_678;
                  puVar13 = &local_eb8;
                  uVar5 = local_eb8;
                }
                FUN_7ff6ce7385e0(&local_eb8,(longlong)puVar13,(longlong)puVar9,uVar5);
              }
            }
            else {
              FUN_7ff6ce738490(&local_eb8,(longlong)&local_eb8,(longlong)&local_678,local_eb8);
            }
          }
          goto LAB_7ff6ce7353ba;
        }
LAB_7ff6ce73546c:
        local_eb8 = 1;
        local_eb4 = 1;
        pvVar8 = memset(local_eb0,0,0x200);
      }
    }
    if ((int)uVar19 < (int)uVar20) {
LAB_7ff6ce735761:
      if (uVar16 == 0) {
        local_884 = uVar16;
      }
      else if (uVar17 == 0) {
        local_888 = -uVar19;
        local_884 = 0;
        uVar16 = 0;
        uVar20 = -uVar19;
      }
      else if (((uVar19 != 1) || (uVar17 != 1)) || (local_a90[0] != 0)) {
        if (((uVar20 == 1) && (uVar16 == 1)) && (local_880[0] == 0)) {
          local_888 = -uVar19;
          local_884 = uVar17;
          pvVar8 = memmove(local_880,local_a90,0x200);
        }
        else if (uVar20 == uVar19) {
          uVar7 = FUN_7ff6ce734b90((longlong)&local_888,(longlong)&local_a98);
          if ((int)uVar7 == 0) {
            local_888 = 1;
            local_884 = 1;
            pvVar8 = memset(local_880,0,0x200);
          }
          else {
            if ((int)uVar7 < 1) {
              uVar20 = -uVar19;
              puVar9 = &local_888;
              puVar13 = &local_a98;
            }
            else {
              puVar9 = &local_a98;
              puVar13 = &local_888;
            }
            pvVar8 = (void *)FUN_7ff6ce7385e0(&local_888,(longlong)puVar13,(longlong)puVar9,uVar20);
          }
        }
        else {
          pvVar8 = (void *)FUN_7ff6ce738490(&local_888,(longlong)&local_888,(longlong)&local_a98,
                                            uVar20);
        }
        uVar16 = local_884;
        uVar20 = local_888;
      }
      if (local_eb4 == 0) {
        local_eb4 = 0;
      }
      else if (local_ca4 == 0) {
        local_eb8 = -local_ca8;
        pvVar8 = (void *)(ulonglong)local_eb8;
        local_eb4 = 0;
      }
      else if (((local_ca8 != 1) || (local_ca4 != 1)) || (local_ca0[0] != 0)) {
        if (((local_eb8 == 1) && (local_eb4 == 1)) && (local_eb0[0] == 0)) {
          local_eb8 = -local_ca8;
          local_eb4 = local_ca4;
          pvVar8 = memmove(local_eb0,local_ca0,0x200);
        }
        else if (local_eb8 == local_ca8) {
          uVar7 = FUN_7ff6ce734b90((longlong)&local_eb8,(longlong)&local_ca8);
          if ((int)uVar7 != 0) {
            puVar9 = &local_eb8;
            if ((int)uVar7 < 1) {
              uVar5 = -local_ca8;
              goto LAB_7ff6ce7359a0;
            }
            puVar13 = &local_ca8;
            puVar14 = &local_eb8;
            uVar5 = local_eb8;
            goto LAB_7ff6ce7359ac;
          }
          local_eb8 = 1;
          local_eb4 = 1;
          pvVar8 = memset(local_eb0,0,0x200);
        }
        else {
          pvVar8 = (void *)FUN_7ff6ce738490(&local_eb8,(longlong)&local_eb8,(longlong)&local_ca8,
                                            local_eb8);
        }
      }
    }
    else {
      if (uVar17 == 0) {
        if ((int)uVar19 < 0) goto LAB_7ff6ce735761;
        local_a94 = uVar17;
      }
      else {
        if ((int)uVar17 < (int)uVar16) goto LAB_7ff6ce735761;
        if ((int)uVar17 <= (int)uVar16) {
          uVar5 = ((int)(uVar16 + 0x1f) >> 5) - 1;
          pvVar8 = (void *)(ulonglong)uVar5;
          lVar10 = (longlong)(int)uVar5;
          if (-1 < (int)uVar5) {
            lVar11 = lVar10 * 4;
            do {
              pvVar8 = (void *)(ulonglong)*(uint *)((longlong)local_880 + lVar11);
              lVar12 = (longlong)(ulonglong)*(uint *)((longlong)local_a90 + lVar11) -
                       (longlong)pvVar8;
              if ((void *)(ulonglong)*(uint *)((longlong)local_a90 + lVar11) != pvVar8) {
                pvVar8 = (void *)0x1;
                if (lVar12 < 0) {
                  pvVar8 = (void *)0xffffffff;
                }
                if ((int)pvVar8 < 0) goto LAB_7ff6ce735761;
                break;
              }
              lVar11 = lVar11 + -4;
              lVar10 = lVar10 + -1;
            } while (-1 < lVar10);
          }
        }
        if (uVar16 == 0) {
          local_a98 = -uVar20;
          local_a94 = 0;
          uVar17 = 0;
          uVar19 = -uVar20;
        }
        else if (((uVar20 != 1) || (uVar16 != 1)) || (local_880[0] != 0)) {
          if (((uVar19 == 1) && (uVar17 == 1)) && (local_a90[0] == 0)) {
            local_a98 = -uVar20;
            local_a94 = uVar16;
            pvVar8 = memmove(local_a90,local_880,0x200);
          }
          else if (uVar19 == uVar20) {
            uVar7 = FUN_7ff6ce734b90((longlong)&local_a98,(longlong)&local_888);
            if ((int)uVar7 == 0) {
              local_a98 = 1;
              local_a94 = 1;
              pvVar8 = memset(local_a90,0,0x200);
            }
            else {
              if ((int)uVar7 < 1) {
                uVar19 = -uVar20;
                puVar9 = &local_a98;
                puVar13 = &local_888;
              }
              else {
                puVar9 = &local_888;
                puVar13 = &local_a98;
              }
              pvVar8 = (void *)FUN_7ff6ce7385e0(&local_a98,(longlong)puVar13,(longlong)puVar9,uVar19
                                               );
            }
          }
          else {
            pvVar8 = (void *)FUN_7ff6ce738490(&local_a98,(longlong)&local_a98,(longlong)&local_888,
                                              uVar19);
          }
          uVar17 = local_a94;
          uVar19 = local_a98;
        }
      }
      if (local_ca4 == 0) {
        local_ca4 = 0;
      }
      else if (local_eb4 == 0) {
        pvVar8 = (void *)(ulonglong)-local_eb8;
        local_ca8 = -local_eb8;
        local_ca4 = 0;
      }
      else if (((local_eb8 != 1) || (local_eb4 != 1)) || (local_eb0[0] != 0)) {
        if (((local_ca8 == 1) && (local_ca4 == 1)) && (local_ca0[0] == 0)) {
          local_ca8 = -local_eb8;
          local_ca4 = local_eb4;
          pvVar8 = memmove(local_ca0,local_eb0,0x200);
        }
        else if (local_ca8 == local_eb8) {
          uVar7 = FUN_7ff6ce734b90((longlong)&local_ca8,(longlong)&local_eb8);
          if ((int)uVar7 == 0) {
            local_ca8 = 1;
            local_ca4 = 1;
            pvVar8 = memset(local_ca0,0,0x200);
          }
          else {
            puVar9 = &local_ca8;
            if ((int)uVar7 < 1) {
              puVar13 = &local_ca8;
              puVar14 = &local_eb8;
              uVar5 = -local_eb8;
            }
            else {
              uVar5 = local_ca8;
LAB_7ff6ce7359a0:
              puVar13 = &local_eb8;
              puVar14 = &local_ca8;
            }
LAB_7ff6ce7359ac:
            pvVar8 = (void *)FUN_7ff6ce7385e0(puVar9,(longlong)puVar14,(longlong)puVar13,uVar5);
          }
        }
        else {
          pvVar8 = (void *)FUN_7ff6ce738490(&local_ca8,(longlong)&local_ca8,(longlong)&local_eb8,
                                            local_ca8);
        }
      }
    }
    if (((uVar19 != 1) || (uVar17 != 1)) || (local_a90[0] != 0)) goto LAB_7ff6ce734e90;
    if (((uVar20 == local_258) && (uVar16 == local_254)) &&
       (pvVar8 = (void *)FUN_7ff6ce734b90((longlong)&local_888,(longlong)&local_258),
       piVar2 = local_ed0, (int)pvVar8 == 0)) {
      while ((local_eb4 != 0 && (local_eb8 == 0xffffffff))) {
        FUN_7ff6ce7370b0((int *)&local_eb8,(int *)&local_eb8,piVar2);
      }
      puVar9 = &local_eb8;
      if (puVar9 != local_ec8) {
        *local_ec8 = local_eb8 * *local_ed8;
        local_ec8[1] = local_eb4;
        puVar9 = memmove(local_ec8 + 2,local_eb0,0x200);
      }
      uVar6 = CONCAT71((int7)((ulonglong)puVar9 >> 8),1);
    }
    else {
      uVar6 = (ulonglong)pvVar8 & 0xffffffffffffff00;
    }
  }
  else {
    uVar6 = FUN_7ff6ce735a90(param_1,param_2,param_3);
  }
  return uVar6;
}



// ===== sub_35A90  FUN_7ff6ce735a90  size=4223 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce735a90(int *param_1,int *param_2,int *param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined8 uVar7;
  uint *puVar8;
  ulonglong uVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  uint *puVar13;
  int *piVar14;
  int iVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  ulonglong uVar19;
  int *piVar20;
  undefined1 auStack_1528 [32];
  int *local_1508;
  uint *local_1500;
  undefined8 local_14f8;
  uint local_14e8;
  uint local_14e4;
  uint local_14e0 [130];
  uint local_12d8;
  uint local_12d4;
  uint local_12d0 [130];
  int local_10c8;
  uint local_10c4;
  uint local_10c0 [130];
  int local_eb8;
  uint local_eb4;
  uint local_eb0 [130];
  int local_ca8;
  uint local_ca4;
  uint local_ca0 [130];
  uint local_a98;
  uint local_a94;
  uint local_a90 [130];
  uint local_888;
  uint local_884;
  uint local_880 [130];
  int local_678;
  uint local_674;
  uint local_670 [130];
  uint local_468;
  uint local_464;
  undefined8 local_460 [65];
  int local_258 [2];
  undefined1 local_250 [520];
  ulonglong local_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x7ff6ce735aae;
  local_14f8 = 0xfffffffffffffffe;
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_1528;
  uVar1 = param_3[1];
  uVar9 = (ulonglong)uVar1;
  if (((uVar1 == 0) || (*param_3 != -1)) && ((*param_3 != 1 || ((uVar1 != 1 || (param_3[2] != 0)))))
     ) {
    local_678 = 1;
    local_674 = 1;
    local_1508 = param_3;
    local_1500 = (uint *)param_1;
    memset(local_670,0,0x200);
    local_888 = 1;
    local_884 = 1;
    memset(local_880,0,0x200);
    local_ca8 = 1;
    local_ca4 = 1;
    memset(local_ca0,0,0x200);
    local_a98 = 1;
    local_a94 = 1;
    memset(local_a90,0,0x200);
    local_12d8 = 1;
    local_12d4 = 1;
    memset(local_12d0,0,0x200);
    local_eb8 = 1;
    local_eb4 = 1;
    memset(local_eb0,0,0x200);
    local_14e8 = 1;
    local_14e4 = 1;
    memset(local_14e0,0,0x200);
    local_10c8 = 1;
    local_10c4 = 1;
    memset(local_10c0,0,0x200);
    local_468 = 1;
    memset(local_460,0,0x200);
    uVar19 = 0x8000000000000000;
    uVar9 = 0x8000000000000000;
    iVar15 = 0x3f;
    iVar4 = 0x3f;
    do {
      if ((uVar9 & 1) != 0) break;
      iVar4 = iVar4 + -1;
      uVar9 = uVar9 >> 1;
    } while (0 < iVar4);
    local_464 = iVar4 + 1;
    local_460[0] = 1;
    local_258[0] = 1;
    local_258[1] = 1;
    memset(local_250,0,0x200);
    FUN_7ff6ce7374c0(param_2,param_3,(int *)0x0,&local_678);
    if ((uint *)param_3 != &local_888) {
      local_888 = *param_3;
      local_884 = param_3[1];
      memmove(local_880,param_3 + 2,0x200);
    }
    uVar3 = local_674;
    iVar4 = local_678;
    uVar1 = local_884;
    if ((((local_674 == 0) || ((local_670[0] & 1) != 0)) || (local_884 == 0)) ||
       (uVar9 = 0, (local_880[0] & 1) != 0)) {
      local_ca8 = local_678;
      local_ca4 = local_674;
      memmove(local_ca0,local_670,0x200);
      uVar2 = local_888;
      local_a98 = local_888;
      local_a94 = uVar1;
      memmove(local_a90,local_880,0x200);
      local_12d8 = 1;
      memset(local_12d0,0,0x200);
      uVar9 = 0x8000000000000000;
      iVar5 = 0x3f;
      do {
        if ((uVar9 & 1) != 0) break;
        iVar5 = iVar5 + -1;
        uVar9 = uVar9 >> 1;
      } while (0 < iVar5);
      local_12d4 = iVar5 + 1;
      local_12d0[0] = 1;
      local_12d0[1] = 0;
      local_10c8 = 1;
      memset(local_10c0,0,0x200);
      do {
        if ((uVar19 & 1) != 0) break;
        iVar15 = iVar15 + -1;
        uVar19 = uVar19 >> 1;
      } while (0 < iVar15);
      local_10c4 = iVar15 + 1;
      local_10c0[0] = 1;
      local_10c0[1] = 0;
      uVar18 = local_ca4;
      uVar17 = local_a94;
      uVar16 = local_14e4;
      do {
        while ((uVar18 != 0 && ((local_ca0[0] & 1) == 0))) {
          if (((int)uVar18 < 2) || (((local_ca8 == 1 && (uVar18 == 1)) && (local_ca0[0] == 0)))) {
            local_ca8 = 1;
            local_ca4 = 1;
            memset(local_ca0,0,0x200);
          }
          else if (uVar18 == 2) {
            FUN_7ff6ce734a10(&local_ca8,(longlong)local_ca8);
          }
          else {
            local_ca0[0] = local_ca0[0] >> 1;
            lVar11 = (longlong)((int)(uVar18 + 0x1f) >> 5);
            lVar10 = 1;
            if (1 < lVar11) {
              puVar8 = local_ca0;
              lVar10 = lVar11 + -1;
              do {
                puVar8 = puVar8 + 1;
                puVar8[-1] = puVar8[-1] + *puVar8 * -0x80000000;
                *puVar8 = *puVar8 >> 1;
                lVar10 = lVar10 + -1;
              } while (lVar10 != 0);
              lVar10 = lVar11;
              uVar18 = local_ca4;
            }
            uVar6 = uVar18 & 0x8000001f;
            if ((int)uVar6 < 0) {
              uVar6 = (uVar6 - 1 | 0xffffffe0) + 1;
            }
            if (uVar6 == 1) {
              local_ca0[lVar10] = 0;
              uVar18 = local_ca4;
            }
            local_ca4 = uVar18 - 1;
          }
          uVar18 = local_ca4;
          if (((local_12d4 != 0) && (((byte)local_12d0[0] & 1) == 1)) ||
             ((local_eb4 != 0 && (((byte)local_eb0[0] & 1) == 1)))) {
            if (local_12d4 == 0) {
              local_12d4 = 0;
            }
            else if (uVar1 == 0) {
              local_12d8 = uVar2;
              local_12d4 = uVar1;
            }
            else if (((local_12d8 == 1) && (local_12d4 == 1)) && (local_12d0[0] == 0)) {
              local_12d8 = uVar2;
              local_12d4 = uVar1;
              memmove(local_12d0,local_880,0x200);
            }
            else if (((uVar2 != 1) || (uVar1 != 1)) || (local_880[0] != 0)) {
              if (local_12d8 == uVar2) {
                FUN_7ff6ce738490(&local_12d8,(longlong)&local_12d8,(longlong)&local_888,local_12d8);
              }
              else {
                uVar7 = FUN_7ff6ce734b90((longlong)&local_12d8,(longlong)&local_888);
                if ((int)uVar7 == 0) {
                  local_12d8 = 1;
                  local_12d4 = 1;
                  memset(local_12d0,0,0x200);
                }
                else {
                  if ((int)uVar7 < 1) {
                    puVar8 = &local_12d8;
                    puVar13 = &local_888;
                    uVar6 = uVar2;
                  }
                  else {
                    puVar8 = &local_888;
                    puVar13 = &local_12d8;
                    uVar6 = local_12d8;
                  }
                  FUN_7ff6ce7385e0(&local_12d8,(longlong)puVar13,(longlong)puVar8,uVar6);
                }
              }
            }
            if (local_eb4 == 0) {
              local_eb4 = 0;
            }
            else if (uVar3 == 0) {
              local_eb8 = -iVar4;
              local_eb4 = uVar3;
            }
            else if (((iVar4 != 1) || (uVar3 != 1)) || (local_670[0] != 0)) {
              if (((local_eb8 == 1) && (local_eb4 == 1)) && (local_eb0[0] == 0)) {
                local_eb8 = -iVar4;
                local_eb4 = uVar3;
                memmove(local_eb0,local_670,0x200);
              }
              else if (local_eb8 == iVar4) {
                uVar7 = FUN_7ff6ce734b90((longlong)&local_eb8,(longlong)&local_678);
                if ((int)uVar7 == 0) {
                  local_eb8 = 1;
                  local_eb4 = 1;
                  memset(local_eb0,0,0x200);
                }
                else {
                  if ((int)uVar7 < 1) {
                    iVar15 = -iVar4;
                    piVar20 = &local_eb8;
                    piVar14 = &local_678;
                  }
                  else {
                    piVar20 = &local_678;
                    piVar14 = &local_eb8;
                    iVar15 = local_eb8;
                  }
                  FUN_7ff6ce7385e0(&local_eb8,(longlong)piVar14,(longlong)piVar20,iVar15);
                }
              }
              else {
                FUN_7ff6ce738490(&local_eb8,(longlong)&local_eb8,(longlong)&local_678,local_eb8);
              }
            }
          }
          if (((int)local_12d4 < 2) ||
             (((local_12d8 == 1 && (local_12d4 == 1)) && (local_12d0[0] == 0)))) {
            local_12d8 = 1;
            local_12d4 = 1;
            memset(local_12d0,0,0x200);
          }
          else if (local_12d4 == 2) {
            FUN_7ff6ce734a10((int *)&local_12d8,(longlong)(int)local_12d8);
          }
          else {
            local_12d0[0] = local_12d0[0] >> 1;
            lVar11 = (longlong)((int)(local_12d4 + 0x1f) >> 5);
            lVar10 = 1;
            if (1 < lVar11) {
              puVar8 = local_12d0;
              lVar12 = lVar11 + -1;
              do {
                puVar8 = puVar8 + 1;
                puVar8[-1] = puVar8[-1] + *puVar8 * -0x80000000;
                *puVar8 = *puVar8 >> 1;
                lVar12 = lVar12 + -1;
                lVar10 = lVar11;
              } while (lVar12 != 0);
            }
            uVar6 = local_12d4 & 0x8000001f;
            if ((int)uVar6 < 0) {
              uVar6 = (uVar6 - 1 | 0xffffffe0) + 1;
            }
            if (uVar6 == 1) {
              local_12d0[lVar10] = 0;
            }
            local_12d4 = local_12d4 - 1;
          }
          if (((int)local_eb4 < 2) ||
             (((local_eb8 == 1 && (local_eb4 == 1)) && (local_eb0[0] == 0)))) {
            local_eb8 = 1;
            local_eb4 = 1;
            memset(local_eb0,0,0x200);
          }
          else if (local_eb4 == 2) {
            FUN_7ff6ce734a10(&local_eb8,(longlong)local_eb8);
          }
          else {
            local_eb0[0] = local_eb0[0] >> 1;
            lVar11 = (longlong)((int)(local_eb4 + 0x1f) >> 5);
            lVar10 = 1;
            if (1 < lVar11) {
              puVar8 = local_eb0;
              lVar12 = lVar11 + -1;
              do {
                puVar8 = puVar8 + 1;
                puVar8[-1] = puVar8[-1] + *puVar8 * -0x80000000;
                *puVar8 = *puVar8 >> 1;
                lVar12 = lVar12 + -1;
                lVar10 = lVar11;
              } while (lVar12 != 0);
            }
            uVar6 = local_eb4 & 0x8000001f;
            if ((int)uVar6 < 0) {
              uVar6 = (uVar6 - 1 | 0xffffffe0) + 1;
            }
            if (uVar6 == 1) {
              local_eb0[lVar10] = 0;
            }
            local_eb4 = local_eb4 - 1;
          }
        }
        while ((uVar17 != 0 && ((local_a90[0] & 1) == 0))) {
          if (((int)uVar17 < 2) || (((local_a98 == 1 && (uVar17 == 1)) && (local_a90[0] == 0)))) {
            local_a98 = 1;
            local_a94 = 1;
            memset(local_a90,0,0x200);
          }
          else if (uVar17 == 2) {
            FUN_7ff6ce734a10((int *)&local_a98,(longlong)(int)local_a98);
          }
          else {
            local_a90[0] = local_a90[0] >> 1;
            lVar11 = (longlong)((int)(uVar17 + 0x1f) >> 5);
            lVar10 = 1;
            if (1 < lVar11) {
              puVar8 = local_a90;
              lVar10 = lVar11 + -1;
              do {
                puVar8 = puVar8 + 1;
                puVar8[-1] = puVar8[-1] + *puVar8 * -0x80000000;
                *puVar8 = *puVar8 >> 1;
                lVar10 = lVar10 + -1;
              } while (lVar10 != 0);
              lVar10 = lVar11;
              uVar17 = local_a94;
            }
            uVar6 = uVar17 & 0x8000001f;
            if ((int)uVar6 < 0) {
              uVar6 = (uVar6 - 1 | 0xffffffe0) + 1;
            }
            if (uVar6 == 1) {
              local_a90[lVar10] = 0;
              uVar17 = local_a94;
            }
            local_a94 = uVar17 - 1;
          }
          uVar17 = local_a94;
          if (((uVar16 != 0) && (((byte)local_14e0[0] & 1) == 1)) ||
             ((local_10c4 != 0 && (((byte)local_10c0[0] & 1) == 1)))) {
            if (uVar16 == 0) {
              local_14e4 = uVar16;
            }
            else if (uVar1 == 0) {
              local_14e8 = uVar2;
              local_14e4 = 0;
              uVar16 = 0;
            }
            else {
              if (((local_14e8 == 1) && (uVar16 == 1)) && (local_14e0[0] == 0)) {
                local_14e8 = uVar2;
                local_14e4 = uVar1;
                memmove(local_14e0,local_880,0x200);
              }
              else {
                if (((uVar2 == 1) && (uVar1 == 1)) && (local_880[0] == 0)) goto LAB_7ff6ce7365d4;
                if (local_14e8 == uVar2) {
                  FUN_7ff6ce738490(&local_14e8,(longlong)&local_14e8,(longlong)&local_888,local_14e8
                                  );
                }
                else {
                  uVar7 = FUN_7ff6ce734b90((longlong)&local_14e8,(longlong)&local_888);
                  if ((int)uVar7 == 0) {
                    local_14e8 = 1;
                    local_14e4 = 1;
                    memset(local_14e0,0,0x200);
                  }
                  else {
                    if ((int)uVar7 < 1) {
                      puVar8 = &local_14e8;
                      puVar13 = &local_888;
                      uVar16 = uVar2;
                    }
                    else {
                      puVar8 = &local_888;
                      puVar13 = &local_14e8;
                      uVar16 = local_14e8;
                    }
                    FUN_7ff6ce7385e0(&local_14e8,(longlong)puVar13,(longlong)puVar8,uVar16);
                  }
                }
              }
              uVar16 = local_14e4;
            }
LAB_7ff6ce7365d4:
            if (local_10c4 == 0) {
              local_10c4 = 0;
            }
            else if (uVar3 == 0) {
              local_10c8 = -iVar4;
              local_10c4 = uVar3;
            }
            else if (((iVar4 != 1) || (uVar3 != 1)) || (local_670[0] != 0)) {
              if (((local_10c8 == 1) && (local_10c4 == 1)) && (local_10c0[0] == 0)) {
                local_10c8 = -iVar4;
                local_10c4 = uVar3;
                memmove(local_10c0,local_670,0x200);
              }
              else if (local_10c8 == iVar4) {
                uVar7 = FUN_7ff6ce734b90((longlong)&local_10c8,(longlong)&local_678);
                if ((int)uVar7 == 0) {
                  local_10c8 = 1;
                  local_10c4 = 1;
                  memset(local_10c0,0,0x200);
                }
                else {
                  if ((int)uVar7 < 1) {
                    iVar15 = -iVar4;
                    piVar20 = &local_10c8;
                    piVar14 = &local_678;
                  }
                  else {
                    piVar20 = &local_678;
                    piVar14 = &local_10c8;
                    iVar15 = local_10c8;
                  }
                  FUN_7ff6ce7385e0(&local_10c8,(longlong)piVar14,(longlong)piVar20,iVar15);
                }
              }
              else {
                FUN_7ff6ce738490(&local_10c8,(longlong)&local_10c8,(longlong)&local_678,local_10c8);
              }
            }
          }
          if (((int)uVar16 < 2) || (((local_14e8 == 1 && (uVar16 == 1)) && (local_14e0[0] == 0)))) {
            local_14e8 = 1;
            local_14e4 = 1;
            memset(local_14e0,0,0x200);
          }
          else if (uVar16 == 2) {
            FUN_7ff6ce734a10((int *)&local_14e8,(longlong)(int)local_14e8);
          }
          else {
            local_14e0[0] = local_14e0[0] >> 1;
            lVar11 = (longlong)((int)(uVar16 + 0x1f) >> 5);
            lVar10 = 1;
            if (1 < lVar11) {
              puVar8 = local_14e0;
              lVar10 = lVar11 + -1;
              do {
                puVar8 = puVar8 + 1;
                puVar8[-1] = puVar8[-1] + *puVar8 * -0x80000000;
                *puVar8 = *puVar8 >> 1;
                lVar10 = lVar10 + -1;
              } while (lVar10 != 0);
              lVar10 = lVar11;
              uVar16 = local_14e4;
            }
            uVar6 = uVar16 & 0x8000001f;
            if ((int)uVar6 < 0) {
              uVar6 = (uVar6 - 1 | 0xffffffe0) + 1;
            }
            if (uVar6 == 1) {
              local_14e0[lVar10] = 0;
              uVar16 = local_14e4;
            }
            local_14e4 = uVar16 - 1;
          }
          uVar16 = local_14e4;
          if (((int)local_10c4 < 2) ||
             (((local_10c8 == 1 && (local_10c4 == 1)) && (local_10c0[0] == 0)))) {
            local_10c8 = 1;
            local_10c4 = 1;
            memset(local_10c0,0,0x200);
          }
          else if (local_10c4 == 2) {
            FUN_7ff6ce734a10(&local_10c8,(longlong)local_10c8);
          }
          else {
            local_10c0[0] = local_10c0[0] >> 1;
            lVar11 = (longlong)((int)(local_10c4 + 0x1f) >> 5);
            lVar10 = 1;
            if (1 < lVar11) {
              puVar8 = local_10c0;
              lVar12 = lVar11 + -1;
              do {
                puVar8 = puVar8 + 1;
                puVar8[-1] = puVar8[-1] + *puVar8 * -0x80000000;
                *puVar8 = *puVar8 >> 1;
                lVar12 = lVar12 + -1;
                lVar10 = lVar11;
              } while (lVar12 != 0);
            }
            uVar6 = local_10c4 & 0x8000001f;
            if ((int)uVar6 < 0) {
              uVar6 = (uVar6 - 1 | 0xffffffe0) + 1;
            }
            if (uVar6 == 1) {
              local_10c0[lVar10] = 0;
            }
            local_10c4 = local_10c4 - 1;
          }
        }
        if (local_ca8 < (int)local_a98) {
LAB_7ff6ce73694d:
          FUN_7ff6ce7371e0((int *)&local_a98,(int *)&local_a98,&local_ca8);
          FUN_7ff6ce7371e0((int *)&local_14e8,(int *)&local_14e8,(int *)&local_12d8);
          FUN_7ff6ce7371e0(&local_10c8,&local_10c8,&local_eb8);
          uVar17 = local_a94;
          uVar16 = local_14e4;
        }
        else {
          iVar15 = local_ca8;
          if (uVar18 != 0) {
            uVar7 = FUN_7ff6ce734b90((longlong)&local_ca8,(longlong)&local_a98);
            iVar15 = (int)uVar7;
          }
          if (iVar15 < 0) goto LAB_7ff6ce73694d;
          FUN_7ff6ce7371e0(&local_ca8,&local_ca8,(int *)&local_a98);
          FUN_7ff6ce7371e0((int *)&local_12d8,(int *)&local_12d8,(int *)&local_14e8);
          FUN_7ff6ce7371e0(&local_eb8,&local_eb8,&local_10c8);
          uVar18 = local_ca4;
        }
      } while (((local_ca8 != 1) || (uVar18 != 1)) || (local_ca0[0] != 0));
      uVar9 = (ulonglong)local_468;
      if ((local_a98 == local_468) && (uVar17 == local_464)) {
        uVar9 = FUN_7ff6ce734b90((longlong)&local_a98,(longlong)&local_468);
        iVar4 = local_258[0];
        piVar20 = local_1508;
        if ((int)uVar9 == 0) {
          while (((int)local_14e8 <= iVar4 &&
                 (((int)local_14e8 < iVar4 ||
                  ((uVar16 != 0 &&
                   (uVar7 = FUN_7ff6ce734b90((longlong)&local_14e8,(longlong)local_258),
                   (int)uVar7 < 0))))))) {
            FUN_7ff6ce7370b0((int *)&local_14e8,(int *)&local_14e8,piVar20);
            uVar16 = local_14e4;
          }
          iVar4 = piVar20[1];
          do {
            if ((int)uVar16 < iVar4) {
LAB_7ff6ce736ab2:
              puVar8 = &local_14e8;
              if (puVar8 != local_1500) {
                *local_1500 = local_14e8;
                local_1500[1] = uVar16;
                puVar8 = memmove(local_1500 + 2,local_14e0,0x200);
              }
              return CONCAT71((int7)((ulonglong)puVar8 >> 8),1);
            }
            if (((int)uVar16 <= iVar4) &&
               (iVar15 = (iVar4 + 0x1f >> 5) + -1, lVar10 = (longlong)iVar15, -1 < iVar15)) {
              do {
                if ((ulonglong)local_14e0[lVar10] != (ulonglong)(uint)piVar20[lVar10 + 2]) {
                  iVar15 = 1;
                  if ((longlong)
                      ((ulonglong)local_14e0[lVar10] - (ulonglong)(uint)piVar20[lVar10 + 2]) < 0) {
                    iVar15 = -1;
                  }
                  if (iVar15 < 0) goto LAB_7ff6ce736ab2;
                  break;
                }
                lVar10 = lVar10 + -1;
              } while (-1 < lVar10);
            }
            FUN_7ff6ce7371e0((int *)&local_14e8,(int *)&local_14e8,piVar20);
            uVar16 = local_14e4;
          } while( true );
        }
      }
    }
  }
  return uVar9 & 0xffffffffffffff00;
}



// ===== sub_36B10  FUN_7ff6ce736b10  size=1439 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_7ff6ce736b10(int *param_1,int *param_2,longlong param_3,int *param_4)

{
  int iVar1;
  sbyte sVar2;
  uint *puVar3;
  int *piVar4;
  int iVar5;
  longlong lVar6;
  int iVar7;
  uint uVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  ulonglong uVar12;
  uint uVar13;
  uint uVar14;
  undefined1 auStackY_86d8 [32];
  int local_86a8;
  int *local_86a0;
  longlong local_8698;
  int local_8678;
  int local_8674;
  undefined1 local_8670 [520];
  int local_8468 [2];
  undefined1 local_8460 [520];
  int local_8258 [130];
  int local_8050 [2];
  undefined1 local_8048 [32752];
  ulonglong local_58;
  undefined8 uStack_48;
  
  uStack_48 = 0x7ff6ce736b2f;
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_86d8;
  _eh_vector_constructor_iterator_(local_8258,0x208,0x40,FUN_7ff6ce732270,FUN_7ff6ce7322a0);
  local_8678 = 1;
  local_8674 = 1;
  memset(local_8670,0,0x200);
  iVar10 = *(int *)(param_3 + 4);
  if (iVar10 < 0x16) {
    uVar14 = 1;
  }
  else if (iVar10 < 0x25) {
    uVar14 = 3;
  }
  else if (iVar10 < 0x8d) {
    uVar14 = 4;
  }
  else {
    uVar14 = (0x1c2 < iVar10) + 5;
  }
  uVar13 = param_4[2];
  if ((uVar13 & 1) == 0) {
    memset(local_8670,0,0x200);
    goto LAB_7ff6ce737075;
  }
  iVar10 = (uVar13 * 2 + 4 & 8) + uVar13;
  iVar10 = iVar10 * (2 - iVar10 * uVar13);
  iVar10 = iVar10 * (2 - iVar10 * uVar13);
  iVar11 = -(iVar10 * (2 - iVar10 * uVar13));
  FUN_7ff6ce73b0c0(&local_8678,param_4);
  iVar10 = param_2[1];
  if (iVar10 <= param_4[1]) {
    if (iVar10 < param_4[1]) {
LAB_7ff6ce736c8a:
      if (param_2 != local_8050) {
        local_8050[0] = *param_2;
        local_8050[1] = iVar10;
        memmove(local_8048,param_2 + 2,0x200);
      }
      goto LAB_7ff6ce736cd2;
    }
    iVar1 = (iVar10 + 0x1f >> 5) + -1;
    lVar6 = (longlong)iVar1;
    if (-1 < iVar1) {
      puVar3 = (uint *)(param_2 + lVar6 + 2);
      do {
        uVar12 = (ulonglong)*(uint *)(((longlong)param_4 - (longlong)param_2) + (longlong)puVar3);
        if (uVar12 != *puVar3) {
          iVar1 = 1;
          if ((longlong)(uVar12 - *puVar3) < 0) {
            iVar1 = -1;
          }
          if (0 < iVar1) goto LAB_7ff6ce736c8a;
          break;
        }
        puVar3 = puVar3 + -1;
        lVar6 = lVar6 + -1;
      } while (-1 < lVar6);
    }
  }
  FUN_7ff6ce7374c0(param_2,param_4,(int *)0x0,local_8050);
LAB_7ff6ce736cd2:
  local_8468[0] = 1;
  local_8468[1] = 1;
  memset(local_8460,0,0x200);
  FUN_7ff6ce737320(local_8468,local_8050,&local_8678);
  FUN_7ff6ce7374c0(local_8468,param_4,(int *)0x0,local_8050);
  uVar13 = uVar14 - 1;
  iVar10 = 1 << ((byte)uVar13 & 0x1f);
  lVar6 = (longlong)iVar10;
  piVar9 = local_8258 + lVar6 * 0x82;
  if (local_8050 != piVar9) {
    *piVar9 = local_8050[0];
    local_8258[lVar6 * 0x82 + 1] = local_8050[1];
    piVar4 = local_8258 + lVar6 * 0x82 + 2;
    lVar6 = 0x40;
    do {
      *piVar4 = *(int *)(((longlong)local_8050 - (longlong)piVar9) + (longlong)piVar4);
      piVar4[1] = *(int *)((longlong)local_8050 + (4 - (longlong)piVar9) + (longlong)piVar4);
      piVar4 = piVar4 + 2;
      lVar6 = lVar6 + -1;
    } while (lVar6 != 0);
  }
  if (0 < (int)uVar13) {
    uVar12 = (ulonglong)uVar13;
    do {
      if (piVar9 != (int *)0x0) {
        FUN_7ff6ce738330(piVar9,piVar9);
      }
      FUN_7ff6ce73b230(piVar9,param_4,iVar11);
      uVar12 = uVar12 - 1;
    } while (uVar12 != 0);
  }
  iVar1 = iVar10 + 1;
  sVar2 = (sbyte)uVar14;
  if (iVar1 < 1 << sVar2) {
    piVar9 = local_8258 + (longlong)iVar1 * 0x82;
    piVar4 = local_8258 + (longlong)iVar10 * 0x82;
    uVar12 = (ulonglong)(uint)((1 << sVar2) - iVar1);
    do {
      FUN_7ff6ce737320(piVar9,piVar4,local_8050);
      FUN_7ff6ce73b230(piVar9,param_4,iVar11);
      piVar4 = piVar4 + 0x82;
      piVar9 = piVar9 + 0x82;
      uVar12 = uVar12 - 1;
    } while (uVar12 != 0);
  }
  iVar1 = 0;
  local_86a8 = 1;
  uVar12 = 0;
  uVar13 = 0;
  iVar10 = 0;
  local_8698 = (longlong)((*(int *)(param_3 + 4) + 0x1f >> 5) + -1);
  local_86a0 = (int *)(param_3 + 8 + local_8698 * 4);
  lVar6 = local_8698;
LAB_7ff6ce736e85:
  local_86a8 = local_86a8 + -1;
  iVar7 = (int)uVar12;
  if (local_86a8 == 0) {
    if (lVar6 == -1) goto LAB_7ff6ce736f93;
    iVar10 = *local_86a0;
    lVar6 = lVar6 + -1;
    local_86a0 = local_86a0 + -1;
    local_86a8 = 0x20;
    local_8698 = lVar6;
  }
  iVar5 = -(iVar10 >> 0x1f);
  iVar10 = iVar10 * 2;
  if (iVar1 == 0) goto code_r0x7ff6ce736ec2;
  if ((iVar1 != 1) || (iVar5 != 0)) goto LAB_7ff6ce736ef3;
  FUN_7ff6ce738330(&local_8678,&local_8678);
  FUN_7ff6ce73b230(&local_8678,param_4,iVar11);
  goto LAB_7ff6ce736e77;
code_r0x7ff6ce736ec2:
  if (iVar5 != 0) {
LAB_7ff6ce736ef3:
    uVar8 = iVar7 + 1;
    uVar12 = (ulonglong)uVar8;
    uVar13 = uVar13 | iVar5 << (sVar2 - (char)uVar8 & 0x1fU);
    iVar1 = 2;
    lVar6 = local_8698;
    if (uVar8 == uVar14) {
      if (uVar14 != 0) {
        uVar12 = (ulonglong)uVar14;
        do {
          FUN_7ff6ce738330(&local_8678,&local_8678);
          FUN_7ff6ce73b230(&local_8678,param_4,iVar11);
          uVar12 = uVar12 - 1;
        } while (uVar12 != 0);
      }
      FUN_7ff6ce737320(&local_8678,&local_8678,local_8258 + (longlong)(int)uVar13 * 0x82);
      FUN_7ff6ce73b230(&local_8678,param_4,iVar11);
      uVar13 = 0;
      uVar12 = 0;
      iVar1 = 1;
LAB_7ff6ce736e77:
      lVar6 = local_8698;
    }
  }
  goto LAB_7ff6ce736e85;
LAB_7ff6ce736f93:
  if (((iVar1 == 2) && (0 < iVar7)) && (0 < iVar7)) {
    do {
      FUN_7ff6ce738330(&local_8678,&local_8678);
      FUN_7ff6ce73b230(&local_8678,param_4,iVar11);
      uVar13 = uVar13 * 2;
      if ((uVar13 & (1 << sVar2 | 1U >> 0x20 - sVar2)) != 0) {
        FUN_7ff6ce737320(&local_8678,&local_8678,local_8050);
        FUN_7ff6ce73b230(&local_8678,param_4,iVar11);
      }
      uVar12 = uVar12 - 1;
    } while (uVar12 != 0);
  }
  FUN_7ff6ce73b230(&local_8678,param_4,iVar11);
  if (&local_8678 != param_1) {
    *param_1 = local_8678;
    param_1[1] = local_8674;
    memmove(param_1 + 2,local_8670,0x200);
  }
  memset(local_8670,0,0x200);
LAB_7ff6ce737075:
  _eh_vector_destructor_iterator_(local_8258,0x208,0x40,FUN_7ff6ce7322a0);
  return;
}



// ===== sub_370B0  FUN_7ff6ce7370b0  size=303 =====

void FUN_7ff6ce7370b0(int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  undefined8 uVar2;
  
  if ((param_2 != (int *)0x0) && (param_3 != (int *)0x0)) {
    if (param_2[1] == 0) {
      iVar1 = *param_2;
      param_1[1] = 0;
      *param_1 = iVar1;
      return;
    }
    if (param_3[1] == 0) {
      iVar1 = *param_3;
      param_1[1] = 0;
      *param_1 = iVar1;
      return;
    }
    iVar1 = *param_2;
    if (((iVar1 == 1) && (param_2[1] == 1)) && (param_2[2] == 0)) {
      FUN_7ff6ce7349d0(param_1,param_3,1);
      return;
    }
    if (((*param_3 == 1) && (param_3[1] == 1)) && (param_3[2] == 0)) {
      FUN_7ff6ce7349d0(param_1,param_2,1);
      return;
    }
    if (iVar1 == *param_3) {
      FUN_7ff6ce738490(param_1,(longlong)param_2,(longlong)param_3,iVar1);
      return;
    }
    uVar2 = FUN_7ff6ce734b90((longlong)param_2,(longlong)param_3);
    if ((int)uVar2 == 0) {
      *param_1 = 1;
      param_1[1] = 1;
      memset(param_1 + 2,0,0x200);
      return;
    }
    if (0 < (int)uVar2) {
      FUN_7ff6ce7385e0(param_1,(longlong)param_2,(longlong)param_3,iVar1);
      return;
    }
    FUN_7ff6ce7385e0(param_1,(longlong)param_3,(longlong)param_2,*param_3);
  }
  return;
}



// ===== sub_371E0  FUN_7ff6ce7371e0  size=313 =====

void FUN_7ff6ce7371e0(int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  undefined8 uVar2;
  int *piVar3;
  int iVar4;
  
  if (param_3 != (int *)0x0) {
    if (param_2[1] == 0) {
      iVar1 = *param_2;
      param_1[1] = 0;
      *param_1 = iVar1;
      return;
    }
    if (param_3[1] == 0) {
      iVar1 = *param_3;
      param_1[1] = 0;
      *param_1 = -iVar1;
      return;
    }
    iVar1 = *param_3;
    if (((iVar1 == 1) && (param_3[1] == 1)) && (param_3[2] == 0)) {
      FUN_7ff6ce7349d0(param_1,param_2,1);
      return;
    }
    iVar4 = *param_2;
    if (((iVar4 == 1) && (param_2[1] == 1)) && (param_2[2] == 0)) {
      FUN_7ff6ce7349d0(param_1,param_3,-1);
      return;
    }
    if (iVar4 != iVar1) {
      FUN_7ff6ce738490(param_1,(longlong)param_2,(longlong)param_3,iVar4);
      return;
    }
    uVar2 = FUN_7ff6ce734b90((longlong)param_2,(longlong)param_3);
    if ((int)uVar2 == 0) {
      *param_1 = 1;
      param_1[1] = 1;
      memset(param_1 + 2,0,0x200);
      return;
    }
    if ((int)uVar2 < 1) {
      iVar4 = -iVar1;
      piVar3 = param_3;
    }
    else {
      piVar3 = param_2;
      param_2 = param_3;
    }
    FUN_7ff6ce7385e0(param_1,(longlong)piVar3,(longlong)param_2,iVar4);
  }
  return;
}



// ===== sub_37320  FUN_7ff6ce737320  size=407 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_7ff6ce737320(int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined1 auStack_258 [32];
  int local_238 [2];
  undefined1 local_230 [520];
  ulonglong local_28;
  
  if ((param_2 != (int *)0x0) &&
     (local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_258, param_3 != (int *)0x0)) {
    iVar1 = param_2[1];
    if (iVar1 == 0) {
      iVar1 = *param_2;
      param_1[1] = 0;
      *param_1 = iVar1;
    }
    else {
      iVar2 = param_3[1];
      if (iVar2 == 0) {
        iVar1 = *param_3;
        param_1[1] = 0;
        *param_1 = iVar1;
      }
      else if ((((*param_2 == 1) && (iVar1 == 1)) && (param_2[2] == 0)) ||
              (((*param_3 == 1 && (iVar2 == 1)) && (param_3[2] == 0)))) {
        *param_1 = 1;
        param_1[1] = 1;
        memset(param_1 + 2,0,0x200);
      }
      else if (iVar1 == 1) {
        FUN_7ff6ce7349d0(param_1,param_3,*param_2);
      }
      else if (iVar2 == 1) {
        FUN_7ff6ce7349d0(param_1,param_2,*param_3);
      }
      else {
        local_238[0] = 1;
        local_238[1] = 1;
        memset(local_230,0,0x200);
        if ((param_2 == param_1) || (param_3 == param_1)) {
          piVar3 = local_238;
        }
        else {
          *param_1 = 1;
          param_1[1] = 1;
          memset(param_1 + 2,0,0x200);
          piVar3 = param_1;
        }
        FUN_7ff6ce73b7f0((longlong)param_2,(longlong)param_3,piVar3);
        *piVar3 = *param_3 * *param_2;
        if (piVar3 != param_1) {
          FUN_7ff6ce7349d0(param_1,piVar3,1);
        }
      }
    }
  }
  return;
}



// ===== sub_374C0  FUN_7ff6ce7374c0  size=2698 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Type propagation algorithm not settling */

void FUN_7ff6ce7374c0(int *param_1,int *param_2,int *param_3,int *param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  uint *puVar7;
  uint uVar8;
  longlong lVar9;
  uint *puVar10;
  int *piVar11;
  longlong lVar12;
  ulonglong uVar13;
  longlong lVar14;
  int iVar15;
  int iVar16;
  longlong lVar17;
  int *piVar18;
  uint uVar19;
  bool bVar20;
  undefined1 auStack_d58 [32];
  int local_d38;
  int local_d34;
  uint local_d30;
  int local_d2c;
  int local_d28;
  longlong local_d20;
  longlong local_d18;
  longlong local_d10;
  longlong local_d08;
  longlong local_d00;
  longlong local_cf8;
  int local_cec;
  int *local_ce8;
  int *local_ce0;
  longlong local_cd8;
  int *local_cd0;
  int *local_cc8;
  undefined8 local_cc0;
  int local_cb8;
  int local_cb4;
  uint local_cb0 [130];
  int local_aa8;
  uint local_aa4 [131];
  int local_898;
  uint local_894;
  int local_890 [130];
  int local_688;
  uint local_684 [131];
  undefined4 local_478;
  int local_474;
  uint local_470 [130];
  undefined4 local_268;
  int local_264;
  uint local_260 [130];
  ulonglong local_58;
  
  local_cc0 = 0xfffffffffffffffe;
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_d58;
  if (param_1 == (int *)0x0) {
    return;
  }
  if (param_2 == (int *)0x0) {
    return;
  }
  if ((param_3 == (int *)0x0) && (param_4 == (int *)0x0)) {
    return;
  }
  uVar8 = param_2[1];
  local_ce8 = param_1;
  local_ce0 = param_4;
  local_cd0 = param_2;
  local_cc8 = param_3;
  if (uVar8 == 0) {
    if (param_3 != (int *)0x0) {
      *param_3 = 1;
      param_3[1] = 1;
LAB_7ff6ce73767c:
      memset(param_3 + 2,0,0x200);
      param_1 = local_ce8;
    }
LAB_7ff6ce73768e:
    if (param_4 != (int *)0x0) {
      FUN_7ff6ce7349d0(param_4,param_1,1);
    }
  }
  else {
    iVar4 = param_1[1];
    if (iVar4 == 0) {
      if (param_3 != (int *)0x0) {
        *param_3 = *param_1;
        param_3[1] = 0;
      }
      if (param_4 == (int *)0x0) {
        return;
      }
      *param_4 = *param_1;
      param_4[1] = 0;
      return;
    }
    iVar3 = *param_2;
    if (((iVar3 == 1) && (uVar8 == 1)) && (param_2[2] == 0)) {
      if (param_3 != (int *)0x0) {
        *param_3 = *param_1;
        param_3[1] = 0;
      }
      if (param_4 == (int *)0x0) {
        return;
      }
      *param_4 = *param_1;
      param_4[1] = 0;
      return;
    }
    iVar15 = *param_1;
    if (((iVar15 == 1) && (iVar4 == 1)) && (param_1[2] == 0)) {
      if (param_3 != (int *)0x0) {
        *param_3 = 1;
        param_3[1] = 1;
        memset(param_3 + 2,0,0x200);
      }
      if (param_4 == (int *)0x0) {
        return;
      }
      *param_4 = 1;
      param_4[1] = 1;
    }
    else {
      if (uVar8 != 1) {
        uVar6 = FUN_7ff6ce734b90((longlong)param_1,(longlong)param_2);
        if (-1 < (int)uVar6) {
          if (param_1 != &local_cb8) {
            local_cb4 = iVar4;
            memmove(local_cb0,param_1 + 2,0x200);
          }
          if (param_2 != &local_aa8) {
            local_aa4[0] = uVar8;
            memmove((uint *)((longlong)local_aa4 + 4),param_2 + 2,0x200);
          }
          local_688 = 1;
          memset(local_684 + 1,0,0x200);
          local_478 = 1;
          local_474 = 1;
          memset(local_470,0,0x200);
          local_268 = 1;
          local_264 = 1;
          memset(local_260,0,0x200);
          local_898 = 1;
          local_894 = 1;
          memset(local_890,0,0x200);
          local_cec = iVar3 * iVar15;
          uVar8 = local_aa4[0] & 0x8000001f;
          if ((int)uVar8 < 0) {
            uVar8 = (uVar8 - 1 | 0xffffffe0) + 1;
          }
          local_cb8 = 1;
          local_aa8 = 1;
          local_684[0] = iVar4 + 0x40;
          if ((int)uVar8 < 0x1f) {
            uVar8 = 0x1f - uVar8;
            local_d30 = uVar8;
            FUN_7ff6ce737f50(&local_cb8,&local_cb8,uVar8);
            FUN_7ff6ce737f50(&local_aa8,&local_aa8,uVar8);
          }
          else {
            local_d30 = 0;
          }
          iVar15 = (local_cb4 + 0x1f >> 5) + -1;
          iVar3 = (int)(local_aa4[0] + 0x1f) >> 5;
          local_d38 = iVar3 + -1;
          iVar16 = iVar15 - local_d38;
          iVar3 = iVar3 + iVar16;
          iVar4 = 0x80;
          if (iVar3 < 0x80) {
            iVar4 = iVar3;
          }
          lVar14 = (longlong)iVar16;
          lVar12 = (longlong)(iVar4 + -1);
          if (lVar14 <= lVar12) {
            puVar10 = (uint *)((longlong)local_aa4 + lVar12 * 4 + 4U);
            lVar12 = (lVar12 - lVar14) + 1;
            do {
              *puVar10 = puVar10[-lVar14];
              puVar10 = puVar10 + -1;
              lVar12 = lVar12 + -1;
            } while (lVar12 != 0);
          }
          if (0 < iVar16) {
            memset((uint *)((longlong)local_aa4 + 4),0,lVar14 << 2);
          }
          uVar8 = local_aa4[0] + iVar16 * 0x20;
          local_aa4[0] = uVar8;
          lVar14 = (longlong)iVar15;
          lVar12 = (longlong)local_d38;
          while ((int)uVar8 <= local_cb4) {
            if ((local_cb4 <= (int)uVar8) &&
               (iVar4 = ((int)(uVar8 + 0x1f) >> 5) + -1, lVar9 = (longlong)iVar4, -1 < iVar4)) {
              do {
                uVar13 = (ulonglong)*(uint *)((longlong)local_aa4 + lVar9 * 4 + 4U);
                if (local_cb0[lVar9] != uVar13) {
                  iVar4 = 1;
                  if ((longlong)(local_cb0[lVar9] - uVar13) < 0) {
                    iVar4 = -1;
                  }
                  if (iVar4 < 0) goto LAB_7ff6ce73791a;
                  break;
                }
                lVar9 = lVar9 + -1;
              } while (-1 < lVar9);
            }
            local_684[(lVar14 - lVar12) + 1] = local_684[(lVar14 - lVar12) + 1] + 1;
            FUN_7ff6ce7371e0(&local_cb8,&local_cb8,&local_aa8);
          }
LAB_7ff6ce73791a:
          iVar4 = (int)(uVar8 + 0x1f) >> 5;
          uVar8 = iVar4 - iVar16;
          if (0 < (int)uVar8) {
            puVar10 = (uint *)((longlong)local_aa4 + 4);
            uVar13 = (ulonglong)uVar8;
            do {
              *puVar10 = puVar10[iVar16];
              puVar10 = puVar10 + 1;
              uVar13 = uVar13 - 1;
            } while (uVar13 != 0);
          }
          lVar9 = (longlong)(int)uVar8;
          if (lVar9 < iVar4) {
            memset((uint *)((longlong)local_aa4 + lVar9 * 4 + 4U),0,(iVar4 - lVar9) * 4);
          }
          local_aa4[0] = local_aa4[0] + iVar16 * -0x20;
          local_d28 = local_d38 + 1;
          if (local_d28 <= iVar15) {
            local_d10 = (lVar14 - lVar12) + -1;
            iVar3 = iVar16 + -1;
            puVar10 = local_684 + (lVar14 - lVar12);
            local_d00 = (lVar12 - lVar14) * 4;
            local_d08 = local_d00 + 4;
            local_d34 = iVar16 * 0x20 + local_aa4[0] + -0x20;
            local_d00 = local_d00 + -0x20c;
            local_d2c = -local_aa4[0];
            lVar12 = lVar12 * 4;
            lVar9 = lVar12 - (longlong)local_684;
            lVar14 = (longlong)local_cb0 + lVar9;
            local_cd8 = (longlong)local_cb0 + lVar9 + -8;
            lVar9 = (longlong)local_cb0 + lVar9 + -4;
            iVar4 = local_d38;
            local_d20 = lVar12;
            local_d18 = lVar9;
            local_cf8 = lVar14;
            do {
              lVar17 = local_d10;
              iVar15 = local_d34;
              if (local_d28 + iVar3 <= local_cb4 + 0x1f >> 5) {
                uVar8 = *(uint *)(lVar14 + (longlong)puVar10);
                uVar1 = *(uint *)((longlong)local_aa4 + lVar12 + 4U);
                if (uVar8 == uVar1) {
                  uVar5 = 0xffffffff;
                  *puVar10 = 0xffffffff;
                }
                else {
                  uVar5 = (uint)(CONCAT44(uVar8,*(undefined4 *)(lVar9 + (longlong)puVar10)) /
                                (ulonglong)uVar1);
                  *puVar10 = uVar5;
                }
                *puVar10 = uVar5 + 1;
                do {
                  do {
                    uVar5 = *puVar10;
                    uVar19 = uVar5 - 1;
                    *puVar10 = uVar19;
                    local_478 = 1;
                    memset(local_470,0,0x200);
                    if (iVar4 + -1 < 0) {
                      local_470[0] = 0;
                    }
                    else {
                      local_470[0] = *(uint *)((longlong)local_aa4 + local_d20);
                    }
                    local_474 = 0;
                    puVar7 = &DAT_7ff6ce75e360;
                    do {
                      if ((*puVar7 & uVar1) != 0) break;
                      local_474 = local_474 + 1;
                      puVar7 = puVar7 + 1;
                    } while ((longlong)puVar7 < 0x7ff6ce75e3e0);
                    local_474 = 0x40 - local_474;
                    local_470[1] = uVar1;
                    FUN_7ff6ce73b710(&local_478,uVar19);
                    uVar2 = local_aa4[0];
                    if (iVar4 + -1 + iVar3 < 0) {
                      local_260[0] = 0;
                    }
                    else {
                      local_260[0] = *(uint *)(local_cd8 + (longlong)puVar10);
                    }
                    if (local_d38 + iVar3 < 0) {
                      local_260[1] = 0;
                    }
                    else {
                      local_260[1] = *(undefined4 *)(local_d18 + (longlong)puVar10);
                    }
                    local_260[2] = uVar8;
                    iVar15 = 0;
                    puVar7 = &DAT_7ff6ce75e360;
                    do {
                      if ((*puVar7 & uVar8) != 0) break;
                      iVar15 = iVar15 + 1;
                      puVar7 = puVar7 + 1;
                    } while ((longlong)puVar7 < 0x7ff6ce75e3e0);
                    local_264 = -iVar15 + 0x60;
                    if (local_474 < local_264) goto LAB_7ff6ce737bcf;
                  } while (local_264 < local_474);
                  iVar15 = (-iVar15 + 0x7f >> 5) + -1;
                  bVar20 = iVar15 < 0;
                  lVar12 = (longlong)iVar15;
                  while( true ) {
                    if (bVar20) goto LAB_7ff6ce737bcf;
                    if ((ulonglong)local_470[lVar12] != (ulonglong)local_260[lVar12]) break;
                    lVar12 = lVar12 + -1;
                    bVar20 = lVar12 < 0;
                  }
                  iVar15 = 1;
                  if ((longlong)((ulonglong)local_470[lVar12] - (ulonglong)local_260[lVar12]) < 0) {
                    iVar15 = -1;
                  }
                } while (0 < iVar15);
LAB_7ff6ce737bcf:
                local_898 = local_aa8;
                local_894 = local_aa4[0];
                memmove(local_890,(uint *)((longlong)local_aa4 + 4),0x200);
                FUN_7ff6ce73b710(&local_898,uVar19);
                lVar17 = local_d10;
                iVar4 = iVar3 + ((int)(local_894 + 0x1f) >> 5);
                iVar15 = 0x80;
                if (iVar4 < 0x80) {
                  iVar15 = iVar4;
                }
                lVar12 = (longlong)(iVar15 + -1);
                if (local_d10 <= lVar12) {
                  piVar11 = local_890 + lVar12;
                  lVar12 = (lVar12 - local_d10) + 1;
                  do {
                    *piVar11 = *(int *)((longlong)piVar11 + local_d08);
                    piVar11 = piVar11 + -1;
                    lVar12 = lVar12 + -1;
                  } while (lVar12 != 0);
                }
                if (0 < local_d10) {
                  memset(local_890,0,local_d10 << 2);
                }
                iVar15 = local_d34;
                local_894 = local_894 + local_d2c + local_d34;
                FUN_7ff6ce7371e0(&local_cb8,&local_cb8,&local_898);
                if ((local_cb4 != 0) && (local_cb8 == -1)) {
                  iVar16 = ((int)(uVar2 + 0x1f) >> 5) + iVar3;
                  iVar4 = 0x80;
                  if (iVar16 < 0x80) {
                    iVar4 = iVar16;
                  }
                  lVar12 = (longlong)(iVar4 + -1);
                  if (lVar17 <= lVar12) {
                    piVar11 = local_890 + lVar12;
                    lVar12 = (lVar12 - lVar17) + 1;
                    do {
                      *piVar11 = *(int *)((longlong)piVar11 + local_d00);
                      piVar11 = piVar11 + -1;
                      lVar12 = lVar12 + -1;
                    } while (lVar12 != 0);
                  }
                  if (0 < lVar17) {
                    memset(local_890,0,lVar17 << 2);
                  }
                  local_894 = iVar15;
                  if (iVar15 == 0) {
                    local_cb8 = local_898;
                    local_cb4 = 0;
                  }
                  else if (local_898 == 1) {
                    if ((iVar15 != 1) || (local_890[0] != 0)) {
LAB_7ff6ce737d73:
                      iVar4 = local_898;
                      uVar6 = FUN_7ff6ce734b90((longlong)&local_cb8,(longlong)&local_898);
                      if ((int)uVar6 == 0) {
                        local_cb8 = 1;
                        local_cb4 = 1;
                        memset(local_cb0,0,0x200);
                      }
                      else {
                        if ((int)uVar6 < 1) {
                          piVar18 = &local_cb8;
                          piVar11 = &local_898;
                        }
                        else {
                          iVar4 = -1;
                          piVar18 = &local_898;
                          piVar11 = &local_cb8;
                        }
                        FUN_7ff6ce7385e0(&local_cb8,(longlong)piVar11,(longlong)piVar18,iVar4);
                      }
                    }
                  }
                  else {
                    if (local_898 != -1) goto LAB_7ff6ce737d73;
                    FUN_7ff6ce738490(&local_cb8,(longlong)&local_cb8,(longlong)&local_898,0xffffffff
                                    );
                  }
                  *puVar10 = uVar5 - 2;
                }
                lVar12 = local_d20;
                lVar9 = local_d18;
                lVar14 = local_cf8;
                iVar4 = local_d38;
              }
              local_d34 = iVar15 + -0x20;
              iVar3 = iVar3 + -1;
              local_d08 = local_d08 + 4;
              local_d00 = local_d00 + 4;
              puVar10 = puVar10 + -1;
              local_d10 = lVar17 + -1;
            } while (local_d28 <= local_d28 + iVar3);
          }
          piVar11 = local_cc8;
          if (((local_cb8 == 1) && (local_cb4 == 1)) && (local_cb0[0] == 0)) {
            local_cb8 = 1;
          }
          else {
            local_cb8 = *local_ce8;
          }
          if ((local_cc8 != (int *)0x0) &&
             (FUN_7ff6ce734950(&local_688,(int)(local_684[0] + 0x1f) >> 5), &local_688 != piVar11))
          {
            *piVar11 = local_688 * local_cec;
            piVar11[1] = local_684[0];
            memmove(piVar11 + 2,local_684 + 1,0x200);
          }
          piVar11 = local_ce0;
          if (local_ce0 == (int *)0x0) {
            return;
          }
          FUN_7ff6ce7380c0(&local_cb8,&local_cb8,local_d30);
          iVar4 = local_cd0[1] + 0x1f >> 5;
          uVar13 = (ulonglong)iVar4;
          if (iVar4 < local_cb4 + 0x1f >> 5) {
            puVar10 = local_cb0 + uVar13;
            do {
              *puVar10 = 0;
              uVar8 = (int)uVar13 + 1;
              uVar13 = (ulonglong)uVar8;
              puVar10 = puVar10 + 1;
            } while ((int)uVar8 < local_cb4 + 0x1f >> 5);
          }
          FUN_7ff6ce734950(&local_cb8,iVar4);
          if (&local_cb8 == piVar11) {
            return;
          }
          *piVar11 = local_cb8;
          piVar11[1] = local_cb4;
          memmove(piVar11 + 2,local_cb0,0x200);
          return;
        }
        if (param_3 != (int *)0x0) {
          *param_3 = 1;
          param_3[1] = 1;
          goto LAB_7ff6ce73767c;
        }
        goto LAB_7ff6ce73768e;
      }
      if (param_3 != (int *)0x0) {
        FUN_7ff6ce7349d0(param_3,param_1,iVar3);
      }
      if (param_4 == (int *)0x0) {
        return;
      }
      *param_4 = 1;
      param_4[1] = 1;
    }
    memset(param_4 + 2,0,0x200);
  }
  return;
}



// ===== sub_37F50  FUN_7ff6ce737f50  size=356 =====

void FUN_7ff6ce737f50(int *param_1,int *param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  longlong lVar7;
  uint uVar8;
  
  if (param_3 != 0) {
    if ((int)param_3 < 0) {
      FUN_7ff6ce7380c0(param_1,param_2,-param_3);
      return;
    }
    if ((0xfff < (int)param_3) || (((*param_2 == 1 && (param_2[1] == 1)) && (param_2[2] == 0)))) {
      *param_1 = 1;
      param_1[1] = 1;
      memset(param_1 + 2,0,0x200);
      return;
    }
    iVar4 = (int)param_3 >> 5;
    if (param_1 != param_2) {
      *param_1 = 1;
      param_1[1] = 1;
      memset(param_1 + 2,0,0x200);
      *param_1 = *param_2;
      param_1[1] = param_2[1];
    }
    if (0 < iVar4) {
      FUN_7ff6ce738760((longlong)param_1,(longlong)param_2,iVar4,'\0');
    }
    uVar5 = param_3 & 0x1f;
    if (uVar5 != 0) {
      iVar2 = param_2[1] + 0x1f >> 5;
      if (0 < iVar2) {
        piVar6 = param_1 + 2;
        lVar7 = (longlong)iVar2;
        uVar8 = 0;
        do {
          uVar1 = *(uint *)(((longlong)param_2 - (longlong)param_1) + (longlong)piVar6);
          uVar3 = uVar1 >> (0x20U - (sbyte)uVar5 & 0x1f);
          lVar7 = lVar7 + -1;
          *piVar6 = (uVar1 << (sbyte)uVar5) + uVar8;
          piVar6 = piVar6 + 1;
          uVar8 = uVar3;
        } while (lVar7 != 0);
        if ((uVar3 != 0) && (iVar2 < 0x80)) {
          param_1[(longlong)iVar2 + 2] = uVar3;
        }
      }
      if ((0 < iVar4) && (param_1 == param_2)) {
        param_1[2] = 0;
      }
      param_1[1] = param_1[1] + uVar5;
    }
  }
  return;
}



// ===== sub_380C0  FUN_7ff6ce7380c0  size=490 =====

void FUN_7ff6ce7380c0(int *param_1,int *param_2,uint param_3)

{
  longlong lVar1;
  uint uVar2;
  sbyte sVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  ulonglong uVar7;
  uint *puVar8;
  uint *puVar9;
  int iVar10;
  longlong lVar11;
  longlong lVar12;
  
  if (param_3 != 0) {
    if ((int)param_3 < 0) {
      FUN_7ff6ce737f50(param_1,param_2,-param_3);
      return;
    }
    iVar10 = param_2[1];
    if (((int)param_3 < iVar10) && (((*param_2 != 1 || (iVar10 != 1)) || (param_2[2] != 0)))) {
      if (iVar10 - 1U == param_3) {
        FUN_7ff6ce734a10(param_1,(longlong)*param_2);
      }
      else {
        iVar10 = (int)param_3 >> 5;
        if (param_1 != param_2) {
          *param_1 = 1;
          param_1[1] = 1;
          memset(param_1 + 2,0,0x200);
          *param_1 = *param_2;
          param_1[1] = param_2[1];
        }
        lVar11 = (longlong)iVar10;
        if (0 < iVar10) {
          uVar5 = (param_2[1] + 0x1f >> 5) - iVar10;
          uVar7 = (ulonglong)uVar5;
          if (0 < (int)uVar5) {
            piVar4 = param_1 + 2;
            do {
              uVar7 = uVar7 - 1;
              *piVar4 = *(int *)((lVar11 * 4 - (longlong)param_1) + (longlong)param_2 +
                                (longlong)piVar4);
              piVar4 = piVar4 + 1;
            } while (uVar7 != 0);
          }
          param_1[1] = param_2[1] + iVar10 * -0x20;
        }
        uVar5 = param_3 & 0x1f;
        if (uVar5 != 0) {
          sVar3 = (sbyte)uVar5;
          iVar6 = param_2[1] + 0x1f >> 5;
          param_1[2] = (uint)param_2[lVar11 + 2] >> sVar3;
          iVar10 = 1;
          if (1 < (longlong)iVar6) {
            lVar12 = (longlong)iVar6 + -1;
            lVar1 = lVar11 * -4 - (longlong)param_2;
            puVar8 = (uint *)(param_2 + lVar11 + 3);
            do {
              puVar9 = puVar8 + 1;
              piVar4 = (int *)((longlong)param_1 + lVar1 + -8 + (longlong)puVar9);
              *piVar4 = *piVar4 + ((*(uint *)(&DAT_7ff6ce75e3e0 + (longlong)(int)uVar5 * 4) &
                                   *puVar8) << (0x20U - sVar3 & 0x1f));
              lVar12 = lVar12 + -1;
              *(uint *)((longlong)param_1 + lVar1 + -4 + (longlong)puVar9) = *puVar8 >> sVar3;
              puVar8 = puVar9;
              iVar10 = iVar6;
            } while (lVar12 != 0);
          }
          if (param_1 == param_2) {
            uVar2 = param_1[1] & 0x8000001f;
            if ((int)uVar2 < 0) {
              uVar2 = (uVar2 - 1 | 0xffffffe0) + 1;
            }
            if (uVar2 == uVar5) {
              param_1[(longlong)iVar10 + 2] = 0;
            }
          }
          param_1[1] = param_1[1] - uVar5;
        }
      }
    }
    else {
      *param_1 = 1;
      param_1[1] = 1;
      memset(param_1 + 2,0,0x200);
    }
  }
  return;
}



// ===== sub_382B0  FUN_7ff6ce7382b0  size=122 =====

void FUN_7ff6ce7382b0(int *param_1,uint param_2)

{
  int iVar1;
  ulonglong uVar2;
  
  *param_1 = 1;
  param_1[1] = 1;
  memset(param_1 + 2,0,0x200);
  iVar1 = 0x3f;
  uVar2 = 0x8000000000000000;
  do {
    if ((uVar2 & 1) != 0) break;
    iVar1 = iVar1 + -1;
    uVar2 = uVar2 >> 1;
  } while (0 < iVar1);
  param_1[2] = 1;
  param_1[3] = 0;
  param_1[1] = iVar1 + 1;
  FUN_7ff6ce737f50(param_1,param_1,param_2);
  return;
}



// ===== sub_38330  FUN_7ff6ce738330  size=347 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_7ff6ce738330(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  longlong lVar4;
  undefined1 auStack_248 [32];
  int local_228 [2];
  undefined1 local_220 [520];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_248;
  iVar1 = param_2[1];
  if (iVar1 == 0) {
    iVar1 = *param_2;
    param_1[1] = 0;
    *param_1 = iVar1;
    return;
  }
  iVar2 = *param_2;
  if (iVar2 == 1) {
    if (iVar1 != 1) goto LAB_7ff6ce7383db;
    if (param_2[2] == 0) {
      *param_1 = 1;
      param_1[1] = 1;
      memset(param_1 + 2,0,0x200);
      return;
    }
  }
  if (iVar1 == 1) {
    if (param_2 == param_1) {
      return;
    }
    *param_1 = iVar2 * iVar2;
    param_1[1] = param_2[1];
    lVar4 = 0x40;
    piVar3 = param_1 + 2;
    do {
      lVar4 = lVar4 + -1;
      *piVar3 = *(int *)(((longlong)param_2 - (longlong)param_1) + (longlong)piVar3);
      piVar3[1] = *(int *)(((longlong)param_2 - (longlong)param_1) + -4 + (longlong)(piVar3 + 2));
      piVar3 = piVar3 + 2;
    } while (lVar4 != 0);
    return;
  }
LAB_7ff6ce7383db:
  local_228[0] = 1;
  local_228[1] = 1;
  memset(local_220,0,0x200);
  if (param_2 == param_1) {
    piVar3 = local_228;
  }
  else {
    *param_1 = 1;
    param_1[1] = 1;
    memset(param_1 + 2,0,0x200);
    piVar3 = param_1;
  }
  FUN_7ff6ce73b430(param_2,piVar3);
  *piVar3 = 1;
  if (piVar3 != param_1) {
    FUN_7ff6ce7349d0(param_1,piVar3,1);
  }
  return;
}



// ===== sub_38490  FUN_7ff6ce738490  size=334 =====

void FUN_7ff6ce738490(undefined4 *param_1,longlong param_2,longlong param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  int iVar7;
  longlong lVar8;
  uint *puVar9;
  longlong lVar10;
  
  iVar1 = param_1[1];
  iVar4 = *(int *)(param_3 + 4);
  if (*(int *)(param_3 + 4) < *(int *)(param_2 + 4)) {
    iVar4 = *(int *)(param_2 + 4);
  }
  uVar6 = 0;
  iVar7 = 0;
  lVar8 = (longlong)(iVar4 + 0x1f) >> 5;
  if (0 < lVar8) {
    puVar9 = (uint *)(param_3 + 8);
    iVar7 = (int)lVar8;
    do {
      uVar2 = *puVar9;
      puVar3 = (uint *)((param_2 - param_3) + (longlong)puVar9);
      puVar9 = puVar9 + 1;
      uVar5 = uVar6 + uVar2 + (ulonglong)*puVar3;
      *(int *)((longlong)param_1 + (-4 - param_3) + (longlong)puVar9) = (int)uVar5;
      uVar6 = uVar5 >> 0x20;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    if ((uVar6 != 0) && (iVar7 < 0x80)) {
      param_1[(longlong)iVar7 + 2] = (int)(uVar5 >> 0x20);
    }
  }
  iVar4 = 0x20;
  lVar8 = (longlong)iVar7;
  param_1[1] = (iVar7 + 1) * 0x20;
  if (-1 < iVar7) {
    puVar9 = param_1 + lVar8 + 2;
    do {
      if (iVar4 != 0x20) break;
      iVar4 = 0;
      puVar3 = &DAT_7ff6ce75e360;
      do {
        if ((*puVar3 & *puVar9) != 0) break;
        puVar3 = puVar3 + 1;
        iVar4 = iVar4 + 1;
      } while ((longlong)puVar3 < 0x7ff6ce75e3e0);
      param_1[1] = param_1[1] - iVar4;
      puVar9 = puVar9 + -1;
      lVar8 = lVar8 + -1;
    } while (-1 < lVar8);
  }
  if (param_1[1] == 0) {
    param_1[1] = 1;
    *param_1 = 1;
  }
  lVar8 = (longlong)iVar7;
  lVar10 = (longlong)(iVar1 + 0x1f >> 5);
  *param_1 = param_4;
  if (lVar8 < lVar10) {
    memset(param_1 + lVar8 + 2,0,(lVar10 - lVar8) * 4);
  }
  return;
}



// ===== sub_385E0  FUN_7ff6ce7385e0  size=373 =====

void FUN_7ff6ce7385e0(undefined4 *param_1,longlong param_2,longlong param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  longlong lVar5;
  undefined4 *puVar6;
  ulonglong uVar7;
  int iVar8;
  uint *puVar9;
  longlong lVar10;
  
  iVar4 = *(int *)(param_2 + 4);
  iVar1 = param_1[1];
  lVar10 = (longlong)(*(int *)(param_3 + 4) + 0x1f) >> 5;
  iVar8 = 0;
  uVar7 = 0;
  if (0 < lVar10) {
    puVar9 = (uint *)(param_3 + 8);
    iVar8 = (int)lVar10;
    do {
      puVar3 = (uint *)((param_2 - param_3) + (longlong)puVar9);
      uVar2 = *puVar9;
      puVar9 = puVar9 + 1;
      lVar5 = ((ulonglong)*puVar3 - (ulonglong)uVar2) - uVar7;
      *(int *)((longlong)param_1 + (-4 - param_3) + (longlong)puVar9) = (int)lVar5;
      uVar7 = (ulonglong)((uint)((ulonglong)lVar5 >> 0x20) & 1);
      lVar10 = lVar10 + -1;
    } while (lVar10 != 0);
  }
  lVar5 = (longlong)(iVar4 + 0x1f >> 5);
  lVar10 = (longlong)iVar8;
  if (lVar10 < lVar5) {
    lVar5 = lVar5 - lVar10;
    iVar8 = iVar8 + (int)lVar5;
    puVar6 = param_1 + lVar10 + 2;
    do {
      lVar10 = *(uint *)((param_2 - (longlong)param_1) + (longlong)puVar6) - uVar7;
      *puVar6 = (int)lVar10;
      uVar7 = lVar10 >> 0x20;
      lVar5 = lVar5 + -1;
      puVar6 = puVar6 + 1;
    } while (lVar5 != 0);
  }
  lVar5 = (longlong)(iVar1 + 0x1f >> 5);
  lVar10 = (longlong)iVar8;
  if (lVar10 < lVar5) {
    memset(param_1 + lVar10 + 2,0,(lVar5 - lVar10) * 4);
  }
  *param_1 = param_4;
  iVar4 = 0x20;
  param_1[1] = iVar8 << 5;
  lVar10 = (longlong)(iVar8 + -1);
  if (-1 < iVar8 + -1) {
    puVar9 = param_1 + lVar10 + 2;
    do {
      if (iVar4 != 0x20) break;
      iVar4 = 0;
      puVar3 = &DAT_7ff6ce75e360;
      do {
        if ((*puVar3 & *puVar9) != 0) break;
        puVar3 = puVar3 + 1;
        iVar4 = iVar4 + 1;
      } while ((longlong)puVar3 < 0x7ff6ce75e3e0);
      param_1[1] = param_1[1] - iVar4;
      puVar9 = puVar9 + -1;
      lVar10 = lVar10 + -1;
    } while (-1 < lVar10);
  }
  if (param_1[1] == 0) {
    param_1[1] = 1;
    *param_1 = 1;
  }
  return;
}



// ===== sub_38760  FUN_7ff6ce738760  size=169 =====

void FUN_7ff6ce738760(longlong param_1,longlong param_2,int param_3,char param_4)

{
  int iVar1;
  undefined4 *puVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  int iVar6;
  
  lVar5 = (longlong)param_3;
  iVar6 = (*(int *)(param_2 + 4) + 0x1f >> 5) + param_3;
  iVar1 = 0x80;
  if (iVar6 < 0x80) {
    iVar1 = iVar6;
  }
  lVar3 = (longlong)(iVar1 + -1);
  if (lVar5 <= lVar3) {
    lVar4 = (lVar3 - lVar5) + 1;
    puVar2 = (undefined4 *)(param_1 + 8 + lVar3 * 4);
    do {
      lVar4 = lVar4 + -1;
      *puVar2 = *(undefined4 *)(((param_2 + lVar5 * -4) - param_1) + (longlong)puVar2);
      puVar2 = puVar2 + -1;
    } while (lVar4 != 0);
  }
  if (((param_1 != param_2) || (param_4 != '\0')) && (0 < param_3)) {
    memset((void *)(param_1 + 8),0,lVar5 << 2);
  }
  *(int *)(param_1 + 4) = param_3 * 0x20 + *(int *)(param_2 + 4);
  return;
}



// ===== sub_38810  FUN_7ff6ce738810  size=50 =====

undefined8 * FUN_7ff6ce738810(undefined8 *param_1)

{
  *param_1 = CryptoMode::vftable;
  if ((longlong *)param_1[1] != (longlong *)0x0) {
    FUN_7ff6ce734890((longlong *)param_1[1]);
    param_1[1] = 0;
  }
  return param_1;
}



// ===== sub_38850  FUN_7ff6ce738850  size=116 =====

undefined8 FUN_7ff6ce738850(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  
  lVar1 = *(longlong *)ThreadLocalStoragePointer;
  puVar2 = ThreadLocalStoragePointer;
  if (*(longlong *)(lVar1 + 8) == 0) {
    puVar2 = malloc(0x1e0);
    puVar2[3] = Ctr::vftable;
    puVar2[4] = 0;
    puVar2[5] = 0xffffffffffffffff;
    *(undefined4 *)(puVar2 + 0xf) = 0;
    *(undefined1 *)((longlong)puVar2 + 0x7c) = 0;
    puVar2[0xe] = Aes128::vftable;
    *(undefined8 **)(lVar1 + 8) = puVar2;
    *puVar2 = 0;
    puVar2[1] = 0;
    *(undefined4 *)(puVar2 + 2) = 0;
  }
  return CONCAT71((int7)((ulonglong)puVar2 >> 8),1);
}



// ===== sub_388D0  FUN_7ff6ce7388d0  size=150 =====

bool FUN_7ff6ce7388d0(void *param_1,int param_2)

{
  longlong lVar1;
  char cVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  bool bVar5;
  int local_res10 [2];
  
  local_res10[0] = param_2;
  memset(param_1,0,(longlong)param_2);
  lVar1 = *(longlong *)ThreadLocalStoragePointer;
  if (*(longlong *)(lVar1 + 8) == 0) {
    uVar3 = FUN_7ff6ce738850();
    if ((char)uVar3 != '\0') {
      uVar4 = FUN_7ff6ce738970(*(undefined8 **)(lVar1 + 8));
      if ((char)uVar4 != '\0') goto LAB_7ff6ce73892a;
    }
    bVar5 = false;
  }
  else {
LAB_7ff6ce73892a:
    cVar2 = (**(code **)(*(longlong *)(*(longlong *)(lVar1 + 8) + 0x18) + 0x10))
                      (*(longlong *)(lVar1 + 8) + 0x18,param_1,param_2,param_1,local_res10);
    bVar5 = cVar2 != '\0';
  }
  return bVar5;
}



// ===== sub_38970  FUN_7ff6ce738970  size=171 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce738970(undefined8 *param_1)

{
  int iVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  longlong lVar4;
  undefined1 auStack_d8 [32];
  undefined4 local_b8;
  undefined8 *local_b0;
  undefined4 local_a8;
  byte local_98 [128];
  ulonglong local_18;
  
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_d8;
  lVar4 = 0;
  do {
    iVar1 = rand();
    local_98[lVar4] = (byte)iVar1;
    lVar4 = lVar4 + 1;
  } while (lVar4 < 0x80);
  uVar2 = FUN_7ff6ce738a20(param_1,local_98);
  if ((char)uVar2 != '\0') {
    local_a8 = 0x14;
    local_b8 = 0x14;
    local_b0 = param_1;
    uVar3 = (**(code **)(param_1[3] + 8))(param_1 + 3,param_1 + 0xe,0,param_1);
    uVar2 = CONCAT71((int7)((ulonglong)uVar3 >> 8),(char)uVar3 != '\0');
  }
  return uVar2;
}



// ===== sub_38A20  FUN_7ff6ce738a20  size=173 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce738a20(undefined8 *param_1,void *param_2)

{
  ulonglong uVar1;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined4 local_b8;
  undefined1 local_b4 [140];
  int local_28 [2];
  undefined1 local_20 [16];
  ulonglong local_10;
  
  local_10 = DAT_7ff6ce7a41c0 ^ (ulonglong)local_28;
  local_28[0] = 0x14;
  local_c8 = *param_1;
  local_c0 = param_1[1];
  local_b8 = *(undefined4 *)(param_1 + 2);
  memmove(local_b4,param_2,0x80);
  uVar1 = FUN_7ff6ce734430(local_20,(uint *)&local_c8,0x94,(longlong)param_1,local_28);
  memset(&local_c8,0,0x94);
  return uVar1 & 0xff;
}



// ===== sub_38AD0  FUN_7ff6ce738ad0  size=20 =====

undefined8 * FUN_7ff6ce738ad0(undefined8 *param_1)

{
  *param_1 = CryptoEncoder::vftable;
  param_1[1] = 0;
  return param_1;
}



// ===== sub_38AF0  FUN_7ff6ce738af0  size=227 =====

void FUN_7ff6ce738af0(longlong param_1,int param_2,uint *param_3,int param_4)

{
  byte bVar1;
  byte bVar2;
  uint *puVar3;
  uint uVar4;
  longlong lVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  lVar5 = (longlong)param_2;
  if (lVar5 < param_4) {
    memset((void *)(lVar5 + (longlong)param_3),0,param_4 - lVar5);
  }
  iVar7 = 0;
  iVar8 = 0;
  if (0 < param_2) {
    puVar3 = param_3;
    do {
      uVar4 = 0;
      uVar6 = 0;
      lVar5 = 0;
      bVar2 = 0x18;
      do {
        if (param_2 <= (int)(uVar6 + iVar8)) break;
        uVar6 = uVar6 + 1;
        lVar5 = lVar5 + 1;
        bVar1 = bVar2 & 0x1f;
        bVar2 = bVar2 - 8;
        uVar4 = uVar4 | (uint)*(byte *)((longlong)puVar3 +
                                       lVar5 + (param_1 - (longlong)param_3) + -1) << bVar1;
      } while (uVar6 < 4);
      iVar8 = iVar8 + 4;
      *puVar3 = uVar4;
      puVar3 = puVar3 + 1;
    } while (iVar8 < param_2);
  }
  iVar8 = param_4 + -4;
  if (0 < iVar8) {
    puVar3 = (uint *)((longlong)iVar8 + (longlong)param_3);
    do {
      uVar4 = *param_3;
      iVar7 = iVar7 + 4;
      *param_3 = *puVar3;
      iVar8 = iVar8 + -4;
      *puVar3 = uVar4;
      puVar3 = puVar3 + -1;
      param_3 = param_3 + 1;
    } while (iVar7 < iVar8);
  }
  return;
}



// ===== sub_38BE0  FUN_7ff6ce738be0  size=212 =====

void FUN_7ff6ce738be0(longlong param_1,int param_2,undefined4 *param_3,int param_4)

{
  uint uVar1;
  undefined4 uVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  undefined4 *puVar6;
  longlong lVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 0;
  iVar8 = 0;
  if (0 < param_4) {
    puVar6 = param_3;
    do {
      uVar1 = *(uint *)((param_1 - (longlong)param_3) + (longlong)puVar6);
      uVar5 = 0;
      bVar4 = 0x18;
      lVar7 = 0;
      do {
        if (param_2 <= (int)(uVar5 + iVar8)) break;
        uVar5 = uVar5 + 1;
        bVar3 = bVar4 & 0x1f;
        bVar4 = bVar4 - 8;
        *(char *)((longlong)puVar6 + lVar7) = (char)(uVar1 >> bVar3);
        lVar7 = lVar7 + 1;
      } while (uVar5 < 4);
      iVar8 = iVar8 + 4;
      puVar6 = puVar6 + 1;
    } while (iVar8 < param_4);
  }
  iVar8 = param_4 + -4;
  if (0 < iVar8) {
    puVar6 = (undefined4 *)((longlong)iVar8 + (longlong)param_3);
    do {
      uVar2 = *param_3;
      iVar9 = iVar9 + 4;
      *param_3 = *puVar6;
      iVar8 = iVar8 + -4;
      *puVar6 = uVar2;
      puVar6 = puVar6 + -1;
      param_3 = param_3 + 1;
    } while (iVar9 < iVar8);
  }
  return;
}



// ===== sub_38CC0  FUN_7ff6ce738cc0  size=45 =====

void FUN_7ff6ce738cc0(longlong param_1,void *param_2,int param_3,undefined1 *param_4,int *param_5,
                     undefined *param_6,undefined4 param_7)

{
  FUN_7ff6ce738e20(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
  return;
}



// ===== sub_38CF0  FUN_7ff6ce738cf0  size=24 =====

void FUN_7ff6ce738cf0(longlong param_1,longlong param_2,int param_3,void *param_4,int *param_5)

{
  FUN_7ff6ce739090(param_1,param_2,param_3,param_4,param_5);
  return;
}



// ===== sub_38D10  FUN_7ff6ce738d10  size=112 =====

undefined8 * FUN_7ff6ce738d10(undefined8 *param_1)

{
  memset(param_1 + 0xe,0,0x100);
  *(undefined4 *)(param_1 + 0x2e) = 0;
  *(undefined8 *)((longlong)param_1 + 0x24) = 0;
  *(undefined8 *)((longlong)param_1 + 0x2c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x34) = 0;
  *(undefined8 *)((longlong)param_1 + 0x3c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x44) = 0;
  *(undefined8 *)((longlong)param_1 + 0x4c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x54) = 0;
  *(undefined8 *)((longlong)param_1 + 0x5c) = 0;
  *(undefined4 *)(param_1 + 4) = 0;
  param_1[0xd] = 0;
  param_1[2] = Ripemd128::vftable;
  param_1[1] = 0;
  *param_1 = CryptoEncoder::vftable;
  return param_1;
}



// ===== sub_38D80  FUN_7ff6ce738d80  size=158 =====

bool FUN_7ff6ce738d80(longlong param_1,int param_2)

{
  longlong *plVar1;
  int iVar2;
  uint uVar3;
  
  plVar1 = (longlong *)(param_1 + 0x10);
  uVar3 = (param_2 + 7 >> 3) + 3U & 0xfffffffc;
  iVar2 = (**(code **)(*plVar1 + 8))(plVar1);
  if (iVar2 * 2 + 2 <= (int)uVar3) {
    *(uint *)(param_1 + 0xc) = uVar3;
    *(uint *)(param_1 + 8) = uVar3 + iVar2 * -2 + -2;
    iVar2 = (**(code **)(*plVar1 + 8))(plVar1);
    uVar3 = (uVar3 - iVar2) - 1;
    *(uint *)(param_1 + 0x170) = uVar3;
    if ((uVar3 < 0x101) && (plVar1 != (longlong *)0x0)) {
      *(longlong **)(param_1 + 0x68) = plVar1;
      uVar3 = (**(code **)(*plVar1 + 8))(plVar1);
      *(uint *)(param_1 + 0x20) = uVar3;
      return uVar3 < 0x41;
    }
  }
  return false;
}



// ===== sub_38E20  FUN_7ff6ce738e20  size=623 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce738e20(longlong param_1,void *param_2,int param_3,undefined1 *param_4,
                          int *param_5,undefined *param_6,undefined4 param_7)

{
  undefined1 *puVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  byte *pbVar8;
  int iVar9;
  byte *pbVar10;
  byte *pbVar11;
  undefined1 auStackY_b8 [32];
  byte local_68 [16];
  ulonglong local_58;
  
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_b8;
  if ((((param_2 == (void *)0x0) || (*(int *)(param_1 + 8) < param_3)) ||
      (param_4 == (undefined1 *)0x0)) ||
     ((param_5 == (int *)0x0 || (iVar9 = *(int *)(param_1 + 0xc), *param_5 < iVar9)))) {
    uVar7 = (ulonglong)param_2 & 0xffffffffffffff00;
  }
  else {
    iVar3 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
    puVar1 = param_4 + 1;
    iVar4 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
    pbVar8 = (byte *)(param_1 + 0x70);
    puVar5 = puVar1 + iVar4;
    iVar4 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
    pbVar10 = pbVar8 + iVar4;
    pbVar11 = pbVar10 + ((iVar9 - (iVar3 * 2 + 2)) - param_3);
    (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
    if (param_6 == (undefined *)0x0) {
      param_7 = 0x10;
      param_6 = &DAT_7ff6ce7b7688;
    }
    (**(code **)(*(longlong *)(param_1 + 0x10) + 0x10))(param_1 + 0x10,param_6,param_7,pbVar8);
    if (pbVar10 < pbVar11) {
      memset(pbVar10,0,(longlong)pbVar11 - (longlong)pbVar10);
    }
    *pbVar11 = 1;
    memmove(pbVar11 + 1,param_2,(longlong)param_3);
    FUN_7ff6ce7388d0(local_68,0x10);
    FUN_7ff6ce73cd20((uint *)(param_1 + 0x20),local_68,0x10,puVar5,*(int *)(param_1 + 0x170));
    iVar9 = 0;
    iVar3 = 0;
    if (0 < *(int *)(param_1 + 0x170)) {
      do {
        iVar3 = iVar3 + 1;
        pbVar10 = pbVar8 + 1;
        pbVar10[(longlong)(puVar5 + (-0x71 - param_1))] =
             pbVar10[(longlong)(puVar5 + (-0x71 - param_1))] ^ *pbVar8;
        *pbVar8 = 0;
        pbVar8 = pbVar10;
      } while (iVar3 < *(int *)(param_1 + 0x170));
    }
    iVar3 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
    FUN_7ff6ce73cd20((uint *)(param_1 + 0x20),puVar5,*(int *)(param_1 + 0x170),puVar1,iVar3);
    iVar3 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
    if (0 < iVar3) {
      pbVar8 = local_68;
      do {
        bVar2 = *pbVar8;
        *pbVar8 = 0;
        pbVar8[(longlong)puVar1 - (longlong)local_68] =
             pbVar8[(longlong)puVar1 - (longlong)local_68] ^ bVar2;
        iVar9 = iVar9 + 1;
        pbVar8 = pbVar8 + 1;
        iVar3 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
      } while (iVar9 < iVar3);
    }
    *param_4 = 0;
    iVar9 = *(int *)(param_1 + 0xc);
    *param_5 = iVar9;
    uVar6 = FUN_7ff6ce738af0((longlong)param_4,iVar9,(uint *)param_4,iVar9);
    uVar7 = CONCAT71((int7)((ulonglong)uVar6 >> 8),1);
  }
  return uVar7;
}



// ===== sub_39090  FUN_7ff6ce739090  size=525 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce739090(longlong param_1,longlong param_2,int param_3,void *param_4,int *param_5)

{
  char cVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  byte *pbVar5;
  longlong lVar6;
  void *pvVar7;
  char *pcVar8;
  longlong lVar9;
  longlong lVar10;
  int iVar11;
  undefined1 auStackY_98 [32];
  byte local_68 [16];
  ulonglong local_58;
  
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_98;
  uVar4 = local_58;
  if ((((param_2 == 0) || (param_3 != *(int *)(param_1 + 0xc))) || (param_4 == (void *)0x0)) ||
     ((param_5 == (int *)0x0 ||
      (uVar4 = (ulonglong)*(uint *)(param_1 + 8), *param_5 < (int)*(uint *)(param_1 + 8))))) {
    uVar4 = uVar4 & 0xffffffffffffff00;
  }
  else {
    FUN_7ff6ce738be0(param_2,param_3,(undefined4 *)param_2,param_3);
    iVar2 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
    pvVar7 = (void *)((longlong)iVar2 + param_2 + 1);
    FUN_7ff6ce73cd20((uint *)(param_1 + 0x20),pvVar7,*(int *)(param_1 + 0x170),local_68,0x10);
    iVar2 = 0;
    lVar6 = (param_2 + 1) - (longlong)local_68;
    lVar9 = 0;
    do {
      pbVar5 = local_68 + lVar9;
      lVar10 = lVar9 + 4;
      *pbVar5 = *pbVar5 ^ pbVar5[lVar6];
      local_68[lVar9 + 1] = local_68[lVar9 + 1] ^ pbVar5[lVar6 + 1];
      local_68[lVar9 + 2] = local_68[lVar9 + 2] ^ pbVar5[lVar6 + 2];
      local_68[lVar9 + 3] = local_68[lVar9 + 3] ^ pbVar5[lVar6 + 3];
      lVar9 = lVar10;
    } while (lVar10 < 0x10);
    FUN_7ff6ce73cd20((uint *)(param_1 + 0x20),local_68,0x10,(undefined1 *)(param_1 + 0x70),
                     *(int *)(param_1 + 0x170));
    iVar11 = 0;
    if (0 < *(int *)(param_1 + 0x170)) {
      pbVar5 = (byte *)(param_1 + 0x70);
      do {
        iVar11 = iVar11 + 1;
        *pbVar5 = *pbVar5 ^ pbVar5[(longlong)pvVar7 + (-0x70 - param_1)];
        pbVar5 = pbVar5 + 1;
      } while (iVar11 < *(int *)(param_1 + 0x170));
    }
    uVar4 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
    pcVar8 = (char *)((longlong)(int)uVar4 + 0x70 + param_1);
    cVar1 = *pcVar8;
    for (; (cVar1 == '\0' &&
           (uVar4 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10),
           iVar2 < *(int *)(param_1 + 0x170) - (int)uVar4)); iVar2 = iVar2 + 1) {
      pcVar8 = pcVar8 + 1;
      cVar1 = *pcVar8;
    }
    if ((*pcVar8 == '\x01') &&
       (uVar4 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10),
       iVar2 < *(int *)(param_1 + 0x170) - (int)uVar4)) {
      iVar11 = *(int *)(param_1 + 0xc);
      iVar3 = (**(code **)(*(longlong *)(param_1 + 0x10) + 8))(param_1 + 0x10);
      iVar2 = (iVar11 - (iVar3 * 2 + 2)) - iVar2;
      *param_5 = iVar2;
      memmove(param_4,pcVar8 + 1,(longlong)iVar2);
      pvVar7 = memset((void *)(param_1 + 0x70),0,(longlong)*(int *)(param_1 + 0x170));
      uVar4 = CONCAT71((int7)((ulonglong)pvVar7 >> 8),1);
    }
    else {
      uVar4 = uVar4 & 0xffffffffffffff00;
    }
  }
  return uVar4;
}



// ===== sub_392A0  FUN_7ff6ce7392a0  size=589 =====

void FUN_7ff6ce7392a0(void *param_1,void *param_2,int param_3)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  byte *pbVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  memmove(param_1,param_2,(longlong)param_3);
  puVar2 = &DAT_7ff6ce75ded8;
  pbVar4 = (byte *)((longlong)param_1 + 0xd);
  do {
    uVar7 = *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)(*(uint *)(pbVar4 + -1) & 0xff) * 8) &
            0xff000000 ^ *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[2] * 8) & 0xff0000 ^
            *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[1] * 8) & 0xff00 ^
            (uint)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)*pbVar4 * 8] ^ *(uint *)(pbVar4 + -0xd) ^
            puVar2[-2];
    *(uint *)(pbVar4 + 3) = uVar7;
    uVar5 = *(uint *)(pbVar4 + -9) ^ uVar7;
    *(uint *)(pbVar4 + 7) = uVar5;
    uVar6 = *(uint *)(pbVar4 + -5) ^ uVar5;
    *(uint *)(pbVar4 + 0xb) = uVar6;
    uVar1 = uVar6 ^ *(uint *)(pbVar4 + -1);
    *(uint *)(pbVar4 + 0xf) = uVar1;
    uVar7 = *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)(uVar1 & 0xff) * 8) & 0xff000000 ^
            *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[0x12] * 8) & 0xff0000 ^
            (uint)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x10] * 8] ^
            *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[0x11] * 8) & 0xff00 ^ *puVar2 ^ uVar7;
    *(uint *)(pbVar4 + 0x13) = uVar7;
    uVar5 = uVar7 ^ uVar5;
    *(uint *)(pbVar4 + 0x17) = uVar5;
    uVar6 = uVar5 ^ uVar6;
    *(uint *)(pbVar4 + 0x1b) = uVar6;
    uVar1 = uVar6 ^ uVar1;
    *(uint *)(pbVar4 + 0x1f) = uVar1;
    uVar7 = *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)(uVar1 & 0xff) * 8) & 0xff000000 ^
            *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[0x22] * 8) & 0xff0000 ^
            (uint)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x20] * 8] ^
            *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[0x21] * 8) & 0xff00 ^ puVar2[2] ^ uVar7;
    *(uint *)(pbVar4 + 0x23) = uVar7;
    uVar5 = uVar7 ^ uVar5;
    *(uint *)(pbVar4 + 0x27) = uVar5;
    uVar6 = uVar5 ^ uVar6;
    *(uint *)(pbVar4 + 0x2b) = uVar6;
    uVar1 = uVar6 ^ uVar1;
    *(uint *)(pbVar4 + 0x2f) = uVar1;
    puVar3 = puVar2 + 10;
    uVar7 = *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)(uVar1 & 0xff) * 8) & 0xff000000 ^
            *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[0x32] * 8) & 0xff0000 ^
            (uint)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x30] * 8] ^
            *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[0x31] * 8) & 0xff00 ^ puVar2[4] ^ uVar7;
    *(uint *)(pbVar4 + 0x33) = uVar7;
    uVar5 = uVar7 ^ uVar5;
    *(uint *)(pbVar4 + 0x37) = uVar5;
    uVar6 = uVar5 ^ uVar6;
    *(uint *)(pbVar4 + 0x3b) = uVar6;
    uVar1 = uVar6 ^ uVar1;
    *(uint *)(pbVar4 + 0x3f) = uVar1;
    uVar7 = *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)(uVar1 & 0xff) * 8) & 0xff000000 ^
            *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[0x42] * 8) & 0xff0000 ^
            (uint)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x40] * 8] ^
            *(uint *)(&DAT_7ff6ce75aed0 + (ulonglong)pbVar4[0x41] * 8) & 0xff00 ^ puVar2[6] ^ uVar7;
    uVar5 = uVar5 ^ uVar7;
    *(uint *)(pbVar4 + 0x43) = uVar7;
    uVar6 = uVar6 ^ uVar5;
    *(uint *)(pbVar4 + 0x47) = uVar5;
    *(uint *)(pbVar4 + 0x4b) = uVar6;
    *(uint *)(pbVar4 + 0x4f) = uVar1 ^ uVar6;
    puVar2 = puVar3;
    pbVar4 = pbVar4 + 0x50;
  } while ((longlong)puVar3 < 0x7ff6ce75df28);
  return;
}



// ===== sub_394F0  FUN_7ff6ce7394f0  size=462 =====

void FUN_7ff6ce7394f0(longlong param_1,longlong param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  longlong lVar3;
  byte *pbVar4;
  
  lVar3 = 0xb;
  puVar1 = (undefined4 *)(param_2 + 0xa8);
  puVar2 = (undefined4 *)(param_1 + 8);
  do {
    lVar3 = lVar3 + -1;
    puVar2[-2] = puVar1[-2];
    puVar2[-1] = puVar1[-1];
    *puVar2 = *puVar1;
    puVar2[1] = puVar1[1];
    puVar1 = puVar1 + -4;
    puVar2 = puVar2 + 4;
  } while (lVar3 != 0);
  lVar3 = 9;
  pbVar4 = (byte *)(param_1 + 2);
  do {
    *(uint *)(pbVar4 + 0xe) =
         *(uint *)(&DAT_7ff6ce75b6d0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0xe] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75ced0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x11] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75bed0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0xf] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75c6d0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x10] * 8] * 8);
    *(uint *)(pbVar4 + 0x12) =
         *(uint *)(&DAT_7ff6ce75b6d0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x12] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75ced0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x15] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75c6d0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x14] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75bed0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x13] * 8] * 8);
    *(uint *)(pbVar4 + 0x16) =
         *(uint *)(&DAT_7ff6ce75b6d0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x16] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75ced0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x19] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75c6d0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x18] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75bed0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x17] * 8] * 8);
    lVar3 = lVar3 + -1;
    *(uint *)(pbVar4 + 0x1a) =
         *(uint *)(&DAT_7ff6ce75b6d0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x1a] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75ced0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x1d] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75c6d0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x1c] * 8] * 8) ^
         *(uint *)(&DAT_7ff6ce75bed0 +
                  (ulonglong)(byte)(&DAT_7ff6ce75aed0)[(ulonglong)pbVar4[0x1b] * 8] * 8);
    pbVar4 = pbVar4 + 0x10;
  } while (lVar3 != 0);
  return;
}



// ===== sub_396C0  FUN_7ff6ce7396c0  size=1396 =====

void FUN_7ff6ce7396c0(uint *param_1,uint *param_2,uint *param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint *puVar16;
  longlong lVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  ulonglong uVar21;
  ulonglong uVar22;
  ulonglong uVar23;
  ulonglong uVar24;
  uint *puVar25;
  
  uVar19 = (ulonglong)(*param_2 ^ *param_3);
  uVar18 = (ulonglong)(param_2[1] ^ param_3[1]);
  lVar17 = 4;
  uVar23 = (ulonglong)(param_2[2] ^ param_3[2]);
  uVar24 = (ulonglong)(param_2[3] ^ param_3[3]);
  puVar16 = param_3 + 4;
  do {
    puVar25 = puVar16;
    uVar22 = *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar24 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar23 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar18 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar19 & 0xff) * 8) ^ (ulonglong)*puVar25;
    uVar21 = *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar24 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar23 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar19 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar18 & 0xff) * 8) ^ (ulonglong)puVar25[1];
    uVar20 = *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar24 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar18 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar19 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar23 & 0xff) * 8) ^ (ulonglong)puVar25[2];
    uVar24 = *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar23 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar18 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar19 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar24 & 0xff) * 8) ^ (ulonglong)puVar25[3];
    uVar19 = *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar24 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar20 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar21 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar22 & 0xff) * 8) ^ (ulonglong)puVar25[4];
    uVar18 = *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar24 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar20 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar22 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar21 & 0xff) * 8) ^ (ulonglong)puVar25[5];
    uVar23 = *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar24 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar21 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar22 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar20 & 0xff) * 8) ^ (ulonglong)puVar25[6];
    uVar24 = *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar20 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar21 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar22 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar24 & 0xff) * 8) ^ (ulonglong)puVar25[7];
    lVar17 = lVar17 + -1;
    puVar16 = puVar25 + 8;
  } while (lVar17 != 0);
  uVar22 = *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar24 >> 0x18 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar23 >> 0x10 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar18 >> 8 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar19 & 0xff) * 8) ^ (ulonglong)puVar25[8];
  uVar21 = *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar24 >> 0x10 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar23 >> 8 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar19 >> 0x18 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar18 & 0xff) * 8) ^ (ulonglong)puVar25[9];
  uVar20 = *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar24 >> 8 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar18 >> 0x18 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar19 >> 0x10 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar23 & 0xff) * 8) ^ (ulonglong)puVar25[10];
  uVar18 = *(ulonglong *)(&DAT_7ff6ce75a6d0 + (uVar23 >> 0x18 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce759ed0 + (uVar18 >> 0x10 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce7596d0 + (uVar19 >> 8 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce758ed0 + (uVar24 & 0xff) * 8) ^ (ulonglong)puVar25[0xb];
  uVar4 = *(uint *)(&DAT_7ff6ce75aed0 + (uVar22 >> 0x10 & 0xff) * 8);
  uVar5 = *(uint *)(&DAT_7ff6ce75aed0 + (uVar18 >> 8 & 0xff) * 8);
  uVar6 = *(uint *)(&DAT_7ff6ce75aed0 + (uVar21 >> 0x18 & 0xff) * 8);
  bVar1 = (&DAT_7ff6ce75aed0)[(uVar20 & 0xff) * 8];
  uVar7 = puVar25[0xe];
  uVar8 = *(uint *)(&DAT_7ff6ce75aed0 + (uVar21 >> 0x10 & 0xff) * 8);
  uVar9 = *(uint *)(&DAT_7ff6ce75aed0 + (uVar20 >> 0x18 & 0xff) * 8);
  uVar10 = *(uint *)(&DAT_7ff6ce75aed0 + (uVar22 >> 8 & 0xff) * 8);
  bVar2 = (&DAT_7ff6ce75aed0)[(uVar18 & 0xff) * 8];
  uVar11 = puVar25[0xf];
  uVar12 = *(uint *)(&DAT_7ff6ce75aed0 + (uVar20 >> 0x10 & 0xff) * 8);
  uVar13 = *(uint *)(&DAT_7ff6ce75aed0 + (uVar18 >> 0x18 & 0xff) * 8);
  uVar14 = *(uint *)(&DAT_7ff6ce75aed0 + (uVar21 >> 8 & 0xff) * 8);
  bVar3 = (&DAT_7ff6ce75aed0)[(uVar22 & 0xff) * 8];
  uVar15 = puVar25[0xc];
  param_1[1] = *(uint *)(&DAT_7ff6ce75aed0 + (uVar18 >> 0x10 & 0xff) * 8) & 0xff0000 ^
               *(uint *)(&DAT_7ff6ce75aed0 + (uVar20 >> 8 & 0xff) * 8) & 0xff00 ^
               *(uint *)(&DAT_7ff6ce75aed0 + (uVar22 >> 0x18 & 0xff) * 8) & 0xff000000 ^
               (uint)(byte)(&DAT_7ff6ce75aed0)[(uVar21 & 0xff) * 8] ^ puVar25[0xd];
  param_1[2] = uVar4 & 0xff0000 ^ uVar5 & 0xff00 ^ uVar6 & 0xff000000 ^ (uint)bVar1 ^ uVar7;
  *param_1 = uVar12 & 0xff0000 ^ uVar13 & 0xff000000 ^ uVar14 & 0xff00 ^ (uint)bVar3 ^ uVar15;
  param_1[3] = uVar8 & 0xff0000 ^ uVar9 & 0xff000000 ^ uVar10 & 0xff00 ^ (uint)bVar2 ^ uVar11;
  return;
}



// ===== sub_39C40  FUN_7ff6ce739c40  size=1396 =====

void FUN_7ff6ce739c40(uint *param_1,uint *param_2,uint *param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint *puVar16;
  longlong lVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  ulonglong uVar21;
  ulonglong uVar22;
  ulonglong uVar23;
  ulonglong uVar24;
  uint *puVar25;
  
  uVar19 = (ulonglong)(*param_2 ^ *param_3);
  uVar18 = (ulonglong)(param_2[1] ^ param_3[1]);
  lVar17 = 4;
  uVar23 = (ulonglong)(param_2[2] ^ param_3[2]);
  uVar24 = (ulonglong)(param_2[3] ^ param_3[3]);
  puVar16 = param_3 + 4;
  do {
    puVar25 = puVar16;
    uVar22 = *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar24 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar23 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar18 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar19 & 0xff) * 8) ^ (ulonglong)*puVar25;
    uVar21 = *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar24 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar23 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar19 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar18 & 0xff) * 8) ^ (ulonglong)puVar25[1];
    uVar20 = *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar24 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar18 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar19 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar23 & 0xff) * 8) ^ (ulonglong)puVar25[2];
    uVar24 = *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar23 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar18 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar19 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar24 & 0xff) * 8) ^ (ulonglong)puVar25[3];
    uVar19 = *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar24 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar20 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar21 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar22 & 0xff) * 8) ^ (ulonglong)puVar25[4];
    uVar18 = *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar24 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar20 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar22 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar21 & 0xff) * 8) ^ (ulonglong)puVar25[5];
    uVar23 = *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar24 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar21 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar22 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar20 & 0xff) * 8) ^ (ulonglong)puVar25[6];
    uVar24 = *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar20 >> 8 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar21 >> 0x10 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar22 >> 0x18 & 0xff) * 8) ^
             *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar24 & 0xff) * 8) ^ (ulonglong)puVar25[7];
    lVar17 = lVar17 + -1;
    puVar16 = puVar25 + 8;
  } while (lVar17 != 0);
  uVar22 = *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar24 >> 8 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar23 >> 0x10 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar18 >> 0x18 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar19 & 0xff) * 8) ^ (ulonglong)puVar25[8];
  uVar21 = *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar24 >> 0x10 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar23 >> 0x18 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar19 >> 8 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar18 & 0xff) * 8) ^ (ulonglong)puVar25[9];
  uVar20 = *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar24 >> 0x18 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar18 >> 8 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar19 >> 0x10 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar23 & 0xff) * 8) ^ (ulonglong)puVar25[10];
  uVar18 = *(ulonglong *)(&DAT_7ff6ce75bed0 + (uVar23 >> 8 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75c6d0 + (uVar18 >> 0x10 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75ced0 + (uVar19 >> 0x18 & 0xff) * 8) ^
           *(ulonglong *)(&DAT_7ff6ce75b6d0 + (uVar24 & 0xff) * 8) ^ (ulonglong)puVar25[0xb];
  uVar4 = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar22 >> 0x10 & 0xff) * 8);
  uVar5 = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar18 >> 0x18 & 0xff) * 8);
  uVar6 = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar21 >> 8 & 0xff) * 8);
  bVar1 = (&DAT_7ff6ce75d6d0)[(uVar20 & 0xff) * 8];
  uVar7 = puVar25[0xe];
  uVar8 = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar21 >> 0x10 & 0xff) * 8);
  uVar9 = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar20 >> 8 & 0xff) * 8);
  uVar10 = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar22 >> 0x18 & 0xff) * 8);
  bVar2 = (&DAT_7ff6ce75d6d0)[(uVar18 & 0xff) * 8];
  uVar11 = puVar25[0xf];
  uVar12 = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar20 >> 0x10 & 0xff) * 8);
  uVar13 = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar18 >> 8 & 0xff) * 8);
  uVar14 = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar21 >> 0x18 & 0xff) * 8);
  bVar3 = (&DAT_7ff6ce75d6d0)[(uVar22 & 0xff) * 8];
  uVar15 = puVar25[0xc];
  param_1[1] = *(uint *)(&DAT_7ff6ce75d6d0 + (uVar18 >> 0x10 & 0xff) * 8) & 0xff0000 ^
               *(uint *)(&DAT_7ff6ce75d6d0 + (uVar20 >> 0x18 & 0xff) * 8) & 0xff000000 ^
               *(uint *)(&DAT_7ff6ce75d6d0 + (uVar22 >> 8 & 0xff) * 8) & 0xff00 ^
               (uint)(byte)(&DAT_7ff6ce75d6d0)[(uVar21 & 0xff) * 8] ^ puVar25[0xd];
  param_1[2] = uVar4 & 0xff0000 ^ uVar5 & 0xff000000 ^ uVar6 & 0xff00 ^ (uint)bVar1 ^ uVar7;
  *param_1 = uVar12 & 0xff0000 ^ uVar13 & 0xff00 ^ uVar14 & 0xff000000 ^ (uint)bVar3 ^ uVar15;
  param_1[3] = uVar8 & 0xff0000 ^ uVar9 & 0xff00 ^ uVar10 & 0xff000000 ^ (uint)bVar2 ^ uVar11;
  return;
}



// ===== sub_3A1C0  FUN_7ff6ce73a1c0  size=73 =====

undefined1 FUN_7ff6ce73a1c0(longlong param_1,void *param_2,int param_3)

{
  if (param_3 < 0x10) {
    *(undefined4 *)(param_1 + 8) = 5;
    return 0;
  }
  FUN_7ff6ce7392a0((void *)(param_1 + 0x10),param_2,param_3);
  FUN_7ff6ce7394f0(param_1 + 0xc0,param_1 + 0x10);
  return 1;
}



// ===== sub_3A210  FUN_7ff6ce73a210  size=279 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce73a210(longlong param_1,uint *param_2,int param_3,uint *param_4,int *param_5)

{
  ulonglong uVar1;
  uint *puVar2;
  ulonglong _Size;
  uint *puVar3;
  uint *puVar4;
  undefined1 auStack_88 [32];
  undefined8 local_68;
  undefined8 local_60;
  ulonglong local_58;
  
  uVar1 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_88;
  if ((((param_2 == (uint *)0x0) || (param_4 == (uint *)0x0)) || (param_5 == (int *)0x0)) ||
     (*param_5 < param_3)) {
    *(undefined4 *)(param_1 + 8) = 3;
    uVar1 = uVar1 & 0xffffffffffffff00;
  }
  else {
    puVar3 = (uint *)((longlong)param_3 + (longlong)param_2);
    local_58 = uVar1;
    puVar4 = param_4;
    for (; param_2 < puVar3; param_2 = (uint *)((longlong)param_2 + _Size)) {
      _Size = (longlong)puVar3 - (longlong)param_2;
      if (_Size < 0x10) {
        local_68 = 0;
        local_60 = 0;
        memmove(&local_68,param_2,_Size);
        puVar2 = (uint *)&local_68;
      }
      else {
        _Size = 0x10;
        puVar2 = param_2;
      }
      uVar1 = FUN_7ff6ce7396c0(puVar4,puVar2,(uint *)(param_1 + 0x10));
      puVar4 = puVar4 + 4;
    }
    uVar1 = CONCAT71((int7)(uVar1 >> 8),1);
    *param_5 = (int)puVar4 - (int)param_4;
    *(undefined4 *)(param_1 + 8) = 0;
  }
  return uVar1;
}



// ===== sub_3A3F0  FUN_7ff6ce73a3f0  size=285 =====

/* WARNING: Removing unreachable block (ram,0x7ff6ce73a498) */
/* WARNING: Removing unreachable block (ram,0x7ff6ce73a4a1) */
/* WARNING: Removing unreachable block (ram,0x7ff6ce73a4aa) */

ulonglong FUN_7ff6ce73a3f0(longlong param_1,undefined1 (*param_2) [16],int param_3)

{
  undefined1 (*pauVar1) [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  ulonglong in_RAX;
  longlong lVar4;
  undefined1 (*pauVar5) [16];
  int iVar6;
  ulonglong uVar7;
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined4 uVar11;
  
  if (param_3 < 0x10) {
    *(undefined4 *)(param_1 + 8) = 5;
    return in_RAX & 0xffffffffffffff00;
  }
  auVar9 = *param_2;
  pauVar1 = (undefined1 (*) [16])(param_1 + 0x10);
  iVar6 = 0;
  *pauVar1 = auVar9;
  do {
    switch(iVar6) {
    case 0:
      auVar10 = aeskeygenassist(auVar9,1);
      break;
    case 1:
      auVar10 = aeskeygenassist(auVar9,2);
      break;
    case 2:
      auVar10 = aeskeygenassist(auVar9,4);
      break;
    case 3:
      auVar10 = aeskeygenassist(auVar9,8);
      break;
    case 4:
      auVar10 = aeskeygenassist(auVar9,0x10);
      break;
    case 5:
      auVar10 = aeskeygenassist(auVar9,0x20);
      break;
    case 6:
      auVar10 = aeskeygenassist(auVar9,0x40);
      break;
    case 7:
      auVar10 = aeskeygenassist(auVar9,0x80);
      break;
    case 8:
      auVar10 = aeskeygenassist(auVar9,0x1b);
      break;
    case 9:
      auVar10 = aeskeygenassist(auVar9,0x36);
      break;
    default:
      auVar10 = auVar9;
    }
    lVar4 = (longlong)iVar6;
    iVar6 = iVar6 + 1;
    uVar7 = auVar9._0_8_;
    auVar8._0_8_ = uVar7 << 0x20;
    auVar8._8_8_ = auVar9._8_8_ << 0x20 | uVar7 >> 0x20;
    auVar2._8_8_ = 0;
    auVar2._0_8_ = (uVar7 >> 0x20) << 0x20 | uVar7 & 0xffffffff;
    auVar3._8_8_ = 0;
    auVar3._0_8_ = uVar7 << 0x20;
    uVar11 = auVar10._12_4_;
    auVar10._4_4_ = uVar11;
    auVar10._0_4_ = uVar11;
    auVar10._8_4_ = uVar11;
    auVar10._12_4_ = uVar11;
    auVar9 = auVar9 ^ auVar8 ^ auVar2 << 0x40 ^ auVar3 << 0x40 ^ auVar10;
    pauVar1[lVar4 + 1] = auVar9;
  } while (iVar6 < 10);
  pauVar5 = (undefined1 (*) [16])(param_1 + 0x20);
  *(undefined8 *)(param_1 + 0xc0) = *(undefined8 *)*pauVar1;
  *(undefined8 *)(param_1 + 200) = *(undefined8 *)(param_1 + 0x18);
  lVar4 = 9;
  do {
    auVar9 = aesimc(*pauVar5);
    pauVar5 = pauVar5 + 1;
    lVar4 = lVar4 + -1;
    *(undefined1 (*) [16])(param_1 + 0xc0 + (-0x10 - (longlong)pauVar1) + (longlong)pauVar5) =
         auVar9;
  } while (lVar4 != 0);
  *(undefined8 *)(param_1 + 0x160) = *(undefined8 *)(param_1 + 0xb0);
  *(undefined8 *)(param_1 + 0x168) = *(undefined8 *)(param_1 + 0xb8);
  return CONCAT71((int7)((ulonglong)pauVar5 >> 8),1);
}



// ===== sub_3A540  FUN_7ff6ce73a540  size=311 =====

undefined8
FUN_7ff6ce73a540(longlong param_1,undefined1 (*param_2) [16],int param_3,undefined1 (*param_4) [16],
                int *param_5)

{
  undefined1 *puVar1;
  undefined1 (*pauVar2) [16];
  undefined1 (*in_RAX) [16];
  longlong lVar3;
  ulonglong _Size;
  undefined1 auVar4 [16];
  undefined1 local_38 [16];
  
  if ((((param_2 == (undefined1 (*) [16])0x0) || (param_4 == (undefined1 (*) [16])0x0)) ||
      (param_5 == (int *)0x0)) || (*param_5 < param_3)) {
    *(undefined4 *)(param_1 + 8) = 3;
    return (ulonglong)in_RAX & 0xffffffffffffff00;
  }
  puVar1 = *param_2;
  pauVar2 = param_4;
  for (; param_2 < (undefined1 (*) [16])(puVar1 + param_3);
      param_2 = (undefined1 (*) [16])(*param_2 + _Size)) {
    _Size = (longlong)(puVar1 + param_3) - (longlong)param_2;
    if (_Size < 0x10) {
      local_38 = ZEXT816(0);
      memmove(local_38,param_2,_Size);
    }
    else {
      local_38 = *param_2;
      _Size = 0x10;
    }
    local_38 = local_38 ^ *(undefined1 (*) [16])(param_1 + 0x10);
    in_RAX = (undefined1 (*) [16])(param_1 + 0x20);
    lVar3 = 9;
    do {
      local_38 = aesenc(local_38,*in_RAX);
      in_RAX = in_RAX + 1;
      lVar3 = lVar3 + -1;
    } while (lVar3 != 0);
    auVar4 = aesenclast(local_38,*(undefined1 (*) [16])(param_1 + 0xb0));
    *pauVar2 = auVar4;
    pauVar2 = pauVar2 + 1;
  }
  *param_5 = (int)pauVar2 - (int)param_4;
  *(undefined4 *)(param_1 + 8) = 0;
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}



// ===== sub_3A680  FUN_7ff6ce73a680  size=199 =====

undefined8
FUN_7ff6ce73a680(longlong param_1,undefined1 (*param_2) [16],int param_3,undefined1 (*param_4) [16],
                int *param_5)

{
  undefined1 *puVar1;
  undefined1 (*pauVar2) [16];
  int iVar3;
  undefined1 (*in_RAX) [16];
  undefined1 (*pauVar4) [16];
  undefined1 auVar5 [16];
  
  if ((((param_2 == (undefined1 (*) [16])0x0) || (param_4 == (undefined1 (*) [16])0x0)) ||
      (param_5 == (int *)0x0)) || (*param_5 < param_3)) {
    *(undefined4 *)(param_1 + 8) = 3;
    return (ulonglong)in_RAX & 0xffffffffffffff00;
  }
  puVar1 = *param_2;
  pauVar2 = param_4;
  while (param_2 < (undefined1 (*) [16])(puVar1 + param_3)) {
    iVar3 = 9;
    pauVar4 = (undefined1 (*) [16])(param_1 + 0x150);
    auVar5 = *param_2 ^ *(undefined1 (*) [16])(param_1 + 0x160);
    do {
      auVar5 = aesdec(auVar5,*pauVar4);
      iVar3 = iVar3 + -1;
      pauVar4 = pauVar4 + -1;
    } while (0 < iVar3);
    param_2 = param_2 + 1;
    in_RAX = (undefined1 (*) [16])((longlong)iVar3 * 0x10 + param_1 + 0xc0);
    auVar5 = aesdeclast(auVar5,*in_RAX);
    *pauVar2 = auVar5;
    pauVar2 = pauVar2 + 1;
  }
  *param_5 = (int)pauVar2 - (int)param_4;
  *(undefined4 *)(param_1 + 8) = 0;
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}



// ===== sub_3A750  FUN_7ff6ce73a750  size=6 =====

undefined8 FUN_7ff6ce73a750(void)

{
  return 4;
}



// ===== sub_3A760  FUN_7ff6ce73a760  size=6 =====

undefined8 FUN_7ff6ce73a760(void)

{
  return 8;
}



// ===== sub_3A770  FUN_7ff6ce73a770  size=7 =====

uint FUN_7ff6ce73a770(undefined8 param_1,int param_2)

{
  return param_2 + 7U & 0xfffffff8;
}



// ===== sub_3A780  FUN_7ff6ce73a780  size=248 =====

void FUN_7ff6ce73a780(int param_1,longlong param_2,longlong param_3,uint *param_4,uint *param_5)

{
  uint uVar1;
  longlong lVar2;
  uint uVar3;
  
  uVar1 = *param_4;
  lVar2 = 0;
  uVar3 = *param_5;
  if (0 < param_1) {
    do {
      uVar1 = uVar1 ^ *(uint *)(param_2 + lVar2 * 4);
      lVar2 = lVar2 + 2;
      uVar3 = uVar3 ^ (*(int *)(param_3 + 0x400 + (ulonglong)(byte)(uVar1 >> 0x10) * 4) +
                       *(int *)(param_3 + (ulonglong)(uVar1 >> 0x18) * 4) ^
                      *(uint *)(param_3 + 0x800 + (ulonglong)(byte)(uVar1 >> 8) * 4)) +
                      *(int *)(param_3 + 0xc00 + (ulonglong)(uVar1 & 0xff) * 4) ^
                      *(uint *)(param_2 + -4 + lVar2 * 4);
      uVar1 = uVar1 ^ (*(int *)(param_3 + 0x400 + (ulonglong)(byte)(uVar3 >> 0x10) * 4) +
                       *(int *)(param_3 + (ulonglong)(uVar3 >> 0x18) * 4) ^
                      *(uint *)(param_3 + 0x800 + (ulonglong)(byte)(uVar3 >> 8) * 4)) +
                      *(int *)(param_3 + 0xc00 + (ulonglong)(uVar3 & 0xff) * 4);
    } while (lVar2 < param_1);
  }
  *param_5 = *(uint *)(param_2 + 0x40) ^ uVar1;
  *param_4 = *(uint *)(param_2 + 0x44) ^ uVar3;
  return;
}



// ===== sub_3A880  FUN_7ff6ce73a880  size=234 =====

void FUN_7ff6ce73a880(int param_1,longlong param_2,longlong param_3,uint *param_4,uint *param_5)

{
  uint uVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = *(uint *)(param_2 + 0x40) ^ *param_5;
  uVar1 = *(uint *)(param_2 + 0x44) ^ *param_4;
  lVar2 = (longlong)(param_1 + -1);
  if (0 < param_1 + -1) {
    do {
      lVar2 = lVar2 + -2;
      uVar4 = uVar3 ^ (*(int *)(param_3 + 0x400 + (ulonglong)(byte)(uVar1 >> 0x10) * 4) +
                       *(int *)(param_3 + (ulonglong)(uVar1 >> 0x18) * 4) ^
                      *(uint *)(param_3 + 0x800 + (ulonglong)(byte)(uVar1 >> 8) * 4)) +
                      *(int *)(param_3 + 0xc00 + (ulonglong)(uVar1 & 0xff) * 4);
      uVar3 = uVar4 ^ *(uint *)(param_2 + 4 + lVar2 * 4);
      uVar1 = uVar1 ^ *(uint *)(param_2 + 8 + lVar2 * 4) ^
              (*(int *)(param_3 + 0x400 + (ulonglong)(byte)(uVar4 >> 0x10) * 4) +
               *(int *)(param_3 + (ulonglong)(uVar4 >> 0x18) * 4) ^
              *(uint *)(param_3 + 0x800 + (ulonglong)(byte)(uVar4 >> 8) * 4)) +
              *(int *)(param_3 + 0xc00 + (ulonglong)(uVar4 & 0xff) * 4);
    } while (0 < lVar2);
  }
  *param_4 = uVar3;
  *param_5 = uVar1;
  return;
}



// ===== sub_3A970  FUN_7ff6ce73a970  size=53 =====

void FUN_7ff6ce73a970(longlong param_1)

{
  *(undefined4 *)(param_1 + 0x10) = 0xffffffff;
  memset((void *)(param_1 + 0x14),0,0x48);
  memset((void *)(param_1 + 0x5c),0,0x1000);
  return;
}



// ===== sub_3A9B0  FUN_7ff6ce73a9b0  size=1223 =====

ulonglong FUN_7ff6ce73a9b0(longlong param_1,longlong param_2,int param_3,int param_4)

{
  uint uVar1;
  ulonglong in_RAX;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint *puVar5;
  uint *puVar6;
  longlong lVar7;
  longlong lVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  
  if (((param_4 != 0) && (param_4 != 8)) && (param_4 != 0x10)) {
    *(undefined4 *)(param_1 + 8) = 3;
    return in_RAX & 0xffffffffffffff00;
  }
  if (0x34 < param_3 - 4U) {
    *(undefined4 *)(param_1 + 8) = 5;
    return (ulonglong)(uint3)(param_3 - 4U >> 8) << 8;
  }
  if (param_4 == 0) {
    param_4 = 0x10;
  }
  *(int *)(param_1 + 0x10) = param_4;
  *(undefined8 *)(param_1 + 0x14) = 0x85a308d3243f6a88;
  *(undefined8 *)(param_1 + 0x1c) = 0x370734413198a2e;
  *(undefined8 *)(param_1 + 0x24) = 0x299f31d0a4093822;
  *(undefined8 *)(param_1 + 0x2c) = 0xec4e6c89082efa98;
  *(undefined8 *)(param_1 + 0x34) = 0x38d01377452821e6;
  *(undefined8 *)(param_1 + 0x3c) = 0x34e90c6cbe5466cf;
  *(undefined8 *)(param_1 + 0x44) = 0xc97c50ddc0ac29b7;
  *(undefined8 *)(param_1 + 0x4c) = 0xb54709173f84d5b5;
  *(undefined8 *)(param_1 + 0x54) = 0x8979fb1b9216d5d9;
  memmove((void *)(param_1 + 0x5c),&DAT_7ff6ce757ed0,0x1000);
  iVar3 = 0;
  lVar7 = 3;
  puVar5 = (uint *)(param_1 + 0x18);
  do {
    lVar8 = lVar7;
    puVar5[-1] = puVar5[-1] ^
                 CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)(iVar3 + param_2),
                                            *(undefined1 *)((iVar3 + 1) % param_3 + param_2)),
                                   *(undefined1 *)((iVar3 + 2) % param_3 + param_2)),
                          *(undefined1 *)((iVar3 + 3) % param_3 + param_2));
    iVar3 = (iVar3 + 4) % param_3;
    *puVar5 = *puVar5 ^ CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)(iVar3 + param_2),
                                                   *(undefined1 *)((iVar3 + 1) % param_3 + param_2))
                                          ,*(undefined1 *)((iVar3 + 2) % param_3 + param_2)),
                                 *(undefined1 *)((iVar3 + 3) % param_3 + param_2));
    iVar3 = (iVar3 + 4) % param_3;
    puVar5[1] = puVar5[1] ^
                CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)(iVar3 + param_2),
                                           *(undefined1 *)((iVar3 + 1) % param_3 + param_2)),
                                  *(undefined1 *)((iVar3 + 2) % param_3 + param_2)),
                         *(undefined1 *)((iVar3 + 3) % param_3 + param_2));
    iVar3 = (iVar3 + 4) % param_3;
    puVar5[2] = puVar5[2] ^
                CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)(iVar3 + param_2),
                                           *(undefined1 *)((iVar3 + 1) % param_3 + param_2)),
                                  *(undefined1 *)((iVar3 + 2) % param_3 + param_2)),
                         *(undefined1 *)((iVar3 + 3) % param_3 + param_2));
    iVar3 = (iVar3 + 4) % param_3;
    puVar5[3] = puVar5[3] ^
                CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)(iVar3 + param_2),
                                           *(undefined1 *)((iVar3 + 1) % param_3 + param_2)),
                                  *(undefined1 *)((iVar3 + 2) % param_3 + param_2)),
                         *(undefined1 *)((iVar3 + 3) % param_3 + param_2));
    iVar3 = (iVar3 + 4) % param_3;
    puVar5[4] = puVar5[4] ^
                CONCAT31(CONCAT21(CONCAT11(*(undefined1 *)(iVar3 + param_2),
                                           *(undefined1 *)((iVar3 + 1) % param_3 + param_2)),
                                  *(undefined1 *)((iVar3 + 2) % param_3 + param_2)),
                         *(undefined1 *)((iVar3 + 3) % param_3 + param_2));
    iVar3 = (iVar3 + 4) % param_3;
    puVar5 = puVar5 + 6;
    lVar7 = lVar8 + -1;
  } while (lVar7 != 0);
  uVar4 = 0;
  uVar1 = 0;
  puVar5 = (uint *)(param_1 + 0x18);
  uVar10 = (ulonglong)((int)lVar8 + 8);
  do {
    uVar9 = uVar10;
    lVar7 = 0;
    uVar2 = uVar4;
    if (0 < (longlong)*(int *)(param_1 + 0x10)) {
      do {
        uVar1 = uVar1 ^ *(uint *)(param_1 + 0x14 + lVar7 * 4);
        lVar7 = lVar7 + 2;
        uVar2 = uVar4 ^ (*(int *)(param_1 + 0x45c + (ulonglong)(byte)(uVar1 >> 0x10) * 4) +
                         *(int *)(param_1 + 0x5c + (ulonglong)(uVar1 >> 0x18) * 4) ^
                        *(uint *)(param_1 + 0x85c + (ulonglong)(byte)(uVar1 >> 8) * 4)) +
                        *(int *)(param_1 + 0xc5c + (ulonglong)(uVar1 & 0xff) * 4) ^
                        *(uint *)(param_1 + 0x10 + lVar7 * 4);
        uVar1 = uVar1 ^ (*(int *)(param_1 + 0x45c + (ulonglong)(byte)(uVar2 >> 0x10) * 4) +
                         *(int *)(param_1 + 0x5c + (ulonglong)(uVar2 >> 0x18) * 4) ^
                        *(uint *)(param_1 + 0x85c + (ulonglong)(byte)(uVar2 >> 8) * 4)) +
                        *(int *)(param_1 + 0xc5c + (ulonglong)(uVar2 & 0xff) * 4);
        uVar4 = uVar2;
      } while (lVar7 < *(int *)(param_1 + 0x10));
    }
    uVar4 = *(uint *)(param_1 + 0x54) ^ uVar1;
    uVar1 = *(uint *)(param_1 + 0x58) ^ uVar2;
    uVar10 = uVar9 - 1;
    *puVar5 = uVar4;
    puVar5[-1] = uVar1;
    puVar5 = puVar5 + 2;
  } while (uVar10 != 0);
  puVar5 = (uint *)(param_1 + 0x60);
  uVar10 = (ulonglong)((int)uVar9 + 3);
  do {
    lVar7 = 0x80;
    puVar6 = puVar5;
    do {
      lVar8 = 0;
      uVar2 = uVar4;
      if (0 < (longlong)*(int *)(param_1 + 0x10)) {
        do {
          uVar1 = uVar1 ^ *(uint *)(param_1 + 0x14 + lVar8 * 4);
          lVar8 = lVar8 + 2;
          uVar2 = uVar4 ^ (*(int *)(param_1 + 0x45c + (ulonglong)(byte)(uVar1 >> 0x10) * 4) +
                           *(int *)(param_1 + 0x5c + (ulonglong)(uVar1 >> 0x18) * 4) ^
                          *(uint *)(param_1 + 0x85c + (ulonglong)(byte)(uVar1 >> 8) * 4)) +
                          *(int *)(param_1 + 0xc5c + (ulonglong)(uVar1 & 0xff) * 4) ^
                          *(uint *)(param_1 + 0x10 + lVar8 * 4);
          uVar1 = uVar1 ^ (*(int *)(param_1 + 0x45c + (ulonglong)(byte)(uVar2 >> 0x10) * 4) +
                           *(int *)(param_1 + 0x5c + (ulonglong)(uVar2 >> 0x18) * 4) ^
                          *(uint *)(param_1 + 0x85c + (ulonglong)(byte)(uVar2 >> 8) * 4)) +
                          *(int *)(param_1 + 0xc5c + (ulonglong)(uVar2 & 0xff) * 4);
          uVar4 = uVar2;
        } while (lVar8 < *(int *)(param_1 + 0x10));
      }
      puVar5 = puVar6 + 2;
      uVar4 = *(uint *)(param_1 + 0x54) ^ uVar1;
      uVar1 = *(uint *)(param_1 + 0x58) ^ uVar2;
      lVar7 = lVar7 + -1;
      *puVar6 = uVar4;
      puVar6[-1] = uVar1;
      puVar6 = puVar5;
    } while (lVar7 != 0);
    uVar10 = uVar10 - 1;
  } while (uVar10 != 0);
  *(undefined4 *)(param_1 + 8) = 0;
  return CONCAT71((uint7)(uint3)(uVar1 >> 8),1);
}



// ===== sub_3AE80  FUN_7ff6ce73ae80  size=307 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce73ae80(longlong param_1,uint *param_2,int param_3,uint *param_4,int *param_5)

{
  ulonglong uVar1;
  ulonglong _Size;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  undefined1 auStackY_98 [32];
  undefined8 local_60;
  ulonglong local_58;
  
  uVar1 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_98;
  local_58 = uVar1;
  if (*(int *)(param_1 + 0x10) < 0) {
    *(undefined4 *)(param_1 + 8) = 8;
  }
  else {
    if ((((param_2 != (uint *)0x0) && (param_4 != (uint *)0x0)) && (param_5 != (int *)0x0)) &&
       (param_3 <= *param_5)) {
      puVar2 = (uint *)((longlong)param_3 + (longlong)param_2);
      puVar4 = param_4;
      for (; param_2 < puVar2; param_2 = (uint *)((longlong)param_2 + _Size)) {
        _Size = (longlong)puVar2 - (longlong)param_2;
        if (_Size < 8) {
          local_60 = 0;
          memmove(&local_60,param_2,_Size);
          puVar3 = (uint *)&local_60;
        }
        else {
          _Size = 8;
          puVar3 = param_2;
        }
        *puVar4 = *puVar3;
        puVar4[1] = puVar3[1];
        uVar1 = FUN_7ff6ce73a780(*(int *)(param_1 + 0x10),param_1 + 0x14,param_1 + 0x5c,puVar4,
                                 puVar4 + 1);
        puVar4 = puVar4 + 2;
      }
      *param_5 = (int)puVar4 - (int)param_4;
      *(undefined4 *)(param_1 + 8) = 0;
      return CONCAT71((int7)(uVar1 >> 8),1);
    }
    *(undefined4 *)(param_1 + 8) = 3;
  }
  return uVar1 & 0xffffffffffffff00;
}



// ===== sub_3AFC0  FUN_7ff6ce73afc0  size=246 =====

longlong FUN_7ff6ce73afc0(longlong param_1,ulonglong param_2,int param_3,uint *param_4,int *param_5)

{
  ulonglong in_RAX;
  uint7 uVar1;
  longlong lVar2;
  uint *puVar3;
  
  uVar1 = (uint7)(in_RAX >> 8);
  if (*(int *)(param_1 + 0x10) < 0) {
    *(undefined4 *)(param_1 + 8) = 8;
    return (ulonglong)uVar1 << 8;
  }
  if ((((param_2 == 0) || (param_4 == (uint *)0x0)) || (param_5 == (int *)0x0)) ||
     (*param_5 < param_3)) {
    *(undefined4 *)(param_1 + 8) = 3;
    return (ulonglong)uVar1 << 8;
  }
  puVar3 = param_4;
  if (param_2 < (longlong)param_3 + param_2) {
    lVar2 = param_2 - (longlong)param_4;
    do {
      *puVar3 = *(uint *)(lVar2 + (longlong)puVar3);
      puVar3[1] = *(uint *)(lVar2 + 4 + (longlong)puVar3);
      FUN_7ff6ce73a880(*(int *)(param_1 + 0x10),param_1 + 0x14,param_1 + 0x5c,puVar3,puVar3 + 1);
      puVar3 = puVar3 + 2;
      in_RAX = lVar2 + (longlong)puVar3;
    } while (in_RAX < (longlong)param_3 + param_2);
  }
  *param_5 = (int)puVar3 - (int)param_4;
  *(undefined4 *)(param_1 + 8) = 0;
  return CONCAT71((int7)(in_RAX >> 8),1);
}



// ===== sub_3B0C0  FUN_7ff6ce73b0c0  size=362 =====

void FUN_7ff6ce73b0c0(int *param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  int iVar5;
  int *piVar6;
  uint uVar7;
  ulonglong uVar8;
  longlong lVar9;
  
  uVar1 = param_2[1];
  uVar7 = uVar1 & 0x8000001f;
  if ((int)uVar7 < 0) {
    uVar7 = (uVar7 - 1 | 0xffffffe0) + 1;
  }
  if (uVar7 == 0) {
    uVar7 = 0x20;
  }
  if ((int)(uVar1 + 0x1f & 0xffffffe0) < 0x21) {
    *param_1 = 1;
    param_1[1] = 1;
    memset(param_1 + 2,0,0x200);
    iVar2 = 0x3f;
    uVar8 = 0x8000000000000000;
    do {
      if ((uVar8 & 1) != 0) break;
      iVar2 = iVar2 + -1;
      uVar8 = uVar8 >> 1;
    } while (0 < iVar2);
    param_1[2] = 1;
    param_1[3] = 0;
    uVar7 = 1;
    param_1[1] = iVar2 + 1;
  }
  else {
    FUN_7ff6ce7382b0(param_1,uVar1 - 1);
  }
  if ((int)(uVar7 - 1) < 0x20) {
    uVar8 = (ulonglong)(0x20 - (uVar7 - 1));
    do {
      if (((*param_1 == 1) && (param_1[1] == 1)) && (param_1[2] == 0)) {
        *param_1 = 1;
        param_1[1] = 1;
        memset(param_1 + 2,0,0x200);
      }
      else {
        iVar5 = 0;
        iVar2 = param_1[1] + 0x1f >> 5;
        if (0 < iVar2) {
          piVar6 = param_1 + 2;
          lVar9 = (longlong)iVar2;
          do {
            iVar3 = iVar5 + *piVar6 * 2;
            iVar5 = -(*piVar6 >> 0x1f);
            lVar9 = lVar9 + -1;
            *piVar6 = iVar3;
            piVar6 = piVar6 + 1;
          } while (lVar9 != 0);
          if ((iVar5 != 0) && (iVar2 < 0x80)) {
            param_1[(longlong)iVar2 + 2] = iVar5;
          }
        }
        param_1[1] = param_1[1] + 1;
      }
      uVar4 = FUN_7ff6ce734b90((longlong)param_1,(longlong)param_2);
      if (-1 < (int)uVar4) {
        FUN_7ff6ce7371e0(param_1,param_1,param_2);
      }
      uVar8 = uVar8 - 1;
    } while (uVar8 != 0);
  }
  return;
}



// ===== sub_3B230  FUN_7ff6ce73b230  size=510 =====

void FUN_7ff6ce73b230(int *param_1,int *param_2,int param_3)

{
  ulonglong uVar1;
  uint *puVar2;
  ulonglong uVar3;
  int *piVar4;
  uint *puVar5;
  int iVar6;
  uint uVar7;
  longlong lVar8;
  uint uVar9;
  ulonglong uVar10;
  int iVar11;
  
  iVar11 = 0;
  uVar7 = param_2[1] + 0x1f >> 5;
  if (0 < (int)uVar7) {
    piVar4 = param_1 + 2;
    lVar8 = (longlong)(int)uVar7;
    do {
      iVar6 = *piVar4;
      uVar1 = 0;
      if (0 < (int)uVar7) {
        uVar10 = (ulonglong)uVar7;
        puVar5 = (uint *)(param_1 + (longlong)iVar11 + 2);
        do {
          puVar2 = puVar5 + 1;
          uVar3 = (ulonglong)
                  *(uint *)((longlong)param_2 + (8 - (longlong)(param_1 + (longlong)iVar11 + 2)) +
                           (longlong)puVar5) * (ulonglong)(uint)(iVar6 * param_3) + uVar1 +
                  (ulonglong)*puVar5;
          *puVar5 = (uint)uVar3;
          uVar1 = uVar3 >> 0x20;
          uVar10 = uVar10 - 1;
          puVar5 = puVar2;
        } while (uVar10 != 0);
        iVar6 = (int)(uVar3 >> 0x20);
        while (iVar6 != 0) {
          uVar10 = uVar1 + *puVar2;
          *puVar2 = (uint)uVar10;
          uVar1 = uVar10 >> 0x20;
          puVar2 = puVar2 + 1;
          iVar6 = (int)(uVar10 >> 0x20);
        }
      }
      iVar11 = iVar11 + 1;
      piVar4 = piVar4 + 1;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
  }
  iVar11 = uVar7 * 2;
  iVar6 = 0x20;
  param_1[1] = (iVar11 + 1) * 0x20;
  lVar8 = (longlong)iVar11;
  if (-1 < iVar11) {
    puVar5 = (uint *)(param_1 + lVar8 + 2);
    do {
      if (iVar6 != 0x20) break;
      iVar6 = 0;
      puVar2 = &DAT_7ff6ce75e360;
      do {
        if ((*puVar2 & *puVar5) != 0) break;
        puVar2 = puVar2 + 1;
        iVar6 = iVar6 + 1;
      } while ((longlong)puVar2 < 0x7ff6ce75e3e0);
      param_1[1] = param_1[1] - iVar6;
      puVar5 = puVar5 + -1;
      lVar8 = lVar8 + -1;
    } while (-1 < lVar8);
  }
  if (param_1[1] == 0) {
    param_1[1] = 1;
    *param_1 = 1;
  }
  iVar11 = param_1[1] + 0x1f >> 5;
  uVar9 = iVar11 - uVar7;
  if (0 < (int)uVar9) {
    uVar1 = (ulonglong)uVar9;
    piVar4 = param_1 + 2;
    do {
      uVar1 = uVar1 - 1;
      *piVar4 = piVar4[(int)uVar7];
      piVar4 = piVar4 + 1;
    } while (uVar1 != 0);
  }
  lVar8 = (longlong)(int)uVar9;
  if (lVar8 < iVar11) {
    memset(param_1 + lVar8 + 2,0,(iVar11 - lVar8) * 4);
  }
  param_1[1] = param_1[1] + uVar7 * -0x20;
  iVar11 = param_2[1];
  if (iVar11 <= param_1[1]) {
    if ((param_1[1] <= iVar11) &&
       (iVar11 = (iVar11 + 0x1f >> 5) + -1, lVar8 = (longlong)iVar11, -1 < iVar11)) {
      puVar5 = (uint *)(param_1 + lVar8 + 2);
      do {
        uVar1 = (ulonglong)*(uint *)(((longlong)param_2 - (longlong)param_1) + (longlong)puVar5);
        if (*puVar5 != uVar1) {
          iVar11 = 1;
          if ((longlong)(*puVar5 - uVar1) < 0) {
            iVar11 = -1;
          }
          if (iVar11 < 0) {
            return;
          }
          break;
        }
        puVar5 = puVar5 + -1;
        lVar8 = lVar8 + -1;
      } while (-1 < lVar8);
    }
    FUN_7ff6ce7371e0(param_1,param_1,param_2);
  }
  return;
}



// ===== sub_3B430  FUN_7ff6ce73b430  size=722 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_7ff6ce73b430(undefined4 *param_1,undefined4 *param_2)

{
  uint *puVar1;
  int iVar2;
  ulonglong uVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  longlong lVar7;
  undefined4 uVar8;
  ulonglong uVar9;
  uint uVar10;
  uint uVar11;
  uint *puVar12;
  uint uVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  undefined1 auStack_288 [32];
  undefined4 *local_268;
  undefined4 *local_260;
  undefined4 *local_258;
  undefined4 local_248;
  undefined4 local_244;
  undefined1 local_240 [520];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_288;
  local_248 = 1;
  local_244 = 1;
  local_260 = param_1;
  local_258 = param_2;
  memset(local_240,0,0x200);
  uVar13 = param_1[1] + 0x1f >> 4 & 0xfffffffe;
  if (0x7f < (int)uVar13) {
    uVar13 = 0x7f;
  }
  if ((param_2 == (undefined4 *)0x0) || (local_268 = param_2, param_1 == param_2)) {
    local_268 = &local_248;
  }
  uVar6 = 0;
  uVar15 = 0;
  uVar11 = 0;
  lVar7 = (longlong)(int)uVar13;
  if (0 < (int)uVar13) {
    puVar4 = local_268 + 2;
    do {
      uVar5 = uVar11;
      if ((int)(uVar13 - 1) < (int)uVar11) {
        uVar5 = uVar13 - 1;
      }
      uVar9 = uVar15 & 0xffffffff;
      uVar15 = (ulonglong)uVar6;
      iVar2 = uVar11 - uVar5;
      puVar12 = param_1 + (longlong)iVar2 + 2;
      puVar1 = param_1 + (longlong)(int)uVar5 + 2;
      uVar10 = uVar5 + 1;
      if ((int)(uVar13 - iVar2) < (int)(uVar5 + 1)) {
        uVar10 = uVar13 - iVar2;
      }
      uVar6 = (int)((uVar5 - iVar2) + 1) >> 1;
      if ((int)uVar6 <= (int)uVar10) {
        uVar10 = uVar6;
      }
      uVar6 = 0;
      if (0 < (int)uVar10) {
        uVar14 = (ulonglong)uVar10;
        do {
          uVar5 = *puVar12;
          uVar10 = *puVar1;
          puVar1 = puVar1 + -1;
          puVar12 = puVar12 + 1;
          uVar3 = (uVar9 & 0xffffffff) + (ulonglong)uVar10 * (ulonglong)uVar5;
          uVar9 = (uVar3 & 0xffffffff) + (ulonglong)uVar10 * (ulonglong)uVar5;
          uVar3 = (uVar3 >> 0x20) + (uVar15 & 0xffffffff);
          uVar15 = (uVar9 >> 0x20) + (uVar3 & 0xffffffff);
          uVar6 = uVar6 + (int)(uVar3 >> 0x20) + (int)(uVar15 >> 0x20);
          uVar14 = uVar14 - 1;
        } while (uVar14 != 0);
        param_1 = local_260;
      }
      uVar8 = (undefined4)uVar9;
      if ((uVar11 & 1) == 0) {
        uVar9 = (ulonglong)(uint)param_1[((longlong)(int)uVar11 >> 1) + 2] *
                (ulonglong)(uint)param_1[((longlong)(int)uVar11 >> 1) + 2] + (uVar9 & 0xffffffff);
        uVar8 = (undefined4)uVar9;
        uVar9 = (uVar9 >> 0x20) + (uVar15 & 0xffffffff);
        uVar15 = uVar9 & 0xffffffff;
        uVar6 = uVar6 + (int)(uVar9 >> 0x20);
      }
      *puVar4 = uVar8;
      puVar4 = puVar4 + 1;
      uVar11 = uVar11 + 1;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
    param_2 = local_258;
  }
  *local_268 = 1;
  iVar2 = 0x20;
  local_268[1] = uVar13 << 5;
  lVar7 = (longlong)(int)(uVar13 - 1);
  if (-1 < (int)(uVar13 - 1)) {
    puVar12 = local_268 + lVar7 + 2;
    do {
      if (iVar2 != 0x20) break;
      iVar2 = 0;
      puVar1 = &DAT_7ff6ce75e360;
      do {
        if ((*puVar1 & *puVar12) != 0) break;
        puVar1 = puVar1 + 1;
        iVar2 = iVar2 + 1;
      } while ((longlong)puVar1 < 0x7ff6ce75e3e0);
      local_268[1] = local_268[1] - iVar2;
      puVar12 = puVar12 + -1;
      lVar7 = lVar7 + -1;
    } while (-1 < lVar7);
  }
  if (local_268[1] == 0) {
    local_268[1] = 1;
    *local_268 = 1;
  }
  if ((param_2 != (undefined4 *)0x0) && (param_2 != local_268)) {
    *param_2 = 1;
    lVar7 = 0x40;
    param_2[1] = local_268[1];
    puVar4 = param_2 + 2;
    do {
      lVar7 = lVar7 + -1;
      *puVar4 = *(undefined4 *)(((longlong)local_268 - (longlong)param_2) + (longlong)puVar4);
      puVar4[1] = *(undefined4 *)
                   (((longlong)local_268 - (longlong)param_2) + -4 + (longlong)(puVar4 + 2));
      puVar4 = puVar4 + 2;
    } while (lVar7 != 0);
  }
  return;
}



// ===== sub_3B710  FUN_7ff6ce73b710  size=216 =====

void FUN_7ff6ce73b710(undefined4 *param_1,uint param_2)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  longlong lVar4;
  int iVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  
  uVar7 = 0;
  iVar1 = param_1[1] + 0x1f >> 5;
  iVar5 = 0;
  if (0 < iVar1) {
    puVar3 = param_1 + 2;
    lVar4 = (longlong)iVar1;
    do {
      uVar6 = uVar7 + (ulonglong)*puVar3 * (ulonglong)param_2;
      *puVar3 = (uint)uVar6;
      uVar7 = uVar6 >> 0x20;
      lVar4 = lVar4 + -1;
      puVar3 = puVar3 + 1;
    } while (lVar4 != 0);
    iVar5 = iVar1;
    if ((uVar7 != 0) && (iVar1 < 0x80)) {
      param_1[(longlong)iVar1 + 2] = (int)(uVar6 >> 0x20);
      iVar5 = iVar1 + 1;
    }
  }
  iVar1 = 0x20;
  lVar4 = (longlong)iVar5;
  param_1[1] = (iVar5 + 1) * 0x20;
  if (-1 < iVar5) {
    puVar3 = param_1 + lVar4 + 2;
    do {
      if (iVar1 != 0x20) break;
      iVar1 = 0;
      puVar2 = &DAT_7ff6ce75e360;
      do {
        if ((*puVar2 & *puVar3) != 0) break;
        puVar2 = puVar2 + 1;
        iVar1 = iVar1 + 1;
      } while ((longlong)puVar2 < 0x7ff6ce75e3e0);
      param_1[1] = param_1[1] - iVar1;
      puVar3 = puVar3 + -1;
      lVar4 = lVar4 + -1;
    } while (-1 < lVar4);
  }
  if (param_1[1] == 0) {
    param_1[1] = 1;
    *param_1 = 1;
  }
  return;
}



// ===== sub_3B7F0  FUN_7ff6ce73b7f0  size=604 =====

void FUN_7ff6ce73b7f0(longlong param_1,longlong param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint *puVar5;
  int iVar6;
  ulonglong uVar7;
  int iVar8;
  ulonglong uVar9;
  int iVar10;
  ulonglong uVar11;
  undefined4 *puVar12;
  longlong lVar13;
  int iVar14;
  undefined4 uVar15;
  uint *puVar16;
  int iVar17;
  int iVar18;
  uint *puVar19;
  uint *puVar20;
  longlong local_50;
  
  iVar6 = *(int *)(param_1 + 4);
  iVar8 = *(int *)(param_2 + 4) + 0x1f + iVar6 >> 5;
  if (0x7f < iVar8) {
    iVar8 = 0x7f;
  }
  local_50 = (longlong)iVar8;
  iVar10 = 0;
  if (0 < iVar8) {
    iVar14 = (*(int *)(param_2 + 4) + 0x1f >> 5) + -1;
    puVar12 = param_3 + 2;
    uVar9 = 0;
    uVar7 = 0;
    do {
      iVar3 = iVar14;
      if (iVar10 < iVar14) {
        iVar3 = iVar10;
      }
      uVar9 = uVar9 & 0xffffffff;
      puVar16 = (uint *)(param_1 + 8 + (longlong)(iVar10 - iVar3) * 4);
      puVar5 = (uint *)(param_2 + 8 + (longlong)iVar3 * 4);
      iVar2 = (iVar6 + 0x1f >> 5) - (iVar10 - iVar3);
      iVar1 = iVar3 + 1;
      if (iVar2 < iVar3 + 1) {
        iVar1 = iVar2;
      }
      iVar17 = 0;
      iVar18 = 0;
      iVar2 = 0;
      iVar3 = 0;
      if (1 < iVar1) {
        uVar4 = (iVar1 - 2U >> 1) + 1;
        uVar11 = (ulonglong)uVar4;
        iVar3 = uVar4 * 2;
        puVar19 = puVar16;
        puVar20 = puVar5;
        do {
          puVar16 = puVar19 + 2;
          puVar5 = puVar20 + -2;
          uVar9 = (ulonglong)*puVar20 * (ulonglong)*puVar19 + (uVar9 & 0xffffffff);
          uVar7 = (uVar9 >> 0x20) + (uVar7 & 0xffffffff);
          iVar17 = iVar17 + (int)(uVar7 >> 0x20);
          uVar9 = (ulonglong)puVar20[-1] * (ulonglong)puVar19[1] + (uVar9 & 0xffffffff);
          uVar7 = (uVar9 >> 0x20) + (uVar7 & 0xffffffff);
          iVar18 = iVar18 + (int)(uVar7 >> 0x20);
          uVar11 = uVar11 - 1;
          puVar19 = puVar16;
          puVar20 = puVar5;
        } while (uVar11 != 0);
      }
      uVar15 = (undefined4)uVar9;
      if (iVar3 < iVar1) {
        uVar9 = (ulonglong)*puVar5 * (ulonglong)*puVar16 + (uVar9 & 0xffffffff);
        uVar15 = (undefined4)uVar9;
        uVar9 = (uVar9 >> 0x20) + (uVar7 & 0xffffffff);
        uVar7 = uVar9 & 0xffffffff;
        iVar2 = (int)(uVar9 >> 0x20);
      }
      *puVar12 = uVar15;
      iVar10 = iVar10 + 1;
      puVar12 = puVar12 + 1;
      local_50 = local_50 + -1;
      uVar9 = uVar7;
      uVar7 = (ulonglong)(uint)(iVar2 + iVar18 + iVar17);
    } while (local_50 != 0);
  }
  iVar6 = 0x20;
  param_3[1] = iVar8 << 5;
  lVar13 = (longlong)(iVar8 + -1);
  if (-1 < iVar8 + -1) {
    puVar16 = param_3 + lVar13 + 2;
    do {
      if (iVar6 != 0x20) break;
      iVar6 = 0;
      puVar5 = &DAT_7ff6ce75e360;
      do {
        if ((*puVar5 & *puVar16) != 0) break;
        puVar5 = puVar5 + 1;
        iVar6 = iVar6 + 1;
      } while ((longlong)puVar5 < 0x7ff6ce75e3e0);
      param_3[1] = param_3[1] - iVar6;
      puVar16 = puVar16 + -1;
      lVar13 = lVar13 + -1;
    } while (-1 < lVar13);
  }
  if (param_3[1] == 0) {
    param_3[1] = 1;
    *param_3 = 1;
  }
  return;
}



// ===== sub_3BA50  FUN_7ff6ce73ba50  size=290 =====

bool FUN_7ff6ce73ba50(longlong param_1,longlong *param_2,undefined4 param_3,undefined8 param_4,
                     undefined4 param_5,longlong param_6,int param_7)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined1 *puVar5;
  bool bVar6;
  undefined4 local_res10 [2];
  
  if (param_2 != (longlong *)0x0) {
    iVar2 = (**(code **)(*param_2 + 0x18))(param_2);
    if (iVar2 != 0) {
      iVar2 = 0;
      if (*(longlong **)(param_1 + 8) != (longlong *)0x0) {
        FUN_7ff6ce734890(*(longlong **)(param_1 + 8));
        *(undefined8 *)(param_1 + 8) = 0;
      }
      *(longlong **)(param_1 + 8) = param_2;
      uVar3 = (**(code **)(*param_2 + 0x18))(param_2);
      *(undefined4 *)(param_1 + 0x10) = uVar3;
      *(undefined4 *)(param_1 + 0x14) = 0;
      cVar1 = (**(code **)**(undefined8 **)(param_1 + 8))
                        (*(undefined8 **)(param_1 + 8),param_4,param_5,param_3);
      bVar6 = false;
      if (cVar1 != '\0') {
        *(undefined8 *)(param_1 + 0x18) = 0;
        *(undefined8 *)(param_1 + 0x20) = 0;
        *(undefined8 *)(param_1 + 0x28) = 0;
        *(undefined8 *)(param_1 + 0x30) = 0;
        *(undefined8 *)(param_1 + 0x38) = 0;
        *(undefined8 *)(param_1 + 0x40) = 0;
        *(undefined8 *)(param_1 + 0x48) = 0;
        *(undefined8 *)(param_1 + 0x50) = 0;
        puVar5 = (undefined1 *)(param_1 + 0x18);
        while( true ) {
          iVar4 = param_7;
          if (*(int *)(param_1 + 0x10) < param_7) {
            iVar4 = *(int *)(param_1 + 0x10);
          }
          if (iVar4 <= iVar2) break;
          iVar2 = iVar2 + 1;
          *puVar5 = puVar5[(param_6 - param_1) + -0x18];
          puVar5 = puVar5 + 1;
        }
        local_res10[0] = 0x20;
        cVar1 = (**(code **)(**(longlong **)(param_1 + 8) + 0x30))
                          (*(longlong **)(param_1 + 8),param_1 + 0x18,
                           *(undefined4 *)(param_1 + 0x10),param_1 + 0x38,local_res10);
        bVar6 = cVar1 != '\0';
      }
      return bVar6;
    }
  }
  return false;
}



// ===== sub_3BB80  FUN_7ff6ce73bb80  size=180 =====

undefined8 FUN_7ff6ce73bb80(longlong param_1,longlong param_2,int param_3,byte *param_4)

{
  longlong in_RAX;
  char *pcVar1;
  ulonglong uVar2;
  int iVar3;
  byte *pbVar4;
  undefined4 local_res18 [4];
  
  if (param_3 != 0) {
    pbVar4 = param_4;
    do {
      if (*(int *)(param_1 + 0x14) == *(int *)(param_1 + 0x10)) {
        iVar3 = 0;
        if (0 < *(int *)(param_1 + 0x10)) {
          pcVar1 = (char *)(param_1 + 0x18);
          do {
            *pcVar1 = *pcVar1 + '\x01';
            if (*pcVar1 != '\0') break;
            iVar3 = iVar3 + 1;
            pcVar1 = pcVar1 + 1;
          } while (iVar3 < *(int *)(param_1 + 0x10));
        }
        local_res18[0] = 0x20;
        uVar2 = (**(code **)(**(longlong **)(param_1 + 8) + 0x30))
                          (*(longlong **)(param_1 + 8),param_1 + 0x18,
                           *(undefined4 *)(param_1 + 0x10),param_1 + 0x38,local_res18);
        if ((char)uVar2 == '\0') {
          return uVar2 & 0xffffffffffffff00;
        }
        *(undefined4 *)(param_1 + 0x14) = 0;
      }
      in_RAX = (longlong)*(int *)(param_1 + 0x14);
      *pbVar4 = *(byte *)(in_RAX + 0x38 + param_1) ^ pbVar4[param_2 - (longlong)param_4];
      *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
      param_3 = param_3 + -1;
      pbVar4 = pbVar4 + 1;
    } while (param_3 != 0);
  }
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}



// ===== sub_3BC40  FUN_7ff6ce73bc40  size=26 =====

void FUN_7ff6ce73bc40(longlong *param_1)

{
  (**(code **)(*param_1 + 0x10))();
  return;
}



// ===== sub_3BC60  FUN_7ff6ce73bc60  size=3596 =====

void FUN_7ff6ce73bc60(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  
  uVar17 = param_2[1];
  uVar23 = param_2[2];
  iVar1 = *param_1;
  iVar2 = param_1[4];
  iVar3 = param_1[6];
  iVar4 = param_1[8];
  uVar18 = (param_2[3] ^ uVar23 ^ uVar17) + *param_2 + iVar1;
  iVar5 = param_1[1];
  uVar18 = uVar18 * 0x800 | uVar18 >> 0x15;
  iVar6 = param_1[2];
  uVar19 = (uVar23 ^ uVar17 ^ uVar18) + iVar5 + param_2[3];
  uVar19 = uVar19 * 0x4000 | uVar19 >> 0x12;
  uVar23 = (uVar19 ^ uVar17 ^ uVar18) + iVar6 + uVar23;
  iVar7 = param_1[3];
  uVar23 = uVar23 * 0x8000 | uVar23 >> 0x11;
  uVar17 = (uVar19 ^ uVar23 ^ uVar18) + iVar7 + uVar17;
  uVar17 = uVar17 * 0x1000 | uVar17 >> 0x14;
  uVar18 = (uVar19 ^ uVar23 ^ uVar17) + iVar2 + uVar18;
  iVar8 = param_1[5];
  uVar18 = uVar18 * 0x20 | uVar18 >> 0x1b;
  uVar19 = (uVar23 ^ uVar17 ^ uVar18) + iVar8 + uVar19;
  uVar19 = uVar19 * 0x100 | uVar19 >> 0x18;
  uVar23 = (uVar19 ^ uVar17 ^ uVar18) + iVar3 + uVar23;
  iVar9 = param_1[7];
  uVar23 = uVar23 * 0x80 | uVar23 >> 0x19;
  uVar17 = (uVar19 ^ uVar23 ^ uVar18) + iVar9 + uVar17;
  iVar10 = param_1[9];
  uVar17 = uVar17 * 0x200 | uVar17 >> 0x17;
  uVar18 = (uVar19 ^ uVar23 ^ uVar17) + iVar4 + uVar18;
  uVar18 = uVar18 * 0x800 | uVar18 >> 0x15;
  uVar19 = (uVar23 ^ uVar17 ^ uVar18) + iVar10 + uVar19;
  iVar11 = param_1[10];
  iVar12 = param_1[0xd];
  iVar13 = param_1[0xc];
  iVar14 = param_1[0xb];
  iVar15 = param_1[0xf];
  uVar24 = uVar19 * 0x2000 | uVar19 >> 0x13;
  uVar23 = (uVar24 ^ uVar17 ^ uVar18) + iVar11 + uVar23;
  uVar25 = uVar23 * 0x4000 | uVar23 >> 0x12;
  uVar17 = (uVar24 ^ uVar25 ^ uVar18) + iVar14 + uVar17;
  iVar16 = param_1[0xe];
  uVar19 = uVar17 * 0x8000 | uVar17 >> 0x11;
  uVar18 = (uVar24 ^ uVar25 ^ uVar19) + iVar13 + uVar18;
  uVar17 = uVar18 * 0x40 | uVar18 >> 0x1a;
  uVar24 = (uVar25 ^ uVar19 ^ uVar17) + iVar12 + uVar24;
  uVar23 = uVar24 * 0x80 | uVar24 >> 0x19;
  uVar25 = (uVar23 ^ uVar19 ^ uVar17) + iVar16 + uVar25;
  uVar18 = uVar25 * 0x200 | uVar25 >> 0x17;
  uVar19 = (uVar23 ^ uVar18 ^ uVar17) + iVar15 + uVar19;
  uVar19 = uVar19 * 0x100 | uVar19 >> 0x18;
  uVar17 = (~uVar19 & uVar23 | uVar18 & uVar19) + iVar9 + 0x5a827999 + uVar17;
  uVar17 = uVar17 * 0x80 | uVar17 >> 0x19;
  uVar23 = (~uVar17 & uVar18 | uVar19 & uVar17) + iVar2 + 0x5a827999 + uVar23;
  uVar23 = uVar23 * 0x40 | uVar23 >> 0x1a;
  uVar18 = (~uVar23 & uVar19 | uVar23 & uVar17) + iVar12 + 0x5a827999 + uVar18;
  uVar18 = uVar18 * 0x100 | uVar18 >> 0x18;
  uVar19 = (~uVar18 & uVar17 | uVar23 & uVar18) + iVar5 + 0x5a827999 + uVar19;
  uVar19 = uVar19 * 0x2000 | uVar19 >> 0x13;
  uVar17 = (~uVar19 & uVar23 | uVar18 & uVar19) + iVar11 + 0x5a827999 + uVar17;
  uVar17 = uVar17 * 0x800 | uVar17 >> 0x15;
  uVar23 = (~uVar17 & uVar18 | uVar19 & uVar17) + iVar3 + 0x5a827999 + uVar23;
  uVar23 = uVar23 * 0x200 | uVar23 >> 0x17;
  uVar18 = (~uVar23 & uVar19 | uVar23 & uVar17) + iVar15 + 0x5a827999 + uVar18;
  uVar18 = uVar18 * 0x80 | uVar18 >> 0x19;
  uVar19 = (~uVar18 & uVar17 | uVar23 & uVar18) + iVar7 + 0x5a827999 + uVar19;
  uVar19 = uVar19 * 0x8000 | uVar19 >> 0x11;
  uVar17 = (~uVar19 & uVar23 | uVar18 & uVar19) + iVar13 + 0x5a827999 + uVar17;
  uVar17 = uVar17 * 0x80 | uVar17 >> 0x19;
  uVar23 = (~uVar17 & uVar18 | uVar19 & uVar17) + iVar1 + 0x5a827999 + uVar23;
  uVar23 = uVar23 * 0x1000 | uVar23 >> 0x14;
  uVar18 = (~uVar23 & uVar19 | uVar23 & uVar17) + iVar10 + 0x5a827999 + uVar18;
  uVar18 = uVar18 * 0x8000 | uVar18 >> 0x11;
  uVar19 = (~uVar18 & uVar17 | uVar23 & uVar18) + iVar8 + 0x5a827999 + uVar19;
  uVar19 = uVar19 * 0x200 | uVar19 >> 0x17;
  uVar17 = (~uVar19 & uVar23 | uVar18 & uVar19) + iVar6 + 0x5a827999 + uVar17;
  uVar17 = uVar17 * 0x800 | uVar17 >> 0x15;
  uVar23 = (~uVar17 & uVar18 | uVar19 & uVar17) + iVar16 + 0x5a827999 + uVar23;
  uVar23 = uVar23 * 0x80 | uVar23 >> 0x19;
  uVar18 = (~uVar23 & uVar19 | uVar23 & uVar17) + iVar14 + 0x5a827999 + uVar18;
  uVar18 = uVar18 * 0x2000 | uVar18 >> 0x13;
  uVar19 = (~uVar18 & uVar17 | uVar23 & uVar18) + iVar4 + 0x5a827999 + uVar19;
  uVar19 = uVar19 * 0x1000 | uVar19 >> 0x14;
  uVar17 = ((~uVar18 | uVar19) ^ uVar23) + iVar7 + 0x6ed9eba1 + uVar17;
  uVar17 = uVar17 * 0x800 | uVar17 >> 0x15;
  uVar23 = ((~uVar19 | uVar17) ^ uVar18) + iVar11 + 0x6ed9eba1 + uVar23;
  uVar23 = uVar23 * 0x2000 | uVar23 >> 0x13;
  uVar18 = ((~uVar17 | uVar23) ^ uVar19) + iVar16 + 0x6ed9eba1 + uVar18;
  uVar18 = uVar18 * 0x40 | uVar18 >> 0x1a;
  uVar19 = ((~uVar23 | uVar18) ^ uVar17) + iVar2 + 0x6ed9eba1 + uVar19;
  uVar19 = uVar19 * 0x80 | uVar19 >> 0x19;
  uVar17 = ((~uVar18 | uVar19) ^ uVar23) + iVar10 + 0x6ed9eba1 + uVar17;
  uVar17 = uVar17 * 0x4000 | uVar17 >> 0x12;
  uVar23 = ((~uVar19 | uVar17) ^ uVar18) + iVar15 + 0x6ed9eba1 + uVar23;
  uVar23 = uVar23 * 0x200 | uVar23 >> 0x17;
  uVar18 = ((~uVar17 | uVar23) ^ uVar19) + iVar4 + 0x6ed9eba1 + uVar18;
  uVar18 = uVar18 * 0x2000 | uVar18 >> 0x13;
  uVar19 = ((~uVar23 | uVar18) ^ uVar17) + iVar5 + 0x6ed9eba1 + uVar19;
  uVar19 = uVar19 * 0x8000 | uVar19 >> 0x11;
  uVar17 = ((~uVar18 | uVar19) ^ uVar23) + iVar6 + 0x6ed9eba1 + uVar17;
  uVar17 = uVar17 * 0x4000 | uVar17 >> 0x12;
  uVar23 = ((~uVar19 | uVar17) ^ uVar18) + iVar9 + 0x6ed9eba1 + uVar23;
  uVar23 = uVar23 * 0x100 | uVar23 >> 0x18;
  uVar18 = ((~uVar17 | uVar23) ^ uVar19) + iVar1 + 0x6ed9eba1 + uVar18;
  uVar18 = uVar18 * 0x2000 | uVar18 >> 0x13;
  uVar19 = ((~uVar23 | uVar18) ^ uVar17) + iVar3 + 0x6ed9eba1 + uVar19;
  uVar19 = uVar19 * 0x40 | uVar19 >> 0x1a;
  uVar17 = ((~uVar18 | uVar19) ^ uVar23) + iVar12 + 0x6ed9eba1 + uVar17;
  uVar17 = uVar17 * 0x20 | uVar17 >> 0x1b;
  uVar23 = ((~uVar19 | uVar17) ^ uVar18) + iVar14 + 0x6ed9eba1 + uVar23;
  uVar23 = uVar23 * 0x1000 | uVar23 >> 0x14;
  uVar18 = ((~uVar17 | uVar23) ^ uVar19) + iVar8 + 0x6ed9eba1 + uVar18;
  uVar18 = uVar18 * 0x80 | uVar18 >> 0x19;
  uVar19 = ((~uVar23 | uVar18) ^ uVar17) + iVar13 + 0x6ed9eba1 + uVar19;
  uVar19 = uVar19 * 0x20 | uVar19 >> 0x1b;
  uVar17 = (~uVar23 & uVar18 | uVar23 & uVar19) + iVar5 + -0x70e44324 + uVar17;
  uVar17 = uVar17 * 0x800 | uVar17 >> 0x15;
  uVar23 = (~uVar18 & uVar19 | uVar18 & uVar17) + iVar10 + -0x70e44324 + uVar23;
  uVar23 = uVar23 * 0x1000 | uVar23 >> 0x14;
  uVar18 = (~uVar19 & uVar17 | uVar23 & uVar19) + iVar14 + -0x70e44324 + uVar18;
  uVar18 = uVar18 * 0x4000 | uVar18 >> 0x12;
  uVar19 = (~uVar17 & uVar23 | uVar18 & uVar17) + iVar11 + -0x70e44324 + uVar19;
  uVar19 = uVar19 * 0x8000 | uVar19 >> 0x11;
  uVar17 = (~uVar23 & uVar18 | uVar23 & uVar19) + iVar1 + -0x70e44324 + uVar17;
  uVar17 = uVar17 * 0x4000 | uVar17 >> 0x12;
  uVar23 = (~uVar18 & uVar19 | uVar18 & uVar17) + iVar4 + -0x70e44324 + uVar23;
  uVar23 = uVar23 * 0x8000 | uVar23 >> 0x11;
  uVar18 = (~uVar19 & uVar17 | uVar23 & uVar19) + iVar13 + -0x70e44324 + uVar18;
  uVar18 = uVar18 * 0x200 | uVar18 >> 0x17;
  uVar19 = (~uVar17 & uVar23 | uVar18 & uVar17) + iVar2 + -0x70e44324 + uVar19;
  uVar19 = uVar19 * 0x100 | uVar19 >> 0x18;
  uVar17 = (~uVar23 & uVar18 | uVar23 & uVar19) + iVar12 + -0x70e44324 + uVar17;
  uVar17 = uVar17 * 0x200 | uVar17 >> 0x17;
  uVar23 = (~uVar18 & uVar19 | uVar18 & uVar17) + iVar7 + -0x70e44324 + uVar23;
  uVar23 = uVar23 * 0x4000 | uVar23 >> 0x12;
  uVar18 = (~uVar19 & uVar17 | uVar23 & uVar19) + iVar9 + -0x70e44324 + uVar18;
  uVar18 = uVar18 * 0x20 | uVar18 >> 0x1b;
  uVar19 = (~uVar17 & uVar23 | uVar18 & uVar17) + iVar15 + -0x70e44324 + uVar19;
  uVar25 = uVar19 * 0x40 | uVar19 >> 0x1a;
  uVar17 = (~uVar23 & uVar18 | uVar23 & uVar25) + iVar16 + -0x70e44324 + uVar17;
  uVar20 = uVar17 * 0x100 | uVar17 >> 0x18;
  uVar23 = (~uVar18 & uVar25 | uVar18 & uVar20) + iVar8 + -0x70e44324 + uVar23;
  uVar21 = uVar23 * 0x40 | uVar23 >> 0x1a;
  uVar18 = (~uVar25 & uVar20 | uVar21 & uVar25) + iVar3 + -0x70e44324 + uVar18;
  uVar24 = param_2[1];
  uVar23 = param_2[3];
  uVar19 = param_2[2];
  uVar22 = uVar18 * 0x20 | uVar18 >> 0x1b;
  uVar17 = (~uVar23 & uVar19 | uVar23 & uVar24) + iVar8 + 0x50a28be6 + *param_2;
  uVar17 = uVar17 * 0x100 | uVar17 >> 0x18;
  uVar23 = (~uVar19 & uVar24 | uVar19 & uVar17) + iVar16 + 0x50a28be6 + uVar23;
  uVar23 = uVar23 * 0x200 | uVar23 >> 0x17;
  uVar19 = (~uVar24 & uVar17 | uVar23 & uVar24) + iVar9 + 0x50a28be6 + uVar19;
  uVar18 = uVar19 * 0x200 | uVar19 >> 0x17;
  uVar24 = (~uVar17 & uVar23 | uVar18 & uVar17) + iVar1 + 0x50a28be6 + uVar24;
  uVar19 = uVar24 * 0x800 | uVar24 >> 0x15;
  uVar17 = (~uVar23 & uVar18 | uVar23 & uVar19) + iVar10 + 0x50a28be6 + uVar17;
  uVar17 = uVar17 * 0x2000 | uVar17 >> 0x13;
  uVar23 = (~uVar18 & uVar19 | uVar18 & uVar17) + iVar6 + 0x50a28be6 + uVar23;
  uVar23 = uVar23 * 0x8000 | uVar23 >> 0x11;
  uVar18 = (~uVar19 & uVar17 | uVar23 & uVar19) + iVar14 + 0x50a28be6 + uVar18;
  uVar18 = uVar18 * 0x8000 | uVar18 >> 0x11;
  uVar19 = (~uVar17 & uVar23 | uVar18 & uVar17) + iVar2 + 0x50a28be6 + uVar19;
  uVar19 = uVar19 * 0x20 | uVar19 >> 0x1b;
  uVar17 = (~uVar23 & uVar18 | uVar23 & uVar19) + iVar12 + 0x50a28be6 + uVar17;
  uVar17 = uVar17 * 0x80 | uVar17 >> 0x19;
  uVar23 = (~uVar18 & uVar19 | uVar18 & uVar17) + iVar3 + 0x50a28be6 + uVar23;
  uVar23 = uVar23 * 0x80 | uVar23 >> 0x19;
  uVar18 = (~uVar19 & uVar17 | uVar23 & uVar19) + iVar15 + 0x50a28be6 + uVar18;
  uVar18 = uVar18 * 0x100 | uVar18 >> 0x18;
  uVar19 = (~uVar17 & uVar23 | uVar18 & uVar17) + iVar4 + 0x50a28be6 + uVar19;
  uVar19 = uVar19 * 0x800 | uVar19 >> 0x15;
  uVar17 = (~uVar23 & uVar18 | uVar23 & uVar19) + iVar5 + 0x50a28be6 + uVar17;
  uVar17 = uVar17 * 0x4000 | uVar17 >> 0x12;
  uVar23 = (~uVar18 & uVar19 | uVar18 & uVar17) + iVar11 + 0x50a28be6 + uVar23;
  uVar23 = uVar23 * 0x4000 | uVar23 >> 0x12;
  uVar18 = (~uVar19 & uVar17 | uVar23 & uVar19) + iVar7 + 0x50a28be6 + uVar18;
  uVar18 = uVar18 * 0x1000 | uVar18 >> 0x14;
  uVar19 = (~uVar17 & uVar23 | uVar18 & uVar17) + iVar13 + 0x50a28be6 + uVar19;
  uVar19 = uVar19 * 0x40 | uVar19 >> 0x1a;
  uVar17 = ((~uVar18 | uVar19) ^ uVar23) + iVar3 + 0x5c4dd124 + uVar17;
  uVar17 = uVar17 * 0x200 | uVar17 >> 0x17;
  uVar23 = ((~uVar19 | uVar17) ^ uVar18) + iVar14 + 0x5c4dd124 + uVar23;
  uVar23 = uVar23 * 0x2000 | uVar23 >> 0x13;
  uVar18 = ((~uVar17 | uVar23) ^ uVar19) + iVar7 + 0x5c4dd124 + uVar18;
  uVar18 = uVar18 * 0x8000 | uVar18 >> 0x11;
  uVar19 = ((~uVar23 | uVar18) ^ uVar17) + iVar9 + 0x5c4dd124 + uVar19;
  uVar19 = uVar19 * 0x80 | uVar19 >> 0x19;
  uVar17 = ((~uVar18 | uVar19) ^ uVar23) + iVar1 + 0x5c4dd124 + uVar17;
  uVar17 = uVar17 * 0x1000 | uVar17 >> 0x14;
  uVar23 = ((~uVar19 | uVar17) ^ uVar18) + iVar12 + 0x5c4dd124 + uVar23;
  uVar23 = uVar23 * 0x100 | uVar23 >> 0x18;
  uVar18 = ((~uVar17 | uVar23) ^ uVar19) + iVar8 + 0x5c4dd124 + uVar18;
  uVar18 = uVar18 * 0x200 | uVar18 >> 0x17;
  uVar19 = ((~uVar23 | uVar18) ^ uVar17) + iVar11 + 0x5c4dd124 + uVar19;
  uVar19 = uVar19 * 0x800 | uVar19 >> 0x15;
  uVar17 = ((~uVar18 | uVar19) ^ uVar23) + iVar16 + 0x5c4dd124 + uVar17;
  uVar17 = uVar17 * 0x80 | uVar17 >> 0x19;
  uVar23 = ((~uVar19 | uVar17) ^ uVar18) + iVar15 + 0x5c4dd124 + uVar23;
  uVar23 = uVar23 * 0x80 | uVar23 >> 0x19;
  uVar18 = ((~uVar17 | uVar23) ^ uVar19) + iVar4 + 0x5c4dd124 + uVar18;
  uVar18 = uVar18 * 0x1000 | uVar18 >> 0x14;
  uVar19 = ((~uVar23 | uVar18) ^ uVar17) + iVar13 + 0x5c4dd124 + uVar19;
  uVar19 = uVar19 * 0x80 | uVar19 >> 0x19;
  uVar17 = ((~uVar18 | uVar19) ^ uVar23) + iVar2 + 0x5c4dd124 + uVar17;
  uVar17 = uVar17 * 0x40 | uVar17 >> 0x1a;
  uVar23 = ((~uVar19 | uVar17) ^ uVar18) + iVar10 + 0x5c4dd124 + uVar23;
  uVar23 = uVar23 * 0x8000 | uVar23 >> 0x11;
  uVar18 = ((~uVar17 | uVar23) ^ uVar19) + iVar5 + 0x5c4dd124 + uVar18;
  uVar18 = uVar18 * 0x2000 | uVar18 >> 0x13;
  uVar19 = ((~uVar23 | uVar18) ^ uVar17) + iVar6 + 0x5c4dd124 + uVar19;
  uVar19 = uVar19 * 0x800 | uVar19 >> 0x15;
  uVar17 = (~uVar19 & uVar23 | uVar18 & uVar19) + iVar15 + 0x6d703ef3 + uVar17;
  uVar17 = uVar17 * 0x200 | uVar17 >> 0x17;
  uVar23 = (~uVar17 & uVar18 | uVar19 & uVar17) + iVar8 + 0x6d703ef3 + uVar23;
  uVar23 = uVar23 * 0x80 | uVar23 >> 0x19;
  uVar18 = (~uVar23 & uVar19 | uVar23 & uVar17) + iVar5 + 0x6d703ef3 + uVar18;
  uVar18 = uVar18 * 0x8000 | uVar18 >> 0x11;
  uVar19 = (~uVar18 & uVar17 | uVar23 & uVar18) + iVar7 + 0x6d703ef3 + uVar19;
  uVar19 = uVar19 * 0x800 | uVar19 >> 0x15;
  uVar17 = (~uVar19 & uVar23 | uVar18 & uVar19) + iVar9 + 0x6d703ef3 + uVar17;
  uVar17 = uVar17 * 0x100 | uVar17 >> 0x18;
  uVar23 = (~uVar17 & uVar18 | uVar19 & uVar17) + iVar16 + 0x6d703ef3 + uVar23;
  uVar23 = uVar23 * 0x40 | uVar23 >> 0x1a;
  uVar18 = (~uVar23 & uVar19 | uVar23 & uVar17) + iVar3 + 0x6d703ef3 + uVar18;
  uVar18 = uVar18 * 0x40 | uVar18 >> 0x1a;
  uVar19 = (~uVar18 & uVar17 | uVar23 & uVar18) + iVar10 + 0x6d703ef3 + uVar19;
  uVar19 = uVar19 * 0x4000 | uVar19 >> 0x12;
  uVar17 = (~uVar19 & uVar23 | uVar18 & uVar19) + iVar14 + 0x6d703ef3 + uVar17;
  uVar17 = uVar17 * 0x1000 | uVar17 >> 0x14;
  uVar23 = (~uVar17 & uVar18 | uVar19 & uVar17) + iVar4 + 0x6d703ef3 + uVar23;
  uVar23 = uVar23 * 0x2000 | uVar23 >> 0x13;
  uVar18 = (~uVar23 & uVar19 | uVar23 & uVar17) + iVar13 + 0x6d703ef3 + uVar18;
  uVar18 = uVar18 * 0x20 | uVar18 >> 0x1b;
  uVar19 = (~uVar18 & uVar17 | uVar23 & uVar18) + iVar6 + 0x6d703ef3 + uVar19;
  uVar19 = uVar19 * 0x4000 | uVar19 >> 0x12;
  uVar17 = (~uVar19 & uVar23 | uVar18 & uVar19) + iVar11 + 0x6d703ef3 + uVar17;
  uVar24 = uVar17 * 0x2000 | uVar17 >> 0x13;
  uVar23 = (~uVar24 & uVar18 | uVar19 & uVar24) + iVar1 + 0x6d703ef3 + uVar23;
  uVar23 = uVar23 * 0x2000 | uVar23 >> 0x13;
  uVar18 = (~uVar23 & uVar19 | uVar23 & uVar24) + iVar2 + 0x6d703ef3 + uVar18;
  uVar18 = uVar18 * 0x80 | uVar18 >> 0x19;
  uVar19 = (~uVar18 & uVar24 | uVar23 & uVar18) + iVar12 + 0x6d703ef3 + uVar19;
  uVar17 = uVar19 * 0x20 | uVar19 >> 0x1b;
  uVar24 = (uVar23 ^ uVar18 ^ uVar17) + iVar4 + uVar24;
  uVar24 = uVar24 * 0x8000 | uVar24 >> 0x11;
  uVar23 = (uVar18 ^ uVar17 ^ uVar24) + iVar3 + uVar23;
  uVar23 = uVar23 * 0x20 | uVar23 >> 0x1b;
  uVar18 = (uVar23 ^ uVar17 ^ uVar24) + iVar2 + uVar18;
  uVar19 = uVar18 * 0x100 | uVar18 >> 0x18;
  uVar17 = (uVar23 ^ uVar19 ^ uVar24) + iVar5 + uVar17;
  uVar18 = uVar17 * 0x800 | uVar17 >> 0x15;
  uVar24 = (uVar23 ^ uVar19 ^ uVar18) + iVar7 + uVar24;
  uVar24 = uVar24 * 0x4000 | uVar24 >> 0x12;
  uVar23 = (uVar19 ^ uVar18 ^ uVar24) + iVar14 + uVar23;
  uVar17 = uVar23 * 0x4000 | uVar23 >> 0x12;
  uVar19 = (uVar17 ^ uVar18 ^ uVar24) + iVar15 + uVar19;
  uVar19 = uVar19 * 0x40 | uVar19 >> 0x1a;
  uVar18 = (uVar17 ^ uVar19 ^ uVar24) + iVar1 + uVar18;
  uVar23 = uVar18 * 0x4000 | uVar18 >> 0x12;
  uVar24 = (uVar17 ^ uVar19 ^ uVar23) + iVar8 + uVar24;
  uVar24 = uVar24 * 0x40 | uVar24 >> 0x1a;
  uVar17 = (uVar19 ^ uVar23 ^ uVar24) + iVar13 + uVar17;
  uVar18 = uVar17 * 0x200 | uVar17 >> 0x17;
  uVar19 = (uVar18 ^ uVar23 ^ uVar24) + iVar6 + uVar19;
  uVar19 = uVar19 * 0x1000 | uVar19 >> 0x14;
  uVar23 = (uVar18 ^ uVar19 ^ uVar24) + iVar12 + uVar23;
  uVar17 = uVar23 * 0x200 | uVar23 >> 0x17;
  uVar24 = (uVar18 ^ uVar19 ^ uVar17) + iVar10 + uVar24;
  uVar24 = uVar24 * 0x1000 | uVar24 >> 0x14;
  uVar18 = (uVar19 ^ uVar17 ^ uVar24) + iVar9 + uVar18;
  uVar18 = uVar18 * 0x20 | uVar18 >> 0x1b;
  uVar19 = (uVar18 ^ uVar17 ^ uVar24) + iVar11 + uVar19;
  uVar23 = uVar19 * 0x8000 | uVar19 >> 0x11;
  uVar17 = (uVar18 ^ uVar23 ^ uVar24) + iVar16 + uVar17;
  iVar1 = param_2[1];
  param_2[1] = param_2[2] + uVar24 + uVar21;
  param_2[2] = param_2[3] + (uVar17 * 0x100 | uVar17 >> 0x18) + uVar20;
  uVar25 = (~uVar20 & uVar21 | uVar22 & uVar20) + iVar6 + -0x70e44324 + uVar25;
  iVar2 = *param_2;
  *param_2 = uVar18 + iVar1 + uVar22;
  param_2[3] = (uVar25 * 0x1000 | uVar25 >> 0x14) + iVar2 + uVar23;
  return;
}



// ===== sub_3CA70  FUN_7ff6ce73ca70  size=675 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_7ff6ce73ca70(undefined8 param_1,uint *param_2,uint param_3,longlong param_4,
                          int *param_5)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  longlong lVar5;
  uint *puVar6;
  ulonglong uVar7;
  longlong lVar8;
  undefined1 *puVar9;
  uint uVar10;
  undefined1 auStack_a8 [32];
  uint local_88 [20];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_a8;
  if ((((param_2 == (uint *)0x0) || (param_4 == 0)) || (param_5 == (int *)0x0)) || (*param_5 < 0x10)
     ) {
    local_38 = local_38 & 0xffffffffffffff00;
  }
  else {
    memset(local_88 + 4,0,0x40);
    local_88[0] = 0x67452301;
    local_88[1] = 0xefcdab89;
    local_88[2] = 0x98badcfe;
    local_88[3] = 0x10325476;
    if (0x3f < (int)param_3) {
      uVar7 = (ulonglong)((param_3 - 0x40 >> 6) + 1);
      do {
        lVar8 = 0;
        puVar6 = param_2;
        do {
          lVar5 = lVar8 + 4;
          param_2 = puVar6 + 4;
          bVar4 = *(byte *)((longlong)puVar6 + 6);
          local_88[lVar5] = *puVar6;
          bVar1 = *(byte *)((longlong)puVar6 + 10);
          local_88[lVar8 + 5] =
               CONCAT31(CONCAT21(CONCAT11(*(byte *)((longlong)puVar6 + 7),bVar4),
                                 *(byte *)((longlong)puVar6 + 5)),(byte)puVar6[1]);
          bVar4 = *(byte *)((longlong)puVar6 + 0xe);
          local_88[lVar8 + 6] =
               CONCAT31(CONCAT21(CONCAT11(*(byte *)((longlong)puVar6 + 0xb),bVar1),
                                 *(byte *)((longlong)puVar6 + 9)),(byte)puVar6[2]);
          local_88[lVar8 + 7] =
               CONCAT31(CONCAT21(CONCAT11(*(byte *)((longlong)puVar6 + 0xf),bVar4),
                                 *(byte *)((longlong)puVar6 + 0xd)),(byte)puVar6[3]);
          lVar8 = lVar5;
          puVar6 = param_2;
        } while (lVar5 < 0x10);
        FUN_7ff6ce73bc60((int *)(local_88 + 4),(int *)local_88);
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
    }
    memset(local_88 + 4,0,0x40);
    uVar10 = 0;
    if ((param_3 & 0x3f) != 0) {
      lVar8 = 0;
      do {
        uVar2 = *param_2;
        uVar3 = uVar10 & 3;
        lVar5 = lVar8 >> 2;
        uVar10 = uVar10 + 1;
        param_2 = (uint *)((longlong)param_2 + 1);
        lVar8 = lVar8 + 1;
        local_88[lVar5 + 4] = (uint)(byte)uVar2 << (sbyte)(uVar3 << 3);
      } while ((int)uVar10 < (int)(param_3 & 0x3f));
    }
    local_88[(ulonglong)((uint)((longlong)(ulonglong)param_3 >> 2) & 0xf) + 4] =
         local_88[(ulonglong)((uint)((longlong)(ulonglong)param_3 >> 2) & 0xf) + 4] ^
         1 << ((byte)param_3 & 3) * '\b' + 7;
    if (0x37 < (param_3 & 0x3f)) {
      FUN_7ff6ce73bc60((int *)(local_88 + 4),(int *)local_88);
      memset(local_88 + 4,0,0x40);
    }
    local_88[0x12] = param_3 * 8;
    local_88[0x13] = (int)param_3 >> 0x1d;
    FUN_7ff6ce73bc60((int *)(local_88 + 4),(int *)local_88);
    *param_5 = 0x10;
    lVar5 = 4;
    lVar8 = 0;
    puVar9 = (undefined1 *)(param_4 + 1);
    do {
      uVar10 = local_88[lVar8 >> 2];
      puVar9[-1] = (char)local_88[lVar8 >> 2];
      *puVar9 = (char)(uVar10 >> 8);
      lVar5 = lVar5 + -1;
      bVar4 = (byte)(uVar10 >> 0x18);
      puVar9[2] = bVar4;
      puVar9[1] = (char)(uVar10 >> 0x10);
      lVar8 = lVar8 + 4;
      puVar9 = puVar9 + 4;
    } while (lVar5 != 0);
    local_38 = CONCAT71((uint7)bVar4,1);
  }
  return local_38;
}



// ===== sub_3CD20  FUN_7ff6ce73cd20  size=350 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

longlong FUN_7ff6ce73cd20(uint *param_1,void *param_2,int param_3,undefined1 *param_4,int param_5)

{
  longlong *plVar1;
  uint7 uVar4;
  longlong lVar2;
  void *pvVar3;
  uint *puVar5;
  undefined1 *puVar6;
  int iVar7;
  int iVar8;
  undefined1 auStack_498 [32];
  uint *local_478;
  uint local_468 [4];
  int local_458 [260];
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_498;
  iVar8 = 0;
  uVar4 = (uint7)(local_48 >> 8);
  if (*(longlong *)(param_1 + 0x12) == 0) {
    lVar2 = (ulonglong)uVar4 << 8;
  }
  else if ((((param_2 == (void *)0x0) || (param_3 < 1)) || (param_4 == (undefined1 *)0x0)) ||
          (param_5 < 1)) {
    lVar2 = (ulonglong)uVar4 << 8;
  }
  else {
    if (0x3ff < param_3) {
      param_3 = 0x400;
    }
    memmove(local_458,param_2,(longlong)param_3);
    while (0 < param_5) {
      local_468[0] = *param_1;
      plVar1 = *(longlong **)(param_1 + 0x12);
      *(int *)((longlong)local_458 + (longlong)param_3) = iVar8;
      local_478 = local_468;
      iVar8 = iVar8 + 1;
      (**(code **)(*plVar1 + 0x10))(plVar1,local_458,param_3 + 4,param_1 + 1);
      iVar7 = 0;
      if (0 < (int)local_468[0]) {
        puVar5 = param_1 + 1;
        puVar6 = param_4;
        do {
          if (param_5 < 1) goto LAB_7ff6ce73ce36;
          iVar7 = iVar7 + 1;
          param_4 = puVar6 + 1;
          *puVar6 = (char)*puVar5;
          puVar5 = (uint *)((longlong)puVar5 + 1);
          param_5 = param_5 + -1;
          puVar6 = param_4;
        } while (iVar7 < (int)local_468[0]);
      }
    }
LAB_7ff6ce73ce36:
    pvVar3 = memset(param_1 + 1,0,(ulonglong)*param_1);
    lVar2 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return lVar2;
}



// ===== sub_3CE80  DataReader_GetInterfaceVersion  size=8 =====

undefined * DataReader_GetInterfaceVersion(void)

{
  return &DAT_7ff6ce774250;
}


