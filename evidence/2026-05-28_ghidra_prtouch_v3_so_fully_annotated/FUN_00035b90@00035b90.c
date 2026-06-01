/* FUN_00035b90 @ 00035b90 */

undefined *
FUN_00035b90(undefined4 param_1,undefined4 param_2,int param_3,undefined *param_4,undefined4 param_5
            )

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int local_34 [2];
  undefined *local_2c;
  
  iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(param_2);
  if (iVar1 < 0) {
    uVar7 = 0xbbc4;
    uVar8 = 0x4ee;
LAB_00035f4c:
    iVar1 = 0;
LAB_00035f5c:
    iVar4 = 0;
    iVar2 = iVar4;
    iVar3 = 0;
    iVar5 = 0;
  }
  else {
    if (iVar1 == 0) {
      FUN_00027104/*=Py_XDECREF*/();
      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
      return &_Py_NoneStruct;
    }
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d618/*=disturb_ctl*/);
    if (iVar1 == 0) {
      uVar7 = 0xbbe3;
    }
    else {
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
      if ((iVar2 == 0) || (iVar2 = *(int *)(iVar1 + 0xc), iVar2 == 0)) {
        iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,&_Py_FalseStruct);
        iVar2 = 0;
      }
      else {
        iVar5 = *(int *)(iVar1 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar2);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar5,iVar2,&_Py_FalseStruct);
        iVar1 = iVar5;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar2);
      if (iVar3 != 0) {
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        FUN_00026bb0/*=Py_DECREF*/(iVar3);
        if (param_4 == &_Py_NoneStruct) {
          uVar8 = 0x4f2;
          uVar7 = 0xbbff;
          PyErr_SetString(PyExc_TypeError,"\'NoneType\' object is not subscriptable");
LAB_00035cb4:
          iVar1 = 0;
          iVar4 = 0;
          iVar2 = 0;
          iVar3 = 0;
          iVar5 = 0;
          goto LAB_00036094;
        }
        iVar4 = FUN_00029448(param_4,DAT_0015d69c/*=msg*/);
        if (iVar4 == 0) {
          uVar7 = 0xbc01;
          iVar1 = 0;
        }
        else {
          iVar1 = PyNumber_Add(DAT_0015e094/*=Shutdown due to */,iVar4);
          if (iVar1 != 0) {
            FUN_00026bb0/*=Py_DECREF*/(iVar4);
            iVar2 = PyDict_SetItem(param_4,DAT_0015d69c/*=msg*/,iVar1);
            if (-1 < iVar2) {
              FUN_00026bb0/*=Py_DECREF*/(iVar1);
              iVar1 = PyDict_SetItem(param_4,DAT_0015dd20/*=values*/,param_5);
              if (iVar1 < 0) {
                uVar7 = 0xbc18;
                uVar8 = 0x4f3;
                goto LAB_00035cb4;
              }
              iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
              if (iVar4 == 0) {
                uVar7 = 0xbc21;
                iVar2 = 0;
                iVar3 = 0;
                iVar5 = 0;
              }
              else {
                iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,param_4);
                if (iVar5 == 0) {
                  uVar7 = 0xbc23;
                  iVar2 = 0;
                  iVar3 = 0;
                }
                else {
                  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar4 + 4),&PyMethod_Type);
                  iVar1 = iVar4;
                  if (iVar2 == 0) {
                    iVar6 = 0;
                    iVar3 = 0;
                  }
                  else {
                    iVar3 = *(int *)(iVar4 + 0xc);
                    if (iVar3 == 0) {
                      iVar6 = 0;
                    }
                    else {
                      iVar1 = *(int *)(iVar4 + 8);
                      iVar6 = 1;
                      FUN_00027a8c/*=Py_INCREF*/(iVar3);
                      FUN_00027a8c/*=Py_INCREF*/(iVar1);
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                    }
                  }
                  uVar7 = *(undefined4 *)(iVar1 + 4);
                  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar7,&PyFunction_Type);
                  iVar4 = iVar1;
                  if (iVar2 == 0) {
                    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar7,&PyCFunction_Type);
                    if (((iVar2 == 0) &&
                        (iVar2 = PyType_IsSubtype(uVar7,&PyCFunction_Type), iVar2 == 0)) ||
                       ((*(uint *)(*(int *)(iVar1 + 8) + 8) & 0xffffff8d) != 0x80)) {
                      iVar2 = PyTuple_New(iVar6 + 3);
                      if (iVar2 == 0) {
                        uVar7 = 0xbc44;
                      }
                      else {
                        if (iVar3 != 0) {
                          *(int *)(iVar2 + 0xc) = iVar3;
                        }
                        iVar3 = iVar2 + iVar6 * 4;
                        FUN_00027a8c/*=Py_INCREF*/(param_3);
                        *(int *)(iVar3 + 0xc) = param_3;
                        *(int *)(iVar3 + 0x10) = iVar5;
                        FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
                        *(undefined **)(iVar3 + 0x14) = &_Py_TrueStruct;
                        iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,iVar2,0);
                        if (iVar6 != 0) goto LAB_00035e5c;
                        uVar7 = 0xbc52;
                        iVar3 = 0;
                        iVar5 = 0;
                      }
                    }
                    else {
                      local_2c = &_Py_TrueStruct;
                      local_34[0] = param_3;
                      local_34[1] = iVar5;
                      iVar6 = FUN_000260b8(iVar1,local_34 + -iVar6,iVar6 + 3);
                      if (iVar6 != 0) goto LAB_00035e50;
                      uVar7 = 0xbc3d;
                      iVar2 = 0;
                    }
                  }
                  else {
                    local_2c = &_Py_TrueStruct;
                    local_34[0] = param_3;
                    local_34[1] = iVar5;
                    iVar6 = FUN_0002e684(iVar1,local_34 + -iVar6,iVar6 + 3);
                    if (iVar6 != 0) {
LAB_00035e50:
                      FUN_00027104/*=Py_XDECREF*/(iVar3);
                      iVar2 = iVar5;
LAB_00035e5c:
                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      FUN_00026bb0/*=Py_DECREF*/(iVar1);
                      FUN_00026bb0/*=Py_DECREF*/(iVar6);
                      iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e098/*=printer*/);
                      if (iVar4 == 0) {
                        uVar7 = 0xbc60;
                        iVar2 = 0;
                      }
                      else {
                        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015e09c/*=command_error*/);
                        if (iVar2 == 0) {
                          uVar7 = 0xbc62;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
                          iVar1 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,param_4);
                          if (iVar1 == 0) {
                            uVar7 = 0xbc65;
                            iVar4 = 0;
                          }
                          else {
                            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
                            if ((iVar3 == 0) || (iVar3 = *(int *)(iVar2 + 0xc), iVar3 == 0)) {
                              iVar3 = 0;
                              iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,iVar1);
                            }
                            else {
                              iVar4 = *(int *)(iVar2 + 8);
                              FUN_00027a8c/*=Py_INCREF*/(iVar3);
                              FUN_00027a8c/*=Py_INCREF*/(iVar4);
                              FUN_00026bb0/*=Py_DECREF*/(iVar2);
                              iVar5 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar4,iVar3,iVar1);
                              iVar2 = iVar4;
                            }
                            FUN_00027104/*=Py_XDECREF*/(iVar3);
                            FUN_00026bb0/*=Py_DECREF*/(iVar1);
                            if (iVar5 != 0) {
                              uVar7 = 0xbc79;
                              uVar8 = 0x4f5;
                              FUN_00026bb0/*=Py_DECREF*/(iVar2);
                              FUN_0002cd94(iVar5,0);
                              FUN_00026bb0/*=Py_DECREF*/(iVar5);
                              goto LAB_00035f4c;
                            }
                            uVar7 = 0xbc74;
                            iVar4 = 0;
                          }
                        }
                      }
                      iVar1 = 0;
                      uVar8 = 0x4f5;
                      iVar3 = iVar1;
                      iVar5 = iVar1;
                      goto LAB_00036094;
                    }
                    uVar7 = 0xbc34;
                    iVar2 = 0;
                  }
                }
              }
              iVar1 = 0;
              uVar8 = 0x4f4;
              goto LAB_00036094;
            }
            uVar7 = 0xbc0a;
            uVar8 = 0x4f2;
            goto LAB_00035f5c;
          }
          uVar7 = 0xbc03;
        }
        uVar8 = 0x4f2;
        iVar2 = iVar1;
        iVar3 = iVar1;
        iVar5 = iVar1;
        goto LAB_00036094;
      }
      uVar7 = 0xbbf1;
    }
    iVar4 = 0;
    uVar8 = 0x4f1;
    iVar2 = iVar4;
    iVar3 = iVar4;
    iVar5 = iVar4;
  }
LAB_00036094:
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.check_reise",uVar7,uVar8,
               "klippy/extras/prtouch_v3_wrapper.py");
  return (undefined *)0x0;
}

