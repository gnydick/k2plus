/* FUN_00054250 @ 00054250 */

int FUN_00054250(int param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  code *pcVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  int local_50;
  code *local_4c;
  int *local_38;
  int *local_34;
  int local_30;
  int *local_2c;
  
  local_38 = (int *)0x0;
  FUN_00027a8c/*=Py_INCREF*/(param_2);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e394 && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e390
     ) {
    if (DAT_0015e398 == (int *)0x0) {
      piVar2 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      piVar2 = DAT_0015e398;
    }
  }
  else {
    piVar2 = (int *)FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e390,&DAT_0015e398);
  }
  local_58 = param_2;
  if (piVar2 == (int *)0x0) {
    uVar13 = 0x12208;
    piVar8 = (int *)0x0;
    piVar1 = (int *)0x0;
    piVar3 = (int *)0x0;
    local_54 = (int *)0x0;
  }
  else {
    piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar2,DAT_0015e274/*=array*/);
    if (piVar1 == (int *)0x0) {
      uVar13 = 0x1220a;
      piVar8 = (int *)0x0;
      piVar3 = (int *)0x0;
      local_54 = (int *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(piVar2);
      piVar2 = (int *)PyTuple_New(1);
      if (piVar2 == (int *)0x0) {
        uVar13 = 0x1220d;
        piVar8 = (int *)0x0;
        piVar3 = (int *)0x0;
        local_54 = (int *)0x0;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(param_1);
        piVar2[3] = param_1;
        piVar3 = (int *)PyDict_New();
        if (piVar3 == (int *)0x0) {
          uVar13 = 0x12212;
          piVar8 = (int *)0x0;
          local_54 = (int *)0x0;
        }
        else {
          if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e3a4 &&
              *(int *)(DAT_0015da8c + 0x10) == DAT_0015e3a0) {
            if (DAT_0015e3a8 == (int *)0x0) {
              piVar8 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
            }
            else {
              FUN_00027a8c/*=Py_INCREF*/();
              piVar8 = DAT_0015e3a8;
            }
          }
          else {
            piVar8 = (int *)FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e3a0,&DAT_0015e3a8);
          }
          if (piVar8 == (int *)0x0) {
            uVar13 = 0x12214;
            local_54 = (int *)0x0;
          }
          else {
            piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar8,DAT_0015e2e4/*=float64*/);
            if (piVar4 == (int *)0x0) {
              uVar13 = 0x12216;
              local_54 = piVar4;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(piVar8);
              iVar5 = PyDict_SetItem(piVar3,DAT_0015e2e8/*=dtype*/,piVar4);
              if (iVar5 < 0) {
                uVar13 = 0x12219;
                piVar8 = (int *)0x0;
                local_5c = (int *)0x0;
                uVar14 = 0x7fd;
                local_60 = (int *)0x0;
                piVar12 = (int *)0x0;
                local_54 = (int *)0x0;
                goto LAB_00054508;
              }
              FUN_00026bb0/*=Py_DECREF*/(piVar4);
              local_54 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar1,piVar2,piVar3);
              if (local_54 != (int *)0x0) {
                FUN_00026bb0/*=Py_DECREF*/(piVar1);
                FUN_00026bb0/*=Py_DECREF*/(piVar2);
                FUN_00026bb0/*=Py_DECREF*/(piVar3);
                if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e3b4 &&
                    *(int *)(DAT_0015da8c + 0x10) == DAT_0015e3b0) {
                  if (DAT_0015e3b8 == (int *)0x0) {
                    piVar3 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                  }
                  else {
                    FUN_00027a8c/*=Py_INCREF*/();
                    piVar3 = DAT_0015e3b8;
                  }
                }
                else {
                  piVar3 = (int *)FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015e3b0,&DAT_0015e3b8);
                }
                if (piVar3 == (int *)0x0) {
                  uVar13 = 0x1222a;
                  piVar2 = (int *)0x0;
                  piVar1 = (int *)0x0;
                }
                else {
                  piVar2 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar3,DAT_0015e2fc/*=info*/);
                  if (piVar2 == (int *)0x0) {
                    uVar13 = 0x1222c;
                    piVar1 = (int *)0x0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(piVar3);
                    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(piVar2[1],&PyMethod_Type);
                    piVar8 = piVar2;
                    if (iVar5 == 0) {
                      iVar5 = 0;
                      piVar3 = (int *)0x0;
                    }
                    else {
                      piVar3 = (int *)piVar2[3];
                      if (piVar3 == (int *)0x0) {
                        iVar5 = 0;
                      }
                      else {
                        piVar8 = (int *)piVar2[2];
                        FUN_00027a8c/*=Py_INCREF*/(piVar3);
                        FUN_00027a8c/*=Py_INCREF*/(piVar8);
                        iVar5 = 1;
                        FUN_00026bb0/*=Py_DECREF*/(piVar2);
                      }
                    }
                    iVar10 = iVar5 + 2;
                    iVar11 = piVar8[1];
                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar11,&PyFunction_Type);
                    piVar2 = piVar8;
                    if (iVar6 == 0) {
                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar11,&PyCFunction_Type);
                      if (((iVar6 == 0) &&
                          (iVar6 = PyType_IsSubtype(iVar11,&PyCFunction_Type), iVar6 == 0)) ||
                         ((*(uint *)(piVar8[2] + 8) & 0xffffff8d) != 0x80)) {
                        piVar1 = (int *)PyTuple_New(iVar10);
                        if (piVar1 == (int *)0x0) {
                          uVar13 = 0x1224c;
                        }
                        else {
                          if (piVar3 != (int *)0x0) {
                            piVar1[3] = (int)piVar3;
                          }
                          FUN_00027a8c/*=Py_INCREF*/(DAT_0015e300/*=[BED_MESH_FALL_COMP] z_matrix = \n%s*/);
                          piVar1[iVar5 + 3] = DAT_0015e300/*=[BED_MESH_FALL_COMP] z_matrix = \n%s*/;
                          FUN_00027a8c/*=Py_INCREF*/(local_54);
                          piVar1[iVar5 + 4] = (int)local_54;
                          local_60 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar8,piVar1,0);
                          if (local_60 != (int *)0x0) {
                            FUN_00026bb0/*=Py_DECREF*/(piVar1);
                            goto LAB_000546e8;
                          }
                          uVar13 = 0x12257;
                          piVar3 = (int *)0x0;
                        }
                      }
                      else {
                        local_30 = DAT_0015e300/*=[BED_MESH_FALL_COMP] z_matrix = \n%s*/;
                        local_34 = piVar3;
                        local_2c = local_54;
                        local_60 = (int *)FUN_000260b8(piVar8,&local_30 + -iVar5,iVar10);
                        if (local_60 != (int *)0x0) goto LAB_000546e0;
                        uVar13 = 0x12246;
                        piVar1 = (int *)0x0;
                      }
                    }
                    else {
                      local_30 = DAT_0015e300/*=[BED_MESH_FALL_COMP] z_matrix = \n%s*/;
                      local_34 = piVar3;
                      local_2c = local_54;
                      local_60 = (int *)FUN_0002e684(piVar8,&local_30 + -iVar5,iVar10);
                      if (local_60 != (int *)0x0) {
LAB_000546e0:
                        FUN_00027104/*=Py_XDECREF*/(piVar3);
LAB_000546e8:
                        FUN_00026bb0/*=Py_DECREF*/(piVar8);
                        FUN_00026bb0/*=Py_DECREF*/(local_60);
                        if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e3c4 &&
                            *(int *)(DAT_0015da8c + 0x10) == DAT_0015e3c0) {
                          if (DAT_0015e3c8 == (int *)0x0) {
                            piVar2 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                          }
                          else {
                            FUN_00027a8c/*=Py_INCREF*/();
                            piVar2 = DAT_0015e3c8;
                          }
                        }
                        else {
                          piVar2 = (int *)FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015e3c0,&DAT_0015e3c8);
                        }
                        if (piVar2 == (int *)0x0) {
                          uVar13 = 0x12265;
                          piVar1 = (int *)0x0;
                          piVar3 = (int *)0x0;
                        }
                        else {
                          piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar2,DAT_0015e2fc/*=info*/);
                          if (piVar1 == (int *)0x0) {
                            uVar13 = 0x12267;
                            piVar3 = (int *)0x0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(piVar2);
                            iVar5 = FUN_00027688/*=Py_IS_TYPE*/(piVar1[1],&PyMethod_Type);
                            piVar8 = piVar1;
                            if (iVar5 == 0) {
                              piVar2 = (int *)0x0;
                              iVar5 = 0;
                            }
                            else {
                              piVar2 = (int *)piVar1[3];
                              if (piVar2 == (int *)0x0) {
                                iVar5 = 0;
                              }
                              else {
                                piVar8 = (int *)piVar1[2];
                                FUN_00027a8c/*=Py_INCREF*/(piVar2);
                                FUN_00027a8c/*=Py_INCREF*/(piVar8);
                                iVar5 = 1;
                                FUN_00026bb0/*=Py_DECREF*/(piVar1);
                              }
                            }
                            iVar11 = piVar8[1];
                            iVar10 = iVar5 + 2;
                            iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar11,&PyFunction_Type);
                            piVar1 = piVar8;
                            if (iVar6 == 0) {
                              iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar11,&PyCFunction_Type);
                              if (((iVar6 == 0) &&
                                  (iVar6 = PyType_IsSubtype(iVar11,&PyCFunction_Type), iVar6 == 0))
                                 || ((*(uint *)(piVar8[2] + 8) & 0xffffff8d) != 0x80)) {
                                piVar3 = (int *)PyTuple_New(iVar10);
                                if (piVar3 == (int *)0x0) {
                                  uVar13 = 0x12287;
                                }
                                else {
                                  if (piVar2 != (int *)0x0) {
                                    piVar3[3] = (int)piVar2;
                                  }
                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015e34c/*=[BED_MESH_FALL_COMP] comp_value = %s*/);
                                  piVar3[iVar5 + 3] = DAT_0015e34c/*=[BED_MESH_FALL_COMP] comp_value = %s*/;
                                  FUN_00027a8c/*=Py_INCREF*/(param_2);
                                  piVar3[iVar5 + 4] = (int)param_2;
                                  local_60 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar8,piVar3,0);
                                  if (local_60 != (int *)0x0) {
                                    FUN_00026bb0/*=Py_DECREF*/(piVar3);
                                    goto LAB_00054974;
                                  }
                                  uVar13 = 0x12292;
                                  piVar2 = (int *)0x0;
                                }
                              }
                              else {
                                local_30 = DAT_0015e34c/*=[BED_MESH_FALL_COMP] comp_value = %s*/;
                                local_34 = piVar2;
                                local_2c = param_2;
                                local_60 = (int *)FUN_000260b8(piVar8,&local_30 + -iVar5,iVar10);
                                if (local_60 != (int *)0x0) goto LAB_0005496c;
                                uVar13 = 0x12281;
                                piVar3 = (int *)0x0;
                              }
                            }
                            else {
                              local_30 = DAT_0015e34c/*=[BED_MESH_FALL_COMP] comp_value = %s*/;
                              local_34 = piVar2;
                              local_2c = param_2;
                              local_60 = (int *)FUN_0002e684(piVar8,&local_30 + -iVar5,iVar10);
                              if (local_60 != (int *)0x0) {
LAB_0005496c:
                                FUN_00027104/*=Py_XDECREF*/(piVar2);
LAB_00054974:
                                FUN_00026bb0/*=Py_DECREF*/(piVar8);
                                FUN_00026bb0/*=Py_DECREF*/(local_60);
                                piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015e350/*=shape*/);
                                if (piVar4 == (int *)0x0) {
                                  uVar13 = 0x122a0;
                                  piVar2 = (int *)0x0;
                                }
                                else {
                                  iVar6 = piVar4[1];
                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyTuple_Type);
                                  if ((iVar5 != 0) ||
                                     (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyList_Type), iVar6 != 0)) {
                                    iVar6 = piVar4[2];
                                    if (iVar6 != 2) {
                                      if (iVar6 < 3) {
                                        if (-1 < iVar6) {
                                          FUN_0002662c();
                                        }
                                      }
                                      else {
                                        FUN_000265fc(2);
                                      }
                                      uVar13 = 0x122a8;
                                      piVar2 = (int *)0x0;
                                      local_5c = (int *)0x0;
                                      uVar14 = 0x803;
                                      local_60 = (int *)0x0;
                                      piVar8 = piVar2;
                                      piVar1 = piVar2;
                                      piVar3 = piVar2;
                                      piVar12 = piVar2;
                                      local_58 = param_2;
                                      goto LAB_00054508;
                                    }
                                    piVar2 = (int *)piVar4[3];
                                    if (iVar5 == 0) {
                                      local_60 = (int *)*piVar2;
                                      piVar3 = (int *)piVar2[1];
                                    }
                                    else {
                                      piVar3 = (int *)piVar4[4];
                                      local_60 = piVar2;
                                    }
                                    FUN_00027a8c/*=Py_INCREF*/(local_60);
                                    FUN_00027a8c/*=Py_INCREF*/(piVar3);
                                    FUN_00026bb0/*=Py_DECREF*/(piVar4);
LAB_00054a68:
                                    local_38 = piVar3;
                                    iVar5 = PyObject_Size(param_2);
                                    if (iVar5 == -1) {
                                      uVar13 = 0x122dc;
                                      local_5c = (int *)0x0;
                                      uVar14 = 0x805;
                                      piVar2 = (int *)0x0;
                                      piVar8 = (int *)0x0;
                                      piVar4 = (int *)0x0;
                                      piVar1 = (int *)0x0;
                                      piVar3 = (int *)0x0;
                                      piVar12 = (int *)0x0;
                                      goto LAB_00054508;
                                    }
                                    piVar4 = (int *)PyLong_FromSsize_t();
                                    if (piVar4 == (int *)0x0) {
                                      uVar13 = 0x122dd;
                                      piVar2 = (int *)0x0;
                                    }
                                    else {
                                      piVar3 = (int *)PyObject_RichCompare(piVar4,local_38,0);
                                      if (piVar3 != (int *)0x0) {
                                        FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                        iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(piVar3);
                                        if (iVar5 < 0) {
                                          uVar13 = 0x122e1;
                                          uVar14 = 0x805;
LAB_000557e4:
                                          local_5c = (int *)0x0;
                                          piVar2 = (int *)0x0;
                                          piVar8 = (int *)0x0;
                                          piVar4 = (int *)0x0;
                                          piVar1 = (int *)0x0;
                                          piVar12 = (int *)0x0;
                                          goto LAB_00054508;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(piVar3);
                                        if (iVar5 != 0) {
                                          piVar3 = (int *)PySequence_List(param_2);
                                          if (piVar3 == (int *)0x0) {
                                            uVar13 = 0x122ec;
                                            piVar4 = (int *)0x0;
                                            piVar1 = (int *)0x0;
                                          }
                                          else {
                                            iVar5 = PyObject_Size(param_2);
                                            if (iVar5 == -1) {
                                              uVar13 = 0x122ee;
                                              uVar14 = 0x806;
                                              goto LAB_000557e4;
                                            }
                                            piVar4 = (int *)PyLong_FromSsize_t();
                                            if (piVar4 == (int *)0x0) {
                                              uVar13 = 0x122ef;
                                              piVar1 = (int *)0x0;
                                            }
                                            else {
                                              piVar1 = (int *)PyNumber_Subtract(local_38,piVar4);
                                              if (piVar1 == (int *)0x0) {
                                                uVar13 = 0x122f1;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                                piVar4 = (int *)PyList_New(1);
                                                uVar13 = DAT_0015cc98;
                                                if (piVar4 == (int *)0x0) {
                                                  uVar13 = 0x122f4;
                                                }
                                                else {
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                  *(undefined4 *)piVar4[3] = uVar13;
                                                  piVar2 = (int *)PyNumber_InPlaceMultiply
                                                                            (piVar4,piVar1);
                                                  if (piVar2 == (int *)0x0) {
                                                    uVar13 = 0x122f9;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(piVar1);
                                                    piVar7 = (int *)PyNumber_Add(piVar3,piVar2);
                                                    if (piVar7 != (int *)0x0) {
                                                      FUN_00026bb0/*=Py_DECREF*/(piVar3);
                                                      FUN_00026bb0/*=Py_DECREF*/(piVar2);
                                                      goto LAB_00054b84;
                                                    }
                                                    uVar13 = 0x122ff;
                                                    piVar1 = (int *)0x0;
                                                    piVar4 = piVar2;
                                                  }
                                                }
                                              }
                                            }
                                          }
                                          local_5c = (int *)0x0;
                                          uVar14 = 0x806;
                                          piVar2 = local_5c;
                                          piVar8 = local_5c;
                                          piVar12 = local_5c;
                                          goto LAB_00054508;
                                        }
                                        piVar7 = (int *)FUN_0002a7b4(param_2,0,0,0,&local_38,0,0,0);
                                        if (piVar7 == (int *)0x0) {
                                          uVar13 = 0x12318;
                                          uVar14 = 0x808;
                                          piVar2 = (int *)0x0;
                                          piVar8 = (int *)0x0;
                                          piVar4 = piVar7;
                                          piVar1 = (int *)0x0;
                                          piVar3 = (int *)0x0;
                                          piVar12 = (int *)0x0;
                                          local_5c = (int *)0x0;
                                          goto LAB_00054508;
                                        }
LAB_00054b84:
                                        FUN_00026bb0/*=Py_DECREF*/(param_2);
                                        local_58 = (int *)PyList_New(0);
                                        piVar1 = local_58;
                                        if (local_58 != (int *)0x0) {
                                          iVar6 = piVar7[1];
                                          iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyList_Type);
                                          if ((iVar5 == 0) &&
                                             (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyTuple_Type), iVar5 == 0)
                                             ) {
                                            piVar4 = (int *)PyObject_GetIter(piVar7);
                                            if (piVar4 == (int *)0x0) {
                                              uVar13 = 0x1232c;
                                              piVar3 = (int *)0x0;
                                              local_5c = (int *)0x0;
                                              goto LAB_000558d0;
                                            }
                                            pcVar9 = *(code **)(piVar4[1] + 0x70);
                                            if (pcVar9 == (code *)0x0) {
                                              uVar13 = 0x1232e;
                                              uVar14 = 0x80a;
                                              local_5c = (int *)0x0;
                                              local_58 = piVar7;
LAB_00055918:
                                              piVar2 = (int *)0x0;
                                              piVar8 = piVar2;
                                              piVar3 = piVar2;
                                              piVar12 = piVar2;
                                              goto LAB_00054508;
                                            }
                                            iVar5 = -1;
                                          }
                                          else {
                                            pcVar9 = (code *)0x0;
                                            iVar5 = 0;
                                            FUN_00027a8c/*=Py_INCREF*/(piVar7);
                                            piVar4 = piVar7;
                                          }
                                          local_5c = (int *)0x0;
LAB_00054bf8:
                                          if (pcVar9 == (code *)0x0) {
                                            iVar6 = FUN_00027688/*=Py_IS_TYPE*/(piVar4[1],&PyList_Type);
                                            if (iVar6 == 0) {
                                              if (piVar4[2] <= iVar5) goto LAB_00054e00;
                                              piVar3 = (int *)piVar4[iVar5 + 3];
                                            }
                                            else {
                                              if (piVar4[2] <= iVar5) goto LAB_00054e00;
                                              piVar3 = *(int **)(piVar4[3] + iVar5 * 4);
                                            }
                                            iVar5 = iVar5 + 1;
                                            FUN_00027a8c/*=Py_INCREF*/(piVar3);
                                          }
                                          else {
                                            piVar3 = (int *)(*pcVar9)(piVar4);
                                            if (piVar3 == (int *)0x0) {
                                              iVar5 = PyErr_Occurred();
                                              if (iVar5 == 0) goto LAB_00054e00;
                                              iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
                                              if (iVar5 == 0) {
                                                uVar13 = 0x12349;
                                                goto LAB_000558d0;
                                              }
                                              PyErr_Clear();
LAB_00054e00:
                                              FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                              FUN_00026bb0/*=Py_DECREF*/(piVar7);
                                              piVar1 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,local_38);
                                              piVar4 = piVar1;
                                              if (piVar1 == (int *)0x0) {
                                                uVar13 = 0x12361;
                                                piVar12 = (int *)0x0;
                                                goto LAB_0005597c;
                                              }
                                              iVar6 = piVar1[1];
                                              iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyList_Type);
                                              if ((iVar5 == 0) &&
                                                 (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyTuple_Type),
                                                 iVar5 == 0)) {
                                                piVar4 = (int *)PyObject_GetIter(piVar1);
                                                if (piVar4 == (int *)0x0) {
                                                  uVar13 = 0x12367;
                                                  piVar12 = (int *)0x0;
                                                  goto LAB_0005597c;
                                                }
                                                local_4c = *(code **)(piVar4[1] + 0x70);
                                                if (local_4c == (code *)0x0) {
                                                  uVar14 = 0x80c;
                                                  uVar13 = 0x12369;
                                                  goto LAB_00055918;
                                                }
                                                local_50 = -1;
                                              }
                                              else {
                                                FUN_00027a8c/*=Py_INCREF*/(piVar1);
                                                local_50 = 0;
                                                local_4c = (code *)0x0;
                                              }
                                              FUN_00026bb0/*=Py_DECREF*/(piVar1);
                                              piVar12 = (int *)0x0;
                                              goto LAB_00054e88;
                                            }
                                          }
                                          FUN_00027104/*=Py_XDECREF*/(local_5c);
                                          iVar6 = FUN_00027688/*=Py_IS_TYPE*/(piVar3[1],&PyFloat_Type);
                                          local_5c = piVar3;
                                          if (iVar6 == 0) {
                                            piVar3 = (int *)PyNumber_Float(piVar3);
                                            if (piVar3 == (int *)0x0) {
                                              uVar13 = 0x12351;
                                              goto LAB_000558d0;
                                            }
                                          }
                                          else {
                                            FUN_00027a8c/*=Py_INCREF*/();
                                          }
                                          iVar6 = FUN_00027f04(local_58,piVar3);
                                          if (iVar6 != 0) goto LAB_0005593c;
                                          FUN_00026bb0/*=Py_DECREF*/(piVar3);
                                          goto LAB_00054bf8;
                                        }
                                        uVar13 = 0x12326;
                                        piVar4 = (int *)0x0;
                                        piVar3 = (int *)0x0;
                                        local_5c = (int *)0x0;
LAB_000558d0:
                                        uVar14 = 0x80a;
                                        piVar2 = piVar3;
                                        piVar8 = piVar3;
                                        piVar12 = piVar3;
                                        local_58 = piVar7;
                                        goto LAB_00054508;
                                      }
                                      uVar13 = 0x122df;
                                      piVar2 = piVar3;
                                    }
                                    uVar14 = 0x805;
                                    piVar8 = piVar2;
                                    piVar1 = piVar2;
                                    piVar3 = piVar2;
                                    piVar12 = piVar2;
                                    local_5c = piVar2;
                                    goto LAB_00054508;
                                  }
                                  piVar2 = (int *)PyObject_GetIter(piVar4);
                                  if (piVar2 != (int *)0x0) {
                                    FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                    pcVar9 = *(code **)(piVar2[1] + 0x70);
                                    local_60 = (int *)(*pcVar9)(piVar2);
                                    uVar13 = 0;
                                    piVar1 = local_60;
                                    if (local_60 != (int *)0x0) {
                                      piVar3 = (int *)(*pcVar9)(piVar2);
                                      if (piVar3 != (int *)0x0) {
                                        uVar13 = (*pcVar9)(piVar2);
                                        iVar5 = FUN_00029b70(uVar13,2);
                                        if (iVar5 < 0) {
                                          uVar13 = 0x122c5;
                                          uVar14 = 0x803;
                                          piVar8 = (int *)0x0;
                                          piVar4 = (int *)0x0;
                                          piVar12 = (int *)0x0;
                                          local_60 = (int *)0x0;
                                          local_5c = (int *)0x0;
                                          goto LAB_00054508;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(piVar2);
                                        goto LAB_00054a68;
                                      }
                                      uVar13 = 1;
                                    }
                                    FUN_00026bb0/*=Py_DECREF*/(piVar2);
                                    iVar5 = FUN_00029ae4();
                                    if (iVar5 == 0) {
                                      FUN_0002662c(uVar13);
                                    }
                                    piVar2 = (int *)0x0;
                                    uVar13 = 0x122cd;
                                    uVar14 = 0x803;
                                    piVar8 = piVar2;
                                    piVar4 = piVar2;
                                    piVar3 = piVar2;
                                    piVar12 = piVar2;
                                    local_60 = piVar2;
                                    local_5c = piVar2;
                                    goto LAB_00054508;
                                  }
                                  uVar13 = 0x122bd;
                                }
                                uVar14 = 0x803;
                                piVar8 = piVar2;
                                piVar1 = piVar2;
                                piVar3 = piVar2;
                                piVar12 = piVar2;
                                local_60 = piVar2;
                                local_5c = piVar2;
                                goto LAB_00054508;
                              }
                              uVar13 = 0x12279;
                              piVar3 = (int *)0x0;
                            }
                          }
                        }
                        local_5c = (int *)0x0;
                        uVar14 = 0x802;
                        piVar8 = local_5c;
                        piVar4 = local_5c;
                        piVar12 = local_5c;
                        local_60 = local_5c;
                        local_58 = param_2;
                        goto LAB_00054508;
                      }
                      uVar13 = 0x1223e;
                      piVar1 = (int *)0x0;
                    }
                  }
                }
                local_5c = (int *)0x0;
                uVar14 = 0x7ff;
                piVar8 = local_5c;
                piVar4 = local_5c;
                piVar12 = local_5c;
                local_60 = local_5c;
                local_58 = param_2;
                goto LAB_00054508;
              }
              uVar13 = 0x1221b;
              piVar8 = (int *)0x0;
            }
          }
        }
      }
    }
  }
  uVar14 = 0x7fd;
  piVar4 = local_54;
  piVar12 = local_54;
  local_60 = local_54;
  local_5c = local_54;
LAB_00054508:
  iVar6 = 0;
  FUN_00027104/*=Py_XDECREF*/(piVar2);
  FUN_00027104/*=Py_XDECREF*/(piVar1);
  FUN_00027104/*=Py_XDECREF*/(piVar3);
  FUN_00027104/*=Py_XDECREF*/(piVar8);
  FUN_00027104/*=Py_XDECREF*/(piVar4);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.bed_mesh_fall_comp_axis",uVar13,
               uVar14,"klippy/extras/prtouch_v3_wrapper.py");
LAB_000554b0:
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(local_60);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  FUN_00027104/*=Py_XDECREF*/(piVar12);
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  FUN_00027104/*=Py_XDECREF*/(local_58);
  return iVar6;
LAB_00054e88:
  if (local_4c == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(piVar4[1],&PyList_Type);
    if (iVar5 == 0) {
      if (local_50 < piVar4[2]) {
        piVar2 = (int *)piVar4[local_50 + 3];
        goto LAB_00054ec0;
      }
    }
    else if (local_50 < piVar4[2]) {
      piVar2 = *(int **)(piVar4[3] + local_50 * 4);
LAB_00054ec0:
      FUN_00027a8c/*=Py_INCREF*/(piVar2);
      local_50 = local_50 + 1;
      goto LAB_00054ed4;
    }
    goto LAB_00055030;
  }
  piVar2 = (int *)(*local_4c)(piVar4);
  if (piVar2 != (int *)0x0) {
LAB_00054ed4:
    FUN_00027104/*=Py_XDECREF*/(piVar12);
    piVar1 = (int *)PyTuple_New(2);
    iVar5 = DAT_0015d2f0;
    piVar12 = piVar2;
    if (piVar1 == (int *)0x0) {
      uVar13 = 0x12395;
      piVar2 = (int *)0x0;
      piVar8 = (int *)0x0;
      piVar3 = (int *)0x0;
LAB_000559dc:
      uVar14 = 0x80d;
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015d2f0);
      piVar1[3] = iVar5;
      FUN_00027a8c/*=Py_INCREF*/(piVar2);
      piVar1[4] = (int)piVar2;
      piVar3 = (int *)FUN_0002e468(local_54,piVar1);
      if (piVar3 == (int *)0x0) {
        uVar13 = 0x1239d;
        piVar2 = (int *)0x0;
        piVar8 = (int *)0x0;
        goto LAB_000559dc;
      }
      piVar2 = (int *)FUN_0002e468(local_58,piVar2);
      if (piVar2 == (int *)0x0) {
        uVar13 = 0x1239f;
        piVar8 = (int *)0x0;
        goto LAB_000559dc;
      }
      piVar8 = (int *)PyNumber_InPlaceAdd(piVar3,piVar2);
      if (piVar8 == (int *)0x0) {
        uVar13 = 0x123a1;
        goto LAB_000559dc;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar3);
      FUN_00026bb0/*=Py_DECREF*/(piVar2);
      iVar5 = PyObject_SetItem(local_54,piVar1,piVar8);
      if (-1 < iVar5) goto code_r0x00054f70;
      uVar13 = 0x123a5;
      uVar14 = 0x80d;
      piVar2 = (int *)0x0;
      piVar3 = (int *)0x0;
    }
    goto LAB_00054508;
  }
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 != 0) {
      PyErr_Clear();
      goto LAB_00055030;
    }
    uVar13 = 0x12385;
    piVar1 = (int *)0x0;
LAB_0005597c:
    piVar2 = (int *)0x0;
    uVar14 = 0x80c;
    piVar8 = piVar2;
    piVar3 = piVar2;
    goto LAB_00054508;
  }
LAB_00055030:
  FUN_00026bb0/*=Py_DECREF*/(piVar4);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e3d4 && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e3d0
     ) {
    if (DAT_0015e3d8 == (int *)0x0) {
      piVar1 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      piVar1 = DAT_0015e3d8;
    }
  }
  else {
    piVar1 = (int *)FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015e3d0,&DAT_0015e3d8);
  }
  if (piVar1 == (int *)0x0) {
    uVar13 = 0x123ba;
    piVar2 = (int *)0x0;
    piVar8 = (int *)0x0;
  }
  else {
    piVar8 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar1,DAT_0015e2fc/*=info*/);
    if (piVar8 == (int *)0x0) {
      uVar13 = 0x123bc;
      piVar2 = (int *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(piVar8[1],&PyMethod_Type);
      piVar3 = piVar8;
      if (iVar5 == 0) {
        iVar5 = 0;
        piVar1 = (int *)0x0;
      }
      else {
        piVar1 = (int *)piVar8[3];
        if (piVar1 == (int *)0x0) {
          iVar5 = 0;
        }
        else {
          piVar3 = (int *)piVar8[2];
          iVar5 = 1;
          FUN_00027a8c/*=Py_INCREF*/(piVar1);
          FUN_00027a8c/*=Py_INCREF*/(piVar3);
          FUN_00026bb0/*=Py_DECREF*/(piVar8);
        }
      }
      iVar11 = piVar3[1];
      iVar10 = iVar5 + 2;
      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar11,&PyFunction_Type);
      piVar8 = piVar3;
      if (iVar6 == 0) {
        iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar11,&PyCFunction_Type);
        if (((iVar6 == 0) && (iVar6 = PyType_IsSubtype(iVar11,&PyCFunction_Type), iVar6 == 0)) ||
           ((*(uint *)(piVar3[2] + 8) & 0xffffff8d) != 0x80)) {
          piVar2 = (int *)PyTuple_New(iVar10);
          if (piVar2 == (int *)0x0) {
            uVar13 = 0x123dc;
          }
          else {
            if (piVar1 != (int *)0x0) {
              piVar2[3] = (int)piVar1;
            }
            FUN_00027a8c/*=Py_INCREF*/(DAT_0015e3dc/*=[BED_MESH_FALL_COMP] comp_z_matrix = \n%s*/);
            piVar2[iVar5 + 3] = DAT_0015e3dc/*=[BED_MESH_FALL_COMP] comp_z_matrix = \n%s*/;
            FUN_00027a8c/*=Py_INCREF*/(local_54);
            piVar2[iVar5 + 4] = (int)local_54;
            iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar3,piVar2,0);
            if (iVar5 != 0) {
              FUN_00026bb0/*=Py_DECREF*/(piVar2);
              goto LAB_00055418;
            }
            uVar13 = 0x123e7;
            piVar1 = (int *)0x0;
          }
        }
        else {
          local_30 = DAT_0015e3dc/*=[BED_MESH_FALL_COMP] comp_z_matrix = \n%s*/;
          local_34 = piVar1;
          local_2c = local_54;
          iVar5 = FUN_000260b8(piVar3,&local_30 + -iVar5,iVar10);
          if (iVar5 != 0) goto LAB_00055410;
          uVar13 = 0x123d6;
          piVar2 = (int *)0x0;
        }
      }
      else {
        local_30 = DAT_0015e3dc/*=[BED_MESH_FALL_COMP] comp_z_matrix = \n%s*/;
        local_34 = piVar1;
        local_2c = local_54;
        iVar5 = FUN_0002e684(piVar3,&local_30 + -iVar5,iVar10);
        if (iVar5 != 0) {
LAB_00055410:
          FUN_00027104/*=Py_XDECREF*/(piVar1);
LAB_00055418:
          FUN_00026bb0/*=Py_DECREF*/(piVar3);
          FUN_00026bb0/*=Py_DECREF*/(iVar5);
          FUN_00027104/*=Py_XDECREF*/(0);
          piVar8 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015e388/*=tolist*/);
          if (piVar8 == (int *)0x0) {
            uVar13 = 0x123f6;
          }
          else {
            iVar5 = FUN_00027688/*=Py_IS_TYPE*/(piVar8[1],&PyMethod_Type);
            if ((iVar5 == 0) || (iVar5 = piVar8[3], iVar5 == 0)) {
              iVar5 = 0;
              iVar6 = FUN_0004adcc(piVar8);
            }
            else {
              piVar2 = (int *)piVar8[2];
              FUN_00027a8c/*=Py_INCREF*/(iVar5);
              FUN_00027a8c/*=Py_INCREF*/(piVar2);
              FUN_00026bb0/*=Py_DECREF*/(piVar8);
              iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(piVar2,iVar5);
              piVar8 = piVar2;
            }
            FUN_00027104/*=Py_XDECREF*/(iVar5);
            if (iVar6 != 0) {
              FUN_00026bb0/*=Py_DECREF*/(piVar8);
              goto LAB_000554b0;
            }
            uVar13 = 0x12404;
          }
          piVar2 = (int *)0x0;
          uVar14 = 0x810;
          piVar4 = piVar2;
          piVar1 = piVar2;
          piVar3 = piVar2;
          goto LAB_00054508;
        }
        uVar13 = 0x123ce;
        piVar2 = (int *)0x0;
      }
    }
  }
  uVar14 = 0x80e;
  piVar4 = (int *)0x0;
  piVar3 = (int *)0x0;
  goto LAB_00054508;
code_r0x00054f70:
  FUN_00026bb0/*=Py_DECREF*/(piVar8);
  FUN_00026bb0/*=Py_DECREF*/(piVar1);
  goto LAB_00054e88;
LAB_0005593c:
  uVar14 = 0x80a;
  uVar13 = 0x12353;
  piVar2 = (int *)0x0;
  piVar8 = (int *)0x0;
  piVar12 = (int *)0x0;
  local_58 = piVar7;
  goto LAB_00054508;
}

