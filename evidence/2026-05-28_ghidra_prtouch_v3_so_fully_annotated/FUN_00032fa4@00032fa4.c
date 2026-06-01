/* FUN_00032fa4 @ 00032fa4 */

int FUN_00032fa4(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  undefined4 uVar11;
  int local_48;
  int local_34 [3];
  undefined1 auStack_28 [4];
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dce8/*=print_stats*/);
  if (iVar1 == 0) {
    uVar9 = 0xc197;
    iVar2 = 0;
    goto LAB_00033d50;
  }
  iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
  if (iVar2 < 0) {
    uVar9 = 0xc199;
LAB_00033d5c:
    uVar11 = 0x51c;
LAB_00033d60:
    local_48 = 0;
    iVar2 = 0;
    iVar8 = 0;
    iVar3 = 0;
    iVar5 = 0;
    iVar4 = 0;
    iVar6 = 0;
    iVar10 = 0;
    goto LAB_00033cc0;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar1);
  if (iVar2 == 0) goto LAB_000330bc;
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dce8/*=print_stats*/);
  if (iVar1 == 0) {
    uVar9 = 0xc1a0;
    iVar2 = 0;
  }
  else {
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e074/*=state*/);
    if (iVar2 == 0) {
      uVar9 = 0xc1a2;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      iVar1 = FUN_0002785c(iVar2,DAT_0015e078/*=printing*/,3);
      if (iVar1 < 0) {
        uVar9 = 0xc1a5;
        uVar11 = 0x51c;
LAB_00033dd8:
        iVar5 = 0;
LAB_000341c4:
        iVar3 = 0;
LAB_00033ef8:
        local_48 = 0;
        iVar1 = 0;
        iVar8 = 0;
        iVar4 = 0;
        iVar6 = 0;
        iVar10 = 0;
        goto LAB_00033cc0;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      if (iVar1 == 0) {
LAB_000330bc:
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
        if (iVar1 == 0) {
          uVar9 = 0xc1d3;
          iVar2 = 0;
          local_48 = 0;
        }
        else {
          iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015dc84/*=target_temp*/);
          if (iVar2 == 0) {
            uVar9 = 0xc1d5;
            local_48 = 0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(iVar1);
            iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc90/*=lst_temp*/);
            if (iVar1 == 0) {
              uVar9 = 0xc1d8;
              local_48 = 0;
            }
            else {
              iVar3 = PyObject_RichCompare(iVar2,iVar1,3);
              if (iVar3 != 0) {
                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                FUN_00026bb0/*=Py_DECREF*/(iVar1);
                iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar3);
                if (iVar1 < 0) {
                  uVar9 = 0xc1dd;
                  uVar11 = 0x51e;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                  if (iVar1 == 0) {
LAB_00033c74:
                    FUN_00027104/*=Py_XDECREF*/(0);
                    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/);
                    if (iVar1 != 0) {
                      return iVar1;
                    }
                    uVar9 = 0xc347;
                    uVar11 = 0x527;
                    iVar1 = 0;
                    iVar2 = 0;
                    iVar8 = 0;
                    iVar3 = 0;
                    iVar5 = 0;
                    iVar4 = 0;
                    iVar6 = 0;
                    iVar10 = 0;
                    local_48 = 0;
                    goto LAB_00033cc0;
                  }
                  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cfe4/*=enable_not_linear_comp*/);
                  if (iVar3 == 0) {
                    uVar9 = 0xc1e8;
                    uVar11 = 0x51f;
                    iVar1 = 0;
                    iVar2 = 0;
                    local_48 = 0;
                    iVar8 = 0;
                    iVar5 = 0;
                    iVar4 = 0;
                    iVar6 = 0;
                    iVar10 = 0;
                    goto LAB_00033cc0;
                  }
                  iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                  if (-1 < iVar1) {
                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                    if (iVar1 == 0) {
                      iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d66c/*=get_temperature_compensate*/);
                      if (iVar1 == 0) {
                        uVar9 = 0xc244;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar2 = 0;
                      }
                      else {
                        iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
                        if (iVar5 == 0) {
                          uVar9 = 0xc246;
                          iVar2 = 0;
                          iVar3 = 0;
                        }
                        else {
                          iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015dc84/*=target_temp*/);
                          if (iVar2 == 0) {
                            uVar9 = 0xc248;
                            iVar2 = 0;
                            iVar3 = 0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(iVar5);
                            puVar7 = &PyMethod_Type;
                            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
                            if ((iVar3 == 0) || (iVar5 = *(int *)(iVar1 + 0xc), iVar5 == 0)) {
                              iVar5 = 0;
                              iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,iVar2);
                            }
                            else {
                              iVar4 = *(int *)(iVar1 + 8);
                              FUN_00027a8c/*=Py_INCREF*/(iVar5);
                              FUN_00027a8c/*=Py_INCREF*/(iVar4);
                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                              iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar4,iVar5,iVar2);
                              iVar1 = iVar4;
                            }
                            FUN_00027104/*=Py_XDECREF*/(iVar5);
                            FUN_00026bb0/*=Py_DECREF*/(iVar2);
                            if (iVar3 == 0) {
                              uVar9 = 0xc258;
                              iVar2 = 0;
                              iVar5 = 0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                              iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d66c/*=get_temperature_compensate*/);
                              if (iVar2 == 0) {
                                uVar9 = 0xc25b;
                                iVar1 = 0;
                                iVar5 = 0;
                              }
                              else {
                                iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc88/*=g28_temp*/);
                                if (iVar5 == 0) {
                                  uVar9 = 0xc25d;
                                  iVar1 = 0;
                                  iVar5 = 0;
                                }
                                else {
                                  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),puVar7);
                                  if ((iVar1 == 0) || (iVar4 = *(int *)(iVar2 + 0xc), iVar4 == 0)) {
                                    iVar4 = 0;
                                    iVar1 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,iVar5);
                                  }
                                  else {
                                    iVar6 = *(int *)(iVar2 + 8);
                                    FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                    FUN_00027a8c/*=Py_INCREF*/(iVar6);
                                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                    iVar1 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar6,iVar4,iVar5);
                                    iVar2 = iVar6;
                                  }
                                  FUN_00027104/*=Py_XDECREF*/(iVar4);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                  if (iVar1 == 0) {
                                    uVar9 = 0xc26c;
                                    iVar5 = 0;
                                  }
                                  else {
                                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                    iVar2 = PyNumber_Subtract(iVar3,iVar1);
                                    if (iVar2 != 0) {
                                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                      FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                      iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/,iVar2);
                                      if (iVar1 < 0) {
                                        uVar9 = 0xc273;
                                        uVar11 = 0x522;
                                        local_48 = 0;
                                        iVar1 = 0;
                                        iVar8 = 0;
                                        iVar3 = 0;
                                        iVar5 = 0;
                                        iVar4 = 0;
                                        iVar6 = 0;
                                        iVar10 = 0;
                                        goto LAB_00033cc0;
                                      }
                                      goto LAB_000335a4;
                                    }
                                    uVar9 = 0xc26f;
                                    iVar5 = 0;
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                      local_48 = 0;
                      uVar11 = 0x522;
                      iVar8 = local_48;
                      iVar4 = local_48;
                      iVar6 = local_48;
                      iVar10 = local_48;
                      goto LAB_00033cc0;
                    }
                    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d678/*=get_temp_compensate*/);
                    if (iVar1 == 0) {
                      iVar2 = 0;
                      uVar9 = 0xc1f5;
                      iVar5 = 0;
                      local_48 = 0;
                      iVar4 = 0;
                      iVar6 = 0;
                    }
                    else {
                      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
                      if (iVar2 == 0) {
                        uVar9 = 0xc1f7;
                        iVar5 = 0;
                        iVar4 = 0;
                        iVar6 = 0;
                        local_48 = 0;
                      }
                      else {
                        iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015dc84/*=target_temp*/);
                        if (iVar4 == 0) {
                          uVar9 = 0xc1f9;
                          iVar5 = 0;
                          iVar6 = 0;
                          local_48 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(iVar2);
                          iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc88/*=g28_temp*/);
                          if (iVar2 == 0) {
                            uVar9 = 0xc1fc;
                            iVar5 = 0;
                            iVar6 = 0;
                            local_48 = 0;
                          }
                          else {
                            iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
                            iVar3 = iVar1;
                            if (iVar5 == 0) {
                              iVar8 = 0;
                              iVar6 = 0;
                            }
                            else {
                              iVar6 = *(int *)(iVar1 + 0xc);
                              if (iVar6 == 0) {
                                iVar8 = 0;
                              }
                              else {
                                iVar3 = *(int *)(iVar1 + 8);
                                FUN_00027a8c/*=Py_INCREF*/(iVar6);
                                FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                iVar8 = 1;
                                FUN_00026bb0/*=Py_DECREF*/(iVar1);
                              }
                            }
                            iVar10 = iVar8 + 2;
                            uVar9 = *(undefined4 *)(iVar3 + 4);
                            puVar7 = &PyFunction_Type;
                            iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyFunction_Type);
                            iVar1 = iVar3;
                            if (iVar5 == 0) {
                              puVar7 = &PyCFunction_Type;
                              iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyCFunction_Type);
                              if (((iVar5 == 0) &&
                                  (iVar5 = PyType_IsSubtype(uVar9,puVar7), iVar5 == 0)) ||
                                 ((*(uint *)(*(int *)(iVar3 + 8) + 8) & 0xffffff8d) != 0x80)) {
                                iVar5 = PyTuple_New(iVar10);
                                if (iVar5 == 0) {
                                  uVar9 = 0xc21f;
                                  local_48 = 0;
                                }
                                else {
                                  iVar8 = iVar5 + iVar8 * 4;
                                  if (iVar6 != 0) {
                                    *(int *)(iVar5 + 0xc) = iVar6;
                                  }
                                  *(int *)(iVar8 + 0x10) = iVar2;
                                  *(int *)(iVar8 + 0xc) = iVar4;
                                  local_48 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar3,iVar5,0);
                                  if (local_48 != 0) {
                                    FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                    iVar2 = local_48;
                                    goto LAB_000333b0;
                                  }
                                  uVar9 = 0xc22a;
                                  iVar2 = 0;
                                  iVar4 = 0;
                                  iVar6 = 0;
                                }
                              }
                              else {
                                local_34[0] = iVar4;
                                local_34[1] = iVar2;
                                local_48 = FUN_000260b8(iVar3,local_34 + -iVar8,iVar10);
                                if (local_48 != 0) goto LAB_00033398;
                                uVar9 = 0xc217;
                                iVar5 = 0;
                              }
                            }
                            else {
                              local_34[0] = iVar4;
                              local_34[1] = iVar2;
                              local_48 = FUN_0002e684(iVar3,local_34 + -iVar8,iVar10,auStack_28,
                                                      iVar6,puVar7);
                              if (local_48 != 0) {
LAB_00033398:
                                FUN_00027104/*=Py_XDECREF*/(iVar6);
                                FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                iVar2 = local_48;
LAB_000333b0:
                                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/,iVar2);
                                if (iVar1 < 0) {
                                  uVar9 = 0xc22f;
                                  uVar11 = 0x520;
                                  iVar3 = iVar2;
                                  goto LAB_00033edc;
                                }
LAB_000335a4:
                                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/);
                                if (iVar2 == 0) {
                                  uVar9 = 0xc280;
                                  iVar3 = 0;
                                  iVar5 = 0;
                                }
                                else {
                                  iVar3 = PyFloat_FromDouble(0x9999999a);
                                  if (iVar3 == 0) {
                                    uVar9 = 0xc282;
                                    iVar5 = 0;
                                  }
                                  else {
                                    iVar5 = PyObject_RichCompare(iVar3,iVar2,0);
                                    if (iVar5 == 0) {
                                      uVar9 = 0xc284;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                      iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar5);
                                      if (iVar1 < 0) {
                                        uVar9 = 0xc286;
                                        uVar11 = 0x523;
                                        goto LAB_000341c4;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                      if (iVar1 == 0) {
                                        FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                        iVar1 = iVar2;
                                      }
                                      else {
                                        iVar1 = PyFloat_FromDouble(0x9999999a);
                                        if (iVar1 == 0) {
                                          uVar9 = 0xc289;
                                          iVar3 = 0;
                                          iVar5 = 0;
                                          goto LAB_00034164;
                                        }
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                      FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                      FUN_00026bb0/*=Py_DECREF*/();
                                      iVar5 = PyLong_FromLong(0);
                                      iVar2 = iVar1;
                                      if (iVar5 == 0) {
                                        uVar9 = 0xc296;
                                        iVar3 = 0;
                                      }
                                      else {
                                        iVar3 = PyObject_RichCompare(iVar1,iVar5,4);
                                        if (iVar3 != 0) {
                                          FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                          iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar3);
                                          if (iVar5 < 0) {
                                            iVar5 = 0;
                                            uVar9 = 0xc29a;
                                            uVar11 = 0x523;
                                            goto LAB_00033ef8;
                                          }
                                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                          if (iVar5 == 0) {
                                            iVar2 = PyLong_FromLong(0);
                                            if (iVar2 == 0) {
                                              uVar9 = 0xc2a0;
                                              iVar3 = 0;
                                              iVar5 = 0;
                                              iVar2 = iVar1;
                                              goto LAB_00034164;
                                            }
                                          }
                                          else {
                                            FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                          }
                                          FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                          FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                          FUN_00026bb0/*=Py_DECREF*/();
                                          iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/,iVar2);
                                          if (iVar1 < 0) {
                                            uVar9 = 0xc2a9;
                                            uVar11 = 0x523;
                                            goto LAB_00033dd8;
                                          }
                                          FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                          iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
                                          if (iVar2 == 0) {
                                            uVar9 = 0xc2b3;
                                            iVar1 = 0;
                                          }
                                          else {
                                            iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015dc84/*=target_temp*/);
                                            if (iVar1 != 0) {
                                              FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                              iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc90/*=lst_temp*/,iVar1);
                                              if (iVar2 < 0) {
                                                uVar9 = 0xc2b8;
                                                uVar11 = 0x524;
                                                goto LAB_00033d60;
                                              }
                                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                              iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
                                              if (iVar2 == 0) {
                                                uVar9 = 0xc2c2;
                                                iVar8 = 0;
                                                iVar3 = 0;
                                                iVar5 = 0;
                                                iVar4 = 0;
                                                iVar6 = 0;
                                                iVar10 = 0;
                                                local_48 = 0;
                                              }
                                              else {
                                                iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015dc94/*=get_z_now_comp now_comp:{:.3f} target_temp:{:.2f} G28_tem...*/,DAT_0015dc74/*=format*/);
                                                if (iVar5 == 0) {
                                                  uVar9 = 0xc2c4;
                                                  iVar8 = 0;
                                                  iVar3 = 0;
                                                  iVar4 = 0;
                                                  iVar6 = 0;
                                                  iVar10 = 0;
                                                  local_48 = 0;
                                                }
                                                else {
                                                  iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/);
                                                  if (iVar4 == 0) {
                                                    uVar9 = 0xc2c6;
                                                    iVar8 = 0;
                                                    iVar3 = 0;
                                                    iVar6 = 0;
                                                    iVar10 = 0;
                                                    local_48 = 0;
                                                  }
                                                  else {
                                                    iVar6 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
                                                    if (iVar6 == 0) {
                                                      uVar9 = 0xc2c8;
                                                      iVar8 = 0;
                                                      iVar3 = 0;
                                                      iVar10 = 0;
                                                      local_48 = 0;
                                                    }
                                                    else {
                                                      local_48 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar6,DAT_0015dc84/*=target_temp*/);
                                                      if (local_48 == 0) {
                                                        uVar9 = 0xc2ca;
                                                        iVar8 = 0;
                                                        iVar3 = 0;
                                                        iVar10 = 0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar6);
                                                        iVar6 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc88/*=g28_temp*/);
                                                        if (iVar6 == 0) {
                                                          iVar8 = 0;
                                                          uVar9 = 0xc2cd;
                                                          iVar10 = 0;
                                                          iVar3 = 0;
                                                        }
                                                        else {
                                                          iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                                (iVar5 + 4),
                                                                               &PyMethod_Type);
                                                          if (iVar1 == 0) {
                                                            iVar1 = 0;
                                                            iVar10 = 0;
                                                          }
                                                          else {
                                                            iVar10 = *(int *)(iVar5 + 0xc);
                                                            if (iVar10 == 0) {
                                                              iVar1 = 0;
                                                            }
                                                            else {
                                                              iVar3 = *(int *)(iVar5 + 8);
                                                              FUN_00027a8c/*=Py_INCREF*/(iVar10);
                                                              FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                              iVar1 = 1;
                                                              FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                              iVar5 = iVar3;
                                                            }
                                                          }
                                                          iVar8 = iVar1 + 3;
                                                          uVar9 = *(undefined4 *)(iVar5 + 4);
                                                          iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&
                                                  PyFunction_Type);
                                                  if (iVar3 == 0) {
                                                    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyCFunction_Type);
                                                    if (((iVar3 == 0) &&
                                                        (iVar3 = PyType_IsSubtype(uVar9,&
                                                  PyCFunction_Type), iVar3 == 0)) ||
                                                  ((*(uint *)(*(int *)(iVar5 + 8) + 8) & 0xffffff8d)
                                                   != 0x80)) {
                                                    iVar8 = PyTuple_New(iVar8);
                                                    if (iVar8 == 0) {
                                                      uVar9 = 0xc2f2;
                                                      iVar3 = 0;
                                                    }
                                                    else {
                                                      iVar1 = iVar8 + iVar1 * 4;
                                                      if (iVar10 != 0) {
                                                        *(int *)(iVar8 + 0xc) = iVar10;
                                                      }
                                                      *(int *)(iVar1 + 0xc) = iVar4;
                                                      *(int *)(iVar1 + 0x10) = local_48;
                                                      *(int *)(iVar1 + 0x14) = iVar6;
                                                      iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar5,iVar8,0);
                                                      if (iVar3 != 0) {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                                        goto LAB_00033960;
                                                      }
                                                      uVar9 = 0xc300;
                                                      iVar4 = 0;
                                                      iVar6 = 0;
                                                      iVar10 = 0;
                                                      local_48 = 0;
                                                    }
                                                  }
                                                  else {
                                                    local_34[0] = iVar4;
                                                    local_34[1] = local_48;
                                                    local_34[2] = iVar6;
                                                    iVar3 = FUN_000260b8(iVar5,local_34 + -iVar1,
                                                                         iVar8);
                                                    if (iVar3 != 0) goto LAB_00033940;
                                                    uVar9 = 0xc2e9;
                                                    iVar8 = 0;
                                                  }
                                                  }
                                                  else {
                                                    local_34[0] = iVar4;
                                                    local_34[1] = local_48;
                                                    local_34[2] = iVar6;
                                                    iVar3 = FUN_0002e684(iVar5,local_34 + -iVar1,
                                                                         iVar8);
                                                    if (iVar3 == 0) {
                                                      uVar9 = 0xc2de;
                                                      iVar8 = 0;
                                                    }
                                                    else {
LAB_00033940:
                                                      FUN_00027104/*=Py_XDECREF*/(iVar10);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                      FUN_00026bb0/*=Py_DECREF*/(local_48);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar6);
LAB_00033960:
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (iVar2 + 4),
                                                                           &PyMethod_Type);
                                                      iVar1 = iVar2;
                                                      if (iVar5 == 0) {
                                                        iVar4 = 0;
                                                        iVar5 = 0;
                                                      }
                                                      else {
                                                        iVar5 = *(int *)(iVar2 + 0xc);
                                                        if (iVar5 == 0) {
                                                          iVar4 = 0;
                                                        }
                                                        else {
                                                          iVar1 = *(int *)(iVar2 + 8);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                          iVar4 = 1;
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                        }
                                                      }
                                                      uVar9 = *(undefined4 *)(iVar1 + 4);
                                                      iVar8 = iVar4 + 2;
                                                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyFunction_Type);
                                                      iVar2 = iVar1;
                                                      if (iVar6 == 0) {
                                                        puVar7 = &PyCFunction_Type;
                                                        iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyCFunction_Type
                                                                            );
                                                        if (((iVar6 == 0) &&
                                                            (iVar6 = PyType_IsSubtype(uVar9,puVar7),
                                                            iVar6 == 0)) ||
                                                           ((*(uint *)(*(int *)(iVar1 + 8) + 8) &
                                                            0xffffff8d) != 0x80)) {
                                                          iVar8 = PyTuple_New(iVar8);
                                                          if (iVar8 == 0) {
                                                            uVar9 = 0xc324;
                                                            iVar4 = 0;
                                                            iVar6 = 0;
                                                            iVar10 = 0;
                                                            local_48 = 0;
                                                          }
                                                          else {
                                                            iVar4 = iVar8 + iVar4 * 4;
                                                            if (iVar5 != 0) {
                                                              *(int *)(iVar8 + 0xc) = iVar5;
                                                            }
                                                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015dc7c/*=WHY_DEBUG*/);
                                                            iVar5 = DAT_0015dc7c/*=WHY_DEBUG*/;
                                                            *(int *)(iVar4 + 0x10) = iVar3;
                                                            *(int *)(iVar4 + 0xc) = iVar5;
                                                            iVar4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,iVar8,0);
                                                            if (iVar4 != 0) goto LAB_00033c60;
                                                            uVar9 = 0xc32f;
                                                            iVar3 = 0;
                                                            iVar5 = 0;
                                                            iVar4 = 0;
                                                            iVar6 = 0;
                                                            iVar10 = 0;
                                                            local_48 = 0;
                                                          }
                                                        }
                                                        else {
                                                          local_34[0] = DAT_0015dc7c/*=WHY_DEBUG*/;
                                                          local_34[1] = iVar3;
                                                          iVar4 = FUN_000260b8(iVar1,local_34 +
                                                                                     -iVar4,iVar8);
                                                          if (iVar4 != 0) goto LAB_00033c54;
                                                          uVar9 = 0xc31d;
                                                          iVar8 = 0;
                                                          iVar4 = 0;
                                                          iVar6 = 0;
                                                          iVar10 = 0;
                                                          local_48 = 0;
                                                        }
                                                      }
                                                      else {
                                                        local_34[0] = DAT_0015dc7c/*=WHY_DEBUG*/;
                                                        local_34[1] = iVar3;
                                                        iVar4 = FUN_0002e684(iVar1,local_34 + -iVar4
                                                                             ,iVar8);
                                                        if (iVar4 != 0) {
LAB_00033c54:
                                                          FUN_00027104/*=Py_XDECREF*/(iVar5);
                                                          iVar8 = iVar3;
LAB_00033c60:
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                          goto LAB_00033c74;
                                                        }
                                                        uVar9 = 0xc314;
                                                        iVar8 = 0;
                                                        iVar4 = 0;
                                                        iVar6 = 0;
                                                        iVar10 = 0;
                                                        local_48 = 0;
                                                      }
                                                    }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                }
                                              }
                                              iVar1 = 0;
                                              uVar11 = 0x525;
                                              goto LAB_00033cc0;
                                            }
                                            uVar9 = 0xc2b5;
                                          }
                                          uVar11 = 0x524;
                                          iVar8 = iVar1;
                                          iVar3 = iVar1;
                                          iVar5 = iVar1;
                                          iVar4 = iVar1;
                                          iVar6 = iVar1;
                                          iVar10 = iVar1;
                                          local_48 = iVar1;
                                          goto LAB_00033cc0;
                                        }
                                        uVar9 = 0xc298;
                                      }
                                    }
                                  }
                                }
LAB_00034164:
                                local_48 = 0;
                                uVar11 = 0x523;
                                iVar1 = local_48;
                                iVar8 = local_48;
                                iVar4 = local_48;
                                iVar6 = local_48;
                                iVar10 = local_48;
                                goto LAB_00033cc0;
                              }
                              uVar9 = 0xc20d;
                              iVar5 = 0;
                            }
                          }
                        }
                      }
                    }
                    uVar11 = 0x520;
                    iVar8 = local_48;
                    iVar3 = local_48;
                    iVar10 = local_48;
                    goto LAB_00033cc0;
                  }
                  uVar9 = 0xc1ea;
                  uVar11 = 0x51f;
                }
LAB_00033edc:
                iVar5 = 0;
                iVar2 = 0;
                goto LAB_00033ef8;
              }
              uVar9 = 0xc1da;
              local_48 = iVar3;
            }
          }
        }
        uVar11 = 0x51e;
        iVar8 = local_48;
        iVar3 = local_48;
        iVar5 = local_48;
        iVar4 = local_48;
        iVar6 = local_48;
        iVar10 = local_48;
        goto LAB_00033cc0;
      }
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dce8/*=print_stats*/);
      if (iVar2 == 0) {
        uVar9 = 0xc1ac;
        iVar1 = 0;
      }
      else {
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e074/*=state*/);
        if (iVar1 != 0) {
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          iVar2 = FUN_0002785c(iVar1,DAT_0015e07c/*=paused*/,3);
          if (iVar2 < 0) {
            uVar9 = 0xc1b1;
            goto LAB_00033d5c;
          }
          FUN_00026bb0/*=Py_DECREF*/(iVar1);
          if (iVar2 != 0) {
            FUN_00027104/*=Py_XDECREF*/(0);
            iVar1 = DAT_0015db00;
            FUN_00027a8c/*=Py_INCREF*/(DAT_0015db00);
            return iVar1;
          }
          goto LAB_000330bc;
        }
        uVar9 = 0xc1ae;
      }
    }
  }
LAB_00033d50:
  local_48 = 0;
  uVar11 = 0x51c;
  iVar8 = local_48;
  iVar3 = local_48;
  iVar5 = local_48;
  iVar4 = local_48;
  iVar6 = local_48;
  iVar10 = local_48;
LAB_00033cc0:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(local_48);
  FUN_00027104/*=Py_XDECREF*/(iVar10);
  FUN_00027104/*=Py_XDECREF*/(iVar8);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.get_z_now_comp",uVar9,uVar11,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}

