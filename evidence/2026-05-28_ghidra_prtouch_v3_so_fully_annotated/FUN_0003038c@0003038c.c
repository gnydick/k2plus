/* FUN_0003038c @ 0003038c */

int FUN_0003038c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int local_14;
  undefined4 uStack_10;
  
  local_14 = 0;
  uStack_10 = param_3;
  iVar1 = FUN_0002cb54(param_1,param_2,&local_14,0,param_1);
  if (iVar1 == 0) {
    if (local_14 != 0) {
      local_14 = FUN_0003036c(local_14,param_3);
    }
  }
  else {
    iVar1 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_14,param_1,param_3);
    FUN_00026bb0/*=Py_DECREF*/(local_14);
    local_14 = iVar1;
  }
  return local_14;
}

