/* FUN_0002d000 @ 0002d000 */

undefined4
FUN_0002d000(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 0x28);
  if (*(char *)(param_1 + 0x40) != '\0') {
    FUN_00029e8c();
    return 0;
  }
  if (iVar4 == 0) {
LAB_0002d180:
    FUN_0002cd94(param_2,param_3,param_4);
  }
  else {
    FUN_00027a8c/*=Py_INCREF*/(iVar4);
    iVar1 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(param_2,PyExc_GeneratorExit);
    if (iVar1 == 0) {
      *(undefined1 *)(param_1 + 0x40) = 1;
      if (*(int *)(iVar4 + 4) == DAT_0015dac4) {
        iVar2 = FUN_0002d000(iVar4,param_2,param_3,param_4,param_5);
      }
      else {
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015dc64/*=throw*/);
        if (iVar1 == 0) {
          FUN_00026bb0/*=Py_DECREF*/(iVar4);
          iVar4 = PyErr_ExceptionMatches(PyExc_AttributeError);
          if (iVar4 == 0) {
            *(undefined1 *)(param_1 + 0x40) = 0;
            return 0;
          }
          PyErr_Clear();
          if (*(int *)(param_1 + 0x28) != 0) {
            *(undefined4 *)(param_1 + 0x28) = 0;
            FUN_00026bb0/*=Py_DECREF*/();
          }
          *(undefined1 *)(param_1 + 0x40) = 0;
          goto LAB_0002d180;
        }
        if (param_5 == 0) {
          iVar2 = PyObject_CallFunctionObjArgs(iVar1,param_2,param_3,param_4,0);
        }
        else {
          iVar2 = PyObject_CallObject(iVar1,param_5);
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
      }
      *(undefined1 *)(param_1 + 0x40) = 0;
      FUN_00026bb0/*=Py_DECREF*/(iVar4);
      if (iVar2 == 0) {
        iVar2 = FUN_0002a5e4(param_1);
      }
      goto LAB_0002d114;
    }
    iVar1 = FUN_0002a918(param_1 + 0x40,iVar4);
    FUN_00026bb0/*=Py_DECREF*/(iVar4);
    if (*(int *)(param_1 + 0x28) != 0) {
      *(undefined4 *)(param_1 + 0x28) = 0;
      FUN_00026bb0/*=Py_DECREF*/();
    }
    if (-1 < iVar1) goto LAB_0002d180;
  }
  iVar2 = FUN_0002a4f4(param_1,0);
LAB_0002d114:
  uVar3 = FUN_0002a724(iVar2);
  return uVar3;
}

