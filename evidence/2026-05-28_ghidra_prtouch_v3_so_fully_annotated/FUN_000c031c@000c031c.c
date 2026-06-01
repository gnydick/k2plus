/* FUN_000c031c @ 000c031c */

undefined4 FUN_000c031c(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  code *UNRECOVERED_JUMPTABLE;
  
  iVar2 = *(int *)(*(int *)(param_1 + 4) + 0x34);
  if ((iVar2 != 0) &&
     (UNRECOVERED_JUMPTABLE = *(code **)(iVar2 + 0x14), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x000c034c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*UNRECOVERED_JUMPTABLE)(param_1,0);
    return uVar1;
  }
  iVar2 = PyLong_FromSsize_t(0);
  if (iVar2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = PyObject_DelItem(param_1);
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
  }
  return uVar1;
}

