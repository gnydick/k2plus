/* FUN_00028c2c @ 00028c2c */

int FUN_00028c2c(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  FUN_00027104/*=Py_XDECREF*/(0);
  iVar1 = PyTuple_New(1);
  if (iVar1 == 0) {
    uVar3 = 0xbb22;
  }
  else {
    FUN_00027a8c/*=Py_INCREF*/(**(undefined4 **)(param_1 + 0x3c));
    *(undefined4 *)(iVar1 + 0xc) = **(undefined4 **)(param_1 + 0x3c);
    iVar2 = PyTuple_New(2);
    if (iVar2 != 0) {
      *(int *)(iVar2 + 0xc) = iVar1;
      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
      *(undefined **)(iVar2 + 0x10) = &_Py_NoneStruct;
      return iVar2;
    }
    uVar3 = 0xbb27;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00028ae4("extras.prtouch_v3_wrapper.__defaults__",uVar3,0x4ed,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}

