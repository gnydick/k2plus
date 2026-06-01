/* FUN_000304e0 @ 000304e0 */

int FUN_000304e0(int param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_1 + 4),&PyList_Type,0x2fc,&PyList_Type,param_1,
                       &PyList_Type);
  if (iVar1 == 0) {
    iVar1 = FUN_0003038c(param_1,DAT_0015dc9c/*=append*/,param_2);
    if (iVar1 == 0) {
      iVar1 = -1;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/();
      iVar1 = 0;
    }
  }
  else {
    iVar1 = FUN_00027ea4(param_1,param_2);
    iVar1 = iVar1 >> 0x1f;
  }
  return iVar1;
}

