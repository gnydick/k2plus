/* FUN_00037858 @ 00037858 */

int FUN_00037858(code *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  code *pcVar5;
  code *pcVar6;
  code *pcVar7;
  code *pcVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  int iVar11;
  int local_48;
  code *local_44;
  code *local_40;
  int local_3c;
  int local_38;
  
  iVar1 = PyList_New(0);
  pcVar5 = (code *)iVar1;
  if (iVar1 != 0) {
    uVar9 = *(undefined4 *)((int)param_1 + 4);
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyList_Type);
    if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyTuple_Type), iVar2 == 0)) {
      param_1 = (code *)PyObject_GetIter(param_1);
      if (param_1 == (code *)0x0) {
        uVar9 = 0x94a1;
        pcVar7 = (code *)0x0;
        iVar3 = 0;
        local_3c = 0;
        local_38 = 0;
        local_40 = (code *)0;
        goto LAB_00038804;
      }
      local_44 = *(code **)(*(int *)((int)param_1 + 4) + 0x70);
      if (local_44 == (code *)0x0) {
        uVar9 = 0x94a3;
        uVar10 = 0x3f5;
        pcVar7 = (code *)0x0;
        pcVar6 = (code *)0x0;
        iVar3 = 0;
        pcVar8 = (code *)0x0;
        local_48 = 0;
        local_44 = (code *)0x0;
        local_40 = (code *)0x0;
        local_3c = 0;
        local_38 = 0;
        goto LAB_00038808;
      }
      iVar2 = -1;
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/(param_1);
      local_44 = (code *)0x0;
      iVar2 = 0;
    }
    local_38 = 0;
    local_3c = 0;
LAB_000378e8:
    if (local_44 == (code *)0x0) {
      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)((int)param_1 + 4),&PyList_Type);
      if (iVar3 == 0) {
        if (*(int *)((int)param_1 + 8) <= iVar2) goto LAB_00037a94;
        iVar11 = *(int *)((int)param_1 + iVar2 * 4 + 0xc);
      }
      else {
        if (*(int *)((int)param_1 + 8) <= iVar2) goto LAB_00037a94;
        iVar11 = *(int *)(*(int *)((int)param_1 + 0xc) + iVar2 * 4);
      }
      iVar2 = iVar2 + 1;
      FUN_00027a8c/*=Py_INCREF*/(iVar11);
    }
    else {
      pcVar7 = (code *)(*local_44)(param_1);
      iVar11 = (int)pcVar7;
      if (pcVar7 == (code *)0x0) {
        iVar2 = PyErr_Occurred();
        if (iVar2 != 0) {
          iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
          if (iVar2 != 0) {
            PyErr_Clear();
            goto LAB_00037a94;
          }
          uVar9 = 0x94be;
          iVar3 = 0;
          local_40 = (code *)0;
          goto LAB_00038804;
        }
LAB_00037a94:
        FUN_00026bb0/*=Py_DECREF*/(param_1);
        pcVar5 = (code *)FUN_0002d7f8(iVar1,0);
        if (pcVar5 == (code *)0x0) {
          uVar9 = 0x9502;
          param_1 = (code *)0x0;
          iVar3 = 0;
        }
        else {
          param_1 = (code *)PyList_New(1);
          if (param_1 == (code *)0x0) {
            uVar9 = 0x9504;
            iVar3 = 0;
          }
          else {
            **(int **)((int)param_1 + 0xc) = (int)pcVar5;
            pcVar5 = (code *)PyNumber_Add(param_1,iVar1);
            if (pcVar5 == (code *)0x0) {
              uVar9 = 0x9509;
              iVar3 = 0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(param_1);
              param_1 = (code *)FUN_0002d7f8(iVar1,0xffffffff,1);
              if (param_1 == (code *)0x0) {
                uVar9 = 0x950c;
                iVar3 = 0;
              }
              else {
                iVar3 = PyList_New(1);
                if (iVar3 == 0) {
                  uVar9 = 0x950e;
                }
                else {
                  **(int **)(iVar3 + 0xc) = (int)param_1;
                  local_48 = PyNumber_Add(pcVar5,iVar3);
                  if (local_48 != 0) {
                    FUN_00026bb0/*=Py_DECREF*/(pcVar5);
                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                    iVar1 = PyList_New(0);
                    param_1 = (code *)iVar1;
                    if (iVar1 != 0) {
                      iVar2 = 0;
                      FUN_00027a8c/*=Py_INCREF*/(local_48);
                      local_40 = (code *)0x0;
                      goto LAB_00037b68;
                    }
                    uVar9 = 0x9521;
                    pcVar7 = (code *)0x0;
                    pcVar6 = (code *)0x0;
                    iVar3 = 0;
                    pcVar5 = (code *)0x0;
                    local_40 = (code *)0x0;
                    goto LAB_00038ae8;
                  }
                  uVar9 = 0x9513;
                  param_1 = (code *)0x0;
                }
              }
            }
          }
        }
        local_40 = (code *)0x0;
        uVar10 = 0x3f6;
        pcVar7 = local_40;
        pcVar6 = local_40;
        pcVar8 = local_40;
        local_48 = iVar1;
        local_44 = local_40;
        goto LAB_00038808;
      }
    }
    FUN_00027104/*=Py_XDECREF*/(local_3c);
    iVar3 = PyList_New(0);
    local_3c = iVar11;
    if (iVar3 == 0) {
      uVar9 = 0x94c6;
      pcVar7 = (code *)0x0;
      local_40 = (code *)0;
      goto LAB_00038804;
    }
    uVar9 = *(undefined4 *)(iVar11 + 4);
    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyList_Type);
    if ((iVar4 == 0) && (iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar9,&PyTuple_Type), iVar4 == 0)) {
      pcVar7 = (code *)PyObject_GetIter(iVar11);
      if (pcVar7 == (code *)0x0) {
        uVar9 = 0x94cc;
        local_40 = (code *)0;
        goto LAB_00038804;
      }
      local_40 = *(code **)(*(int *)((int)pcVar7 + 4) + 0x70);
      if (local_40 == (code *)0x0) {
        uVar9 = 0x94ce;
LAB_0003897c:
        local_40 = (code *)0x0;
        uVar10 = 0x3f5;
        pcVar6 = local_40;
        pcVar8 = local_40;
        local_48 = (int)local_40;
        local_44 = local_40;
        goto LAB_00038808;
      }
      iVar4 = -1;
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/(iVar11);
      local_40 = (code *)0x0;
      iVar4 = 0;
      pcVar7 = (code *)iVar11;
    }
    do {
      if (local_40 == (code *)0x0) {
        iVar11 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)((int)pcVar7 + 4),&PyList_Type);
        if (iVar11 == 0) {
          if (*(int *)((int)pcVar7 + 8) <= iVar4) goto LAB_00037cd0;
          local_48 = *(int *)((int)pcVar7 + iVar4 * 4 + 0xc);
        }
        else {
          if (*(int *)((int)pcVar7 + 8) <= iVar4) goto LAB_00037cd0;
          local_48 = *(int *)(*(int *)((int)pcVar7 + 0xc) + iVar4 * 4);
        }
        iVar4 = iVar4 + 1;
        FUN_00027a8c/*=Py_INCREF*/(local_48);
      }
      else {
        local_48 = (*local_40)(pcVar7);
        if (local_48 == 0) goto code_r0x00037ca8;
      }
      FUN_00027104/*=Py_XDECREF*/(local_38);
      iVar11 = FUN_00027f04(iVar3,local_48);
      local_38 = local_48;
      if (iVar11 != 0) {
        uVar9 = 0x94f1;
        goto LAB_0003897c;
      }
    } while( true );
  }
  uVar9 = 0x949b;
  pcVar7 = (code *)0x0;
  param_1 = (code *)0x0;
  iVar3 = 0;
  local_3c = 0;
  local_38 = 0;
  local_40 = (code *)iVar1;
LAB_00038804:
  uVar10 = 0x3f5;
  pcVar6 = local_40;
  pcVar8 = local_40;
  local_48 = (int)local_40;
  local_44 = local_40;
  goto LAB_00038808;
LAB_00037cfc:
  FUN_00026bb0/*=Py_DECREF*/(local_48);
  FUN_00026bb0/*=Py_DECREF*/(local_48);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e0dc && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e0d8
     ) {
    if (DAT_0015e0e0 == 0) {
      iVar3 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015daa4/*=math*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar3 = DAT_0015e0e0;
    }
  }
  else {
    iVar3 = FUN_000283f4(DAT_0015daa4/*=math*/,&DAT_0015e0d8);
  }
  local_48 = iVar1;
  if (iVar3 == 0) {
    uVar9 = 0x9551;
    pcVar7 = (code *)0x0;
    pcVar6 = (code *)0x0;
    local_44 = (code *)0x0;
  }
  else {
    pcVar7 = (code *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e0e4/*=sqrt*/);
    if (pcVar7 == (code *)0x0) {
      uVar9 = 0x9553;
      pcVar6 = (code *)0x0;
      local_44 = (code *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(iVar3);
      iVar3 = PyNumber_Power(param_2,DAT_0015d0b4,&_Py_NoneStruct);
      if (iVar3 == 0) {
        uVar9 = 0x9556;
        pcVar6 = (code *)0x0;
        local_44 = (code *)0x0;
      }
      else {
        pcVar6 = (code *)PyNumber_Power(param_3,DAT_0015d0b4,&_Py_NoneStruct);
        if (pcVar6 == (code *)0x0) {
          uVar9 = 0x9558;
          local_44 = (code *)0x0;
        }
        else {
          iVar2 = PyNumber_Add(iVar3,pcVar6);
          if (iVar2 == 0) {
            uVar9 = 0x955a;
            local_44 = (code *)0x0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(iVar3);
            FUN_00026bb0/*=Py_DECREF*/(pcVar6);
            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)((int)pcVar7 + 4),&PyMethod_Type);
            if ((iVar3 == 0) || (iVar3 = *(int *)((int)pcVar7 + 0xc), iVar3 == 0)) {
              iVar3 = 0;
              pcVar8 = (code *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(pcVar7,iVar2);
            }
            else {
              iVar11 = *(int *)((int)pcVar7 + 8);
              FUN_00027a8c/*=Py_INCREF*/(iVar3);
              FUN_00027a8c/*=Py_INCREF*/(iVar11);
              FUN_00026bb0/*=Py_DECREF*/(pcVar7);
              pcVar8 = (code *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar11,iVar3,iVar2);
              pcVar7 = (code *)iVar11;
            }
            FUN_00027104/*=Py_XDECREF*/(iVar3);
            FUN_00026bb0/*=Py_DECREF*/(iVar2);
            if (pcVar8 != (code *)0x0) {
              FUN_00026bb0/*=Py_DECREF*/(pcVar7);
              local_44 = (code *)FUN_0002d54c(&DAT_00155d70,DAT_0015e0e8/*=PRTouchEndstopWrapper.probe_outlier_check.<locals>.exten_...*/,0,DAT_0015dc60/*=extras.prtouch_v3_wrapper*/,DAT_0015da8c
                                              ,0);
              if (local_44 == (code *)0x0) {
                uVar9 = 0x9578;
                uVar10 = 0x3fb;
                iVar3 = 0;
                pcVar7 = (code *)0;
                pcVar6 = (code *)0;
                param_1 = (code *)0;
                pcVar5 = (code *)0;
              }
              else {
                iVar2 = *(int *)(iVar1 + 8);
                if (iVar2 == -1) {
                  uVar9 = 0x9584;
                  uVar10 = 0x3fd;
                  pcVar6 = (code *)0x0;
                  param_1 = (code *)0x0;
LAB_00038ca4:
                  iVar3 = 0;
                  pcVar7 = (code *)0;
                  pcVar5 = (code *)0;
                }
                else {
                  for (iVar3 = 1; iVar3 < iVar2 + -1; iVar3 = iVar3 + 1) {
                    param_1 = (code *)FUN_0002d7f8(iVar1,iVar3,1);
                    if (param_1 == (code *)0x0) {
                      uVar9 = 0x9591;
                      pcVar7 = (code *)0x0;
                      pcVar6 = (code *)0x0;
                      pcVar5 = (code *)0x0;
LAB_00038cc0:
                      iVar3 = 0;
                      uVar10 = 0x3fe;
                      goto LAB_00038808;
                    }
                    pcVar7 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(param_1,2,0);
                    if (pcVar7 == (code *)0x0) {
                      uVar9 = 0x9593;
                      pcVar6 = (code *)0x0;
                      pcVar5 = (code *)0x0;
                      goto LAB_00038cc0;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(param_1);
                    param_1 = (code *)FUN_0002d7f8(iVar1,iVar3,1);
                    if (param_1 == (code *)0x0) {
                      uVar9 = 0x9596;
                      pcVar6 = (code *)0x0;
                      pcVar5 = (code *)0x0;
                      goto LAB_00038cc0;
                    }
                    pcVar5 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(param_1,1,0);
                    if (pcVar5 == (code *)0x0) {
                      uVar9 = 0x9598;
                      pcVar6 = (code *)0x0;
                      goto LAB_00038cc0;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(param_1);
                    param_1 = (code *)PyNumber_Multiply(DAT_0015d0b4,param_2);
                    if (param_1 == (code *)0x0) {
                      uVar9 = 0x959b;
                      pcVar6 = (code *)0x0;
                      goto LAB_00038cc0;
                    }
                    pcVar6 = (code *)FUN_0002b408(DAT_0015cc98,pcVar7,param_2,pcVar5,param_1);
                    if (pcVar6 == (code *)0x0) {
                      uVar9 = 0x959d;
                      goto LAB_00038cc0;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                    FUN_00026bb0/*=Py_DECREF*/(pcVar5);
                    FUN_00026bb0/*=Py_DECREF*/(param_1);
                    param_1 = (code *)FUN_0002d7f8(iVar1,iVar3,1);
                    if (param_1 == (code *)0x0) {
                      uVar9 = 0x95a2;
                      pcVar7 = (code *)0x0;
                      pcVar5 = (code *)0x0;
                      goto LAB_00038cc0;
                    }
                    iVar11 = FUN_0002d850(param_1,0,pcVar6,0,0);
                    if (iVar11 < 0) {
                      uVar9 = 0x95a4;
                      uVar10 = 0x3fe;
                      goto LAB_00038ca4;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(param_1);
                    FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                    pcVar6 = (code *)FUN_0002d7f8(iVar1,iVar3,1);
                    if (pcVar6 == (code *)0x0) {
                      pcVar7 = (code *)0x0;
                      uVar9 = 0x95af;
                      param_1 = (code *)0x0;
                      pcVar5 = (code *)0x0;
LAB_00038d54:
                      iVar3 = 0;
                      uVar10 = 0x3ff;
                      goto LAB_00038808;
                    }
                    param_1 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar6,0xfffffffd,1);
                    if (param_1 == (code *)0x0) {
                      uVar9 = 0x95b1;
                      pcVar7 = (code *)0x0;
                      pcVar5 = (code *)0x0;
                      goto LAB_00038d54;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                    pcVar6 = (code *)FUN_0002d7f8(iVar1,iVar3,1);
                    if (pcVar6 == (code *)0x0) {
                      uVar9 = 0x95b4;
                      pcVar7 = (code *)0x0;
                      pcVar5 = (code *)0x0;
                      goto LAB_00038d54;
                    }
                    pcVar5 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar6,0xfffffffe,1);
                    if (pcVar5 == (code *)0x0) {
                      uVar9 = 0x95b6;
                      pcVar7 = (code *)0x0;
                      goto LAB_00038d54;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                    pcVar6 = (code *)PyNumber_Multiply(DAT_0015d0b4,param_2);
                    if (pcVar6 == (code *)0x0) {
                      uVar9 = 0x95b9;
                      pcVar7 = (code *)0x0;
                      goto LAB_00038d54;
                    }
                    pcVar7 = (code *)FUN_0002b408(DAT_0015cc98,param_1,param_2,pcVar5,pcVar6);
                    if (pcVar7 == (code *)0x0) {
                      uVar9 = 0x95bb;
                      goto LAB_00038d54;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(param_1);
                    FUN_00026bb0/*=Py_DECREF*/(pcVar5);
                    FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                    pcVar6 = (code *)FUN_0002d7f8(iVar1,iVar3,1);
                    if (pcVar6 == (code *)0x0) {
                      uVar9 = 0x95c0;
                      param_1 = (code *)0x0;
                      pcVar5 = (code *)0x0;
                      goto LAB_00038d54;
                    }
                    iVar11 = FUN_0002d850(pcVar6,0xffffffff,pcVar7,0,1);
                    if (iVar11 < 0) {
                      uVar9 = 0x95c2;
                      uVar10 = 0x3ff;
                      goto LAB_00038dd0;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                    FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                  }
                  pcVar7 = (code *)FUN_0002d7f8(iVar1,0);
                  if (pcVar7 == (code *)0x0) {
                    uVar9 = 0x95ce;
                    uVar10 = 0x400;
                    iVar3 = 0;
                    pcVar6 = (code *)0;
                    param_1 = (code *)0;
                    pcVar5 = (code *)0;
                  }
                  else {
                    iVar2 = PyObject_Size();
                    if (iVar2 == -1) {
                      uVar9 = 0x95d0;
                      uVar10 = 0x400;
                      param_1 = (code *)0x0;
LAB_00038e0c:
                      iVar3 = 0;
                      pcVar6 = (code *)0;
                      pcVar5 = (code *)0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                      for (iVar3 = 0; iVar3 < iVar2; iVar3 = iVar3 + 1) {
                        pcVar7 = (code *)FUN_0002d7f8(iVar1,2,0);
                        if (pcVar7 == (code *)0x0) {
                          uVar9 = 0x95dd;
                          pcVar6 = (code *)0x0;
                          param_1 = (code *)0x0;
                          pcVar5 = (code *)0x0;
LAB_00038e28:
                          iVar3 = 0;
                          uVar10 = 0x401;
                          goto LAB_00038808;
                        }
                        pcVar6 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar7,iVar3,1);
                        if (pcVar6 == (code *)0x0) {
                          uVar9 = 0x95df;
                          param_1 = (code *)0x0;
                          pcVar5 = (code *)0x0;
                          goto LAB_00038e28;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                        pcVar7 = (code *)FUN_0002d7f8(iVar1,1,0);
                        if (pcVar7 == (code *)0x0) {
                          uVar9 = 0x95e2;
                          param_1 = (code *)0x0;
                          pcVar5 = (code *)0x0;
                          goto LAB_00038e28;
                        }
                        pcVar5 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar7,iVar3,1);
                        if (pcVar5 == (code *)0x0) {
                          uVar9 = 0x95e4;
                          param_1 = (code *)0x0;
                          goto LAB_00038e28;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                        pcVar7 = (code *)PyNumber_Multiply(DAT_0015d0b4,param_3);
                        if (pcVar7 == (code *)0x0) {
                          uVar9 = 0x95e7;
                          param_1 = (code *)0x0;
                          goto LAB_00038e28;
                        }
                        param_1 = (code *)FUN_0002b408(DAT_0015cc98,pcVar6,param_2,pcVar5,pcVar7);
                        if (param_1 == (code *)0x0) {
                          uVar9 = 0x95e9;
                          goto LAB_00038e28;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                        FUN_00026bb0/*=Py_DECREF*/(pcVar5);
                        FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                        pcVar7 = (code *)FUN_0002d7f8(iVar1,0);
                        if (pcVar7 == (code *)0x0) {
                          uVar9 = 0x95ee;
                          pcVar6 = (code *)0x0;
                          pcVar5 = (code *)0x0;
                          goto LAB_00038e28;
                        }
                        iVar11 = FUN_0002d850(pcVar7,iVar3,param_1,0,1);
                        if (iVar11 < 0) {
                          uVar9 = 0x95f0;
                          uVar10 = 0x401;
                          goto LAB_00038e0c;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                        FUN_00026bb0/*=Py_DECREF*/(param_1);
                        param_1 = (code *)FUN_0002d7f8(iVar1,0xfffffffd,1);
                        if (param_1 == (code *)0x0) {
                          pcVar6 = (code *)0x0;
                          uVar9 = 0x95fb;
                          pcVar7 = (code *)0x0;
                          pcVar5 = (code *)0x0;
LAB_00038ec0:
                          iVar3 = 0;
                          uVar10 = 0x402;
                          goto LAB_00038808;
                        }
                        pcVar7 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(param_1,iVar3,1);
                        if (pcVar7 == (code *)0x0) {
                          uVar9 = 0x95fd;
                          pcVar6 = (code *)0x0;
                          pcVar5 = (code *)0x0;
                          goto LAB_00038ec0;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(param_1);
                        param_1 = (code *)FUN_0002d7f8(iVar1,0xfffffffe,1);
                        if (param_1 == (code *)0x0) {
                          uVar9 = 0x9600;
                          pcVar6 = (code *)0x0;
                          pcVar5 = (code *)0x0;
                          goto LAB_00038ec0;
                        }
                        pcVar5 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(param_1,iVar3,1);
                        if (pcVar5 == (code *)0x0) {
                          uVar9 = 0x9602;
                          pcVar6 = (code *)0x0;
                          goto LAB_00038ec0;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(param_1);
                        param_1 = (code *)PyNumber_Multiply(DAT_0015d0b4,param_3);
                        if (param_1 == (code *)0x0) {
                          uVar9 = 0x9605;
                          pcVar6 = (code *)0x0;
                          goto LAB_00038ec0;
                        }
                        pcVar6 = (code *)FUN_0002b408(DAT_0015cc98,pcVar7,param_2,pcVar5,param_1);
                        if (pcVar6 == (code *)0x0) {
                          uVar9 = 0x9607;
                          goto LAB_00038ec0;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                        FUN_00026bb0/*=Py_DECREF*/(pcVar5);
                        FUN_00026bb0/*=Py_DECREF*/(param_1);
                        param_1 = (code *)FUN_0002d7f8(iVar1,0xffffffff,1);
                        if (param_1 == (code *)0x0) {
                          uVar9 = 0x960c;
                          pcVar7 = (code *)0x0;
                          pcVar5 = (code *)0x0;
                          goto LAB_00038ec0;
                        }
                        iVar11 = FUN_0002d850(param_1,iVar3,pcVar6,0,1);
                        if (iVar11 < 0) {
                          uVar9 = 0x960e;
                          uVar10 = 0x402;
                          goto LAB_00038ca4;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(param_1);
                        FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                      }
                      pcVar6 = (code *)FUN_0002d7f8(iVar1,2,0);
                      if (pcVar6 == (code *)0x0) {
                        uVar9 = 0x961a;
                        pcVar7 = (code *)0x0;
                        param_1 = (code *)0x0;
                        pcVar5 = (code *)0x0;
                      }
                      else {
                        param_1 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar6,2,0);
                        if (param_1 == (code *)0x0) {
                          uVar9 = 0x961c;
                          pcVar7 = (code *)0x0;
                          pcVar5 = (code *)0x0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                          pcVar6 = (code *)FUN_0002d7f8(iVar1,1,0);
                          if (pcVar6 == (code *)0x0) {
                            uVar9 = 0x961f;
                            pcVar7 = (code *)0x0;
                            pcVar5 = (code *)0x0;
                          }
                          else {
                            pcVar5 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar6,1,0);
                            if (pcVar5 == (code *)0x0) {
                              uVar9 = 0x9621;
                              pcVar7 = (code *)0x0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                              pcVar6 = (code *)PyNumber_Multiply(DAT_0015d0b4,pcVar8);
                              if (pcVar6 == (code *)0x0) {
                                uVar9 = 0x9624;
                                pcVar7 = (code *)0x0;
                              }
                              else {
                                pcVar7 = (code *)FUN_0002b408(DAT_0015cc98,param_1,pcVar8,pcVar5,
                                                              pcVar6);
                                if (pcVar7 == (code *)0x0) {
                                  uVar9 = 0x9626;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(param_1);
                                  FUN_00026bb0/*=Py_DECREF*/(pcVar5);
                                  FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                                  pcVar6 = (code *)FUN_0002d7f8(iVar1,0);
                                  if (pcVar6 != (code *)0x0) {
                                    iVar2 = FUN_0002d850(pcVar6,0,pcVar7,0,0);
                                    if (iVar2 < 0) {
                                      uVar9 = 0x962d;
                                      uVar10 = 0x404;
LAB_00038dd0:
                                      iVar3 = 0;
                                      param_1 = (code *)iVar3;
                                      pcVar5 = (code *)0;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                                      FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                                      pcVar7 = (code *)FUN_0002d7f8(iVar1,0xfffffffd,1);
                                      if (pcVar7 == (code *)0x0) {
                                        pcVar6 = (code *)0x0;
                                        uVar9 = 0x9638;
                                        param_1 = (code *)0x0;
                                        pcVar5 = (code *)0x0;
                                      }
                                      else {
                                        pcVar6 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar7,0xfffffffd,1);
                                        if (pcVar6 == (code *)0x0) {
                                          uVar9 = 0x963a;
                                          param_1 = (code *)0x0;
                                          pcVar5 = (code *)0x0;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                                          pcVar7 = (code *)FUN_0002d7f8(iVar1,0xfffffffe,1);
                                          if (pcVar7 == (code *)0x0) {
                                            uVar9 = 0x963d;
                                            param_1 = (code *)0x0;
                                            pcVar5 = (code *)0x0;
                                          }
                                          else {
                                            pcVar5 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar7,0xfffffffe,1);
                                            if (pcVar5 == (code *)0x0) {
                                              uVar9 = 0x963f;
                                              param_1 = (code *)0x0;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                                              pcVar7 = (code *)PyNumber_Multiply(DAT_0015d0b4,pcVar8
                                                                                );
                                              if (pcVar7 == (code *)0x0) {
                                                uVar9 = 0x9642;
                                                param_1 = (code *)0x0;
                                              }
                                              else {
                                                param_1 = (code *)FUN_0002b408(DAT_0015cc98,pcVar6,
                                                                               pcVar8,pcVar5,pcVar7)
                                                ;
                                                if (param_1 == (code *)0x0) {
                                                  uVar9 = 0x9644;
                                                }
                                                else {
                                                  FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                                                  FUN_00026bb0/*=Py_DECREF*/(pcVar5);
                                                  FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                                                  pcVar7 = (code *)FUN_0002d7f8(iVar1,0xffffffff,1);
                                                  if (pcVar7 != (code *)0x0) {
                                                    iVar2 = FUN_0002d850(pcVar7,0xffffffff,param_1,0
                                                                         ,1);
                                                    if (iVar2 < 0) {
                                                      uVar9 = 0x964b;
                                                      uVar10 = 0x405;
                                                      goto LAB_00038e0c;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                                                    FUN_00026bb0/*=Py_DECREF*/(param_1);
                                                    param_1 = (code *)FUN_0002d7f8(iVar1,2,0);
                                                    if (param_1 == (code *)0x0) {
                                                      uVar9 = 0x9656;
                                                      pcVar7 = (code *)0x0;
                                                      pcVar6 = (code *)0x0;
                                                      pcVar5 = (code *)0x0;
                                                    }
                                                    else {
                                                      pcVar7 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(param_1,
                                                  0xfffffffd,1);
                                                  if (pcVar7 == (code *)0x0) {
                                                    uVar9 = 0x9658;
                                                    pcVar6 = (code *)0x0;
                                                    pcVar5 = (code *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(param_1);
                                                    param_1 = (code *)FUN_0002d7f8(iVar1,1,0);
                                                    if (param_1 == (code *)0x0) {
                                                      pcVar6 = (code *)0x0;
                                                      uVar9 = 0x965b;
                                                      pcVar5 = (code *)0x0;
                                                    }
                                                    else {
                                                      pcVar5 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(param_1,
                                                  0xfffffffe,1);
                                                  if (pcVar5 == (code *)0x0) {
                                                    uVar9 = 0x965d;
                                                    pcVar6 = (code *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(param_1);
                                                    param_1 = (code *)PyNumber_Multiply(DAT_0015d0b4
                                                                                        ,pcVar8);
                                                    if (param_1 == (code *)0x0) {
                                                      uVar9 = 0x9660;
                                                      pcVar6 = (code *)0x0;
                                                    }
                                                    else {
                                                      pcVar6 = (code *)FUN_0002b408(DAT_0015cc98,
                                                                                    pcVar7,pcVar8,
                                                                                    pcVar5,param_1);
                                                      if (pcVar6 == (code *)0x0) {
                                                        uVar9 = 0x9662;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                                                        FUN_00026bb0/*=Py_DECREF*/(pcVar5);
                                                        FUN_00026bb0/*=Py_DECREF*/(param_1);
                                                        param_1 = (code *)FUN_0002d7f8(iVar1,0);
                                                        if (param_1 != (code *)0x0) {
                                                          iVar2 = FUN_0002d850(param_1,0xffffffff,
                                                                               pcVar6,0,1);
                                                          if (iVar2 < 0) {
                                                            uVar9 = 0x9669;
                                                            uVar10 = 0x406;
                                                            goto LAB_00038ca4;
                                                          }
                                                          FUN_00026bb0/*=Py_DECREF*/(param_1);
                                                          FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                                                          pcVar6 = (code *)FUN_0002d7f8(iVar1,
                                                  0xfffffffd,1);
                                                  if (pcVar6 == (code *)0x0) {
                                                    uVar9 = 0x9674;
                                                    pcVar7 = (code *)0x0;
                                                    param_1 = (code *)0x0;
                                                    pcVar5 = (code *)0x0;
                                                  }
                                                  else {
                                                    param_1 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar6,2,0);
                                                    if (param_1 == (code *)0x0) {
                                                      uVar9 = 0x9676;
                                                      pcVar7 = (code *)0x0;
                                                      pcVar5 = (code *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                                                      pcVar6 = (code *)FUN_0002d7f8(iVar1,0xfffffffe
                                                                                    ,1);
                                                      if (pcVar6 == (code *)0x0) {
                                                        uVar9 = 0x9679;
                                                        pcVar7 = (code *)0x0;
                                                        pcVar5 = (code *)0x0;
                                                      }
                                                      else {
                                                        pcVar5 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar6,1,0);
                                                        if (pcVar5 == (code *)0x0) {
                                                          uVar9 = 0x967b;
                                                          pcVar7 = (code *)0x0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                                                          pcVar6 = (code *)PyNumber_Multiply(
                                                  DAT_0015d0b4,pcVar8);
                                                  if (pcVar6 == (code *)0x0) {
                                                    pcVar7 = (code *)0x0;
                                                    uVar9 = 0x967e;
                                                  }
                                                  else {
                                                    pcVar7 = (code *)FUN_0002b408(DAT_0015cc98,
                                                                                  param_1,pcVar8,
                                                                                  pcVar5,pcVar6);
                                                    if (pcVar7 == (code *)0x0) {
                                                      uVar9 = 0x9680;
                                                    }
                                                    else {
                                                      iVar3 = 0;
                                                      FUN_00026bb0/*=Py_DECREF*/(param_1);
                                                      FUN_00026bb0/*=Py_DECREF*/(pcVar5);
                                                      FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                                                      pcVar6 = (code *)FUN_0002d7f8(iVar1,0xffffffff
                                                                                    ,1);
                                                      if (pcVar6 != (code *)0x0) {
                                                        iVar2 = FUN_0002d850(pcVar6,0,pcVar7,0,0);
                                                        if (-1 < iVar2) {
                                                          FUN_00026bb0/*=Py_DECREF*/(pcVar6);
                                                          FUN_00026bb0/*=Py_DECREF*/(pcVar7);
                                                          FUN_00027104/*=Py_XDECREF*/(0);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                          goto LAB_00038360;
                                                        }
                                                        uVar9 = 0x9687;
                                                        uVar10 = 0x407;
                                                        param_1 = (code *)iVar3;
                                                        pcVar5 = (code *)0;
                                                        goto LAB_00038808;
                                                      }
                                                      uVar9 = 0x9685;
                                                      param_1 = (code *)0x0;
                                                      pcVar5 = (code *)0x0;
                                                    }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  iVar3 = 0;
                                                  uVar10 = 0x407;
                                                  goto LAB_00038808;
                                                  }
                                                  uVar9 = 0x9667;
                                                  pcVar7 = (code *)0x0;
                                                  pcVar5 = (code *)0x0;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  iVar3 = 0;
                                                  uVar10 = 0x406;
                                                  goto LAB_00038808;
                                                  }
                                                  uVar9 = 0x9649;
                                                  pcVar6 = (code *)0x0;
                                                  pcVar5 = (code *)0x0;
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                      iVar3 = 0;
                                      uVar10 = 0x405;
                                    }
                                    goto LAB_00038808;
                                  }
                                  uVar9 = 0x962b;
                                  param_1 = (code *)0x0;
                                  pcVar5 = (code *)0x0;
                                }
                              }
                            }
                          }
                        }
                      }
                      iVar3 = 0;
                      uVar10 = 0x404;
                    }
                  }
                }
              }
              goto LAB_00038808;
            }
            uVar9 = 0x956b;
            pcVar6 = (code *)0x0;
            iVar3 = 0;
            local_44 = pcVar8;
          }
        }
      }
    }
  }
  uVar10 = 0x3f9;
  param_1 = local_44;
  pcVar5 = local_44;
  pcVar8 = local_44;
  goto LAB_00038808;
code_r0x00037ca8:
  iVar11 = PyErr_Occurred();
  if (iVar11 != 0) {
    iVar11 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar11,PyExc_StopIteration);
    if (iVar11 == 0) {
      uVar9 = 0x94e9;
      local_40 = (code *)0;
      goto LAB_00038804;
    }
    PyErr_Clear();
  }
LAB_00037cd0:
  FUN_00026bb0/*=Py_DECREF*/(pcVar7);
  iVar11 = FUN_00027f04(iVar1,iVar3);
  if (iVar11 != 0) goto LAB_000389a8;
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  goto LAB_000378e8;
LAB_000389a8:
  local_40 = (code *)0x0;
  uVar9 = 0x94f4;
  local_44 = (code *)0x0;
  uVar10 = 0x3f5;
  local_48 = 0;
  pcVar7 = (code *)0;
  pcVar6 = (code *)0;
  pcVar8 = (code *)0;
  goto LAB_00038808;
LAB_00037b68:
  if (*(int *)(local_48 + 8) <= iVar2) goto LAB_00037cfc;
  iVar11 = *(int *)(*(int *)(local_48 + 0xc) + iVar2 * 4);
  FUN_00027a8c/*=Py_INCREF*/(iVar11);
  FUN_00027104/*=Py_XDECREF*/(local_40);
  pcVar5 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(iVar11,0);
  iVar3 = local_48;
  local_40 = (code *)iVar11;
  if (pcVar5 != (code *)0x0) {
    pcVar7 = (code *)PyList_New(1);
    if (pcVar7 == (code *)0x0) {
      uVar9 = 0x9530;
      pcVar6 = (code *)0x0;
      goto LAB_00038ae8;
    }
    **(int **)((int)pcVar7 + 0xc) = (int)pcVar5;
    pcVar5 = (code *)PyNumber_Add(pcVar7,iVar11);
    if (pcVar5 == (code *)0x0) {
      uVar9 = 0x9535;
      pcVar6 = (code *)0x0;
      goto LAB_00038ae8;
    }
    FUN_00026bb0/*=Py_DECREF*/(pcVar7);
    pcVar7 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(iVar11,0xffffffff,1);
    if (pcVar7 == (code *)0x0) {
      uVar9 = 0x9538;
      pcVar6 = (code *)0x0;
      goto LAB_00038ae8;
    }
    pcVar6 = (code *)PyList_New(1);
    if (pcVar6 == (code *)0x0) {
      uVar9 = 0x953a;
      goto LAB_00038ae8;
    }
    **(int **)((int)pcVar6 + 0xc) = (int)pcVar7;
    pcVar7 = (code *)PyNumber_Add(pcVar5,pcVar6);
    if (pcVar7 == (code *)0x0) {
      uVar9 = 0x953f;
      goto LAB_00038ae8;
    }
    FUN_00026bb0/*=Py_DECREF*/(pcVar5);
    FUN_00026bb0/*=Py_DECREF*/(pcVar6);
    iVar11 = FUN_00027f04(iVar1,pcVar7);
    if (iVar11 != 0) {
      uVar10 = 0x3f7;
      uVar9 = 0x9543;
      local_44 = (code *)0x0;
      pcVar6 = (code *)0;
      pcVar5 = (code *)0;
      pcVar8 = (code *)0;
      goto LAB_00038808;
    }
    iVar2 = iVar2 + 1;
    FUN_00026bb0/*=Py_DECREF*/(pcVar7);
    goto LAB_00037b68;
  }
  uVar9 = 0x952e;
  pcVar7 = (code *)0x0;
  pcVar6 = (code *)0x0;
LAB_00038ae8:
  local_44 = (code *)0x0;
  uVar10 = 0x3f7;
  pcVar8 = local_44;
LAB_00038808:
  FUN_00027104/*=Py_XDECREF*/(pcVar5);
  FUN_00027104/*=Py_XDECREF*/(param_1);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  iVar1 = 0;
  FUN_00027104/*=Py_XDECREF*/(pcVar7);
  FUN_00027104/*=Py_XDECREF*/(pcVar6);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.probe_outlier_check.exten_matx",
               uVar9,uVar10,"klippy/extras/prtouch_v3_wrapper.py");
LAB_00038360:
  FUN_00027104/*=Py_XDECREF*/(local_48);
  FUN_00027104/*=Py_XDECREF*/(pcVar8);
  FUN_00027104/*=Py_XDECREF*/(local_44);
  FUN_00027104/*=Py_XDECREF*/(local_3c);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  FUN_00027104/*=Py_XDECREF*/(local_40);
  return iVar1;
}

