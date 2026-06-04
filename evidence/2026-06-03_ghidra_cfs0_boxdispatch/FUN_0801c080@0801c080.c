/* FUN_0801c080 @ 0801c080 (depth 1) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0801c080(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined1 uVar2;
  char *pcVar3;
  uint uVar4;
  int iVar5;
  undefined1 *puVar6;
  char *pcVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  bool bVar11;
  undefined4 local_18;
  
  puVar9 = &local_18;
  *(char *)(DAT_0801c128 + -0x69) = param_1[3];
  puVar6 = DAT_0801c0e8;
  *_DAT_0801c12c = 1;
  puVar6[5] = 1;
  local_18 = param_4;
  FUN_0802a7ec(DAT_0801c128);
  FUN_0802cd4c(s_get_cmd_0x_x_0801c14c,param_1[3]);
  pcVar3 = DAT_0801c0e0;
  uVar4 = (uint)(byte)param_1[3];
  if (uVar4 == 0x10) {
    iVar5 = FUN_0801b9c6(0x10,param_1[1],6);
    if (iVar5 != 0) {
      return;
    }
    iVar5 = FUN_0801b98c(param_1[4],DAT_0801c5f8,1);
    if (iVar5 != 0) {
      uVar8 = 0x10;
      goto LAB_0801c42a;
    }
    FUN_080115c6(*pcVar3,param_1[5],param_1[6]);
    goto LAB_0801c5be;
  }
  if (uVar4 < 0x11) {
    bVar11 = 0xf < uVar4;
switchD_0801c172_default:
    if (!bVar11) {
                    /* WARNING: Could not recover jumptable at 0x0801c0b2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&DAT_0801c0b6 + (uint)(byte)(&DAT_0801c0b6)[uVar4] * 2))();
      return;
    }
    goto LAB_0801c5ae;
  }
  if (uVar4 == 0x52) {
    local_18 = 0;
    iVar5 = FUN_0801b9c6(0x52,param_1[1],3);
    if (iVar5 != 0) {
      return;
    }
    local_18._0_2_ = CONCAT11(*puVar6,puVar6[1]);
    uVar10 = 2;
    uVar8 = 0;
    uVar4 = 0x53;
  }
  else {
    if (0x52 < uVar4) {
      bVar11 = 10 < uVar4 - 0x53;
      switch(uVar4) {
      case 0x53:
        iVar5 = FUN_0801b9c6(0x52,param_1[1],5);
        if (iVar5 != 0) {
          return;
        }
        *DAT_0801c5fc = param_1[4];
        *DAT_0801c600 = param_1[5];
        break;
      case 0x54:
      case 0x57:
      case 0x58:
      case 0x59:
      case 0x5a:
        goto LAB_0801c5ae;
      case 0x55:
        iVar5 = FUN_0801b9c6(0x55,param_1[1],4);
        if (iVar5 != 0) {
          return;
        }
        FUN_0801bf4e(param_1[4]);
        break;
      case 0x56:
        iVar5 = FUN_0801b9c6(0x56,param_1[1],3);
        if (iVar5 != 0) {
          return;
        }
        FUN_0801b8f6(0x56,0,0);
LAB_0801c4c0:
        FUN_0802eb00(100);
        FUN_08023060();
        break;
      case 0x5b:
        iVar5 = FUN_0801b9c6(0x5b,param_1[1],3);
        if (iVar5 != 0) {
          return;
        }
        FUN_0801bfbe();
        break;
      case 0x5c:
        iVar5 = FUN_0801b9c6(0x5c,param_1[1],0x13);
        if (iVar5 != 0) {
          return;
        }
        FUN_0801bfec(param_1 + 4);
        break;
      case 0x5d:
        iVar5 = FUN_0801b9c6(0x5d,param_1[1],3);
        if (iVar5 != 0) {
          return;
        }
        FUN_08014a32();
        break;
      default:
        goto switchD_0801c172_default;
      }
      goto LAB_0801c5be;
    }
    if (uVar4 == 0x15) {
      iVar5 = FUN_0801b9c6(0x15,param_1[1],3);
      if (iVar5 != 0) {
        return;
      }
      FUN_0801bf72();
      goto LAB_0801c5be;
    }
    if (uVar4 < 0x16) {
      if (uVar4 == 0x11) {
        iVar5 = FUN_0801b9c6(0x11,param_1[1],5);
        if (iVar5 != 0) {
          return;
        }
        iVar5 = FUN_0801b98c(param_1[4],DAT_0801c5f8,0);
        if (iVar5 != 0) {
          uVar8 = 0x11;
LAB_0801c42a:
          FUN_0801b8f6(uVar8,1,0);
          return;
        }
        cVar1 = param_1[5];
        if (cVar1 == '\x01') {
          FUN_0801a7bc(*pcVar3);
        }
        FUN_08011c5a(*pcVar3,cVar1);
        goto LAB_0801c5be;
      }
      if (uVar4 == 0x13) {
        iVar5 = FUN_0801b9c6(0x13,param_1[1],4);
        if (iVar5 != 0) {
          return;
        }
        iVar5 = FUN_0801b98c(param_1[4],DAT_0801c5f8,1);
        if (iVar5 != 0) {
          uVar8 = 0x13;
          goto LAB_0801c42a;
        }
        FUN_08011c8c(*pcVar3);
        goto LAB_0801c5be;
      }
      bVar11 = uVar4 == 0x14;
    }
    else {
      if (uVar4 == 0x30) {
        iVar5 = FUN_0801b9c6(0x30,param_1[1],4);
        if (iVar5 != 0) {
          return;
        }
        FUN_0801bfa0(param_1[4]);
        goto LAB_0801c5be;
      }
      if (uVar4 == 0x50) {
        iVar5 = FUN_0801b9c6(0x50,param_1[1],4);
        if (iVar5 != 0) {
          return;
        }
        pcVar7 = (char *)FUN_0801ea5a(6);
        uVar2 = **(undefined1 **)(pcVar3 + 8);
        if (param_1[4] == *pcVar7) {
          if (*param_1 != -0x16) {
            if (*param_1 == -0x15) {
              **(undefined1 **)(pcVar3 + 8) = 0xeb;
            }
            FUN_0801b8f6(0x50,3,0);
            **(undefined1 **)(pcVar3 + 8) = uVar2;
          }
          goto LAB_0801c5be;
        }
        FUN_0801ea8c(6,param_1 + 4,1);
        FUN_0801eac8();
        if (*param_1 != -0x16) {
          if (*param_1 == -0x15) {
            **(undefined1 **)(pcVar3 + 8) = 0xeb;
          }
          FUN_0801b8f6(0x50,0,0);
          **(undefined1 **)(pcVar3 + 8) = uVar2;
        }
        goto LAB_0801c4c0;
      }
      bVar11 = uVar4 == 0x51;
      if (bVar11) {
        iVar5 = FUN_0801b9c6(0x51,param_1[1],4);
        if (iVar5 != 0) {
          return;
        }
        if (*param_1 == -0x15) {
          pcVar3[3] = param_1[4];
        }
        goto LAB_0801c5be;
      }
    }
    if (bVar11) {
      iVar5 = FUN_0801b9c6(0x14,param_1[1],3);
      if (iVar5 != 0) {
        return;
      }
      puVar6 = (undefined1 *)thunk_FUN_0802d084(0x16);
      *puVar6 = 0x31;
      puVar6[1] = 0x34;
      puVar6[2] = 0x32;
      FUN_080337a0(puVar6 + 3,DAT_0801c5f4,0x13);
      FUN_0801b8f6(0x14,0,puVar6,0x16);
      thunk_FUN_0802d330(puVar6);
      goto LAB_0801c5be;
    }
LAB_0801c5ae:
    if (*param_1 == -0x16) goto LAB_0801c5be;
    uVar10 = 0;
    puVar9 = (undefined4 *)0x0;
    uVar8 = 1;
  }
  FUN_0801b8f6(uVar4,uVar8,puVar9,uVar10);
LAB_0801c5be:
  if (pcVar3[1] != *pcVar3) {
    pcVar3[1] = *pcVar3;
  }
  return;
}

