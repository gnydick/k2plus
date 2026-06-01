/* FUN_0002a724 @ 0002a724 */

int FUN_0002a724(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if ((param_1 == 0) &&
     (iVar2 = _PyThreadState_UncheckedGet(), uVar1 = PyExc_StopIteration,
     *(int *)(iVar2 + 0x34) == 0)) {
    FUN_00027a8c/*=Py_INCREF*/(PyExc_StopIteration);
    FUN_00027110(iVar2,uVar1,0,0);
  }
  return param_1;
}

