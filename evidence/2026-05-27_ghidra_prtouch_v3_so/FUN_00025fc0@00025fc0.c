/* FUN_00025fc0 @ 00025fc0 */

void FUN_00025fc0(int param_1,code *UNRECOVERED_JUMPTABLE,undefined4 param_3)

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
  if ((*(int *)(param_1 + 0x10) != 0) &&
     (iVar1 = (*UNRECOVERED_JUMPTABLE)(*(int *)(param_1 + 0x10),param_3), iVar1 != 0)) {
    return;
  }
  if (*(int *)(param_1 + 0x14) == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0002600c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(*(int *)(param_1 + 0x14),param_3);
  return;
}

