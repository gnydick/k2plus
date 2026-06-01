/* FUN_00048ae8 @ 00048ae8 */

undefined * FUN_00048ae8(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  code *local_58;
  code *local_50;
  int local_34;
  undefined *local_30;
  undefined *local_2c;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
  if (iVar1 == 0) {
    uVar10 = 0x19e8;
    iVar2 = 0;
    local_60 = 0;
  }
  else {
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e1d4/*=get_constant_float*/);
    if (iVar2 == 0) {
      uVar10 = 0x19ea;
      local_60 = 0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
      if ((iVar1 == 0) || (iVar1 = *(int *)(iVar2 + 0xc), iVar1 == 0)) {
        iVar1 = 0;
        local_7c = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,DAT_0015e1d8/*=CLOCK_FREQ*/);
      }
      else {
        iVar4 = *(int *)(iVar2 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar1);
        FUN_00027a8c/*=Py_INCREF*/(iVar4);
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        local_7c = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar4,iVar1,DAT_0015e1d8/*=CLOCK_FREQ*/);
        iVar2 = iVar4;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar1);
      if (local_7c != 0) {
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e138/*=mcu_freq*/,local_7c);
        if (iVar1 < 0) {
          uVar10 = 0x19fc;
          local_80 = 0;
          uVar11 = 0x5e;
          local_88 = 0;
          local_84 = 0;
          iVar4 = 0;
          local_6c = 0;
          iVar2 = 0;
          local_70 = 0;
          iVar1 = 0;
          local_60 = 0;
          local_68 = 0;
          local_74 = 0;
          local_78 = 0;
          iVar3 = 0;
          iVar7 = 0;
          iVar6 = 0;
          iVar8 = local_7c;
          goto LAB_0004a11c;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_7c);
        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1dc/*=ppins*/);
        if (iVar2 == 0) {
          uVar10 = 0x1a06;
          iVar4 = 0;
          iVar1 = 0;
          local_84 = 0;
          local_60 = 0;
        }
        else {
          iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e1e0/*=parse_pin*/);
          if (iVar1 == 0) {
            uVar10 = 0x1a08;
            iVar4 = 0;
            local_84 = 0;
            local_60 = 0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(iVar2);
            iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1e4/*=swap_pin*/);
            if (iVar2 == 0) {
              uVar10 = 0x1a0b;
              iVar4 = 0;
              local_84 = 0;
              local_60 = 0;
            }
            else {
              iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
              iVar6 = iVar1;
              if (iVar4 == 0) {
                iVar7 = 0;
                iVar4 = 0;
              }
              else {
                iVar4 = *(int *)(iVar1 + 0xc);
                if (iVar4 == 0) {
                  iVar7 = 0;
                }
                else {
                  iVar6 = *(int *)(iVar1 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar4);
                  FUN_00027a8c/*=Py_INCREF*/(iVar6);
                  iVar7 = 1;
                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                }
              }
              iVar8 = iVar7 + 3;
              uVar10 = *(undefined4 *)(iVar6 + 4);
              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
              iVar1 = iVar6;
              if (iVar3 == 0) {
                iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyCFunction_Type);
                if (((iVar3 == 0) &&
                    (iVar3 = PyType_IsSubtype(uVar10,&PyCFunction_Type), iVar3 == 0)) ||
                   ((*(uint *)(*(int *)(iVar6 + 8) + 8) & 0xffffff8d) != 0x80)) {
                  local_84 = PyTuple_New(iVar8);
                  if (local_84 == 0) {
                    uVar10 = 0x1a2c;
                    local_60 = 0;
                  }
                  else {
                    if (iVar4 != 0) {
                      *(int *)(local_84 + 0xc) = iVar4;
                    }
                    iVar4 = local_84 + iVar7 * 4;
                    *(int *)(iVar4 + 0xc) = iVar2;
                    FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
                    *(undefined **)(iVar4 + 0x10) = &_Py_TrueStruct;
                    FUN_00027a8c/*=Py_INCREF*/();
                    *(undefined **)(iVar4 + 0x14) = &_Py_TrueStruct;
                    local_78 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar6,local_84,0);
                    if (local_78 != 0) goto LAB_00048e60;
                    uVar10 = 0x1a3a;
                    iVar2 = 0;
                    iVar4 = 0;
                    local_60 = local_78;
                  }
                }
                else {
                  local_30 = &_Py_TrueStruct;
                  local_34 = iVar2;
                  local_2c = local_30;
                  local_78 = FUN_000260b8(iVar6,&local_34 + -iVar7,iVar8);
                  if (local_78 != 0) goto LAB_00048e54;
                  uVar10 = 0x1a25;
                  local_84 = 0;
                  local_60 = local_78;
                }
              }
              else {
                local_30 = &_Py_TrueStruct;
                local_34 = iVar2;
                local_2c = local_30;
                local_78 = FUN_0002e684(iVar6,&local_34 + -iVar7,iVar8);
                if (local_78 != 0) {
LAB_00048e54:
                  FUN_00027104/*=Py_XDECREF*/(iVar4);
                  local_84 = iVar2;
LAB_00048e60:
                  FUN_00026bb0/*=Py_DECREF*/(local_84);
                  FUN_00026bb0/*=Py_DECREF*/(iVar6);
                  local_7c = DAT_0015cc98;
                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1e8/*=adc_pins*/);
                  local_84 = iVar1;
                  if (iVar1 == 0) {
                    uVar10 = 0x1a4b;
                    local_74 = 0;
                    local_68 = 0;
                    local_60 = 0;
LAB_0004a3c0:
                    local_6c = 0;
                    uVar11 = 0x60;
                    iVar2 = local_6c;
                    iVar3 = local_6c;
                    iVar7 = local_6c;
                    iVar4 = local_6c;
                    iVar6 = local_6c;
                    local_88 = local_6c;
                    local_80 = local_6c;
                    iVar8 = local_7c;
                    local_70 = local_6c;
                    goto LAB_0004a11c;
                  }
                  uVar10 = *(undefined4 *)(iVar1 + 4);
                  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyList_Type);
                  if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyTuple_Type), iVar2 == 0)) {
                    local_84 = PyObject_GetIter(iVar1);
                    if (local_84 == 0) {
                      uVar10 = 0x1a51;
                      local_74 = 0;
                      local_68 = 0;
                      local_60 = 0;
                      goto LAB_0004a3c0;
                    }
                    local_58 = *(code **)(*(int *)(local_84 + 4) + 0x70);
                    if (local_58 == (code *)0x0) {
                      uVar10 = 0x1a53;
                      uVar11 = 0x60;
                      iVar2 = 0;
                      iVar4 = 0;
                      local_88 = 0;
                      local_80 = 0;
                      local_74 = 0;
                      local_70 = 0;
                      local_6c = 0;
                      local_68 = 0;
                      local_60 = 0;
                      iVar3 = 0;
                      iVar7 = 0;
                      iVar6 = 0;
                      iVar8 = local_7c;
                      goto LAB_0004a11c;
                    }
                    local_6c = -1;
                  }
                  else {
                    FUN_00027a8c/*=Py_INCREF*/(iVar1);
                    local_6c = 0;
                    local_58 = (code *)0x0;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                  local_60 = 0;
                  local_68 = 0;
                  local_64 = 0;
LAB_00048f3c:
                  if (local_58 == (code *)0x0) {
                    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_84 + 4),&PyList_Type);
                    if (iVar1 == 0) {
                      if (*(int *)(local_84 + 8) <= local_6c) goto LAB_00049160;
                      iVar1 = *(int *)(local_84 + local_6c * 4 + 0xc);
                    }
                    else {
                      if (*(int *)(local_84 + 8) <= local_6c) goto LAB_00049160;
                      iVar1 = *(int *)(*(int *)(local_84 + 0xc) + local_6c * 4);
                    }
                    FUN_00027a8c/*=Py_INCREF*/(iVar1);
                    local_6c = local_6c + 1;
                  }
                  else {
                    iVar1 = (*local_58)(local_84);
                    if (iVar1 == 0) {
                      iVar1 = PyErr_Occurred();
                      if (iVar1 != 0) {
                        iVar1 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar1,PyExc_StopIteration);
                        if (iVar1 != 0) {
                          PyErr_Clear();
                          goto LAB_00049160;
                        }
                        local_74 = local_64;
                        uVar10 = 0x1a6f;
                        iVar1 = 0;
                        goto LAB_0004a3c0;
                      }
LAB_00049160:
                      FUN_00026bb0/*=Py_DECREF*/(local_84);
                      FUN_00026bb0/*=Py_DECREF*/(local_7c);
                      local_7c = DAT_0015cc98;
                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                      local_84 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1f8/*=csx_pins*/);
                      iVar1 = local_84;
                      if (local_84 == 0) {
                        uVar10 = 0x1b0c;
                        local_74 = local_64;
                        iVar6 = 0;
                        local_70 = 0;
                        local_6c = 0;
                        goto LAB_0004a73c;
                      }
                      uVar10 = *(undefined4 *)(local_84 + 4);
                      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyList_Type);
                      if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyTuple_Type), iVar2 == 0))
                      {
                        iVar1 = PyObject_GetIter(local_84);
                        if (iVar1 == 0) {
                          local_74 = local_64;
                          uVar10 = 0x1b12;
                          iVar6 = 0;
                          local_70 = 0;
                          local_6c = 0;
                          goto LAB_0004a73c;
                        }
                        local_50 = *(code **)(*(int *)(iVar1 + 4) + 0x70);
                        if (local_50 == (code *)0x0) {
                          uVar10 = 0x1b14;
                          local_74 = local_64;
                          uVar11 = 100;
                          iVar2 = 0;
                          iVar4 = 0;
                          local_88 = 0;
                          local_80 = 0;
                          local_70 = 0;
                          local_6c = 0;
                          iVar3 = 0;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar8 = local_7c;
                          goto LAB_0004a11c;
                        }
                        local_58 = (code *)0xffffffff;
                      }
                      else {
                        FUN_00027a8c/*=Py_INCREF*/(local_84);
                        local_58 = (code *)0x0;
                        local_50 = (code *)0x0;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(local_84);
                      local_74 = local_64;
                      local_6c = 0;
                      local_70 = 0;
                      iVar6 = 0;
                      goto LAB_00049240;
                    }
                  }
                  FUN_00027104/*=Py_XDECREF*/(local_68);
                  FUN_00027a8c/*=Py_INCREF*/(local_7c);
                  FUN_00027104/*=Py_XDECREF*/(local_64);
                  iVar8 = FUN_0002a030(local_7c,DAT_0015ccc4,1,0);
                  local_74 = local_7c;
                  local_68 = iVar1;
                  if (iVar8 == 0) {
                    uVar10 = 0x1a79;
                    iVar1 = 0;
                    goto LAB_0004a3c0;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(local_7c);
                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1dc/*=ppins*/);
                  if (iVar2 == 0) {
                    uVar10 = 0x1a86;
                    iVar4 = 0;
                    local_88 = 0;
LAB_000490d4:
                    local_6c = 0;
                    uVar11 = 0x61;
                    iVar3 = local_6c;
                    iVar7 = local_6c;
                    iVar6 = local_6c;
                    iVar1 = local_6c;
                    local_80 = local_6c;
                    local_70 = local_6c;
                    goto LAB_0004a11c;
                  }
                  iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e1e0/*=parse_pin*/);
                  if (iVar4 == 0) {
                    uVar10 = 0x1a88;
                    local_88 = 0;
                    goto LAB_000490d4;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar4 + 4),&PyMethod_Type);
                  iVar6 = iVar4;
                  if (iVar2 == 0) {
                    iVar2 = 0;
                    iVar7 = 0;
                  }
                  else {
                    iVar2 = *(int *)(iVar4 + 0xc);
                    if (iVar2 == 0) {
                      iVar7 = 0;
                    }
                    else {
                      iVar6 = *(int *)(iVar4 + 8);
                      FUN_00027a8c/*=Py_INCREF*/(iVar2);
                      FUN_00027a8c/*=Py_INCREF*/(iVar6);
                      iVar7 = 1;
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                    }
                  }
                  uVar10 = *(undefined4 *)(iVar6 + 4);
                  iVar9 = iVar7 + 3;
                  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
                  iVar4 = iVar6;
                  if (iVar3 == 0) {
                    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyCFunction_Type);
                    if (((iVar3 == 0) &&
                        (iVar3 = PyType_IsSubtype(uVar10,&PyCFunction_Type), iVar3 == 0)) ||
                       ((*(uint *)(*(int *)(iVar6 + 8) + 8) & 0xffffff8d) != 0x80)) {
                      local_88 = PyTuple_New(iVar9);
                      if (local_88 == 0) {
                        uVar10 = 0x1aa8;
                      }
                      else {
                        if (iVar2 != 0) {
                          *(int *)(local_88 + 0xc) = iVar2;
                        }
                        FUN_00027a8c/*=Py_INCREF*/(iVar1);
                        iVar2 = local_88 + iVar7 * 4;
                        *(int *)(iVar2 + 0xc) = iVar1;
                        FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
                        *(undefined **)(iVar2 + 0x10) = &_Py_TrueStruct;
                        FUN_00027a8c/*=Py_INCREF*/();
                        *(undefined **)(iVar2 + 0x14) = &_Py_TrueStruct;
                        iVar1 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar6,local_88,0);
                        if (iVar1 != 0) {
                          FUN_00026bb0/*=Py_DECREF*/(local_88);
                          goto LAB_0004951c;
                        }
                        uVar10 = 0x1ab6;
                        iVar2 = 0;
                      }
                    }
                    else {
                      local_30 = &_Py_TrueStruct;
                      local_34 = iVar1;
                      local_2c = local_30;
                      iVar1 = FUN_000260b8(iVar6,&local_34 + -iVar7,iVar9);
                      if (iVar1 != 0) goto LAB_00049514;
                      uVar10 = 0x1aa2;
                      local_88 = 0;
                    }
                    goto LAB_000490d4;
                  }
                  local_30 = &_Py_TrueStruct;
                  local_34 = iVar1;
                  local_2c = local_30;
                  iVar1 = FUN_0002e684(iVar6,&local_34 + -iVar7,iVar9);
                  if (iVar1 == 0) {
                    uVar10 = 0x1a9a;
                    local_88 = 0;
                    goto LAB_000490d4;
                  }
LAB_00049514:
                  FUN_00027104/*=Py_XDECREF*/(iVar2);
LAB_0004951c:
                  FUN_00026bb0/*=Py_DECREF*/(iVar6);
                  FUN_00027104/*=Py_XDECREF*/(local_60);
                  iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                  local_60 = iVar1;
                  if (iVar4 == 0) {
                    uVar10 = 0x1ac5;
                    iVar2 = 0;
                    iVar3 = 0;
                    iVar7 = 0;
                    local_88 = 0;
                    local_80 = 0;
                    goto LAB_0004a58c;
                  }
                  local_88 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015e1ec/*=add_config_cmd*/);
                  if (local_88 == 0) {
                    uVar10 = 0x1ac7;
                    iVar2 = 0;
                    iVar3 = 0;
                    iVar7 = 0;
                    local_80 = 0;
                    goto LAB_0004a58c;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                  iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                  if (iVar4 == 0) {
                    uVar10 = 0x1aca;
                    iVar2 = 0;
                    iVar3 = 0;
                    iVar7 = 0;
                    local_80 = 0;
                    goto LAB_0004a58c;
                  }
                  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_78 + 4),&PyDict_Type);
                  if (iVar2 == 0) {
                    iVar2 = PyObject_GetItem(local_78,DAT_0015e1f0/*=pin*/);
                  }
                  else {
                    iVar2 = FUN_00029448();
                  }
                  if (iVar2 == 0) {
                    uVar10 = 0x1acc;
                    iVar3 = 0;
                    iVar7 = 0;
                    local_80 = 0;
                    goto LAB_0004a58c;
                  }
                  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyDict_Type);
                  if (iVar6 == 0) {
                    local_80 = PyObject_GetItem(iVar1,DAT_0015e1f0/*=pin*/);
                  }
                  else {
                    local_80 = FUN_00029448();
                  }
                  if (local_80 == 0) {
                    uVar10 = 0x1ace;
                    iVar3 = 0;
                    iVar7 = 0;
                    goto LAB_0004a58c;
                  }
                  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyDict_Type);
                  if (iVar6 == 0) {
                    iVar7 = PyObject_GetItem(iVar1,DAT_0015e1f0/*=pin*/);
                  }
                  else {
                    iVar7 = FUN_00029448();
                  }
                  if (iVar7 == 0) {
                    uVar10 = 0x1ad0;
                    iVar3 = 0;
                    goto LAB_0004a58c;
                  }
                  iVar3 = PyTuple_New(5);
                  if (iVar3 == 0) {
                    uVar10 = 0x1ad2;
                    goto LAB_0004a58c;
                  }
                  *(int *)(iVar3 + 0xc) = iVar4;
                  FUN_00027a8c/*=Py_INCREF*/(local_7c);
                  *(int *)(iVar3 + 0x14) = iVar2;
                  *(int *)(iVar3 + 0x10) = local_7c;
                  *(int *)(iVar3 + 0x1c) = iVar7;
                  *(int *)(iVar3 + 0x18) = local_80;
                  iVar1 = PyUnicode_Format(DAT_0015e1f4/*=config_prtouch_pres oid=%d idx=%d swp_pin=%s clk_pin=%s s...*/,iVar3);
                  if (iVar1 == 0) {
                    uVar10 = 0x1ae3;
                    iVar2 = 0;
                    iVar7 = 0;
                    iVar4 = 0;
                    local_80 = 0;
                    goto LAB_0004a58c;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_88 + 4),&PyMethod_Type);
                  if ((iVar2 == 0) || (iVar2 = *(int *)(local_88 + 0xc), iVar2 == 0)) {
                    iVar2 = 0;
                    iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_88,iVar1);
                  }
                  else {
                    iVar6 = *(int *)(local_88 + 8);
                    FUN_00027a8c/*=Py_INCREF*/(iVar2);
                    FUN_00027a8c/*=Py_INCREF*/(iVar6);
                    FUN_00026bb0/*=Py_DECREF*/(local_88);
                    iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar6,iVar2,iVar1);
                    local_88 = iVar6;
                  }
                  FUN_00027104/*=Py_XDECREF*/(iVar2);
                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                  if (iVar4 == 0) goto LAB_0004a6d4;
                  FUN_00026bb0/*=Py_DECREF*/(local_88);
                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                  local_64 = local_7c;
                  local_7c = iVar8;
                  goto LAB_00048f3c;
                }
                uVar10 = 0x1a1c;
                local_84 = 0;
                local_60 = local_78;
              }
            }
          }
        }
        uVar11 = 0x5f;
        iVar3 = local_60;
        iVar7 = local_60;
        iVar6 = local_60;
        local_88 = local_60;
        local_80 = local_60;
        iVar8 = local_60;
        local_78 = local_60;
        local_74 = local_60;
        local_70 = local_60;
        local_6c = local_60;
        local_68 = local_60;
        goto LAB_0004a11c;
      }
      local_60 = local_7c;
      uVar10 = 0x19f9;
      iVar1 = 0;
    }
  }
  uVar11 = 0x5e;
  iVar3 = local_60;
  iVar7 = local_60;
  iVar4 = local_60;
  iVar6 = local_60;
  local_88 = local_60;
  local_84 = local_60;
  local_80 = local_60;
  iVar8 = local_60;
  local_78 = local_60;
  local_74 = local_60;
  local_70 = local_60;
  local_6c = local_60;
  local_68 = local_60;
  goto LAB_0004a11c;
LAB_00049240:
  if (local_50 == (code *)0x0) {
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyList_Type);
    if (iVar2 == 0) {
      if (*(int *)(iVar1 + 8) <= (int)local_58) goto LAB_000497c8;
      local_64 = *(int *)(iVar1 + (int)local_58 * 4 + 0xc);
    }
    else {
      if (*(int *)(iVar1 + 8) <= (int)local_58) {
LAB_000497c8:
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        FUN_00026bb0/*=Py_DECREF*/(local_7c);
        local_7c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
        if (local_7c == 0) {
          uVar10 = 0x1c0a;
          iVar1 = 0;
          local_80 = 0;
        }
        else {
          iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_7c,DAT_0015e1fc/*=lookup_query_command*/);
          if (iVar1 == 0) {
            uVar10 = 0x1c0c;
            local_80 = 0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(local_7c);
            local_7c = PyDict_New();
            if (local_7c == 0) {
              uVar10 = 0x1c0f;
              local_80 = 0;
            }
            else {
              iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
              if (iVar7 == 0) {
                uVar10 = 0x1c11;
                local_80 = iVar7;
              }
              else {
                iVar2 = PyDict_SetItem(local_7c,DAT_0015e048/*=oid*/,iVar7);
                if (iVar2 < 0) {
                  uVar10 = 0x1c13;
                  uVar11 = 0x68;
LAB_0004ab84:
                  local_80 = 0;
                  iVar4 = 0;
                  local_88 = 0;
                  iVar2 = 0;
                  local_84 = 0;
                  iVar3 = 0;
                  iVar8 = local_7c;
                  goto LAB_0004a11c;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar7);
                iVar7 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,DAT_0015cd14,local_7c);
                if (iVar7 != 0) {
                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                  FUN_00026bb0/*=Py_DECREF*/(local_7c);
                  iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e200/*=cmd_start*/,iVar7);
                  if (iVar1 < 0) {
                    uVar10 = 0x1c19;
                    local_80 = 0;
                    uVar11 = 0x68;
                    local_88 = 0;
                    iVar4 = 0;
                    local_84 = 0;
                    iVar2 = 0;
                    local_7c = 0;
                    iVar1 = 0;
                    iVar3 = 0;
                    iVar8 = local_7c;
                    goto LAB_0004a11c;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(iVar7);
                  iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                  if (iVar7 == 0) {
                    uVar10 = 0x1c23;
                    local_80 = 0;
                    local_7c = 0;
                  }
                  else {
                    local_7c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar7,DAT_0015e1fc/*=lookup_query_command*/);
                    if (local_7c == 0) {
                      uVar10 = 0x1c25;
                      local_80 = 0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                      iVar7 = PyDict_New();
                      if (iVar7 == 0) {
                        uVar10 = 0x1c28;
                        local_80 = 0;
                      }
                      else {
                        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                        if (iVar1 == 0) {
                          uVar10 = 0x1c2a;
                          local_80 = iVar1;
                        }
                        else {
                          iVar2 = PyDict_SetItem(iVar7,DAT_0015e048/*=oid*/,iVar1);
                          if (iVar2 < 0) {
                            uVar10 = 0x1c2c;
                            uVar11 = 0x69;
                            goto LAB_0004ab84;
                          }
                          FUN_00026bb0/*=Py_DECREF*/(iVar1);
                          iVar1 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_7c,DAT_0015cd1c,iVar7);
                          if (iVar1 != 0) {
                            FUN_00026bb0/*=Py_DECREF*/(local_7c);
                            FUN_00026bb0/*=Py_DECREF*/(iVar7);
                            iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e044/*=cmd_stop*/,iVar1);
                            if (iVar2 < 0) {
                              uVar10 = 0x1c32;
                              local_80 = 0;
                              uVar11 = 0x69;
                              local_88 = 0;
                              local_84 = 0;
                              iVar4 = 0;
                              local_7c = 0;
                              iVar2 = 0;
                              iVar3 = 0;
                              iVar7 = 0;
                              iVar8 = local_7c;
                              goto LAB_0004a11c;
                            }
                            FUN_00026bb0/*=Py_DECREF*/(iVar1);
                            iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                            if (iVar1 == 0) {
                              uVar10 = 0x1c3c;
                              iVar7 = 0;
                              local_7c = 0;
                            }
                            else {
                              iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e1fc/*=lookup_query_command*/);
                              if (iVar7 == 0) {
                                uVar10 = 0x1c3e;
                                local_7c = 0;
                              }
                              else {
                                FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                iVar1 = PyDict_New();
                                if (iVar1 == 0) {
                                  uVar10 = 0x1c41;
                                  local_7c = 0;
                                }
                                else {
                                  local_7c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                  if (local_7c == 0) {
                                    uVar10 = 0x1c43;
                                  }
                                  else {
                                    iVar2 = PyDict_SetItem(iVar1,DAT_0015e048/*=oid*/,local_7c);
                                    if (iVar2 < 0) {
                                      uVar10 = 0x1c45;
                                      uVar11 = 0x6a;
                                      goto LAB_0004ab84;
                                    }
                                    FUN_00026bb0/*=Py_DECREF*/(local_7c);
                                    local_7c = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar7,DAT_0015cd28,iVar1);
                                    if (local_7c != 0) {
                                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                                      FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                      iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e168/*=cmd_read*/,local_7c);
                                      if (-1 < iVar1) {
                                        FUN_00026bb0/*=Py_DECREF*/(local_7c);
                                        puVar5 = &_Py_NoneStruct;
                                        FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                        goto LAB_00049a48;
                                      }
                                      iVar2 = 0;
                                      uVar10 = 0x1c4b;
                                      local_80 = 0;
                                      uVar11 = 0x6a;
                                      local_88 = 0;
                                      local_84 = 0;
                                      iVar3 = iVar2;
                                      iVar7 = iVar2;
                                      iVar4 = iVar2;
                                      iVar1 = iVar2;
                                      iVar8 = local_7c;
                                      goto LAB_0004a11c;
                                    }
                                    uVar10 = 0x1c47;
                                  }
                                }
                              }
                            }
                            local_80 = 0;
                            uVar11 = 0x6a;
                            iVar2 = local_80;
                            iVar3 = local_80;
                            iVar4 = local_80;
                            local_88 = local_80;
                            local_84 = local_80;
                            iVar8 = local_7c;
                            goto LAB_0004a11c;
                          }
                          uVar10 = 0x1c2e;
                          local_80 = iVar1;
                        }
                      }
                    }
                  }
                  uVar11 = 0x69;
                  iVar2 = local_80;
                  iVar3 = local_80;
                  iVar4 = local_80;
                  iVar1 = local_80;
                  local_88 = local_80;
                  local_84 = local_80;
                  iVar8 = local_7c;
                  goto LAB_0004a11c;
                }
                uVar10 = 0x1c15;
                local_80 = iVar7;
              }
            }
          }
        }
        uVar11 = 0x68;
        iVar2 = local_80;
        iVar3 = local_80;
        iVar7 = local_80;
        iVar4 = local_80;
        local_88 = local_80;
        local_84 = local_80;
        iVar8 = local_7c;
        goto LAB_0004a11c;
      }
      local_64 = *(int *)(*(int *)(iVar1 + 0xc) + (int)local_58 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/(local_64);
    local_58 = (code *)((int)local_58 + 1);
  }
  else {
    local_64 = (*local_50)(iVar1);
    if (local_64 == 0) {
      iVar2 = PyErr_Occurred();
      if (iVar2 == 0) goto LAB_000497c8;
      iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
      if (iVar2 != 0) {
        PyErr_Clear();
        goto LAB_000497c8;
      }
      uVar10 = 0x1b30;
      local_84 = 0;
LAB_0004a73c:
      local_80 = 0;
      uVar11 = 100;
      iVar2 = local_80;
      iVar3 = local_80;
      iVar7 = local_80;
      iVar4 = local_80;
      local_88 = local_80;
      iVar8 = local_7c;
      goto LAB_0004a11c;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00027a8c/*=Py_INCREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(local_74);
  iVar8 = FUN_0002a030(local_7c,DAT_0015ccc4,1,0);
  iVar6 = local_64;
  if (iVar8 == 0) {
    uVar10 = 0x1b3a;
    local_74 = local_7c;
    local_84 = 0;
    goto LAB_0004a73c;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_7c);
  local_88 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1dc/*=ppins*/);
  if (local_88 == 0) {
    uVar10 = 0x1b47;
    iVar2 = 0;
    iVar3 = 0;
    iVar7 = 0;
    local_84 = 0;
    local_80 = 0;
LAB_000493e8:
    local_74 = local_7c;
    uVar11 = 0x65;
    iVar4 = 0;
    iVar6 = local_64;
    goto LAB_0004a11c;
  }
  iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_88,DAT_0015e1e0/*=parse_pin*/);
  if (iVar7 == 0) {
    uVar10 = 0x1b49;
    iVar2 = 0;
    iVar3 = 0;
    local_84 = 0;
    local_80 = 0;
    goto LAB_000493e8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_88);
  local_88 = FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,0);
  if (local_88 == 0) {
    uVar10 = 0x1b4c;
    iVar2 = 0;
    iVar3 = 0;
    local_84 = 0;
    local_80 = 0;
    goto LAB_000493e8;
  }
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar7 + 4),&PyMethod_Type);
  if (iVar2 == 0) {
    iVar2 = 0;
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)(iVar7 + 0xc);
    if (iVar3 == 0) {
      iVar2 = 0;
    }
    else {
      iVar4 = *(int *)(iVar7 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar3);
      FUN_00027a8c/*=Py_INCREF*/(iVar4);
      iVar2 = 1;
      FUN_00026bb0/*=Py_DECREF*/(iVar7);
      iVar7 = iVar4;
    }
  }
  uVar10 = *(undefined4 *)(iVar7 + 4);
  iVar9 = iVar2 + 3;
  iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
  if (iVar4 == 0) {
    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyCFunction_Type);
    if (((iVar4 == 0) && (iVar4 = PyType_IsSubtype(uVar10,&PyCFunction_Type), iVar4 == 0)) ||
       ((*(uint *)(*(int *)(iVar7 + 8) + 8) & 0xffffff8d) != 0x80)) {
      local_80 = PyTuple_New(iVar9);
      if (local_80 == 0) {
        uVar10 = 0x1b6d;
        iVar2 = 0;
        local_84 = 0;
      }
      else {
        if (iVar3 != 0) {
          *(int *)(local_80 + 0xc) = iVar3;
        }
        iVar2 = local_80 + iVar2 * 4;
        *(int *)(iVar2 + 0xc) = local_88;
        FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
        *(undefined **)(iVar2 + 0x10) = &_Py_TrueStruct;
        FUN_00027a8c/*=Py_INCREF*/();
        *(undefined **)(iVar2 + 0x14) = &_Py_TrueStruct;
        iVar4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar7,local_80,0);
        if (iVar4 != 0) goto LAB_00049c40;
        uVar10 = 0x1b7b;
        iVar2 = 0;
        iVar3 = 0;
        local_88 = 0;
        local_84 = iVar4;
      }
    }
    else {
      local_30 = &_Py_TrueStruct;
      local_34 = local_88;
      local_2c = local_30;
      iVar4 = FUN_000260b8(iVar7,&local_34 + -iVar2,iVar9);
      if (iVar4 != 0) goto LAB_00049c34;
      uVar10 = 0x1b66;
      iVar2 = 0;
      local_80 = 0;
      local_84 = iVar4;
    }
    goto LAB_000493e8;
  }
  local_30 = &_Py_TrueStruct;
  local_34 = local_88;
  local_2c = local_30;
  iVar4 = FUN_0002e684(iVar7,&local_34 + -iVar2,iVar9);
  if (iVar4 == 0) {
    uVar10 = 0x1b5d;
    iVar2 = 0;
    local_80 = 0;
    local_84 = iVar4;
    goto LAB_000493e8;
  }
LAB_00049c34:
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  local_80 = local_88;
LAB_00049c40:
  FUN_00026bb0/*=Py_DECREF*/(local_80);
  FUN_00026bb0/*=Py_DECREF*/(iVar7);
  local_80 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1dc/*=ppins*/);
  local_84 = iVar4;
  if (local_80 == 0) {
    uVar10 = 0x1b80;
    iVar2 = 0;
    iVar3 = 0;
    iVar7 = 0;
    local_88 = 0;
    goto LAB_000493e8;
  }
  local_88 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_80,DAT_0015e1e0/*=parse_pin*/);
  if (local_88 == 0) {
    uVar10 = 0x1b82;
    iVar2 = 0;
    iVar3 = 0;
    iVar7 = 0;
    goto LAB_000493e8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_80);
  local_80 = FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,1,0);
  if (local_80 == 0) {
    uVar10 = 0x1b85;
    iVar2 = 0;
    iVar3 = 0;
    iVar7 = 0;
    goto LAB_000493e8;
  }
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_88 + 4),&PyMethod_Type);
  if (iVar2 == 0) {
    iVar3 = 0;
    iVar7 = 0;
  }
  else {
    iVar3 = *(int *)(local_88 + 0xc);
    if (iVar3 == 0) {
      iVar7 = 0;
    }
    else {
      iVar2 = *(int *)(local_88 + 8);
      iVar7 = 1;
      FUN_00027a8c/*=Py_INCREF*/(iVar3);
      FUN_00027a8c/*=Py_INCREF*/(iVar2);
      FUN_00026bb0/*=Py_DECREF*/(local_88);
      local_88 = iVar2;
    }
  }
  iVar9 = iVar7 + 3;
  uVar10 = *(undefined4 *)(local_88 + 4);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyFunction_Type);
  if (iVar2 == 0) {
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar10,&PyCFunction_Type);
    if (((iVar2 == 0) && (iVar2 = PyType_IsSubtype(uVar10,&PyCFunction_Type), iVar2 == 0)) ||
       ((*(uint *)(*(int *)(local_88 + 8) + 8) & 0xffffff8d) != 0x80)) {
      iVar2 = PyTuple_New(iVar9);
      if (iVar2 == 0) {
        uVar10 = 0x1ba6;
        iVar7 = 0;
      }
      else {
        iVar7 = iVar2 + iVar7 * 4;
        if (iVar3 != 0) {
          *(int *)(iVar2 + 0xc) = iVar3;
        }
        *(int *)(iVar7 + 0xc) = local_80;
        FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
        *(undefined **)(iVar7 + 0x10) = &_Py_TrueStruct;
        FUN_00027a8c/*=Py_INCREF*/();
        *(undefined **)(iVar7 + 0x14) = &_Py_TrueStruct;
        iVar7 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_88,iVar2,0);
        if (iVar7 != 0) {
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          goto LAB_00049e94;
        }
        uVar10 = 0x1bb4;
        iVar3 = 0;
        iVar7 = 0;
        local_80 = 0;
      }
    }
    else {
      local_30 = &_Py_TrueStruct;
      local_34 = local_80;
      local_2c = local_30;
      iVar7 = FUN_000260b8(local_88,&local_34 + -iVar7,iVar9);
      if (iVar7 != 0) goto LAB_00049e80;
      uVar10 = 0x1b9f;
      iVar2 = 0;
      iVar7 = 0;
    }
    goto LAB_000493e8;
  }
  local_30 = &_Py_TrueStruct;
  local_34 = local_80;
  local_2c = local_30;
  iVar7 = FUN_0002e684(local_88,&local_34 + -iVar7,iVar9);
  if (iVar7 == 0) {
    uVar10 = 0x1b96;
    iVar2 = 0;
    iVar7 = 0;
    goto LAB_000493e8;
  }
LAB_00049e80:
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00026bb0/*=Py_DECREF*/(local_80);
LAB_00049e94:
  FUN_00026bb0/*=Py_DECREF*/(local_88);
  FUN_00027104/*=Py_XDECREF*/(local_70);
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  local_84 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
  local_70 = iVar4;
  local_6c = iVar7;
  if (local_84 == 0) {
    uVar10 = 0x1bc5;
    iVar2 = 0;
    iVar3 = 0;
    iVar4 = 0;
    local_88 = 0;
    local_80 = 0;
    goto LAB_0004a978;
  }
  local_88 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_84,DAT_0015e1ec/*=add_config_cmd*/);
  if (local_88 == 0) {
    uVar10 = 0x1bc7;
    iVar2 = 0;
    iVar3 = 0;
    iVar4 = 0;
    local_80 = 0;
    goto LAB_0004a978;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_84);
  local_84 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
  if (local_84 == 0) {
    uVar10 = 0x1bca;
    iVar2 = 0;
    iVar3 = 0;
    iVar4 = 0;
    local_80 = 0;
    goto LAB_0004a978;
  }
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_78 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    iVar2 = PyObject_GetItem(local_78,DAT_0015e1f0/*=pin*/);
  }
  else {
    iVar2 = FUN_00029448();
  }
  if (iVar2 == 0) {
    uVar10 = 0x1bcc;
    iVar3 = 0;
    iVar4 = 0;
    local_80 = 0;
    goto LAB_0004a978;
  }
  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
  if (iVar3 == 0) {
    local_80 = PyObject_GetItem(iVar4,DAT_0015e1f0/*=pin*/);
  }
  else {
    local_80 = FUN_00029448();
  }
  if (local_80 == 0) {
    uVar10 = 0x1bce;
    iVar3 = 0;
    iVar4 = 0;
    goto LAB_0004a978;
  }
  iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar7 + 4),&PyDict_Type);
  if (iVar4 == 0) {
    iVar3 = PyObject_GetItem(iVar7,DAT_0015e1f0/*=pin*/);
  }
  else {
    iVar3 = FUN_00029448();
  }
  if (iVar3 == 0) {
    uVar10 = 0x1bd0;
    iVar4 = 0;
    goto LAB_0004a978;
  }
  iVar4 = PyTuple_New(5);
  if (iVar4 == 0) {
    uVar10 = 0x1bd2;
    goto LAB_0004a978;
  }
  *(int *)(iVar4 + 0xc) = local_84;
  FUN_00027a8c/*=Py_INCREF*/(local_7c);
  *(int *)(iVar4 + 0x10) = local_7c;
  *(int *)(iVar4 + 0x18) = local_80;
  *(int *)(iVar4 + 0x14) = iVar2;
  *(int *)(iVar4 + 0x1c) = iVar3;
  iVar2 = PyUnicode_Format(DAT_0015e1f4/*=config_prtouch_pres oid=%d idx=%d swp_pin=%s clk_pin=%s s...*/,iVar4);
  if (iVar2 == 0) {
    uVar10 = 0x1be3;
    iVar2 = 0;
    iVar3 = 0;
    local_84 = 0;
    local_80 = 0;
    goto LAB_0004a978;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar4);
  iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_88 + 4),&PyMethod_Type);
  if ((iVar4 == 0) || (iVar4 = *(int *)(local_88 + 0xc), iVar4 == 0)) {
    iVar4 = 0;
    iVar7 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_88,iVar2);
  }
  else {
    iVar3 = *(int *)(local_88 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar4);
    FUN_00027a8c/*=Py_INCREF*/(iVar3);
    FUN_00026bb0/*=Py_DECREF*/(local_88);
    iVar7 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar3,iVar4,iVar2);
    local_88 = iVar3;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  if (iVar7 == 0) goto LAB_0004aab8;
  FUN_00026bb0/*=Py_DECREF*/(local_88);
  FUN_00026bb0/*=Py_DECREF*/(iVar7);
  local_74 = local_7c;
  local_7c = iVar8;
  goto LAB_00049240;
LAB_0004a6d4:
  uVar10 = 0x1af3;
  iVar2 = 0;
  iVar3 = 0;
  iVar7 = 0;
  iVar4 = 0;
  local_80 = 0;
LAB_0004a58c:
  local_6c = 0;
  uVar11 = 0x62;
  iVar6 = local_6c;
  iVar1 = local_6c;
  local_70 = local_6c;
  goto LAB_0004a11c;
LAB_0004aab8:
  uVar10 = 0x1bf3;
  iVar2 = 0;
  iVar3 = 0;
  iVar4 = 0;
  local_84 = 0;
  local_80 = 0;
LAB_0004a978:
  local_74 = local_7c;
  uVar11 = 0x66;
  iVar7 = 0;
  iVar6 = local_64;
LAB_0004a11c:
  local_7c = iVar8;
  FUN_00027104/*=Py_XDECREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  puVar5 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(local_88);
  FUN_00027104/*=Py_XDECREF*/(local_80);
  FUN_00027104/*=Py_XDECREF*/(iVar7);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres._build_config",uVar10,uVar11,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_00049a48:
  FUN_00027104/*=Py_XDECREF*/(local_78);
  FUN_00027104/*=Py_XDECREF*/(local_74);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00027104/*=Py_XDECREF*/(local_60);
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00027104/*=Py_XDECREF*/(local_70);
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  return puVar5;
}

