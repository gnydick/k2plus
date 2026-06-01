/* FUN_0002e788 @ 0002e788 */

undefined * FUN_0002e788(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int local_64;
  undefined4 local_60;
  undefined4 local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_38 [5];
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015dc70/*=get_float*/);
  if (iVar1 == 0) {
    local_60 = 0xca7d;
    iVar2 = 0;
    local_4c = 0;
LAB_0002f758:
    local_5c = 0x54d;
    iVar7 = local_4c;
    iVar3 = local_4c;
    iVar5 = local_4c;
    iVar4 = local_4c;
    iVar9 = local_4c;
    iVar10 = local_4c;
    local_64 = local_4c;
    local_58 = local_4c;
    local_54 = local_4c;
    local_50 = local_4c;
  }
  else {
    iVar2 = PyDict_New();
    if (iVar2 == 0) {
      local_60 = 0xca7f;
      local_4c = 0;
      goto LAB_0002f758;
    }
    iVar3 = PyDict_SetItem(iVar2,DAT_0015d13c/*=default*/,DAT_0015db94);
    if (iVar3 < 0) {
      local_64 = 0;
      local_60 = 0xca81;
      local_5c = 0x54d;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      local_4c = 0;
      iVar7 = 0;
      iVar3 = 0;
      iVar5 = 0;
      iVar4 = 0;
      iVar9 = 0;
      iVar10 = 0;
      goto LAB_0002f7d4;
    }
    local_4c = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,DAT_0015d154,iVar2);
    if (local_4c == 0) {
      local_60 = 0xca82;
      goto LAB_0002f758;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015dc70/*=get_float*/);
    if (iVar4 == 0) {
      local_60 = 0xca90;
      iVar2 = 0;
      local_50 = 0;
LAB_0002f8a0:
      local_5c = 0x54e;
      iVar7 = local_50;
      iVar1 = local_50;
      iVar3 = local_50;
      iVar5 = local_50;
      iVar9 = local_50;
      iVar10 = local_50;
      local_64 = local_50;
      local_58 = local_50;
      local_54 = local_50;
    }
    else {
      iVar2 = PyDict_New();
      if (iVar2 == 0) {
        local_60 = 0xca92;
        local_50 = 0;
        goto LAB_0002f8a0;
      }
      iVar1 = PyDict_SetItem(iVar2,DAT_0015d13c/*=default*/,DAT_0015db00);
      if (iVar1 < 0) {
        local_64 = 0;
        local_60 = 0xca94;
        local_5c = 0x54e;
        local_58 = 0;
        local_54 = 0;
        local_50 = 0;
        iVar7 = 0;
        iVar1 = 0;
        iVar3 = 0;
        iVar5 = 0;
        iVar9 = 0;
        iVar10 = 0;
        goto LAB_0002f7d4;
      }
      local_50 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar4,DAT_0015d15c,iVar2);
      if (local_50 == 0) {
        local_60 = 0xca95;
        goto LAB_0002f8a0;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar4);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015dc70/*=get_float*/);
      if (iVar1 == 0) {
        local_60 = 0xcaa3;
        iVar2 = 0;
        local_54 = 0;
LAB_0002f96c:
        local_5c = 0x54f;
        iVar7 = local_54;
        iVar3 = local_54;
        iVar5 = local_54;
        iVar4 = local_54;
        iVar9 = local_54;
        iVar10 = local_54;
        local_64 = local_54;
        local_58 = local_54;
      }
      else {
        iVar2 = PyDict_New();
        if (iVar2 == 0) {
          local_60 = 0xcaa5;
          local_54 = 0;
          goto LAB_0002f96c;
        }
        iVar3 = PyDict_SetItem(iVar2,DAT_0015d13c/*=default*/,DAT_0015db90);
        if (iVar3 < 0) {
          local_64 = 0;
          local_60 = 0xcaa7;
          local_5c = 0x54f;
          local_58 = 0;
          local_54 = 0;
          iVar7 = 0;
          iVar3 = 0;
          iVar5 = 0;
          iVar4 = 0;
          iVar9 = 0;
          iVar10 = 0;
          goto LAB_0002f7d4;
        }
        local_54 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,DAT_0015cd48,iVar2);
        if (local_54 == 0) {
          local_60 = 0xcaa8;
          goto LAB_0002f96c;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015dc70/*=get_float*/);
        if (iVar4 == 0) {
          local_60 = 0xcab6;
          iVar2 = 0;
          local_58 = 0;
LAB_0002fa28:
          local_5c = 0x551;
          iVar7 = local_58;
          iVar1 = local_58;
          iVar3 = local_58;
          iVar5 = local_58;
          iVar9 = local_58;
          iVar10 = local_58;
          local_64 = local_58;
        }
        else {
          iVar2 = PyDict_New();
          if (iVar2 == 0) {
            local_60 = 0xcab8;
            local_58 = 0;
            goto LAB_0002fa28;
          }
          iVar1 = PyDict_SetItem(iVar2,DAT_0015d13c/*=default*/,DAT_0015cc98);
          if (iVar1 < 0) {
            local_64 = 0;
            local_60 = 0xcaba;
            local_5c = 0x551;
            local_58 = 0;
            iVar7 = 0;
            iVar1 = 0;
            iVar3 = 0;
            iVar5 = 0;
            iVar9 = 0;
            iVar10 = 0;
            goto LAB_0002f7d4;
          }
          local_58 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar4,DAT_0015d164,iVar2);
          if (local_58 == 0) {
            local_60 = 0xcabb;
            goto LAB_0002fa28;
          }
          FUN_00026bb0/*=Py_DECREF*/(iVar4);
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
          if (iVar2 == 0) {
            local_60 = 0xcac9;
            iVar3 = 0;
            iVar5 = 0;
            iVar4 = 0;
            iVar9 = 0;
LAB_0002ea58:
            local_64 = 0;
            local_5c = 0x552;
            iVar7 = local_64;
            iVar1 = local_64;
            iVar10 = local_64;
          }
          else {
            iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015dc78/*=not_linear_a:{:.6f} not_linear_b:{:.6f} not_linear_c:{:.6...*/,DAT_0015dc74/*=format*/);
            if (iVar5 == 0) {
              local_60 = 0xcacb;
              iVar3 = 0;
              iVar4 = 0;
              iVar9 = 0;
              goto LAB_0002ea58;
            }
            iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar5 + 4),&PyMethod_Type);
            if (iVar1 == 0) {
              iVar1 = 0;
              iVar9 = 0;
            }
            else {
              iVar9 = *(int *)(iVar5 + 0xc);
              if (iVar9 == 0) {
                iVar1 = 0;
              }
              else {
                iVar3 = *(int *)(iVar5 + 8);
                FUN_00027a8c/*=Py_INCREF*/(iVar9);
                FUN_00027a8c/*=Py_INCREF*/(iVar3);
                iVar1 = 1;
                FUN_00026bb0/*=Py_DECREF*/(iVar5);
                iVar5 = iVar3;
              }
            }
            iVar4 = iVar1 + 4;
            uVar8 = *(undefined4 *)(iVar5 + 4);
            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyFunction_Type);
            if (iVar3 == 0) {
              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyCFunction_Type);
              if (((iVar3 == 0) && (iVar3 = PyType_IsSubtype(uVar8,&PyCFunction_Type), iVar3 == 0))
                 || ((*(uint *)(*(int *)(iVar5 + 8) + 8) & 0xffffff8d) != 0x80)) {
                iVar3 = PyTuple_New(iVar4);
                if (iVar3 == 0) {
                  local_60 = 0xcaea;
                  iVar4 = 0;
                }
                else {
                  if (iVar9 != 0) {
                    *(int *)(iVar3 + 0xc) = iVar9;
                  }
                  iVar1 = iVar3 + iVar1 * 4;
                  FUN_00027a8c/*=Py_INCREF*/(local_4c);
                  *(int *)(iVar1 + 0xc) = local_4c;
                  FUN_00027a8c/*=Py_INCREF*/(local_50);
                  *(int *)(iVar1 + 0x10) = local_50;
                  FUN_00027a8c/*=Py_INCREF*/(local_54);
                  *(int *)(iVar1 + 0x14) = local_54;
                  FUN_00027a8c/*=Py_INCREF*/(local_58);
                  *(int *)(iVar1 + 0x18) = local_58;
                  iVar4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar5,iVar3,0);
                  if (iVar4 != 0) {
                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                    goto LAB_0002eba0;
                  }
                  local_60 = 0xcafb;
                  iVar9 = 0;
                }
              }
              else {
                local_38[0] = local_4c;
                local_38[1] = local_50;
                local_38[2] = local_54;
                local_38[3] = local_58;
                iVar4 = FUN_000260b8(iVar5,local_38 + -iVar1,iVar4);
                if (iVar4 != 0) goto LAB_0002eb98;
                local_60 = 0xcae4;
                iVar3 = 0;
              }
              goto LAB_0002ea58;
            }
            local_38[0] = local_4c;
            local_38[1] = local_50;
            local_38[2] = local_54;
            local_38[3] = local_58;
            iVar4 = FUN_0002e684(iVar5,local_38 + -iVar1,iVar4);
            if (iVar4 == 0) {
              local_60 = 0xcadc;
              iVar3 = 0;
              goto LAB_0002ea58;
            }
LAB_0002eb98:
            FUN_00027104/*=Py_XDECREF*/(iVar9);
LAB_0002eba0:
            FUN_00026bb0/*=Py_DECREF*/(iVar5);
            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
            iVar1 = iVar2;
            if (iVar3 == 0) {
              iVar9 = 0;
              iVar5 = 0;
            }
            else {
              iVar5 = *(int *)(iVar2 + 0xc);
              if (iVar5 == 0) {
                iVar9 = 0;
              }
              else {
                iVar1 = *(int *)(iVar2 + 8);
                FUN_00027a8c/*=Py_INCREF*/(iVar5);
                FUN_00027a8c/*=Py_INCREF*/(iVar1);
                iVar9 = 1;
                FUN_00026bb0/*=Py_DECREF*/(iVar2);
              }
            }
            uVar8 = *(undefined4 *)(iVar1 + 4);
            iVar7 = iVar9 + 2;
            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyFunction_Type);
            iVar2 = iVar1;
            if (iVar3 == 0) {
              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyCFunction_Type);
              if (((iVar3 == 0) && (iVar3 = PyType_IsSubtype(uVar8,&PyCFunction_Type), iVar3 == 0))
                 || ((*(uint *)(*(int *)(iVar1 + 8) + 8) & 0xffffff8d) != 0x80)) {
                iVar3 = PyTuple_New(iVar7);
                if (iVar3 == 0) {
                  local_60 = 51999;
                  iVar9 = 0;
                }
                else {
                  iVar9 = iVar3 + iVar9 * 4;
                  if (iVar5 != 0) {
                    *(int *)(iVar3 + 0xc) = iVar5;
                  }
                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015dc7c/*=WHY_DEBUG*/);
                  iVar5 = DAT_0015dc7c/*=WHY_DEBUG*/;
                  *(int *)(iVar9 + 0x10) = iVar4;
                  *(int *)(iVar9 + 0xc) = iVar5;
                  iVar9 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,iVar3,0);
                  if (iVar9 != 0) goto LAB_0002ed70;
                  local_60 = 0xcb2a;
                  iVar5 = 0;
                  iVar4 = 0;
                  iVar9 = 0;
                }
              }
              else {
                local_38[0] = DAT_0015dc7c/*=WHY_DEBUG*/;
                local_38[1] = iVar4;
                iVar9 = FUN_000260b8(iVar1,local_38 + -iVar9,iVar7);
                if (iVar9 != 0) goto LAB_0002ed64;
                local_60 = 0xcb18;
                iVar3 = 0;
                iVar9 = 0;
              }
              goto LAB_0002ea58;
            }
            local_38[0] = DAT_0015dc7c/*=WHY_DEBUG*/;
            local_38[1] = iVar4;
            iVar9 = FUN_0002e684(iVar1,local_38 + -iVar9,iVar7);
            if (iVar9 == 0) {
              local_60 = 0xcb0f;
              iVar3 = 0;
              iVar9 = 0;
              goto LAB_0002ea58;
            }
LAB_0002ed64:
            FUN_00027104/*=Py_XDECREF*/(iVar5);
            iVar3 = iVar4;
LAB_0002ed70:
            FUN_00026bb0/*=Py_DECREF*/(iVar3);
            FUN_00026bb0/*=Py_DECREF*/(iVar1);
            FUN_00026bb0/*=Py_DECREF*/(iVar9);
            iVar1 = FUN_00029ee4(local_58,DAT_0015cc98,0);
            if (iVar1 == 0) {
              local_60 = 0xcb38;
              local_5c = 0x554;
              iVar7 = 0;
              iVar2 = 0;
              iVar5 = 0;
              iVar4 = 0;
              iVar10 = 0;
              local_64 = 0;
              iVar3 = 0;
              iVar9 = 0;
              goto LAB_0002f7d4;
            }
            iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
            if (iVar2 < 0) {
              local_60 = 0xcb3a;
              local_5c = 0x554;
LAB_0002fbac:
              iVar3 = 0;
              iVar5 = iVar1;
LAB_0002fd7c:
              iVar9 = 0;
LAB_0002fdf0:
              local_64 = 0;
              iVar7 = 0;
              iVar2 = iVar7;
              iVar1 = iVar5;
              iVar5 = iVar7;
              iVar4 = 0;
              iVar10 = 0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(iVar1);
              if (iVar2 == 0) {
                iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/,local_58);
                if (-1 < iVar1) {
LAB_0002f188:
                  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
                  if (iVar1 == 0) {
                    local_60 = 0xcbee;
                    iVar7 = 0;
                  }
                  else {
                    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015dc84/*=target_temp*/);
                    if (iVar2 != 0) {
                      FUN_00026bb0/*=Py_DECREF*/(iVar1);
                      iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc90/*=lst_temp*/,iVar2);
                      if (iVar1 < 0) {
                        iVar7 = 0;
                        local_64 = 0;
                        local_60 = 0xcbf3;
                        local_5c = 0x55c;
                        iVar1 = iVar7;
                        iVar3 = iVar7;
                        iVar5 = iVar7;
                        iVar4 = iVar7;
                        iVar9 = iVar7;
                        iVar10 = iVar7;
                        goto LAB_0002f7d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
                      if (iVar1 == 0) {
                        local_60 = 0xcbfd;
                        iVar7 = 0;
                        iVar3 = 0;
                        iVar5 = 0;
                        iVar4 = 0;
                        iVar9 = 0;
                        iVar10 = 0;
                        local_64 = 0;
                      }
                      else {
                        iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015dc94/*=get_z_now_comp now_comp:{:.3f} target_temp:{:.2f} G28_tem...*/,DAT_0015dc74/*=format*/);
                        if (iVar3 == 0) {
                          local_60 = 0xcbff;
                          iVar7 = 0;
                          iVar5 = 0;
                          iVar4 = 0;
                          iVar9 = 0;
                          iVar10 = 0;
                          local_64 = 0;
                        }
                        else {
                          iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/);
                          if (iVar4 == 0) {
                            local_60 = 0xcc01;
                            iVar7 = 0;
                            iVar5 = 0;
                            iVar9 = 0;
                            iVar10 = 0;
                            local_64 = 0;
                          }
                          else {
                            iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
                            if (iVar5 == 0) {
                              local_60 = 0xcc03;
                              iVar7 = 0;
                              iVar9 = 0;
                              iVar10 = 0;
                              local_64 = 0;
                            }
                            else {
                              local_64 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015dc84/*=target_temp*/);
                              if (local_64 == 0) {
                                local_60 = 0xcc05;
                                iVar7 = 0;
                                iVar9 = 0;
                                iVar10 = 0;
                              }
                              else {
                                FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc88/*=g28_temp*/);
                                if (iVar5 == 0) {
                                  local_60 = 0xcc08;
                                  iVar7 = 0;
                                  iVar9 = 0;
                                  iVar10 = 0;
                                }
                                else {
                                  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type);
                                  if (iVar2 == 0) {
                                    iVar10 = 0;
                                    iVar2 = 0;
                                  }
                                  else {
                                    iVar10 = *(int *)(iVar3 + 0xc);
                                    if (iVar10 == 0) {
                                      iVar2 = 0;
                                    }
                                    else {
                                      iVar9 = *(int *)(iVar3 + 8);
                                      iVar2 = 1;
                                      FUN_00027a8c/*=Py_INCREF*/(iVar10);
                                      FUN_00027a8c/*=Py_INCREF*/(iVar9);
                                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                      iVar3 = iVar9;
                                    }
                                  }
                                  uVar8 = *(undefined4 *)(iVar3 + 4);
                                  iVar7 = iVar2 + 3;
                                  iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyFunction_Type);
                                  if (iVar9 == 0) {
                                    iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyCFunction_Type);
                                    if (((iVar9 == 0) &&
                                        (iVar9 = PyType_IsSubtype(uVar8,&PyCFunction_Type),
                                        iVar9 == 0)) ||
                                       ((*(uint *)(*(int *)(iVar3 + 8) + 8) & 0xffffff8d) != 0x80))
                                    {
                                      iVar7 = PyTuple_New(iVar7);
                                      if (iVar7 == 0) {
                                        local_60 = 0xcc2d;
                                        iVar9 = 0;
                                      }
                                      else {
                                        iVar2 = iVar7 + iVar2 * 4;
                                        if (iVar10 != 0) {
                                          *(int *)(iVar7 + 0xc) = iVar10;
                                        }
                                        *(int *)(iVar2 + 0xc) = iVar4;
                                        *(int *)(iVar2 + 0x10) = local_64;
                                        *(int *)(iVar2 + 0x14) = iVar5;
                                        iVar9 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar3,iVar7,0);
                                        if (iVar9 != 0) {
                                          FUN_00026bb0/*=Py_DECREF*/(iVar7);
                                          goto LAB_0002f330;
                                        }
                                        local_60 = 0xcc3b;
                                        iVar5 = 0;
                                        iVar4 = 0;
                                        iVar10 = 0;
                                        local_64 = 0;
                                      }
                                    }
                                    else {
                                      local_38[0] = iVar4;
                                      local_38[1] = local_64;
                                      local_38[2] = iVar5;
                                      iVar9 = FUN_000260b8(iVar3,local_38 + -iVar2,iVar7);
                                      if (iVar9 != 0) goto LAB_0002f310;
                                      local_60 = 0xcc24;
                                      iVar7 = 0;
                                    }
                                  }
                                  else {
                                    local_38[0] = iVar4;
                                    local_38[1] = local_64;
                                    local_38[2] = iVar5;
                                    iVar9 = FUN_0002e684(iVar3,local_38 + -iVar2,iVar7);
                                    if (iVar9 == 0) {
                                      local_60 = 0xcc19;
                                      iVar7 = 0;
                                    }
                                    else {
LAB_0002f310:
                                      FUN_00027104/*=Py_XDECREF*/(iVar10);
                                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                      FUN_00026bb0/*=Py_DECREF*/(local_64);
                                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
LAB_0002f330:
                                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type
                                                          );
                                      iVar2 = iVar1;
                                      if (iVar3 == 0) {
                                        iVar5 = 0;
                                        iVar3 = 0;
                                      }
                                      else {
                                        iVar3 = *(int *)(iVar1 + 0xc);
                                        if (iVar3 == 0) {
                                          iVar5 = 0;
                                        }
                                        else {
                                          iVar2 = *(int *)(iVar1 + 8);
                                          iVar5 = 1;
                                          FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                          FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                          FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                        }
                                      }
                                      uVar8 = *(undefined4 *)(iVar2 + 4);
                                      iVar7 = iVar5 + 2;
                                      iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyFunction_Type);
                                      iVar1 = iVar2;
                                      if (iVar4 == 0) {
                                        iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyCFunction_Type);
                                        if (((iVar4 == 0) &&
                                            (iVar4 = PyType_IsSubtype(uVar8,&PyCFunction_Type),
                                            iVar4 == 0)) ||
                                           ((*(uint *)(*(int *)(iVar2 + 8) + 8) & 0xffffff8d) !=
                                            0x80)) {
                                          iVar7 = PyTuple_New(iVar7);
                                          if (iVar7 == 0) {
                                            local_60 = 0xcc5f;
                                            iVar5 = 0;
                                            iVar4 = 0;
                                            iVar10 = 0;
                                            local_64 = 0;
                                          }
                                          else {
                                            iVar5 = iVar7 + iVar5 * 4;
                                            if (iVar3 != 0) {
                                              *(int *)(iVar7 + 0xc) = iVar3;
                                            }
                                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015dc7c/*=WHY_DEBUG*/);
                                            iVar3 = DAT_0015dc7c/*=WHY_DEBUG*/;
                                            *(int *)(iVar5 + 0x10) = iVar9;
                                            *(int *)(iVar5 + 0xc) = iVar3;
                                            iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar2,iVar7,0);
                                            if (iVar5 != 0) goto LAB_0002f6c8;
                                            local_60 = 0xcc6a;
                                            iVar3 = 0;
                                            iVar5 = 0;
                                            iVar4 = 0;
                                            iVar9 = 0;
                                            iVar10 = 0;
                                            local_64 = 0;
                                          }
                                        }
                                        else {
                                          local_38[0] = DAT_0015dc7c/*=WHY_DEBUG*/;
                                          local_38[1] = iVar9;
                                          iVar5 = FUN_000260b8(iVar2,local_38 + -iVar5,iVar7);
                                          if (iVar5 != 0) goto LAB_0002f6bc;
                                          local_60 = 0xcc58;
                                          iVar7 = 0;
                                          iVar5 = 0;
                                          iVar4 = 0;
                                          iVar10 = 0;
                                          local_64 = 0;
                                        }
                                      }
                                      else {
                                        local_38[0] = DAT_0015dc7c/*=WHY_DEBUG*/;
                                        local_38[1] = iVar9;
                                        iVar5 = FUN_0002e684(iVar2,local_38 + -iVar5,iVar7);
                                        if (iVar5 != 0) {
LAB_0002f6bc:
                                          FUN_00027104/*=Py_XDECREF*/(iVar3);
                                          iVar7 = iVar9;
LAB_0002f6c8:
                                          FUN_00026bb0/*=Py_DECREF*/(iVar7);
                                          FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                          FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                          puVar6 = &_Py_NoneStruct;
                                          FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                          goto LAB_0002f6f8;
                                        }
                                        local_60 = 0xcc4f;
                                        iVar7 = 0;
                                        iVar5 = 0;
                                        iVar4 = 0;
                                        iVar10 = 0;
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
                      local_5c = 0x55d;
                      iVar2 = 0;
                      goto LAB_0002f7d4;
                    }
                    local_60 = 0xcbf0;
                    iVar7 = iVar2;
                  }
                  local_5c = 0x55c;
                  iVar2 = iVar7;
                  iVar3 = iVar7;
                  iVar5 = iVar7;
                  iVar4 = iVar7;
                  iVar9 = iVar7;
                  iVar10 = iVar7;
                  local_64 = iVar7;
                  goto LAB_0002f7d4;
                }
                local_60 = 0xcbe3;
                local_5c = 0x55b;
              }
              else {
                iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015cfcc/*=temp_non_linaer_a*/,local_4c);
                if (iVar1 < 0) {
                  local_60 = 0xcb45;
                  local_5c = 0x555;
                }
                else {
                  iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015cfd4/*=temp_non_linaer_b*/,local_50);
                  if (iVar1 < 0) {
                    local_60 = 0xcb4e;
                    local_5c = 0x556;
                  }
                  else {
                    iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015cfdc/*=temp_non_linaer_c*/,local_54);
                    if (-1 < iVar1) {
                      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d678/*=get_temp_compensate*/);
                      if (iVar2 == 0) {
                        local_60 = 0xcb60;
                        iVar3 = 0;
                        iVar5 = 0;
                        iVar4 = 0;
                        iVar9 = 0;
                        local_64 = 0;
                      }
                      else {
                        iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
                        if (iVar3 == 0) {
                          local_60 = 0xcb62;
                          iVar5 = 0;
                          iVar4 = 0;
                          iVar9 = 0;
                          local_64 = 0;
                        }
                        else {
                          iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015dc84/*=target_temp*/);
                          if (iVar4 == 0) {
                            local_60 = 0xcb64;
                            iVar5 = 0;
                            iVar9 = 0;
                            local_64 = 0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(iVar3);
                            iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc88/*=g28_temp*/);
                            if (iVar3 == 0) {
                              local_60 = 0xcb67;
                              local_64 = 0;
                              iVar9 = 0;
                              iVar5 = 0;
                            }
                            else {
                              iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
                              iVar7 = iVar2;
                              if (iVar1 == 0) {
                                iVar1 = 0;
                                iVar5 = 0;
                              }
                              else {
                                iVar5 = *(int *)(iVar2 + 0xc);
                                if (iVar5 == 0) {
                                  iVar1 = 0;
                                }
                                else {
                                  iVar7 = *(int *)(iVar2 + 8);
                                  FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                  FUN_00027a8c/*=Py_INCREF*/(iVar7);
                                  iVar1 = 1;
                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                }
                              }
                              uVar8 = *(undefined4 *)(iVar7 + 4);
                              iVar10 = iVar1 + 2;
                              iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyFunction_Type);
                              iVar2 = iVar7;
                              if (iVar9 == 0) {
                                iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar8,&PyCFunction_Type);
                                if (((iVar9 == 0) &&
                                    (iVar9 = PyType_IsSubtype(uVar8,&PyCFunction_Type), iVar9 == 0))
                                   || ((*(uint *)(*(int *)(iVar7 + 8) + 8) & 0xffffff8d) != 0x80)) {
                                  iVar9 = PyTuple_New(iVar10);
                                  if (iVar9 == 0) {
                                    local_60 = 0xcb8a;
                                    local_64 = 0;
                                  }
                                  else {
                                    iVar1 = iVar9 + iVar1 * 4;
                                    if (iVar5 != 0) {
                                      *(int *)(iVar9 + 0xc) = iVar5;
                                    }
                                    *(int *)(iVar1 + 0xc) = iVar4;
                                    *(int *)(iVar1 + 0x10) = iVar3;
                                    iVar1 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar7,iVar9,0);
                                    if (iVar1 != 0) goto LAB_0002f000;
                                    local_60 = 0xcb95;
                                    iVar3 = 0;
                                    iVar5 = 0;
                                    iVar4 = 0;
                                    local_64 = iVar1;
                                  }
                                }
                                else {
                                  local_38[0] = iVar4;
                                  local_38[1] = iVar3;
                                  iVar1 = FUN_000260b8(iVar7,local_38 + -iVar1,iVar10);
                                  if (iVar1 != 0) goto LAB_0002efec;
                                  local_60 = 0xcb82;
                                  iVar9 = 0;
                                  local_64 = iVar1;
                                }
                              }
                              else {
                                local_38[0] = iVar4;
                                local_38[1] = iVar3;
                                iVar1 = FUN_0002e684(iVar7,local_38 + -iVar1,iVar10);
                                if (iVar1 != 0) {
LAB_0002efec:
                                  FUN_00027104/*=Py_XDECREF*/(iVar5);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                  iVar9 = iVar3;
LAB_0002f000:
                                  FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar7);
                                  iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/,iVar1);
                                  if (iVar2 < 0) {
                                    local_60 = 0xcb9a;
                                    local_5c = 0x558;
                                    goto LAB_0002fbac;
                                  }
                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/);
                                  if (iVar1 == 0) {
                                    local_60 = 0xcba5;
                                    iVar3 = 0;
                                    iVar9 = 0;
                                  }
                                  else {
                                    iVar9 = PyFloat_FromDouble(0x9999999a);
                                    if (iVar9 == 0) {
                                      local_60 = 0xcba7;
                                      iVar3 = 0;
                                    }
                                    else {
                                      iVar3 = PyObject_RichCompare(iVar9,iVar1,0);
                                      if (iVar3 == 0) {
                                        local_60 = 0xcba9;
                                      }
                                      else {
                                        FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                        iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar3);
                                        iVar5 = iVar1;
                                        if (iVar2 < 0) {
                                          local_60 = 0xcbab;
                                          local_5c = 0x559;
                                          goto LAB_0002fd7c;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                        if (iVar2 == 0) {
                                          FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                        }
                                        else {
                                          iVar5 = PyFloat_FromDouble(0x9999999a);
                                          if (iVar5 == 0) {
                                            local_60 = 0xcbae;
                                            iVar3 = 0;
                                            iVar9 = 0;
                                            goto LAB_0002fd14;
                                          }
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                        FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                        FUN_00026bb0/*=Py_DECREF*/();
                                        iVar3 = PyLong_FromLong(0);
                                        iVar1 = iVar5;
                                        if (iVar3 == 0) {
                                          local_60 = 0xcbbb;
                                          iVar9 = 0;
                                        }
                                        else {
                                          iVar9 = PyObject_RichCompare(iVar5,iVar3,4);
                                          if (iVar9 != 0) {
                                            FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                            iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar9);
                                            if (-1 < iVar2) {
                                              FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                              if (iVar2 == 0) {
                                                iVar1 = PyLong_FromLong(0);
                                                if (iVar1 == 0) {
                                                  local_60 = 0xcbc5;
                                                  iVar3 = 0;
                                                  iVar9 = 0;
                                                  iVar1 = iVar5;
                                                  goto LAB_0002fd14;
                                                }
                                              }
                                              else {
                                                FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                              }
                                              FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                              FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                              FUN_00026bb0/*=Py_DECREF*/();
                                              iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/,iVar1);
                                              if (iVar2 < 0) {
                                                local_60 = 0xcbce;
                                                local_5c = 0x559;
                                                goto LAB_0002fbac;
                                              }
                                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                              goto LAB_0002f188;
                                            }
                                            local_60 = 0xcbbf;
                                            local_5c = 0x559;
                                            iVar3 = 0;
                                            goto LAB_0002fdf0;
                                          }
                                          local_60 = 0xcbbd;
                                        }
                                      }
                                    }
                                  }
LAB_0002fd14:
                                  local_64 = 0;
                                  local_5c = 0x559;
                                  iVar7 = local_64;
                                  iVar2 = 0;
                                  iVar5 = local_64;
                                  iVar4 = local_64;
                                  iVar10 = local_64;
                                  goto LAB_0002f7d4;
                                }
                                local_60 = 0xcb78;
                                iVar9 = 0;
                                local_64 = iVar1;
                              }
                            }
                          }
                        }
                      }
                      local_5c = 0x558;
                      iVar7 = local_64;
                      iVar1 = local_64;
                      iVar10 = local_64;
                      goto LAB_0002f7d4;
                    }
                    local_60 = 0xcb57;
                    local_5c = 0x557;
                  }
                }
              }
              local_64 = 0;
              iVar7 = 0;
              iVar2 = 0;
              iVar1 = 0;
              iVar3 = 0;
              iVar5 = 0;
              iVar4 = 0;
              iVar9 = 0;
              iVar10 = 0;
            }
          }
        }
      }
    }
  }
LAB_0002f7d4:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar9);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(local_64);
  FUN_00027104/*=Py_XDECREF*/(iVar10);
  puVar6 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(iVar7);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_SET_TEMP_NOT_LINEAR",local_60,
               local_5c,"klippy/extras/prtouch_v3_wrapper.py");
LAB_0002f6f8:
  FUN_00027104/*=Py_XDECREF*/(local_4c);
  FUN_00027104/*=Py_XDECREF*/(local_50);
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(local_58);
  return puVar6;
}

