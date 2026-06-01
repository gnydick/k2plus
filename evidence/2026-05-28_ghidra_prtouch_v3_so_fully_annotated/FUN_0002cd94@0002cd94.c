/* FUN_0002cd94 @ 0002cd94 */

void FUN_0002cd94(undefined *param_1,undefined *param_2,int param_3)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  undefined *puVar5;
  
  iVar2 = param_3 + -0x15f1cc;
  if (iVar2 != 0) {
    iVar2 = 1;
  }
  if (param_3 == 0) {
    iVar2 = 0;
  }
  if (iVar2 == 0) {
    param_3 = 0;
  }
  else {
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_3 + 4),&PyTraceBack_Type,param_3,&PyTraceBack_Type,
                         param_1,&PyTraceBack_Type,param_3);
    if (iVar2 == 0) {
      PyErr_SetString(PyExc_TypeError,"raise: arg 3 must be a traceback or None");
      param_2 = (undefined *)0x0;
      goto LAB_0002ce08;
    }
  }
  puVar5 = *(undefined **)(param_1 + 4);
  if (param_2 == &_Py_NoneStruct) {
    param_2 = (undefined *)0x0;
  }
  iVar2 = FUN_00029378(*(undefined4 *)(puVar5 + 0x54),0x40000000);
  if (iVar2 == 0) {
    iVar2 = FUN_00029924(puVar5);
    if ((iVar2 == 0) ||
       (iVar2 = FUN_00029378(*(undefined4 *)(param_1 + 0x54),0x40000000), iVar2 == 0)) {
      pcVar1 = "raise: exception class must be a subclass of BaseException";
      goto LAB_0002ce58;
    }
    if (param_2 != (undefined *)0x0) {
      puVar5 = *(undefined **)(param_2 + 4);
      iVar2 = FUN_00029378(*(undefined4 *)(puVar5 + 0x54),0x40000000);
      if (iVar2 == 0) {
LAB_0002cfac:
        iVar2 = FUN_00029378(*(undefined4 *)(*(int *)(param_2 + 4) + 0x54),0x4000000);
        if (iVar2 == 0) {
          puVar5 = (undefined *)PyTuple_Pack(1,param_2);
          goto LAB_0002cfd0;
        }
        FUN_00027a8c/*=Py_INCREF*/(param_2);
        puVar5 = param_2;
        goto LAB_0002cee0;
      }
      puVar4 = (undefined *)0x0;
      if (param_1 != puVar5) {
        iVar2 = PyObject_IsSubclass(puVar5,param_1);
        if (iVar2 == 0) goto LAB_0002cfac;
        if (iVar2 != -1) goto LAB_0002cf60;
        goto LAB_0002cecc;
      }
LAB_0002cf60:
      PyErr_SetObject(puVar5,param_2);
      param_2 = puVar4;
      if (param_3 != 0) {
        iVar2 = _PyThreadState_UncheckedGet();
        iVar3 = *(int *)(iVar2 + 0x3c);
        if (param_3 != iVar3) {
          FUN_00027a8c/*=Py_INCREF*/(param_3);
          *(int *)(iVar2 + 0x3c) = param_3;
          FUN_00027104/*=Py_XDECREF*/(iVar3);
        }
      }
      goto LAB_0002ce08;
    }
    puVar5 = (undefined *)PyTuple_New(0);
LAB_0002cfd0:
    if (puVar5 != (undefined *)0x0) {
LAB_0002cee0:
      param_2 = (undefined *)PyObject_Call(param_1,puVar5,0);
      FUN_00026bb0/*=Py_DECREF*/(puVar5);
      if (param_2 != (undefined *)0x0) {
        iVar3 = *(int *)(param_2 + 4);
        iVar2 = FUN_00029378(*(undefined4 *)(iVar3 + 0x54),0x40000000);
        puVar4 = param_2;
        puVar5 = param_1;
        if (iVar2 == 0) {
          PyErr_Format(PyExc_TypeError,
                       "calling %R should have returned an instance of BaseException, not %R",
                       param_1,iVar3);
          goto LAB_0002ce08;
        }
        goto LAB_0002cf60;
      }
    }
  }
  else {
    if (param_2 == (undefined *)0x0) {
      param_2 = param_1;
      puVar4 = (undefined *)0x0;
      goto LAB_0002cf60;
    }
    pcVar1 = "instance exception may not have a separate value";
LAB_0002ce58:
    PyErr_SetString(PyExc_TypeError,pcVar1);
  }
LAB_0002cecc:
  param_2 = (undefined *)0x0;
LAB_0002ce08:
  FUN_00027104/*=Py_XDECREF*/(param_2);
  return;
}

