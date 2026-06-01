/* FUN_000910f0 @ 000910f0 */

undefined * FUN_000910f0(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined *puVar9;
  int iVar10;
  undefined4 uVar11;
  code *local_40;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
  if (iVar1 == 0) {
    uVar5 = 0x8d1c;
  }
  else {
    iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,DAT_0015d0c8,0);
    if (iVar2 != 0) {
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = PyList_New(0);
      if (iVar2 != 0) {
        uVar5 = *(undefined4 *)(param_3 + 4);
        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar5,&PyList_Type);
        if ((iVar1 == 0) && (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar5,&PyTuple_Type), iVar1 == 0)) {
          iVar1 = PyObject_GetIter(param_3);
          if (iVar1 == 0) {
            uVar5 = 0x8d30;
            iVar3 = 0;
            iVar8 = 0;
            iVar7 = 0;
            goto LAB_00091614;
          }
          local_40 = *(code **)(*(int *)(iVar1 + 4) + 0x70);
          if (local_40 == (code *)0x0) {
            uVar5 = 0x8d32;
            uVar11 = 0x3c0;
            iVar3 = 0;
            iVar8 = 0;
            iVar7 = 0;
            goto LAB_000915a0;
          }
          iVar10 = -1;
        }
        else {
          FUN_00027a8c/*=Py_INCREF*/(param_3);
          local_40 = (code *)0x0;
          iVar10 = 0;
          iVar1 = param_3;
        }
        iVar7 = 0;
LAB_000911c4:
        if (local_40 == (code *)0x0) {
          iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyList_Type);
          if (iVar3 == 0) {
            if (*(int *)(iVar1 + 8) <= iVar10) goto LAB_00091334;
            iVar8 = *(int *)(iVar1 + iVar10 * 4 + 0xc);
          }
          else {
            if (*(int *)(iVar1 + 8) <= iVar10) goto LAB_00091334;
            iVar8 = *(int *)(*(int *)(iVar1 + 0xc) + iVar10 * 4);
          }
          iVar10 = iVar10 + 1;
          FUN_00027a8c/*=Py_INCREF*/(iVar8);
        }
        else {
          iVar8 = (*local_40)(iVar1);
          if (iVar8 == 0) {
            iVar3 = PyErr_Occurred();
            if (iVar3 == 0) goto LAB_00091334;
            iVar3 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar3,PyExc_StopIteration);
            if (iVar3 == 0) {
              uVar5 = 0x8d4d;
              iVar3 = 0;
              iVar8 = 0;
              goto LAB_00091614;
            }
            PyErr_Clear();
LAB_00091334:
            FUN_00026bb0/*=Py_DECREF*/(iVar1);
            iVar1 = FUN_00026b50(DAT_0015e500/*=stepper_z*/,iVar2,3);
            if (-1 < iVar1) {
              FUN_00026bb0/*=Py_DECREF*/(iVar2);
              puVar9 = &_Py_NoneStruct;
              if (iVar1 == 0) {
                iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e8b4/*=pro_pots*/,&_Py_NoneStruct);
                iVar3 = 0;
                iVar8 = iVar3;
                if (iVar1 < 0) {
                  uVar5 = 0x8d8a;
                  uVar11 = 0x3c2;
LAB_000916ac:
                  iVar3 = 0;
                  iVar2 = iVar3;
                  iVar1 = iVar3;
                  goto LAB_000915a0;
                }
                iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e8b0/*=g28_adjz*/);
                if (iVar2 == 0) {
                  uVar5 = 0x8d93;
                  iVar3 = 0;
                }
                else {
                  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e8b8/*=adjust_pos*/);
                  if (iVar1 != 0) {
                    iVar10 = PyObject_SetItem(iVar1,DAT_0015e500/*=stepper_z*/,iVar2);
                    if (iVar10 < 0) {
                      uVar5 = 0x8d97;
                      uVar11 = 0x3c3;
                      goto LAB_000915a0;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
                    if (iVar1 == 0) {
                      uVar5 = 0x8da2;
                      iVar8 = 0;
                      iVar2 = 0;
                    }
                    else {
                      iVar8 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e3ec/*=get_position*/);
                      if (iVar8 == 0) {
                        uVar5 = 0x8da4;
                        iVar2 = 0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(iVar1);
                        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar8 + 4),&PyMethod_Type);
                        if ((iVar1 == 0) || (iVar1 = *(int *)(iVar8 + 0xc), iVar1 == 0)) {
                          iVar1 = 0;
                          iVar2 = FUN_0004adcc(iVar8);
                        }
                        else {
                          iVar3 = *(int *)(iVar8 + 8);
                          FUN_00027a8c/*=Py_INCREF*/(iVar1);
                          FUN_00027a8c/*=Py_INCREF*/(iVar3);
                          FUN_00026bb0/*=Py_DECREF*/(iVar8);
                          iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar3,iVar1);
                          iVar8 = iVar3;
                        }
                        FUN_00027104/*=Py_XDECREF*/(iVar1);
                        if (iVar2 == 0) {
                          uVar5 = 0x8db3;
                          iVar1 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(iVar8);
                          iVar8 = FUN_0002a7b4(iVar2,0,2,0,0,&DAT_0015d0b8,0,1);
                          if (iVar8 != 0) {
                            FUN_00026bb0/*=Py_DECREF*/(iVar2);
                            iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e798/*=pos_home*/,iVar8);
                            if (iVar1 < 0) {
                              uVar5 = 0x8db9;
                              uVar11 = 0x3c4;
                              goto LAB_000916ac;
                            }
                            FUN_00026bb0/*=Py_DECREF*/(iVar8);
                            iVar8 = PyDict_New();
                            if (iVar8 == 0) {
                              uVar5 = 0x8dc3;
                              iVar3 = 0;
                            }
                            else {
                              iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e8bc/*=apax*/);
                              if (iVar3 != 0) {
                                iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(iVar3,DAT_0015e8c0/*=pas_fila*/,iVar8);
                                if (iVar1 < 0) {
                                  uVar5 = 0x8dc7;
                                  uVar11 = 0x3c5;
                                  iVar2 = iVar3;
                                  goto LAB_00091694;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                goto LAB_0009137c;
                              }
                              uVar5 = 0x8dc5;
                            }
                            uVar11 = 0x3c5;
                            iVar2 = iVar3;
                            iVar1 = iVar3;
                            goto LAB_000915a0;
                          }
                          uVar5 = 0x8db6;
                          iVar1 = 0;
                        }
                      }
                    }
                    iVar3 = 0;
                    uVar11 = 0x3c4;
                    goto LAB_000915a0;
                  }
                  uVar5 = 0x8d95;
                  iVar3 = iVar1;
                }
                uVar11 = 0x3c3;
                iVar8 = iVar3;
                iVar1 = iVar3;
                goto LAB_000915a0;
              }
              FUN_00027104/*=Py_XDECREF*/(0);
LAB_0009137c:
              FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
              goto LAB_00091384;
            }
            uVar5 = 0x8d6a;
            uVar11 = 0x3c0;
            iVar8 = 0;
LAB_00091694:
            iVar3 = 0;
            iVar1 = iVar3;
            goto LAB_000915a0;
          }
        }
        FUN_00027104/*=Py_XDECREF*/(iVar7);
        iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar8,DAT_0015e4fc/*=get_name*/);
        iVar7 = iVar8;
        if (iVar3 == 0) {
          uVar5 = 0x8d55;
          iVar8 = 0;
          goto LAB_00091614;
        }
        iVar8 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type);
        if ((iVar8 == 0) || (iVar6 = *(int *)(iVar3 + 0xc), iVar6 == 0)) {
          iVar6 = 0;
          iVar8 = FUN_0004adcc(iVar3);
        }
        else {
          iVar4 = *(int *)(iVar3 + 8);
          FUN_00027a8c/*=Py_INCREF*/(iVar6);
          FUN_00027a8c/*=Py_INCREF*/(iVar4);
          FUN_00026bb0/*=Py_DECREF*/(iVar3);
          iVar8 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar4,iVar6);
          iVar3 = iVar4;
        }
        FUN_00027104/*=Py_XDECREF*/(iVar6);
        if (iVar8 == 0) {
          uVar5 = 0x8d63;
          goto LAB_00091614;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar3);
        iVar3 = FUN_00027f04(iVar2,iVar8);
        if (iVar3 != 0) goto LAB_00091670;
        FUN_00026bb0/*=Py_DECREF*/(iVar8);
        goto LAB_000911c4;
      }
      uVar5 = 0x8d2a;
      iVar3 = 0;
      iVar8 = 0;
      iVar1 = 0;
      iVar7 = 0;
LAB_00091614:
      uVar11 = 0x3c0;
      goto LAB_000915a0;
    }
    uVar5 = 0x8d1e;
  }
  iVar3 = 0;
  uVar11 = 0x3bf;
  iVar8 = iVar3;
  iVar2 = iVar3;
  iVar7 = iVar3;
LAB_000915a0:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar8);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(0);
  puVar9 = (undefined *)0x0;
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_home_rails_end",uVar5,uVar11
               ,"klippy/extras/prtouch_v3_wrapper.py");
LAB_00091384:
  FUN_00027104/*=Py_XDECREF*/(iVar7);
  return puVar9;
LAB_00091670:
  uVar11 = 0x3c0;
  uVar5 = 0x8d66;
  iVar3 = 0;
  goto LAB_000915a0;
}

