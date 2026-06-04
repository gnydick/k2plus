/* FUN_0801bad6 @ 0801bad6 (depth 2) */

void FUN_0801bad6(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint *puVar3;
  undefined4 uVar4;
  uint uStack_8;
  
  puVar3 = &uStack_8;
  uStack_8 = param_4 & 0xffffff00;
  iVar1 = *(int *)(DAT_0801bbf0 + 0xc);
  if (*(char *)(param_1 + 4) == '\0') {
    if (*(char *)(param_1 + 5) == '\0') {
      *(undefined1 *)(iVar1 + 1) = *(undefined1 *)(param_1 + 6);
    }
    else {
      if (*(char *)(param_1 + 5) != '\x01') goto code_r0x0801bb02;
      *(undefined1 *)(iVar1 + 6) = *(undefined1 *)(param_1 + 6);
    }
  }
  else {
    if (*(char *)(param_1 + 4) != '\x01') {
code_r0x0801bb02:
      uVar4 = 0;
      puVar3 = (uint *)0x0;
      uVar2 = 1;
      goto code_r0x0801bb22;
    }
    if (*(char *)(param_1 + 5) == '\0') {
      *(undefined1 *)(iVar1 + 2) = *(undefined1 *)(param_1 + 6);
    }
    else {
      if (*(char *)(param_1 + 5) != '\x01') goto code_r0x0801bb02;
      *(undefined1 *)(iVar1 + 7) = *(undefined1 *)(param_1 + 6);
    }
  }
  uVar4 = 1;
  uVar2 = 0;
code_r0x0801bb22:
  FUN_0801b8f6(9,uVar2,puVar3,uVar4);
  return;
}

