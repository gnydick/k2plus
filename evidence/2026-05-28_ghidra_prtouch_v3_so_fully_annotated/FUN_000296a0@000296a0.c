/* FUN_000296a0 @ 000296a0 */

undefined4 FUN_000296a0(int param_1,int param_2)

{
  int iVar1;
  char *pcVar2;
  undefined4 uVar3;
  
  if (param_2 == 0) {
    pcVar2 = "function\'s dictionary may not be deleted";
  }
  else {
    iVar1 = FUN_00029378(*(undefined4 *)(*(int *)(param_2 + 4) + 0x54),0x20000000);
    if (iVar1 != 0) {
      uVar3 = *(undefined4 *)(param_1 + 0x1c);
      FUN_00027a8c/*=Py_INCREF*/(param_2);
      *(int *)(param_1 + 0x1c) = param_2;
      FUN_00027104/*=Py_XDECREF*/(uVar3);
      return 0;
    }
    pcVar2 = "setting function\'s dictionary to a non-dict";
  }
  PyErr_SetString(PyExc_TypeError,pcVar2);
  return 0xffffffff;
}

