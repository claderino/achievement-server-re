// #### module: ElReaderImpl.cpp   (68 functions) ####

// ===== sub_3A330  ElReader_UnusedTransformWords  size=183 =====

undefined1
ElReader_UnusedTransformWords(longlong param_1,uint *param_2,int param_3,uint *param_4,int *param_5)

{
  uint *puVar1;
  uint *puVar2;
  
  if ((((param_2 == (uint *)0x0) || (param_4 == (uint *)0x0)) || (param_5 == (int *)0x0)) ||
     (*param_5 < param_3)) {
    *(undefined4 *)(param_1 + 8) = 3;
    return 0;
  }
  puVar2 = (uint *)((longlong)param_3 + (longlong)param_2);
  puVar1 = param_4;
  for (; param_2 < puVar2; param_2 = param_2 + 4) {
    FUN_7ff6ce739c40(puVar1,param_2,(uint *)(param_1 + 0xc0));
    puVar1 = puVar1 + 4;
  }
  *param_5 = (int)puVar1 - (int)param_4;
  *(undefined4 *)(param_1 + 8) = 0;
  return 1;
}



// ===== sub_3E0E0  ElReader_ClearOwnedStrings  size=753 =====

void ElReader_ClearOwnedStrings(undefined8 param_1,char *param_2,longlong param_3)

{
  char cVar1;
  undefined8 uVar2;
  longlong lVar3;
  undefined **ppuVar4;
  longlong *plVar5;
  longlong lVar6;
  longlong lVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  longlong lVar11;
  
  if (((param_2 != (char *)0x0) && (*param_2 != -1)) && (*(short *)(param_2 + 4) != 0)) {
    iVar10 = 0;
    lVar11 = (longlong)*param_2 * 0x38 + *(longlong *)(param_3 + 0x10);
    plVar5 = *(longlong **)(lVar11 + 0x10);
    if (0 < (short)plVar5[3]) {
      lVar6 = 0;
      do {
        iVar9 = 0;
        if (((*(char *)(lVar11 + 8) == '\x01') || (*(char *)(lVar6 + 0x11 + *plVar5) == '\0')) &&
           (lVar7 = *plVar5, *(char *)(lVar6 + 0x45 + lVar7) == '\0')) {
          cVar1 = *(char *)(lVar6 + 0x10 + lVar7);
          if (cVar1 == '\a') {
            if ('\0' < *(char *)(lVar6 + 0x12 + lVar7)) {
              do {
                pcVar8 = param_2 + (ulonglong)*(ushort *)(lVar6 + 0x48 + lVar7) +
                                   (longlong)(int)((uint)*(ushort *)(lVar6 + 0x4a + lVar7) * iVar9);
                uVar2 = *(undefined8 *)pcVar8;
                ppuVar4 = DataReader_GetAllocator(1);
                (**(code **)(*ppuVar4 + 0x10))(ppuVar4,uVar2,L"src\\ElReaderImpl.cpp",0x402);
                pcVar8[0] = '\0';
                pcVar8[1] = '\0';
                pcVar8[2] = '\0';
                pcVar8[3] = '\0';
                pcVar8[4] = '\0';
                pcVar8[5] = '\0';
                pcVar8[6] = '\0';
                pcVar8[7] = '\0';
                iVar9 = iVar9 + 1;
              } while (iVar9 < *(char *)(lVar6 + 0x12 + lVar7));
            }
          }
          else if ((cVar1 == '\x1a') && ('\0' < *(char *)(lVar6 + 0x12 + lVar7))) {
            do {
              lVar3 = (ulonglong)*(ushort *)(lVar6 + 0x48 + lVar7) +
                      (longlong)(int)((uint)*(ushort *)(lVar6 + 0x4a + lVar7) * iVar9);
              ppuVar4 = DataReader_GetAllocator(1);
              (**(code **)(*ppuVar4 + 0x10))
                        (ppuVar4,*(undefined8 *)(param_2 + lVar3 + 8),L"src\\ElReaderImpl.cpp",0x40d
                        );
              pcVar8 = param_2 + lVar3 + 8;
              pcVar8[0] = '\0';
              pcVar8[1] = '\0';
              pcVar8[2] = '\0';
              pcVar8[3] = '\0';
              pcVar8[4] = '\0';
              pcVar8[5] = '\0';
              pcVar8[6] = '\0';
              pcVar8[7] = '\0';
              iVar9 = iVar9 + 1;
            } while (iVar9 < *(char *)(lVar6 + 0x12 + lVar7));
          }
        }
        plVar5 = *(longlong **)(lVar11 + 0x10);
        iVar10 = iVar10 + 1;
        lVar6 = lVar6 + 0x58;
      } while (iVar10 < (short)plVar5[3]);
    }
    if (-1 < *(short *)(param_2 + 2)) {
      iVar10 = 0;
      lVar6 = (longlong)*(short *)(param_2 + 2) * 0x20 +
              *(longlong *)(*(longlong *)(lVar11 + 0x10) + 8);
      if (0 < *(short *)(lVar6 + 0x18)) {
        lVar7 = 0;
        do {
          iVar9 = 0;
          lVar6 = *(longlong *)(lVar6 + 8);
          if (*(char *)(lVar7 + 0x45 + lVar6) == '\0') {
            cVar1 = *(char *)(lVar7 + 0x10 + lVar6);
            if (cVar1 == '\a') {
              if ('\0' < *(char *)(lVar7 + 0x12 + lVar6)) {
                do {
                  pcVar8 = param_2 + (ulonglong)*(ushort *)(lVar7 + 0x48 + lVar6) +
                                     (longlong)
                                     (int)((uint)*(ushort *)(lVar7 + 0x4a + lVar6) * iVar9);
                  uVar2 = *(undefined8 *)pcVar8;
                  ppuVar4 = DataReader_GetAllocator(1);
                  (**(code **)(*ppuVar4 + 0x10))(ppuVar4,uVar2,L"src\\ElReaderImpl.cpp",0x423);
                  pcVar8[0] = '\0';
                  pcVar8[1] = '\0';
                  pcVar8[2] = '\0';
                  pcVar8[3] = '\0';
                  pcVar8[4] = '\0';
                  pcVar8[5] = '\0';
                  pcVar8[6] = '\0';
                  pcVar8[7] = '\0';
                  iVar9 = iVar9 + 1;
                } while (iVar9 < *(char *)(lVar7 + 0x12 + lVar6));
              }
            }
            else if ((cVar1 == '\x1a') && ('\0' < *(char *)(lVar7 + 0x12 + lVar6))) {
              do {
                lVar3 = (ulonglong)*(ushort *)(lVar7 + 0x48 + lVar6) +
                        (longlong)(int)((uint)*(ushort *)(lVar7 + 0x4a + lVar6) * iVar9);
                ppuVar4 = DataReader_GetAllocator(1);
                (**(code **)(*ppuVar4 + 0x10))
                          (ppuVar4,*(undefined8 *)(param_2 + lVar3 + 8),L"src\\ElReaderImpl.cpp",
                           0x42e);
                pcVar8 = param_2 + lVar3 + 8;
                pcVar8[0] = '\0';
                pcVar8[1] = '\0';
                pcVar8[2] = '\0';
                pcVar8[3] = '\0';
                pcVar8[4] = '\0';
                pcVar8[5] = '\0';
                pcVar8[6] = '\0';
                pcVar8[7] = '\0';
                iVar9 = iVar9 + 1;
              } while (iVar9 < *(char *)(lVar7 + 0x12 + lVar6));
            }
          }
          iVar10 = iVar10 + 1;
          lVar7 = lVar7 + 0x58;
          lVar6 = (longlong)*(short *)(param_2 + 2) * 0x20 +
                  *(longlong *)(*(longlong *)(lVar11 + 0x10) + 8);
        } while (iVar10 < *(short *)(lVar6 + 0x18));
      }
    }
  }
  return;
}



// ===== sub_3E3E0  ElReader_RelocateStrings  size=572 =====

ulonglong ElReader_RelocateStrings
                    (undefined8 param_1,char *param_2,longlong param_3,longlong param_4)

{
  char cVar1;
  ushort uVar2;
  int iVar3;
  ulonglong in_RAX;
  ulonglong uVar4;
  longlong *plVar5;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  int iVar10;
  
  if (param_2 != (char *)0x0) {
    in_RAX = 0;
    if (((*param_2 != -1) && (*(short *)(param_2 + 4) != 0)) && (param_4 != 0)) {
      lVar7 = (longlong)*param_2 * 0x38 + *(longlong *)(param_3 + 0x10);
      iVar6 = 0;
      plVar5 = *(longlong **)(lVar7 + 0x10);
      if (0 < (short)plVar5[3]) {
        lVar8 = 0;
        do {
          if (((*(char *)(lVar7 + 8) == '\x01') || (*(char *)(lVar8 + 0x11 + *plVar5) == '\0')) &&
             (lVar9 = *plVar5, *(char *)(lVar8 + 0x45 + lVar9) == '\0')) {
            cVar1 = *(char *)(lVar8 + 0x10 + lVar9);
            if (cVar1 == '\a') {
              iVar10 = 0;
              if ('\0' < *(char *)(lVar8 + 0x12 + lVar9)) {
                do {
                  iVar3 = (uint)*(ushort *)(lVar8 + 0x4a + lVar9) * iVar10;
                  iVar10 = iVar10 + 1;
                  *(longlong *)
                   (param_2 + (ulonglong)*(ushort *)(lVar8 + 0x48 + lVar9) + (longlong)iVar3) =
                       *(longlong *)
                        (param_2 + (ulonglong)*(ushort *)(lVar8 + 0x48 + lVar9) + (longlong)iVar3) +
                       param_4;
                } while (iVar10 < *(char *)(lVar8 + 0x12 + lVar9));
              }
            }
            else if ((cVar1 == '\x1a') && (iVar10 = 0, '\0' < *(char *)(lVar8 + 0x12 + lVar9))) {
              do {
                iVar3 = (uint)*(ushort *)(lVar8 + 0x4a + lVar9) * iVar10;
                iVar10 = iVar10 + 1;
                *(longlong *)
                 (param_2 + (ulonglong)*(ushort *)(lVar8 + 0x48 + lVar9) + (longlong)iVar3 + 8) =
                     *(longlong *)
                      (param_2 + (ulonglong)*(ushort *)(lVar8 + 0x48 + lVar9) + (longlong)iVar3 + 8)
                     + param_4;
              } while (iVar10 < *(char *)(lVar8 + 0x12 + lVar9));
            }
          }
          plVar5 = *(longlong **)(lVar7 + 0x10);
          iVar6 = iVar6 + 1;
          lVar8 = lVar8 + 0x58;
        } while (iVar6 < (short)plVar5[3]);
      }
      uVar2 = *(ushort *)(param_2 + 2);
      uVar4 = (ulonglong)uVar2;
      if (-1 < (short)uVar2) {
        uVar4 = *(ulonglong *)(lVar7 + 0x10);
        iVar6 = 0;
        lVar8 = (longlong)(short)uVar2 * 0x20 + *(longlong *)(uVar4 + 8);
        if (0 < *(short *)(lVar8 + 0x18)) {
          lVar9 = 0;
          do {
            lVar8 = *(longlong *)(lVar8 + 8);
            if (*(char *)(lVar9 + 0x45 + lVar8) == '\0') {
              cVar1 = *(char *)(lVar9 + 0x10 + lVar8);
              if (cVar1 == '\a') {
                iVar10 = 0;
                if ('\0' < *(char *)(lVar9 + 0x12 + lVar8)) {
                  do {
                    iVar3 = (uint)*(ushort *)(lVar9 + 0x4a + lVar8) * iVar10;
                    iVar10 = iVar10 + 1;
                    *(longlong *)
                     (param_2 + (ulonglong)*(ushort *)(lVar9 + 0x48 + lVar8) + (longlong)iVar3) =
                         *(longlong *)
                          (param_2 + (ulonglong)*(ushort *)(lVar9 + 0x48 + lVar8) + (longlong)iVar3)
                         + param_4;
                  } while (iVar10 < *(char *)(lVar9 + 0x12 + lVar8));
                }
              }
              else if ((cVar1 == '\x1a') && (iVar10 = 0, '\0' < *(char *)(lVar9 + 0x12 + lVar8))) {
                do {
                  iVar3 = (uint)*(ushort *)(lVar9 + 0x4a + lVar8) * iVar10;
                  iVar10 = iVar10 + 1;
                  *(longlong *)
                   (param_2 + (ulonglong)*(ushort *)(lVar9 + 0x48 + lVar8) + (longlong)iVar3 + 8) =
                       *(longlong *)
                        (param_2 +
                        (ulonglong)*(ushort *)(lVar9 + 0x48 + lVar8) + (longlong)iVar3 + 8) +
                       param_4;
                } while (iVar10 < *(char *)(lVar9 + 0x12 + lVar8));
              }
            }
            iVar6 = iVar6 + 1;
            lVar9 = lVar9 + 0x58;
            lVar8 = (longlong)*(short *)(param_2 + 2) * 0x20 +
                    *(longlong *)(*(longlong *)(lVar7 + 0x10) + 8);
            uVar4 = (ulonglong)(uint)(int)*(short *)(lVar8 + 0x18);
          } while (iVar6 < *(short *)(lVar8 + 0x18));
        }
      }
      return CONCAT71((int7)(uVar4 >> 8),1);
    }
  }
  return in_RAX & 0xffffffffffffff00;
}



// ===== sub_3E620  ElReader_ParseBool  size=233 =====

uint ElReader_ParseBool(undefined8 param_1,undefined1 *param_2,wchar_t *param_3)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = _wcsicmp(param_3,L"y");
  if (iVar1 != 0) {
    iVar1 = _wcsicmp(param_3,L"yes");
    if (iVar1 != 0) {
      iVar1 = _wcsicmp(param_3,L"t");
      if (iVar1 != 0) {
        iVar1 = _wcsicmp(param_3,L"true");
        if (iVar1 != 0) {
          iVar1 = _wcsicmp(param_3,L"n");
          if (iVar1 != 0) {
            iVar1 = _wcsicmp(param_3,L"no");
            if (iVar1 != 0) {
              iVar1 = _wcsicmp(param_3,L"f");
              if (iVar1 != 0) {
                uVar2 = _wcsicmp(param_3,L"false");
                if (uVar2 != 0) {
                  return uVar2 & 0xffffff00;
                }
              }
            }
          }
          *param_2 = 0;
          return 1;
        }
      }
    }
  }
  *param_2 = 1;
  return 1;
}



// ===== sub_3E710  ElReader_TrimWide  size=250 =====

void ElReader_TrimWide(undefined8 param_1,wint_t *param_2,int param_3,wint_t *param_4)

{
  wint_t wVar1;
  int iVar2;
  ulonglong uVar3;
  wint_t *pwVar4;
  
  if ((param_2 != (wint_t *)0x0) && (0 < param_3)) {
    if ((param_4 != (wint_t *)0x0) && (*param_4 != 0)) {
      uVar3 = 0xffffffffffffffff;
      pwVar4 = param_4;
      do {
        if (uVar3 == 0) break;
        uVar3 = uVar3 - 1;
        wVar1 = *pwVar4;
        pwVar4 = pwVar4 + 1;
      } while (wVar1 != 0);
      iVar2 = iswspace(param_4[~uVar3 - 2]);
      for (pwVar4 = param_4 + (~uVar3 - 2); (iVar2 != 0 && (pwVar4 != param_4));
          pwVar4 = pwVar4 + -1) {
        iVar2 = iswspace(pwVar4[-1]);
      }
      iVar2 = iswspace(*param_4);
      for (; (iVar2 != 0 && (*param_4 != 0)); param_4 = param_4 + 1) {
        iVar2 = iswspace(param_4[1]);
      }
      while ((param_4 < pwVar4 + 1 && (param_3 = param_3 + -1, 0 < param_3))) {
        wVar1 = *param_4;
        param_4 = param_4 + 1;
        *param_2 = wVar1;
        param_2 = param_2 + 1;
      }
      *param_2 = 0;
      return;
    }
    *param_2 = 0;
  }
  return;
}



// ===== sub_3E810  ElReader_LooksNumeric  size=123 =====

ulonglong ElReader_LooksNumeric(undefined8 param_1,ushort *param_2)

{
  ushort uVar1;
  bool bVar2;
  int iVar3;
  ulonglong in_RAX;
  undefined4 extraout_var;
  ulonglong uVar4;
  ushort *puVar5;
  
  if (param_2 != (ushort *)0x0) {
    uVar1 = *param_2;
    in_RAX = (ulonglong)uVar1;
    if ((uVar1 != 0) && (uVar1 != 0x2e)) {
      bVar2 = false;
      do {
        puVar5 = param_2;
        iVar3 = iswdigit((wint_t)in_RAX);
        uVar4 = CONCAT44(extraout_var,iVar3);
        if (iVar3 == 0) {
          if (*puVar5 != 0x2e) goto LAB_7ff6ce73e847;
LAB_7ff6ce73e85a:
          bVar2 = true;
        }
        else if (*puVar5 == 0x2e) goto LAB_7ff6ce73e85a;
        in_RAX = (ulonglong)puVar5[1];
        param_2 = puVar5 + 1;
      } while (puVar5[1] != 0);
      uVar4 = 0;
      if ((bVar2) && (*puVar5 != 0x2e)) {
        return 1;
      }
LAB_7ff6ce73e847:
      return uVar4 & 0xffffffffffffff00;
    }
  }
  return in_RAX & 0xffffffffffffff00;
}



// ===== sub_3E890  ElReader_SplitFirst  size=154 =====

wchar_t * ElReader_SplitFirst(wchar_t *param_1,wchar_t param_2,short *param_3,short param_4)

{
  wchar_t *pwVar1;
  longlong lVar2;
  
  memset(param_3,0,(longlong)param_4 * 2);
  if (param_1 != (wchar_t *)0x0) {
    pwVar1 = wcschr(param_1,param_2);
    if (pwVar1 != (wchar_t *)0x0) {
      lVar2 = (longlong)pwVar1 - (longlong)param_1 >> 1;
      if (param_4 + -1 < lVar2) {
        lVar2 = (longlong)(param_4 + -1);
      }
      WideString_CopyHelper(param_3,(int)lVar2,(longlong)param_1);
      return pwVar1 + 1;
    }
    WideString_CopyHelper(param_3,param_4 + -1,(longlong)param_1);
  }
  return (wchar_t *)0x0;
}



// ===== sub_3E930  ElReader_FindChildElementIndex  size=113 =====

ulonglong ElReader_FindChildElementIndex(undefined8 param_1,wchar_t *param_2,longlong param_3)

{
  int iVar1;
  longlong lVar2;
  ushort uVar3;
  
  lVar2 = *(longlong *)(param_3 + 0x10);
  uVar3 = 0;
  if (0 < *(short *)(lVar2 + 0x1a)) {
    do {
      iVar1 = _wcsicmp(param_2,*(wchar_t **)
                                ((longlong)(short)uVar3 * 0x20 + *(longlong *)(lVar2 + 8)));
      if (iVar1 == 0) {
        return (ulonglong)uVar3;
      }
      lVar2 = *(longlong *)(param_3 + 0x10);
      uVar3 = uVar3 + 1;
    } while ((short)uVar3 < *(short *)(lVar2 + 0x1a));
  }
  return 0xffffffff;
}



// ===== sub_3E9B0  ElReader_FindElementIndex  size=105 =====

char ElReader_FindElementIndex(undefined8 param_1,wchar_t *param_2,longlong param_3)

{
  int iVar1;
  char cVar2;
  
  cVar2 = '\0';
  if ('\0' < *(char *)(param_3 + 0x18)) {
    do {
      iVar1 = _wcsicmp(param_2,*(wchar_t **)((longlong)cVar2 * 0x38 + *(longlong *)(param_3 + 0x10))
                      );
      if (iVar1 == 0) {
        return cVar2;
      }
      cVar2 = cVar2 + '\x01';
    } while (cVar2 < *(char *)(param_3 + 0x18));
  }
  return -1;
}



// ===== sub_3EA20  ElReader_FindNameIndex8  size=93 =====

char ElReader_FindNameIndex8(undefined8 param_1,wchar_t *param_2,longlong param_3,char param_4)

{
  int iVar1;
  char cVar2;
  
  cVar2 = '\0';
  if ('\0' < param_4) {
    do {
      iVar1 = _wcsicmp(*(wchar_t **)(param_3 + (longlong)cVar2 * 8),param_2);
      if (iVar1 == 0) {
        return cVar2;
      }
      cVar2 = cVar2 + '\x01';
    } while (cVar2 < param_4);
  }
  return -1;
}



// ===== sub_3EA80  ElReader_FindNameIndex8Out  size=148 =====

ulonglong ElReader_FindNameIndex8Out
                    (undefined8 param_1,char *param_2,wchar_t *param_3,longlong param_4,
                    char *param_5)

{
  int iVar1;
  ulonglong in_RAX;
  ulonglong uVar2;
  undefined4 extraout_var;
  char cVar3;
  
  if (0x7f < *(short *)(param_4 + 0x40)) {
    return in_RAX & 0xffffffffffffff00;
  }
  cVar3 = '\0';
  do {
    uVar2 = (ulonglong)(uint)(int)cVar3;
    if (*(short *)(param_4 + 0x40) <= (short)cVar3) break;
    iVar1 = _wcsicmp(*(wchar_t **)(*(longlong *)(param_4 + 0x38) + (longlong)cVar3 * 8),param_3);
    uVar2 = CONCAT44(extraout_var,iVar1);
    if (iVar1 == 0) {
      if (-1 < cVar3) {
        *param_2 = cVar3;
        if (param_5 != (char *)0x0) {
          *param_5 = cVar3;
        }
        return CONCAT71((int7)((ulonglong)param_5 >> 8),1);
      }
      break;
    }
    cVar3 = cVar3 + '\x01';
  } while (-1 < cVar3);
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_3EB20  ElReader_FindNameIndex16Out  size=165 =====

undefined8
ElReader_FindNameIndex16Out
          (undefined8 param_1,short *param_2,wchar_t *param_3,longlong param_4,short *param_5)

{
  int iVar1;
  short sVar2;
  
  if (0x7fff < *(short *)(param_4 + 0x40)) {
    return 0;
  }
  sVar2 = 0;
  while( true ) {
    if (*(short *)(param_4 + 0x40) <= sVar2) {
      return 0;
    }
    iVar1 = _wcsicmp(*(wchar_t **)(*(longlong *)(param_4 + 0x38) + (longlong)sVar2 * 8),param_3);
    if (iVar1 == 0) break;
    sVar2 = sVar2 + 1;
    if (sVar2 < 0) {
      return 0;
    }
  }
  if (sVar2 < 0) {
    return 0;
  }
  *param_2 = sVar2;
  if (param_5 != (short *)0x0) {
    *param_5 = sVar2;
  }
  return 1;
}



// ===== sub_3EBD0  ElReader_FindNameIndex16  size=151 =====

ulonglong ElReader_FindNameIndex16
                    (undefined8 param_1,short *param_2,wchar_t *param_3,longlong param_4)

{
  int iVar1;
  ulonglong uVar2;
  undefined4 extraout_var;
  short sVar3;
  
  uVar2 = 0x7fff;
  if (0x7fff < *(short *)(param_4 + 0x40)) {
    return 0x7f00;
  }
  sVar3 = 0;
  do {
    if (*(short *)(param_4 + 0x40) <= sVar3) break;
    iVar1 = _wcsicmp(*(wchar_t **)(*(longlong *)(param_4 + 0x38) + (longlong)sVar3 * 8),param_3);
    uVar2 = CONCAT44(extraout_var,iVar1);
    if (iVar1 == 0) {
      if (-1 < sVar3) {
        *param_2 = sVar3;
        return CONCAT71((int7)(uVar2 >> 8),1);
      }
      break;
    }
    sVar3 = sVar3 + 1;
  } while (-1 < sVar3);
  return uVar2 & 0xffffffffffffff00;
}



// ===== sub_3EC70  ElReader_FindNestedColumnIndex  size=111 =====

undefined8
ElReader_FindNestedColumnIndex(longlong param_1,short *param_2,wchar_t *param_3,longlong param_4)

{
  char cVar1;
  ushort uVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  uVar2 = *(ushort *)(param_4 + 0x42);
  uVar4 = (ulonglong)uVar2;
  if (((0 < (short)uVar2) && ((short)uVar2 < *(short *)(param_1 + 0x10))) &&
     (cVar1 = *(char *)(param_4 + 0x44), '\0' < cVar1)) {
    uVar4 = *(ulonglong *)(param_1 + 8);
    lVar3 = *(longlong *)(uVar4 + (longlong)(short)uVar2 * 8);
    if ((cVar1 < *(char *)(lVar3 + 0x18)) && (lVar3 != 0)) {
      uVar4 = ElReader_FindChildElementIndex
                        (param_1,param_3,(longlong)cVar1 * 0x38 + *(longlong *)(lVar3 + 0x10));
      if (-1 < (short)uVar4) {
        *param_2 = (short)uVar4;
        return CONCAT71((int7)(uVar4 >> 8),1);
      }
    }
  }
  return uVar4 & 0xffffffffffffff00;
}



// ===== sub_3ECE0  ElReader_ParseVersion  size=450 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ParseVersion(undefined8 param_1,undefined2 *param_2,wchar_t *param_3)

{
  wint_t *pwVar1;
  wint_t wVar2;
  int iVar3;
  wchar_t *pwVar4;
  wchar_t *pwVar5;
  undefined4 extraout_var;
  undefined4 extraout_var_00;
  undefined4 extraout_var_01;
  ulonglong uVar6;
  longlong lVar7;
  wint_t *pwVar8;
  undefined1 auStack_c8 [32];
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined4 local_70;
  undefined2 local_6c;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined4 local_30;
  undefined2 local_2c;
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_c8;
  local_a8 = 0;
  local_a0 = 0;
  local_98 = 0;
  local_90 = 0;
  local_88 = 0;
  local_80 = 0;
  local_78 = 0;
  local_70 = 0;
  local_6c = 0;
  pwVar4 = (wchar_t *)0x0;
  if (param_3 != (wchar_t *)0x0) {
    pwVar4 = wcschr(param_3,L'.');
    if (pwVar4 == (wchar_t *)0x0) {
      WideString_CopyHelper((short *)&local_a8,0x1e,(longlong)param_3);
      pwVar4 = (wchar_t *)0x0;
    }
    else {
      lVar7 = (longlong)pwVar4 - (longlong)param_3 >> 1;
      if (0x1e < lVar7) {
        lVar7 = 0x1e;
      }
      WideString_CopyHelper((short *)&local_a8,(int)lVar7,(longlong)param_3);
      pwVar4 = pwVar4 + 1;
    }
  }
  local_68 = 0;
  local_60 = 0;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_40 = 0;
  local_38 = 0;
  local_30 = 0;
  local_2c = 0;
  if (pwVar4 != (wchar_t *)0x0) {
    pwVar5 = wcschr(pwVar4,L'.');
    if (pwVar5 == (wchar_t *)0x0) {
      iVar3 = 0x1e;
    }
    else {
      lVar7 = (longlong)pwVar5 - (longlong)pwVar4 >> 1;
      if (0x1e < lVar7) {
        lVar7 = 0x1e;
      }
      iVar3 = (int)lVar7;
    }
    WideString_CopyHelper((short *)&local_68,iVar3,(longlong)pwVar4);
  }
  pwVar8 = (wint_t *)&local_a8;
  if (((wchar_t)local_a8 == L'-') || ((wchar_t)local_a8 == L'+')) {
    pwVar8 = (wint_t *)((longlong)&local_a8 + 2);
  }
  wVar2 = *pwVar8;
  while (wVar2 != 0) {
    iVar3 = iswdigit(wVar2);
    uVar6 = CONCAT44(extraout_var,iVar3);
    if (iVar3 == 0) goto LAB_7ff6ce73ee9e;
    pwVar1 = pwVar8 + 1;
    pwVar8 = pwVar8 + 1;
    wVar2 = *pwVar1;
  }
  pwVar8 = (wint_t *)&local_68;
  if (((wchar_t)local_68 == L'-') || ((wchar_t)local_68 == L'+')) {
    pwVar8 = (wint_t *)((longlong)&local_68 + 2);
  }
  wVar2 = *pwVar8;
  while( true ) {
    if (wVar2 == 0) {
      iVar3 = _wtoi((wchar_t *)&local_a8);
      *param_2 = (short)iVar3;
      iVar3 = _wtoi((wchar_t *)&local_68);
      param_2[1] = (short)iVar3;
      return CONCAT71((int7)(CONCAT44(extraout_var_01,iVar3) >> 8),1);
    }
    iVar3 = iswdigit(wVar2);
    uVar6 = CONCAT44(extraout_var_00,iVar3);
    if (iVar3 == 0) break;
    wVar2 = pwVar8[1];
    pwVar8 = pwVar8 + 1;
  }
LAB_7ff6ce73ee9e:
  return uVar6 & 0xffffffffffffff00;
}



// ===== sub_3EEB0  ElReader_AllocWideBytes  size=50 =====

void ElReader_AllocWideBytes(undefined8 param_1,longlong param_2)

{
  undefined **ppuVar1;
  
  ppuVar1 = DataReader_GetAllocator(1);
                    /* WARNING: Could not recover jumptable at 0x7ff6ce73eedf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)*ppuVar1)
            (ppuVar1,param_2 * 2,
             L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
             ,0x48);
  return;
}



// ===== sub_3EEF0  ElReader_Vsnwprintf  size=123 =====

int ElReader_Vsnwprintf(wchar_t *param_1,ulonglong param_2,wchar_t *param_3,undefined8 param_4)

{
  ulonglong _Count;
  int iVar1;
  int iVar2;
  undefined8 local_res20;
  
  iVar1 = 0;
  if ((param_2 == 0) || (0x7fffffff < param_2)) {
    iVar1 = -0x7ff8ffa9;
  }
  if (-1 < iVar1) {
    _Count = param_2 - 1;
    local_res20 = param_4;
    iVar2 = _vsnwprintf(param_1,_Count,param_3,(va_list)&local_res20);
    if ((iVar2 < 0) || (_Count < (ulonglong)(longlong)iVar2)) {
      param_1[_Count] = L'\0';
      iVar1 = -0x7ff8ff86;
    }
    else {
      iVar1 = 0;
      if ((longlong)iVar2 == _Count) {
        param_1[_Count] = L'\0';
        return 0;
      }
    }
  }
  return iVar1;
}



// ===== sub_3EF70  ElReader_Constructor  size=31 =====

undefined8 * ElReader_Constructor(undefined8 *param_1)

{
  *param_1 = &PTR_ElReader_Initialize_7ff6ce752d90;
  param_1[1] = 0;
  *(undefined2 *)(param_1 + 2) = 0;
  param_1[3] = 0;
  *(undefined1 *)(param_1 + 4) = 0;
  return param_1;
}



// ===== sub_3EF90  ElReader_PackStrings  size=1364 =====

ulonglong ElReader_PackStrings
                    (undefined8 param_1,char *param_2,longlong param_3,longlong param_4,int *param_5
                    ,char param_6)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  short *psVar4;
  ulonglong in_RAX;
  longlong lVar5;
  ulonglong uVar6;
  undefined **ppuVar7;
  int iVar8;
  int iVar9;
  longlong *plVar10;
  int *piVar11;
  longlong lVar12;
  longlong lVar13;
  longlong *plVar14;
  int local_48;
  int local_44;
  longlong local_38;
  
  if (param_2 != (char *)0x0) {
    in_RAX = 0;
    if (((*param_2 != -1) && (*(short *)(param_2 + 4) != 0)) && (param_4 != 0)) {
      local_44 = 0;
      lVar5 = (longlong)*param_2 * 0x38 + *(longlong *)(param_3 + 0x10);
      plVar14 = (longlong *)0x0;
      plVar10 = *(longlong **)(lVar5 + 0x10);
      if (0 < (short)plVar10[3]) {
        lVar12 = 0;
        do {
          iVar9 = 0;
          if (((*(char *)(lVar5 + 8) == '\x01') || (*(char *)(lVar12 + 0x11 + *plVar10) == '\0')) &&
             (lVar13 = *plVar10, *(char *)(lVar12 + 0x45 + lVar13) == '\0')) {
            cVar1 = *(char *)(lVar12 + 0x10 + lVar13);
            if (cVar1 == '\a') {
              local_38 = 0;
              local_48 = 0;
              if ('\0' < *(char *)(lVar12 + 0x12 + lVar13)) {
                do {
                  uVar2 = *(ushort *)(lVar12 + 0x4a + lVar13);
                  uVar3 = *(ushort *)(lVar12 + 0x48 + lVar13);
                  psVar4 = *(short **)
                            (param_2 + (ulonglong)uVar3 + (longlong)(int)((uint)uVar2 * local_48));
                  uVar6 = WideString_Length(psVar4);
                  iVar9 = (int)uVar6 + 1;
                  ElReader_Vsnwprintf((wchar_t *)(*param_5 + param_4),(longlong)iVar9,L"%s",psVar4);
                  *(longlong *)
                   (param_2 +
                   (ulonglong)*(ushort *)(lVar12 + 0x48 + lVar13) +
                   (ulonglong)*(ushort *)(lVar12 + 0x4a + lVar13) * local_38) = *param_5 + param_4;
                  *param_5 = *param_5 + iVar9 * 2;
                  ppuVar7 = DataReader_GetAllocator(1);
                  (**(code **)(*ppuVar7 + 0x10))(ppuVar7,psVar4,L"src\\ElReaderImpl.cpp",0x2fc);
                  if (param_6 == '\x01') {
                    plVar14 = (longlong *)
                              (param_2 + (ulonglong)uVar3 + (longlong)(int)((uint)uVar2 * local_48))
                    ;
                  }
                  local_38 = local_38 + 1;
                  local_48 = local_48 + 1;
                } while (local_48 < *(char *)(lVar12 + 0x12 + lVar13));
              }
            }
            else if ((cVar1 == '\x1a') && ('\0' < *(char *)(lVar12 + 0x12 + lVar13))) {
              do {
                piVar11 = (int *)(param_2 +
                                 (ulonglong)*(ushort *)(lVar12 + 0x48 + lVar13) +
                                 (longlong)(int)((uint)*(ushort *)(lVar12 + 0x4a + lVar13) * iVar9))
                ;
                psVar4 = *(short **)(piVar11 + 2);
                if (psVar4 == (short *)0x0) {
                  if ((param_6 == '\x01') && (plVar14 != (longlong *)0x0)) {
                    psVar4 = (short *)*plVar14;
                    uVar6 = WideString_Length(psVar4);
                    iVar8 = (int)uVar6 + 1;
                    *piVar11 = iVar8 * 2;
                    ElReader_Vsnwprintf((wchar_t *)(*param_5 + param_4),(longlong)iVar8,L"%s",psVar4
                                       );
                    *(longlong *)(piVar11 + 2) = *param_5 + param_4;
                  }
                }
                else {
                  uVar6 = WideString_Length(psVar4);
                  ElReader_Vsnwprintf((wchar_t *)(*param_5 + param_4),(longlong)((int)uVar6 + 1),
                                      L"%s",psVar4);
                  *(longlong *)(piVar11 + 2) = *param_5 + param_4;
                  *param_5 = *param_5 + *piVar11;
                  ppuVar7 = DataReader_GetAllocator(1);
                  (**(code **)(*ppuVar7 + 0x10))(ppuVar7,psVar4,L"src\\ElReaderImpl.cpp",0x313);
                }
                iVar9 = iVar9 + 1;
              } while (iVar9 < *(char *)(lVar12 + 0x12 + lVar13));
            }
          }
          lVar12 = lVar12 + 0x58;
          plVar10 = *(longlong **)(lVar5 + 0x10);
          local_44 = local_44 + 1;
        } while (local_44 < (short)plVar10[3]);
      }
      uVar2 = *(ushort *)(param_2 + 2);
      uVar6 = (ulonglong)uVar2;
      if (param_6 == '\x01') {
        plVar14 = (longlong *)0x0;
      }
      if (-1 < (short)uVar2) {
        uVar6 = *(ulonglong *)(lVar5 + 0x10);
        local_48 = 0;
        lVar12 = (longlong)(short)uVar2 * 0x20 + *(longlong *)(uVar6 + 8);
        if (0 < *(short *)((longlong)(short)uVar2 * 0x20 + 0x18 + *(longlong *)(uVar6 + 8))) {
          lVar13 = 0;
          do {
            iVar9 = 0;
            lVar12 = *(longlong *)(lVar12 + 8);
            if (*(char *)(lVar13 + 0x45 + lVar12) == '\0') {
              cVar1 = *(char *)(lVar13 + 0x10 + lVar12);
              if (cVar1 == '\a') {
                local_44 = 0;
                if ('\0' < *(char *)(lVar13 + 0x12 + lVar12)) {
                  do {
                    plVar10 = (longlong *)
                              (param_2 +
                              (ulonglong)*(ushort *)(lVar13 + 0x48 + lVar12) +
                              (longlong)(int)((uint)*(ushort *)(lVar13 + 0x4a + lVar12) * local_44))
                    ;
                    psVar4 = (short *)*plVar10;
                    uVar6 = WideString_Length(psVar4);
                    iVar9 = (int)uVar6 + 1;
                    ElReader_Vsnwprintf((wchar_t *)(*param_5 + param_4),(longlong)iVar9,L"%s",psVar4
                                       );
                    *plVar10 = *param_5 + param_4;
                    *param_5 = *param_5 + iVar9 * 2;
                    ppuVar7 = DataReader_GetAllocator(1);
                    (**(code **)(*ppuVar7 + 0x10))(ppuVar7,psVar4,L"src\\ElReaderImpl.cpp",0x33e);
                    if (param_6 == '\x01') {
                      plVar14 = plVar10;
                    }
                    local_44 = local_44 + 1;
                  } while (local_44 < *(char *)(lVar13 + 0x12 + lVar12));
                }
              }
              else if ((cVar1 == '\x1a') && ('\0' < *(char *)(lVar13 + 0x12 + lVar12))) {
                do {
                  piVar11 = (int *)(param_2 +
                                   (ulonglong)*(ushort *)(lVar13 + 0x48 + lVar12) +
                                   (longlong)
                                   (int)((uint)*(ushort *)(lVar13 + 0x4a + lVar12) * iVar9));
                  psVar4 = *(short **)(piVar11 + 2);
                  if (psVar4 == (short *)0x0) {
                    if ((param_6 == '\x01') && (plVar14 != (longlong *)0x0)) {
                      psVar4 = (short *)*plVar14;
                      uVar6 = WideString_Length(psVar4);
                      iVar8 = (int)uVar6 + 1;
                      *piVar11 = iVar8 * 2;
                      ElReader_Vsnwprintf((wchar_t *)(*param_5 + param_4),(longlong)iVar8,L"%s",
                                          psVar4);
                      *(longlong *)(piVar11 + 2) = *param_5 + param_4;
                    }
                  }
                  else {
                    uVar6 = WideString_Length(psVar4);
                    ElReader_Vsnwprintf((wchar_t *)(*param_5 + param_4),(longlong)((int)uVar6 + 1),
                                        L"%s",psVar4);
                    *(longlong *)(piVar11 + 2) = *param_5 + param_4;
                    *param_5 = *param_5 + *piVar11;
                    ppuVar7 = DataReader_GetAllocator(1);
                    (**(code **)(*ppuVar7 + 0x10))(ppuVar7,psVar4,L"src\\ElReaderImpl.cpp",0x355);
                  }
                  iVar9 = iVar9 + 1;
                } while (iVar9 < *(char *)(lVar13 + 0x12 + lVar12));
              }
            }
            local_48 = local_48 + 1;
            lVar12 = (longlong)*(short *)(param_2 + 2) * 0x20 +
                     *(longlong *)(*(longlong *)(lVar5 + 0x10) + 8);
            lVar13 = lVar13 + 0x58;
            uVar6 = (ulonglong)(uint)(int)*(short *)(lVar12 + 0x18);
          } while (local_48 < *(short *)(lVar12 + 0x18));
        }
      }
      return CONCAT71((int7)(uVar6 >> 8),1);
    }
  }
  return in_RAX & 0xffffffffffffff00;
}



// ===== sub_3F4F0  ElReader_UnpackStrings  size=956 =====

void ElReader_UnpackStrings(undefined8 param_1,char *param_2,longlong param_3)

{
  char *pcVar1;
  char cVar2;
  short *psVar3;
  size_t sVar4;
  int iVar5;
  longlong lVar6;
  ulonglong uVar7;
  undefined **ppuVar8;
  wchar_t *pwVar9;
  longlong *plVar10;
  uint uVar11;
  longlong lVar12;
  longlong lVar13;
  longlong lVar14;
  ulonglong uVar15;
  int local_res10;
  int local_res20;
  
  if (((param_2 != (char *)0x0) && (*param_2 != -1)) && (*(short *)(param_2 + 4) != 0)) {
    lVar6 = (longlong)*param_2 * 0x38 + *(longlong *)(param_3 + 0x10);
    local_res20 = 0;
    plVar10 = *(longlong **)(lVar6 + 0x10);
    if (0 < (short)plVar10[3]) {
      lVar13 = 0;
      do {
        uVar15 = 0;
        if (((*(char *)(lVar6 + 8) == '\x01') || (*(char *)(lVar13 + 0x11 + *plVar10) == '\0')) &&
           (lVar14 = *plVar10, *(char *)(lVar13 + 0x45 + lVar14) == '\0')) {
          cVar2 = *(char *)(lVar13 + 0x10 + lVar14);
          if (cVar2 == '\a') {
            local_res10 = 0;
            if ('\0' < *(char *)(lVar13 + 0x12 + lVar14)) {
              do {
                psVar3 = *(short **)
                          (param_2 +
                          (ulonglong)*(ushort *)(lVar13 + 0x48 + lVar14) +
                          *(ushort *)(lVar13 + 0x4a + lVar14) * uVar15);
                uVar7 = WideString_Length(psVar3);
                ppuVar8 = DataReader_GetAllocator(1);
                uVar7 = (ulonglong)((int)uVar7 + 1);
                sVar4 = uVar7 * 2;
                pwVar9 = (wchar_t *)
                         (**(code **)*ppuVar8)(ppuVar8,sVar4,L"src\\ElReaderImpl.cpp",0x39a);
                memset(pwVar9,0,sVar4);
                ElReader_Vsnwprintf(pwVar9,uVar7,L"%s",psVar3);
                lVar12 = *(ushort *)(lVar13 + 0x4a + lVar14) * uVar15;
                uVar15 = uVar15 + 1;
                *(wchar_t **)(param_2 + (ulonglong)*(ushort *)(lVar13 + 0x48 + lVar14) + lVar12) =
                     pwVar9;
                local_res10 = local_res10 + 1;
              } while (local_res10 < *(char *)(lVar13 + 0x12 + lVar14));
            }
          }
          else if ((cVar2 == '\x1a') && ('\0' < *(char *)(lVar13 + 0x12 + lVar14))) {
            do {
              uVar7 = (ulonglong)*(ushort *)(lVar13 + 0x48 + lVar14);
              iVar5 = (uint)*(ushort *)(lVar13 + 0x4a + lVar14) * (int)uVar15;
              uVar11 = (int)uVar15 + 1;
              uVar15 = (ulonglong)uVar11;
              pcVar1 = param_2 + uVar7 + 8 + (longlong)iVar5;
              pcVar1[0] = '\0';
              pcVar1[1] = '\0';
              pcVar1[2] = '\0';
              pcVar1[3] = '\0';
              pcVar1[4] = '\0';
              pcVar1[5] = '\0';
              pcVar1[6] = '\0';
              pcVar1[7] = '\0';
              pcVar1 = param_2 + uVar7 + (longlong)iVar5;
              pcVar1[0] = '\0';
              pcVar1[1] = '\0';
              pcVar1[2] = '\0';
              pcVar1[3] = '\0';
            } while ((int)uVar11 < (int)*(char *)(lVar13 + 0x12 + lVar14));
          }
        }
        local_res20 = local_res20 + 1;
        lVar13 = lVar13 + 0x58;
        plVar10 = *(longlong **)(lVar6 + 0x10);
      } while (local_res20 < (short)plVar10[3]);
    }
    if (-1 < *(short *)(param_2 + 2)) {
      local_res20 = 0;
      lVar13 = (longlong)*(short *)(param_2 + 2) * 0x20 +
               *(longlong *)(*(longlong *)(lVar6 + 0x10) + 8);
      if (0 < *(short *)(lVar13 + 0x18)) {
        lVar14 = 0;
        do {
          uVar15 = 0;
          lVar13 = *(longlong *)(lVar13 + 8);
          if (*(char *)(lVar14 + 0x45 + lVar13) == '\0') {
            cVar2 = *(char *)(lVar14 + 0x10 + lVar13);
            if (cVar2 == '\a') {
              local_res10 = 0;
              if ('\0' < *(char *)(lVar14 + 0x12 + lVar13)) {
                do {
                  psVar3 = *(short **)
                            (param_2 +
                            (ulonglong)*(ushort *)(lVar14 + 0x48 + lVar13) +
                            *(ushort *)(lVar14 + 0x4a + lVar13) * uVar15);
                  uVar7 = WideString_Length(psVar3);
                  ppuVar8 = DataReader_GetAllocator(1);
                  uVar7 = (ulonglong)((int)uVar7 + 1);
                  sVar4 = uVar7 * 2;
                  pwVar9 = (wchar_t *)
                           (**(code **)*ppuVar8)(ppuVar8,sVar4,L"src\\ElReaderImpl.cpp",0x3c3);
                  memset(pwVar9,0,sVar4);
                  ElReader_Vsnwprintf(pwVar9,uVar7,L"%s",psVar3);
                  lVar12 = *(ushort *)(lVar14 + 0x4a + lVar13) * uVar15;
                  uVar15 = uVar15 + 1;
                  *(wchar_t **)(param_2 + (ulonglong)*(ushort *)(lVar14 + 0x48 + lVar13) + lVar12) =
                       pwVar9;
                  local_res10 = local_res10 + 1;
                } while (local_res10 < *(char *)(lVar14 + 0x12 + lVar13));
              }
            }
            else if ((cVar2 == '\x1a') && ('\0' < *(char *)(lVar14 + 0x12 + lVar13))) {
              do {
                uVar7 = (ulonglong)*(ushort *)(lVar14 + 0x48 + lVar13);
                iVar5 = (uint)*(ushort *)(lVar14 + 0x4a + lVar13) * (int)uVar15;
                uVar11 = (int)uVar15 + 1;
                uVar15 = (ulonglong)uVar11;
                pcVar1 = param_2 + uVar7 + 8 + (longlong)iVar5;
                pcVar1[0] = '\0';
                pcVar1[1] = '\0';
                pcVar1[2] = '\0';
                pcVar1[3] = '\0';
                pcVar1[4] = '\0';
                pcVar1[5] = '\0';
                pcVar1[6] = '\0';
                pcVar1[7] = '\0';
                pcVar1 = param_2 + uVar7 + (longlong)iVar5;
                pcVar1[0] = '\0';
                pcVar1[1] = '\0';
                pcVar1[2] = '\0';
                pcVar1[3] = '\0';
              } while ((int)uVar11 < (int)*(char *)(lVar14 + 0x12 + lVar13));
            }
          }
          local_res20 = local_res20 + 1;
          lVar14 = lVar14 + 0x58;
          lVar13 = (longlong)*(short *)(param_2 + 2) * 0x20 +
                   *(longlong *)(*(longlong *)(lVar6 + 0x10) + 8);
        } while (local_res20 < *(short *)(lVar13 + 0x18));
      }
    }
  }
  return;
}



// ===== sub_3F8B0  ElReader_SerializeRecord  size=205 =====

ulonglong ElReader_SerializeRecord
                    (undefined8 param_1,undefined8 *param_2,short *param_3,int param_4,char param_5)

{
  size_t _Size;
  int iVar1;
  ulonglong uVar2;
  undefined **ppuVar3;
  wchar_t *_Dst;
  undefined4 extraout_var;
  undefined8 uVar4;
  undefined4 extraout_var_00;
  
  uVar2 = WideString_Length(param_3);
  if (param_4 < (int)uVar2) {
    uVar2 = uVar2 & 0xffffffffffffff00;
  }
  else {
    if (param_5 == '\0') {
      iVar1 = ElReader_Vsnwprintf((wchar_t *)*param_2,(longlong)(param_4 + 1),L"%s",param_3);
      uVar4 = CONCAT44(extraout_var_00,iVar1);
    }
    else {
      ppuVar3 = DataReader_GetAllocator(1);
      uVar2 = (ulonglong)((int)uVar2 + 1);
      _Size = uVar2 * 2;
      _Dst = (wchar_t *)(**(code **)*ppuVar3)(ppuVar3,_Size,L"src\\ElReaderImpl.cpp",0x78d);
      memset(_Dst,0,_Size);
      iVar1 = ElReader_Vsnwprintf(_Dst,uVar2,L"%s",param_3);
      uVar4 = CONCAT44(extraout_var,iVar1);
      *param_2 = _Dst;
    }
    uVar2 = CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
  }
  return uVar2;
}



// ===== sub_3F980  ElReader_ConvertType10  size=802 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
ElReader_ConvertType10
          (longlong param_1,longlong *param_2,wint_t *param_3,short param_4,char param_5,
          longlong *param_6,void *param_7)

{
  wchar_t wVar1;
  bool bVar2;
  int iVar3;
  undefined4 extraout_var;
  void *pvVar4;
  ulonglong uVar5;
  wchar_t *pwVar6;
  longlong lVar7;
  longlong *plVar8;
  longlong lVar9;
  undefined1 auStackY_1378 [32];
  wchar_t local_1318 [72];
  wchar_t local_1288 [72];
  wchar_t local_11f8;
  undefined1 local_11f6 [414];
  undefined8 local_1058;
  ulonglong local_58;
  
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_1378;
  if (((param_6 == (longlong *)0x0) || (param_4 < 1)) || (*(short *)(param_1 + 0x10) <= param_4)) {
    return (ulonglong)param_7 & 0xffffffffffffff00;
  }
  ElReader_TrimWide(param_1,(wint_t *)local_1318,0x46,param_3);
  lVar7 = -1;
  pvVar4 = (void *)0x0;
  pwVar6 = local_1318;
  do {
    if (lVar7 == 0) break;
    lVar7 = lVar7 + -1;
    wVar1 = *pwVar6;
    pwVar6 = pwVar6 + 1;
  } while (wVar1 != L'\0');
  if (lVar7 != -2) {
    iVar3 = _wcsicmp(L"null",local_1318);
    pvVar4 = (void *)CONCAT44(extraout_var,iVar3);
    if (iVar3 != 0) {
      pwVar6 = local_1318;
      if (local_1318[0] == L'\0') {
LAB_7ff6ce73faaa:
        uVar5 = ElReader_LooksNumeric(param_1,(ushort *)local_1318);
        if ((char)uVar5 == '\0') {
          local_11f8 = L'\0';
          memset(local_11f6,0,400);
          ElReader_Vsnwprintf(&local_11f8,0xc9,L"%s:%s",
                              **(undefined8 **)(*(longlong *)(param_1 + 8) + (longlong)param_4 * 8))
          ;
          pvVar4 = (void *)(**(code **)(*param_6 + 8))(param_6,&local_11f8,param_2);
          if ((char)pvVar4 != '\0') goto LAB_7ff6ce73fc68;
        }
        else {
          pvVar4 = *(void **)(param_1 + 8);
          lVar7 = *(longlong *)((longlong)pvVar4 + (longlong)param_4 * 8);
          if (((lVar7 != 0) && (-1 < param_5)) &&
             ((param_5 < *(char *)(lVar7 + 0x18) && (*(char *)(lVar7 + 0x28) == '\0')))) {
            lVar7 = (longlong)param_5 * 0x38 + *(longlong *)(lVar7 + 0x10);
            local_1058._0_1_ = 0;
            pvVar4 = memset((void *)((longlong)&local_1058 + 1),0,0xfff);
            plVar8 = *(longlong **)(lVar7 + 0x10);
            pwVar6 = local_1318;
            bVar2 = true;
            iVar3 = 0;
            if (0 < (short)plVar8[3]) {
              lVar9 = 0;
              do {
                pvVar4 = (void *)*plVar8;
                if (*(char *)(lVar9 + 0x11 + (longlong)pvVar4) != '\0') {
                  if (!bVar2) goto LAB_7ff6ce73fc5e;
                  pwVar6 = ElReader_SplitFirst(pwVar6,L'.',local_1288,0x47);
                  pvVar4 = (void *)ElReader_ConvertValue
                                             (param_1,(float *)(local_11f6 +
                                                               (ulonglong)
                                                               *(ushort *)
                                                                (lVar9 + (longlong)pvVar4 + 0x48) +
                                                               0x19e),local_1288,
                                              lVar9 + (longlong)pvVar4,param_6,'\0',param_7);
                  if ((char)pvVar4 == '\0') goto LAB_7ff6ce73fc5e;
                  if (pwVar6 == (wchar_t *)0x0) {
                    bVar2 = false;
                  }
                }
                plVar8 = *(longlong **)(lVar7 + 0x10);
                iVar3 = iVar3 + 1;
                lVar9 = lVar9 + 0x58;
                pvVar4 = (void *)(ulonglong)(uint)(int)(short)plVar8[3];
              } while (iVar3 < (short)plVar8[3]);
              if (!bVar2) {
                pvVar4 = *(void **)(local_11f6 +
                                   (ulonglong)*(ushort *)((longlong)plVar8 + 0x1e) + 0x19e);
                *param_2 = (longlong)pvVar4;
                goto LAB_7ff6ce73fc68;
              }
            }
          }
        }
LAB_7ff6ce73fc5e:
        return (ulonglong)pvVar4 & 0xffffffffffffff00;
      }
      do {
        iVar3 = iswdigit(*pwVar6);
        if (iVar3 == 0) goto LAB_7ff6ce73faaa;
        pwVar6 = pwVar6 + 1;
      } while (*pwVar6 != L'\0');
      pvVar4 = *(void **)(param_1 + 8);
      lVar7 = *(longlong *)((longlong)pvVar4 + (longlong)param_4 * 8);
      if ((lVar7 == 0) || (*(char *)(lVar7 + 0x28) != '\0')) goto LAB_7ff6ce73fc5e;
      pvVar4 = (void *)_wtoi64(local_1318);
      *param_2 = (longlong)pvVar4;
      goto LAB_7ff6ce73fc68;
    }
  }
  *param_2 = 0;
LAB_7ff6ce73fc68:
  return CONCAT71((int7)((ulonglong)pvVar4 >> 8),1);
}



// ===== sub_3FCB0  ElReader_ParseIntegerHelper  size=438 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ParseIntegerHelper
                    (undefined8 param_1,uint *param_2,longlong param_3,short *param_4)

{
  int iVar1;
  uint uVar2;
  wchar_t *_Str;
  undefined4 extraout_var;
  undefined4 extraout_var_00;
  undefined4 extraout_var_01;
  undefined4 extraout_var_02;
  undefined4 extraout_var_03;
  ulonglong uVar3;
  undefined1 auStack_e8 [32];
  wchar_t *local_c8;
  wchar_t local_c0 [5];
  undefined1 local_b6 [142];
  ulonglong local_28;
  
  local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_e8;
  local_c0[4] = 0;
  memset(local_b6,0,0x8c);
  local_c8 = (wchar_t *)0x0;
  builtin_wcsncpy(local_c0,L"-: ",4);
  WideString_CopyHelper(local_c0 + 4,0x47,param_3);
  _Str = wcstok_s(local_c0 + 4,local_c0,&local_c8);
  uVar3 = 0;
  if (_Str == (wchar_t *)0x0) {
LAB_7ff6ce73fe41:
    uVar3 = uVar3 & 0xffffffffffffff00;
  }
  else {
    for (; (_Str != (wchar_t *)0x0 || (*param_4 != 0)); param_4 = param_4 + 1) {
      uVar3 = 0;
      switch(*param_4) {
      case 0x44:
        if (_Str == (wchar_t *)0x0) goto LAB_7ff6ce73fe41;
        uVar2 = _wtoi(_Str);
        uVar3 = CONCAT44(extraout_var_00,uVar2);
        if (0x1e < uVar2 - 1) goto LAB_7ff6ce73fe41;
        param_2[3] = uVar2;
        break;
      case 0x4d:
        if (_Str == (wchar_t *)0x0) goto LAB_7ff6ce73fe41;
        iVar1 = _wtoi(_Str);
        uVar2 = iVar1 - 1;
        uVar3 = (ulonglong)uVar2;
        if (0xb < uVar2) goto LAB_7ff6ce73fe41;
        param_2[4] = uVar2;
        break;
      case 0x59:
        if (_Str == (wchar_t *)0x0) goto LAB_7ff6ce73fe41;
        uVar2 = _wtoi(_Str);
        uVar3 = CONCAT44(extraout_var,uVar2);
        if (9999 < uVar2) goto LAB_7ff6ce73fe41;
        param_2[5] = uVar2 - 0x76c;
        break;
      case 0x68:
        if (_Str == (wchar_t *)0x0) goto LAB_7ff6ce73fe41;
        uVar2 = _wtoi(_Str);
        uVar3 = CONCAT44(extraout_var_01,uVar2);
        if (0x17 < uVar2) goto LAB_7ff6ce73fe41;
        param_2[2] = uVar2;
        break;
      case 0x6d:
        if (_Str == (wchar_t *)0x0) goto LAB_7ff6ce73fe41;
        uVar2 = _wtoi(_Str);
        uVar3 = CONCAT44(extraout_var_02,uVar2);
        if (0x3b < uVar2) goto LAB_7ff6ce73fe41;
        param_2[1] = uVar2;
        break;
      case 0x73:
        if (_Str == (wchar_t *)0x0) goto LAB_7ff6ce73fe41;
        uVar2 = _wtoi(_Str);
        uVar3 = CONCAT44(extraout_var_03,uVar2);
        if (0x3b < uVar2) goto LAB_7ff6ce73fe41;
        *param_2 = uVar2;
      }
      _Str = wcstok_s((wchar_t *)0x0,local_c0,&local_c8);
    }
    uVar3 = 1;
  }
  return uVar3;
}



// ===== sub_3FEC0  ElReader_ParseI8  size=163 =====

undefined8
ElReader_ParseI8(undefined8 param_1,undefined1 *param_2,wchar_t *param_3,longlong param_4)

{
  wchar_t _C;
  longlong lVar1;
  longlong lVar2;
  bool bVar3;
  int iVar4;
  undefined4 extraout_var;
  longlong lVar5;
  wchar_t *pwVar6;
  
  lVar1 = *(longlong *)(param_4 + 0x28);
  lVar2 = *(longlong *)(param_4 + 0x20);
  if ((*param_3 == L'-') || (pwVar6 = param_3, *param_3 == L'+')) {
    pwVar6 = param_3 + 1;
  }
  _C = *pwVar6;
  while( true ) {
    if (_C == L'\0') {
      lVar5 = _wtoi64(param_3);
      if (((lVar5 < lVar2) || (lVar1 < lVar5)) && (bVar3 = lVar5 < lVar2, lVar5 = lVar1, bVar3)) {
        lVar5 = lVar2;
      }
      *param_2 = (char)lVar5;
      return CONCAT71((int7)((ulonglong)lVar5 >> 8),1);
    }
    iVar4 = iswdigit(_C);
    if (iVar4 == 0) break;
    _C = pwVar6[1];
    pwVar6 = pwVar6 + 1;
  }
  return CONCAT44(extraout_var,iVar4) & 0xffffffffffffff00;
}



// ===== sub_3FF70  ElReader_ParseU16  size=164 =====

undefined8
ElReader_ParseU16(undefined8 param_1,undefined2 *param_2,wchar_t *param_3,longlong param_4)

{
  wchar_t _C;
  longlong lVar1;
  longlong lVar2;
  bool bVar3;
  int iVar4;
  undefined4 extraout_var;
  longlong lVar5;
  wchar_t *pwVar6;
  
  lVar1 = *(longlong *)(param_4 + 0x28);
  lVar2 = *(longlong *)(param_4 + 0x20);
  if ((*param_3 == L'-') || (pwVar6 = param_3, *param_3 == L'+')) {
    pwVar6 = param_3 + 1;
  }
  _C = *pwVar6;
  while( true ) {
    if (_C == L'\0') {
      lVar5 = _wtoi64(param_3);
      if (((lVar5 < lVar2) || (lVar1 < lVar5)) && (bVar3 = lVar5 < lVar2, lVar5 = lVar1, bVar3)) {
        lVar5 = lVar2;
      }
      *param_2 = (short)lVar5;
      return CONCAT71((int7)((ulonglong)lVar5 >> 8),1);
    }
    iVar4 = iswdigit(_C);
    if (iVar4 == 0) break;
    _C = pwVar6[1];
    pwVar6 = pwVar6 + 1;
  }
  return CONCAT44(extraout_var,iVar4) & 0xffffffffffffff00;
}



// ===== sub_4001C  ElReader_ParseU16Thunk  size=1 =====

void ElReader_ParseU16Thunk(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}



// ===== sub_40020  ElReader_ParseI32  size=163 =====

undefined8
ElReader_ParseI32(undefined8 param_1,undefined4 *param_2,wchar_t *param_3,longlong param_4)

{
  wchar_t _C;
  longlong lVar1;
  longlong lVar2;
  bool bVar3;
  int iVar4;
  undefined4 extraout_var;
  longlong lVar5;
  wchar_t *pwVar6;
  
  lVar1 = *(longlong *)(param_4 + 0x28);
  lVar2 = *(longlong *)(param_4 + 0x20);
  if ((*param_3 == L'-') || (pwVar6 = param_3, *param_3 == L'+')) {
    pwVar6 = param_3 + 1;
  }
  _C = *pwVar6;
  while( true ) {
    if (_C == L'\0') {
      lVar5 = _wtoi64(param_3);
      if (((lVar5 < lVar2) || (lVar1 < lVar5)) && (bVar3 = lVar5 < lVar2, lVar5 = lVar1, bVar3)) {
        lVar5 = lVar2;
      }
      *param_2 = (int)lVar5;
      return CONCAT71((int7)((ulonglong)lVar5 >> 8),1);
    }
    iVar4 = iswdigit(_C);
    if (iVar4 == 0) break;
    _C = pwVar6[1];
    pwVar6 = pwVar6 + 1;
  }
  return CONCAT44(extraout_var,iVar4) & 0xffffffffffffff00;
}



// ===== sub_400D0  ElReader_ParseI64  size=163 =====

undefined8 ElReader_ParseI64(undefined8 param_1,longlong *param_2,wchar_t *param_3,longlong param_4)

{
  wchar_t _C;
  longlong lVar1;
  longlong lVar2;
  bool bVar3;
  int iVar4;
  undefined4 extraout_var;
  longlong lVar5;
  wchar_t *pwVar6;
  
  lVar1 = *(longlong *)(param_4 + 0x28);
  lVar2 = *(longlong *)(param_4 + 0x20);
  if ((*param_3 == L'-') || (pwVar6 = param_3, *param_3 == L'+')) {
    pwVar6 = param_3 + 1;
  }
  _C = *pwVar6;
  while( true ) {
    if (_C == L'\0') {
      lVar5 = _wtoi64(param_3);
      if (((lVar5 < lVar2) || (lVar1 < lVar5)) && (bVar3 = lVar5 < lVar2, lVar5 = lVar1, bVar3)) {
        lVar5 = lVar2;
      }
      *param_2 = lVar5;
      return CONCAT71((int7)((ulonglong)lVar5 >> 8),1);
    }
    iVar4 = iswdigit(_C);
    if (iVar4 == 0) break;
    _C = pwVar6[1];
    pwVar6 = pwVar6 + 1;
  }
  return CONCAT44(extraout_var,iVar4) & 0xffffffffffffff00;
}



// ===== sub_40180  ElReader_ParseFloat  size=184 =====

undefined8 ElReader_ParseFloat(undefined8 param_1,float *param_2,wchar_t *param_3,longlong param_4)

{
  wchar_t *pwVar1;
  float fVar2;
  float fVar3;
  wchar_t _C;
  int iVar4;
  undefined4 extraout_var;
  undefined8 extraout_RAX;
  wchar_t *pwVar5;
  double dVar6;
  float fVar7;
  
  fVar2 = *(float *)(param_4 + 0x30);
  fVar3 = *(float *)(param_4 + 0x34);
  if ((*param_3 == L'-') || (pwVar5 = param_3, *param_3 == L'+')) {
    pwVar5 = param_3 + 1;
  }
  _C = *pwVar5;
  while (_C != L'\0') {
    iVar4 = iswdigit(_C);
    if ((iVar4 == 0) && (*pwVar5 != L'.')) {
      return CONCAT44(extraout_var,iVar4) & 0xffffffffffffff00;
    }
    pwVar1 = pwVar5 + 1;
    pwVar5 = pwVar5 + 1;
    _C = *pwVar1;
  }
  dVar6 = _wtof(param_3);
  fVar7 = (float)dVar6;
  if (fVar2 <= fVar7) {
    if (fVar7 <= fVar3) goto LAB_7ff6ce740218;
    if (fVar2 <= fVar7) {
      fVar7 = fVar3;
      goto LAB_7ff6ce740218;
    }
  }
  fVar7 = fVar2;
LAB_7ff6ce740218:
  *param_2 = fVar7;
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}



// ===== sub_40240  ElReader_ParseType14  size=368 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ParseType14
                    (undefined8 param_1,undefined4 *param_2,wchar_t *param_3,longlong param_4)

{
  wint_t *pwVar1;
  wint_t _C;
  longlong lVar2;
  short sVar3;
  int iVar4;
  wchar_t *pwVar5;
  undefined4 extraout_var;
  longlong lVar6;
  longlong lVar7;
  wint_t *pwVar8;
  longlong *plVar9;
  uint uVar10;
  undefined1 auStack_98 [32];
  longlong local_78;
  undefined2 local_70;
  undefined2 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  ulonglong local_40;
  
  local_40 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_98;
  uVar10 = 0;
  plVar9 = &local_78;
  do {
    local_60 = 0;
    local_58 = 0;
    local_50 = 0;
    local_48 = 0;
    if (param_3 == (wchar_t *)0x0) {
LAB_7ff6ce7402e3:
      sVar3 = (short)local_60;
      param_3 = (wchar_t *)0x0;
    }
    else {
      pwVar5 = wcschr(param_3,L',');
      if (pwVar5 == (wchar_t *)0x0) {
        WideString_CopyHelper((short *)&local_60,0xf,(longlong)param_3);
        goto LAB_7ff6ce7402e3;
      }
      lVar7 = (longlong)pwVar5 - (longlong)param_3 >> 1;
      if (0xf < lVar7) {
        lVar7 = 0xf;
      }
      WideString_CopyHelper((short *)&local_60,(int)lVar7,(longlong)param_3);
      sVar3 = (short)local_60;
      param_3 = pwVar5 + 1;
    }
    lVar7 = *(longlong *)(param_4 + 0x28);
    lVar2 = *(longlong *)(param_4 + 0x20);
    pwVar8 = (wint_t *)&local_60;
    if ((sVar3 == 0x2d) || (sVar3 == 0x2b)) {
      pwVar8 = (wint_t *)((longlong)&local_60 + 2);
    }
    _C = *pwVar8;
    while (_C != 0) {
      iVar4 = iswdigit(_C);
      if (iVar4 == 0) {
        return CONCAT44(extraout_var,iVar4) & 0xffffffffffffff00;
      }
      pwVar1 = pwVar8 + 1;
      pwVar8 = pwVar8 + 1;
      _C = *pwVar1;
    }
    lVar6 = _wtoi64((wchar_t *)&local_60);
    *plVar9 = lVar6;
    if ((lVar6 < lVar2) || (lVar7 < lVar6)) {
      if (lVar6 < lVar2) {
        lVar7 = lVar2;
      }
      *plVar9 = lVar7;
    }
    uVar10 = uVar10 + 1;
    plVar9 = plVar9 + 1;
    if (2 < uVar10) {
      *param_2 = 0;
      *(undefined2 *)param_2 = (undefined2)local_78;
      *(undefined2 *)((longlong)param_2 + 2) = local_70;
      *(undefined2 *)(param_2 + 1) = local_68;
      return CONCAT71((uint7)(byte)((ushort)local_68 >> 8),1);
    }
  } while( true );
}



// ===== sub_403B0  ElReader_ParseType15  size=362 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ParseType15
                    (undefined8 param_1,undefined8 *param_2,wchar_t *param_3,longlong param_4)

{
  wint_t *pwVar1;
  wint_t _C;
  longlong lVar2;
  short sVar3;
  int iVar4;
  wchar_t *pwVar5;
  undefined4 extraout_var;
  longlong lVar6;
  longlong lVar7;
  wint_t *pwVar8;
  longlong *plVar9;
  uint uVar10;
  undefined1 auStack_98 [32];
  longlong local_78;
  undefined4 local_70;
  undefined4 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  ulonglong local_40;
  
  local_40 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_98;
  uVar10 = 0;
  plVar9 = &local_78;
  do {
    local_60 = 0;
    local_58 = 0;
    local_50 = 0;
    local_48 = 0;
    if (param_3 == (wchar_t *)0x0) {
LAB_7ff6ce740453:
      sVar3 = (short)local_60;
      param_3 = (wchar_t *)0x0;
    }
    else {
      pwVar5 = wcschr(param_3,L',');
      if (pwVar5 == (wchar_t *)0x0) {
        WideString_CopyHelper((short *)&local_60,0xf,(longlong)param_3);
        goto LAB_7ff6ce740453;
      }
      lVar7 = (longlong)pwVar5 - (longlong)param_3 >> 1;
      if (0xf < lVar7) {
        lVar7 = 0xf;
      }
      WideString_CopyHelper((short *)&local_60,(int)lVar7,(longlong)param_3);
      sVar3 = (short)local_60;
      param_3 = pwVar5 + 1;
    }
    lVar7 = *(longlong *)(param_4 + 0x28);
    lVar2 = *(longlong *)(param_4 + 0x20);
    pwVar8 = (wint_t *)&local_60;
    if ((sVar3 == 0x2d) || (sVar3 == 0x2b)) {
      pwVar8 = (wint_t *)((longlong)&local_60 + 2);
    }
    _C = *pwVar8;
    while (_C != 0) {
      iVar4 = iswdigit(_C);
      if (iVar4 == 0) {
        return CONCAT44(extraout_var,iVar4) & 0xffffffffffffff00;
      }
      pwVar1 = pwVar8 + 1;
      pwVar8 = pwVar8 + 1;
      _C = *pwVar1;
    }
    lVar6 = _wtoi64((wchar_t *)&local_60);
    *plVar9 = lVar6;
    if ((lVar6 < lVar2) || (lVar7 < lVar6)) {
      if (lVar6 < lVar2) {
        lVar7 = lVar2;
      }
      *plVar9 = lVar7;
    }
    uVar10 = uVar10 + 1;
    plVar9 = plVar9 + 1;
    if (2 < uVar10) {
      *param_2 = 0;
      *(undefined4 *)param_2 = (undefined4)local_78;
      *(undefined4 *)((longlong)param_2 + 4) = local_70;
      *(undefined4 *)(param_2 + 1) = local_68;
      return CONCAT71((uint7)(uint3)((uint)local_68 >> 8),1);
    }
  } while( true );
}



// ===== sub_40520  ElReader_ParseType16  size=366 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ParseType16
                    (undefined8 param_1,undefined2 *param_2,wchar_t *param_3,longlong param_4)

{
  wint_t *pwVar1;
  wint_t _C;
  longlong lVar2;
  short sVar3;
  int iVar4;
  wchar_t *pwVar5;
  undefined4 extraout_var;
  longlong lVar6;
  longlong lVar7;
  wint_t *pwVar8;
  longlong *plVar9;
  uint uVar10;
  undefined1 auStack_98 [32];
  longlong local_78;
  undefined1 local_70;
  undefined1 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  ulonglong local_40;
  
  local_40 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_98;
  uVar10 = 0;
  plVar9 = &local_78;
  do {
    local_60 = 0;
    local_58 = 0;
    local_50 = 0;
    local_48 = 0;
    if (param_3 == (wchar_t *)0x0) {
LAB_7ff6ce7405c3:
      sVar3 = (short)local_60;
      param_3 = (wchar_t *)0x0;
    }
    else {
      pwVar5 = wcschr(param_3,L',');
      if (pwVar5 == (wchar_t *)0x0) {
        WideString_CopyHelper((short *)&local_60,0xf,(longlong)param_3);
        goto LAB_7ff6ce7405c3;
      }
      lVar7 = (longlong)pwVar5 - (longlong)param_3 >> 1;
      if (0xf < lVar7) {
        lVar7 = 0xf;
      }
      WideString_CopyHelper((short *)&local_60,(int)lVar7,(longlong)param_3);
      sVar3 = (short)local_60;
      param_3 = pwVar5 + 1;
    }
    lVar7 = *(longlong *)(param_4 + 0x28);
    lVar2 = *(longlong *)(param_4 + 0x20);
    pwVar8 = (wint_t *)&local_60;
    if ((sVar3 == 0x2d) || (sVar3 == 0x2b)) {
      pwVar8 = (wint_t *)((longlong)&local_60 + 2);
    }
    _C = *pwVar8;
    while (_C != 0) {
      iVar4 = iswdigit(_C);
      if (iVar4 == 0) {
        return CONCAT44(extraout_var,iVar4) & 0xffffffffffffff00;
      }
      pwVar1 = pwVar8 + 1;
      pwVar8 = pwVar8 + 1;
      _C = *pwVar1;
    }
    lVar6 = _wtoi64((wchar_t *)&local_60);
    *plVar9 = lVar6;
    if ((lVar6 < lVar2) || (lVar7 < lVar6)) {
      if (lVar6 < lVar2) {
        lVar7 = lVar2;
      }
      *plVar9 = lVar7;
    }
    uVar10 = uVar10 + 1;
    plVar9 = plVar9 + 1;
    if (2 < uVar10) {
      *param_2 = 0;
      *(undefined1 *)param_2 = (undefined1)local_78;
      *(undefined1 *)((longlong)param_2 + 1) = local_70;
      *(undefined1 *)(param_2 + 1) = local_68;
      return 1;
    }
  } while( true );
}



// ===== sub_40690  ElReader_ParseJobEnum  size=424 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ParseJobEnum(undefined8 param_1,float *param_2,wchar_t *param_3,longlong param_4)

{
  wint_t *pwVar1;
  float fVar2;
  wint_t _C;
  short sVar3;
  int iVar4;
  wchar_t *pwVar5;
  undefined4 extraout_var;
  longlong lVar6;
  wint_t *pwVar7;
  uint uVar8;
  float *pfVar9;
  double dVar10;
  float fVar11;
  float fVar12;
  undefined1 auStack_a8 [32];
  float local_88 [4];
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  ulonglong local_58;
  
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_a8;
  uVar8 = 0;
  pfVar9 = local_88;
  do {
    local_78 = 0;
    local_70 = 0;
    local_68 = 0;
    local_60 = 0;
    if (param_3 == (wchar_t *)0x0) {
LAB_7ff6ce74074b:
      sVar3 = (short)local_78;
      param_3 = (wchar_t *)0x0;
    }
    else {
      pwVar5 = wcschr(param_3,L',');
      if (pwVar5 == (wchar_t *)0x0) {
        WideString_CopyHelper((short *)&local_78,0xf,(longlong)param_3);
        goto LAB_7ff6ce74074b;
      }
      lVar6 = (longlong)pwVar5 - (longlong)param_3 >> 1;
      if (0xf < lVar6) {
        lVar6 = 0xf;
      }
      WideString_CopyHelper((short *)&local_78,(int)lVar6,(longlong)param_3);
      sVar3 = (short)local_78;
      param_3 = pwVar5 + 1;
    }
    fVar12 = *(float *)(param_4 + 0x34);
    fVar2 = *(float *)(param_4 + 0x30);
    pwVar7 = (wint_t *)&local_78;
    if ((sVar3 == 0x2d) || (sVar3 == 0x2b)) {
      pwVar7 = (wint_t *)((longlong)&local_78 + 2);
    }
    _C = *pwVar7;
    while (_C != 0) {
      iVar4 = iswdigit(_C);
      if ((iVar4 == 0) && (*pwVar7 != 0x2e)) {
        return CONCAT44(extraout_var,iVar4) & 0xffffffffffffff00;
      }
      pwVar1 = pwVar7 + 1;
      pwVar7 = pwVar7 + 1;
      _C = *pwVar1;
    }
    dVar10 = _wtof((wchar_t *)&local_78);
    fVar11 = (float)dVar10;
    *pfVar9 = fVar11;
    if (fVar11 < fVar2) {
LAB_7ff6ce7407bd:
      fVar12 = fVar2;
LAB_7ff6ce7407c0:
      *pfVar9 = fVar12;
    }
    else if (fVar12 < fVar11) {
      if (fVar11 < fVar2) goto LAB_7ff6ce7407bd;
      goto LAB_7ff6ce7407c0;
    }
    uVar8 = uVar8 + 1;
    pfVar9 = pfVar9 + 1;
    if (2 < uVar8) {
      param_2[0] = 0.0;
      param_2[1] = 0.0;
      *param_2 = local_88[0];
      param_2[1] = local_88[1];
      param_2[2] = local_88[2];
      return 1;
    }
  } while( true );
}



// ===== sub_40840  ElReader_ParseType18  size=503 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ParseType18(undefined8 param_1,short *param_2,wchar_t *param_3,longlong param_4)

{
  wint_t *pwVar1;
  wint_t _C;
  longlong lVar2;
  short sVar3;
  int iVar4;
  ulonglong uVar5;
  wchar_t *pwVar6;
  undefined4 extraout_var;
  longlong lVar7;
  longlong lVar8;
  wint_t *pwVar9;
  longlong *plVar10;
  uint uVar11;
  undefined1 auStack_b8 [32];
  longlong local_98 [4];
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_b8;
  if ((*(longlong *)(param_4 + 0x20) < -0x8000) || (0x7fff < *(longlong *)(param_4 + 0x28))) {
    uVar5 = (DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_b8) & 0xffffffffffffff00;
  }
  else {
    plVar10 = local_98;
    uVar11 = 0;
    do {
      local_68 = 0;
      local_60 = 0;
      local_58 = 0;
      local_50 = 0;
      if (param_3 == (wchar_t *)0x0) {
LAB_7ff6ce74091f:
        sVar3 = (short)local_68;
        param_3 = (wchar_t *)0x0;
      }
      else {
        pwVar6 = wcschr(param_3,L',');
        if (pwVar6 == (wchar_t *)0x0) {
          WideString_CopyHelper((short *)&local_68,0xf,(longlong)param_3);
          goto LAB_7ff6ce74091f;
        }
        lVar8 = (longlong)pwVar6 - (longlong)param_3 >> 1;
        if (0xf < lVar8) {
          lVar8 = 0xf;
        }
        WideString_CopyHelper((short *)&local_68,(int)lVar8,(longlong)param_3);
        sVar3 = (short)local_68;
        param_3 = pwVar6 + 1;
      }
      lVar8 = *(longlong *)(param_4 + 0x28);
      lVar2 = *(longlong *)(param_4 + 0x20);
      pwVar9 = (wint_t *)&local_68;
      if ((sVar3 == 0x2d) || (sVar3 == 0x2b)) {
        pwVar9 = (wint_t *)((longlong)&local_68 + 2);
      }
      _C = *pwVar9;
      while (_C != 0) {
        iVar4 = iswdigit(_C);
        uVar5 = CONCAT44(extraout_var,iVar4);
        if (iVar4 == 0) goto LAB_7ff6ce7409f3;
        pwVar1 = pwVar9 + 1;
        pwVar9 = pwVar9 + 1;
        _C = *pwVar1;
      }
      lVar7 = _wtoi64((wchar_t *)&local_68);
      *plVar10 = lVar7;
      if ((lVar7 < lVar2) || (lVar8 < lVar7)) {
        if (lVar7 < lVar2) {
          lVar8 = lVar2;
        }
        *plVar10 = lVar8;
      }
      uVar11 = uVar11 + 1;
      plVar10 = plVar10 + 1;
    } while (uVar11 < 6);
    param_2[0] = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    param_2[4] = 0;
    param_2[5] = 0;
    *param_2 = (short)local_98[0];
    param_2[1] = (short)local_98[1];
    param_2[2] = (short)local_98[2];
    param_2[3] = (short)local_98[3];
    param_2[4] = (short)local_78;
    param_2[5] = (short)local_70;
    uVar5 = local_98[3];
    if ((((short)local_98[3] < (short)local_98[0]) || ((short)local_78 < (short)local_98[1])) ||
       ((short)local_70 < (short)local_98[2])) {
LAB_7ff6ce7409f3:
      uVar5 = uVar5 & 0xffffffffffffff00;
    }
    else {
      uVar5 = CONCAT71((int7)((ulonglong)local_98[3] >> 8),1);
    }
  }
  return uVar5;
}



// ===== sub_40A40  ElReader_ParseType20  size=186 =====

ulonglong ElReader_ParseType20
                    (undefined8 param_1,undefined4 *param_2,wchar_t *param_3,longlong param_4)

{
  wchar_t *pwVar1;
  wchar_t _C;
  longlong lVar2;
  longlong lVar3;
  bool bVar4;
  int iVar5;
  undefined4 extraout_var;
  longlong lVar6;
  ulonglong uVar7;
  wchar_t *pwVar8;
  
  lVar2 = *(longlong *)(param_4 + 0x28);
  lVar3 = *(longlong *)(param_4 + 0x20);
  if ((*param_3 == L'-') || (pwVar8 = param_3, *param_3 == L'+')) {
    pwVar8 = param_3 + 1;
  }
  _C = *pwVar8;
  while (_C != L'\0') {
    iVar5 = iswdigit(_C);
    uVar7 = CONCAT44(extraout_var,iVar5);
    if (iVar5 == 0) goto LAB_7ff6ce740af6;
    pwVar1 = pwVar8 + 1;
    pwVar8 = pwVar8 + 1;
    _C = *pwVar1;
  }
  lVar6 = _wtoi64(param_3);
  if (((lVar6 < lVar3) || (lVar2 < lVar6)) && (bVar4 = lVar6 < lVar3, lVar6 = lVar2, bVar4)) {
    lVar6 = lVar3;
  }
  uVar7 = lVar6 / (longlong)DAT_7ff6ce7a4000;
  if (lVar6 % (longlong)DAT_7ff6ce7a4000 == 0) {
    *param_2 = (int)lVar6;
    uVar7 = CONCAT71((int7)(uVar7 >> 8),1);
  }
  else {
LAB_7ff6ce740af6:
    uVar7 = uVar7 & 0xffffffffffffff00;
  }
  return uVar7;
}



// ===== sub_40B00  ElReader_ParseType19  size=153 =====

undefined8 ElReader_ParseType19(undefined8 param_1,undefined2 *param_2,wchar_t *param_3)

{
  wchar_t _C;
  int iVar1;
  undefined4 extraout_var;
  longlong lVar2;
  wchar_t *pwVar3;
  bool bVar4;
  
  if ((*param_3 == L'-') || (pwVar3 = param_3, *param_3 == L'+')) {
    pwVar3 = param_3 + 1;
  }
  _C = *pwVar3;
  while( true ) {
    if (_C == L'\0') {
      lVar2 = _wtoi64(param_3);
      if (((lVar2 < 0) || (0x167 < lVar2)) && (bVar4 = lVar2 < 0, lVar2 = 0x167, bVar4)) {
        lVar2 = 0;
      }
      *param_2 = (short)lVar2;
      return CONCAT71((int7)((ulonglong)lVar2 >> 8),1);
    }
    iVar1 = iswdigit(_C);
    if (iVar1 == 0) break;
    _C = pwVar3[1];
    pwVar3 = pwVar3 + 1;
  }
  return CONCAT44(extraout_var,iVar1) & 0xffffffffffffff00;
}



// ===== sub_40BA0  ElReader_CopyWideString  size=92 =====

ulonglong ElReader_CopyWideString
                    (undefined8 param_1,undefined8 *param_2,short *param_3,longlong param_4,
                    char param_5)

{
  undefined8 *puVar1;
  undefined8 *local_res10 [3];
  
  local_res10[0] = param_2;
  puVar1 = (undefined8 *)
           ElReader_SerializeRecord
                     (param_1,local_res10,param_3,(int)*(short *)(param_4 + 0x28),param_5);
  if ((char)puVar1 == '\0') {
    return (ulonglong)puVar1;
  }
  if (param_5 != '\0') {
    *param_2 = local_res10[0];
    puVar1 = local_res10[0];
  }
  return CONCAT71((int7)((ulonglong)puVar1 >> 8),1);
}



// ===== sub_40C00  ElReader_ConvertType11  size=479 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ConvertType11
                    (longlong param_1,short *param_2,wchar_t *param_3,longlong param_4,
                    longlong *param_5,void *param_6)

{
  wchar_t wVar1;
  int iVar2;
  wchar_t *pwVar3;
  void *pvVar4;
  wchar_t *pwVar5;
  undefined4 extraout_var;
  ulonglong uVar6;
  longlong lVar7;
  short sVar8;
  undefined1 auStackY_1c8 [32];
  wchar_t local_178 [72];
  wchar_t local_e8 [72];
  ulonglong local_58;
  
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_1c8;
  pvVar4 = param_6;
  if (param_3 != (wchar_t *)0x0) {
    lVar7 = -1;
    pvVar4 = (void *)0x0;
    pwVar3 = param_3;
    do {
      if (lVar7 == 0) break;
      lVar7 = lVar7 + -1;
      wVar1 = *pwVar3;
      pwVar3 = pwVar3 + 1;
    } while (wVar1 != L'\0');
    if (lVar7 != -2) {
      sVar8 = *(short *)(param_4 + 0x42);
      if (sVar8 != 0) {
LAB_7ff6ce740dae:
        *param_2 = sVar8;
        uVar6 = ElReader_ConvertType10
                          (param_1,(longlong *)(param_2 + 4),(wint_t *)param_3,sVar8,
                           *(char *)(param_4 + 0x44),param_5,param_6);
        return uVar6;
      }
      memset(local_178,0,0x8e);
      pwVar3 = wcschr(param_3,L':');
      sVar8 = 0;
      if (pwVar3 == (wchar_t *)0x0) {
        WideString_CopyHelper(local_178,0x46,(longlong)param_3);
        pwVar3 = (wchar_t *)0x0;
      }
      else {
        lVar7 = (longlong)pwVar3 - (longlong)param_3 >> 1;
        if (0x46 < lVar7) {
          lVar7 = 0x46;
        }
        WideString_CopyHelper(local_178,(int)lVar7,(longlong)param_3);
        pwVar3 = pwVar3 + 1;
      }
      pvVar4 = memset(local_e8,0,0x8e);
      if (pwVar3 != (wchar_t *)0x0) {
        pwVar5 = wcschr(pwVar3,L':');
        if (pwVar5 == (wchar_t *)0x0) {
          iVar2 = 0x46;
        }
        else {
          lVar7 = (longlong)pwVar5 - (longlong)pwVar3 >> 1;
          if (0x46 < lVar7) {
            lVar7 = 0x46;
          }
          iVar2 = (int)lVar7;
        }
        pvVar4 = (void *)WideString_CopyHelper(local_e8,iVar2,(longlong)pwVar3);
      }
      if (0 < *(short *)(param_1 + 0x10)) {
        do {
          pvVar4 = *(void **)(param_1 + 8);
          if (*(longlong *)((longlong)pvVar4 + (longlong)sVar8 * 8) != 0) {
            iVar2 = _wcsicmp(local_178,
                             (wchar_t *)**(undefined8 **)((longlong)pvVar4 + (longlong)sVar8 * 8));
            pvVar4 = (void *)CONCAT44(extraout_var,iVar2);
            if (iVar2 == 0) {
              if (0 < sVar8) {
                param_3 = local_e8;
                goto LAB_7ff6ce740dae;
              }
              break;
            }
          }
          sVar8 = sVar8 + 1;
        } while (sVar8 < *(short *)(param_1 + 0x10));
      }
    }
  }
  return (ulonglong)pvVar4 & 0xffffffffffffff00;
}



// ===== sub_40DE0  ElReader_ConvertType22  size=1008 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ConvertType22
                    (longlong param_1,char *param_2,wchar_t *param_3,undefined8 param_4,
                    longlong *param_5,undefined8 param_6)

{
  wchar_t wVar1;
  char cVar2;
  int iVar3;
  wchar_t *pwVar4;
  undefined4 extraout_var_03;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  undefined4 extraout_var_04;
  undefined7 extraout_var_01;
  undefined4 extraout_var_05;
  ulonglong uVar5;
  undefined7 extraout_var_02;
  longlong lVar6;
  longlong lVar7;
  short sVar8;
  char cVar9;
  uint uVar10;
  longlong lVar11;
  uint uVar12;
  undefined1 auStackY_618 [32];
  wchar_t local_5d8 [72];
  wchar_t local_548 [72];
  wchar_t local_4b8;
  undefined1 local_4b6 [140];
  wchar_t local_42a [497];
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_618;
  if ((*(longlong *)(param_1 + 0x18) == 0) || (param_5 == (longlong *)0x0)) {
    return local_48 & 0xffffffffffffff00;
  }
  param_2[0] = '\0';
  param_2[1] = '\0';
  param_2[2] = '\0';
  param_2[3] = '\0';
  param_2[4] = '\0';
  param_2[5] = '\0';
  param_2[6] = '\0';
  param_2[7] = '\0';
  param_2[8] = '\0';
  param_2[9] = '\0';
  param_2[10] = '\0';
  param_2[0xb] = '\0';
  param_2[0xc] = '\0';
  param_2[0xd] = '\0';
  param_2[0xe] = '\0';
  param_2[0xf] = '\0';
  param_2[0x10] = '\0';
  param_2[0x11] = '\0';
  param_2[0x12] = '\0';
  param_2[0x13] = '\0';
  param_2[0x14] = '\0';
  param_2[0x15] = '\0';
  param_2[0x16] = '\0';
  param_2[0x17] = '\0';
  param_2[0x18] = '\0';
  param_2[0x19] = '\0';
  param_2[0x1a] = '\0';
  param_2[0x1b] = '\0';
  param_2[0x1c] = '\0';
  param_2[0x1d] = '\0';
  param_2[0x1e] = '\0';
  param_2[0x1f] = '\0';
  if (*param_3 == L'\0') {
    *param_2 = '\0';
    return 1;
  }
  uVar12 = 0;
  local_4b8 = L'\0';
  memset(local_4b6,0,0x46e);
  memset(local_5d8,0,0x8e);
  pwVar4 = wcschr(param_3,L':');
  if (pwVar4 == (wchar_t *)0x0) {
    WideString_CopyHelper(local_5d8,0x46,(longlong)param_3);
    pwVar4 = (wchar_t *)0x0;
  }
  else {
    lVar6 = (longlong)pwVar4 - (longlong)param_3 >> 1;
    if (0x46 < lVar6) {
      lVar6 = 0x46;
    }
    WideString_CopyHelper(local_5d8,(int)lVar6,(longlong)param_3);
    pwVar4 = pwVar4 + 1;
  }
  for (uVar10 = 0; (pwVar4 != (wchar_t *)0x0 && (uVar10 < 8)); uVar10 = uVar10 + 1) {
    pwVar4 = ElReader_SplitFirst(pwVar4,L':',local_548 + (longlong)(int)uVar10 * 0x47 + 0x48,0x47);
  }
  uVar5 = *(ulonglong *)(param_1 + 0x18);
  cVar9 = '\0';
  cVar2 = *(char *)(uVar5 + 0x48);
  lVar6 = *(longlong *)(uVar5 + 0x40);
  if ('\0' < cVar2) {
    do {
      iVar3 = _wcsicmp(*(wchar_t **)(lVar6 + (longlong)cVar9 * 8),local_5d8);
      uVar5 = CONCAT44(extraout_var_03,iVar3);
      if (iVar3 == 0) goto LAB_7ff6ce740f63;
      cVar9 = cVar9 + '\x01';
    } while (cVar9 < cVar2);
  }
  cVar9 = -1;
LAB_7ff6ce740f63:
  *param_2 = cVar9;
  if (cVar9 < '\0') goto LAB_7ff6ce740ffa;
  iVar3 = _wcsicmp(local_5d8,L"event");
  if (iVar3 == 0) {
    cVar2 = ElReader_FindNameIndex8
                      (param_1,&local_4b8,**(longlong **)(param_1 + 0x18),
                       (char)(*(longlong **)(param_1 + 0x18))[1]);
    uVar5 = CONCAT71(extraout_var,cVar2);
    param_2[8] = cVar2;
    if (cVar2 < '\0') goto LAB_7ff6ce740ffa;
    uVar5 = *(ulonglong *)(param_1 + 0x18);
    if ((*(longlong *)(uVar5 + 0x10) == 0) ||
       (lVar6 = (longlong)cVar2, *(longlong *)(*(longlong *)(uVar5 + 0x10) + lVar6 * 8) == 0))
    goto LAB_7ff6ce740ffa;
    lVar7 = *(longlong *)(uVar5 + 0x18);
    lVar11 = *(longlong *)(uVar5 + 0x10);
  }
  else {
    iVar3 = _wcsicmp(local_5d8,L"case");
    uVar5 = CONCAT44(extraout_var_04,iVar3);
    if (iVar3 != 0) {
      sVar8 = 0;
      if (0 < *(short *)(param_1 + 0x10)) {
        do {
          uVar5 = *(ulonglong *)(param_1 + 8);
          if (*(longlong *)(uVar5 + (longlong)sVar8 * 8) != 0) {
            iVar3 = _wcsicmp(local_5d8,(wchar_t *)**(undefined8 **)(uVar5 + (longlong)sVar8 * 8));
            uVar5 = CONCAT44(extraout_var_05,iVar3);
            if (iVar3 == 0) {
              if (-1 < sVar8) {
                lVar6 = -1;
                pwVar4 = &local_4b8;
                goto code_r0x7ff6ce7410f9;
              }
              break;
            }
          }
          sVar8 = sVar8 + 1;
        } while (sVar8 < *(short *)(param_1 + 0x10));
      }
      goto LAB_7ff6ce740ffa;
    }
    cVar2 = ElReader_FindNameIndex8
                      (param_1,&local_4b8,*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x20),
                       *(char *)(*(longlong *)(param_1 + 0x18) + 0x28));
    uVar5 = CONCAT71(extraout_var_01,cVar2);
    param_2[8] = cVar2;
    if (cVar2 < '\0') goto LAB_7ff6ce740ffa;
    uVar5 = *(ulonglong *)(param_1 + 0x18);
    if ((*(longlong *)(uVar5 + 0x30) == 0) ||
       (lVar6 = (longlong)cVar2, *(longlong *)(*(longlong *)(uVar5 + 0x30) + lVar6 * 8) == 0))
    goto LAB_7ff6ce740ffa;
    lVar7 = *(longlong *)(uVar5 + 0x38);
    lVar11 = *(longlong *)(uVar5 + 0x30);
  }
  cVar2 = ElReader_FindNameIndex8
                    (param_1,local_42a,*(longlong *)(lVar11 + lVar6 * 8),*(char *)(lVar7 + lVar6));
  uVar5 = CONCAT71(extraout_var_00,cVar2);
  uVar10 = 2;
  param_2[9] = cVar2;
  if (cVar2 < '\0') {
LAB_7ff6ce740ffa:
    return uVar5 & 0xffffffffffffff00;
  }
  goto LAB_7ff6ce741160;
  while( true ) {
    lVar6 = lVar6 + -1;
    wVar1 = *pwVar4;
    pwVar4 = pwVar4 + 1;
    if (wVar1 == L'\0') break;
code_r0x7ff6ce7410f9:
    if (lVar6 == 0) break;
  }
  if (lVar6 == -2) {
    return 0;
  }
  ElReader_Vsnwprintf(local_548,0x47,L"%s",&local_4b8);
  *(short *)(param_2 + 8) = sVar8;
  uVar5 = ElReader_ConvertType10
                    (param_1,(longlong *)(param_2 + 0x10),(wint_t *)local_548,sVar8,'\x01',param_5,
                     param_6);
  if ((char)uVar5 == '\0') goto LAB_7ff6ce740ffa;
  uVar10 = 1;
LAB_7ff6ce741160:
  lVar6 = 0;
  uVar5 = (longlong)(int)uVar10 * 0x8e;
  pwVar4 = local_548 + (longlong)(int)uVar10 * 0x47 + 0x48;
  do {
    if ((7 < uVar10) || (*pwVar4 == L'\0')) break;
    cVar2 = ElReader_FindNameIndex8
                      (param_1,local_548 + (longlong)(int)uVar10 * 0x47 + 0x48,
                       *(longlong *)(*(longlong *)(param_1 + 0x18) + 0x50),
                       *(char *)(*(longlong *)(param_1 + 0x18) + 0x58));
    uVar5 = CONCAT71(extraout_var_02,cVar2);
    param_2[lVar6 + 0x18] = cVar2;
    if (cVar2 < '\0') goto LAB_7ff6ce740ffa;
    uVar12 = uVar12 + 1;
    lVar6 = lVar6 + 1;
    uVar10 = uVar10 + 1;
    pwVar4 = pwVar4 + 0x47;
  } while (uVar12 < 2);
  return CONCAT71((int7)(uVar5 >> 8),1);
}



// ===== sub_411D0  ElReader_ConvertType28  size=369 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ConvertType28
                    (longlong param_1,longlong *param_2,wchar_t *param_3,longlong param_4,
                    longlong *param_5,undefined8 param_6)

{
  int iVar1;
  void *pvVar2;
  wchar_t *pwVar3;
  longlong lVar4;
  short sVar5;
  undefined1 auStackY_128 [32];
  undefined2 local_e8 [4];
  longlong local_e0;
  wint_t local_d8 [72];
  ulonglong local_48;
  
  local_48 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_128;
  pvVar2 = memset(local_d8,0,0x8e);
  if (param_3 != (wchar_t *)0x0) {
    pwVar3 = wcschr(param_3,L',');
    if (pwVar3 == (wchar_t *)0x0) {
      pvVar2 = (void *)WideString_CopyHelper((short *)local_d8,0x46,(longlong)param_3);
    }
    else {
      lVar4 = (longlong)pwVar3 - (longlong)param_3 >> 1;
      if (0x46 < lVar4) {
        lVar4 = 0x46;
      }
      pvVar2 = (void *)WideString_CopyHelper((short *)local_d8,(int)lVar4,(longlong)param_3);
      if (pwVar3 + 1 != (wchar_t *)0x0) {
        sVar5 = 0;
        if (0 < *(short *)(param_1 + 0x10)) {
          do {
            if ((*(longlong *)(*(longlong *)(param_1 + 8) + (longlong)sVar5 * 8) != 0) &&
               (iVar1 = _wcsicmp(L"IconTexture",
                                 (wchar_t *)
                                 **(undefined8 **)(*(longlong *)(param_1 + 8) + (longlong)sVar5 * 8)
                                ), iVar1 == 0)) goto LAB_7ff6ce7412b3;
            sVar5 = sVar5 + 1;
          } while (sVar5 < *(short *)(param_1 + 0x10));
        }
        sVar5 = -1;
LAB_7ff6ce7412b3:
        pvVar2 = (void *)ElReader_ConvertType10
                                   (param_1,&local_e0,local_d8,sVar5,*(char *)(param_4 + 0x44),
                                    param_5,param_6);
        if (((char)pvVar2 != '\0') &&
           (pvVar2 = (void *)ElReader_ParseU16(param_1,local_e8,pwVar3 + 1,param_4),
           (char)pvVar2 != '\0')) {
          *param_2 = local_e0;
          *(undefined2 *)(param_2 + 1) = local_e8[0];
          return CONCAT71((uint7)(byte)((ushort)local_e8[0] >> 8),1);
        }
      }
    }
  }
  return (ulonglong)pvVar2 & 0xffffffffffffff00;
}



// ===== sub_41350  ElReader_ParseTime32  size=187 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ParseTime32
                    (undefined8 param_1,__time32_t *param_2,short *param_3,undefined8 param_4,
                    undefined8 param_5)

{
  __time32_t _Var1;
  ulonglong uVar2;
  undefined4 extraout_var;
  undefined1 auStack_68 [32];
  undefined8 local_48;
  tm local_38;
  ulonglong local_10;
  
  local_10 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_68;
  local_38.tm_sec = 0;
  local_38.tm_min = 0;
  local_38.tm_hour = 0;
  local_38.tm_mday = 0;
  local_38.tm_mon = 0;
  local_38.tm_year = 0;
  local_38.tm_wday = 0;
  local_38.tm_yday = 0;
  local_38.tm_isdst = 0;
  if (param_2 == (__time32_t *)0x0) {
    return 0;
  }
  if (param_3 == (short *)0x0) {
    return 0;
  }
  uVar2 = WideString_Length(param_3);
  if ((int)uVar2 == 0) {
    *param_2 = 0;
LAB_7ff6ce7413e9:
    uVar2 = CONCAT71((int7)(uVar2 >> 8),1);
  }
  else {
    local_48 = param_5;
    uVar2 = ElReader_ParseIntegerHelper(param_1,(uint *)&local_38,(longlong)param_3,L"YMDhms");
    if ((char)uVar2 != '\0') {
      _Var1 = _mktime32(&local_38);
      uVar2 = CONCAT44(extraout_var,_Var1);
      if (_Var1 != -1) {
        *param_2 = _Var1;
        goto LAB_7ff6ce7413e9;
      }
    }
    uVar2 = uVar2 & 0xffffffffffffff00;
  }
  return uVar2;
}



// ===== sub_41410  ElReader_ParseTime64  size=194 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8
ElReader_ParseTime64
          (undefined8 param_1,__time64_t *param_2,short *param_3,undefined8 param_4,
          undefined8 param_5)

{
  ulonglong uVar1;
  undefined1 auStack_68 [32];
  undefined8 local_48;
  tm local_38;
  ulonglong local_10;
  
  local_10 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_68;
  local_38.tm_sec = 0;
  local_38.tm_min = 0;
  local_38.tm_hour = 0;
  local_38.tm_mday = 0;
  local_38.tm_mon = 0;
  local_38.tm_year = 0;
  local_38.tm_wday = 0;
  local_38.tm_yday = 0;
  local_38.tm_isdst = 0;
  if (param_2 == (__time64_t *)0x0) {
    return 0;
  }
  if (param_3 == (short *)0x0) {
    return 0;
  }
  uVar1 = WideString_Length(param_3);
  if ((int)uVar1 == 0) {
    *param_2 = 0;
  }
  else {
    local_48 = param_5;
    uVar1 = ElReader_ParseIntegerHelper(param_1,(uint *)&local_38,(longlong)param_3,L"YMDhms");
    if (((char)uVar1 == '\0') || (uVar1 = _mktime64(&local_38), uVar1 == 0xffffffffffffffff)) {
      return uVar1 & 0xffffffffffffff00;
    }
    *param_2 = uVar1;
  }
  return CONCAT71((int7)(uVar1 >> 8),1);
}



// ===== sub_41610  ElReader_SerializeStringsA  size=303 =====

undefined8 *
ElReader_SerializeStringsA
          (undefined8 *param_1,undefined8 *param_2,ulonglong param_3,ulonglong param_4)

{
  longlong lVar1;
  code *pcVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  
  if ((ulonglong)param_2[2] < param_3) {
    std::_Xout_of_range("invalid string position");
    pcVar2 = (code *)swi(3);
    puVar3 = (undefined8 *)(*pcVar2)();
    return puVar3;
  }
  uVar4 = param_2[2] - param_3;
  lVar1 = param_1[2];
  if (uVar4 < param_4) {
    param_4 = uVar4;
  }
  if (-lVar1 - 1U <= param_4) {
    std::_Xlength_error("string too long");
    pcVar2 = (code *)swi(3);
    puVar3 = (undefined8 *)(*pcVar2)();
    return puVar3;
  }
  if (param_4 != 0) {
    uVar4 = lVar1 + param_4;
    if (0x7ffffffffffffffe < uVar4) {
      std::_Xlength_error("string too long");
      pcVar2 = (code *)swi(3);
      puVar3 = (undefined8 *)(*pcVar2)();
      return puVar3;
    }
    if ((ulonglong)param_1[3] < uVar4) {
      WideString_ReserveGrow(param_1,uVar4,lVar1);
      if (uVar4 == 0) {
        return param_1;
      }
    }
    else if (uVar4 == 0) {
      param_1[2] = 0;
      if ((ulonglong)param_1[3] < 8) {
        *(undefined2 *)param_1 = 0;
        return param_1;
      }
      *(undefined2 *)*param_1 = 0;
      return param_1;
    }
    if (7 < (ulonglong)param_2[3]) {
      param_2 = (undefined8 *)*param_2;
    }
    if ((ulonglong)param_1[3] < 8) {
      puVar3 = param_1;
    }
    else {
      puVar3 = (undefined8 *)*param_1;
    }
    memmove((void *)((longlong)puVar3 + param_1[2] * 2),(void *)((longlong)param_2 + param_3 * 2),
            param_4 * 2);
    param_1[2] = uVar4;
    if ((ulonglong)param_1[3] < 8) {
      puVar3 = param_1;
    }
    else {
      puVar3 = (undefined8 *)*param_1;
    }
    *(undefined2 *)((longlong)puVar3 + uVar4 * 2) = 0;
  }
  return param_1;
}



// ===== sub_41740  ElReader_SerializeStringsB  size=346 =====

ulonglong * ElReader_SerializeStringsB(ulonglong *param_1,void *param_2,ulonglong param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  code *pcVar3;
  ulonglong *puVar4;
  
  if (param_2 != (void *)0x0) {
    uVar2 = param_1[3];
    if (uVar2 < 8) {
      puVar4 = param_1;
    }
    else {
      puVar4 = (ulonglong *)*param_1;
    }
    if (puVar4 <= param_2) {
      puVar4 = param_1;
      if (7 < uVar2) {
        puVar4 = (ulonglong *)*param_1;
      }
      if (param_2 < (void *)((longlong)puVar4 + param_1[2] * 2)) {
        if (uVar2 < 8) {
          puVar4 = param_1;
        }
        else {
          puVar4 = (ulonglong *)*param_1;
        }
        puVar4 = ElReader_SerializeStringsA
                           (param_1,param_1,(longlong)param_2 - (longlong)puVar4 >> 1,param_3);
        return puVar4;
      }
    }
  }
  uVar2 = param_1[2];
  if (-uVar2 - 1 <= param_3) {
    std::_Xlength_error("string too long");
    pcVar3 = (code *)swi(3);
    puVar4 = (ulonglong *)(*pcVar3)();
    return puVar4;
  }
  if (param_3 != 0) {
    uVar1 = uVar2 + param_3;
    if (0x7ffffffffffffffe < uVar1) {
      std::_Xlength_error("string too long");
      pcVar3 = (code *)swi(3);
      puVar4 = (ulonglong *)(*pcVar3)();
      return puVar4;
    }
    if (param_1[3] < uVar1) {
      WideString_ReserveGrow(param_1,uVar1,uVar2);
      if (uVar1 == 0) {
        return param_1;
      }
    }
    else if (uVar1 == 0) {
      param_1[2] = 0;
      if (param_1[3] < 8) {
        *(undefined2 *)param_1 = 0;
        return param_1;
      }
      *(undefined2 *)*param_1 = 0;
      return param_1;
    }
    if (param_1[3] < 8) {
      puVar4 = param_1;
    }
    else {
      puVar4 = (ulonglong *)*param_1;
    }
    memmove((void *)((longlong)puVar4 + param_1[2] * 2),param_2,param_3 * 2);
    param_1[2] = uVar1;
    if (param_1[3] < 8) {
      puVar4 = param_1;
    }
    else {
      puVar4 = (ulonglong *)*param_1;
    }
    *(undefined2 *)((longlong)puVar4 + uVar1 * 2) = 0;
  }
  return param_1;
}



// ===== sub_418A0  ElReader_AppendXmlAttribute  size=410 =====

ulonglong ElReader_AppendXmlAttribute(ulonglong *param_1,short *param_2)

{
  ulonglong uVar1;
  short sVar2;
  code *pcVar3;
  ulonglong in_RAX;
  short *psVar4;
  ulonglong *puVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  longlong lVar9;
  ulonglong uVar10;
  
  if (param_2 == (short *)0x0) {
    return in_RAX & 0xffffffffffffff00;
  }
  puVar5 = (ulonglong *)0x0;
  uVar7 = 0xffffffffffffffff;
  psVar4 = param_2;
  do {
    if (uVar7 == 0) break;
    uVar7 = uVar7 - 1;
    sVar2 = *psVar4;
    psVar4 = psVar4 + 1;
  } while (sVar2 != 0);
  uVar10 = 0;
  if (~uVar7 == 1) {
LAB_7ff6ce7419f6:
    return CONCAT71((int7)((ulonglong)puVar5 >> 8),1);
  }
LAB_7ff6ce741902:
  sVar2 = param_2[uVar10];
  psVar4 = &DAT_7ff6ce752b60;
  lVar9 = 0;
  do {
    if (sVar2 == *psVar4) {
      uVar8 = 0xffffffffffffffff;
      psVar4 = (short *)(&PTR_DAT_7ff6ce752b68)[lVar9 * 2];
      goto code_r0x7ff6ce7419d8;
    }
    psVar4 = psVar4 + 8;
    lVar9 = lVar9 + 1;
  } while ((longlong)psVar4 < 0x7ff6ce752bb0);
  uVar8 = param_1[2];
  if (-uVar8 - 1 < 2) {
    std::_Xlength_error("string too long");
    pcVar3 = (code *)swi(3);
    uVar6 = (*pcVar3)();
    return uVar6;
  }
  uVar1 = uVar8 + 1;
  if (0x7ffffffffffffffe < uVar1) {
    std::_Xlength_error("string too long");
    pcVar3 = (code *)swi(3);
    uVar6 = (*pcVar3)();
    return uVar6;
  }
  if (param_1[3] < uVar1) {
    puVar5 = (ulonglong *)WideString_ReserveGrow(param_1,uVar1,uVar8);
    if (uVar1 != 0) {
LAB_7ff6ce741970:
      if (param_1[3] < 8) {
        puVar5 = param_1;
      }
      else {
        puVar5 = (ulonglong *)*param_1;
      }
      *(short *)((longlong)puVar5 + param_1[2] * 2) = sVar2;
      param_1[2] = uVar1;
      if (param_1[3] < 8) {
        *(undefined2 *)((longlong)param_1 + uVar1 * 2) = 0;
        puVar5 = param_1;
      }
      else {
        puVar5 = (ulonglong *)*param_1;
        *(undefined2 *)((longlong)puVar5 + uVar1 * 2) = 0;
      }
    }
  }
  else {
    if (uVar1 != 0) goto LAB_7ff6ce741970;
    param_1[2] = 0;
    if (param_1[3] < 8) {
      *(undefined2 *)param_1 = 0;
      puVar5 = param_1;
    }
    else {
      puVar5 = (ulonglong *)*param_1;
      *(undefined2 *)puVar5 = 0;
    }
  }
  goto LAB_7ff6ce7419ea;
  while( true ) {
    uVar8 = uVar8 - 1;
    sVar2 = *psVar4;
    psVar4 = psVar4 + 1;
    if (sVar2 == 0) break;
code_r0x7ff6ce7419d8:
    if (uVar8 == 0) break;
  }
  puVar5 = ElReader_SerializeStringsB(param_1,(&PTR_DAT_7ff6ce752b68)[lVar9 * 2],~uVar8 - 1);
LAB_7ff6ce7419ea:
  uVar10 = uVar10 + 1;
  if (~uVar7 - 1 <= uVar10) goto LAB_7ff6ce7419f6;
  goto LAB_7ff6ce741902;
}



// ===== sub_41A40  ElReader_DumpElementA  size=603 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void ElReader_DumpElementA(longlong *param_1,ulonglong *param_2)

{
  short sVar1;
  undefined8 uVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong lVar5;
  short *psVar6;
  undefined **ppuVar7;
  longlong *plVar8;
  short *psVar9;
  short *psVar10;
  ulonglong uVar11;
  int iVar12;
  undefined1 auStack_78 [32];
  undefined8 local_58;
  undefined2 local_50;
  undefined6 uStack_4e;
  undefined8 local_40;
  ulonglong local_38;
  ulonglong local_28;
  
  if (param_1 != (longlong *)0x0) {
    local_58 = 0xfffffffffffffffe;
    local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_78;
    iVar3 = (**(code **)*param_1)();
    if (iVar3 == 2) {
      puVar4 = (undefined8 *)(**(code **)(*param_1 + 0x98))(param_1);
      lVar5 = (**(code **)*puVar4)(puVar4);
      if (lVar5 != 0) {
        local_38 = 7;
        local_40 = 0;
        local_50 = 0;
        psVar6 = (short *)(**(code **)*puVar4)(puVar4);
        ElReader_AppendXmlAttribute((ulonglong *)&local_50,psVar6);
        ElReader_SerializeStringsA(param_2,(undefined8 *)&local_50,0,0xffffffffffffffff);
        if (7 < local_38) {
          uVar2 = CONCAT62(uStack_4e,local_50);
          ppuVar7 = DataReader_GetAllocator(1);
          (**(code **)(*ppuVar7 + 0x10))
                    (ppuVar7,uVar2,
                     L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                     ,0x4c);
        }
      }
    }
    else if (iVar3 == 1) {
      ElReader_SerializeStringsB(param_2,&DAT_7ff6ce752fd0,1);
      lVar5 = (**(code **)(*param_1 + 0x10))();
      if (lVar5 == 0) {
        psVar6 = &DAT_7ff6ce753aac;
      }
      else {
        psVar6 = (short *)(**(code **)(*param_1 + 0x10))();
      }
      uVar11 = 0xffffffffffffffff;
      psVar9 = psVar6;
      do {
        if (uVar11 == 0) break;
        uVar11 = uVar11 - 1;
        sVar1 = *psVar9;
        psVar9 = psVar9 + 1;
      } while (sVar1 != 0);
      ElReader_SerializeStringsB(param_2,psVar6,~uVar11 - 1);
      plVar8 = (longlong *)(**(code **)(*param_1 + 0x88))(param_1);
      iVar12 = 0;
      iVar3 = (**(code **)(*plVar8 + 0x28))(plVar8);
      if (0 < iVar3) {
        do {
          psVar9 = (short *)(**(code **)(*plVar8 + 0x38))(plVar8,iVar12);
          psVar10 = (short *)(**(code **)(*plVar8 + 0x48))(plVar8,iVar12);
          ElReader_SerializeStringsB(param_2,&DAT_7ff6ce752fcc,1);
          psVar6 = &DAT_7ff6ce753aac;
          if (psVar10 != (short *)0x0) {
            psVar6 = psVar10;
          }
          uVar11 = 0xffffffffffffffff;
          psVar10 = psVar6;
          do {
            if (uVar11 == 0) break;
            uVar11 = uVar11 - 1;
            sVar1 = *psVar10;
            psVar10 = psVar10 + 1;
          } while (sVar1 != 0);
          ElReader_SerializeStringsB(param_2,psVar6,~uVar11 - 1);
          ElReader_SerializeStringsB(param_2,&DAT_7ff6ce752fc4,2);
          psVar6 = &DAT_7ff6ce753aac;
          if (psVar9 != (short *)0x0) {
            psVar6 = psVar9;
          }
          uVar11 = 0xffffffffffffffff;
          psVar9 = psVar6;
          do {
            if (uVar11 == 0) break;
            uVar11 = uVar11 - 1;
            sVar1 = *psVar9;
            psVar9 = psVar9 + 1;
          } while (sVar1 != 0);
          ElReader_SerializeStringsB(param_2,psVar6,~uVar11 - 1);
          ElReader_SerializeStringsB(param_2,&DAT_7ff6ce752fc0,1);
          iVar12 = iVar12 + 1;
          iVar3 = (**(code **)(*plVar8 + 0x28))(plVar8);
        } while (iVar12 < iVar3);
      }
      ElReader_SerializeStringsB(param_2,&DAT_7ff6ce752fb8,2);
    }
  }
  return;
}



// ===== sub_41CA0  ElReader_DumpElementB  size=603 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void ElReader_DumpElementB(longlong *param_1,ulonglong *param_2)

{
  short sVar1;
  undefined8 uVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong lVar5;
  short *psVar6;
  undefined **ppuVar7;
  longlong *plVar8;
  short *psVar9;
  short *psVar10;
  ulonglong uVar11;
  int iVar12;
  undefined1 auStack_78 [32];
  undefined8 local_58;
  undefined2 local_50;
  undefined6 uStack_4e;
  undefined8 local_40;
  ulonglong local_38;
  ulonglong local_28;
  
  if (param_1 != (longlong *)0x0) {
    local_58 = 0xfffffffffffffffe;
    local_28 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_78;
    iVar3 = (**(code **)*param_1)();
    if (iVar3 == 2) {
      puVar4 = (undefined8 *)(**(code **)(*param_1 + 0x98))(param_1);
      lVar5 = (**(code **)*puVar4)(puVar4);
      if (lVar5 != 0) {
        local_38 = 7;
        local_40 = 0;
        local_50 = 0;
        psVar6 = (short *)(**(code **)*puVar4)(puVar4);
        ElReader_AppendXmlAttribute((ulonglong *)&local_50,psVar6);
        ElReader_SerializeStringsA(param_2,(undefined8 *)&local_50,0,0xffffffffffffffff);
        if (7 < local_38) {
          uVar2 = CONCAT62(uStack_4e,local_50);
          ppuVar7 = DataReader_GetAllocator(1);
          (**(code **)(*ppuVar7 + 0x10))
                    (ppuVar7,uVar2,
                     L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                     ,0x4c);
        }
      }
    }
    else if (iVar3 == 1) {
      ElReader_SerializeStringsB(param_2,&DAT_7ff6ce752fd0,1);
      lVar5 = (**(code **)(*param_1 + 0x10))();
      if (lVar5 == 0) {
        psVar6 = &DAT_7ff6ce753aac;
      }
      else {
        psVar6 = (short *)(**(code **)(*param_1 + 0x10))();
      }
      uVar11 = 0xffffffffffffffff;
      psVar9 = psVar6;
      do {
        if (uVar11 == 0) break;
        uVar11 = uVar11 - 1;
        sVar1 = *psVar9;
        psVar9 = psVar9 + 1;
      } while (sVar1 != 0);
      ElReader_SerializeStringsB(param_2,psVar6,~uVar11 - 1);
      plVar8 = (longlong *)(**(code **)(*param_1 + 0x88))(param_1);
      iVar12 = 0;
      iVar3 = (**(code **)(*plVar8 + 0x28))(plVar8);
      if (0 < iVar3) {
        do {
          psVar9 = (short *)(**(code **)(*plVar8 + 0x38))(plVar8,iVar12);
          psVar10 = (short *)(**(code **)(*plVar8 + 0x48))(plVar8,iVar12);
          ElReader_SerializeStringsB(param_2,&DAT_7ff6ce752fcc,1);
          psVar6 = &DAT_7ff6ce753aac;
          if (psVar10 != (short *)0x0) {
            psVar6 = psVar10;
          }
          uVar11 = 0xffffffffffffffff;
          psVar10 = psVar6;
          do {
            if (uVar11 == 0) break;
            uVar11 = uVar11 - 1;
            sVar1 = *psVar10;
            psVar10 = psVar10 + 1;
          } while (sVar1 != 0);
          ElReader_SerializeStringsB(param_2,psVar6,~uVar11 - 1);
          ElReader_SerializeStringsB(param_2,&DAT_7ff6ce752fc4,2);
          psVar6 = &DAT_7ff6ce753aac;
          if (psVar9 != (short *)0x0) {
            psVar6 = psVar9;
          }
          uVar11 = 0xffffffffffffffff;
          psVar9 = psVar6;
          do {
            if (uVar11 == 0) break;
            uVar11 = uVar11 - 1;
            sVar1 = *psVar9;
            psVar9 = psVar9 + 1;
          } while (sVar1 != 0);
          ElReader_SerializeStringsB(param_2,psVar6,~uVar11 - 1);
          ElReader_SerializeStringsB(param_2,&DAT_7ff6ce752fc0,1);
          iVar12 = iVar12 + 1;
          iVar3 = (**(code **)(*plVar8 + 0x28))(plVar8);
        } while (iVar12 < iVar3);
      }
      ElReader_SerializeStringsB(param_2,&DAT_7ff6ce753008,1);
    }
  }
  return;
}



// ===== sub_41F00  ElReader_EscapeXmlText  size=149 =====

void ElReader_EscapeXmlText(longlong *param_1,ulonglong *param_2)

{
  short sVar1;
  int iVar2;
  longlong lVar3;
  short *psVar4;
  ulonglong uVar5;
  short *psVar6;
  
  if ((param_1 != (longlong *)0x0) && (iVar2 = (**(code **)*param_1)(), iVar2 == 1)) {
    ElReader_SerializeStringsB(param_2,&DAT_7ff6ce75300c,2);
    lVar3 = (**(code **)(*param_1 + 0x10))();
    if (lVar3 == 0) {
      psVar4 = &DAT_7ff6ce753aac;
    }
    else {
      psVar4 = (short *)(**(code **)(*param_1 + 0x10))();
    }
    uVar5 = 0xffffffffffffffff;
    psVar6 = psVar4;
    do {
      if (uVar5 == 0) break;
      uVar5 = uVar5 - 1;
      sVar1 = *psVar6;
      psVar6 = psVar6 + 1;
    } while (sVar1 != 0);
    ElReader_SerializeStringsB(param_2,psVar4,~uVar5 - 1);
    ElReader_SerializeStringsB(param_2,&DAT_7ff6ce753008,1);
  }
  return;
}



// ===== sub_41FA0  ElReader_XmlChildCount  size=146 =====

void ElReader_XmlChildCount(longlong *param_1,ulonglong *param_2)

{
  int iVar1;
  longlong *plVar2;
  int iVar3;
  
  if (param_1 != (longlong *)0x0) {
    iVar1 = (**(code **)(*param_1 + 0x28))();
    if (iVar1 < 1) {
      ElReader_DumpElementA(param_1,param_2);
      return;
    }
    ElReader_DumpElementB(param_1,param_2);
    iVar3 = 0;
    iVar1 = (**(code **)(*param_1 + 0x28))(param_1);
    if (0 < iVar1) {
      do {
        plVar2 = (longlong *)(**(code **)(*param_1 + 0x38))(param_1,iVar3);
        ElReader_XmlChildCount(plVar2,param_2);
        iVar3 = iVar3 + 1;
        iVar1 = (**(code **)(*param_1 + 0x28))(param_1);
      } while (iVar3 < iVar1);
    }
    ElReader_EscapeXmlText(param_1,param_2);
  }
  return;
}



// ===== sub_42040  ElReader_XmlChildAt  size=227 =====

void ElReader_XmlChildAt(longlong *param_1,ulonglong *param_2)

{
  int iVar1;
  longlong *plVar2;
  longlong *plVar3;
  int iVar4;
  int iVar5;
  
  if (param_1 != (longlong *)0x0) {
    iVar4 = 0;
    iVar1 = (**(code **)(*param_1 + 0x28))();
    if (0 < iVar1) {
      do {
        plVar2 = (longlong *)(**(code **)(*param_1 + 0x38))(param_1,iVar4);
        if (plVar2 != (longlong *)0x0) {
          iVar1 = (**(code **)(*plVar2 + 0x28))(plVar2);
          if (iVar1 < 1) {
            ElReader_DumpElementA(plVar2,param_2);
          }
          else {
            ElReader_DumpElementB(plVar2,param_2);
            iVar5 = 0;
            iVar1 = (**(code **)(*plVar2 + 0x28))(plVar2);
            if (0 < iVar1) {
              do {
                plVar3 = (longlong *)(**(code **)(*plVar2 + 0x38))(plVar2,iVar5);
                ElReader_XmlChildCount(plVar3,param_2);
                iVar5 = iVar5 + 1;
                iVar1 = (**(code **)(*plVar2 + 0x28))(plVar2);
              } while (iVar5 < iVar1);
            }
            ElReader_EscapeXmlText(plVar2,param_2);
          }
        }
        iVar4 = iVar4 + 1;
        iVar1 = (**(code **)(*param_1 + 0x28))(param_1);
      } while (iVar4 < iVar1);
    }
  }
  return;
}



// ===== sub_42130  ElReader_ConvertType26  size=288 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_ConvertType26(undefined8 param_1,undefined4 *param_2,longlong *param_3)

{
  size_t _Size;
  undefined8 uVar1;
  longlong *plVar2;
  undefined **ppuVar3;
  void *_Dst;
  void *pvVar4;
  undefined2 *_Src;
  undefined1 auStack_68 [32];
  undefined8 local_48;
  ulonglong local_40 [2];
  longlong local_30;
  ulonglong local_28;
  ulonglong local_18;
  
  local_48 = 0xfffffffffffffffe;
  local_18 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStack_68;
  if (param_3 == (longlong *)0x0) {
    local_18 = local_18 & 0xffffffffffffff00;
  }
  else {
    *(undefined8 *)(param_2 + 2) = 0;
    local_28 = 7;
    local_30 = 0;
    local_40[0]._0_2_ = 0;
    plVar2 = (longlong *)(**(code **)(*param_3 + 0x58))(param_3);
    ElReader_XmlChildAt(plVar2,local_40);
    _Size = local_30 * 2 + 2;
    ppuVar3 = DataReader_GetAllocator(1);
    _Dst = (void *)(**(code **)*ppuVar3)(ppuVar3,_Size,L"src\\ElReaderImpl.cpp",0xb2c);
    memset(_Dst,0,_Size);
    _Src = (undefined2 *)local_40;
    if (7 < local_28) {
      _Src = (undefined2 *)CONCAT62(local_40[0]._2_6_,(undefined2)local_40[0]);
    }
    pvVar4 = memmove(_Dst,_Src,local_30 * 2);
    *param_2 = (int)_Size;
    *(void **)(param_2 + 2) = _Dst;
    if (7 < local_28) {
      uVar1 = CONCAT62(local_40[0]._2_6_,(undefined2)local_40[0]);
      ppuVar3 = DataReader_GetAllocator(1);
      pvVar4 = (void *)(**(code **)(*ppuVar3 + 0x10))
                                 (ppuVar3,uVar1,
                                  L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                                  ,0x4c);
    }
    local_18 = CONCAT71((int7)((ulonglong)pvVar4 >> 8),1);
  }
  return local_18;
}



// ===== sub_42250  ElReader_ConvertValue  size=752 =====

ulonglong ElReader_ConvertValue
                    (longlong param_1,float *param_2,wchar_t *param_3,longlong param_4,
                    longlong *param_5,char param_6,void *param_7)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_var;
  ulonglong uVar3;
  
  iVar1 = *(char *)(param_4 + 0x10) + -1;
  switch(iVar1) {
  case 0:
    uVar3 = ElReader_ParseI8(param_1,(undefined1 *)param_2,param_3,param_4);
    return uVar3;
  case 1:
  case 0x14:
  case 0x15:
    uVar3 = ElReader_ParseU16(param_1,(undefined2 *)param_2,param_3,param_4);
    return uVar3;
  case 2:
    uVar3 = ElReader_ParseI32(param_1,param_2,param_3,param_4);
    return uVar3;
  case 3:
    uVar3 = ElReader_ParseI64(param_1,(longlong *)param_2,param_3,param_4);
    return uVar3;
  case 4:
    uVar3 = ElReader_ParseFloat(param_1,param_2,param_3,param_4);
    return uVar3;
  case 5:
    uVar2 = ElReader_ParseBool(param_1,(undefined1 *)param_2,param_3);
    return CONCAT71((int7)(CONCAT44(extraout_var,uVar2) >> 8),(char)uVar2 != '\0');
  case 6:
    uVar3 = ElReader_CopyWideString(param_1,(undefined8 *)param_2,param_3,param_4,param_6);
    return uVar3;
  case 7:
  case 0x16:
    uVar3 = ElReader_FindNameIndex8Out(param_1,(char *)param_2,param_3,param_4,(char *)0x0);
    return uVar3;
  case 8:
    uVar3 = ElReader_FindNameIndex16Out();
    return uVar3;
  case 9:
    uVar3 = ElReader_ConvertType10
                      (param_1,(longlong *)param_2,(wint_t *)param_3,*(short *)(param_4 + 0x42),
                       *(char *)(param_4 + 0x44),param_5,param_7);
    return uVar3;
  case 10:
    uVar3 = ElReader_ConvertType11(param_1,(short *)param_2,param_3,param_4,param_5,param_7);
    return uVar3;
  case 0xb:
    uVar3 = ElReader_FindNestedColumnIndex(param_1,(short *)param_2,param_3,param_4);
    return uVar3;
  case 0xc:
    uVar3 = ElReader_ParseU16(param_1,(undefined2 *)param_2,param_3,param_4);
    return uVar3;
  case 0xd:
    uVar3 = ElReader_ParseType14(param_1,param_2,param_3,param_4);
    return uVar3;
  case 0xe:
    uVar3 = ElReader_ParseType15(param_1,(undefined8 *)param_2,param_3,param_4);
    return uVar3;
  case 0xf:
    uVar3 = ElReader_ParseType16(param_1,(undefined2 *)param_2,param_3,param_4);
    return uVar3;
  case 0x10:
    uVar3 = ElReader_ParseJobEnum(param_1,param_2,param_3,param_4);
    return uVar3;
  case 0x11:
    uVar3 = ElReader_ParseType18(param_1,(short *)param_2,param_3,param_4);
    return uVar3;
  case 0x12:
    uVar3 = ElReader_ParseType19(param_1,(undefined2 *)param_2,param_3);
    return uVar3;
  case 0x13:
    uVar3 = ElReader_ParseType20(param_1,param_2,param_3,param_4);
    return uVar3;
  case 0x17:
    uVar3 = ElReader_FindNameIndex16(param_1,(short *)param_2,param_3,param_4);
    return uVar3;
  case 0x18:
    uVar3 = ElReader_ConvertType22(param_1,(char *)param_2,param_3,param_4,param_5,param_7);
    return uVar3;
  case 0x19:
    uVar3 = ElReader_ConvertType26(param_1,param_2,(longlong *)param_3);
    return uVar3;
  case 0x1a:
    uVar3 = ElReader_ParseVersion(param_1,(undefined2 *)param_2,param_3);
    return uVar3;
  case 0x1b:
    uVar3 = ElReader_ConvertType28(param_1,(longlong *)param_2,param_3,param_4,param_5,param_7);
    return uVar3;
  case 0x1c:
    uVar3 = ElReader_ParseTime32(param_1,(__time32_t *)param_2,param_3,param_4,param_7);
    return uVar3;
  case 0x1d:
    uVar3 = ElReader_ParseTime64(param_1,(__time64_t *)param_2,param_3,param_4,param_7);
    return uVar3;
  default:
    return (ulonglong)(uint3)((uint)iVar1 >> 8) << 8;
  }
}



// ===== sub_425C0  ElReader_ReadColumnRequired  size=428 =====

undefined8
ElReader_ReadColumnRequired
          (longlong param_1,wchar_t *param_2,undefined8 *param_3,longlong param_4,longlong *param_5,
          char param_6)

{
  ushort uVar1;
  ushort uVar2;
  undefined4 uVar3;
  wchar_t *in_RAX;
  longlong *plVar4;
  uint uVar5;
  wchar_t *pwVar6;
  int iVar7;
  undefined8 uVar8;
  longlong local_res18;
  undefined8 local_58;
  undefined4 local_50;
  undefined8 local_48;
  
  uVar5 = (uint)*(byte *)((longlong)param_3 + 0x12);
  iVar7 = 0;
  if ('\0' < (char)*(byte *)((longlong)param_3 + 0x12)) {
    local_res18 = 0;
    do {
      if (*(char *)(param_3 + 2) == '\x1a') {
        uVar8 = *param_3;
        pwVar6 = param_2;
      }
      else {
        if ((char)uVar5 < '\x02') {
          uVar8 = *param_3;
          in_RAX = (wchar_t *)
                   (**(code **)(*(longlong *)param_2 + 0x30))
                             (param_2,*(undefined4 *)param_3[1],uVar8);
        }
        else {
          uVar8 = *(undefined8 *)(param_3[1] + 8 + local_res18);
          in_RAX = (wchar_t *)
                   (**(code **)(*(longlong *)param_2 + 0x30))
                             (param_2,*(undefined4 *)(param_3[1] + local_res18),uVar8);
        }
        pwVar6 = in_RAX;
      }
      if (*(char *)((longlong)param_3 + 0x45) != '\0') break;
      if (pwVar6 == (wchar_t *)0x0) {
        if (*(char *)((longlong)param_3 + 0x11) != '\0') goto LAB_7ff6ce74274e;
        in_RAX = (wchar_t *)(ulonglong)(uint)(int)*(char *)((longlong)param_3 + 0x13);
        if (iVar7 < *(char *)((longlong)param_3 + 0x13)) break;
        pwVar6 = (wchar_t *)param_3[3];
        if (pwVar6 != (wchar_t *)0x0) goto LAB_7ff6ce74268e;
      }
      else {
LAB_7ff6ce74268e:
        uVar1 = *(ushort *)((longlong)param_3 + 0x4a);
        uVar2 = *(ushort *)(param_3 + 9);
        plVar4 = (longlong *)(**(code **)(*(longlong *)param_2 + 0x58))(param_2);
        uVar3 = (**(code **)(*(longlong *)param_2 + 0x20))(param_2);
        local_58 = (**(code **)(*plVar4 + 0x50))(plVar4);
        local_50 = uVar3;
        local_48 = uVar8;
        in_RAX = (wchar_t *)
                 ElReader_ConvertValue
                           (param_1,(float *)((ulonglong)uVar2 +
                                             param_4 + (int)((uint)uVar1 * iVar7)),pwVar6,
                            (longlong)param_3,param_5,param_6,&local_58);
        if ((char)in_RAX == '\0') {
          if (*(char *)((longlong)param_3 + 0x11) != '\0') {
LAB_7ff6ce74274e:
            return (ulonglong)in_RAX & 0xffffffffffffff00;
          }
          in_RAX = (wchar_t *)(ulonglong)(uint)(int)*(char *)((longlong)param_3 + 0x13);
          if (iVar7 < *(char *)((longlong)param_3 + 0x13)) break;
        }
      }
      uVar5 = (uint)*(char *)((longlong)param_3 + 0x12);
      local_res18 = local_res18 + 0x10;
      iVar7 = iVar7 + 1;
      in_RAX = (wchar_t *)(ulonglong)uVar5;
    } while (iVar7 < (int)uVar5);
  }
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}



// ===== sub_42770  ElReader_ReadColumnOptional  size=439 =====

undefined8
ElReader_ReadColumnOptional
          (longlong param_1,wchar_t *param_2,undefined8 *param_3,longlong param_4,longlong *param_5,
          char param_6)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  undefined4 uVar4;
  wchar_t *in_RAX;
  longlong *plVar5;
  uint uVar6;
  int iVar7;
  wchar_t *pwVar8;
  undefined8 uVar9;
  longlong local_res18;
  undefined8 local_58;
  undefined4 local_50;
  undefined8 local_48;
  
  uVar6 = (uint)*(byte *)((longlong)param_3 + 0x12);
  iVar7 = 0;
  if ('\0' < (char)*(byte *)((longlong)param_3 + 0x12)) {
    local_res18 = 0;
    do {
      if (*(char *)(param_3 + 2) == '\x1a') {
        uVar9 = *param_3;
        pwVar8 = param_2;
      }
      else {
        if ((char)uVar6 < '\x02') {
          uVar9 = *param_3;
          in_RAX = (wchar_t *)
                   (**(code **)(*(longlong *)param_2 + 0x30))
                             (param_2,*(undefined4 *)param_3[1],uVar9);
        }
        else {
          uVar9 = *(undefined8 *)(param_3[1] + 8 + local_res18);
          in_RAX = (wchar_t *)
                   (**(code **)(*(longlong *)param_2 + 0x30))
                             (param_2,*(undefined4 *)(param_3[1] + local_res18),uVar9);
        }
        pwVar8 = in_RAX;
      }
      if (*(char *)((longlong)param_3 + 0x45) != '\0') break;
      if (pwVar8 == (wchar_t *)0x0) {
        if (*(char *)((longlong)param_3 + 0x11) != '\0') goto LAB_7ff6ce742909;
        in_RAX = (wchar_t *)(ulonglong)(uint)(int)*(char *)((longlong)param_3 + 0x13);
        if (iVar7 < *(char *)((longlong)param_3 + 0x13)) break;
        cVar1 = *(char *)(param_3 + 2);
        if (((cVar1 == '\n') || (cVar1 == '\v')) || (cVar1 == '\a')) {
          pwVar8 = (wchar_t *)param_3[3];
          goto LAB_7ff6ce742847;
        }
      }
      else {
LAB_7ff6ce742847:
        uVar2 = *(ushort *)((longlong)param_3 + 0x4a);
        uVar3 = *(ushort *)(param_3 + 9);
        plVar5 = (longlong *)(**(code **)(*(longlong *)param_2 + 0x58))(param_2);
        uVar4 = (**(code **)(*(longlong *)param_2 + 0x20))(param_2);
        local_58 = (**(code **)(*plVar5 + 0x50))(plVar5);
        local_50 = uVar4;
        local_48 = uVar9;
        in_RAX = (wchar_t *)
                 ElReader_ConvertValue
                           (param_1,(float *)((ulonglong)uVar3 +
                                             param_4 + (int)((uint)uVar2 * iVar7)),pwVar8,
                            (longlong)param_3,param_5,param_6,&local_58);
        if ((char)in_RAX == '\0') {
          if (*(char *)((longlong)param_3 + 0x11) != '\0') {
LAB_7ff6ce742909:
            return (ulonglong)in_RAX & 0xffffffffffffff00;
          }
          in_RAX = (wchar_t *)(ulonglong)(uint)(int)*(char *)((longlong)param_3 + 0x13);
          if (iVar7 < *(char *)((longlong)param_3 + 0x13)) break;
        }
      }
      uVar6 = (uint)*(char *)((longlong)param_3 + 0x12);
      local_res18 = local_res18 + 0x10;
      iVar7 = iVar7 + 1;
      in_RAX = (wchar_t *)(ulonglong)uVar6;
    } while (iVar7 < (int)uVar6);
  }
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}



// ===== sub_42930  ElReader_ApplyDefault  size=276 =====

undefined8
ElReader_ApplyDefault
          (longlong param_1,longlong param_2,longlong param_3,longlong *param_4,void *param_5,
          char param_6)

{
  char cVar1;
  wchar_t *pwVar2;
  ulonglong uVar3;
  longlong lVar4;
  int iVar5;
  wchar_t *pwVar6;
  wchar_t *pwVar7;
  bool bVar8;
  
  cVar1 = *(char *)(param_2 + 0x10);
  uVar3 = 0;
  if (((cVar1 == '\n') || (cVar1 == '\v')) || (cVar1 == '\a')) {
    return 1;
  }
  iVar5 = 0;
  if ('\0' < *(char *)(param_2 + 0x12)) {
    do {
      if (*(char *)(param_2 + 0x10) != '\x1a') {
        pwVar2 = *(wchar_t **)(param_2 + 0x18);
        bVar8 = pwVar2 == (wchar_t *)0x0;
        if (!bVar8) {
          lVar4 = 1;
          pwVar6 = pwVar2;
          pwVar7 = L"";
          do {
            if (lVar4 == 0) break;
            lVar4 = lVar4 + -1;
            bVar8 = *pwVar6 == *pwVar7;
            pwVar6 = pwVar6 + 1;
            pwVar7 = pwVar7 + 1;
          } while (bVar8);
          if ((bVar8) ||
             ((uVar3 = ElReader_ConvertValue
                                 (param_1,(float *)((ulonglong)*(ushort *)(param_2 + 0x48) +
                                                   param_3 + (int)((uint)*(ushort *)(param_2 + 0x4a)
                                                                  * iVar5)),pwVar2,param_2,param_4,
                                  param_6,param_5), (char)uVar3 == '\0' &&
              (uVar3 = (ulonglong)(uint)(int)*(char *)(param_2 + 0x13),
              iVar5 < *(char *)(param_2 + 0x13))))) break;
        }
      }
      uVar3 = (ulonglong)(uint)(int)*(char *)(param_2 + 0x12);
      iVar5 = iVar5 + 1;
    } while (iVar5 < *(char *)(param_2 + 0x12));
  }
  return CONCAT71((int7)(uVar3 >> 8),1);
}



// ===== sub_42A50  ElReader_BuildRuntimeSchema  size=705 =====

ulonglong ElReader_BuildRuntimeSchema(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  undefined1 *_Dst;
  longlong lVar3;
  ulonglong in_RAX;
  undefined8 uVar4;
  ulonglong uVar5;
  longlong *plVar6;
  ulonglong uVar7;
  longlong lVar8;
  int iVar9;
  uint uVar10;
  ulonglong uVar11;
  longlong lVar12;
  ulonglong uVar13;
  uint local_res8;
  int local_res10;
  longlong local_res20;
  longlong local_98 [11];
  
  if ((*(longlong *)(param_1 + 8) == 0) || (*(short *)(param_1 + 0x10) < 1)) {
    uVar5 = in_RAX & 0xffffffffffffff00;
  }
  else {
    AliasMap_Constructor(local_98);
    local_res10 = 0;
    if (0 < *(short *)(param_1 + 0x10)) {
      local_res20 = 0;
      do {
        uVar5 = 0;
        lVar1 = *(longlong *)(local_res20 + *(longlong *)(param_1 + 8));
        if ((lVar1 != 0) && (local_res8 = 0, '\0' < *(char *)(lVar1 + 0x18))) {
          uVar13 = uVar5;
          do {
            uVar10 = (uint)uVar5;
            uVar5 = 0;
            lVar2 = *(longlong *)(lVar1 + 0x10);
            lVar12 = *(longlong *)(uVar13 + 0x10 + lVar2);
            _Dst = *(undefined1 **)(lVar12 + 0x10);
            if (_Dst != (undefined1 *)0x0) {
              memset(_Dst,0,(ulonglong)*(ushort *)(lVar12 + 0x1c));
              *(undefined2 *)(_Dst + 4) =
                   *(undefined2 *)(*(longlong *)(uVar13 + 0x10 + lVar2) + 0x1c);
              *(undefined2 *)(_Dst + 2) = 0xffff;
              *_Dst = *(undefined1 *)(uVar13 + 8 + lVar2);
              plVar6 = *(longlong **)(uVar13 + 0x10 + lVar2);
              if (0 < (short)plVar6[3]) {
                uVar7 = uVar5;
                uVar11 = uVar5;
                do {
                  lVar12 = *plVar6;
                  if ((*(longlong *)(uVar7 + 0x18 + lVar12) != 0) &&
                     (*(char *)(uVar7 + 0x45 + lVar12) == '\0')) {
                    ElReader_ApplyDefault
                              (param_1,(longlong)(int)uVar11 * 0x58 + lVar12,(longlong)_Dst,local_98
                               ,(void *)0x0,*(char *)(param_1 + 0x20));
                  }
                  uVar10 = (int)uVar11 + 1;
                  uVar11 = (ulonglong)uVar10;
                  uVar7 = uVar7 + 0x58;
                  plVar6 = *(longlong **)(uVar13 + 0x10 + lVar2);
                } while ((int)uVar10 < (int)(short)plVar6[3]);
                uVar10 = local_res8;
              }
              lVar12 = *(longlong *)(uVar13 + 0x10 + lVar2);
              if (0 < *(short *)(lVar12 + 0x1a)) {
                do {
                  iVar9 = 0;
                  lVar12 = (longlong)(int)uVar5 * 0x20 + *(longlong *)(lVar12 + 8);
                  if (*(void **)(lVar12 + 0x10) != (void *)0x0) {
                    memset(*(void **)(lVar12 + 0x10),0,(ulonglong)*(ushort *)(lVar12 + 0x1a));
                    memmove(*(void **)(lVar12 + 0x10),_Dst,(ulonglong)*(ushort *)(_Dst + 4));
                    *(undefined2 *)(*(longlong *)(lVar12 + 0x10) + 4) =
                         *(undefined2 *)(lVar12 + 0x1a);
                    *(short *)(*(longlong *)(lVar12 + 0x10) + 2) = (short)uVar5;
                    **(undefined1 **)(lVar12 + 0x10) = *(undefined1 *)(uVar13 + 8 + lVar2);
                    if (0 < *(short *)(lVar12 + 0x18)) {
                      lVar8 = 0;
                      do {
                        lVar3 = *(longlong *)(lVar12 + 8);
                        if ((*(longlong *)(lVar8 + 0x18 + lVar3) != 0) &&
                           (*(char *)(lVar8 + 0x45 + lVar3) == '\0')) {
                          ElReader_ApplyDefault
                                    (param_1,(longlong)iVar9 * 0x58 + lVar3,
                                     *(longlong *)(lVar12 + 0x10),local_98,(void *)0x0,
                                     *(char *)(param_1 + 0x20));
                        }
                        iVar9 = iVar9 + 1;
                        lVar8 = lVar8 + 0x58;
                      } while (iVar9 < *(short *)(lVar12 + 0x18));
                    }
                  }
                  uVar10 = (int)uVar5 + 1;
                  uVar5 = (ulonglong)uVar10;
                  lVar12 = *(longlong *)(uVar13 + 0x10 + lVar2);
                } while ((int)uVar10 < (int)*(short *)(lVar12 + 0x1a));
                uVar10 = local_res8;
              }
            }
            local_res8 = uVar10 + 1;
            uVar5 = (ulonglong)local_res8;
            uVar13 = uVar13 + 0x38;
          } while ((int)local_res8 < (int)*(char *)(lVar1 + 0x18));
        }
        local_res10 = local_res10 + 1;
        local_res20 = local_res20 + 8;
      } while (local_res10 < *(short *)(param_1 + 0x10));
    }
    uVar4 = AliasMap_Destructor(local_98);
    uVar5 = CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
  }
  return uVar5;
}



// ===== sub_42D20  ElReader_Initialize  size=37 =====

undefined8
ElReader_Initialize(longlong param_1,undefined8 param_2,undefined2 param_3,undefined8 param_4,
                   undefined1 param_5)

{
  undefined8 uVar1;
  
  *(undefined8 *)(param_1 + 8) = param_2;
  *(undefined2 *)(param_1 + 0x10) = param_3;
  *(undefined1 *)(param_1 + 0x20) = param_5;
  *(undefined8 *)(param_1 + 0x18) = param_4;
  uVar1 = ElReader_BuildRuntimeSchema(param_1);
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}



// ===== sub_42D50  ElReader_HandleAlias  size=589 =====

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

bool ElReader_HandleAlias
               (longlong param_1,wchar_t *param_2,undefined8 *param_3,longlong param_4,
               longlong *param_5,undefined8 *param_6)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong *plVar6;
  short sVar7;
  longlong lVar8;
  undefined1 auStackY_12c8 [32];
  short local_1288;
  undefined1 local_1286 [142];
  wchar_t local_11f8;
  undefined1 local_11f6 [414];
  undefined8 local_1058;
  ulonglong local_58;
  
  local_58 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_12c8;
  local_1058._0_1_ = 0;
  memset((void *)((longlong)&local_1058 + 1),0,0xfff);
  plVar6 = *(longlong **)(param_4 + 0x10);
  sVar7 = 0;
  if (0 < (short)plVar6[3]) {
    do {
      iVar3 = _wcsicmp(L"alias",*(wchar_t **)((longlong)sVar7 * 0x58 + *plVar6));
      if (iVar3 == 0) {
        if (sVar7 < 0) {
          return true;
        }
        plVar6 = *(longlong **)(param_4 + 0x10);
        if (*(char *)(*plVar6 + 0x45 + (longlong)sVar7 * 0x58) != '\0') {
          return true;
        }
        if (*(char *)(param_3 + 5) != '\0') {
          uVar4 = *param_6;
          goto LAB_7ff6ce742ed9;
        }
        bVar1 = false;
        iVar3 = 0;
        if ((short)plVar6[3] < 1) {
          return false;
        }
        lVar8 = 0;
        do {
          if (*(char *)(lVar8 + 0x11 + *plVar6) != '\0') {
            bVar1 = true;
            uVar4 = ElReader_ReadColumnRequired
                              (param_1,param_2,(undefined8 *)((longlong)iVar3 * 0x58 + *plVar6),
                               (longlong)&local_1058,param_5,'\0');
            if ((char)uVar4 == '\0') {
              return false;
            }
          }
          plVar6 = *(longlong **)(param_4 + 0x10);
          iVar3 = iVar3 + 1;
          lVar8 = lVar8 + 0x58;
        } while (iVar3 < (short)plVar6[3]);
        if (bVar1) {
          uVar4 = *(undefined8 *)
                   (local_11f6 + (ulonglong)*(ushort *)((longlong)plVar6 + 0x1e) + 0x19e);
LAB_7ff6ce742ed9:
          local_1288 = 0;
          memset(local_1286,0,0x8c);
          uVar5 = ElReader_ReadColumnRequired
                            (param_1,param_2,&PTR_u_alias_7ff6ce752cd0,(longlong)&local_1288,param_5
                             ,'\0');
          if ((char)uVar5 != '\0') {
            if (local_1288 == 0) {
              return *(char *)(**(longlong **)(param_4 + 0x10) + 0x13 + (longlong)sVar7 * 0x58) ==
                     '\0';
            }
            local_11f8 = L'\0';
            memset(local_11f6,0,400);
            ElReader_Vsnwprintf(&local_11f8,0xc9,L"%s:%s",*param_3);
            cVar2 = (**(code **)(*param_5 + 0x10))(param_5,&local_11f8,uVar4);
            return cVar2 != '\0';
          }
        }
        return false;
      }
      plVar6 = *(longlong **)(param_4 + 0x10);
      sVar7 = sVar7 + 1;
    } while (sVar7 < (short)plVar6[3]);
  }
  return true;
}



// ===== sub_42FA0  ElReader_GetElementInfo  size=290 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_GetElementInfo
                    (longlong param_1,wchar_t *param_2,longlong param_3,undefined1 *param_4)

{
  ushort uVar1;
  int iVar2;
  ulonglong uVar3;
  undefined4 extraout_var;
  longlong lVar4;
  short sVar5;
  undefined1 auStackY_e8 [32];
  wchar_t local_b8;
  undefined1 local_b6 [126];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_e8;
  *param_4 = *(undefined1 *)(param_3 + 8);
  *(undefined2 *)(param_4 + 2) = 0xffff;
  *(undefined2 *)(param_4 + 4) = *(undefined2 *)(*(longlong *)(param_3 + 0x10) + 0x1c);
  uVar3 = *(ulonglong *)(param_3 + 0x10);
  if (*(short *)(uVar3 + 0x1a) < 1) {
LAB_7ff6ce7430a2:
    uVar3 = CONCAT71((int7)(uVar3 >> 8),1);
  }
  else {
    sVar5 = 0;
    local_b8 = L'\0';
    memset(local_b6,0,0x78);
    uVar3 = ElReader_ReadColumnRequired
                      (param_1,param_2,&PTR_u_type_7ff6ce752d30,(longlong)&local_b8,(longlong *)0x0,
                       '\0');
    if ((((char)uVar3 != '\0') && (local_b8 != L'\0')) &&
       (lVar4 = *(longlong *)(param_3 + 0x10), 0 < *(short *)(lVar4 + 0x1a))) {
      do {
        iVar2 = _wcsicmp(&local_b8,*(wchar_t **)((longlong)sVar5 * 0x20 + *(longlong *)(lVar4 + 8)))
        ;
        uVar3 = CONCAT44(extraout_var,iVar2);
        if (iVar2 == 0) {
          if (-1 < sVar5) {
            *(short *)(param_4 + 2) = sVar5;
            uVar1 = *(ushort *)
                     ((longlong)sVar5 * 0x20 + 0x1a +
                     *(longlong *)(*(longlong *)(param_3 + 0x10) + 8));
            uVar3 = (ulonglong)uVar1;
            *(ushort *)(param_4 + 4) = uVar1;
            goto LAB_7ff6ce7430a2;
          }
          break;
        }
        lVar4 = *(longlong *)(param_3 + 0x10);
        sVar5 = sVar5 + 1;
      } while (sVar5 < *(short *)(lVar4 + 0x1a));
    }
    uVar3 = uVar3 & 0xffffffffffffff00;
  }
  return uVar3;
}



// ===== sub_430D0  ElReader_GetDefaultRecord  size=250 =====

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong ElReader_GetDefaultRecord
                    (longlong param_1,wchar_t *param_2,longlong param_3,void *param_4)

{
  ulonglong uVar1;
  void *pvVar2;
  void *_Src;
  undefined1 auStackY_e8 [32];
  wchar_t local_b8;
  undefined1 local_b6 [126];
  ulonglong local_38;
  
  local_38 = DAT_7ff6ce7a41c0 ^ (ulonglong)auStackY_e8;
  uVar1 = *(ulonglong *)(param_3 + 0x10);
  _Src = *(void **)(uVar1 + 0x10);
  if (_Src == (void *)0x0) goto LAB_7ff6ce743107;
  if (0 < *(short *)(uVar1 + 0x1a)) {
    local_b8 = L'\0';
    memset(local_b6,0,0x78);
    uVar1 = ElReader_ReadColumnRequired
                      (param_1,param_2,&PTR_u_type_7ff6ce752d30,(longlong)&local_b8,(longlong *)0x0,
                       '\0');
    if (((char)uVar1 == '\0') || (local_b8 == L'\0')) {
LAB_7ff6ce743107:
      return uVar1 & 0xffffffffffffff00;
    }
    uVar1 = ElReader_FindChildElementIndex(param_1,&local_b8,param_3);
    if ((short)uVar1 < 0) goto LAB_7ff6ce743107;
    pvVar2 = *(void **)(param_3 + 0x10);
    _Src = *(void **)((longlong)(short)uVar1 * 0x20 + 0x10 + *(longlong *)((longlong)pvVar2 + 8));
    if (_Src == (void *)0x0) goto LAB_7ff6ce7431ac;
  }
  pvVar2 = memmove(param_4,_Src,(ulonglong)*(ushort *)((longlong)_Src + 4));
LAB_7ff6ce7431ac:
  return CONCAT71((int7)((ulonglong)pvVar2 >> 8),1);
}



// ===== sub_431D0  ElReader_ReadColumns  size=347 =====

ulonglong ElReader_ReadColumns
                    (longlong param_1,wchar_t *param_2,longlong param_3,longlong param_4,
                    longlong param_5,longlong *param_6,undefined8 *param_7)

{
  ushort uVar1;
  ulonglong uVar2;
  longlong *plVar3;
  longlong lVar4;
  int iVar5;
  int iVar6;
  
  if ((*(char *)(param_3 + 0x28) != '\0') && (param_7 != (undefined8 *)0x0)) {
    *(undefined8 *)((ulonglong)*(ushort *)(*(longlong *)(param_4 + 0x10) + 0x1e) + param_5) =
         *param_7;
  }
  plVar3 = *(longlong **)(param_4 + 0x10);
  iVar5 = 0;
  iVar6 = 0;
  if (0 < (short)plVar3[3]) {
    lVar4 = 0;
    do {
      if (((*(char *)(param_4 + 8) == '\x01') || (*(char *)(*plVar3 + 0x11 + lVar4) == '\0')) &&
         (uVar2 = ElReader_ReadColumnRequired
                            (param_1,param_2,(undefined8 *)((longlong)iVar6 * 0x58 + *plVar3),
                             param_5,param_6,*(char *)(param_1 + 0x20)), (char)uVar2 == '\0'))
      goto LAB_7ff6ce743327;
      plVar3 = *(longlong **)(param_4 + 0x10);
      iVar6 = iVar6 + 1;
      lVar4 = lVar4 + 0x58;
    } while (iVar6 < (short)plVar3[3]);
  }
  uVar1 = *(ushort *)(param_5 + 2);
  uVar2 = (ulonglong)uVar1;
  if (-1 < (short)uVar1) {
    uVar2 = *(ulonglong *)(param_4 + 0x10);
    lVar4 = (longlong)(short)uVar1 * 0x20 + *(longlong *)(uVar2 + 8);
    if (0 < *(short *)(lVar4 + 0x18)) {
      do {
        uVar2 = ElReader_ReadColumnRequired
                          (param_1,param_2,
                           (undefined8 *)((longlong)iVar5 * 0x58 + *(longlong *)(lVar4 + 8)),param_5
                           ,param_6,*(char *)(param_1 + 0x20));
        if ((char)uVar2 == '\0') {
LAB_7ff6ce743327:
          return uVar2 & 0xffffffffffffff00;
        }
        iVar5 = iVar5 + 1;
        lVar4 = (longlong)*(short *)(param_5 + 2) * 0x20 +
                *(longlong *)(*(longlong *)(param_4 + 0x10) + 8);
        uVar2 = (ulonglong)(uint)(int)*(short *)(lVar4 + 0x18);
      } while (iVar5 < *(short *)(lVar4 + 0x18));
    }
  }
  return CONCAT71((int7)(uVar2 >> 8),1);
}



// ===== sub_43330  ElReader_ReadColumnsOptional  size=347 =====

ulonglong ElReader_ReadColumnsOptional
                    (longlong param_1,wchar_t *param_2,longlong param_3,longlong param_4,
                    longlong param_5,longlong *param_6,undefined8 *param_7)

{
  ushort uVar1;
  ulonglong uVar2;
  longlong *plVar3;
  longlong lVar4;
  int iVar5;
  int iVar6;
  
  if ((*(char *)(param_3 + 0x28) != '\0') && (param_7 != (undefined8 *)0x0)) {
    *(undefined8 *)((ulonglong)*(ushort *)(*(longlong *)(param_4 + 0x10) + 0x1e) + param_5) =
         *param_7;
  }
  plVar3 = *(longlong **)(param_4 + 0x10);
  iVar5 = 0;
  iVar6 = 0;
  if (0 < (short)plVar3[3]) {
    lVar4 = 0;
    do {
      if (((*(char *)(param_4 + 8) == '\x01') || (*(char *)(*plVar3 + 0x11 + lVar4) == '\0')) &&
         (uVar2 = ElReader_ReadColumnOptional
                            (param_1,param_2,(undefined8 *)((longlong)iVar6 * 0x58 + *plVar3),
                             param_5,param_6,*(char *)(param_1 + 0x20)), (char)uVar2 == '\0'))
      goto LAB_7ff6ce743487;
      plVar3 = *(longlong **)(param_4 + 0x10);
      iVar6 = iVar6 + 1;
      lVar4 = lVar4 + 0x58;
    } while (iVar6 < (short)plVar3[3]);
  }
  uVar1 = *(ushort *)(param_5 + 2);
  uVar2 = (ulonglong)uVar1;
  if (-1 < (short)uVar1) {
    uVar2 = *(ulonglong *)(param_4 + 0x10);
    lVar4 = (longlong)(short)uVar1 * 0x20 + *(longlong *)(uVar2 + 8);
    if (0 < *(short *)(lVar4 + 0x18)) {
      do {
        uVar2 = ElReader_ReadColumnOptional
                          (param_1,param_2,
                           (undefined8 *)((longlong)iVar5 * 0x58 + *(longlong *)(lVar4 + 8)),param_5
                           ,param_6,*(char *)(param_1 + 0x20));
        if ((char)uVar2 == '\0') {
LAB_7ff6ce743487:
          return uVar2 & 0xffffffffffffff00;
        }
        iVar5 = iVar5 + 1;
        lVar4 = (longlong)*(short *)(param_5 + 2) * 0x20 +
                *(longlong *)(*(longlong *)(param_4 + 0x10) + 8);
        uVar2 = (ulonglong)(uint)(int)*(short *)(lVar4 + 0x18);
      } while (iVar5 < *(short *)(lVar4 + 0x18));
    }
  }
  return CONCAT71((int7)(uVar2 >> 8),1);
}



// ===== sub_43490  ElReader_FindElement  size=189 =====

char ElReader_FindElement
               (longlong param_1,wchar_t *param_2,undefined8 *param_3,longlong *param_4,
               undefined8 *param_5)

{
  char cVar1;
  bool bVar2;
  wchar_t *pwVar3;
  
  if (*(longlong *)(param_1 + 8) == 0) {
    return -1;
  }
  if ((*(char *)(param_3 + 5) == '\0') || (param_5 != (undefined8 *)0x0)) {
    pwVar3 = (wchar_t *)(**(code **)(*(longlong *)param_2 + 0x18))(param_2);
    cVar1 = ElReader_FindElementIndex(param_1,pwVar3,(longlong)param_3);
    if (cVar1 < '\0') {
      cVar1 = -1;
    }
    else {
      bVar2 = ElReader_HandleAlias
                        (param_1,param_2,param_3,(longlong)cVar1 * 0x38 + param_3[2],param_4,param_5
                        );
      if (!bVar2) {
        cVar1 = -1;
      }
    }
  }
  else {
    cVar1 = -1;
  }
  return cVar1;
}



// ===== sub_43550  ElReader_GetColumnType  size=151 =====

char ElReader_GetColumnType(longlong param_1,wchar_t *param_2,longlong param_3,undefined1 *param_4)

{
  char cVar1;
  wchar_t *pwVar2;
  ulonglong uVar3;
  
  if (*(longlong *)(param_1 + 8) == 0) {
    cVar1 = -1;
  }
  else {
    pwVar2 = (wchar_t *)(**(code **)(*(longlong *)param_2 + 0x18))(param_2);
    cVar1 = ElReader_FindElementIndex(param_1,pwVar2,param_3);
    if (cVar1 < '\0') {
      cVar1 = -1;
    }
    else {
      uVar3 = ElReader_GetElementInfo
                        (param_1,param_2,(longlong)cVar1 * 0x38 + *(longlong *)(param_3 + 0x10),
                         param_4);
      if ((char)uVar3 == '\0') {
        cVar1 = -1;
      }
    }
  }
  return cVar1;
}



// ===== sub_435F0  ElReader_ReadRecord  size=277 =====

char ElReader_ReadRecord(longlong param_1,wchar_t *param_2,longlong param_3,undefined4 *param_4,
                        ulonglong param_5,longlong *param_6,undefined8 *param_7)

{
  char cVar1;
  wchar_t *pwVar2;
  ulonglong uVar3;
  
  if (*(longlong *)(param_1 + 8) == 0) {
    return -1;
  }
  pwVar2 = (wchar_t *)(**(code **)(*(longlong *)param_2 + 0x18))(param_2);
  cVar1 = ElReader_FindElementIndex(param_1,pwVar2,param_3);
  if ((cVar1 < '\0') || (param_5 < 6)) {
    cVar1 = -1;
  }
  else {
    *param_4 = 0;
    *(undefined2 *)(param_4 + 1) = 0;
    uVar3 = ElReader_GetElementInfo
                      (param_1,param_2,(longlong)cVar1 * 0x38 + *(longlong *)(param_3 + 0x10),
                       (undefined1 *)param_4);
    if (((char)uVar3 == '\0') || (param_5 < *(ushort *)(param_4 + 1))) {
      cVar1 = -1;
    }
    else {
      memset((void *)((longlong)param_4 + 6),0,(ulonglong)*(ushort *)(param_4 + 1) - 6);
      uVar3 = ElReader_ReadColumns
                        (param_1,param_2,param_3,
                         (longlong)cVar1 * 0x38 + *(longlong *)(param_3 + 0x10),(longlong)param_4,
                         param_6,param_7);
      if ((char)uVar3 == '\0') {
        cVar1 = -1;
      }
    }
  }
  return cVar1;
}



// ===== sub_43710  ElReader_ReadRecordWithDefault  size=392 =====

char ElReader_ReadRecordWithDefault
               (longlong *param_1,wchar_t *param_2,longlong param_3,char *param_4,ulonglong param_5,
               longlong *param_6,undefined8 *param_7)

{
  char cVar1;
  wchar_t *pwVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  longlong lVar5;
  
  if (param_1[1] == 0) {
    cVar1 = -1;
  }
  else {
    pwVar2 = (wchar_t *)(**(code **)(*(longlong *)param_2 + 0x18))(param_2);
    cVar1 = ElReader_FindElementIndex(param_1,pwVar2,param_3);
    if (cVar1 < '\0') {
      cVar1 = -1;
    }
    else if (param_5 < 6) {
      cVar1 = -1;
    }
    else {
      lVar5 = *(longlong *)(param_3 + 0x10) + (longlong)cVar1 * 0x38;
      if (**(char **)(*(longlong *)(lVar5 + 0x10) + 0x10) == (char)*(undefined8 *)(lVar5 + 8)) {
        uVar3 = ElReader_GetDefaultRecord((longlong)param_1,param_2,lVar5,param_4);
        if ((((char)uVar3 == '\0') || (*(char *)(param_3 + 0x18) <= *param_4)) ||
           (param_5 < *(ushort *)(param_4 + 4))) {
          cVar1 = -1;
        }
        else {
          uVar4 = ElReader_ReadColumnsOptional
                            ((longlong)param_1,param_2,param_3,
                             (longlong)cVar1 * 0x38 + *(longlong *)(param_3 + 0x10),
                             (longlong)param_4,param_6,param_7);
          if ((char)uVar4 == '\0') {
            cVar1 = -1;
          }
        }
      }
      else {
        cVar1 = (**(code **)(*param_1 + 0x18))
                          (param_1,param_2,param_3,param_4,param_5,param_6,param_7);
      }
    }
  }
  return cVar1;
}



// ===== sub_438A0  ElReader_WideCompareN  size=135 =====

undefined4 ElReader_WideCompareN(wint_t *param_1,wint_t *param_2,longlong param_3)

{
  wint_t wVar1;
  wint_t wVar2;
  undefined4 uVar3;
  
  while( true ) {
    if (param_3 == 0) {
      return 0;
    }
    wVar1 = towupper(*param_1);
    wVar2 = towupper(*param_2);
    if (wVar1 != wVar2) break;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    param_3 = param_3 + -1;
  }
  wVar1 = towupper(*param_1);
  wVar2 = towupper(*param_2);
  uVar3 = 1;
  if (wVar1 < wVar2) {
    uVar3 = 0xffffffff;
  }
  return uVar3;
}



// ===== sub_43CA0  WideString_Reserve  size=275 =====

void WideString_Reserve(undefined8 *param_1,ulonglong param_2,longlong param_3)

{
  ulonglong uVar1;
  undefined **ppuVar2;
  undefined8 *_Dst;
  ulonglong uVar3;
  undefined8 *_Src;
  ulonglong uVar4;
  undefined8 uVar5;
  
  uVar5 = 0xfffffffffffffffe;
  uVar4 = param_2 | 7;
  if (uVar4 < 0x7fffffffffffffff) {
    uVar1 = param_1[3];
    uVar3 = uVar1 >> 1;
    if ((uVar4 / 3 < uVar3) && (uVar4 = uVar3 + uVar1, 0x7ffffffffffffffe - uVar3 < uVar1)) {
      uVar4 = 0x7ffffffffffffffe;
    }
  }
  else {
    uVar4 = param_2;
  }
  ppuVar2 = DataReader_GetAllocator(1);
  _Dst = (undefined8 *)
         (**(code **)*ppuVar2)
                   (ppuVar2,uVar4 * 2 + 2,
                    L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
                    ,0x48,uVar5);
  if (param_3 != 0) {
    if ((ulonglong)param_1[3] < 8) {
      _Src = param_1;
    }
    else {
      _Src = (undefined8 *)*param_1;
    }
    memmove(_Dst,_Src,param_3 * 2);
  }
  if (7 < (ulonglong)param_1[3]) {
    uVar5 = *param_1;
    ppuVar2 = DataReader_GetAllocator(1);
    (**(code **)(*ppuVar2 + 0x10))
              (ppuVar2,uVar5,
               L"e:\\dailybuild01\\platformbinary-garena-0.0.210\\depot\\branch\\210grn\\program\\library\\datareader\\src\\StlMemory.h"
               ,0x4c);
  }
  *param_1 = _Dst;
  param_1[3] = uVar4;
  param_1[2] = param_3;
  if (7 < uVar4) {
    param_1 = _Dst;
  }
  *(undefined2 *)((longlong)param_1 + param_3 * 2) = 0;
  return;
}


