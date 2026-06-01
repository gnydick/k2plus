/* FUN_0008b314 @ 0008b314 */

undefined *
FUN_0008b314(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  code *pcVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  int iVar13;
  undefined4 uVar14;
  int iVar15;
  int local_60;
  int local_5c;
  int local_58;
  code *local_54;
  undefined4 local_50;
  int local_30 [3];
  
  FUN_00027a8c/*=Py_INCREF*/(DAT_0015e440/*=G1*/);
  iVar13 = DAT_0015e440/*=G1*/;
  iVar2 = PyList_New(4);
  if (iVar2 == 0) {
    uVar9 = 0xbe0d;
    iVar3 = 0;
    iVar4 = 0;
    local_60 = 0;
    local_5c = 0;
  }
  else {
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015e7e0/*=X*/);
    **(undefined4 **)(iVar2 + 0xc) = DAT_0015e7e0/*=X*/;
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015e7e4/*=Y*/);
    uVar9 = DAT_0015d174/*=Z*/;
    *(undefined4 *)(*(int *)(iVar2 + 0xc) + 4) = DAT_0015e7e4/*=Y*/;
    FUN_00027a8c/*=Py_INCREF*/(uVar9);
    uVar9 = DAT_0015e7e8/*=E*/;
    *(undefined4 *)(*(int *)(iVar2 + 0xc) + 8) = DAT_0015d174/*=Z*/;
    FUN_00027a8c/*=Py_INCREF*/(uVar9);
    *(undefined4 *)(*(int *)(iVar2 + 0xc) + 0xc) = DAT_0015e7e8/*=E*/;
    iVar3 = PyTuple_New(2);
    if (iVar3 == 0) {
      uVar9 = 0xbe1b;
      iVar4 = 0;
      local_60 = 0;
      local_5c = 0;
    }
    else {
      *(int *)(iVar3 + 0xc) = iVar2;
      FUN_00027a8c/*=Py_INCREF*/(param_2);
      *(undefined4 *)(iVar3 + 0x10) = param_2;
      iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc44,iVar3,0);
      if (iVar2 == 0) {
        uVar9 = 0xbe23;
        iVar4 = 0;
        local_60 = 0;
        local_5c = 0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(iVar3);
        uVar9 = *(undefined4 *)(iVar2 + 4);
        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyList_Type);
        if ((iVar3 != 0) || (iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyTuple_Type), iVar3 != 0)) {
          FUN_00027a8c/*=Py_INCREF*/(iVar2);
          local_58 = 0;
          local_54 = (code *)0x0;
          iVar3 = iVar2;
LAB_0008b444:
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          local_5c = 0;
          local_60 = 0;
LAB_0008b46c:
          if (local_54 == (code *)0x0) {
            iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyList_Type);
            if (iVar2 == 0) {
              if (local_58 < *(int *)(iVar3 + 8)) {
                iVar2 = *(int *)(iVar3 + local_58 * 4 + 0xc);
                goto LAB_0008b4a4;
              }
            }
            else if (local_58 < *(int *)(iVar3 + 8)) {
              iVar2 = *(int *)(*(int *)(iVar3 + 0xc) + local_58 * 4);
LAB_0008b4a4:
              FUN_00027a8c/*=Py_INCREF*/(iVar2);
              local_58 = local_58 + 1;
              goto LAB_0008b4b8;
            }
          }
          else {
            iVar2 = (*local_54)(iVar3);
            if (iVar2 != 0) {
LAB_0008b4b8:
              uVar9 = *(undefined4 *)(iVar2 + 4);
              iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyTuple_Type);
              if ((iVar4 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyList_Type), iVar5 == 0)) {
                iVar4 = PyObject_GetIter(iVar2);
                if (iVar4 == 0) {
                  uVar9 = 0xbe69;
                  goto LAB_0008bbd0;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                pcVar8 = *(code **)(*(int *)(iVar4 + 4) + 0x70);
                piVar12 = (int *)(*pcVar8)(iVar4);
                local_50 = 0;
                if (piVar12 != (int *)0x0) {
                  iVar15 = (*pcVar8)(iVar4);
                  if (iVar15 != 0) {
                    uVar9 = (*pcVar8)(iVar4);
                    iVar2 = FUN_00029b70(uVar9,2);
                    if (-1 < iVar2) {
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                      goto LAB_0008b974;
                    }
                    uVar14 = 0x505;
                    uVar9 = 0xbe71;
                    iVar2 = 0;
                    iVar5 = (int)piVar12;
                    goto LAB_0008b524;
                  }
                  local_50 = 1;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar4);
                iVar2 = FUN_00029ae4();
                if (iVar2 == 0) {
                  FUN_0002662c(local_50);
                }
                uVar14 = 0x505;
                uVar9 = 0xbe79;
                iVar6 = iVar13;
LAB_0008ba98:
                iVar2 = 0;
                iVar4 = iVar2;
                iVar5 = (int)piVar12;
                iVar15 = iVar2;
                iVar13 = iVar6;
                goto LAB_0008b524;
              }
              iVar5 = *(int *)(iVar2 + 8);
              if (iVar5 != 2) {
                if (iVar5 < 3) {
                  if (-1 < iVar5) {
                    FUN_0002662c();
                  }
                }
                else {
                  FUN_000265fc(2);
                }
                uVar14 = 0x505;
                uVar9 = 0xbe54;
                iVar4 = 0;
                iVar5 = 0;
                iVar15 = 0;
                goto LAB_0008b524;
              }
              piVar12 = *(int **)(iVar2 + 0xc);
              if (iVar4 == 0) {
                iVar15 = piVar12[1];
                piVar12 = (int *)*piVar12;
              }
              else {
                iVar15 = *(int *)(iVar2 + 0x10);
              }
              FUN_00027a8c/*=Py_INCREF*/(piVar12);
              FUN_00027a8c/*=Py_INCREF*/(iVar15);
              FUN_00026bb0/*=Py_DECREF*/(iVar2);
LAB_0008b974:
              FUN_00027104/*=Py_XDECREF*/(local_60);
              FUN_00027104/*=Py_XDECREF*/(local_5c);
              iVar2 = PyTuple_New(2);
              local_60 = (int)piVar12;
              local_5c = iVar15;
              if (iVar2 == 0) {
                uVar9 = 0xbe88;
                iVar15 = 0;
                goto LAB_0008bcb8;
              }
              FUN_00027a8c/*=Py_INCREF*/(piVar12);
              *(int **)(iVar2 + 0xc) = piVar12;
              FUN_00027a8c/*=Py_INCREF*/(iVar15);
              *(int *)(iVar2 + 0x10) = iVar15;
              iVar15 = PyUnicode_Format(DAT_0015e7ec/*= %s%.2f*/,iVar2);
              if (iVar15 == 0) {
                uVar9 = 0xbe90;
                goto LAB_0008bcb8;
              }
              FUN_00026bb0/*=Py_DECREF*/(iVar2);
              iVar2 = PyNumber_InPlaceAdd(iVar13,iVar15);
              if (iVar2 == 0) goto LAB_0008bcd8;
              FUN_00026bb0/*=Py_DECREF*/(iVar15);
              FUN_00026bb0/*=Py_DECREF*/(iVar13);
              iVar13 = iVar2;
              goto LAB_0008b46c;
            }
            iVar4 = PyErr_Occurred();
            if (iVar4 != 0) {
              iVar4 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar4,PyExc_StopIteration);
              if (iVar4 != 0) {
                PyErr_Clear();
                goto LAB_0008b5ec;
              }
              uVar9 = 0xbe48;
              iVar4 = 0;
              goto LAB_0008bbd0;
            }
          }
LAB_0008b5ec:
          FUN_00026bb0/*=Py_DECREF*/(iVar3);
          iVar3 = PyNumber_Multiply(param_3,DAT_0015dbd8);
          puVar1 = DAT_0015e7f0/*= F%.2f*/;
          if (iVar3 == 0) {
            uVar9 = 0xbeaa;
            iVar2 = 0;
          }
          else {
            puVar7 = &_Py_NoneStruct;
            if (DAT_0015e7f0/*= F%.2f*/ == &_Py_NoneStruct) {
LAB_0008baa0:
              iVar2 = PyNumber_Remainder(puVar1,iVar3);
            }
            else {
              iVar4 = *(int *)(iVar3 + 4);
              iVar2 = FUN_00029378(*(undefined4 *)(iVar4 + 0x54),0x10000000);
              if ((iVar2 != 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar4,&PyUnicode_Type), iVar2 == 0))
              goto LAB_0008baa0;
              iVar2 = PyUnicode_Format(puVar1,iVar3);
            }
            if (iVar2 == 0) {
              uVar9 = 0xbeac;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(iVar3);
              iVar6 = PyNumber_InPlaceAdd(iVar13,iVar2);
              if (iVar6 != 0) {
                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                FUN_00026bb0/*=Py_DECREF*/(iVar13);
                iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(param_5);
                iVar13 = iVar6;
                if (iVar2 < 0) {
                  iVar4 = 0;
                  uVar9 = 0xbebc;
                  uVar14 = 0x508;
                  iVar2 = 0;
                  iVar3 = iVar4;
                  iVar5 = 0;
                  iVar15 = iVar4;
                  goto LAB_0008b524;
                }
                if (iVar2 != 0) {
                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
                  if (iVar2 == 0) {
                    uVar9 = 0xbec6;
                    iVar4 = 0;
                    iVar5 = 0;
                    iVar15 = 0;
                  }
                  else {
                    iVar15 = PyNumber_Add(DAT_0015e7f4/*=Start Move, gcmd=*/,iVar6);
                    if (iVar15 == 0) {
                      uVar9 = 0xbec8;
                      iVar4 = 0;
                      iVar5 = 0;
                    }
                    else {
                      iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
                      iVar3 = iVar2;
                      if (iVar4 == 0) {
                        iVar11 = 0;
                        iVar5 = 0;
                      }
                      else {
                        iVar5 = *(int *)(iVar2 + 0xc);
                        if (iVar5 == 0) {
                          iVar11 = 0;
                        }
                        else {
                          iVar3 = *(int *)(iVar2 + 8);
                          iVar11 = 1;
                          FUN_00027a8c/*=Py_INCREF*/(iVar5);
                          FUN_00027a8c/*=Py_INCREF*/(iVar3);
                          FUN_00026bb0/*=Py_DECREF*/(iVar2);
                        }
                      }
                      iVar10 = iVar11 + 2;
                      uVar9 = *(undefined4 *)(iVar3 + 4);
                      iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyFunction_Type);
                      iVar2 = iVar3;
                      if (iVar4 == 0) {
                        iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyCFunction_Type);
                        if (((iVar4 == 0) &&
                            (iVar4 = PyType_IsSubtype(uVar9,&PyCFunction_Type), iVar4 == 0)) ||
                           ((*(uint *)(*(int *)(iVar3 + 8) + 8) & 0xffffff8d) != 0x80)) {
                          iVar4 = PyTuple_New(iVar10);
                          if (iVar4 == 0) {
                            uVar9 = 0xbee9;
                          }
                          else {
                            iVar11 = iVar4 + iVar11 * 4;
                            if (iVar5 != 0) {
                              *(int *)(iVar4 + 0xc) = iVar5;
                            }
                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015e7f8/*=PRTOUCH_MOVE*/);
                            iVar5 = DAT_0015e7f8/*=PRTOUCH_MOVE*/;
                            *(int *)(iVar11 + 0x10) = iVar15;
                            *(int *)(iVar11 + 0xc) = iVar5;
                            iVar11 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar3,iVar4,0);
                            if (iVar11 != 0) goto LAB_0008b7c8;
                            uVar9 = 0xbef4;
                            iVar5 = 0;
                            iVar15 = 0;
                          }
                        }
                        else {
                          local_30[0] = DAT_0015e7f8/*=PRTOUCH_MOVE*/;
                          local_30[1] = iVar15;
                          iVar11 = FUN_000260b8(iVar3,local_30 + -iVar11,iVar10);
                          if (iVar11 != 0) goto LAB_0008b7bc;
                          uVar9 = 0xbee2;
                          iVar4 = 0;
                        }
                      }
                      else {
                        local_30[0] = DAT_0015e7f8/*=PRTOUCH_MOVE*/;
                        local_30[1] = iVar15;
                        iVar11 = FUN_0002e684(iVar3,local_30 + -iVar11,iVar10);
                        if (iVar11 != 0) {
LAB_0008b7bc:
                          FUN_00027104/*=Py_XDECREF*/(iVar5);
                          iVar4 = iVar15;
LAB_0008b7c8:
                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                          FUN_00026bb0/*=Py_DECREF*/(iVar11);
                          goto LAB_0008b7dc;
                        }
                        uVar9 = 0xbed9;
                        iVar4 = 0;
                      }
                    }
                  }
                  uVar14 = 0x509;
                  iVar3 = 0;
                  goto LAB_0008b524;
                }
LAB_0008b7dc:
                iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                if (iVar3 == 0) {
                  uVar9 = 0xbf0b;
                  iVar2 = 0;
                  iVar4 = 0;
                }
                else {
                  iVar2 = PyTuple_New(1);
                  if (iVar2 == 0) {
                    uVar9 = 0xbf0d;
                    iVar4 = 0;
                  }
                  else {
                    FUN_00027a8c/*=Py_INCREF*/(iVar6);
                    *(int *)(iVar2 + 0xc) = iVar6;
                    iVar4 = PyDict_New();
                    if (iVar4 == 0) {
                      uVar9 = 0xbf12;
                    }
                    else {
                      iVar5 = PyDict_SetItem(iVar4,DAT_0015d680/*=showlog*/,param_5);
                      if (iVar5 < 0) {
                        uVar9 = 0xbf14;
                        uVar14 = 0x50a;
                        iVar5 = 0;
                        iVar15 = 0;
                        goto LAB_0008b524;
                      }
                      iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar3,iVar2,iVar4);
                      if (iVar5 != 0) {
                        FUN_00026bb0/*=Py_DECREF*/(iVar3);
                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                        FUN_00026bb0/*=Py_DECREF*/(iVar4);
                        FUN_00026bb0/*=Py_DECREF*/(iVar5);
                        iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(param_4);
                        if (iVar2 < 0) {
                          iVar3 = 0;
                          uVar9 = 0xbf23;
                          uVar14 = 0x50b;
                          piVar12 = (int *)iVar3;
                          goto LAB_0008ba98;
                        }
                        if (iVar2 != 0) {
                          iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6c8/*=wait_moves*/);
                          if (iVar4 == 0) {
                            uVar9 = 0xbf2d;
                          }
                          else {
                            iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar4 + 4),&PyMethod_Type);
                            if ((iVar2 == 0) || (iVar2 = *(int *)(iVar4 + 0xc), iVar2 == 0)) {
                              iVar2 = 0;
                              iVar3 = FUN_0004adcc(iVar4);
                            }
                            else {
                              iVar5 = *(int *)(iVar4 + 8);
                              FUN_00027a8c/*=Py_INCREF*/(iVar2);
                              FUN_00027a8c/*=Py_INCREF*/(iVar5);
                              FUN_00026bb0/*=Py_DECREF*/(iVar4);
                              iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar5,iVar2);
                              iVar4 = iVar5;
                            }
                            FUN_00027104/*=Py_XDECREF*/(iVar2);
                            if (iVar3 != 0) {
                              FUN_00026bb0/*=Py_DECREF*/(iVar4);
                              FUN_00026bb0/*=Py_DECREF*/(iVar3);
                              goto LAB_0008b90c;
                            }
                            uVar9 = 0xbf3b;
                          }
                          iVar2 = 0;
                          uVar14 = 0x50c;
                          iVar3 = iVar2;
                          iVar5 = iVar2;
                          iVar15 = iVar2;
                          goto LAB_0008b524;
                        }
LAB_0008b90c:
                        FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                        goto LAB_0008b918;
                      }
                      uVar9 = 0xbf15;
                    }
                  }
                }
                uVar14 = 0x50a;
                iVar5 = 0;
                iVar15 = 0;
                goto LAB_0008b524;
              }
              uVar9 = 0xbeaf;
              iVar3 = 0;
            }
          }
          iVar4 = 0;
          uVar14 = 0x507;
          iVar5 = iVar4;
          iVar15 = iVar4;
          goto LAB_0008b524;
        }
        iVar3 = PyObject_GetIter(iVar2);
        if (iVar3 != 0) {
          local_54 = *(code **)(*(int *)(iVar3 + 4) + 0x70);
          if (local_54 == (code *)0x0) {
            uVar9 = 0xbe2c;
            uVar14 = 0x505;
            iVar4 = 0;
            iVar5 = 0;
            iVar15 = 0;
            local_60 = 0;
            local_5c = 0;
            goto LAB_0008b524;
          }
          local_58 = -1;
          goto LAB_0008b444;
        }
        uVar9 = 0xbe2a;
        iVar4 = 0;
        local_60 = 0;
        local_5c = 0;
      }
    }
  }
LAB_0008bbd0:
  uVar14 = 0x505;
  iVar5 = iVar4;
  iVar15 = iVar4;
  goto LAB_0008b524;
LAB_0008bcd8:
  uVar9 = 0xbe93;
  iVar2 = 0;
LAB_0008bcb8:
  uVar14 = 0x506;
  iVar4 = 0;
  iVar5 = 0;
LAB_0008b524:
  puVar7 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar15);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.gcode_move",uVar9,uVar14,
               "klippy/extras/prtouch_v3_wrapper.py");
  iVar6 = iVar13;
LAB_0008b918:
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00027104/*=Py_XDECREF*/(local_60);
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  return puVar7;
}

