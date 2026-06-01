/* FUN_00036228 @ 00036228 */

undefined * FUN_00036228(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 local_30 [3];
  
  iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(param_3);
  if (iVar1 < 0) {
    iVar3 = 0;
    uVar8 = 0xb74d;
    uVar7 = 0x4d3;
    iVar1 = 0;
    iVar2 = 0;
    goto LAB_00036548;
  }
  if (iVar1 == 0) {
LAB_00036348:
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
    if (iVar2 == 0) {
      uVar8 = 47000;
      iVar3 = 0;
    }
    else {
      iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015d688/*=run_script_from_command*/);
      if (iVar3 == 0) {
        uVar8 = 0xb79a;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type);
        if ((iVar1 == 0) || (iVar1 = *(int *)(iVar3 + 0xc), iVar1 == 0)) {
          iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar3,param_2);
          iVar1 = 0;
        }
        else {
          iVar4 = *(int *)(iVar3 + 8);
          FUN_00027a8c/*=Py_INCREF*/(iVar1);
          FUN_00027a8c/*=Py_INCREF*/(iVar4);
          FUN_00026bb0/*=Py_DECREF*/(iVar3);
          iVar2 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar4,iVar1,param_2);
          iVar3 = iVar4;
        }
        FUN_00027104/*=Py_XDECREF*/(iVar1);
        if (iVar2 != 0) {
          FUN_00026bb0/*=Py_DECREF*/(iVar3);
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
          return &_Py_NoneStruct;
        }
        uVar8 = 0xb7a9;
        iVar2 = 0;
      }
    }
    iVar1 = 0;
    uVar7 = 0x4d5;
  }
  else {
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
    if (iVar2 == 0) {
      uVar8 = 0xb757;
      iVar1 = 0;
      iVar3 = 0;
    }
    else {
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
      iVar4 = iVar2;
      if (iVar1 == 0) {
        iVar1 = 0;
        iVar6 = 0;
      }
      else {
        iVar1 = *(int *)(iVar2 + 0xc);
        if (iVar1 == 0) {
          iVar6 = 0;
        }
        else {
          iVar4 = *(int *)(iVar2 + 8);
          iVar6 = 1;
          FUN_00027a8c/*=Py_INCREF*/(iVar1);
          FUN_00027a8c/*=Py_INCREF*/(iVar4);
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
        }
      }
      iVar5 = iVar6 + 2;
      uVar8 = *(undefined4 *)(iVar4 + 4);
      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyFunction_Type);
      iVar2 = iVar4;
      if (iVar3 == 0) {
        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyCFunction_Type);
        if (((iVar3 == 0) && (iVar3 = PyType_IsSubtype(uVar8,&PyCFunction_Type), iVar3 == 0)) ||
           ((*(uint *)(*(int *)(iVar4 + 8) + 8) & 0xffffff8d) != 0x80)) {
          iVar3 = PyTuple_New(iVar5);
          if (iVar3 == 0) {
            uVar8 = 0xb776;
          }
          else {
            iVar6 = iVar3 + iVar6 * 4;
            if (iVar1 != 0) {
              *(int *)(iVar3 + 0xc) = iVar1;
            }
            FUN_00027a8c/*=Py_INCREF*/(DAT_0015e0a0/*=GCODE*/);
            *(undefined4 *)(iVar6 + 0xc) = DAT_0015e0a0/*=GCODE*/;
            FUN_00027a8c/*=Py_INCREF*/(param_2);
            *(undefined4 *)(iVar6 + 0x10) = param_2;
            iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar4,iVar3,0);
            if (iVar6 != 0) {
              FUN_00026bb0/*=Py_DECREF*/(iVar3);
              goto LAB_00036338;
            }
            uVar8 = 0xb781;
            iVar1 = 0;
          }
        }
        else {
          local_30[0] = DAT_0015e0a0/*=GCODE*/;
          local_30[1] = param_2;
          iVar6 = FUN_000260b8(iVar4,local_30 + -iVar6,iVar5);
          if (iVar6 != 0) goto LAB_00036330;
          uVar8 = 0xb770;
          iVar3 = 0;
        }
      }
      else {
        local_30[0] = DAT_0015e0a0/*=GCODE*/;
        local_30[1] = param_2;
        iVar6 = FUN_0002e684(iVar4,local_30 + -iVar6,iVar5);
        if (iVar6 != 0) {
LAB_00036330:
          FUN_00027104/*=Py_XDECREF*/(iVar1);
LAB_00036338:
          FUN_00026bb0/*=Py_DECREF*/(iVar4);
          FUN_00026bb0/*=Py_DECREF*/(iVar6);
          goto LAB_00036348;
        }
        uVar8 = 0xb768;
        iVar3 = 0;
      }
    }
    uVar7 = 0x4d4;
  }
LAB_00036548:
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.run_script_from_command",uVar8,uVar7
               ,"klippy/extras/prtouch_v3_wrapper.py");
  return (undefined *)0x0;
}

