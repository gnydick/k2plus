/* FUN_00036838 @ 00036838 */

int FUN_00036838(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  uVar5 = param_1;
  FUN_00027104/*=Py_XDECREF*/(0);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e0ac && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e0a8
     ) {
    if (DAT_0015e0b0 == 0) {
      iVar2 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcf4/*=copy*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar2 = DAT_0015e0b0;
    }
  }
  else {
    iVar2 = FUN_000283f4(DAT_0015dcf4/*=copy*/,&DAT_0015e0a8,&DAT_0015e0b0,DAT_0015da8c,uVar5,param_2,param_3
                        );
  }
  if (iVar2 == 0) {
    uVar5 = 0xb2f1;
    iVar1 = 0;
  }
  else {
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e0b4/*=deepcopy*/);
    if (iVar1 == 0) {
      uVar5 = 0xb2f3;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dae0/*=prtouch_state*/);
      if (iVar2 == 0) {
        uVar5 = 0xb2f6;
        iVar2 = 0;
      }
      else {
        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
        if ((iVar3 == 0) || (iVar3 = *(int *)(iVar1 + 0xc), iVar3 == 0)) {
          iVar3 = 0;
          iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,iVar2);
        }
        else {
          iVar6 = *(int *)(iVar1 + 8);
          FUN_00027a8c/*=Py_INCREF*/(iVar3);
          FUN_00027a8c/*=Py_INCREF*/(iVar6);
          FUN_00026bb0/*=Py_DECREF*/(iVar1);
          iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar6,iVar3,iVar2);
          iVar1 = iVar6;
        }
        FUN_00027104/*=Py_XDECREF*/(iVar3);
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        if (iVar4 != 0) {
          FUN_00026bb0/*=Py_DECREF*/(iVar1);
          return iVar4;
        }
        uVar5 = 0xb305;
        iVar2 = 0;
      }
    }
  }
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.get_status",uVar5,0x4b4,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}

