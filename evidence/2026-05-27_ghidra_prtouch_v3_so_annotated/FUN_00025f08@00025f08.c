/* FUN_00025f08 @ 00025f08 */

void FUN_00025f08(int param_1,code *UNRECOVERED_JUMPTABLE,undefined4 param_3)

{
  int iVar1;
  
  if ((*(int *)(param_1 + 8) != 0) &&
     (iVar1 = (*UNRECOVERED_JUMPTABLE)(*(int *)(param_1 + 8),param_3), iVar1 != 0)) {
    return;
  }
  if (*(int *)(param_1 + 0xc) == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00025f3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(*(int *)(param_1 + 0xc),param_3);
  return;
}

