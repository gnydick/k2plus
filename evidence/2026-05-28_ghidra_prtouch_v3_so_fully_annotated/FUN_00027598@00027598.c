/* FUN_00027598 @ 00027598 */

undefined4 FUN_00027598(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = PyUnicode_FromString(param_4);
  if (iVar1 != 0) {
    if (param_2 == 0) {
      iVar2 = PyUnicode_FromString(param_1);
    }
    else {
      iVar2 = PyUnicode_FromFormat
                        ("%s (%s:%d)",param_1,"klippy/extras/prtouch_v3_wrapper.c",param_2);
    }
    if (iVar2 != 0) {
      uVar3 = PyCode_New(0,0,0,0,0,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,DAT_0015d10c,DAT_0015d10c,
                         DAT_0015d10c,iVar1,iVar2,param_3,DAT_0015d108);
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      return uVar3;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(0);
  return 0;
}

