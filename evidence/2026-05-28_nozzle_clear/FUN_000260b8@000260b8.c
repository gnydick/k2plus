/* FUN_000260b8 @ 000260b8 (depth 0) */

void FUN_000260b8(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  code *UNRECOVERED_JUMPTABLE_00;
  
  UNRECOVERED_JUMPTABLE_00 = *(code **)(*(int *)(param_1 + 8) + 4);
  uVar2 = *(uint *)(*(int *)(param_1 + 8) + 8);
  if ((uVar2 & 0x20) == 0) {
    uVar1 = *(undefined4 *)(param_1 + 0xc);
  }
  else {
    uVar1 = 0;
  }
  if ((uVar2 & 2) == 0) {
                    /* WARNING: Could not recover jumptable at 0x000260f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE_00)(uVar1);
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x000260e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE_00)();
  return;
}

