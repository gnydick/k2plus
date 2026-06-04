/* FUN_0801b9de @ 0801b9de (depth 2) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0801b9de(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  undefined4 unaff_r4;
  int extraout_r12;
  
  uVar3 = 0;
  if (*(char *)(iRam0801bc90 + 2) == '\0') {
    if (param_2 == 1) {
      uVar1 = *(undefined1 *)(*(int *)(DAT_0801bbf0 + 0xc) + 1);
      uVar6 = 0;
    }
    else {
      if (param_2 != 2) {
        if (param_2 == 0) {
          FUN_0801a07e();
          goto code_r0x0801ba04;
        }
        uVar3 = 1;
        goto code_r0x0801b9fe;
      }
      uVar1 = *(undefined1 *)(*(int *)(DAT_0801bbf0 + 0xc) + 6);
      uVar6 = 1;
    }
    FUN_08019ffc(param_1,uVar6,uVar1);
  }
  else {
    uVar3 = 3;
code_r0x0801b9fe:
    FUN_08010e3a(uVar3);
  }
code_r0x0801ba04:
  if (*(char *)(_DAT_0801bc80 + 2) != '\0') {
    *(undefined1 *)(_DAT_0801bc80 + 2) = 0;
    return;
  }
  puVar4 = (undefined1 *)thunk_FUN_0802d084(6);
  iVar2 = DAT_0801bbf0;
  *puVar4 = 0xf7;
  puVar4[1] = **(undefined1 **)(iVar2 + 8);
  puVar4[2] = 3;
  puVar4[3] = uVar3;
  puVar4[4] = 6;
  for (puVar5 = (undefined1 *)0x0; (int)puVar5 < 0; puVar5 = puVar5 + 1) {
    (puVar4 + (int)puVar5)[5] = *puVar5;
  }
  uVar3 = FUN_0801b7f0(puVar4 + 2,3);
  puVar4[5] = uVar3;
  FUN_08023708(*(undefined4 *)(extraout_r12 + 0x14),0,puVar4,6,unaff_r4);
  thunk_FUN_0802d330(puVar4);
  return;
}

