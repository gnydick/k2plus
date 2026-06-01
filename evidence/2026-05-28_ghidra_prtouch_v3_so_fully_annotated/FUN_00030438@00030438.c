/* FUN_00030438 @ 00030438 */

int FUN_00030438(int param_1,undefined *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 8);
  if ((*(int *)(param_1 + 0x10) >> 1 < iVar2) && (iVar1 = FUN_00025e98(0,iVar2), iVar1 != 0)) {
    iVar1 = **(int **)(param_1 + 0xc);
    FUN_00027a48(param_1 + 8,iVar2 + -1);
    memmove(*(void **)(param_1 + 0xc),(void *)((int)*(void **)(param_1 + 0xc) + 4),(iVar2 + -1) * 4)
    ;
    return iVar1;
  }
  if (param_2 == &_Py_NoneStruct) {
    iVar1 = PyLong_FromSsize_t(0);
    iVar2 = iVar1;
    if (iVar1 != 0) {
      iVar2 = FUN_000303f8(param_1);
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
    }
    return iVar2;
  }
  iVar2 = FUN_000303f8(param_1,param_2);
  return iVar2;
}

