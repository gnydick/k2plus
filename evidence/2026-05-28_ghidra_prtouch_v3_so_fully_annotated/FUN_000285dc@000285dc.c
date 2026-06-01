/* FUN_000285dc @ 000285dc */

int FUN_000285dc(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = PyTuple_New(1);
  iVar2 = iVar1;
  if (iVar1 != 0) {
    FUN_00027a8c/*=Py_INCREF*/(param_2);
    *(undefined4 *)(iVar1 + 0xc) = param_2;
    iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(param_1,iVar1,0);
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
  }
  return iVar2;
}

