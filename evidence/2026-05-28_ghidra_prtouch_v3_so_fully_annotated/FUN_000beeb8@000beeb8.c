/* FUN_000beeb8 @ 000beeb8 */

undefined * FUN_000beeb8(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int *piVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int local_44;
  int local_40;
  int local_3c;
  int local_34;
  int local_30;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
  if (iVar1 == 0) {
    uVar7 = 0x8f3e;
  }
  else {
    iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,DAT_0015d0d8,0);
    if (iVar2 != 0) {
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6c8/*=wait_moves*/);
      if (iVar1 == 0) {
        uVar7 = 0x8f4c;
      }
      else {
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
        if ((iVar2 == 0) || (iVar2 = *(int *)(iVar1 + 0xc), iVar2 == 0)) {
          iVar2 = 0;
          iVar3 = FUN_0004adcc(iVar1);
        }
        else {
          iVar10 = *(int *)(iVar1 + 8);
          FUN_00027a8c/*=Py_INCREF*/(iVar2);
          FUN_00027a8c/*=Py_INCREF*/(iVar10);
          FUN_00026bb0/*=Py_DECREF*/(iVar1);
          iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar10,iVar2);
          iVar1 = iVar10;
        }
        FUN_00027104/*=Py_XDECREF*/(iVar2);
        if (iVar3 != 0) {
          FUN_00026bb0/*=Py_DECREF*/(iVar1);
          FUN_00026bb0/*=Py_DECREF*/(iVar3);
          iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
          if (iVar1 == 0) {
            uVar7 = 0x8f66;
            iVar2 = 0;
            iVar3 = 0;
            iVar10 = 0;
            iVar4 = 0;
            iVar11 = 0;
            local_44 = 0;
            local_40 = 0;
            local_3c = 0;
            local_34 = 0;
            local_30 = 0;
          }
          else {
            iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e200/*=cmd_start*/);
            if (iVar2 == 0) {
              uVar7 = 0x8f68;
              iVar3 = 0;
              iVar10 = 0;
              iVar4 = 0;
              iVar11 = 0;
              local_44 = 0;
              local_40 = 0;
              local_3c = 0;
              local_34 = 0;
              local_30 = 0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(iVar1);
              iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e014/*=send*/);
              if (iVar1 != 0) {
                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                if (iVar2 == 0) {
                  uVar7 = 0x8f76;
                  iVar3 = 0;
                  iVar4 = 0;
                  local_44 = 0;
                  local_34 = 0;
                  local_30 = 0;
                }
                else {
                  local_34 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e048/*=oid*/);
                  if (local_34 == 0) {
                    uVar7 = 0x8f78;
                    iVar3 = 0;
                    iVar4 = 0;
                    local_44 = 0;
                    local_30 = 0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                    if (iVar2 == 0) {
                      uVar7 = 0x8f7b;
                      iVar3 = 0;
                      iVar4 = 0;
                      local_44 = 0;
                      local_30 = 0;
                    }
                    else {
                      local_30 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e184/*=cfg_regs*/);
                      if (local_30 == 0) {
                        uVar7 = 0x8f7d;
                        iVar3 = 0;
                        iVar4 = 0;
                        local_44 = 0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                        iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                        if (iVar3 == 0) {
                          uVar7 = 0x8f80;
                          iVar2 = 0;
                          iVar4 = 0;
                          local_44 = 0;
                        }
                        else {
                          local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015dcfc/*=mcu*/);
                          if (local_44 == 0) {
                            uVar7 = 0x8f82;
                            iVar4 = 0;
                            iVar2 = 0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(iVar3);
                            iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_44,DAT_0015ea84/*=seconds_to_clock*/);
                            if (iVar3 == 0) {
                              uVar7 = 0x8f85;
                              iVar2 = 0;
                              iVar4 = 0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(local_44);
                              local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                              if (local_44 == 0) {
                                uVar7 = 0x8f88;
                                iVar2 = 0;
                                iVar4 = 0;
                              }
                              else {
                                iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_44,DAT_0015e150/*=acq_tkms*/);
                                if (iVar4 == 0) {
                                  uVar7 = 0x8f8a;
                                  iVar2 = 0;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(local_44);
                                  iVar10 = FUN_000abbb0(0,iVar4,DAT_0015db80);
                                  if (iVar10 == 0) {
                                    uVar7 = 0x8f8d;
                                    iVar2 = 0;
                                    local_44 = 0;
                                  }
                                  else {
                                    FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type);
                                    if ((iVar2 == 0) || (iVar4 = *(int *)(iVar3 + 0xc), iVar4 == 0))
                                    {
                                      iVar4 = 0;
                                      iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar3,iVar10);
                                    }
                                    else {
                                      iVar11 = *(int *)(iVar3 + 8);
                                      FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                      FUN_00027a8c/*=Py_INCREF*/(iVar11);
                                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                      iVar2 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar11,iVar4,iVar10);
                                      iVar3 = iVar11;
                                    }
                                    FUN_00027104/*=Py_XDECREF*/(iVar4);
                                    FUN_00026bb0/*=Py_DECREF*/(iVar10);
                                    if (iVar2 != 0) {
                                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                      iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                                      if (iVar3 == 0) {
                                        uVar7 = 0x8fa8;
                                        iVar4 = 0;
                                        iVar11 = 0;
                                        local_44 = 0;
                                      }
                                      else {
                                        local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015eb00/*=tri_fter*/);
                                        if (local_44 == 0) {
                                          uVar7 = 0x8faa;
                                          iVar4 = 0;
                                          iVar11 = 0;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                          iVar3 = FUN_0002d990/*=__Pyx_GetItemInt*/(local_44,0);
                                          if (iVar3 == 0) {
                                            uVar7 = 0x8fad;
                                            iVar4 = 0;
                                            iVar11 = 0;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(local_44);
                                            iVar10 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),
                                                                  &PyLong_Type);
                                            if (iVar10 == 0) {
                                              local_44 = PyNumber_Long(iVar3);
                                              if (local_44 == 0) {
                                                uVar7 = 0x8fb0;
                                                iVar4 = 0;
                                                iVar11 = 0;
                                                goto LAB_000bfd08;
                                              }
                                            }
                                            else {
                                              FUN_00027a8c/*=Py_INCREF*/();
                                              local_44 = iVar3;
                                            }
                                            FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                            iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                                            if (iVar3 == 0) {
                                              uVar7 = 0x8fb3;
                                              iVar4 = 0;
                                              iVar11 = 0;
                                            }
                                            else {
                                              iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015eb00/*=tri_fter*/);
                                              if (iVar4 == 0) {
                                                uVar7 = 0x8fb5;
                                                iVar11 = 0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                iVar3 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar4,1,0);
                                                if (iVar3 == 0) {
                                                  uVar7 = 0x8fb8;
                                                  iVar11 = 0;
                                                }
                                                else {
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                  iVar4 = PyNumber_Multiply(iVar3,DAT_0015cca8);
                                                  if (iVar4 == 0) {
                                                    uVar7 = 0x8fbb;
                                                    iVar11 = 0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar4 + 4),
                                                                         &PyLong_Type);
                                                    if (iVar3 == 0) {
                                                      iVar3 = PyNumber_Long(iVar4);
                                                      if (iVar3 == 0) {
                                                        uVar7 = 0x8fbe;
                                                        iVar11 = 0;
                                                        goto LAB_000bfd08;
                                                      }
                                                    }
                                                    else {
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      iVar3 = iVar4;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                    iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                                                    if (iVar4 == 0) {
                                                      uVar7 = 0x8fc1;
                                                      iVar11 = 0;
                                                    }
                                                    else {
                                                      iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015eb00/*=tri_fter*/);
                                                      if (iVar11 == 0) {
                                                        uVar7 = 0x8fc3;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                        iVar4 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar11,2,0);
                                                        if (iVar4 == 0) {
                                                          uVar7 = 0x8fc6;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar11);
                                                          iVar11 = PyNumber_Multiply(iVar4,
                                                  DAT_0015cca8);
                                                  if (iVar11 != 0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                    iVar10 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                           (iVar11 + 4),&PyLong_Type
                                                                         );
                                                    if (iVar10 == 0) {
                                                      iVar4 = PyNumber_Long(iVar11);
                                                      if (iVar4 == 0) {
                                                        uVar7 = 0x8fcc;
                                                        goto LAB_000bfd08;
                                                      }
                                                    }
                                                    else {
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      iVar4 = iVar11;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar11);
                                                    iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                                                    if (iVar11 == 0) {
                                                      uVar7 = 0x8fd7;
                                                      iVar5 = 0;
                                                      iVar10 = 0;
                                                      local_40 = 0;
                                                      local_3c = 0;
                                                    }
                                                    else {
                                                      local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar11,DAT_0015e50c/*=tri_hold*/);
                                                      if (local_40 == 0) {
                                                        uVar7 = 0x8fd9;
                                                        iVar5 = 0;
                                                        iVar10 = 0;
                                                        local_3c = 0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar11);
                                                        iVar11 = FUN_0002d990/*=__Pyx_GetItemInt*/(local_40,0);
                                                        if (iVar11 == 0) {
                                                          uVar7 = 0x8fdc;
                                                          iVar5 = 0;
                                                          iVar10 = 0;
                                                          local_3c = 0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(local_40);
                                                          local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015e040/*=pres*/);
                                                  if (local_40 == 0) {
                                                    uVar7 = 0x8fdf;
                                                    iVar5 = 0;
                                                    iVar10 = 0;
                                                    local_3c = 0;
                                                  }
                                                  else {
                                                    iVar10 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_40,DAT_0015e50c/*=tri_hold*/);
                                                    if (iVar10 == 0) {
                                                      uVar7 = 0x8fe1;
                                                      iVar5 = 0;
                                                      local_3c = 0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_40);
                                                      local_40 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar10,1,0);
                                                      if (local_40 == 0) {
                                                        uVar7 = 0x8fe4;
                                                        iVar5 = 0;
                                                        local_3c = 0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar10);
                                                        iVar10 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                                                        if (iVar10 == 0) {
                                                          uVar7 = 0x8fe7;
                                                          iVar5 = 0;
                                                          local_3c = 0;
                                                        }
                                                        else {
                                                          local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar10,
                                                  DAT_0015e50c/*=tri_hold*/);
                                                  if (local_3c == 0) {
                                                    uVar7 = 0x8fe9;
                                                    iVar5 = 0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar10);
                                                    iVar10 = FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,2,0);
                                                    if (iVar10 == 0) {
                                                      uVar7 = 0x8fec;
                                                      iVar5 = 0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                                      local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                                                      if (local_3c == 0) {
                                                        iVar5 = 0;
                                                        uVar7 = 0x8fef;
                                                      }
                                                      else {
                                                        iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015ea7c/*=ded_tkms*/);
                                                        if (iVar5 != 0) {
                                                          FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                                          iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                                (iVar5 + 4),
                                                                               &PyLong_Type);
                                                          if (iVar6 == 0) {
                                                            local_3c = PyNumber_Long(iVar5);
                                                            if (local_3c == 0) {
                                                              uVar7 = 0x8ff4;
                                                              goto LAB_000bfe3c;
                                                            }
                                                          }
                                                          else {
                                                            FUN_00027a8c/*=Py_INCREF*/();
                                                            local_3c = iVar5;
                                                          }
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                          iVar5 = PyList_New(10);
                                                          if (iVar5 == 0) {
                                                            uVar7 = 0x8fff;
                                                          }
                                                          else {
                                                            piVar8 = *(int **)(iVar5 + 0xc);
                                                            piVar8[4] = iVar3;
                                                            *piVar8 = local_34;
                                                            piVar8[5] = iVar4;
                                                            piVar8[1] = local_30;
                                                            piVar8[2] = iVar2;
                                                            piVar8[6] = iVar11;
                                                            piVar8[3] = local_44;
                                                            piVar8[8] = iVar10;
                                                            piVar8[7] = local_40;
                                                            uVar7 = *(undefined4 *)(iVar1 + 4);
                                                            piVar8[9] = local_3c;
                                                            iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar7,&
                                                  PyMethod_Type);
                                                  if ((iVar2 == 0) ||
                                                     (iVar2 = *(int *)(iVar1 + 0xc), iVar2 == 0)) {
                                                    iVar2 = 0;
                                                    iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,iVar5);
                                                  }
                                                  else {
                                                    iVar10 = *(int *)(iVar1 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar10);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                    iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar10,iVar2,iVar5);
                                                    iVar1 = iVar10;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar2);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  if (iVar3 != 0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/);
                                                    if (iVar1 == 0) {
                                                      uVar7 = 0x9038;
                                                      iVar5 = 0;
                                                      iVar10 = 0;
                                                      iVar11 = 0;
                                                      local_40 = 0;
                                                      local_3c = 0;
                                                    }
                                                    else {
                                                      iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e200/*=cmd_start*/);
                                                      if (iVar5 == 0) {
                                                        uVar7 = 0x903a;
                                                        iVar10 = 0;
                                                        iVar11 = 0;
                                                        local_40 = 0;
                                                        local_3c = 0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e014/*=send*/);
                                                        if (iVar1 == 0) {
                                                          uVar7 = 0x903d;
                                                          iVar10 = 0;
                                                          iVar11 = 0;
                                                          local_40 = 0;
                                                          local_3c = 0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                          iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/)
                                                          ;
                                                          if (iVar5 == 0) {
                                                            uVar7 = 0x9040;
                                                            iVar10 = 0;
                                                            iVar11 = 0;
                                                            local_40 = 0;
                                                            local_3c = 0;
                                                          }
                                                          else {
                                                            local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,
                                                  DAT_0015e048/*=oid*/);
                                                  if (local_3c == 0) {
                                                    uVar7 = 0x9042;
                                                    iVar10 = 0;
                                                    iVar11 = 0;
                                                    local_40 = 0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                    iVar10 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/);
                                                    if (iVar10 == 0) {
                                                      uVar7 = 0x9045;
                                                      iVar5 = 0;
                                                      iVar11 = 0;
                                                      local_40 = 0;
                                                    }
                                                    else {
                                                      local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar10,DAT_0015dcfc/*=mcu*/);
                                                      if (local_40 == 0) {
                                                        uVar7 = 0x9047;
                                                        iVar5 = 0;
                                                        iVar11 = 0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar10);
                                                        iVar10 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_40,DAT_0015ea84/*=seconds_to_clock*/)
                                                        ;
                                                        if (iVar10 == 0) {
                                                          uVar7 = 0x904a;
                                                          iVar5 = 0;
                                                          iVar11 = 0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(local_40);
                                                          local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015e050/*=step*/);
                                                  if (local_40 == 0) {
                                                    iVar5 = 0;
                                                    uVar7 = 0x904d;
                                                    iVar11 = 0;
                                                  }
                                                  else {
                                                    iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_40,DAT_0015e150/*=acq_tkms*/);
                                                    if (iVar11 == 0) {
                                                      uVar7 = 0x904f;
                                                      iVar5 = 0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_40);
                                                      iVar2 = FUN_000abbb0(0,iVar11,DAT_0015db80);
                                                      if (iVar2 == 0) {
                                                        uVar7 = 0x9052;
                                                        iVar5 = 0;
                                                        local_40 = 0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar11);
                                                        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                              (iVar10 + 4),
                                                                             &PyMethod_Type);
                                                        if ((iVar3 == 0) ||
                                                           (iVar3 = *(int *)(iVar10 + 0xc),
                                                           iVar3 == 0)) {
                                                          iVar3 = 0;
                                                          iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar10,iVar2);
                                                        }
                                                        else {
                                                          iVar4 = *(int *)(iVar10 + 8);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar10);
                                                          iVar5 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar4,iVar3,iVar2);
                                                          iVar10 = iVar4;
                                                        }
                                                        FUN_00027104/*=Py_XDECREF*/(iVar3);
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                        if (iVar5 == 0) {
                                                          uVar7 = 0x9062;
                                                          iVar11 = 0;
                                                          local_40 = 0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar10);
                                                          iVar2 = PyList_New(2);
                                                          if (iVar2 == 0) {
                                                            uVar7 = 0x9065;
                                                            iVar10 = 0;
                                                            iVar11 = 0;
                                                            local_40 = 0;
                                                          }
                                                          else {
                                                            piVar8 = *(int **)(iVar2 + 0xc);
                                                            *piVar8 = local_3c;
                                                            piVar8[1] = iVar5;
                                                            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                                  (iVar1 + 4),
                                                                                 &PyMethod_Type);
                                                            if ((iVar3 == 0) ||
                                                               (iVar3 = *(int *)(iVar1 + 0xc),
                                                               iVar3 == 0)) {
                                                              iVar3 = 0;
                                                              iVar10 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,iVar2);
                                                            }
                                                            else {
                                                              iVar4 = *(int *)(iVar1 + 8);
                                                              FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                              FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                              iVar10 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar4,iVar3,
                                                                                    iVar2);
                                                              iVar1 = iVar4;
                                                            }
                                                            FUN_00027104/*=Py_XDECREF*/(iVar3);
                                                            FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                            if (iVar10 != 0) {
                                                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                              FUN_00026bb0/*=Py_DECREF*/(iVar10);
                                                              FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                                              return &_Py_NoneStruct;
                                                            }
                                                            uVar7 = 0x907a;
                                                            iVar5 = 0;
                                                            iVar10 = 0;
                                                            iVar11 = 0;
                                                            local_40 = 0;
                                                            local_3c = 0;
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  local_30 = 0;
                                                  uVar9 = 0x3d9;
                                                  iVar2 = local_30;
                                                  iVar3 = local_30;
                                                  iVar4 = local_30;
                                                  local_44 = local_30;
                                                  local_34 = local_30;
                                                  goto LAB_000bf968;
                                                  }
                                                  uVar7 = 0x902c;
                                                  iVar2 = 0;
                                                  iVar3 = 0;
                                                  iVar10 = 0;
                                                  iVar4 = 0;
                                                  iVar11 = 0;
                                                  local_44 = 0;
                                                  local_40 = 0;
                                                  local_3c = 0;
                                                  local_34 = 0;
                                                  local_30 = 0;
                                                  }
                                                  goto LAB_000bfac0;
                                                  }
                                                  uVar7 = 0x8ff1;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
LAB_000bfe3c:
                                                  uVar9 = 0x3d8;
                                                  goto LAB_000bf968;
                                                  }
                                                  uVar7 = 0x8fc9;
                                                  }
                                                  }
                                                  }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
LAB_000bfd08:
                                      local_3c = 0;
                                      uVar9 = 0x3d7;
                                      iVar5 = local_3c;
                                      iVar10 = local_3c;
                                      local_40 = local_3c;
                                      goto LAB_000bf968;
                                    }
                                    uVar7 = 0x8f9d;
                                    iVar4 = 0;
                                    local_44 = 0;
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
                local_3c = 0;
                uVar9 = 0x3d6;
                iVar5 = local_3c;
                iVar10 = local_3c;
                iVar11 = local_3c;
                local_40 = local_3c;
                goto LAB_000bf968;
              }
              uVar7 = 0x8f6b;
              iVar3 = 0;
              iVar10 = 0;
              iVar4 = 0;
              iVar11 = 0;
              local_44 = 0;
              local_40 = 0;
              local_3c = 0;
              local_34 = 0;
              local_30 = 0;
            }
          }
LAB_000bfac0:
          uVar9 = 0x3d5;
          iVar5 = 0;
          goto LAB_000bf968;
        }
        uVar7 = 0x8f5a;
      }
      iVar5 = 0;
      uVar9 = 0x3d4;
      iVar2 = iVar5;
      iVar3 = iVar5;
      iVar10 = iVar5;
      iVar4 = iVar5;
      iVar11 = iVar5;
      local_44 = iVar5;
      local_40 = iVar5;
      local_3c = iVar5;
      local_34 = iVar5;
      local_30 = iVar5;
      goto LAB_000bf968;
    }
    uVar7 = 0x8f40;
  }
  iVar5 = 0;
  uVar9 = 0x3d3;
  iVar2 = iVar5;
  iVar3 = iVar5;
  iVar10 = iVar5;
  iVar4 = iVar5;
  iVar11 = iVar5;
  local_44 = iVar5;
  local_40 = iVar5;
  local_3c = iVar5;
  local_34 = iVar5;
  local_30 = iVar5;
LAB_000bf968:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(local_34);
  FUN_00027104/*=Py_XDECREF*/(local_30);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(local_44);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar11);
  FUN_00027104/*=Py_XDECREF*/(local_40);
  FUN_00027104/*=Py_XDECREF*/(iVar10);
  FUN_00027104/*=Py_XDECREF*/(local_3c);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.probe_prepare",uVar7,uVar9,
               "klippy/extras/prtouch_v3_wrapper.py");
  return (undefined *)0x0;
}

