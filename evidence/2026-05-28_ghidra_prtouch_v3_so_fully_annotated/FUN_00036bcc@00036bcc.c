/* FUN_00036bcc @ 00036bcc */

undefined * FUN_00036bcc(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int local_30 [2];
  undefined1 auStack_28 [4];
  
  iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(param_2);
  if (iVar1 < 0) {
    uVar11 = 0xaef8;
    uVar10 = 0x48c;
LAB_00037354:
    iVar4 = 0;
    goto LAB_00037554;
  }
  if (iVar1 != 0) {
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0b8/*=on_turb*/);
    if (iVar1 == 0) {
      uVar11 = 0xaefe;
      uVar10 = 0x48c;
      iVar2 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      goto LAB_000372e4;
    }
    iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
    if (iVar2 < 0) {
      uVar11 = 0xaf00;
      uVar10 = 0x48c;
LAB_00037338:
      iVar4 = 0;
LAB_00037344:
      iVar2 = 0;
      iVar3 = iVar2;
      iVar5 = 0;
      goto LAB_000372e4;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
    if (iVar2 != 0) goto LAB_000370f8;
    iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e0b8/*=on_turb*/,&_Py_TrueStruct,&_Py_TrueStruct,&_Py_TrueStruct);
    iVar2 = 0;
    if (iVar1 < 0) {
      uVar11 = 0xaf0e;
      uVar10 = 0x48d;
      goto LAB_00037354;
    }
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0b8/*=on_turb*/);
    if (iVar1 == 0) {
      uVar11 = 0xaf17;
      iVar2 = 0;
    }
    else {
      iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dae0/*=prtouch_state*/);
      if (iVar3 != 0) {
        iVar4 = PyObject_SetItem(iVar3,DAT_0015e0b8/*=on_turb*/,iVar1);
        if (iVar4 < 0) {
          uVar11 = 0xaf1b;
          uVar10 = 0x48e;
          iVar4 = iVar2;
          iVar5 = iVar2;
          goto LAB_000372e4;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar3);
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0bc/*=min_fans*/);
        if (iVar1 == 0) {
          uVar11 = 0xaf26;
LAB_000373b8:
          iVar2 = 0;
          uVar10 = 0x48f;
          iVar3 = iVar2;
          iVar4 = iVar2;
          iVar5 = iVar2;
          goto LAB_000372e4;
        }
        iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar1);
        if (iVar2 < 0) {
          uVar11 = 0xaf28;
LAB_000373c4:
          uVar10 = 0x48f;
          goto LAB_00037338;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        if (iVar2 == 0) goto LAB_0003729c;
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0c0/*=heater_fan*/);
        if (iVar1 == 0) {
          uVar11 = 0xaf2f;
          goto LAB_000373b8;
        }
        iVar2 = PyObject_Size();
        if (iVar2 == -1) {
          uVar11 = 0xaf31;
          goto LAB_000373c4;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        if (iVar2 < 1) goto LAB_0003729c;
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0c0/*=heater_fan*/);
        if (iVar1 == 0) {
          uVar11 = 0xaf3f;
          iVar3 = 0;
        }
        else {
          iVar3 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar1,0);
          if (iVar3 == 0) {
            uVar11 = 0xaf41;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(iVar1);
            iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e0c4/*=fan_speed*/);
            if (iVar1 != 0) {
              FUN_00026bb0/*=Py_DECREF*/(iVar3);
              iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e0c8/*=bak_fans*/,iVar1);
              if (iVar2 < 0) {
                uVar11 = 0xaf47;
                uVar10 = 0x490;
                goto LAB_00037338;
              }
              FUN_00026bb0/*=Py_DECREF*/(iVar1);
              iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0bc/*=min_fans*/);
              if (iVar1 == 0) {
                uVar11 = 0xaf51;
                iVar2 = 0;
                iVar3 = 0;
              }
              else {
                iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0c0/*=heater_fan*/);
                if (iVar3 == 0) {
                  uVar11 = 0xaf53;
                  iVar2 = 0;
                }
                else {
                  iVar4 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar3,0);
                  if (iVar4 != 0) {
                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                    iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(iVar4,DAT_0015e0c4/*=fan_speed*/,iVar1);
                    if (iVar2 < 0) {
                      uVar11 = 0xaf58;
                      uVar10 = 0x491;
                      goto LAB_00037344;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                    FUN_00026bb0/*=Py_DECREF*/(iVar4);
                    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
                    if (iVar1 == 0) {
                      uVar11 = 0xaf63;
                      iVar2 = 0;
                      iVar3 = 0;
                      iVar5 = 0;
                    }
                    else {
                      iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0bc/*=min_fans*/);
                      if (iVar3 == 0) {
                        uVar11 = 0xaf65;
                        iVar2 = 0;
                        iVar5 = 0;
                      }
                      else {
                        iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0c8/*=bak_fans*/);
                        if (iVar5 == 0) {
                          uVar11 = 0xaf67;
                          iVar2 = 0;
                        }
                        else {
                          iVar2 = PyTuple_New(2);
                          if (iVar2 == 0) {
                            uVar11 = 0xaf69;
                          }
                          else {
                            *(int *)(iVar2 + 0x10) = iVar5;
                            *(int *)(iVar2 + 0xc) = iVar3;
                            iVar5 = PyUnicode_Format(DAT_0015e0cc/*=SET_FANS=%.2f bak_fans=%.2f*/,iVar2);
                            if (iVar5 == 0) {
                              uVar11 = 0xaf71;
                              iVar3 = 0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(iVar2);
                              puVar6 = &PyMethod_Type;
                              iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
                              iVar4 = iVar1;
                              if (iVar2 == 0) {
                                iVar2 = 0;
                                iVar9 = 0;
                              }
                              else {
                                iVar2 = *(int *)(iVar1 + 0xc);
                                if (iVar2 == 0) {
                                  iVar9 = 0;
                                }
                                else {
                                  iVar4 = *(int *)(iVar1 + 8);
                                  iVar9 = 1;
                                  FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                  FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                }
                              }
                              iVar8 = iVar9 + 2;
                              uVar11 = *(undefined4 *)(iVar4 + 4);
                              puVar7 = &PyFunction_Type;
                              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyFunction_Type);
                              iVar1 = iVar4;
                              if (iVar3 == 0) {
                                puVar7 = &PyCFunction_Type;
                                iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyCFunction_Type);
                                if (((iVar3 == 0) &&
                                    (iVar3 = PyType_IsSubtype(uVar11,puVar7), iVar3 == 0)) ||
                                   ((*(uint *)(*(int *)(iVar4 + 8) + 8) & 0xffffff8d) != 0x80)) {
                                  iVar3 = PyTuple_New(iVar8);
                                  if (iVar3 == 0) {
                                    uVar11 = 0xaf93;
                                  }
                                  else {
                                    iVar9 = iVar3 + iVar9 * 4;
                                    if (iVar2 != 0) {
                                      *(int *)(iVar3 + 0xc) = iVar2;
                                    }
                                    FUN_00027a8c/*=Py_INCREF*/(DAT_0015e0d0/*=DISTUURB_CTL*/);
                                    iVar2 = DAT_0015e0d0/*=DISTUURB_CTL*/;
                                    *(int *)(iVar9 + 0x10) = iVar5;
                                    *(int *)(iVar9 + 0xc) = iVar2;
                                    iVar9 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar4,iVar3,0);
                                    if (iVar9 != 0) goto LAB_00036f40;
                                    uVar11 = 0xaf9e;
                                    iVar2 = 0;
                                    iVar5 = 0;
                                  }
                                }
                                else {
                                  local_30[0] = DAT_0015e0d0/*=DISTUURB_CTL*/;
                                  local_30[1] = iVar5;
                                  iVar9 = FUN_000260b8(iVar4,local_30 + -iVar9,iVar8);
                                  if (iVar9 != 0) goto LAB_00036f34;
                                  uVar11 = 0xaf8c;
                                  iVar3 = 0;
                                }
                              }
                              else {
                                local_30[0] = DAT_0015e0d0/*=DISTUURB_CTL*/;
                                local_30[1] = iVar5;
                                iVar9 = FUN_0002e684(iVar4,local_30 + -iVar9,iVar8,auStack_28,puVar6
                                                     ,puVar7);
                                if (iVar9 != 0) {
LAB_00036f34:
                                  FUN_00027104/*=Py_XDECREF*/(iVar2);
                                  iVar3 = iVar5;
LAB_00036f40:
                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                  iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d694/*=delay_s*/);
                                  if (iVar4 == 0) {
                                    uVar11 = 0xafac;
                                  }
                                  else {
                                    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar4 + 4),puVar6);
                                    if ((iVar1 == 0) || (iVar1 = *(int *)(iVar4 + 0xc), iVar1 == 0))
                                    {
                                      iVar1 = 0;
                                      iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar4,DAT_0015db20);
                                    }
                                    else {
                                      iVar2 = *(int *)(iVar4 + 8);
                                      FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                      FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                      iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar2,iVar1,DAT_0015db20);
                                      iVar4 = iVar2;
                                    }
                                    FUN_00027104/*=Py_XDECREF*/(iVar1);
                                    if (iVar3 != 0) goto LAB_00037290;
                                    uVar11 = 0xafba;
                                  }
                                  iVar2 = 0;
                                  uVar10 = 0x493;
                                  iVar1 = iVar4;
                                  iVar3 = iVar2;
                                  iVar4 = iVar2;
                                  iVar5 = iVar2;
                                  goto LAB_000372e4;
                                }
                                uVar11 = 0xaf83;
                                iVar3 = 0;
                              }
                            }
                          }
                        }
                      }
                    }
                    uVar10 = 0x492;
                    iVar4 = 0;
                    goto LAB_000372e4;
                  }
                  uVar11 = 0xaf55;
                  iVar2 = iVar4;
                }
              }
              uVar10 = 0x491;
              iVar4 = iVar2;
              iVar5 = iVar2;
              goto LAB_000372e4;
            }
            uVar11 = 0xaf44;
          }
        }
        iVar2 = 0;
        uVar10 = 0x490;
        iVar4 = iVar2;
        iVar5 = iVar2;
        goto LAB_000372e4;
      }
      uVar11 = 0xaf19;
      iVar2 = iVar3;
    }
    uVar10 = 0x48e;
    iVar3 = iVar2;
    iVar4 = iVar2;
    iVar5 = iVar2;
    goto LAB_000372e4;
  }
LAB_000370f8:
  iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(param_2);
  if (iVar1 < 0) {
    uVar11 = 0xafda;
    uVar10 = 0x495;
    goto LAB_00037354;
  }
  if (iVar1 != 0) goto LAB_0003729c;
  iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0b8/*=on_turb*/);
  if (iVar4 == 0) {
    uVar11 = 0xafe1;
    uVar10 = 0x495;
    iVar2 = 0;
    iVar1 = 0;
    iVar3 = 0;
    iVar5 = 0;
    goto LAB_000372e4;
  }
  iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
  if (iVar1 < 0) {
    uVar11 = 0xafe3;
    uVar10 = 0x495;
    goto LAB_00037554;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar4);
  if (iVar1 == 0) goto LAB_0003729c;
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0c0/*=heater_fan*/);
  if (iVar2 == 0) {
    uVar11 = 0xaff0;
LAB_00037574:
    uVar10 = 0x496;
    iVar1 = iVar2;
    iVar3 = iVar2;
    iVar4 = iVar2;
    iVar5 = iVar2;
    goto LAB_000372e4;
  }
  iVar1 = PyObject_Size();
  if (iVar1 == -1) {
    uVar11 = 0xaff2;
    uVar10 = 0x496;
    iVar4 = iVar2;
LAB_00037554:
    iVar3 = 0;
  }
  else {
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    if (0 < iVar1) {
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0bc/*=min_fans*/);
      if (iVar2 == 0) {
        uVar11 = 0xaffa;
        goto LAB_00037574;
      }
      iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
      if (-1 < iVar1) {
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        if (iVar1 == 0) goto LAB_0003721c;
        iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0c8/*=bak_fans*/);
        if (iVar4 == 0) {
          uVar11 = 0xb009;
          iVar1 = 0;
          iVar2 = 0;
        }
        else {
          iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0c0/*=heater_fan*/);
          if (iVar1 == 0) {
            uVar11 = 0xb00b;
            iVar2 = 0;
          }
          else {
            iVar3 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar1,0);
            if (iVar3 != 0) {
              FUN_00026bb0/*=Py_DECREF*/(iVar1);
              iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(iVar3,DAT_0015e0c4/*=fan_speed*/,iVar4);
              if (-1 < iVar1) {
                FUN_00026bb0/*=Py_DECREF*/(iVar4);
                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                goto LAB_0003721c;
              }
              uVar11 = 0xb010;
              uVar10 = 0x497;
              goto LAB_00037558;
            }
            uVar11 = 0xb00d;
            iVar2 = iVar3;
          }
        }
        uVar10 = 0x497;
        iVar3 = iVar2;
        iVar5 = iVar2;
        goto LAB_000372e4;
      }
      uVar11 = 0xaffc;
      uVar10 = 0x496;
      iVar4 = iVar2;
      goto LAB_00037554;
    }
LAB_0003721c:
    iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e0b8/*=on_turb*/,&_Py_FalseStruct,&_Py_FalseStruct,&_Py_FalseStruct);
    if (iVar1 < 0) {
      uVar11 = 0xb024;
      uVar10 = 0x498;
      goto LAB_00037354;
    }
    iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e0b8/*=on_turb*/);
    if (iVar3 == 0) {
      uVar11 = 0xb02d;
      iVar2 = 0;
LAB_00037624:
      uVar10 = 0x499;
      iVar1 = iVar2;
      iVar4 = iVar2;
      iVar5 = iVar2;
      goto LAB_000372e4;
    }
    iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dae0/*=prtouch_state*/);
    if (iVar4 == 0) {
      uVar11 = 0xb02f;
      iVar2 = iVar4;
      goto LAB_00037624;
    }
    iVar1 = PyObject_SetItem(iVar4,DAT_0015e0b8/*=on_turb*/,iVar3);
    if (-1 < iVar1) {
LAB_00037290:
      FUN_00026bb0/*=Py_DECREF*/(iVar4);
      FUN_00026bb0/*=Py_DECREF*/(iVar3);
LAB_0003729c:
      puVar6 = &_Py_NoneStruct;
      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
      return puVar6;
    }
    uVar11 = 0xb031;
    uVar10 = 0x499;
  }
LAB_00037558:
  iVar2 = 0;
  iVar1 = iVar2;
  iVar5 = iVar2;
LAB_000372e4:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.disturb_ctl",uVar11,uVar10,
               "klippy/extras/prtouch_v3_wrapper.py");
  return (undefined *)0x0;
}

