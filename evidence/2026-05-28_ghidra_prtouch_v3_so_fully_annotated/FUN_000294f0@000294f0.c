/* FUN_000294f0 @ 000294f0 */

undefined4 FUN_000294f0(int param_1,undefined *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == &_Py_NoneStruct || param_2 == (undefined *)0x0) {
    param_2 = (undefined *)0x0;
  }
  else {
    iVar1 = FUN_00029378(*(undefined4 *)(*(int *)(param_2 + 4) + 0x54),0x20000000);
    if (iVar1 == 0) {
      PyErr_SetString(PyExc_TypeError,"__annotations__ must be set to a dict object");
      return 0xffffffff;
    }
  }
  FUN_00027a9c(param_2);
  uVar2 = *(undefined4 *)(param_1 + 0x58);
  *(undefined **)(param_1 + 0x58) = param_2;
  FUN_00027104/*=Py_XDECREF*/(uVar2);
  return 0;
}

