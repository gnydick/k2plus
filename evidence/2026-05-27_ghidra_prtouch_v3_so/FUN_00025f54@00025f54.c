/* FUN_00025f54 @ 00025f54 */

void FUN_00025f54(int param_1,code *UNRECOVERED_JUMPTABLE,undefined4 param_3)

{
  int iVar1;
  
  if ((*(int *)(param_1 + 8) != 0) &&
     (iVar1 = (*UNRECOVERED_JUMPTABLE)(*(int *)(param_1 + 8),param_3), iVar1 != 0)) {
    return;
  }
  if ((*(int *)(param_1 + 0xc) != 0) &&
     (iVar1 = (*UNRECOVERED_JUMPTABLE)(*(int *)(param_1 + 0xc),param_3), iVar1 != 0)) {
    return;
  }
  if (*(int *)(param_1 + 0x10) == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00025f94. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(*(int *)(param_1 + 0x10),param_3);
  return;
}

