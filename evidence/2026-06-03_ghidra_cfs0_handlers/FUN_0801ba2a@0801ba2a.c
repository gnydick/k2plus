/* FUN_0801ba2a @ 0801ba2a (depth 2) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0801ba2a(int param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 unaff_r4;
  int extraout_r12;
  
  if (*(char *)(iRam0801bc90 + 2) != '\0') {
    iVar5 = 1;
    uVar1 = 3;
    iVar4 = iRam0801bc90 + 2;
    goto FUN_0801b8f6;
  }
  if (param_1 == 1) {
    FUN_0801df30(*(undefined1 *)(*(int *)(DAT_0801bbf0 + 0xc) + 2));
code_r0x0801ba6c:
    uVar1 = 0;
  }
  else {
    if (param_1 == 2) {
      FUN_0801df4a(*(undefined1 *)(*(int *)(DAT_0801bbf0 + 0xc) + 7));
      goto code_r0x0801ba6c;
    }
    if (param_1 == 0) {
      FUN_0801df64();
      goto code_r0x0801ba6c;
    }
    uVar1 = 1;
  }
  iVar4 = 0;
  iVar5 = 0;
FUN_0801b8f6:
  if (*(char *)(_DAT_0801bc80 + 2) != '\0') {
    *(undefined1 *)(_DAT_0801bc80 + 2) = 0;
    return;
  }
  puVar2 = (undefined1 *)thunk_FUN_0802d084(iVar5 + 6);
  iVar3 = DAT_0801bbf0;
  *puVar2 = 0xf7;
  puVar2[1] = **(undefined1 **)(iVar3 + 8);
  puVar2[2] = (char)iVar5 + '\x03';
  puVar2[3] = uVar1;
  puVar2[4] = 7;
  for (iVar3 = 0; iVar3 < iVar5; iVar3 = iVar3 + 1) {
    puVar2[iVar3 + 5] = *(undefined1 *)(iVar4 + iVar3);
  }
  uVar1 = FUN_0801b7f0(puVar2 + 2,iVar5 + 3);
  puVar2[iVar5 + 5] = uVar1;
  FUN_08023708(*(undefined4 *)(extraout_r12 + 0x14),0,puVar2,iVar5 + 6,unaff_r4);
  thunk_FUN_0802d330(puVar2);
  return;
}

