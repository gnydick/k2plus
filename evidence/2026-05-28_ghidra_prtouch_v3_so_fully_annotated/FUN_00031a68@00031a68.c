/* FUN_00031a68 @ 00031a68 */

undefined *
FUN_00031a68(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/,param_3,param_4,param_1,param_2);
  if (iVar1 == 0) {
    uVar7 = 0xda4a;
    iVar2 = 0;
LAB_00031ca4:
    iVar3 = 0;
    uVar8 = 0x5d2;
    iVar5 = iVar3;
  }
  else {
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e030/*=run_script*/);
    if (iVar2 == 0) {
      uVar7 = 0xda4c;
      goto LAB_00031ca4;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
    puVar4 = &PyMethod_Type;
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
    if ((iVar1 == 0) || (iVar1 = *(int *)(iVar2 + 0xc), iVar1 == 0)) {
      iVar1 = 0;
      iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,DAT_0015e034/*=PRTOUCH_PLATFORM_DET*/);
    }
    else {
      iVar5 = *(int *)(iVar2 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar1);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar5,iVar1,DAT_0015e034/*=PRTOUCH_PLATFORM_DET*/);
      iVar2 = iVar5;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar1);
    if (iVar3 == 0) {
      uVar7 = 0xda5b;
      iVar1 = 0;
      goto LAB_00031ca4;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
    iVar5 = PyDict_New();
    if (iVar5 == 0) {
      uVar7 = 0xda67;
      iVar2 = iVar5;
LAB_00031d18:
      uVar8 = 0x5d3;
      iVar3 = iVar2;
      iVar1 = iVar2;
    }
    else {
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e038/*=platform_det_status*/);
      if (iVar2 == 0) {
        uVar7 = 0xda69;
        goto LAB_00031d18;
      }
      iVar1 = PyDict_SetItem(iVar5,DAT_0015e038/*=platform_det_status*/,iVar2);
      if (iVar1 < 0) {
        uVar7 = 0xda6b;
LAB_00031d34:
        uVar8 = 0x5d3;
        iVar3 = 0;
        iVar1 = 0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e03c/*=platform_board_status*/);
        if (iVar2 == 0) {
          uVar7 = 0xda6d;
          goto LAB_00031d18;
        }
        iVar1 = PyDict_SetItem(iVar5,DAT_0015e03c/*=platform_board_status*/,iVar2);
        if (iVar1 < 0) {
          uVar7 = 0xda6f;
          goto LAB_00031d34;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e014/*=send*/);
        iVar3 = iVar5;
        if (iVar2 == 0) {
          uVar7 = 0xda7b;
        }
        else {
          iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),puVar4);
          if ((iVar1 == 0) || (iVar1 = *(int *)(iVar2 + 0xc), iVar1 == 0)) {
            iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,iVar5);
            iVar1 = 0;
          }
          else {
            iVar6 = *(int *)(iVar2 + 8);
            FUN_00027a8c/*=Py_INCREF*/(iVar1);
            FUN_00027a8c/*=Py_INCREF*/(iVar6);
            FUN_00026bb0/*=Py_DECREF*/(iVar2);
            iVar5 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar6,iVar1,iVar5);
            iVar2 = iVar6;
          }
          FUN_00027104/*=Py_XDECREF*/(iVar1);
          if (iVar5 != 0) {
            FUN_00026bb0/*=Py_DECREF*/(iVar2);
            FUN_00026bb0/*=Py_DECREF*/(iVar5);
            puVar4 = &_Py_NoneStruct;
            FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
            goto LAB_00031c40;
          }
          uVar7 = 0xda89;
        }
        uVar8 = 0x5d4;
        iVar1 = 0;
        iVar5 = 0;
      }
    }
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  puVar4 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.platform_board_state_get",uVar7,
               uVar8,"klippy/extras/prtouch_v3_wrapper.py");
LAB_00031c40:
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  return puVar4;
}

