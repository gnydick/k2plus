/* FUN_0002d7f8 @ 0002d7f8 */

int FUN_0002d7f8(int param_1,uint param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = param_2;
  if ((param_3 & param_2 >> 0x1f) != 0) {
    uVar3 = param_2 + *(int *)(param_1 + 8);
  }
  iVar1 = FUN_00025e98(uVar3);
  if (iVar1 == 0) {
    iVar2 = PyLong_FromSsize_t(param_2);
    iVar1 = iVar2;
    if (iVar2 != 0) {
      iVar1 = PyObject_GetItem(param_1);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
    }
    return iVar1;
  }
  iVar1 = FUN_00027a8c/*=Py_INCREF*/(*(undefined4 *)(*(int *)(param_1 + 0xc) + uVar3 * 4));
  return iVar1;
}

