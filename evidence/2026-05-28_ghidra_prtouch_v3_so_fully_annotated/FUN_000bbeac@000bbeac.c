/* FUN_000bbeac @ 000bbeac */

undefined * FUN_000bbeac(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  undefined *puVar9;
  undefined4 uVar10;
  int iVar11;
  code *pcVar12;
  int iVar13;
  undefined4 local_6c;
  int local_68;
  int local_64;
  int local_5c;
  int local_58;
  code *local_4c;
  int local_30 [3];
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
  if (iVar1 == 0) {
    local_6c = 0x1e5;
    uVar10 = 0x552c;
    iVar2 = 0;
    iVar3 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    local_68 = 0;
    local_64 = 0;
    local_5c = 0;
  }
  else {
    local_5c = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,DAT_0015ce3c,0);
    if (local_5c == 0) {
      local_6c = 0x1e5;
      uVar10 = 0x552e;
      iVar2 = 0;
      iVar3 = 0;
      iVar13 = 0;
      iVar11 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar7 = 0;
      local_68 = 0;
      local_64 = 0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_5c);
      if (iVar1 < 0) {
        iVar13 = 0;
        local_6c = 0x1e6;
        uVar10 = 0x553b;
        iVar7 = 0;
        iVar5 = 0;
        local_68 = 0;
        iVar11 = 0;
        local_64 = 0;
        iVar4 = 0;
        iVar3 = 0;
        iVar2 = 0;
        iVar1 = 0;
      }
      else if (iVar1 == 0) {
        iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e044/*=cmd_stop*/);
        if (iVar4 == 0) {
          local_6c = 0x1f7;
          uVar10 = 0x5826;
          iVar2 = 0;
          iVar3 = 0;
          iVar13 = 0;
          iVar11 = 0;
          iVar1 = 0;
          iVar5 = 0;
          iVar7 = 0;
          local_68 = 0;
          local_64 = 0;
        }
        else {
          iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015e014/*=send*/);
          if (iVar3 == 0) {
            local_6c = 0x1f7;
            uVar10 = 0x5828;
            iVar2 = 0;
            iVar13 = 0;
            iVar11 = 0;
            iVar1 = 0;
            iVar5 = 0;
            iVar7 = 0;
            local_68 = 0;
            local_64 = 0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(iVar4);
            iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
            if (iVar4 == 0) {
              local_6c = 0x1f7;
              uVar10 = 0x582b;
              iVar2 = 0;
              iVar13 = 0;
              iVar11 = 0;
              iVar1 = 0;
              iVar5 = 0;
              iVar7 = 0;
              local_68 = 0;
              local_64 = 0;
            }
            else {
              iVar1 = PyList_New(1);
              if (iVar1 == 0) {
                local_6c = 0x1f7;
                uVar10 = 0x582d;
                iVar2 = 0;
                iVar13 = 0;
                iVar11 = 0;
                iVar1 = 0;
                iVar5 = 0;
                iVar7 = 0;
                local_68 = 0;
                local_64 = 0;
              }
              else {
                **(int **)(iVar1 + 0xc) = iVar4;
                iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type);
                if ((iVar2 == 0) || (iVar2 = *(int *)(iVar3 + 0xc), iVar2 == 0)) {
                  iVar2 = 0;
                  iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar3,iVar1);
                }
                else {
                  iVar11 = *(int *)(iVar3 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar2);
                  FUN_00027a8c/*=Py_INCREF*/(iVar11);
                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                  iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar11,iVar2,iVar1);
                  iVar3 = iVar11;
                }
                FUN_00027104/*=Py_XDECREF*/(iVar2);
                FUN_00026bb0/*=Py_DECREF*/(iVar1);
                if (iVar13 == 0) {
                  local_6c = 0x1f7;
                  uVar10 = 0x583f;
                  iVar2 = 0;
                  iVar13 = 0;
                  iVar11 = 0;
                  iVar4 = 0;
                  iVar1 = 0;
                  iVar5 = 0;
                  iVar7 = 0;
                  local_68 = 0;
                  local_64 = 0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                  FUN_00026bb0/*=Py_DECREF*/(iVar13);
                  iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/);
                  if (iVar7 == 0) {
                    local_6c = 0x1f8;
                    uVar10 = 0x584b;
                    iVar2 = 0;
                    iVar3 = 0;
                    iVar13 = 0;
                    iVar11 = 0;
                    iVar4 = 0;
                    iVar1 = 0;
                    iVar5 = 0;
                    local_68 = 0;
                    local_64 = 0;
                  }
                  else {
                    iVar1 = PyObject_Size();
                    if (iVar1 == -1) {
                      iVar13 = 0;
                      local_6c = 0x1f8;
                      uVar10 = 0x584d;
                      local_68 = 0;
                      iVar5 = 0;
                      local_64 = 0;
                      iVar11 = 0;
                      iVar4 = 0;
                      iVar3 = 0;
                      iVar2 = 0;
                      iVar1 = 0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                      iVar7 = PyLong_FromSsize_t(iVar1);
                      if (iVar7 == 0) {
                        local_6c = 0x1f8;
                        uVar10 = 0x584f;
                        iVar2 = 0;
                        iVar3 = 0;
                        iVar13 = 0;
                        iVar11 = 0;
                        iVar4 = 0;
                        iVar1 = 0;
                        iVar5 = 0;
                        local_68 = 0;
                        local_64 = 0;
                      }
                      else {
                        iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,iVar7);
                        if (iVar3 == 0) {
                          local_6c = 0x1f8;
                          uVar10 = 0x5851;
                          iVar2 = 0;
                          iVar13 = 0;
                          iVar11 = 0;
                          iVar4 = 0;
                          iVar1 = 0;
                          iVar5 = 0;
                          local_68 = 0;
                          local_64 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(iVar7);
                          uVar10 = *(undefined4 *)(iVar3 + 4);
                          iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyList_Type);
                          if ((iVar1 != 0) ||
                             (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyTuple_Type,&__DT_PLTGOT,&PyTuple_Type,
                                                   &PyTuple_Type), iVar1 != 0)) {
                            pcVar12 = (code *)0x0;
                            FUN_00027a8c/*=Py_INCREF*/(iVar3);
                            iVar1 = 0;
                            iVar7 = iVar3;
LAB_000bd8cc:
                            FUN_00026bb0/*=Py_DECREF*/(iVar3);
                            iVar6 = 0;
LAB_000bd8e8:
                            if (pcVar12 == (code *)0x0) {
                              iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar7 + 4),&PyList_Type);
                              if (iVar2 == 0) {
                                if (*(int *)(iVar7 + 8) <= iVar1) goto LAB_000bda90;
                                local_64 = *(int *)(iVar7 + iVar1 * 4 + 0xc);
                              }
                              else {
                                if (*(int *)(iVar7 + 8) <= iVar1) goto LAB_000bda90;
                                local_64 = *(int *)(*(int *)(iVar7 + 0xc) + iVar1 * 4);
                              }
                              iVar1 = iVar1 + 1;
                              FUN_00027a8c/*=Py_INCREF*/(local_64);
                            }
                            else {
                              local_64 = (*pcVar12)(iVar7);
                              if (local_64 == 0) {
                                iVar1 = PyErr_Occurred();
                                if (iVar1 == 0) goto LAB_000bda90;
                                iVar1 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar1,PyExc_StopIteration);
                                if (iVar1 == 0) {
                                  local_6c = 0x1f8;
                                  uVar10 = 0x5876;
                                  iVar2 = 0;
                                  iVar3 = 0;
                                  iVar13 = 0;
                                  iVar11 = 0;
                                  iVar4 = 0;
                                  iVar1 = 0;
                                  iVar5 = 0;
                                  local_68 = 0;
                                  local_64 = iVar6;
                                  goto LAB_000bc594;
                                }
                                PyErr_Clear();
LAB_000bda90:
                                FUN_00026bb0/*=Py_DECREF*/(iVar7);
                                iVar7 = PyList_New(0);
                                if (iVar7 == 0) {
                                  uVar10 = 0x58b0;
                                  local_6c = 0x1fa;
                                  iVar2 = 0;
                                  iVar3 = 0;
                                  iVar13 = 0;
                                  iVar11 = 0;
                                  iVar4 = 0;
                                  iVar1 = 0;
                                  iVar5 = 0;
                                  local_68 = 0;
                                  local_64 = iVar6;
                                  goto LAB_000bc594;
                                }
                                iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/,iVar7);
                                if (iVar1 < 0) {
                                  iVar13 = 0;
                                  local_68 = 0;
                                  local_6c = 0x1fa;
                                  uVar10 = 0x58b2;
                                  iVar5 = 0;
                                  iVar11 = 0;
                                  iVar4 = 0;
                                  iVar3 = 0;
                                  iVar2 = 0;
                                  iVar1 = 0;
                                  local_64 = iVar6;
                                  goto LAB_000bc594;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(iVar7);
                                local_68 = 0;
                                goto LAB_000bca4c;
                              }
                            }
                            FUN_00027104/*=Py_XDECREF*/(iVar6);
                            iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/);
                            if (iVar2 == 0) {
                              local_6c = 0x1f9;
                              uVar10 = 0x5886;
                              iVar3 = 0;
                              iVar13 = 0;
                              iVar11 = 0;
                              iVar4 = 0;
                              iVar1 = 0;
                              iVar5 = 0;
                              local_68 = 0;
                              goto LAB_000bc594;
                            }
                            iVar4 = FUN_0002e468(iVar2,local_64);
                            if (iVar4 == 0) {
                              local_6c = 0x1f9;
                              uVar10 = 0x5888;
                              iVar3 = 0;
                              iVar13 = 0;
                              iVar11 = 0;
                              iVar1 = 0;
                              iVar5 = 0;
                              local_68 = 0;
                              goto LAB_000bc594;
                            }
                            FUN_00026bb0/*=Py_DECREF*/(iVar2);
                            iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015dac8/*=close*/);
                            if (iVar2 == 0) {
                              local_6c = 0x1f9;
                              uVar10 = 0x588b;
                              iVar3 = 0;
                              iVar13 = 0;
                              iVar11 = 0;
                              iVar1 = 0;
                              iVar5 = 0;
                              local_68 = 0;
                              goto LAB_000bc594;
                            }
                            FUN_00026bb0/*=Py_DECREF*/(iVar4);
                            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
                            if ((iVar3 == 0) || (iVar3 = *(int *)(iVar2 + 0xc), iVar3 == 0)) {
                              iVar3 = 0;
                              iVar13 = FUN_0004adcc(iVar2);
                            }
                            else {
                              iVar11 = *(int *)(iVar2 + 8);
                              FUN_00027a8c/*=Py_INCREF*/(iVar3);
                              FUN_00027a8c/*=Py_INCREF*/(iVar11);
                              FUN_00026bb0/*=Py_DECREF*/(iVar2);
                              iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar11,iVar3);
                              iVar2 = iVar11;
                            }
                            FUN_00027104/*=Py_XDECREF*/(iVar3);
                            if (iVar13 == 0) goto LAB_000bec7c;
                            FUN_00026bb0/*=Py_DECREF*/(iVar2);
                            FUN_00026bb0/*=Py_DECREF*/(iVar13);
                            iVar6 = local_64;
                            goto LAB_000bd8e8;
                          }
                          iVar7 = PyObject_GetIter(iVar3);
                          if (iVar7 == 0) {
                            local_6c = 0x1f8;
                            uVar10 = 0x5858;
                            iVar2 = 0;
                            iVar13 = 0;
                            iVar11 = 0;
                            iVar4 = 0;
                            iVar1 = 0;
                            iVar5 = 0;
                            local_68 = 0;
                            local_64 = 0;
                          }
                          else {
                            pcVar12 = *(code **)(*(int *)(iVar7 + 4) + 0x70);
                            if (pcVar12 != (code *)0x0) {
                              iVar1 = -1;
                              goto LAB_000bd8cc;
                            }
                            local_6c = 0x1f8;
                            uVar10 = 0x585a;
                            iVar2 = 0;
                            iVar13 = 0;
                            iVar11 = 0;
                            iVar4 = 0;
                            iVar1 = 0;
                            iVar5 = 0;
                            local_68 = 0;
                            local_64 = 0;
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
      else {
        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
        if (iVar2 == 0) {
          local_6c = 0x1e7;
          uVar10 = 0x5545;
          iVar3 = 0;
          iVar13 = 0;
          iVar11 = 0;
          iVar4 = 0;
          iVar1 = 0;
          iVar5 = 0;
          iVar7 = 0;
          local_68 = 0;
          local_64 = 0;
        }
        else {
          iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e154/*=msg_show*/);
          if (iVar1 == 0) {
            local_6c = 0x1e7;
            uVar10 = 0x5547;
            iVar3 = 0;
            iVar13 = 0;
            iVar11 = 0;
            iVar4 = 0;
            iVar5 = 0;
            iVar7 = 0;
            local_68 = 0;
            local_64 = 0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(iVar2);
            iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar1);
            if (iVar2 < 0) {
              iVar13 = 0;
              local_6c = 0x1e7;
              uVar10 = 0x554a;
              iVar7 = 0;
              iVar5 = 0;
              local_68 = 0;
              iVar11 = 0;
              local_64 = 0;
              iVar4 = 0;
              iVar3 = 0;
              iVar2 = 0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(iVar1);
              if (iVar2 == 0) {
                local_68 = 0;
                local_64 = 0;
LAB_000bc6ac:
                iVar1 = PyList_New(0);
                if (iVar1 == 0) {
                  local_6c = 500;
                  uVar10 = 0x577c;
                  iVar2 = 0;
                  iVar3 = 0;
                  iVar13 = 0;
                  iVar11 = 0;
                  iVar4 = 0;
                  iVar5 = 0;
                  iVar7 = 0;
                }
                else {
                  iVar3 = PyList_New(0);
                  if (iVar3 == 0) {
                    local_6c = 500;
                    uVar10 = 0x577e;
                    iVar2 = 0;
                    iVar13 = 0;
                    iVar11 = 0;
                    iVar4 = 0;
                    iVar5 = 0;
                    iVar7 = 0;
                  }
                  else {
                    iVar2 = PyList_New(0);
                    if (iVar2 == 0) {
                      local_6c = 500;
                      uVar10 = 0x5780;
                      iVar13 = 0;
                      iVar11 = 0;
                      iVar4 = 0;
                      iVar5 = 0;
                      iVar7 = 0;
                    }
                    else {
                      iVar11 = PyList_New(0);
                      if (iVar11 == 0) {
                        local_6c = 500;
                        uVar10 = 0x5782;
                        iVar13 = 0;
                        iVar4 = 0;
                        iVar5 = 0;
                        iVar7 = 0;
                      }
                      else {
                        iVar4 = PyList_New(4);
                        if (iVar4 == 0) {
                          local_6c = 500;
                          uVar10 = 0x5784;
                          iVar13 = 0;
                          iVar5 = 0;
                          iVar7 = 0;
                        }
                        else {
                          piVar8 = *(int **)(iVar4 + 0xc);
                          piVar8[3] = iVar11;
                          *piVar8 = iVar1;
                          piVar8[1] = iVar3;
                          piVar8[2] = iVar2;
                          iVar11 = PyList_New(0);
                          if (iVar11 == 0) {
                            local_6c = 500;
                            uVar10 = 0x5792;
                            iVar2 = 0;
                            iVar3 = 0;
                            iVar13 = 0;
                            iVar1 = 0;
                            iVar5 = 0;
                            iVar7 = 0;
                          }
                          else {
                            iVar2 = PyList_New(0);
                            if (iVar2 == 0) {
                              local_6c = 500;
                              uVar10 = 0x5794;
                              iVar3 = 0;
                              iVar13 = 0;
                              iVar1 = 0;
                              iVar5 = 0;
                              iVar7 = 0;
                            }
                            else {
                              iVar3 = PyList_New(0);
                              if (iVar3 == 0) {
                                local_6c = 500;
                                uVar10 = 0x5796;
                                iVar13 = 0;
                                iVar1 = 0;
                                iVar5 = 0;
                                iVar7 = 0;
                              }
                              else {
                                iVar1 = PyList_New(0);
                                if (iVar1 == 0) {
                                  local_6c = 500;
                                  uVar10 = 0x5798;
                                  iVar13 = 0;
                                  iVar5 = 0;
                                  iVar7 = 0;
                                }
                                else {
                                  iVar5 = PyList_New(4);
                                  if (iVar5 == 0) {
                                    iVar13 = 0;
                                    iVar7 = 0;
                                    uVar10 = 0x579a;
                                    local_6c = 500;
                                  }
                                  else {
                                    piVar8 = *(int **)(iVar5 + 0xc);
                                    piVar8[3] = iVar1;
                                    *piVar8 = iVar11;
                                    piVar8[1] = iVar2;
                                    piVar8[2] = iVar3;
                                    iVar1 = PyList_New(0);
                                    if (iVar1 == 0) {
                                      local_6c = 500;
                                      uVar10 = 0x57a8;
                                      iVar2 = 0;
                                      iVar3 = 0;
                                      iVar13 = 0;
                                      iVar11 = 0;
                                      iVar7 = 0;
                                    }
                                    else {
                                      iVar3 = PyList_New(0);
                                      if (iVar3 == 0) {
                                        local_6c = 500;
                                        uVar10 = 0x57aa;
                                        iVar2 = 0;
                                        iVar13 = 0;
                                        iVar11 = 0;
                                        iVar7 = 0;
                                      }
                                      else {
                                        iVar2 = PyList_New(0);
                                        if (iVar2 == 0) {
                                          local_6c = 500;
                                          uVar10 = 0x57ac;
                                          iVar13 = 0;
                                          iVar11 = 0;
                                          iVar7 = 0;
                                        }
                                        else {
                                          iVar11 = PyList_New(0);
                                          if (iVar11 == 0) {
                                            local_6c = 500;
                                            uVar10 = 0x57ae;
                                            iVar13 = 0;
                                            iVar7 = 0;
                                          }
                                          else {
                                            iVar7 = PyList_New(4);
                                            if (iVar7 == 0) {
                                              local_6c = 500;
                                              uVar10 = 0x57b0;
                                              iVar13 = 0;
                                            }
                                            else {
                                              piVar8 = *(int **)(iVar7 + 0xc);
                                              piVar8[2] = iVar2;
                                              *piVar8 = iVar1;
                                              piVar8[1] = iVar3;
                                              piVar8[3] = iVar11;
                                              iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/,iVar4);
                                              if (iVar1 < 0) {
                                                iVar11 = 0;
                                                local_6c = 500;
                                                uVar10 = 0x57be;
                                                iVar13 = 0;
                                                iVar3 = 0;
                                                iVar2 = 0;
                                                iVar1 = 0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/,iVar5);
                                                if (iVar1 < 0) {
                                                  iVar11 = 0;
                                                  local_6c = 500;
                                                  uVar10 = 0x57c0;
                                                  iVar13 = 0;
                                                  iVar4 = 0;
                                                  iVar3 = 0;
                                                  iVar2 = 0;
                                                  iVar1 = 0;
                                                }
                                                else {
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/,iVar7);
                                                  if (iVar1 < 0) {
                                                    iVar5 = 0;
                                                    local_6c = 500;
                                                    uVar10 = 0x57c2;
                                                    iVar13 = 0;
                                                    iVar11 = 0;
                                                    iVar4 = 0;
                                                    iVar3 = 0;
                                                    iVar2 = 0;
                                                    iVar1 = 0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar7);
                                                    iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e200/*=cmd_start*/);
                                                    if (iVar5 == 0) {
                                                      local_6c = 0x1f5;
                                                      uVar10 = 0x57cc;
                                                      iVar2 = 0;
                                                      iVar3 = 0;
                                                      iVar13 = 0;
                                                      iVar11 = 0;
                                                      iVar4 = 0;
                                                      iVar1 = 0;
                                                      iVar7 = 0;
                                                    }
                                                    else {
                                                      iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e014/*=send*/);
                                                      if (iVar4 == 0) {
                                                        iVar13 = 0;
                                                        iVar7 = 0;
                                                        iVar11 = 0;
                                                        local_6c = 0x1f5;
                                                        iVar3 = 0;
                                                        iVar2 = 0;
                                                        iVar1 = 0;
                                                        uVar10 = 0x57ce;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                        iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                                        if (iVar5 == 0) {
                                                          local_6c = 0x1f5;
                                                          uVar10 = 0x57d1;
                                                          iVar2 = 0;
                                                          iVar3 = 0;
                                                          iVar13 = 0;
                                                          iVar11 = 0;
                                                          iVar1 = 0;
                                                          iVar7 = 0;
                                                        }
                                                        else {
                                                          iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e184/*=cfg_regs*/
                                                                               );
                                                          if (iVar11 == 0) {
                                                            local_6c = 0x1f5;
                                                            uVar10 = 0x57d3;
                                                            iVar2 = 0;
                                                            iVar3 = 0;
                                                            iVar13 = 0;
                                                            iVar1 = 0;
                                                            iVar7 = 0;
                                                          }
                                                          else {
                                                            iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_5c);
                                                            iVar2 = DAT_0015cc98;
                                                            if (iVar1 < 0) {
                                                              iVar13 = 0;
                                                              local_6c = 0x1f5;
                                                              uVar10 = 0x57d5;
                                                              iVar7 = 0;
                                                              iVar3 = 0;
                                                              iVar2 = 0;
                                                              iVar1 = 0;
                                                            }
                                                            else if (iVar1 == 0) {
                                                              FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
LAB_000bc99c:
                                                              iVar1 = PyList_New(3);
                                                              if (iVar1 == 0) {
                                                                local_6c = 0x1f5;
                                                                uVar10 = 0x57f7;
                                                                iVar3 = 0;
                                                                iVar13 = 0;
                                                                iVar1 = 0;
                                                                iVar7 = 0;
                                                              }
                                                              else {
                                                                piVar8 = *(int **)(iVar1 + 0xc);
                                                                *piVar8 = iVar5;
                                                                piVar8[1] = iVar11;
                                                                piVar8[2] = iVar2;
                                                                iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                                      (iVar4 + 4),
                                                                                     &PyMethod_Type,
                                                                                     &__DT_PLTGOT,
                                                                                     &PyMethod_Type,
                                                                                     &PyMethod_Type)
                                                                ;
                                                                if ((iVar2 == 0) ||
                                                                   (iVar2 = *(int *)(iVar4 + 0xc),
                                                                   iVar2 == 0)) {
                                                                  iVar2 = 0;
                                                                  iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar4,iVar1);
                                                                }
                                                                else {
                                                                  iVar13 = *(int *)(iVar4 + 8);
                                                                  FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                                  FUN_00027a8c/*=Py_INCREF*/(iVar13);
                                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                                  iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar13,iVar2,
                                                                                       iVar1);
                                                                  iVar4 = iVar13;
                                                                }
                                                                FUN_00027104/*=Py_XDECREF*/(iVar2);
                                                                FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                                if (iVar3 != 0) {
                                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                                  iVar6 = local_64;
LAB_000bca4c:
                                                                  puVar9 = &_Py_NoneStruct;
                                                                  FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                                                  local_64 = iVar6;
                                                                  goto LAB_000bca6c;
                                                                }
                                                                local_6c = 0x1f5;
                                                                uVar10 = 0x580f;
                                                                iVar2 = 0;
                                                                iVar3 = 0;
                                                                iVar13 = 0;
                                                                iVar11 = 0;
                                                                iVar1 = 0;
                                                                iVar5 = 0;
                                                                iVar7 = 0;
                                                              }
                                                            }
                                                            else {
                                                              iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015dcfc/*=mcu*/);
                                                  if (iVar1 == 0) {
                                                    local_6c = 0x1f5;
                                                    uVar10 = 0x57d7;
                                                    iVar2 = 0;
                                                    iVar3 = 0;
                                                    iVar13 = 0;
                                                    iVar7 = 0;
                                                  }
                                                  else {
                                                    iVar13 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015ea84/*=seconds_to_clock*/);
                                                    if (iVar13 == 0) {
                                                      local_6c = 0x1f5;
                                                      uVar10 = 0x57d9;
                                                      iVar2 = 0;
                                                      iVar3 = 0;
                                                      iVar7 = 0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                      iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e150/*=acq_tkms*/);
                                                      if (iVar1 == 0) {
                                                        local_6c = 0x1f5;
                                                        uVar10 = 0x57dc;
                                                        iVar2 = 0;
                                                        iVar3 = 0;
                                                        iVar7 = 0;
                                                      }
                                                      else {
                                                        iVar3 = FUN_000abbb0(0,iVar1,DAT_0015db8c);
                                                        if (iVar3 == 0) {
                                                          local_6c = 0x1f5;
                                                          uVar10 = 0x57de;
                                                          iVar2 = 0;
                                                          iVar3 = 0;
                                                          iVar7 = 0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                          iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                                (iVar13 + 4),
                                                                               &PyMethod_Type,
                                                                               &__DT_PLTGOT,
                                                                               &PyMethod_Type,
                                                                               &PyMethod_Type);
                                                          if ((iVar1 == 0) ||
                                                             (iVar1 = *(int *)(iVar13 + 0xc),
                                                             iVar1 == 0)) {
                                                            iVar1 = 0;
                                                            iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar13,iVar3);
                                                          }
                                                          else {
                                                            iVar7 = *(int *)(iVar13 + 8);
                                                            FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                            FUN_00027a8c/*=Py_INCREF*/(iVar7);
                                                            FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                                            iVar2 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar7,iVar1,iVar3);
                                                            iVar13 = iVar7;
                                                          }
                                                          FUN_00027104/*=Py_XDECREF*/(iVar1);
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                          if (iVar2 != 0) {
                                                            FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                                            goto LAB_000bc99c;
                                                          }
                                                          local_6c = 0x1f5;
                                                          uVar10 = 0x57ee;
                                                          iVar3 = 0;
                                                          iVar1 = 0;
                                                          iVar7 = 0;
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
                }
              }
              else {
                iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/);
                if (iVar1 == 0) {
                  local_6c = 0x1e8;
                  uVar10 = 0x5555;
                  iVar2 = 0;
                  iVar3 = 0;
                  iVar13 = 0;
                  iVar11 = 0;
                  iVar4 = 0;
                  iVar5 = 0;
                  iVar7 = 0;
                  local_68 = 0;
                  local_64 = 0;
                }
                else {
                  iVar2 = PyObject_Size();
                  if (iVar2 == -1) {
                    iVar13 = 0;
                    local_6c = 0x1e8;
                    uVar10 = 0x5557;
                    iVar7 = 0;
                    iVar5 = 0;
                    local_68 = 0;
                    iVar11 = 0;
                    local_64 = 0;
                    iVar4 = 0;
                    iVar3 = 0;
                    iVar2 = 0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                    iVar1 = PyLong_FromSsize_t(iVar2);
                    if (iVar1 == 0) {
                      local_6c = 0x1e8;
                      uVar10 = 0x5559;
                      iVar2 = 0;
                      iVar3 = 0;
                      iVar13 = 0;
                      iVar11 = 0;
                      iVar4 = 0;
                      iVar5 = 0;
                      iVar7 = 0;
                      local_68 = 0;
                      local_64 = 0;
                    }
                    else {
                      iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,iVar1);
                      if (iVar2 == 0) {
                        local_6c = 0x1e8;
                        uVar10 = 0x555b;
                        iVar3 = 0;
                        iVar13 = 0;
                        iVar11 = 0;
                        iVar4 = 0;
                        iVar5 = 0;
                        iVar7 = 0;
                        local_68 = 0;
                        local_64 = 0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(iVar1);
                        uVar10 = *(undefined4 *)(iVar2 + 4);
                        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyList_Type);
                        if ((iVar1 != 0) ||
                           (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyTuple_Type,&__DT_PLTGOT,&PyTuple_Type,
                                                 &PyTuple_Type), iVar1 != 0)) {
                          pcVar12 = (code *)0x0;
                          iVar13 = 0;
                          FUN_00027a8c/*=Py_INCREF*/(iVar2);
                          iVar1 = iVar2;
LAB_000bc028:
                          FUN_00026bb0/*=Py_DECREF*/(iVar2);
                          local_64 = 0;
LAB_000bc048:
                          if (pcVar12 == (code *)0x0) {
                            iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyList_Type);
                            if (iVar2 == 0) {
                              if (*(int *)(iVar1 + 8) <= iVar13) goto LAB_000bc1e4;
                              iVar2 = *(int *)(iVar1 + iVar13 * 4 + 0xc);
                            }
                            else {
                              if (*(int *)(iVar1 + 8) <= iVar13) goto LAB_000bc1e4;
                              iVar2 = *(int *)(*(int *)(iVar1 + 0xc) + iVar13 * 4);
                            }
                            iVar13 = iVar13 + 1;
                            FUN_00027a8c/*=Py_INCREF*/(iVar2);
                          }
                          else {
                            iVar2 = (*pcVar12)(iVar1);
                            if (iVar2 == 0) {
                              iVar2 = PyErr_Occurred();
                              if (iVar2 == 0) goto LAB_000bc1e4;
                              iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
                              if (iVar2 == 0) {
                                local_6c = 0x1e8;
                                uVar10 = 0x5580;
                                iVar2 = 0;
                                iVar3 = 0;
                                iVar13 = 0;
                                iVar11 = 0;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar7 = 0;
                                local_68 = 0;
                                goto LAB_000bc594;
                              }
                              PyErr_Clear();
LAB_000bc1e4:
                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                              iVar1 = PyList_New(0);
                              if (iVar1 == 0) {
                                local_6c = 0x1ea;
                                uVar10 = 0x55ba;
                                iVar2 = 0;
                                iVar3 = 0;
                                iVar13 = 0;
                                iVar11 = 0;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar7 = 0;
                                local_68 = 0;
                                goto LAB_000bc594;
                              }
                              iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/,iVar1);
                              if (iVar2 < 0) {
                                iVar13 = 0;
                                local_6c = 0x1ea;
                                uVar10 = 0x55bc;
                                iVar7 = 0;
                                iVar5 = 0;
                                local_68 = 0;
                                iVar11 = 0;
                                iVar4 = 0;
                                iVar3 = 0;
                                iVar2 = 0;
                                goto LAB_000bc594;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                              iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                              if (iVar1 == 0) {
                                local_6c = 0x1eb;
                                uVar10 = 0x55c6;
                                iVar2 = 0;
                                iVar3 = 0;
                                iVar13 = 0;
                                iVar11 = 0;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar7 = 0;
                                local_68 = 0;
                                goto LAB_000bc594;
                              }
                              iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e040/*=pres*/);
                              if (iVar2 == 0) {
                                local_6c = 0x1eb;
                                uVar10 = 0x55c8;
                                iVar3 = 0;
                                iVar13 = 0;
                                iVar11 = 0;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar7 = 0;
                                local_68 = 0;
                                goto LAB_000bc594;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                              iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e1b8/*=sen_cout*/);
                              if (iVar1 == 0) {
                                local_6c = 0x1eb;
                                uVar10 = 0x55cb;
                                iVar3 = 0;
                                iVar13 = 0;
                                iVar11 = 0;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar7 = 0;
                                local_68 = 0;
                                goto LAB_000bc594;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(iVar2);
                              iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,iVar1);
                              if (iVar2 == 0) {
                                local_6c = 0x1eb;
                                uVar10 = 0x55ce;
                                iVar3 = 0;
                                iVar13 = 0;
                                iVar11 = 0;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar7 = 0;
                                local_68 = 0;
                                goto LAB_000bc594;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                              uVar10 = *(undefined4 *)(iVar2 + 4);
                              iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyList_Type);
                              if ((iVar1 == 0) &&
                                 (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyTuple_Type,&__DT_PLTGOT,
                                                       &PyTuple_Type,&PyTuple_Type), iVar1 == 0)) {
                                iVar1 = PyObject_GetIter(iVar2);
                                if (iVar1 == 0) {
                                  local_6c = 0x1eb;
                                  uVar10 = 0x55d5;
                                  iVar3 = 0;
                                  iVar13 = 0;
                                  iVar11 = 0;
                                  iVar4 = 0;
                                  iVar5 = 0;
                                  iVar7 = 0;
                                  local_68 = 0;
                                  goto LAB_000bc594;
                                }
                                local_4c = *(code **)(*(int *)(iVar1 + 4) + 0x70);
                                if (local_4c == (code *)0x0) {
                                  iVar13 = 0;
                                  local_6c = 0x1eb;
                                  uVar10 = 0x55d7;
                                  iVar7 = 0;
                                  iVar5 = 0;
                                  local_68 = 0;
                                  iVar11 = 0;
                                  iVar4 = 0;
                                  iVar3 = 0;
                                  goto LAB_000bc594;
                                }
                                local_58 = -1;
                              }
                              else {
                                FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                local_58 = 0;
                                local_4c = (code *)0x0;
                                iVar1 = iVar2;
                              }
                              local_68 = 0;
                              FUN_00026bb0/*=Py_DECREF*/(iVar2);
                              goto LAB_000bc314;
                            }
                          }
                          FUN_00027104/*=Py_XDECREF*/(local_64);
                          iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/);
                          local_64 = iVar2;
                          if (iVar3 == 0) {
                            local_6c = 0x1e9;
                            uVar10 = 0x5590;
                            iVar2 = 0;
                            iVar13 = 0;
                            iVar11 = 0;
                            iVar4 = 0;
                            iVar5 = 0;
                            iVar7 = 0;
                            local_68 = 0;
                            goto LAB_000bc594;
                          }
                          iVar4 = FUN_0002e468(iVar3,iVar2);
                          if (iVar4 == 0) {
                            local_6c = 0x1e9;
                            uVar10 = 0x5592;
                            iVar2 = 0;
                            iVar13 = 0;
                            iVar11 = 0;
                            iVar5 = 0;
                            iVar7 = 0;
                            local_68 = 0;
                            goto LAB_000bc594;
                          }
                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                          iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015dac8/*=close*/);
                          if (iVar3 == 0) {
                            uVar10 = 0x5595;
                            local_6c = 0x1e9;
                            iVar2 = 0;
                            iVar13 = 0;
                            iVar11 = 0;
                            iVar5 = 0;
                            iVar7 = 0;
                            local_68 = 0;
                            goto LAB_000bc594;
                          }
                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
                          iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type,
                                               &__DT_PLTGOT,iVar3,&PyMethod_Type);
                          if ((iVar2 == 0) || (iVar2 = *(int *)(iVar3 + 0xc), iVar2 == 0)) {
                            iVar2 = 0;
                            local_68 = FUN_0004adcc(iVar3);
                          }
                          else {
                            iVar11 = *(int *)(iVar3 + 8);
                            FUN_00027a8c/*=Py_INCREF*/(iVar2);
                            FUN_00027a8c/*=Py_INCREF*/(iVar11);
                            FUN_00026bb0/*=Py_DECREF*/(iVar3);
                            local_68 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar11,iVar2);
                            iVar3 = iVar11;
                          }
                          FUN_00027104/*=Py_XDECREF*/(iVar2);
                          if (local_68 == 0) goto LAB_000bde18;
                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                          FUN_00026bb0/*=Py_DECREF*/(local_68);
                          goto LAB_000bc048;
                        }
                        iVar1 = PyObject_GetIter(iVar2);
                        if (iVar1 == 0) {
                          local_6c = 0x1e8;
                          uVar10 = 0x5562;
                          iVar3 = 0;
                          iVar13 = 0;
                          iVar11 = 0;
                          iVar4 = 0;
                          iVar5 = 0;
                          iVar7 = 0;
                          local_68 = 0;
                          local_64 = 0;
                        }
                        else {
                          pcVar12 = *(code **)(*(int *)(iVar1 + 4) + 0x70);
                          if (pcVar12 != (code *)0x0) {
                            iVar13 = -1;
                            goto LAB_000bc028;
                          }
                          local_6c = 0x1e8;
                          uVar10 = 0x5564;
                          iVar3 = 0;
                          iVar13 = 0;
                          iVar11 = 0;
                          iVar4 = 0;
                          iVar5 = 0;
                          iVar7 = 0;
                          local_68 = 0;
                          local_64 = 0;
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
  goto LAB_000bc594;
LAB_000bec7c:
  local_6c = 0x1f9;
  uVar10 = 0x589a;
  iVar3 = 0;
  iVar13 = 0;
  iVar11 = 0;
  iVar4 = 0;
  iVar1 = 0;
  iVar5 = 0;
  local_68 = 0;
  goto LAB_000bc594;
LAB_000bc314:
  iVar2 = local_64;
  if (local_4c == (code *)0x0) {
    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyList_Type);
    if (iVar3 == 0) {
      if (*(int *)(iVar1 + 8) <= local_58) goto LAB_000bc6a0;
      iVar3 = *(int *)(iVar1 + local_58 * 4 + 0xc);
    }
    else {
      if (*(int *)(iVar1 + 8) <= local_58) goto LAB_000bc6a0;
      iVar3 = *(int *)(*(int *)(iVar1 + 0xc) + local_58 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/(iVar3);
    local_58 = local_58 + 1;
  }
  else {
    iVar3 = (*local_4c)(iVar1);
    if (iVar3 == 0) {
      iVar2 = PyErr_Occurred();
      if (iVar2 == 0) goto LAB_000bc6a0;
      iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
      if (iVar2 == 0) {
        local_6c = 0x1eb;
        uVar10 = 0x55f3;
        iVar2 = 0;
        iVar3 = 0;
        iVar13 = 0;
        iVar11 = 0;
        iVar4 = 0;
        iVar5 = 0;
        iVar7 = 0;
        goto LAB_000bc594;
      }
      PyErr_Clear();
LAB_000bc6a0:
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      goto LAB_000bc6ac;
    }
  }
  local_64 = iVar3;
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eb44 && *(int *)(DAT_0015da8c + 0x10) == DAT_0015eb40
     ) {
    if (DAT_0015eb48 == 0) {
      iVar3 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015e41c/*=os*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar3 = DAT_0015eb48;
    }
  }
  else {
    iVar3 = FUN_000283f4(DAT_0015e41c/*=os*/,&DAT_0015eb40,&DAT_0015eb48);
  }
  if (iVar3 == 0) {
    local_6c = 0x1ed;
    uVar10 = 0x5603;
    iVar2 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015dcbc/*=path*/);
  if (iVar4 == 0) {
    local_6c = 0x1ed;
    uVar10 = 0x5605;
    iVar2 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015e420/*=join*/);
  if (iVar3 == 0) {
    local_6c = 0x1ed;
    uVar10 = 0x5608;
    iVar2 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar4);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eb54 && *(int *)(DAT_0015da8c + 0x10) == DAT_0015eb50
     ) {
    if (DAT_0015eb58 == 0) {
      iVar11 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015e41c/*=os*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar11 = DAT_0015eb58;
    }
  }
  else {
    iVar11 = FUN_000283f4(DAT_0015e41c/*=os*/,&DAT_0015eb50,&DAT_0015eb58);
  }
  if (iVar11 == 0) {
    local_6c = 0x1ed;
    uVar10 = 0x560b;
    iVar2 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar11,DAT_0015e664/*=getcwd*/);
  if (iVar5 == 0) {
    local_6c = 0x1ed;
    uVar10 = 0x560d;
    iVar2 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar11);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar5 + 4),&PyMethod_Type);
  if ((iVar2 == 0) || (iVar2 = *(int *)(iVar5 + 0xc), iVar2 == 0)) {
    iVar2 = 0;
    iVar4 = FUN_0004adcc(iVar5);
  }
  else {
    iVar13 = *(int *)(iVar5 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar2);
    FUN_00027a8c/*=Py_INCREF*/(iVar13);
    FUN_00026bb0/*=Py_DECREF*/(iVar5);
    iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar13,iVar2);
    iVar5 = iVar13;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  if (iVar4 == 0) {
    local_6c = 0x1ed;
    uVar10 = 0x561c;
    iVar2 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type);
  if (iVar2 == 0) {
    iVar2 = 0;
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)(iVar3 + 0xc);
    if (iVar5 == 0) {
      iVar2 = 0;
    }
    else {
      iVar13 = *(int *)(iVar3 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(iVar13);
      iVar2 = 1;
      FUN_00026bb0/*=Py_DECREF*/(iVar3);
      iVar3 = iVar13;
    }
  }
  iVar11 = iVar2 + 2;
  uVar10 = *(undefined4 *)(iVar3 + 4);
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
  if (iVar13 == 0) {
    puVar9 = &PyCFunction_Type;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyCFunction_Type);
    if (((iVar13 != 0) || (iVar13 = PyType_IsSubtype(uVar10,puVar9), iVar13 != 0)) &&
       ((*(uint *)(*(int *)(iVar3 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_30[1] = DAT_0015e148/*=apax_data*/;
      local_30[0] = iVar4;
      iVar6 = FUN_000260b8(iVar3,local_30 + -iVar2,iVar11);
      if (iVar6 != 0) goto LAB_000bcce0;
      local_6c = 0x1ed;
      uVar10 = 0x5637;
      iVar2 = 0;
      iVar13 = 0;
      iVar11 = 0;
      iVar7 = 0;
      goto LAB_000bc594;
    }
    iVar11 = PyTuple_New(iVar11);
    if (iVar11 == 0) {
      local_6c = 0x1ed;
      uVar10 = 0x563e;
      iVar2 = 0;
      iVar13 = 0;
      iVar7 = 0;
      goto LAB_000bc594;
    }
    iVar2 = iVar11 + iVar2 * 4;
    if (iVar5 != 0) {
      *(int *)(iVar11 + 0xc) = iVar5;
    }
    iVar13 = DAT_0015e148/*=apax_data*/;
    *(int *)(iVar2 + 0xc) = iVar4;
    FUN_00027a8c/*=Py_INCREF*/(iVar13);
    *(int *)(iVar2 + 0x10) = DAT_0015e148/*=apax_data*/;
    iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar3,iVar11,0);
    if (iVar6 == 0) {
      local_6c = 0x1ed;
      uVar10 = 0x5649;
      iVar2 = 0;
      iVar13 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar7 = 0;
      goto LAB_000bc594;
    }
  }
  else {
    local_30[1] = DAT_0015e148/*=apax_data*/;
    local_30[0] = iVar4;
    iVar6 = FUN_0002e684(iVar3,local_30 + -iVar2,iVar11);
    if (iVar6 == 0) {
      uVar10 = 0x562e;
      local_6c = 0x1ed;
      iVar2 = 0;
      iVar13 = 0;
      iVar11 = 0;
      iVar7 = 0;
      goto LAB_000bc594;
    }
LAB_000bcce0:
    FUN_00027104/*=Py_XDECREF*/(iVar5);
    iVar11 = iVar4;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar11);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eb64 && *(int *)(DAT_0015da8c + 0x10) == DAT_0015eb60
     ) {
    if (DAT_0015eb68 == 0) {
      iVar3 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015e41c/*=os*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar3 = DAT_0015eb68;
    }
  }
  else {
    iVar3 = FUN_000283f4(DAT_0015e41c/*=os*/,&DAT_0015eb60,&DAT_0015eb68);
  }
  local_68 = iVar6;
  if (iVar3 == 0) {
    local_6c = 0x1ee;
    uVar10 = 0x5658;
    iVar2 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015dcbc/*=path*/);
  if (iVar11 == 0) {
    local_6c = 0x1ee;
    uVar10 = 0x565a;
    iVar2 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar11,DAT_0015e67c/*=exists*/);
  if (iVar3 == 0) {
    local_6c = 0x1ee;
    uVar10 = 0x565d;
    iVar2 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar11);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type);
  if ((iVar2 == 0) || (iVar13 = *(int *)(iVar3 + 0xc), iVar13 == 0)) {
    iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar3,iVar6);
    iVar13 = 0;
  }
  else {
    iVar11 = *(int *)(iVar3 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar13);
    FUN_00027a8c/*=Py_INCREF*/(iVar11);
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
    iVar2 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar11,iVar13,iVar6);
    iVar3 = iVar11;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar13);
  if (iVar2 == 0) {
    local_6c = 0x1ee;
    uVar10 = 0x566c;
    iVar13 = 0;
    iVar11 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar2);
  if (iVar3 < 0) {
    iVar13 = 0;
    local_6c = 0x1ee;
    uVar10 = 0x566f;
    iVar7 = 0;
    iVar5 = 0;
    iVar11 = 0;
    iVar4 = 0;
    iVar3 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  if (iVar3 == 0) {
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eb74 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015eb70) {
      if (DAT_0015eb78 == 0) {
        iVar3 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015e41c/*=os*/);
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/();
        iVar3 = DAT_0015eb78;
      }
    }
    else {
      iVar3 = FUN_000283f4(DAT_0015e41c/*=os*/,&DAT_0015eb70,&DAT_0015eb78);
    }
    if (iVar3 == 0) {
      local_6c = 0x1ef;
      uVar10 = 0x567b;
      iVar2 = 0;
      iVar13 = 0;
      iVar11 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar7 = 0;
      goto LAB_000bc594;
    }
    iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e68c/*=mkdir*/);
    if (iVar11 == 0) {
      local_6c = 0x1ef;
      uVar10 = 0x567d;
      iVar2 = 0;
      iVar13 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar7 = 0;
      goto LAB_000bc594;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar11 + 4),&PyMethod_Type);
    if ((iVar2 == 0) || (iVar2 = *(int *)(iVar11 + 0xc), iVar2 == 0)) {
      iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar11,iVar6);
      iVar2 = 0;
    }
    else {
      iVar13 = *(int *)(iVar11 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar2);
      FUN_00027a8c/*=Py_INCREF*/(iVar13);
      FUN_00026bb0/*=Py_DECREF*/(iVar11);
      iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar13,iVar2,iVar6);
      iVar11 = iVar13;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar2);
    if (iVar3 == 0) {
      local_6c = 0x1ef;
      uVar10 = 0x568c;
      iVar2 = 0;
      iVar3 = 0;
      iVar13 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar7 = 0;
      goto LAB_000bc594;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar11);
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
  }
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eb84 && *(int *)(DAT_0015da8c + 0x10) == DAT_0015eb80
     ) {
    if (DAT_0015eb88 == 0) {
      iVar11 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015e41c/*=os*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar11 = DAT_0015eb88;
    }
  }
  else {
    iVar11 = FUN_000283f4(DAT_0015e41c/*=os*/,&DAT_0015eb80,&DAT_0015eb88);
  }
  if (iVar11 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56a1;
    iVar2 = 0;
    iVar3 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar11,DAT_0015dcbc/*=path*/);
  if (iVar3 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56a3;
    iVar2 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar11);
  iVar11 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e420/*=join*/);
  if (iVar11 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56a6;
    iVar2 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eb94 && *(int *)(DAT_0015da8c + 0x10) == DAT_0015eb90
     ) {
    if (DAT_0015eb98 == 0) {
      iVar5 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcd4/*=datetime*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar5 = DAT_0015eb98;
    }
  }
  else {
    iVar5 = FUN_000283f4(DAT_0015dcd4/*=datetime*/,&DAT_0015eb90,&DAT_0015eb98);
  }
  if (iVar5 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56a9;
    iVar2 = 0;
    iVar3 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015dcd4/*=datetime*/);
  if (iVar7 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56ab;
    iVar2 = 0;
    iVar3 = 0;
    iVar13 = 0;
    iVar4 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar7,DAT_0015e6bc/*=now*/);
  if (iVar5 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56ae;
    iVar2 = 0;
    iVar3 = 0;
    iVar13 = 0;
    iVar4 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar7);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar5 + 4),&PyMethod_Type);
  if ((iVar2 == 0) || (iVar2 = *(int *)(iVar5 + 0xc), iVar2 == 0)) {
    iVar2 = 0;
    iVar4 = FUN_0004adcc(iVar5);
  }
  else {
    iVar3 = *(int *)(iVar5 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar2);
    FUN_00027a8c/*=Py_INCREF*/(iVar3);
    FUN_00026bb0/*=Py_DECREF*/(iVar5);
    iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar3,iVar2);
    iVar5 = iVar3;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  if (iVar4 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56bd;
    iVar2 = 0;
    iVar3 = 0;
    iVar13 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015e6c0/*=strftime*/);
  if (iVar5 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56c0;
    iVar2 = 0;
    iVar3 = 0;
    iVar13 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar4);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar5 + 4),&PyMethod_Type);
  if ((iVar2 == 0) || (iVar2 = *(int *)(iVar5 + 0xc), iVar2 == 0)) {
    iVar2 = 0;
    iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar5,DAT_0015e6c4/*=%Y-%m-%d_%H-%M-%S*/);
  }
  else {
    iVar13 = *(int *)(iVar5 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar2);
    FUN_00027a8c/*=Py_INCREF*/(iVar13);
    FUN_00026bb0/*=Py_DECREF*/(iVar5);
    iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar13,iVar2,DAT_0015e6c4/*=%Y-%m-%d_%H-%M-%S*/);
    iVar5 = iVar13;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  if (iVar3 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56cf;
    iVar2 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  puVar9 = DAT_0015eb9c/*=_CH%d.txt*/;
  if (DAT_0015eb9c/*=_CH%d.txt*/ == &_Py_NoneStruct) {
LAB_000bd334:
    iVar5 = PyNumber_Remainder(puVar9,local_64);
  }
  else {
    iVar13 = *(int *)(local_64 + 4);
    iVar2 = FUN_00029378(*(undefined4 *)(iVar13 + 0x54),0x10000000);
    if ((iVar2 != 0) &&
       (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar13,&PyUnicode_Type,&__DT_PLTGOT,&PyUnicode_Type,&PyUnicode_Type),
       iVar2 == 0)) goto LAB_000bd334;
    iVar5 = PyUnicode_Format(puVar9,local_64);
  }
  if (iVar5 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56d2;
    iVar2 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  iVar4 = PyNumber_Add(iVar3,iVar5);
  if (iVar4 == 0) {
    local_6c = 0x1f0;
    uVar10 = 0x56d4;
    iVar2 = 0;
    iVar13 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar11 + 4),&PyMethod_Type);
  if (iVar2 == 0) {
    iVar2 = 0;
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)(iVar11 + 0xc);
    if (iVar5 == 0) {
      iVar2 = 0;
    }
    else {
      iVar3 = *(int *)(iVar11 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(iVar3);
      iVar2 = 1;
      FUN_00026bb0/*=Py_DECREF*/(iVar11);
      iVar11 = iVar3;
    }
  }
  uVar10 = *(undefined4 *)(iVar11 + 4);
  iVar13 = iVar2 + 2;
  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
  if (iVar3 == 0) {
    puVar9 = &PyCFunction_Type;
    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyCFunction_Type);
    if (((iVar3 != 0) || (iVar3 = PyType_IsSubtype(uVar10,puVar9), iVar3 != 0)) &&
       ((*(uint *)(*(int *)(iVar11 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_30[0] = iVar6;
      local_30[1] = iVar4;
      local_68 = FUN_000260b8(iVar11,local_30 + -iVar2,iVar13);
      if (local_68 != 0) goto LAB_000bd430;
      local_6c = 0x1f0;
      uVar10 = 0x56f0;
      iVar2 = 0;
      iVar3 = 0;
      iVar13 = 0;
      iVar7 = 0;
      local_68 = iVar6;
      goto LAB_000bc594;
    }
    iVar3 = PyTuple_New(iVar13);
    if (iVar3 == 0) {
      local_6c = 0x1f0;
      uVar10 = 0x56f7;
      iVar2 = 0;
      iVar13 = 0;
      iVar7 = 0;
      goto LAB_000bc594;
    }
    if (iVar5 != 0) {
      *(int *)(iVar3 + 0xc) = iVar5;
    }
    iVar2 = iVar3 + iVar2 * 4;
    FUN_00027a8c/*=Py_INCREF*/(iVar6);
    *(int *)(iVar2 + 0x10) = iVar4;
    *(int *)(iVar2 + 0xc) = iVar6;
    local_68 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar11,iVar3,0);
    if (local_68 == 0) {
      local_6c = 0x1f0;
      uVar10 = 0x5702;
      iVar2 = 0;
      iVar13 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar7 = 0;
      local_68 = iVar6;
      goto LAB_000bc594;
    }
  }
  else {
    local_30[0] = iVar6;
    local_30[1] = iVar4;
    local_68 = FUN_0002e684(iVar11,local_30 + -iVar2,iVar13);
    if (local_68 == 0) {
      local_6c = 0x1f0;
      uVar10 = 0x56e7;
      iVar2 = 0;
      iVar3 = 0;
      iVar13 = 0;
      iVar7 = 0;
      local_68 = iVar6;
      goto LAB_000bc594;
    }
LAB_000bd430:
    FUN_00027104/*=Py_XDECREF*/(iVar5);
    iVar3 = iVar4;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  FUN_00026bb0/*=Py_DECREF*/(iVar11);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/);
  if (iVar2 == 0) {
    local_6c = 0x1f1;
    uVar10 = 0x5711;
    iVar3 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  iVar11 = PyTuple_New(2);
  if (iVar11 == 0) {
    local_6c = 0x1f1;
    uVar10 = 0x5713;
    iVar3 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00027a8c/*=Py_INCREF*/(local_68);
  uVar10 = DAT_0015e234/*=w*/;
  *(int *)(iVar11 + 0xc) = local_68;
  FUN_00027a8c/*=Py_INCREF*/(uVar10);
  *(undefined4 *)(iVar11 + 0x10) = DAT_0015e234/*=w*/;
  iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc34,iVar11,0);
  if (iVar3 == 0) {
    local_6c = 0x1f1;
    uVar10 = 0x571b;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar11);
  iVar13 = FUN_000304e0(iVar2,iVar3);
  if (iVar13 == -1) {
    iVar13 = 0;
    iVar7 = 0;
    local_6c = 0x1f1;
    uVar10 = 0x571e;
    iVar5 = 0;
    iVar11 = 0;
    iVar4 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/);
  if (iVar2 == 0) {
    local_6c = 0x1f2;
    uVar10 = 0x5729;
    iVar3 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  iVar11 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar2,0xffffffff,1);
  if (iVar11 == 0) {
    local_6c = 0x1f2;
    uVar10 = 0x572b;
    iVar3 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar11,DAT_0015e15c/*=write*/);
  if (iVar2 == 0) {
    local_6c = 0x1f2;
    uVar10 = 0x572e;
    iVar3 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar11);
  puVar9 = &PyMethod_Type;
  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
  if ((iVar3 == 0) || (iVar3 = *(int *)(iVar2 + 0xc), iVar3 == 0)) {
    iVar3 = 0;
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,DAT_0015eba0/*=Time\tData\tEpsd\t*/);
  }
  else {
    iVar11 = *(int *)(iVar2 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar3);
    FUN_00027a8c/*=Py_INCREF*/(iVar11);
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar11,iVar3,DAT_0015eba0/*=Time\tData\tEpsd\t*/);
    iVar2 = iVar11;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  if (iVar13 == 0) {
    local_6c = 0x1f2;
    uVar10 = 0x573d;
    iVar3 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/);
  if (iVar2 == 0) {
    local_6c = 499;
    uVar10 = 0x5749;
    iVar3 = 0;
    iVar13 = 0;
    iVar11 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  iVar11 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar2,0xffffffff,1);
  if (iVar11 == 0) {
    local_6c = 499;
    uVar10 = 0x574b;
    iVar3 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar11,DAT_0015e15c/*=write*/);
  if (iVar2 == 0) {
    local_6c = 499;
    uVar10 = 0x574e;
    iVar3 = 0;
    iVar13 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar7 = 0;
    goto LAB_000bc594;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar11);
  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),puVar9);
  if ((iVar3 == 0) || (iVar3 = *(int *)(iVar2 + 0xc), iVar3 == 0)) {
    iVar3 = 0;
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,DAT_0015e1b0/*=\n*/);
  }
  else {
    iVar11 = *(int *)(iVar2 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar3);
    FUN_00027a8c/*=Py_INCREF*/(iVar11);
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar11,iVar3,DAT_0015e1b0/*=\n*/);
    iVar2 = iVar11;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  if (iVar13 == 0) goto LAB_000be5a4;
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  goto LAB_000bc314;
LAB_000be5a4:
  local_6c = 499;
  uVar10 = 0x575d;
  iVar3 = 0;
  iVar13 = 0;
  iVar11 = 0;
  iVar4 = 0;
  iVar5 = 0;
  iVar7 = 0;
  goto LAB_000bc594;
LAB_000bde18:
  uVar10 = 0x55a4;
  local_6c = 0x1e9;
  iVar2 = 0;
  iVar13 = 0;
  iVar11 = 0;
  iVar4 = 0;
  iVar5 = 0;
  iVar7 = 0;
LAB_000bc594:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  puVar9 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar11);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar7);
  FUN_00027104/*=Py_XDECREF*/(iVar13);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax.cmd_WAVE_APAX",uVar10,local_6c,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_000bca6c:
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  FUN_00027104/*=Py_XDECREF*/(local_64);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  return puVar9;
}

