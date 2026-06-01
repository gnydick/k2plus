/* FUN_00027ea4 @ 00027ea4 */

undefined4 FUN_00027ea4(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 extraout_r1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 8);
  if (*(int *)(param_1 + 0x10) >> 1 < iVar2 && iVar2 < *(int *)(param_1 + 0x10)) {
    FUN_00027a8c/*=Py_INCREF*/(param_2);
    *(undefined4 *)(*(int *)(param_1 + 0xc) + iVar2 * 4) = extraout_r1;
    FUN_00027a48(param_1 + 8,iVar2 + 1);
    return 0;
  }
  uVar1 = PyList_Append();
  return uVar1;
}

