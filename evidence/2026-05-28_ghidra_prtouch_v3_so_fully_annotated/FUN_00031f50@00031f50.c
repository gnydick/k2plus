/* FUN_00031f50 @ 00031f50 */

int FUN_00031f50(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined *puVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  int local_38;
  int local_34;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
  if (iVar1 == 0) {
    uVar9 = 0xd89e;
    iVar2 = 0;
    iVar3 = 0;
    local_34 = 0;
LAB_0003284c:
    uVar10 = 0x5c4;
    iVar11 = local_34;
    iVar12 = local_34;
    iVar7 = local_34;
    iVar4 = local_34;
    iVar6 = local_34;
    local_38 = local_34;
  }
  else {
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e044/*=cmd_stop*/);
    if (iVar2 == 0) {
      uVar9 = 0xd8a0;
      iVar3 = 0;
      local_34 = 0;
      goto LAB_0003284c;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e014/*=send*/);
    if (iVar1 == 0) {
      uVar9 = 0xd8a3;
      iVar3 = 0;
      local_34 = 0;
      goto LAB_0003284c;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
    if (iVar2 == 0) {
      uVar9 = 0xd8a6;
      iVar3 = 0;
      local_34 = 0;
      goto LAB_0003284c;
    }
    iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e048/*=oid*/);
    if (iVar3 == 0) {
      uVar9 = 0xd8a8;
      local_34 = 0;
      goto LAB_0003284c;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    iVar2 = PyList_New(2);
    if (iVar2 == 0) {
      uVar9 = 0xd8ab;
      iVar2 = 0;
      local_34 = 0;
      goto LAB_0003284c;
    }
    **(int **)(iVar2 + 0xc) = iVar3;
    uVar9 = DAT_0015cc98;
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
    *(undefined4 *)(*(int *)(iVar2 + 0xc) + 4) = uVar9;
    puVar8 = &PyMethod_Type;
    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
    if ((iVar3 == 0) || (iVar3 = *(int *)(iVar1 + 0xc), iVar3 == 0)) {
      iVar3 = 0;
      iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,iVar2);
    }
    else {
      iVar11 = *(int *)(iVar1 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar3);
      FUN_00027a8c/*=Py_INCREF*/(iVar11);
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar11,iVar3,iVar2);
      iVar1 = iVar11;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar3);
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    if (iVar4 == 0) {
      uVar9 = 0xd8c0;
      iVar2 = 0;
      iVar3 = 0;
      local_34 = iVar4;
      goto LAB_0003284c;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      local_34 = PyObject_GetItem(iVar4,DAT_0015e04c/*=expar1*/);
    }
    else {
      local_34 = FUN_00029448(iVar4,DAT_0015e04c/*=expar1*/);
    }
    if (local_34 == 0) {
      uVar9 = 0xd8cd;
      uVar10 = 0x5c5;
      iVar2 = 0;
      iVar11 = 0;
      iVar3 = 0;
      iVar1 = 0;
      iVar12 = 0;
      iVar7 = 0;
      iVar6 = 0;
      local_38 = 0;
      goto LAB_00032c94;
    }
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/);
    if (iVar1 == 0) {
      uVar9 = 0xd8d9;
      iVar2 = 0;
      iVar3 = 0;
LAB_0003299c:
      local_38 = 0;
      uVar10 = 0x5c6;
      iVar11 = local_38;
      iVar12 = local_38;
      iVar7 = local_38;
      iVar6 = local_38;
    }
    else {
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e044/*=cmd_stop*/);
      if (iVar2 == 0) {
        uVar9 = 0xd8db;
        iVar3 = 0;
        goto LAB_0003299c;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e014/*=send*/);
      if (iVar1 == 0) {
        uVar9 = 0xd8de;
        iVar3 = 0;
        goto LAB_0003299c;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/);
      if (iVar2 == 0) {
        uVar9 = 0xd8e1;
        iVar3 = 0;
        goto LAB_0003299c;
      }
      iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e048/*=oid*/);
      if (iVar3 == 0) {
        uVar9 = 0xd8e3;
        goto LAB_0003299c;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = PyList_New(1);
      if (iVar2 == 0) {
        uVar9 = 0xd8e6;
        iVar2 = 0;
        goto LAB_0003299c;
      }
      **(int **)(iVar2 + 0xc) = iVar3;
      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),puVar8);
      if ((iVar3 == 0) || (iVar3 = *(int *)(iVar1 + 0xc), iVar3 == 0)) {
        iVar3 = 0;
        iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,iVar2);
      }
      else {
        iVar11 = *(int *)(iVar1 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar3);
        FUN_00027a8c/*=Py_INCREF*/(iVar11);
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        iVar5 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar11,iVar3,iVar2);
        iVar1 = iVar11;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar3);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      if (iVar5 == 0) {
        uVar9 = 0xd8f8;
        iVar2 = 0;
        iVar3 = 0;
        goto LAB_0003299c;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar4);
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
      if (iVar1 == 0) {
        local_38 = PyObject_GetItem(iVar5,DAT_0015e054/*=expar0*/);
      }
      else {
        local_38 = FUN_00029448(iVar5,DAT_0015e054/*=expar0*/);
      }
      iVar4 = iVar5;
      if (local_38 == 0) {
        uVar9 = 0xd905;
        iVar2 = local_38;
LAB_00032a9c:
        uVar10 = 0x5c7;
        iVar11 = local_38;
        iVar3 = iVar2;
        iVar1 = iVar2;
        iVar12 = iVar2;
        iVar7 = iVar2;
        iVar6 = iVar2;
        local_38 = iVar2;
      }
      else {
        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
        if (iVar1 == 0) {
          iVar6 = PyObject_GetItem(iVar5,DAT_0015e04c/*=expar1*/);
        }
        else {
          iVar6 = FUN_00029448();
        }
        if (iVar6 == 0) {
          uVar9 = 0xd907;
          iVar2 = iVar6;
          goto LAB_00032a9c;
        }
        iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
        if (iVar11 == 0) {
          uVar9 = 0xd915;
          iVar2 = 0;
          iVar3 = 0;
LAB_00032ae4:
          iVar1 = 0;
          uVar10 = 0x5c9;
          iVar12 = iVar1;
          iVar7 = iVar1;
        }
        else {
          iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar11,DAT_0015e044/*=cmd_stop*/);
          if (iVar2 == 0) {
            uVar9 = 0xd917;
            iVar3 = 0;
            goto LAB_00032ae4;
          }
          FUN_00026bb0/*=Py_DECREF*/(iVar11);
          iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e014/*=send*/);
          if (iVar11 == 0) {
            uVar9 = 0xd91a;
            iVar3 = 0;
            goto LAB_00032ae4;
          }
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
          if (iVar2 == 0) {
            uVar9 = 0xd91d;
            iVar3 = 0;
            goto LAB_00032ae4;
          }
          iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e048/*=oid*/);
          if (iVar3 == 0) {
            uVar9 = 0xd91f;
            goto LAB_00032ae4;
          }
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          iVar1 = PyList_New(2);
          if (iVar1 == 0) {
            uVar9 = 0xd922;
            iVar2 = 0;
            goto LAB_00032ae4;
          }
          **(int **)(iVar1 + 0xc) = iVar3;
          uVar9 = DAT_0015ccc4;
          FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
          *(undefined4 *)(*(int *)(iVar1 + 0xc) + 4) = uVar9;
          iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar11 + 4),puVar8);
          if ((iVar2 == 0) || (iVar2 = *(int *)(iVar11 + 0xc), iVar2 == 0)) {
            iVar2 = 0;
            iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar11,iVar1);
          }
          else {
            iVar12 = *(int *)(iVar11 + 8);
            FUN_00027a8c/*=Py_INCREF*/(iVar2);
            FUN_00027a8c/*=Py_INCREF*/(iVar12);
            FUN_00026bb0/*=Py_DECREF*/(iVar11);
            iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar12,iVar2,iVar1);
            iVar11 = iVar12;
          }
          FUN_00027104/*=Py_XDECREF*/(iVar2);
          FUN_00026bb0/*=Py_DECREF*/(iVar1);
          if (iVar3 == 0) {
            uVar9 = 0xd937;
            iVar2 = 0;
            iVar3 = 0;
            goto LAB_00032ae4;
          }
          FUN_00026bb0/*=Py_DECREF*/(iVar11);
          FUN_00026bb0/*=Py_DECREF*/(iVar3);
          iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/);
          if (iVar11 == 0) {
            uVar9 = 0xd943;
            iVar2 = 0;
            iVar3 = 0;
LAB_00032b90:
            iVar1 = 0;
            uVar10 = 0x5ca;
            iVar12 = iVar1;
            iVar7 = iVar1;
            iVar4 = iVar5;
          }
          else {
            iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar11,DAT_0015e044/*=cmd_stop*/);
            if (iVar2 == 0) {
              uVar9 = 0xd945;
              iVar3 = 0;
              goto LAB_00032b90;
            }
            FUN_00026bb0/*=Py_DECREF*/(iVar11);
            iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e014/*=send*/);
            if (iVar11 == 0) {
              uVar9 = 0xd948;
              iVar3 = 0;
              goto LAB_00032b90;
            }
            FUN_00026bb0/*=Py_DECREF*/(iVar2);
            iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/);
            if (iVar2 == 0) {
              uVar9 = 0xd94b;
              iVar3 = 0;
              goto LAB_00032b90;
            }
            iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e048/*=oid*/);
            if (iVar3 == 0) {
              uVar9 = 0xd94d;
              goto LAB_00032b90;
            }
            FUN_00026bb0/*=Py_DECREF*/(iVar2);
            iVar1 = PyList_New(1);
            if (iVar1 == 0) {
              uVar9 = 0xd950;
              iVar2 = 0;
              goto LAB_00032b90;
            }
            **(int **)(iVar1 + 0xc) = iVar3;
            iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar11 + 4),puVar8);
            if ((iVar2 == 0) || (iVar2 = *(int *)(iVar11 + 0xc), iVar2 == 0)) {
              iVar2 = 0;
              iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar11,iVar1);
            }
            else {
              iVar3 = *(int *)(iVar11 + 8);
              FUN_00027a8c/*=Py_INCREF*/(iVar2);
              FUN_00027a8c/*=Py_INCREF*/(iVar3);
              FUN_00026bb0/*=Py_DECREF*/(iVar11);
              iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar3,iVar2,iVar1);
              iVar11 = iVar3;
            }
            FUN_00027104/*=Py_XDECREF*/(iVar2);
            FUN_00026bb0/*=Py_DECREF*/(iVar1);
            if (iVar4 == 0) {
              uVar9 = 0xd962;
              iVar2 = 0;
              iVar3 = 0;
              goto LAB_00032b90;
            }
            FUN_00026bb0/*=Py_DECREF*/(iVar11);
            FUN_00026bb0/*=Py_DECREF*/(iVar5);
            iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
            if (iVar1 == 0) {
              iVar7 = PyObject_GetItem(iVar4,DAT_0015e054/*=expar0*/);
            }
            else {
              iVar7 = FUN_00029448(iVar4,DAT_0015e054/*=expar0*/);
            }
            if (iVar7 == 0) {
              uVar9 = 0xd96f;
              uVar10 = 0x5cb;
              iVar2 = 0;
              iVar11 = 0;
              iVar3 = 0;
              iVar1 = 0;
              iVar12 = 0;
            }
            else {
              iVar5 = FUN_00029ee4(local_38,DAT_0015cc98,0);
              if (iVar5 == 0) {
                uVar9 = 0xd97b;
                iVar2 = iVar5;
LAB_00032c68:
                uVar10 = 0x5cd;
                iVar11 = iVar2;
                iVar3 = iVar2;
                iVar1 = iVar2;
                iVar12 = iVar2;
              }
              else {
                iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                if (iVar1 < 0) {
                  uVar9 = 0xd97d;
                  uVar10 = 0x5cd;
                  iVar2 = 0;
                  iVar11 = iVar5;
                  iVar3 = 0;
                  iVar1 = 0;
                  iVar12 = 0;
                }
                else {
                  if (iVar1 == 0) {
                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                    FUN_00026bb0/*=Py_DECREF*/();
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/();
                    iVar5 = FUN_00029ee4(iVar7,DAT_0015ccc4,1);
                    if (iVar5 == 0) {
                      uVar9 = 0xd986;
                      iVar2 = iVar5;
                      goto LAB_00032c68;
                    }
                    FUN_00027a8c/*=Py_INCREF*/();
                    FUN_00026bb0/*=Py_DECREF*/(iVar5);
                  }
                  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
                  iVar12 = iVar5;
                  if (iVar1 == 0) {
                    uVar9 = 0xd996;
                    iVar2 = 0;
                    iVar11 = 0;
                    iVar3 = 0;
                  }
                  else {
                    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e05c &&
                        *(int *)(DAT_0015da8c + 0x10) == DAT_0015e058) {
                      if (DAT_0015e060 == 0) {
                        iVar11 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd10/*=PRTOUCH_V3_VERSION*/);
                      }
                      else {
                        FUN_00027a8c/*=Py_INCREF*/();
                        iVar11 = DAT_0015e060;
                      }
                    }
                    else {
                      iVar11 = FUN_000283f4(DAT_0015dd10/*=PRTOUCH_V3_VERSION*/,&DAT_0015e058,&DAT_0015e060);
                    }
                    if (iVar11 == 0) {
                      uVar9 = 0xd998;
                      iVar2 = 0;
                      iVar3 = 0;
                    }
                    else {
                      iVar2 = PyTuple_New(3);
                      if (iVar2 == 0) {
                        uVar9 = 0xd99a;
                        iVar3 = 0;
                      }
                      else {
                        *(int *)(iVar2 + 0xc) = iVar11;
                        FUN_00027a8c/*=Py_INCREF*/(local_34);
                        *(int *)(iVar2 + 0x10) = local_34;
                        FUN_00027a8c/*=Py_INCREF*/(iVar6);
                        *(int *)(iVar2 + 0x14) = iVar6;
                        iVar11 = PyUnicode_Format(DAT_0015e064/*=PY_VER=%d, PRES_VER=%d, STEP_VER=%d\n*/,iVar2);
                        if (iVar11 == 0) {
                          uVar9 = 0xd9a5;
                          iVar3 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(iVar2);
                          iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar5);
                          if (iVar2 < 0) {
                            iVar2 = 0;
                            uVar9 = 0xd9a8;
                            uVar10 = 0x5ce;
                            iVar3 = iVar2;
                            goto LAB_00032c94;
                          }
                          if (iVar2 == 0) {
                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015e06c/*=!!!Swap Test ERROR!!!*/);
                            iVar2 = DAT_0015e06c/*=!!!Swap Test ERROR!!!*/;
                          }
                          else {
                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015e068/*=---Swap Test Success---*/);
                            iVar2 = DAT_0015e068/*=---Swap Test Success---*/;
                          }
                          iVar3 = PyNumber_Add(iVar11,iVar2);
                          if (iVar3 == 0) {
                            uVar9 = 0xd9b0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(iVar11);
                            FUN_00026bb0/*=Py_DECREF*/(iVar2);
                            iVar2 = PyTuple_New(2);
                            if (iVar2 == 0) {
                              uVar9 = 0xd9b4;
                              iVar11 = 0;
                            }
                            else {
                              FUN_00027a8c/*=Py_INCREF*/(DAT_0015e070/*=TEST_SWAP*/);
                              uVar9 = DAT_0015e070/*=TEST_SWAP*/;
                              *(int *)(iVar2 + 0x10) = iVar3;
                              *(undefined4 *)(iVar2 + 0xc) = uVar9;
                              iVar3 = PyDict_New();
                              if (iVar3 == 0) {
                                uVar9 = 0xd9bc;
                                iVar11 = 0;
                              }
                              else {
                                iVar11 = PyDict_SetItem(iVar3,DAT_0015d6a8/*=force*/,&_Py_TrueStruct,
                                                        &DAT_0015cbf8,iVar4,&_Py_TrueStruct);
                                if (iVar11 < 0) {
                                  uVar9 = 0xd9be;
                                  uVar10 = 0x5ce;
                                  iVar11 = 0;
                                  goto LAB_00032c94;
                                }
                                iVar11 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,iVar2,iVar3);
                                if (iVar11 != 0) {
                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar11);
                                  FUN_00027104/*=Py_XDECREF*/(0);
                                  FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                  goto LAB_000327a4;
                                }
                                uVar9 = 0xd9bf;
                                iVar11 = 0;
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                  uVar10 = 0x5ce;
                }
              }
            }
          }
        }
      }
    }
  }
LAB_00032c94:
  FUN_00027104/*=Py_XDECREF*/(iVar11);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  iVar5 = 0;
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_TEST_SWAP",uVar9,uVar10,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_000327a4:
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(local_34);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00027104/*=Py_XDECREF*/(iVar7);
  FUN_00027104/*=Py_XDECREF*/(iVar12);
  return iVar5;
}

