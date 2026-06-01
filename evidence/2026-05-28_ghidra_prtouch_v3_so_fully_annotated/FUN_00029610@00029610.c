/* FUN_00029610 @ 00029610 */

undefined4 FUN_00029610(int param_1,undefined *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  
  puVar3 = &_Py_NoneStruct;
  if ((param_2 != (undefined *)0x0 && param_2 != &_Py_NoneStruct) &&
     (iVar1 = FUN_00029378(*(undefined4 *)(*(int *)(param_2 + 4) + 0x54),0x4000000),
     puVar3 = param_2, iVar1 == 0)) {
    PyErr_SetString(PyExc_TypeError,"__defaults__ must be set to a tuple object");
    return 0xffffffff;
  }
  FUN_00027a8c/*=Py_INCREF*/(puVar3);
  uVar2 = *(undefined4 *)(param_1 + 0x4c);
  *(undefined **)(param_1 + 0x4c) = puVar3;
  FUN_00027104/*=Py_XDECREF*/(uVar2);
  return 0;
}

