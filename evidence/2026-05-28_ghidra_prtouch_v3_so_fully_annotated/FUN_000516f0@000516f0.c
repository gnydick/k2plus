/* FUN_000516f0 @ 000516f0 */

int FUN_000516f0(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  undefined4 uVar10;
  code *pcVar11;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  code *local_54;
  code *local_50;
  int local_38;
  int local_34;
  int local_30 [3];
  
  local_38 = 0;
  FUN_00027a8c/*=Py_INCREF*/(param_2);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e2cc && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e2c8
     ) {
    if (DAT_0015e2d0 == 0) {
      iVar2 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar2 = DAT_0015e2d0;
    }
  }
  else {
    iVar2 = FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e2c8);
  }
  local_5c = param_2;
  if (iVar2 == 0) {
    uVar10 = 0x124a2;
    iVar5 = 0;
    iVar3 = 0;
    iVar1 = 0;
    local_60 = 0;
  }
  else {
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e274/*=array*/);
    if (iVar1 == 0) {
      uVar10 = 0x124a4;
      iVar5 = 0;
      iVar3 = 0;
      local_60 = 0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = PyTuple_New(1);
      if (iVar2 == 0) {
        uVar10 = 0x124a7;
        iVar5 = 0;
        iVar3 = 0;
        local_60 = 0;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(param_1);
        *(undefined4 *)(iVar2 + 0xc) = param_1;
        iVar3 = PyDict_New();
        if (iVar3 == 0) {
          uVar10 = 0x124ac;
          iVar5 = 0;
          local_60 = 0;
        }
        else {
          if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e2dc &&
              *(int *)(DAT_0015da8c + 0x10) == DAT_0015e2d8) {
            if (DAT_0015e2e0 == 0) {
              iVar5 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
            }
            else {
              FUN_00027a8c/*=Py_INCREF*/();
              iVar5 = DAT_0015e2e0;
            }
          }
          else {
            iVar5 = FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e2d8,&DAT_0015e2e0);
          }
          if (iVar5 == 0) {
            uVar10 = 0x124ae;
            local_60 = 0;
          }
          else {
            iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e2e4/*=float64*/);
            if (iVar4 == 0) {
              uVar10 = 0x124b0;
              local_60 = iVar4;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(iVar5);
              iVar5 = PyDict_SetItem(iVar3,DAT_0015e2e8/*=dtype*/,iVar4);
              if (iVar5 < 0) {
                uVar10 = 0x124b3;
                local_6c = 0;
                local_7c = 0x813;
                local_70 = 0;
                local_78 = 0;
                local_68 = 0;
                local_64 = 0;
                local_74 = 0;
                local_60 = 0;
                iVar5 = 0;
                iVar9 = 0;
                piVar8 = (int *)0;
                goto LAB_00052394;
              }
              FUN_00026bb0/*=Py_DECREF*/(iVar4);
              local_60 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,iVar2,iVar3);
              if (local_60 != 0) {
                FUN_00026bb0/*=Py_DECREF*/(iVar1);
                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e2f4 &&
                    *(int *)(DAT_0015da8c + 0x10) == DAT_0015e2f0) {
                  if (DAT_0015e2f8 == 0) {
                    iVar3 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                  }
                  else {
                    FUN_00027a8c/*=Py_INCREF*/();
                    iVar3 = DAT_0015e2f8;
                  }
                }
                else {
                  iVar3 = FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015e2f0,&DAT_0015e2f8);
                }
                if (iVar3 == 0) {
                  uVar10 = 0x124c4;
                  iVar2 = 0;
                  iVar1 = 0;
                }
                else {
                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e2fc/*=info*/);
                  if (iVar2 == 0) {
                    uVar10 = 0x124c6;
                    iVar1 = 0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
                    iVar5 = iVar2;
                    if (iVar3 == 0) {
                      iVar4 = 0;
                      iVar3 = 0;
                    }
                    else {
                      iVar3 = *(int *)(iVar2 + 0xc);
                      if (iVar3 == 0) {
                        iVar4 = 0;
                      }
                      else {
                        iVar5 = *(int *)(iVar2 + 8);
                        FUN_00027a8c/*=Py_INCREF*/(iVar3);
                        FUN_00027a8c/*=Py_INCREF*/(iVar5);
                        iVar4 = 1;
                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      }
                    }
                    iVar9 = iVar4 + 2;
                    uVar10 = *(undefined4 *)(iVar5 + 4);
                    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
                    iVar2 = iVar5;
                    if (iVar1 == 0) {
                      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyCFunction_Type);
                      if (((iVar1 == 0) &&
                          (iVar1 = PyType_IsSubtype(uVar10,&PyCFunction_Type), iVar1 == 0)) ||
                         ((*(uint *)(*(int *)(iVar5 + 8) + 8) & 0xffffff8d) != 0x80)) {
                        iVar1 = PyTuple_New(iVar9);
                        if (iVar1 == 0) {
                          uVar10 = 0x124e6;
                        }
                        else {
                          iVar4 = iVar1 + iVar4 * 4;
                          if (iVar3 != 0) {
                            *(int *)(iVar1 + 0xc) = iVar3;
                          }
                          FUN_00027a8c/*=Py_INCREF*/(DAT_0015e300/*=[BED_MESH_FALL_COMP] z_matrix = \n%s*/);
                          *(int *)(iVar4 + 0xc) = DAT_0015e300/*=[BED_MESH_FALL_COMP] z_matrix = \n%s*/;
                          FUN_00027a8c/*=Py_INCREF*/(local_60);
                          *(int *)(iVar4 + 0x10) = local_60;
                          local_74 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar5,iVar1,0);
                          if (local_74 != 0) {
                            FUN_00026bb0/*=Py_DECREF*/(iVar1);
                            goto LAB_00051b60;
                          }
                          uVar10 = 0x124f1;
                          iVar3 = 0;
                        }
                      }
                      else {
                        local_30[0] = DAT_0015e300/*=[BED_MESH_FALL_COMP] z_matrix = \n%s*/;
                        local_34 = iVar3;
                        local_30[1] = local_60;
                        local_74 = FUN_000260b8(iVar5,local_30 + -iVar4,iVar9);
                        if (local_74 != 0) goto LAB_00051b58;
                        uVar10 = 0x124e0;
                        iVar1 = 0;
                      }
                    }
                    else {
                      local_30[0] = DAT_0015e300/*=[BED_MESH_FALL_COMP] z_matrix = \n%s*/;
                      local_34 = iVar3;
                      local_30[1] = local_60;
                      local_74 = FUN_0002e684(iVar5,local_30 + -iVar4,iVar9);
                      if (local_74 != 0) {
LAB_00051b58:
                        FUN_00027104/*=Py_XDECREF*/(iVar3);
LAB_00051b60:
                        FUN_00026bb0/*=Py_DECREF*/(iVar5);
                        FUN_00026bb0/*=Py_DECREF*/(local_74);
                        if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e30c &&
                            *(int *)(DAT_0015da8c + 0x10) == DAT_0015e308) {
                          if (DAT_0015e310 == 0) {
                            iVar2 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
                          }
                          else {
                            FUN_00027a8c/*=Py_INCREF*/();
                            iVar2 = DAT_0015e310;
                          }
                        }
                        else {
                          iVar2 = FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e308);
                        }
                        if (iVar2 == 0) {
                          uVar10 = 0x124ff;
                          iVar5 = 0;
                          iVar3 = 0;
                          iVar1 = 0;
                          local_64 = 0;
                        }
                        else {
                          iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e314/*=rot90*/);
                          if (iVar1 == 0) {
                            uVar10 = 0x12501;
                            iVar5 = 0;
                            iVar3 = 0;
                            local_64 = 0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(iVar2);
                            iVar2 = PyTuple_New(1);
                            if (iVar2 == 0) {
                              uVar10 = 0x12504;
                              iVar5 = 0;
                              iVar3 = 0;
                              local_64 = 0;
                            }
                            else {
                              FUN_00027a8c/*=Py_INCREF*/(local_60);
                              *(int *)(iVar2 + 0xc) = local_60;
                              iVar3 = PyDict_New();
                              if (iVar3 == 0) {
                                uVar10 = 0x12509;
                                iVar5 = 0;
                                local_64 = 0;
                              }
                              else {
                                iVar5 = PyDict_SetItem(iVar3,DAT_0015e318/*=k*/,DAT_0015ccc4);
                                if (iVar5 < 0) {
                                  uVar10 = 0x1250b;
                                  iVar5 = 0;
                                  local_6c = 0;
                                  local_7c = 0x816;
                                  local_70 = 0;
                                  local_78 = 0;
                                  local_68 = 0;
                                  local_64 = 0;
                                  local_74 = 0;
                                  iVar9 = iVar5;
                                  iVar4 = iVar5;
                                  piVar8 = (int *)0;
                                  goto LAB_00052394;
                                }
                                iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,iVar2,iVar3);
                                if (iVar5 == 0) {
                                  uVar10 = 0x1250c;
                                  local_64 = 0;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e31c/*=astype*/);
                                  if (iVar3 == 0) {
                                    uVar10 = 0x12511;
                                    iVar2 = 0;
                                    iVar1 = 0;
                                    local_64 = 0;
                                  }
                                  else {
                                    FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e324 &&
                                        *(int *)(DAT_0015da8c + 0x10) == DAT_0015e320) {
                                      if (DAT_0015e328 == 0) {
                                        iVar5 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
                                      }
                                      else {
                                        FUN_00027a8c/*=Py_INCREF*/();
                                        iVar5 = DAT_0015e328;
                                      }
                                    }
                                    else {
                                      iVar5 = FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e320,&DAT_0015e328)
                                      ;
                                    }
                                    if (iVar5 == 0) {
                                      uVar10 = 0x12514;
                                      iVar2 = 0;
                                      iVar1 = 0;
                                      local_64 = 0;
                                    }
                                    else {
                                      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e2e4/*=float64*/);
                                      if (iVar2 == 0) {
                                        uVar10 = 0x12516;
                                        iVar2 = 0;
                                        iVar1 = 0;
                                        local_64 = 0;
                                      }
                                      else {
                                        FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                        iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),
                                                             &PyMethod_Type);
                                        if ((iVar5 == 0) ||
                                           (iVar5 = *(int *)(iVar3 + 0xc), iVar5 == 0)) {
                                          iVar5 = 0;
                                          local_74 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar3,iVar2);
                                        }
                                        else {
                                          iVar1 = *(int *)(iVar3 + 8);
                                          FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                          FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                          local_74 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar1,iVar5,iVar2);
                                          iVar3 = iVar1;
                                        }
                                        FUN_00027104/*=Py_XDECREF*/(iVar5);
                                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                        if (local_74 != 0) {
                                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                          if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e334 &&
                                              *(int *)(DAT_0015da8c + 0x10) == DAT_0015e330) {
                                            if (DAT_0015e338 == 0) {
                                              iVar3 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                                            }
                                            else {
                                              FUN_00027a8c/*=Py_INCREF*/();
                                              iVar3 = DAT_0015e338;
                                            }
                                          }
                                          else {
                                            iVar3 = FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015e330,
                                                                 &DAT_0015e338);
                                          }
                                          if (iVar3 == 0) {
                                            uVar10 = 0x12533;
                                            iVar2 = 0;
                                            iVar5 = 0;
                                          }
                                          else {
                                            iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e2fc/*=info*/);
                                            if (iVar2 == 0) {
                                              uVar10 = 0x12535;
                                              iVar5 = 0;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                              iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),
                                                                   &PyMethod_Type);
                                              iVar1 = iVar2;
                                              if (iVar5 == 0) {
                                                iVar3 = 0;
                                                iVar4 = 0;
                                              }
                                              else {
                                                iVar3 = *(int *)(iVar2 + 0xc);
                                                if (iVar3 == 0) {
                                                  iVar4 = 0;
                                                }
                                                else {
                                                  iVar1 = *(int *)(iVar2 + 8);
                                                  iVar4 = 1;
                                                  FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                  FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                }
                                              }
                                              uVar10 = *(undefined4 *)(iVar1 + 4);
                                              iVar9 = iVar4 + 2;
                                              iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
                                              iVar2 = iVar1;
                                              if (iVar5 == 0) {
                                                iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyCFunction_Type);
                                                if (((iVar5 == 0) &&
                                                    (iVar5 = PyType_IsSubtype(uVar10,&
                                                  PyCFunction_Type), iVar5 == 0)) ||
                                                  ((*(uint *)(*(int *)(iVar1 + 8) + 8) & 0xffffff8d)
                                                   != 0x80)) {
                                                  iVar5 = PyTuple_New(iVar9);
                                                  if (iVar5 == 0) {
                                                    uVar10 = 0x12555;
                                                  }
                                                  else {
                                                    iVar4 = iVar5 + iVar4 * 4;
                                                    if (iVar3 != 0) {
                                                      *(int *)(iVar5 + 0xc) = iVar3;
                                                    }
                                                    FUN_00027a8c/*=Py_INCREF*/(DAT_0015e33c/*=[BED_MESH_FALL_COMP] rotated_matrix = \n%s*/);
                                                    *(int *)(iVar4 + 0xc) = DAT_0015e33c/*=[BED_MESH_FALL_COMP] rotated_matrix = \n%s*/;
                                                    FUN_00027a8c/*=Py_INCREF*/(local_74);
                                                    *(int *)(iVar4 + 0x10) = local_74;
                                                    iVar4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,iVar5,0);
                                                    if (iVar4 != 0) {
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                      goto LAB_00052034;
                                                    }
                                                    uVar10 = 0x12560;
                                                    iVar3 = 0;
                                                  }
                                                }
                                                else {
                                                  local_30[0] = DAT_0015e33c/*=[BED_MESH_FALL_COMP] rotated_matrix = \n%s*/;
                                                  local_30[1] = local_74;
                                                  local_34 = iVar3;
                                                  iVar4 = FUN_000260b8(iVar1,local_30 + -iVar4,iVar9
                                                                      );
                                                  if (iVar4 != 0) goto LAB_0005202c;
                                                  uVar10 = 0x1254f;
                                                  iVar5 = 0;
                                                }
                                              }
                                              else {
                                                local_30[0] = DAT_0015e33c/*=[BED_MESH_FALL_COMP] rotated_matrix = \n%s*/;
                                                local_30[1] = local_74;
                                                local_34 = iVar3;
                                                iVar4 = FUN_0002e684(iVar1,local_30 + -iVar4,iVar9);
                                                if (iVar4 != 0) {
LAB_0005202c:
                                                  FUN_00027104/*=Py_XDECREF*/(iVar3);
LAB_00052034:
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e344
                                                      && *(int *)(DAT_0015da8c + 0x10) ==
                                                         DAT_0015e340) {
                                                    if (DAT_0015e348 == 0) {
                                                      iVar2 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                                                    }
                                                    else {
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      iVar2 = DAT_0015e348;
                                                    }
                                                  }
                                                  else {
                                                    iVar2 = FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015e340,
                                                                         &DAT_0015e348);
                                                  }
                                                  if (iVar2 == 0) {
                                                    uVar10 = 0x1256e;
                                                    iVar5 = 0;
                                                    iVar3 = 0;
                                                  }
                                                  else {
                                                    iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e2fc/*=info*/);
                                                    if (iVar5 == 0) {
                                                      uVar10 = 0x12570;
                                                      iVar3 = 0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (iVar5 + 4),
                                                                           &PyMethod_Type);
                                                      iVar1 = iVar5;
                                                      if (iVar2 == 0) {
                                                        iVar2 = 0;
                                                        iVar4 = 0;
                                                      }
                                                      else {
                                                        iVar2 = *(int *)(iVar5 + 0xc);
                                                        if (iVar2 == 0) {
                                                          iVar4 = 0;
                                                        }
                                                        else {
                                                          iVar1 = *(int *)(iVar5 + 8);
                                                          iVar4 = 1;
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                        }
                                                      }
                                                      uVar10 = *(undefined4 *)(iVar1 + 4);
                                                      iVar9 = iVar4 + 2;
                                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
                                                      iVar5 = iVar1;
                                                      if (iVar3 == 0) {
                                                        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&
                                                  PyCFunction_Type);
                                                  if (((iVar3 == 0) &&
                                                      (iVar3 = PyType_IsSubtype(uVar10,&
                                                  PyCFunction_Type), iVar3 == 0)) ||
                                                  ((*(uint *)(*(int *)(iVar1 + 8) + 8) & 0xffffff8d)
                                                   != 0x80)) {
                                                    iVar3 = PyTuple_New(iVar9);
                                                    if (iVar3 == 0) {
                                                      uVar10 = 0x12590;
                                                    }
                                                    else {
                                                      iVar4 = iVar3 + iVar4 * 4;
                                                      if (iVar2 != 0) {
                                                        *(int *)(iVar3 + 0xc) = iVar2;
                                                      }
                                                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015e34c/*=[BED_MESH_FALL_COMP] comp_value = %s*/);
                                                      *(int *)(iVar4 + 0xc) = DAT_0015e34c/*=[BED_MESH_FALL_COMP] comp_value = %s*/;
                                                      FUN_00027a8c/*=Py_INCREF*/(param_2);
                                                      *(int *)(iVar4 + 0x10) = param_2;
                                                      iVar4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,iVar3,0);
                                                      if (iVar4 != 0) {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                        goto LAB_000522d4;
                                                      }
                                                      uVar10 = 0x1259b;
                                                      iVar2 = 0;
                                                    }
                                                  }
                                                  else {
                                                    local_30[0] = DAT_0015e34c/*=[BED_MESH_FALL_COMP] comp_value = %s*/;
                                                    local_34 = iVar2;
                                                    local_30[1] = param_2;
                                                    iVar4 = FUN_000260b8(iVar1,local_30 + -iVar4,
                                                                         iVar9);
                                                    if (iVar4 != 0) goto LAB_000522cc;
                                                    uVar10 = 0x1258a;
                                                    iVar3 = 0;
                                                  }
                                                  }
                                                  else {
                                                    local_30[0] = DAT_0015e34c/*=[BED_MESH_FALL_COMP] comp_value = %s*/;
                                                    local_34 = iVar2;
                                                    local_30[1] = param_2;
                                                    iVar4 = FUN_0002e684(iVar1,local_30 + -iVar4,
                                                                         iVar9);
                                                    if (iVar4 != 0) {
LAB_000522cc:
                                                      FUN_00027104/*=Py_XDECREF*/(iVar2);
LAB_000522d4:
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                      iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_74,DAT_0015e350/*=shape*/);
                                                      if (iVar4 == 0) {
                                                        uVar10 = 0x125a9;
                                                        iVar2 = 0;
                                                      }
                                                      else {
                                                        uVar10 = *(undefined4 *)(iVar4 + 4);
                                                        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyTuple_Type);
                                                        if ((iVar2 != 0) ||
                                                           (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyList_Type
                                                                                ), iVar5 != 0)) {
                                                          iVar5 = *(int *)(iVar4 + 8);
                                                          if (iVar5 != 2) {
                                                            if (iVar5 < 3) {
                                                              if (-1 < iVar5) {
                                                                FUN_0002662c();
                                                              }
                                                            }
                                                            else {
                                                              FUN_000265fc(2);
                                                            }
                                                            uVar10 = 0x125b1;
                                                            piVar8 = (int *)0x0;
                                                            local_64 = 0;
                                                            iVar2 = 0;
LAB_0005237c:
                                                            iVar9 = 0;
                                                            local_7c = 0x819;
                                                            iVar5 = (int)piVar8;
                                                            iVar3 = local_64;
                                                            iVar1 = iVar9;
                                                            piVar8 = (int *)iVar9;
                                                            local_78 = iVar9;
                                                            local_70 = iVar9;
                                                            local_6c = iVar9;
                                                            local_68 = iVar9;
                                                            local_64 = iVar9;
                                                            goto LAB_00052394;
                                                          }
                                                          piVar8 = *(int **)(iVar4 + 0xc);
                                                          if (iVar2 == 0) {
                                                            local_64 = piVar8[1];
                                                            piVar8 = (int *)*piVar8;
                                                          }
                                                          else {
                                                            local_64 = *(int *)(iVar4 + 0x10);
                                                          }
                                                          FUN_00027a8c/*=Py_INCREF*/(piVar8);
                                                          FUN_00027a8c/*=Py_INCREF*/(local_64);
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
LAB_00052574:
                                                          iVar4 = FUN_0002a26c(piVar8,DAT_0015ccc4,1
                                                                               ,0);
                                                          if (iVar4 == 0) {
                                                            uVar10 = 0x125e5;
                                                            iVar3 = 0;
                                                            local_68 = 0;
                                                          }
                                                          else {
                                                            iVar3 = FUN_0002a26c(local_64,
                                                  DAT_0015ccc4,1,0);
                                                  if (iVar3 == 0) {
                                                    uVar10 = 0x125e7;
                                                    local_68 = 0;
                                                  }
                                                  else {
                                                    local_68 = PyNumber_Add(iVar4,iVar3);
                                                    if (local_68 != 0) {
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                      iVar2 = FUN_0002a030(local_68,DAT_0015ccc4,1,0
                                                                          );
                                                      if (iVar2 == 0) {
                                                        local_7c = 0x81b;
                                                        uVar10 = 0x125f7;
                                                        iVar2 = 0;
                                                        iVar5 = 0;
                                                        iVar3 = 0;
                                                        iVar9 = 0;
                                                        iVar4 = 0;
                                                        iVar1 = 0;
                                                        local_78 = 0;
                                                        local_70 = 0;
                                                        local_6c = 0;
                                                        goto LAB_00052394;
                                                      }
                                                      local_38 = iVar2;
                                                      iVar2 = PyObject_Size(param_2);
                                                      if (iVar2 == -1) {
                                                        uVar10 = 0x12603;
                                                        iVar4 = 0;
                                                        iVar5 = 0;
                                                        local_7c = 0x81e;
LAB_00053a6c:
                                                        iVar3 = 0;
LAB_00053adc:
                                                        iVar2 = 0;
                                                        iVar9 = iVar2;
                                                        iVar1 = iVar2;
                                                        local_78 = iVar2;
                                                        local_70 = iVar2;
                                                        local_6c = iVar2;
                                                      }
                                                      else {
                                                        iVar5 = PyLong_FromSsize_t();
                                                        if (iVar5 == 0) {
                                                          uVar10 = 0x12604;
                                                          iVar2 = 0;
                                                        }
                                                        else {
                                                          iVar3 = PyObject_RichCompare
                                                                            (iVar5,local_38,0);
                                                          if (iVar3 != 0) {
                                                            FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                            iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar3);
                                                            if (-1 < iVar2) {
                                                              FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                              if (iVar2 == 0) {
                                                                local_78 = FUN_0002a7b4(param_2,0,0,
                                                                                        0,&local_38,
                                                                                        0,0,0);
                                                                if (local_78 == 0) {
                                                                  uVar10 = 0x1263f;
                                                                  iVar5 = 0;
                                                                  local_6c = 0;
                                                                  local_70 = 0;
                                                                  iVar2 = 0;
                                                                  local_7c = 0x821;
                                                                  iVar3 = iVar5;
                                                                  iVar9 = iVar5;
                                                                  iVar4 = 0;
                                                                  iVar1 = 0;
                                                                  local_78 = 0;
                                                                  goto LAB_00052394;
                                                                }
LAB_0005271c:
                                                                iVar7 = local_78;
                                                                FUN_00026bb0/*=Py_DECREF*/(param_2);
                                                                local_5c = local_78;
                                                                iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,
                                                                                     piVar8);
                                                                iVar5 = iVar4;
                                                                if (iVar4 == 0) {
                                                                  uVar10 = 0x1264d;
                                                                  local_78 = 0;
                                                                  local_70 = 0;
                                                                  local_6c = 0;
                                                                }
                                                                else {
                                                                  uVar10 = *(undefined4 *)
                                                                            (iVar4 + 4);
                                                                  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&
                                                  PyList_Type);
                                                  if ((iVar2 != 0) ||
                                                     (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyTuple_Type),
                                                     iVar2 != 0)) {
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                                    local_58 = 0;
                                                    local_54 = (code *)0x0;
LAB_00052794:
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                    local_6c = 0;
                                                    local_70 = 0;
                                                    local_78 = 0;
LAB_000527bc:
                                                    if (local_54 == (code *)0x0) {
                                                      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (iVar5 + 4),&PyList_Type
                                                                          );
                                                      if (iVar2 == 0) {
                                                        if (local_58 < *(int *)(iVar5 + 8)) {
                                                          local_7c = *(int *)(iVar5 + local_58 * 4 +
                                                                             0xc);
                                                          goto LAB_000527f4;
                                                        }
                                                      }
                                                      else if (local_58 < *(int *)(iVar5 + 8)) {
                                                        local_7c = *(int *)(*(int *)(iVar5 + 0xc) +
                                                                           local_58 * 4);
LAB_000527f4:
                                                        FUN_00027a8c/*=Py_INCREF*/(local_7c);
                                                        local_58 = local_58 + 1;
                                                        goto LAB_0005280c;
                                                      }
                                                    }
                                                    else {
                                                      local_7c = (*local_54)(iVar5);
                                                      if (local_7c != 0) {
LAB_0005280c:
                                                        FUN_00027104/*=Py_XDECREF*/(local_78);
                                                        iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,local_64);
                                                        iVar3 = iVar4;
                                                        if (iVar4 == 0) {
                                                          uVar10 = 0x12681;
                                                          goto LAB_00053c68;
                                                        }
                                                        uVar10 = *(undefined4 *)(iVar4 + 4);
                                                        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyList_Type);
                                                        if ((iVar2 != 0) ||
                                                           (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&
                                                  PyTuple_Type), iVar2 != 0)) {
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                                    local_78 = 0;
                                                    local_50 = (code *)0x0;
LAB_00052870:
                                                    do {
                                                      iVar2 = local_70;
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                      if (local_50 == (code *)0x0) {
                                                        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                              (iVar3 + 4),
                                                                             &PyList_Type);
                                                        if (iVar1 == 0) {
                                                          if (*(int *)(iVar3 + 8) <= local_78)
                                                          goto LAB_00052d48;
                                                          iVar1 = *(int *)(iVar3 + local_78 * 4 +
                                                                          0xc);
                                                        }
                                                        else {
                                                          if (*(int *)(iVar3 + 8) <= local_78)
                                                          goto LAB_00052d48;
                                                          iVar1 = *(int *)(*(int *)(iVar3 + 0xc) +
                                                                          local_78 * 4);
                                                        }
                                                        FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                        local_78 = local_78 + 1;
                                                      }
                                                      else {
                                                        iVar1 = (*local_50)(iVar3);
                                                        if (iVar1 == 0) goto code_r0x00052d20;
                                                      }
                                                      local_70 = iVar1;
                                                      FUN_00027104/*=Py_XDECREF*/(iVar2);
                                                      iVar1 = PyNumber_Add(local_7c,local_70);
                                                      if (iVar1 == 0) {
                                                        local_78 = local_7c;
                                                        uVar10 = 0x126b5;
                                                        local_7c = 0x824;
                                                        iVar2 = 0;
                                                        iVar9 = 0;
                                                        iVar4 = 0;
                                                        iVar1 = 0;
                                                        goto LAB_00052394;
                                                      }
                                                      FUN_00027104/*=Py_XDECREF*/(local_6c);
                                                      iVar4 = PyTuple_New(2);
                                                      local_6c = iVar1;
                                                      if (iVar4 == 0) {
                                                        uVar10 = 0x126c1;
                                                        iVar2 = 0;
                                                        iVar9 = 0;
                                                        iVar1 = 0;
LAB_00053d1c:
                                                        local_78 = local_7c;
                                                        local_7c = 0x825;
                                                        goto LAB_00052394;
                                                      }
                                                      FUN_00027a8c/*=Py_INCREF*/(local_7c);
                                                      *(int *)(iVar4 + 0xc) = local_7c;
                                                      FUN_00027a8c/*=Py_INCREF*/(local_70);
                                                      *(int *)(iVar4 + 0x10) = local_70;
                                                      iVar2 = FUN_0002e468(local_74,iVar4);
                                                      if (iVar2 == 0) {
                                                        uVar10 = 0x126c9;
                                                        iVar9 = 0;
                                                        iVar1 = 0;
                                                        goto LAB_00053d1c;
                                                      }
                                                      iVar1 = FUN_0002e468(iVar7,iVar1);
                                                      iVar9 = iVar1;
                                                      if (iVar1 == 0) {
                                                        uVar10 = 0x126cb;
                                                        goto LAB_00053d1c;
                                                      }
                                                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (iVar1 + 4),
                                                                           &PyFloat_Type);
                                                      if (iVar6 == 0) {
                                                        iVar9 = PyNumber_Float(iVar1);
                                                        if (iVar9 == 0) {
                                                          uVar10 = 0x126cd;
                                                          goto LAB_00053d1c;
                                                        }
                                                      }
                                                      else {
                                                        FUN_00027a8c/*=Py_INCREF*/();
                                                      }
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                      iVar1 = PyNumber_InPlaceAdd(iVar2,iVar9);
                                                      if (iVar1 == 0) {
                                                        uVar10 = 0x126d0;
                                                        goto LAB_00053d1c;
                                                      }
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                                      iVar2 = PyObject_SetItem(local_74,iVar4,iVar1)
                                                      ;
                                                      if (iVar2 < 0) {
                                                        local_78 = local_7c;
                                                        uVar10 = 0x126d4;
                                                        local_7c = 0x825;
                                                        goto LAB_00053ca8;
                                                      }
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                    } while( true );
                                                  }
                                                  iVar3 = PyObject_GetIter(iVar4);
                                                  if (iVar3 == 0) {
                                                    uVar10 = 0x12687;
                                                    goto LAB_00053c68;
                                                  }
                                                  local_50 = *(code **)(*(int *)(iVar3 + 4) + 0x70);
                                                  if (local_50 != (code *)0x0) {
                                                    local_78 = -1;
                                                    goto LAB_00052870;
                                                  }
                                                  uVar10 = 0x12689;
                                                  local_78 = local_7c;
                                                  local_7c = 0x823;
                                                  iVar1 = 0;
LAB_00053ca8:
                                                  iVar2 = 0;
                                                  iVar9 = 0;
                                                  goto LAB_00052394;
                                                  }
                                                  iVar2 = PyErr_Occurred();
                                                  if (iVar2 == 0) goto LAB_00052b74;
                                                  iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
                                                  if (iVar2 == 0) {
                                                    uVar10 = 0x12671;
                                                    iVar4 = 0;
                                                    goto LAB_00053bf4;
                                                  }
                                                  PyErr_Clear();
                                                  }
LAB_00052b74:
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e35c
                                                      && *(int *)(DAT_0015da8c + 0x10) ==
                                                         DAT_0015e358) {
                                                    if (DAT_0015e360 == 0) {
                                                      iVar3 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                                                    }
                                                    else {
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      iVar3 = DAT_0015e360;
                                                    }
                                                  }
                                                  else {
                                                    iVar3 = FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015e358)
                                                    ;
                                                  }
                                                  if (iVar3 == 0) {
                                                    uVar10 = 0x126f3;
                                                    iVar4 = 0;
                                                    iVar1 = 0;
                                                  }
                                                  else {
                                                    iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e2fc/*=info*/);
                                                    if (iVar4 == 0) {
                                                      uVar10 = 0x126f5;
                                                      iVar1 = 0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (iVar4 + 4),
                                                                           &PyMethod_Type);
                                                      iVar2 = iVar4;
                                                      if (iVar5 == 0) {
                                                        iVar5 = 0;
                                                        iVar3 = 0;
                                                      }
                                                      else {
                                                        iVar3 = *(int *)(iVar4 + 0xc);
                                                        if (iVar3 == 0) {
                                                          iVar5 = 0;
                                                        }
                                                        else {
                                                          iVar2 = *(int *)(iVar4 + 8);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                          iVar5 = 1;
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                        }
                                                      }
                                                      iVar9 = iVar5 + 2;
                                                      uVar10 = *(undefined4 *)(iVar2 + 4);
                                                      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
                                                      iVar4 = iVar2;
                                                      if (iVar1 == 0) {
                                                        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&
                                                  PyCFunction_Type);
                                                  if (((iVar1 == 0) &&
                                                      (iVar1 = PyType_IsSubtype(uVar10,&
                                                  PyCFunction_Type), iVar1 == 0)) ||
                                                  ((*(uint *)(*(int *)(iVar2 + 8) + 8) & 0xffffff8d)
                                                   != 0x80)) {
                                                    iVar1 = PyTuple_New(iVar9);
                                                    if (iVar1 == 0) {
                                                      uVar10 = 0x12715;
                                                    }
                                                    else {
                                                      if (iVar3 != 0) {
                                                        *(int *)(iVar1 + 0xc) = iVar3;
                                                      }
                                                      iVar5 = iVar1 + iVar5 * 4;
                                                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015e364/*=[BED_MESH_FALL_COMP] after comp rotated_matrix = \n%s*/);
                                                      *(int *)(iVar5 + 0xc) = DAT_0015e364/*=[BED_MESH_FALL_COMP] after comp rotated_matrix = \n%s*/;
                                                      FUN_00027a8c/*=Py_INCREF*/(local_74);
                                                      *(int *)(iVar5 + 0x10) = local_74;
                                                      iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar2,iVar1,0);
                                                      if (iVar5 != 0) {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                        goto LAB_00052eac;
                                                      }
                                                      uVar10 = 0x12720;
                                                      iVar3 = 0;
                                                    }
                                                  }
                                                  else {
                                                    local_30[0] = DAT_0015e364/*=[BED_MESH_FALL_COMP] after comp rotated_matrix = \n%s*/;
                                                    local_30[1] = local_74;
                                                    local_34 = iVar3;
                                                    iVar5 = FUN_000260b8(iVar2,local_30 + -iVar5,
                                                                         iVar9);
                                                    if (iVar5 != 0) goto LAB_00052ea4;
                                                    uVar10 = 0x1270f;
                                                    iVar1 = 0;
                                                  }
                                                  }
                                                  else {
                                                    local_30[0] = DAT_0015e364/*=[BED_MESH_FALL_COMP] after comp rotated_matrix = \n%s*/;
                                                    local_30[1] = local_74;
                                                    local_34 = iVar3;
                                                    iVar5 = FUN_0002e684(iVar2,local_30 + -iVar5,
                                                                         iVar9);
                                                    if (iVar5 != 0) {
LAB_00052ea4:
                                                      FUN_00027104/*=Py_XDECREF*/(iVar3);
LAB_00052eac:
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                      if (*(int *)(DAT_0015da8c + 0x14) ==
                                                          DAT_0015e36c &&
                                                          *(int *)(DAT_0015da8c + 0x10) ==
                                                          DAT_0015e368) {
                                                        if (DAT_0015e370 == 0) {
                                                          iVar5 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
                                                        }
                                                        else {
                                                          FUN_00027a8c/*=Py_INCREF*/();
                                                          iVar5 = DAT_0015e370;
                                                        }
                                                      }
                                                      else {
                                                        iVar5 = FUN_000283f4(DAT_0015dd0c/*=np*/,
                                                                             &DAT_0015e368);
                                                      }
                                                      if (iVar5 == 0) {
                                                        uVar10 = 0x1272e;
                                                        iVar4 = 0;
                                                        iVar1 = 0;
                                                      }
                                                      else {
                                                        iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e314/*=rot90*/);
                                                        if (iVar4 == 0) {
                                                          uVar10 = 0x12730;
                                                          iVar1 = 0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                          iVar5 = PyTuple_New(1);
                                                          if (iVar5 == 0) {
                                                            uVar10 = 0x12733;
                                                            iVar1 = 0;
                                                          }
                                                          else {
                                                            FUN_00027a8c/*=Py_INCREF*/(local_74);
                                                            *(int *)(iVar5 + 0xc) = local_74;
                                                            iVar1 = PyDict_New();
                                                            if (iVar1 == 0) {
                                                              uVar10 = 0x12738;
                                                            }
                                                            else {
                                                              iVar2 = PyDict_SetItem(iVar1,
                                                  DAT_0015e318/*=k*/,DAT_0015d11c);
                                                  if (iVar2 < 0) {
                                                    uVar10 = 0x1273a;
                                                    local_7c = 0x827;
                                                    iVar3 = 0;
                                                    goto LAB_00053ca8;
                                                  }
                                                  iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar4,iVar5,iVar1);
                                                  if (iVar2 != 0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                    FUN_00026bb0/*=Py_DECREF*/(local_74);
                                                    if (*(int *)(DAT_0015da8c + 0x14) ==
                                                        DAT_0015e37c &&
                                                        *(int *)(DAT_0015da8c + 0x10) ==
                                                        DAT_0015e378) {
                                                      if (DAT_0015e380 == 0) {
                                                        iVar1 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                                                      }
                                                      else {
                                                        FUN_00027a8c/*=Py_INCREF*/();
                                                        iVar1 = DAT_0015e380;
                                                      }
                                                    }
                                                    else {
                                                      iVar1 = FUN_000283f4(DAT_0015dcc4/*=logging*/,
                                                                           &DAT_0015e378);
                                                    }
                                                    local_74 = iVar2;
                                                    if (iVar1 == 0) {
                                                      uVar10 = 0x1274a;
                                                      iVar5 = 0;
                                                      iVar4 = 0;
                                                    }
                                                    else {
                                                      iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e2fc/*=info*/);
                                                      if (iVar5 == 0) {
                                                        uVar10 = 0x1274c;
                                                        iVar4 = 0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                              (iVar5 + 4),
                                                                             &PyMethod_Type);
                                                        iVar3 = iVar5;
                                                        if (iVar1 == 0) {
                                                          iVar9 = 0;
                                                          iVar1 = 0;
                                                        }
                                                        else {
                                                          iVar1 = *(int *)(iVar5 + 0xc);
                                                          if (iVar1 == 0) {
                                                            iVar9 = 0;
                                                          }
                                                          else {
                                                            iVar3 = *(int *)(iVar5 + 8);
                                                            FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                            FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                            iVar9 = 1;
                                                            FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                          }
                                                        }
                                                        uVar10 = *(undefined4 *)(iVar3 + 4);
                                                        iVar7 = iVar9 + 2;
                                                        iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type
                                                                            );
                                                        iVar5 = iVar3;
                                                        if (iVar4 == 0) {
                                                          iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&
                                                  PyCFunction_Type);
                                                  if (((iVar4 == 0) &&
                                                      (iVar4 = PyType_IsSubtype(uVar10,&
                                                  PyCFunction_Type), iVar4 == 0)) ||
                                                  ((*(uint *)(*(int *)(iVar3 + 8) + 8) & 0xffffff8d)
                                                   != 0x80)) {
                                                    iVar4 = PyTuple_New(iVar7);
                                                    if (iVar4 == 0) {
                                                      uVar10 = 0x1276c;
                                                    }
                                                    else {
                                                      if (iVar1 != 0) {
                                                        *(int *)(iVar4 + 0xc) = iVar1;
                                                      }
                                                      iVar1 = iVar4 + iVar9 * 4;
                                                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015e384/*=[BED_MESH_FALL_COMP] after comp rotated_matrix 90 = \n%s*/);
                                                      *(int *)(iVar1 + 0xc) = DAT_0015e384/*=[BED_MESH_FALL_COMP] after comp rotated_matrix 90 = \n%s*/;
                                                      FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                      *(int *)(iVar1 + 0x10) = iVar2;
                                                      iVar9 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar3,iVar4,0);
                                                      if (iVar9 != 0) {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                        goto LAB_0005320c;
                                                      }
                                                      uVar10 = 0x12777;
                                                      iVar1 = 0;
                                                    }
                                                  }
                                                  else {
                                                    local_30[0] = DAT_0015e384/*=[BED_MESH_FALL_COMP] after comp rotated_matrix 90 = \n%s*/;
                                                    local_34 = iVar1;
                                                    local_30[1] = iVar2;
                                                    iVar9 = FUN_000260b8(iVar3,local_30 + -iVar9,
                                                                         iVar7);
                                                    if (iVar9 != 0) goto LAB_00053204;
                                                    uVar10 = 0x12766;
                                                    iVar4 = 0;
                                                  }
                                                  }
                                                  else {
                                                    local_30[0] = DAT_0015e384/*=[BED_MESH_FALL_COMP] after comp rotated_matrix 90 = \n%s*/;
                                                    local_34 = iVar1;
                                                    local_30[1] = iVar2;
                                                    iVar9 = FUN_0002e684(iVar3,local_30 + -iVar9,
                                                                         iVar7);
                                                    if (iVar9 != 0) {
LAB_00053204:
                                                      FUN_00027104/*=Py_XDECREF*/(iVar1);
LAB_0005320c:
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                                      FUN_00027104/*=Py_XDECREF*/(0);
                                                      iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e388/*=tolist*/);
                                                      if (iVar5 == 0) {
                                                        uVar10 = 0x12786;
                                                      }
                                                      else {
                                                        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                              (iVar5 + 4),
                                                                             &PyMethod_Type);
                                                        if ((iVar3 == 0) ||
                                                           (iVar3 = *(int *)(iVar5 + 0xc),
                                                           iVar3 == 0)) {
                                                          iVar3 = 0;
                                                          iVar7 = FUN_0004adcc(iVar5);
                                                        }
                                                        else {
                                                          iVar1 = *(int *)(iVar5 + 8);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                          iVar7 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,iVar3);
                                                          iVar5 = iVar1;
                                                        }
                                                        FUN_00027104/*=Py_XDECREF*/(iVar3);
                                                        if (iVar7 != 0) {
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                          goto LAB_000532a4;
                                                        }
                                                        uVar10 = 0x12794;
                                                      }
                                                      iVar2 = 0;
                                                      local_7c = 0x82a;
                                                      iVar3 = iVar2;
                                                      iVar9 = iVar2;
                                                      iVar4 = iVar2;
                                                      iVar1 = iVar2;
                                                      goto LAB_00052394;
                                                    }
                                                    uVar10 = 0x1275e;
                                                    iVar4 = 0;
                                                  }
                                                  }
                                                  }
                                                  iVar2 = 0;
                                                  local_7c = 0x828;
                                                  iVar3 = iVar2;
                                                  iVar9 = iVar2;
                                                  goto LAB_00052394;
                                                  }
                                                  uVar10 = 0x1273b;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  iVar2 = 0;
                                                  local_7c = 0x827;
                                                  iVar3 = iVar2;
                                                  iVar9 = iVar2;
                                                  goto LAB_00052394;
                                                  }
                                                  uVar10 = 0x12707;
                                                  iVar1 = 0;
                                                  }
                                                  }
                                                  }
                                                  iVar2 = 0;
                                                  local_7c = 0x826;
                                                  iVar5 = iVar2;
                                                  iVar9 = iVar2;
                                                  goto LAB_00052394;
                                                  }
                                                  iVar5 = PyObject_GetIter(iVar4);
                                                  if (iVar5 != 0) {
                                                    local_54 = *(code **)(*(int *)(iVar5 + 4) + 0x70
                                                                         );
                                                    if (local_54 != (code *)0x0) {
                                                      local_58 = -1;
                                                      goto LAB_00052794;
                                                    }
                                                    uVar10 = 0x12655;
                                                    local_7c = 0x822;
                                                    goto LAB_00053a6c;
                                                  }
                                                  uVar10 = 0x12653;
                                                  local_78 = 0;
                                                  local_70 = 0;
                                                  local_6c = 0;
                                                  }
LAB_00053bf4:
                                                  iVar2 = 0;
                                                  local_7c = 0x822;
                                                  iVar3 = iVar2;
                                                  iVar9 = iVar2;
                                                  iVar1 = iVar2;
                                                  goto LAB_00052394;
                                                  }
                                                  iVar3 = PySequence_List(param_2);
                                                  if (iVar3 == 0) {
                                                    uVar10 = 0x12613;
                                                    iVar4 = 0;
                                                    iVar5 = 0;
                                                  }
                                                  else {
                                                    iVar2 = PyObject_Size(param_2);
                                                    if (iVar2 == -1) {
                                                      uVar10 = 0x12615;
                                                      local_7c = 0x81f;
                                                      goto LAB_00053acc;
                                                    }
                                                    iVar5 = PyLong_FromSsize_t();
                                                    if (iVar5 == 0) {
                                                      uVar10 = 0x12616;
                                                      iVar4 = 0;
                                                    }
                                                    else {
                                                      iVar4 = PyNumber_Subtract(local_38,iVar5);
                                                      if (iVar4 == 0) {
                                                        uVar10 = 0x12618;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                        iVar5 = PyList_New(1);
                                                        uVar10 = DAT_0015cc98;
                                                        if (iVar5 == 0) {
                                                          uVar10 = 0x1261b;
                                                        }
                                                        else {
                                                          FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                          **(undefined4 **)(iVar5 + 0xc) = uVar10;
                                                          iVar2 = PyNumber_InPlaceMultiply
                                                                            (iVar5,iVar4);
                                                          if (iVar2 == 0) {
                                                            uVar10 = 0x12620;
                                                          }
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                            FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                            local_78 = PyNumber_Add(iVar3,iVar2);
                                                            if (local_78 != 0) {
                                                              FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                              FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                              goto LAB_0005271c;
                                                            }
                                                            uVar10 = 0x12626;
                                                            iVar4 = 0;
                                                            iVar5 = iVar2;
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                  local_6c = 0;
                                                  local_7c = 0x81f;
                                                  iVar2 = local_6c;
                                                  iVar9 = local_6c;
                                                  iVar1 = local_6c;
                                                  local_78 = local_6c;
                                                  local_70 = local_6c;
                                                  goto LAB_00052394;
                                                  }
                                                  uVar10 = 0x12608;
                                                  local_7c = 0x81e;
LAB_00053acc:
                                                  iVar4 = 0;
                                                  iVar5 = 0;
                                                  goto LAB_00053adc;
                                                  }
                                                  uVar10 = 0x12606;
                                                  iVar2 = iVar3;
                                                  }
                                                  local_7c = 0x81e;
                                                  iVar3 = iVar2;
                                                  iVar9 = iVar2;
                                                  iVar4 = iVar2;
                                                  iVar1 = iVar2;
                                                  local_78 = iVar2;
                                                  local_70 = iVar2;
                                                  local_6c = iVar2;
                                                  }
                                                  goto LAB_00052394;
                                                  }
                                                  uVar10 = 0x125e9;
                                                  }
                                                  }
                                                  local_7c = 0x81a;
                                                  iVar2 = local_68;
                                                  iVar5 = local_68;
                                                  iVar9 = local_68;
                                                  iVar1 = local_68;
                                                  local_78 = local_68;
                                                  local_70 = local_68;
                                                  local_6c = local_68;
                                                  goto LAB_00052394;
                                                  }
                                                  iVar2 = PyObject_GetIter(iVar4);
                                                  if (iVar2 != 0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                    pcVar11 = *(code **)(*(int *)(iVar2 + 4) + 0x70)
                                                    ;
                                                    piVar8 = (int *)(*pcVar11)(iVar2);
                                                    uVar10 = 0;
                                                    if (piVar8 != (int *)0x0) {
                                                      local_64 = (*pcVar11)(iVar2);
                                                      if (local_64 != 0) {
                                                        uVar10 = (*pcVar11)(iVar2);
                                                        iVar5 = FUN_00029b70(uVar10,2);
                                                        if (iVar5 < 0) {
                                                          uVar10 = 0x125ce;
                                                          iVar4 = 0;
                                                          goto LAB_0005237c;
                                                        }
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                        goto LAB_00052574;
                                                      }
                                                      uVar10 = 1;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                    iVar2 = FUN_00029ae4();
                                                    if (iVar2 == 0) {
                                                      FUN_0002662c(uVar10);
                                                    }
                                                    iVar2 = 0;
                                                    local_7c = 0x819;
                                                    uVar10 = 0x125d6;
                                                    iVar5 = (int)piVar8;
                                                    iVar3 = iVar2;
                                                    iVar9 = iVar2;
                                                    iVar4 = iVar2;
                                                    iVar1 = iVar2;
                                                    piVar8 = (int *)iVar2;
                                                    local_78 = iVar2;
                                                    local_70 = iVar2;
                                                    local_6c = iVar2;
                                                    local_68 = iVar2;
                                                    local_64 = iVar2;
                                                    goto LAB_00052394;
                                                  }
                                                  uVar10 = 0x125c6;
                                                  }
                                                  local_7c = 0x819;
                                                  iVar5 = iVar2;
                                                  iVar3 = iVar2;
                                                  iVar9 = iVar2;
                                                  iVar1 = iVar2;
                                                  piVar8 = (int *)iVar2;
                                                  local_78 = iVar2;
                                                  local_70 = iVar2;
                                                  local_6c = iVar2;
                                                  local_68 = iVar2;
                                                  local_64 = iVar2;
                                                  goto LAB_00052394;
                                                  }
                                                  uVar10 = 0x12582;
                                                  iVar3 = 0;
                                                  }
                                                  }
                                                  }
                                                  local_64 = 0;
                                                  local_7c = 0x818;
                                                  iVar9 = local_64;
                                                  iVar4 = local_64;
                                                  iVar1 = local_64;
                                                  piVar8 = (int *)local_64;
                                                  local_78 = local_64;
                                                  local_70 = local_64;
                                                  local_6c = local_64;
                                                  local_68 = local_64;
                                                  goto LAB_00052394;
                                                }
                                                uVar10 = 0x12547;
                                                iVar5 = 0;
                                              }
                                            }
                                          }
                                          local_64 = 0;
                                          local_7c = 0x817;
                                          iVar9 = local_64;
                                          iVar4 = local_64;
                                          iVar1 = local_64;
                                          piVar8 = (int *)local_64;
                                          local_78 = local_64;
                                          local_70 = local_64;
                                          local_6c = local_64;
                                          local_68 = local_64;
                                          goto LAB_00052394;
                                        }
                                        local_64 = local_74;
                                        uVar10 = 0x12526;
                                        iVar2 = 0;
                                        iVar5 = 0;
                                        iVar1 = 0;
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                        local_7c = 0x816;
                        iVar9 = local_64;
                        iVar4 = local_64;
                        piVar8 = (int *)local_64;
                        local_78 = local_64;
                        local_74 = local_64;
                        local_70 = local_64;
                        local_6c = local_64;
                        local_68 = local_64;
                        goto LAB_00052394;
                      }
                      uVar10 = 0x124d8;
                      iVar1 = 0;
                    }
                  }
                }
                local_64 = 0;
                local_7c = 0x815;
                iVar5 = local_64;
                iVar9 = local_64;
                iVar4 = local_64;
                piVar8 = (int *)local_64;
                local_78 = local_64;
                local_74 = local_64;
                local_70 = local_64;
                local_6c = local_64;
                local_68 = local_64;
                goto LAB_00052394;
              }
              uVar10 = 0x124b5;
              iVar5 = 0;
            }
          }
        }
      }
    }
  }
  local_7c = 0x813;
  iVar9 = local_60;
  iVar4 = local_60;
  piVar8 = (int *)local_60;
  local_78 = local_60;
  local_74 = local_60;
  local_70 = local_60;
  local_6c = local_60;
  local_68 = local_60;
  local_64 = local_60;
LAB_00052394:
  iVar7 = 0;
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar9);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.bed_mesh_fall_comp_diagonal",uVar10,
               local_7c,"klippy/extras/prtouch_v3_wrapper.py");
  iVar2 = local_74;
LAB_000532a4:
  FUN_00027104/*=Py_XDECREF*/(local_60);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(piVar8);
  FUN_00027104/*=Py_XDECREF*/(local_64);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  FUN_00027104/*=Py_XDECREF*/(local_78);
  FUN_00027104/*=Py_XDECREF*/(local_70);
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  return iVar7;
code_r0x00052d20:
  iVar2 = PyErr_Occurred();
  if (iVar2 != 0) {
    iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
    if (iVar2 == 0) goto LAB_00053cb0;
    PyErr_Clear();
  }
LAB_00052d48:
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  local_78 = local_7c;
  goto LAB_000527bc;
LAB_00053cb0:
  uVar10 = 0x126a5;
  iVar4 = 0;
LAB_00053c68:
  iVar2 = 0;
  local_78 = local_7c;
  local_7c = 0x823;
  iVar9 = iVar2;
  iVar1 = iVar2;
  goto LAB_00052394;
}

