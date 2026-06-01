/* FUN_000b4f74 @ 000b4f74 */

/* WARNING: Type propagation algorithm not settling */

undefined * FUN_000b4f74(undefined4 param_1)

{
  int ****ppppiVar1;
  int *******pppppppiVar2;
  int *******pppppppiVar3;
  int *******pppppppiVar4;
  int *******pppppppiVar5;
  int iVar6;
  int iVar7;
  int *******pppppppiVar8;
  int *******pppppppiVar9;
  int *******pppppppiVar10;
  int ******ppppppiVar11;
  int *******pppppppiVar12;
  int ******ppppppiVar13;
  int *****pppppiVar14;
  undefined4 uVar15;
  int *****pppppiVar16;
  undefined *puVar17;
  int iVar18;
  int *******local_6c;
  undefined4 local_68;
  int *******local_64;
  undefined4 local_60;
  int *******local_5c;
  int *******local_58;
  int *******local_54;
  int *******local_48;
  int *******local_44;
  int *******local_40;
  int *******local_3c;
  int *******local_38;
  int *******local_34;
  int *******local_30;
  int *******local_2c;
  
  local_48 = (int *******)0x0;
  local_44 = (int *******)0x0;
  local_40 = (int *******)0x0;
  local_3c = (int *******)0x0;
  pppppppiVar2 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e200/*=cmd_start*/);
  if (pppppppiVar2 == (int *******)0x0) {
    local_68 = 0x38f0;
    pppppppiVar4 = (int *******)0x0;
    pppppppiVar5 = (int *******)0x0;
    pppppppiVar8 = (int *******)0x0;
    local_6c = (int *******)0x0;
    local_64 = (int *******)0x0;
    local_58 = (int *******)0x0;
    local_54 = (int *******)0x0;
  }
  else {
    pppppppiVar3 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar2,DAT_0015e014/*=send*/);
    local_48 = pppppppiVar3;
    if (pppppppiVar3 == (int *******)0x0) {
      local_68 = 0x38f2;
      pppppppiVar4 = (int *******)0x0;
      pppppppiVar5 = (int *******)0x0;
      pppppppiVar8 = (int *******)0x0;
      local_6c = (int *******)0x0;
      local_64 = (int *******)0x0;
      local_58 = (int *******)0x0;
      local_54 = (int *******)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
      pppppppiVar2 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
      if (pppppppiVar2 == (int *******)0x0) {
        local_68 = 0x38f5;
        pppppppiVar4 = (int *******)0x0;
        pppppppiVar5 = (int *******)0x0;
        pppppppiVar8 = (int *******)0x0;
        local_6c = (int *******)0x0;
        local_64 = (int *******)0x0;
        local_58 = (int *******)0x0;
        local_54 = (int *******)0x0;
      }
      else {
        local_6c = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e184/*=cfg_regs*/);
        if (local_6c == (int *******)0x0) {
          local_68 = 0x38f7;
          pppppppiVar4 = (int *******)0x0;
          pppppppiVar5 = (int *******)0x0;
          pppppppiVar8 = (int *******)0x0;
          local_64 = (int *******)0x0;
          local_58 = (int *******)0x0;
          local_54 = (int *******)0x0;
        }
        else {
          pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
          local_44 = pppppppiVar4;
          if (pppppppiVar4 == (int *******)0x0) {
            local_68 = 0x38f9;
            pppppppiVar4 = (int *******)0x0;
            pppppppiVar5 = (int *******)0x0;
            pppppppiVar8 = (int *******)0x0;
            local_64 = (int *******)0x0;
            local_58 = (int *******)0x0;
            local_54 = (int *******)0x0;
          }
          else {
            pppppppiVar5 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar4,DAT_0015ea84/*=seconds_to_clock*/);
            if (pppppppiVar5 == (int *******)0x0) {
              local_68 = 0x38fb;
              pppppppiVar4 = (int *******)0x0;
              pppppppiVar8 = (int *******)0x0;
              local_64 = (int *******)0x0;
              local_58 = (int *******)0x0;
              local_54 = (int *******)0x0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
              pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e150/*=acq_tkms*/);
              local_44 = pppppppiVar4;
              if (pppppppiVar4 == (int *******)0x0) {
                local_68 = 0x38fe;
                pppppppiVar4 = (int *******)0x0;
                pppppppiVar8 = (int *******)0x0;
                local_64 = (int *******)0x0;
                local_58 = (int *******)0x0;
                local_54 = (int *******)0x0;
              }
              else {
                iVar6 = FUN_000abbb0(0,pppppppiVar4,DAT_0015db80);
                if (iVar6 == 0) {
                  local_68 = 0x3900;
                  pppppppiVar4 = (int *******)0x0;
                  pppppppiVar8 = (int *******)0x0;
                  local_64 = (int *******)0x0;
                  local_58 = (int *******)0x0;
                  local_54 = (int *******)0x0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                  local_44 = (int *******)0x0;
                  iVar7 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar5[1],&PyMethod_Type);
                  if ((iVar7 != 0) &&
                     (local_44 = (int *******)pppppppiVar5[3], local_44 != (int *******)0x0)) {
                    pppppppiVar4 = (int *******)pppppppiVar5[2];
                    FUN_00027a8c/*=Py_INCREF*/();
                    FUN_00027a8c/*=Py_INCREF*/(pppppppiVar4);
                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar5);
                    pppppppiVar5 = pppppppiVar4;
                  }
                  pppppppiVar4 = local_44;
                  if (local_44 == (int *******)0x0) {
                    local_54 = (int *******)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(pppppppiVar5,iVar6);
                  }
                  else {
                    local_54 = (int *******)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(pppppppiVar5,local_44,iVar6);
                  }
                  FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
                  local_44 = (int *******)0x0;
                  FUN_00026bb0/*=Py_DECREF*/(iVar6);
                  if (local_54 != (int *******)0x0) {
                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar5);
                    pppppppiVar5 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015eb00/*=tri_fter*/);
                    if (pppppppiVar5 == (int *******)0x0) {
                      local_68 = 0x391b;
                      pppppppiVar8 = (int *******)0x0;
                      local_64 = (int *******)0x0;
                    }
                    else {
                      pppppppiVar8 = (int *******)FUN_0002d990/*=__Pyx_GetItemInt*/(pppppppiVar5,0,0);
                      if (pppppppiVar8 == (int *******)0x0) {
                        local_68 = 0x391d;
                        local_64 = (int *******)0x0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar5);
                        iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar8[1],&PyLong_Type);
                        if (iVar6 == 0) {
                          pppppppiVar5 = (int *******)PyNumber_Long(pppppppiVar8);
                          if (pppppppiVar5 == (int *******)0x0) {
                            local_68 = 0x3920;
                            local_64 = (int *******)0x0;
                            goto LAB_000b6288;
                          }
                        }
                        else {
                          FUN_00027a8c/*=Py_INCREF*/();
                          pppppppiVar5 = pppppppiVar8;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar8);
                        pppppppiVar8 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015eb00/*=tri_fter*/);
                        if (pppppppiVar8 == (int *******)0x0) {
                          local_68 = 0x3923;
                          local_64 = (int *******)0x0;
                        }
                        else {
                          pppppppiVar4 = (int *******)FUN_0002d990/*=__Pyx_GetItemInt*/(pppppppiVar8,1,0);
                          local_44 = pppppppiVar4;
                          if (pppppppiVar4 == (int *******)0x0) {
                            local_68 = 0x3925;
                            local_64 = (int *******)0x0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar8);
                            iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar4[1],&PyLong_Type);
                            if (iVar6 == 0) {
                              pppppppiVar8 = (int *******)PyNumber_Long(pppppppiVar4);
                              if (pppppppiVar8 == (int *******)0x0) {
                                local_68 = 0x3928;
                                local_64 = (int *******)0x0;
                                goto LAB_000b6288;
                              }
                            }
                            else {
                              FUN_00027a8c/*=Py_INCREF*/();
                              pppppppiVar8 = pppppppiVar4;
                            }
                            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                            pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015eb00/*=tri_fter*/);
                            local_44 = pppppppiVar4;
                            if (pppppppiVar4 == (int *******)0x0) {
                              local_68 = 0x392b;
                              local_64 = (int *******)0x0;
                            }
                            else {
                              local_64 = (int *******)FUN_0002d990/*=__Pyx_GetItemInt*/(pppppppiVar4,2,0);
                              if (local_64 == (int *******)0x0) {
                                local_68 = 0x392d;
                              }
                              else {
                                FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                pppppppiVar4 = (int *******)PyNumber_Multiply(local_64,DAT_0015cca8)
                                ;
                                local_44 = pppppppiVar4;
                                if (pppppppiVar4 != (int *******)0x0) {
                                  FUN_00026bb0/*=Py_DECREF*/(local_64);
                                  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar4[1],&PyLong_Type);
                                  if (iVar6 == 0) {
                                    local_64 = (int *******)PyNumber_Long(pppppppiVar4);
                                    if (local_64 == (int *******)0x0) {
                                      local_68 = 0x3933;
                                      goto LAB_000b6288;
                                    }
                                  }
                                  else {
                                    FUN_00027a8c/*=Py_INCREF*/();
                                    local_64 = pppppppiVar4;
                                  }
                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                  pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e50c/*=tri_hold*/);
                                  local_44 = pppppppiVar4;
                                  if (pppppppiVar4 == (int *******)0x0) {
                                    local_68 = 0x393e;
                                    pppppppiVar4 = (int *******)0x0;
                                    local_58 = (int *******)0x0;
                                  }
                                  else {
                                    local_58 = (int *******)FUN_0002d990/*=__Pyx_GetItemInt*/(pppppppiVar4,0);
                                    if (local_58 == (int *******)0x0) {
                                      local_68 = 0x3940;
                                      pppppppiVar4 = (int *******)0x0;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                      pppppppiVar9 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e50c/*=tri_hold*/)
                                      ;
                                      local_44 = pppppppiVar9;
                                      if (pppppppiVar9 == (int *******)0x0) {
                                        local_68 = 0x3943;
                                        pppppppiVar4 = (int *******)0x0;
                                      }
                                      else {
                                        pppppppiVar4 = (int *******)FUN_0002d990/*=__Pyx_GetItemInt*/(pppppppiVar9,1,0);
                                        if (pppppppiVar4 == (int *******)0x0) {
                                          local_68 = 0x3945;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
                                          pppppppiVar9 = (int *******)
                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e50c/*=tri_hold*/);
                                          local_44 = pppppppiVar9;
                                          if (pppppppiVar9 == (int *******)0x0) {
                                            local_68 = 0x3948;
                                          }
                                          else {
                                            pppppppiVar10 =
                                                 (int *******)FUN_0002d990/*=__Pyx_GetItemInt*/(pppppppiVar9,2,0);
                                            local_40 = pppppppiVar10;
                                            if (pppppppiVar10 == (int *******)0x0) {
                                              local_68 = 0x394a;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
                                              pppppppiVar9 = (int *******)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ea7c/*=ded_tkms*/);
                                              local_44 = pppppppiVar9;
                                              if (pppppppiVar9 == (int *******)0x0) {
                                                local_68 = 0x394d;
                                              }
                                              else {
                                                iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar9[1],&PyLong_Type);
                                                if (iVar6 == 0) {
                                                  pppppppiVar12 =
                                                       (int *******)PyNumber_Long(pppppppiVar9);
                                                }
                                                else {
                                                  FUN_00027a8c/*=Py_INCREF*/();
                                                  pppppppiVar12 = pppppppiVar9;
                                                }
                                                local_3c = pppppppiVar12;
                                                if (pppppppiVar12 != (int *******)0x0) {
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
                                                  ppppppiVar11 = (int ******)PyList_New(10);
                                                  if (ppppppiVar11 == (int ******)0x0) {
                                                    local_68 = 0x395a;
                                                    local_44 = (int *******)0x0;
                                                  }
                                                  else {
                                                    pppppiVar16 = ppppppiVar11[3];
                                                    *pppppiVar16 = (int ****)pppppppiVar2;
                                                    pppppiVar16[1] = (int ****)local_6c;
                                                    pppppiVar16[3] = (int ****)pppppppiVar5;
                                                    pppppiVar16[2] = (int ****)local_54;
                                                    pppppiVar16[4] = (int ****)pppppppiVar8;
                                                    pppppiVar16[5] = (int ****)local_64;
                                                    pppppiVar16[7] = (int ****)pppppppiVar4;
                                                    pppppiVar16[6] = (int ****)local_58;
                                                    pppppiVar16[9] = (int ****)pppppppiVar12;
                                                    pppppiVar16[8] = (int ****)pppppppiVar10;
                                                    local_40 = (int *******)0x0;
                                                    local_3c = (int *******)0x0;
                                                    local_44 = (int *******)ppppppiVar11;
                                                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar3[1],
                                                                         &PyMethod_Type);
                                                    if ((iVar6 != 0) &&
                                                       (local_3c = (int *******)pppppppiVar3[3],
                                                       local_3c != (int *******)0x0)) {
                                                      pppppppiVar2 = (int *******)pppppppiVar3[2];
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      FUN_00027a8c/*=Py_INCREF*/(pppppppiVar2);
                                                      local_48 = pppppppiVar2;
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                                                    }
                                                    pppppppiVar4 = local_3c;
                                                    pppppppiVar2 = local_48;
                                                    if (local_3c == (int *******)0x0) {
                                                      iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,ppppppiVar11);
                                                    }
                                                    else {
                                                      iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_48,local_3c,
                                                                           ppppppiVar11);
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
                                                    local_3c = (int *******)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(ppppppiVar11);
                                                    local_44 = (int *******)0x0;
                                                    if (iVar6 != 0) {
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar6);
                                                      while (pppppppiVar2 = (int *******)
                                                                            FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015e168/*=cmd_read*/), local_48 = pppppppiVar2,
                                                  pppppppiVar2 != (int *******)0x0) {
                                                    pppppppiVar4 = (int *******)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar2,
                                                                                DAT_0015e014/*=send*/);
                                                    local_44 = pppppppiVar4;
                                                    if (pppppppiVar4 == (int *******)0x0) {
                                                      local_68 = 0x3996;
                                                      pppppppiVar3 = (int *******)0x0;
                                                      goto LAB_000b6528;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
                                                    pppppppiVar2 = (int *******)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/
                                                                               );
                                                    local_48 = pppppppiVar2;
                                                    if (pppppppiVar2 == (int *******)0x0) {
                                                      local_68 = 0x3999;
                                                      pppppppiVar3 = (int *******)0x0;
                                                      goto LAB_000b6528;
                                                    }
                                                    ppppppiVar11 = (int ******)PyList_New(5);
                                                    if (ppppppiVar11 == (int ******)0x0) {
                                                      local_68 = 0x399b;
                                                      pppppppiVar3 = (int *******)0x0;
                                                      local_3c = (int *******)0x0;
                                                      goto LAB_000b6528;
                                                    }
                                                    *ppppppiVar11[3] = (int ****)pppppppiVar2;
                                                    ppppiVar1 = DAT_0015d0b4;
                                                    local_3c = (int *******)ppppppiVar11;
                                                    FUN_00027a8c/*=Py_INCREF*/(DAT_0015d0b4);
                                                    ppppppiVar11[3][1] = ppppiVar1;
                                                    ppppiVar1 = DAT_0015cc98;
                                                    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                    ppppppiVar11[3][2] = ppppiVar1;
                                                    FUN_00027a8c/*=Py_INCREF*/();
                                                    ppppppiVar11[3][3] = ppppiVar1;
                                                    FUN_00027a8c/*=Py_INCREF*/();
                                                    ppppppiVar11[3][4] = ppppiVar1;
                                                    local_48 = (int *******)0x0;
                                                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar4[1],
                                                                         &PyMethod_Type);
                                                    if ((iVar6 != 0) &&
                                                       (local_48 = (int *******)pppppppiVar4[3],
                                                       local_48 != (int *******)0x0)) {
                                                      pppppppiVar2 = (int *******)pppppppiVar4[2];
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      FUN_00027a8c/*=Py_INCREF*/(pppppppiVar2);
                                                      local_44 = pppppppiVar2;
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                    }
                                                    pppppppiVar4 = local_44;
                                                    pppppppiVar2 = local_48;
                                                    if (local_48 == (int *******)0x0) {
                                                      pppppppiVar3 = (int *******)
                                                                     FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_44,
                                                  ppppppiVar11);
                                                  }
                                                  else {
                                                    pppppppiVar3 = (int *******)
                                                                   FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_44,local_48,
                                                                                ppppppiVar11);
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(pppppppiVar2);
                                                  local_48 = (int *******)0x0;
                                                  FUN_00026bb0/*=Py_DECREF*/(ppppppiVar11);
                                                  local_3c = (int *******)0x0;
                                                  if (pppppppiVar3 == (int *******)0x0) {
                                                    local_68 = 0x39b9;
                                                    goto LAB_000b6528;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                  local_44 = (int *******)0x0;
                                                  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar3[1],&PyDict_Type)
                                                  ;
                                                  if (iVar6 == 0) {
                                                    pppppppiVar2 = (int *******)
                                                                   PyObject_GetItem(pppppppiVar3,
                                                                                    DAT_0015d3a0/*=tri_chxs*/);
                                                  }
                                                  else {
                                                    pppppppiVar2 = (int *******)
                                                                   FUN_00029448(pppppppiVar3,
                                                                                DAT_0015d3a0/*=tri_chxs*/);
                                                  }
                                                  local_44 = pppppppiVar2;
                                                  if (pppppppiVar2 == (int *******)0x0) {
                                                    local_68 = 0x39bc;
                                                    goto LAB_000b6528;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                                                  pppppppiVar3 = (int *******)
                                                                 FUN_00029ee4(pppppppiVar2,
                                                                              DAT_0015cc98,0);
                                                  if (pppppppiVar3 == (int *******)0x0) {
                                                    local_68 = 0x39bf;
                                                    goto LAB_000b6528;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
                                                  local_44 = (int *******)0x0;
                                                  ppppppiVar11 = (int ******)
                                                                 FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(pppppppiVar3);
                                                  if ((int)ppppppiVar11 < 0) {
                                                    local_68 = 0x39c2;
                                                    local_60 = 0x128;
LAB_000b6690:
                                                    pppppppiVar10 = (int *******)0x0;
                                                    local_58 = (int *******)0x0;
                                                    local_64 = (int *******)0x0;
                                                    local_54 = (int *******)0x0;
                                                    local_6c = (int *******)0x0;
                                                    local_5c = (int *******)0x0;
                                                    pppppppiVar4 = pppppppiVar10;
                                                    pppppppiVar5 = pppppppiVar10;
                                                    pppppppiVar2 = pppppppiVar10;
                                                    pppppppiVar9 = pppppppiVar10;
                                                    pppppppiVar8 = pppppppiVar10;
                                                    pppppppiVar12 = pppppppiVar10;
                                                    goto LAB_000b5e2c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                                                  if (ppppppiVar11 == (int ******)0x0) {
                                                    pppppppiVar2 = (int *******)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e044/*=cmd_stop*/
                                                                               );
                                                    local_3c = pppppppiVar2;
                                                    if (pppppppiVar2 == (int *******)0x0) {
                                                      local_68 = 0x39eb;
                                                    }
                                                    else {
                                                      pppppppiVar4 = (int *******)
                                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar2,
                                                                                  DAT_0015e014/*=send*/);
                                                      local_44 = pppppppiVar4;
                                                      if (pppppppiVar4 == (int *******)0x0) {
                                                        local_68 = 0x39ed;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
                                                        pppppppiVar2 = (int *******)
                                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015e048/*=oid*/);
                                                  local_3c = pppppppiVar2;
                                                  if (pppppppiVar2 == (int *******)0x0) {
                                                    local_68 = 0x39f0;
                                                  }
                                                  else {
                                                    ppppppiVar13 = (int ******)PyList_New(2);
                                                    if (ppppppiVar13 == (int ******)0x0) {
                                                      local_68 = 0x39f2;
                                                      local_48 = (int *******)0x0;
                                                    }
                                                    else {
                                                      *ppppppiVar13[3] = (int ****)pppppppiVar2;
                                                      ppppiVar1 = DAT_0015ccc4;
                                                      local_48 = (int *******)ppppppiVar13;
                                                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
                                                      ppppppiVar13[3][1] = ppppiVar1;
                                                      local_3c = (int *******)ppppppiVar11;
                                                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar4[1],
                                                                           &PyMethod_Type);
                                                      if ((iVar6 != 0) &&
                                                         (local_3c = (int *******)pppppppiVar4[3],
                                                         local_3c != (int *******)0x0)) {
                                                        pppppppiVar2 = (int *******)pppppppiVar4[2];
                                                        FUN_00027a8c/*=Py_INCREF*/();
                                                        FUN_00027a8c/*=Py_INCREF*/(pppppppiVar2);
                                                        local_44 = pppppppiVar2;
                                                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                      }
                                                      pppppppiVar4 = local_3c;
                                                      pppppppiVar2 = local_44;
                                                      if (local_3c == (int *******)0x0) {
                                                        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_44,ppppppiVar13);
                                                      }
                                                      else {
                                                        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_44,local_3c,
                                                                             ppppppiVar13);
                                                      }
                                                      FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
                                                      local_3c = (int *******)0x0;
                                                      FUN_00026bb0/*=Py_DECREF*/(ppppppiVar13);
                                                      local_48 = (int *******)0x0;
                                                      if (iVar6 != 0) {
                                                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar6);
                                                        pppppppiVar2 = (int *******)
                                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015d3a4/*=get_bst_time*/);
                                                  local_44 = pppppppiVar2;
                                                  if (pppppppiVar2 == (int *******)0x0) {
                                                    local_68 = 0x3a13;
                                                    pppppppiVar3 = (int *******)0x0;
                                                  }
                                                  else {
                                                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar2[1],
                                                                         &PyMethod_Type);
                                                    if ((iVar6 != 0) &&
                                                       (local_48 = (int *******)pppppppiVar2[3],
                                                       local_48 != (int *******)0x0)) {
                                                      pppppppiVar4 = (int *******)pppppppiVar2[2];
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      FUN_00027a8c/*=Py_INCREF*/(pppppppiVar4);
                                                      local_44 = pppppppiVar4;
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
                                                    }
                                                    pppppppiVar4 = local_44;
                                                    pppppppiVar2 = local_48;
                                                    if (local_48 == (int *******)0x0) {
                                                      pppppppiVar3 = (int *******)
                                                                     FUN_0004adcc(local_44);
                                                    }
                                                    else {
                                                      pppppppiVar3 = (int *******)
                                                                     FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_44,local_48)
                                                      ;
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(pppppppiVar2);
                                                    local_48 = (int *******)0x0;
                                                    if (pppppppiVar3 != (int *******)0x0) {
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                      local_44 = (int *******)0x0;
                                                      ppppppiVar11 = pppppppiVar3[1];
                                                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar11,
                                                                           &PyTuple_Type);
                                                      if ((iVar6 == 0) &&
                                                         (iVar7 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar11,
                                                                               &PyList_Type),
                                                         iVar7 == 0)) {
                                                        local_38 = (int *******)&local_44;
                                                        local_34 = (int *******)&local_48;
                                                        local_30 = (int *******)&local_3c;
                                                        local_2c = (int *******)&local_40;
                                                        pppppppiVar4 = (int *******)
                                                                       PyObject_GetIter(pppppppiVar3
                                                                                       );
                                                        if (pppppppiVar4 == (int *******)0x0) {
                                                          local_68 = 0x3a4b;
                                                          goto LAB_000b5df4;
                                                        }
                                                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                                                        pppppiVar16 = pppppppiVar4[1][0x1c];
                                                        iVar6 = 0;
                                                        pppppppiVar2 = (int *******)&local_38;
                                                        goto LAB_000b5dc4;
                                                      }
                                                      ppppppiVar11 = pppppppiVar3[2];
                                                      if (ppppppiVar11 != (int ******)0x4) {
                                                        if ((int)ppppppiVar11 < 5) {
                                                          if (-1 < (int)ppppppiVar11) {
                                                            FUN_0002662c();
                                                          }
                                                        }
                                                        else {
                                                          FUN_000265fc(4);
                                                        }
                                                        local_68 = 0x3a2a;
                                                        local_60 = 299;
                                                        goto LAB_000b6690;
                                                      }
                                                      pppppppiVar2 = (int *******)pppppppiVar3[3];
                                                      if (iVar6 == 0) {
                                                        local_44 = (int *******)*pppppppiVar2;
                                                        local_48 = (int *******)pppppppiVar2[1];
                                                        local_3c = (int *******)pppppppiVar2[2];
                                                        local_40 = (int *******)pppppppiVar2[3];
                                                      }
                                                      else {
                                                        local_48 = (int *******)pppppppiVar3[4];
                                                        local_3c = (int *******)pppppppiVar3[5];
                                                        local_40 = (int *******)pppppppiVar3[6];
                                                        local_44 = pppppppiVar2;
                                                      }
                                                      FUN_00027a8c/*=Py_INCREF*/(local_44);
                                                      FUN_00027a8c/*=Py_INCREF*/(local_48);
                                                      FUN_00027a8c/*=Py_INCREF*/(local_3c);
                                                      FUN_00027a8c/*=Py_INCREF*/(local_40);
                                                      pppppppiVar4 = pppppppiVar3;
                                                      goto LAB_000b5bac;
                                                    }
                                                    local_68 = 0x3a21;
                                                  }
                                                  local_60 = 299;
                                                  pppppppiVar10 = pppppppiVar3;
                                                  pppppppiVar4 = pppppppiVar3;
                                                  pppppppiVar5 = pppppppiVar3;
                                                  pppppppiVar2 = pppppppiVar3;
                                                  pppppppiVar9 = pppppppiVar3;
                                                  pppppppiVar8 = pppppppiVar3;
                                                  pppppppiVar12 = pppppppiVar3;
                                                  local_6c = pppppppiVar3;
                                                  local_64 = pppppppiVar3;
                                                  local_5c = pppppppiVar3;
                                                  local_58 = pppppppiVar3;
                                                  local_54 = pppppppiVar3;
                                                  goto LAB_000b5e2c;
                                                  }
                                                  local_68 = 0x3a07;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  local_54 = (int *******)0x0;
                                                  local_60 = 0x12a;
                                                  pppppppiVar10 = local_54;
                                                  pppppppiVar3 = local_54;
                                                  pppppppiVar4 = local_54;
                                                  pppppppiVar5 = local_54;
                                                  pppppppiVar2 = local_54;
                                                  pppppppiVar9 = local_54;
                                                  pppppppiVar8 = local_54;
                                                  pppppppiVar12 = local_54;
                                                  local_6c = local_54;
                                                  local_64 = local_54;
                                                  local_5c = local_54;
                                                  local_58 = local_54;
                                                  goto LAB_000b5e2c;
                                                  }
                                                  pppppppiVar2 = (int *******)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                                                  local_44 = pppppppiVar2;
                                                  if (pppppppiVar2 == (int *******)0x0) {
                                                    local_68 = 0x39cd;
LAB_000b66f4:
                                                    local_54 = (int *******)0x0;
                                                    local_60 = 0x129;
                                                    pppppppiVar10 = local_54;
                                                    pppppppiVar3 = local_54;
                                                    pppppppiVar4 = local_54;
                                                    pppppppiVar5 = local_54;
                                                    pppppppiVar2 = local_54;
                                                    pppppppiVar9 = local_54;
                                                    pppppppiVar8 = local_54;
                                                    pppppppiVar12 = local_54;
                                                    local_6c = local_54;
                                                    local_64 = local_54;
                                                    local_5c = local_54;
                                                    local_58 = local_54;
                                                    goto LAB_000b5e2c;
                                                  }
                                                  pppppppiVar4 = (int *******)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar2,
                                                                              DAT_0015d694/*=delay_s*/);
                                                  local_3c = pppppppiVar4;
                                                  if (pppppppiVar4 == (int *******)0x0) {
                                                    local_68 = 0x39cf;
                                                    goto LAB_000b66f4;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
                                                  local_44 = (int *******)0x0;
                                                  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar4[1],
                                                                       &PyMethod_Type);
                                                  if ((iVar6 != 0) &&
                                                     (local_44 = (int *******)pppppppiVar4[3],
                                                     local_44 != (int *******)0x0)) {
                                                    pppppppiVar2 = (int *******)pppppppiVar4[2];
                                                    FUN_00027a8c/*=Py_INCREF*/();
                                                    FUN_00027a8c/*=Py_INCREF*/(pppppppiVar2);
                                                    local_3c = pppppppiVar2;
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                  }
                                                  pppppppiVar4 = local_3c;
                                                  pppppppiVar2 = local_44;
                                                  if (local_44 == (int *******)0x0) {
                                                    iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_3c,DAT_0015db70);
                                                  }
                                                  else {
                                                    iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_3c,local_44);
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(pppppppiVar2);
                                                  local_44 = (int *******)0x0;
                                                  if (iVar6 == 0) {
                                                    local_68 = 0x39de;
                                                    goto LAB_000b66f4;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                  local_3c = (int *******)0x0;
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar6);
                                                  }
                                                  local_68 = 0x3994;
                                                  pppppppiVar3 = (int *******)0x0;
LAB_000b6528:
                                                  local_54 = (int *******)0x0;
                                                  local_60 = 0x128;
                                                  pppppppiVar10 = local_54;
                                                  pppppppiVar4 = local_54;
                                                  pppppppiVar5 = local_54;
                                                  pppppppiVar2 = local_54;
                                                  pppppppiVar9 = local_54;
                                                  pppppppiVar8 = local_54;
                                                  pppppppiVar12 = local_54;
                                                  local_6c = local_54;
                                                  local_64 = local_54;
                                                  local_5c = local_54;
                                                  local_58 = local_54;
                                                  goto LAB_000b5e2c;
                                                  }
                                                  local_68 = 0x3987;
                                                  pppppppiVar4 = (int *******)0x0;
                                                  pppppppiVar5 = (int *******)0x0;
                                                  pppppppiVar2 = (int *******)0x0;
                                                  pppppppiVar8 = (int *******)0x0;
                                                  local_6c = (int *******)0x0;
                                                  local_64 = (int *******)0x0;
                                                  local_58 = (int *******)0x0;
                                                  local_54 = (int *******)0x0;
                                                  }
                                                  goto LAB_000b60d0;
                                                }
                                                local_68 = 0x394f;
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                  local_5c = (int *******)0x0;
                                  local_60 = 0x127;
                                  pppppppiVar10 = local_5c;
                                  pppppppiVar3 = local_5c;
                                  pppppppiVar9 = local_5c;
                                  pppppppiVar12 = local_5c;
                                  goto LAB_000b5e2c;
                                }
                                local_68 = 0x3930;
                              }
                            }
                          }
                        }
                      }
                    }
LAB_000b6288:
                    local_58 = (int *******)0x0;
                    local_60 = 0x126;
                    pppppppiVar10 = local_58;
                    pppppppiVar3 = local_58;
                    pppppppiVar4 = local_58;
                    pppppppiVar9 = local_58;
                    pppppppiVar12 = local_58;
                    local_5c = local_58;
                    goto LAB_000b5e2c;
                  }
                  local_68 = 0x3910;
                  pppppppiVar4 = (int *******)0x0;
                  pppppppiVar8 = (int *******)0x0;
                  local_64 = (int *******)0x0;
                  local_58 = (int *******)0x0;
                }
              }
            }
          }
        }
      }
    }
  }
LAB_000b60d0:
  local_5c = (int *******)0x0;
  local_60 = 0x125;
  pppppppiVar10 = local_5c;
  pppppppiVar3 = local_5c;
  pppppppiVar9 = local_5c;
  pppppppiVar12 = local_5c;
  goto LAB_000b5e2c;
  while( true ) {
    iVar6 = iVar6 + 1;
    **pppppppiVar2 = pppppiVar14;
    pppppppiVar2 = pppppppiVar2 + 1;
    if (iVar6 == 4) break;
LAB_000b5dc4:
    pppppiVar14 = (int *****)(*(code *)pppppiVar16)(pppppppiVar4);
    if (pppppiVar14 == (int *****)0x0) {
      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
      iVar7 = FUN_00029ae4();
      if (iVar7 == 0) {
        FUN_0002662c(iVar6);
      }
      local_68 = 0x3a5c;
      pppppppiVar3 = (int *******)0x0;
      pppppppiVar4 = (int *******)0x0;
      goto LAB_000b5df4;
    }
  }
  uVar15 = (*(code *)pppppiVar16)(pppppppiVar4);
  iVar6 = FUN_00029b70(uVar15,4);
  if (iVar6 < 0) {
    pppppppiVar3 = (int *******)0x0;
    local_68 = 0x3a54;
LAB_000b5df4:
    local_60 = 299;
    local_58 = (int *******)0x0;
    local_64 = (int *******)0x0;
    local_54 = (int *******)0x0;
    local_6c = (int *******)0x0;
    local_5c = (int *******)0x0;
    pppppppiVar10 = (int *******)0x0;
    pppppppiVar5 = (int *******)0x0;
    pppppppiVar2 = (int *******)0x0;
    pppppppiVar9 = (int *******)0x0;
    pppppppiVar8 = (int *******)0x0;
    pppppppiVar12 = (int *******)0x0;
  }
  else {
LAB_000b5bac:
    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
    pppppppiVar12 = local_3c;
    pppppppiVar10 = local_44;
    pppppppiVar9 = local_48;
    local_44 = (int *******)0x0;
    local_48 = (int *******)0x0;
    local_3c = (int *******)0x0;
    local_5c = local_40;
    pppppppiVar2 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
    local_40 = pppppppiVar2;
    if (pppppppiVar2 == (int *******)0x0) {
      local_68 = 0x3a6f;
    }
    else {
      pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar2,DAT_0015d6ac/*=print_msg*/);
      local_3c = pppppppiVar4;
      if (pppppppiVar4 == (int *******)0x0) {
        local_68 = 0x3a71;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
        pppppppiVar2 = (int *******)PyTuple_New(2);
        local_40 = pppppppiVar2;
        if (pppppppiVar2 == (int *******)0x0) {
          local_68 = 0x3a74;
        }
        else {
          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar9);
          pppppppiVar2[3] = (int ******)pppppppiVar9;
          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar12);
          pppppppiVar2[4] = (int ******)pppppppiVar12;
          pppppppiVar5 = (int *******)PyUnicode_Format(DAT_0015eb04/*=bst_time=%.4f, tri_time=%.4f*/,pppppppiVar2);
          local_48 = pppppppiVar5;
          if (pppppppiVar5 == (int *******)0x0) {
            local_68 = 0x3a7c;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar2);
            local_40 = (int *******)0x0;
            iVar7 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar4[1],&PyMethod_Type);
            iVar6 = 0;
            if ((iVar7 != 0) &&
               (local_40 = (int *******)pppppppiVar4[3], local_40 != (int *******)0x0)) {
              pppppppiVar2 = (int *******)pppppppiVar4[2];
              FUN_00027a8c/*=Py_INCREF*/();
              iVar6 = 1;
              FUN_00027a8c/*=Py_INCREF*/(pppppppiVar2);
              local_3c = pppppppiVar2;
              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
            }
            pppppppiVar4 = local_3c;
            iVar18 = iVar6 + 2;
            ppppppiVar11 = local_3c[1];
            iVar7 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar11,&PyFunction_Type);
            pppppppiVar2 = local_40;
            if (iVar7 == 0) {
              iVar7 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar11,&PyCFunction_Type);
              if (((iVar7 == 0) &&
                  (iVar7 = PyType_IsSubtype(ppppppiVar11,&PyCFunction_Type), iVar7 == 0)) ||
                 (((uint)pppppppiVar4[2][2] & 0xffffff8d) != 0x80)) {
                pppppppiVar8 = (int *******)PyTuple_New(iVar18);
                local_44 = pppppppiVar8;
                if (pppppppiVar8 == (int *******)0x0) {
                  local_68 = 0x3a9e;
                }
                else {
                  if (pppppppiVar2 != (int *******)0x0) {
                    pppppppiVar8[3] = (int ******)pppppppiVar2;
                    local_40 = (int *******)0x0;
                  }
                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015d0a4/*=DEBUG*/);
                  local_48 = (int *******)0x0;
                  pppppppiVar8[iVar6 + 3] = (int ******)DAT_0015d0a4/*=DEBUG*/;
                  pppppppiVar8[iVar6 + 4] = (int ******)pppppppiVar5;
                  iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(pppppppiVar4,pppppppiVar8);
                  if (iVar6 != 0) goto LAB_000b6040;
                  local_68 = 0x3aa9;
                }
              }
              else {
                local_38 = pppppppiVar2;
                local_34 = DAT_0015d0a4/*=DEBUG*/;
                local_30 = pppppppiVar5;
                iVar6 = FUN_000260b8(pppppppiVar4,(int)&local_34 + iVar6 * -4,iVar18);
                if (iVar6 != 0) goto LAB_000b6034;
                local_68 = 14999;
              }
            }
            else {
              local_38 = local_40;
              local_34 = DAT_0015d0a4/*=DEBUG*/;
              local_30 = pppppppiVar5;
              iVar6 = FUN_0002e684(pppppppiVar4,(int)&local_34 + iVar6 * -4,iVar18);
              if (iVar6 != 0) {
LAB_000b6034:
                FUN_00027104/*=Py_XDECREF*/(pppppppiVar2);
                pppppppiVar8 = pppppppiVar5;
LAB_000b6040:
                FUN_00026bb0/*=Py_DECREF*/(pppppppiVar8);
                FUN_00026bb0/*=Py_DECREF*/(local_3c);
                FUN_00026bb0/*=Py_DECREF*/(iVar6);
                puVar17 = &_Py_NoneStruct;
                FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                goto LAB_000b6070;
              }
              local_68 = 0x3a8e;
            }
          }
        }
      }
    }
    local_54 = (int *******)0x0;
    local_60 = 300;
    pppppppiVar3 = local_54;
    pppppppiVar4 = local_54;
    pppppppiVar5 = local_54;
    pppppppiVar2 = local_54;
    pppppppiVar8 = local_54;
    local_6c = local_54;
    local_64 = local_54;
    local_58 = local_54;
  }
LAB_000b5e2c:
  puVar17 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar3);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar2);
  FUN_00027104/*=Py_XDECREF*/(local_48);
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(local_44);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar5);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar8);
  FUN_00027104/*=Py_XDECREF*/(local_64);
  FUN_00027104/*=Py_XDECREF*/(local_58);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
  FUN_00027104/*=Py_XDECREF*/(local_40);
  FUN_00027104/*=Py_XDECREF*/(local_3c);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.cmd_TEST_PRES",local_68,local_60,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_000b6070:
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar10);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar9);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar12);
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  return puVar17;
}

