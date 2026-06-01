/* FUN_000393ac @ 000393ac */

undefined *
FUN_000393ac(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/,param_3,param_4,param_1,param_2,param_3);
  if (iVar1 == 0) {
    uVar5 = 0x8e7e;
  }
  else {
    iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,DAT_0015d0d0,0);
    if (iVar2 != 0) {
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0ec/*=g28_stat*/);
      if (iVar2 == 0) {
        uVar5 = 0x8e8c;
      }
      else {
        iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
        if (iVar1 < 0) {
          uVar5 = 0x8e8e;
          uVar6 = 0x3ce;
          iVar1 = 0;
          goto LAB_00039540;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        if (iVar1 != 0) goto LAB_000394fc;
        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0f0/*=g29_stat*/);
        if (iVar2 == 0) {
          uVar5 = 0x8e96;
        }
        else {
          iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
          if (-1 < iVar1) {
            FUN_00026bb0/*=Py_DECREF*/(iVar2);
            if (iVar1 != 0) {
LAB_000394fc:
              puVar4 = &_Py_NoneStruct;
              FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
              return puVar4;
            }
            iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d618/*=disturb_ctl*/);
            if (iVar1 == 0) {
              uVar5 = 0x8ea6;
            }
            else {
              iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
              if ((iVar2 == 0) || (iVar2 = *(int *)(iVar1 + 0xc), iVar2 == 0)) {
                iVar2 = 0;
                iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,&_Py_TrueStruct);
              }
              else {
                iVar7 = *(int *)(iVar1 + 8);
                FUN_00027a8c/*=Py_INCREF*/(iVar2);
                FUN_00027a8c/*=Py_INCREF*/(iVar7);
                FUN_00026bb0/*=Py_DECREF*/(iVar1);
                iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar7,iVar2,&_Py_TrueStruct);
                iVar1 = iVar7;
              }
              FUN_00027104/*=Py_XDECREF*/(iVar2);
              if (iVar3 != 0) {
                FUN_00026bb0/*=Py_DECREF*/(iVar1);
                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                goto LAB_000394fc;
              }
              uVar5 = 0x8eb4;
            }
            iVar2 = 0;
            uVar6 = 0x3cf;
            goto LAB_00039540;
          }
          uVar5 = 0x8e98;
        }
      }
      iVar1 = 0;
      uVar6 = 0x3ce;
      goto LAB_00039540;
    }
    uVar5 = 0x8e80;
  }
  iVar2 = 0;
  uVar6 = 0x3cd;
LAB_00039540:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.multi_probe_begin",uVar5,uVar6,
               "klippy/extras/prtouch_v3_wrapper.py");
  return (undefined *)0x0;
}

