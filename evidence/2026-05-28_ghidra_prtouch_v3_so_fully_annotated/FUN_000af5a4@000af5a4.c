/* FUN_000af5a4 @ 000af5a4 */

undefined * FUN_000af5a4(undefined4 param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  undefined *puVar5;
  undefined *puVar6;
  int iVar7;
  undefined *puVar8;
  int iVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined4 *puVar12;
  int *piVar13;
  undefined4 uVar14;
  code *pcVar15;
  undefined *puVar16;
  int iVar17;
  undefined *puVar18;
  undefined *puVar19;
  int local_c4;
  undefined *local_c0;
  undefined *local_bc;
  undefined *local_b8;
  undefined *local_b4;
  undefined *local_b0;
  undefined *local_ac;
  undefined *local_a0;
  code *local_9c;
  undefined *local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined *local_54;
  undefined *local_50;
  undefined *local_4c;
  undefined *local_48 [4];
  undefined *local_38;
  int local_34;
  undefined *local_30;
  undefined *local_2c;
  
  local_64 = (undefined *)0x0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = (undefined *)0x0;
  local_50 = (undefined *)0x0;
  puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (puVar3 == (undefined *)0x0) {
    uVar14 = 0x31bb;
  }
  else {
    local_64 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015d6ac/*=print_msg*/);
    if (local_64 == (undefined *)0x0) {
      uVar14 = 0x31bd;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(puVar3);
      puVar3 = (undefined *)PyDict_New();
      if (puVar3 != (undefined *)0x0) {
        iVar4 = PyDict_SetItem(puVar3,DAT_0015d69c/*=msg*/,DAT_0015ea9c/*=Start*/);
        if (iVar4 < 0) {
          uVar14 = 0x31c2;
LAB_000b4af0:
          local_c4 = 0xe5;
LAB_000b4af4:
          puVar5 = (undefined *)0x0;
        }
        else {
          iVar4 = PyDict_SetItem(puVar3,DAT_0015d6a8/*=force*/,&_Py_TrueStruct);
          if (iVar4 < 0) {
            uVar14 = 0x31c3;
            goto LAB_000b4af0;
          }
          iVar4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_64,DAT_0015cd54,puVar3);
          if (iVar4 == 0) {
            uVar14 = 0x31c4;
            goto LAB_000b4a7c;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_64);
          local_64 = (undefined *)0x0;
          FUN_00026bb0/*=Py_DECREF*/(puVar3);
          FUN_00026bb0/*=Py_DECREF*/(iVar4);
          puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
          if (puVar5 == (undefined *)0x0) {
            uVar14 = 0x31d1;
            puVar6 = (undefined *)0x0;
LAB_000b4b8c:
            local_c4 = 0xe7;
            puVar10 = puVar6;
            puVar3 = puVar6;
            puVar16 = puVar6;
            puVar18 = puVar6;
            puVar11 = puVar6;
            local_c0 = puVar6;
            local_b4 = puVar6;
            local_b0 = puVar6;
            local_ac = puVar6;
            local_a0 = puVar6;
            goto LAB_000b4758;
          }
          puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015dae0/*=prtouch_state*/);
          if (puVar6 == (undefined *)0x0) {
            uVar14 = 0x31d3;
            goto LAB_000b4b8c;
          }
          FUN_00026bb0/*=Py_DECREF*/(puVar5);
          iVar4 = PyObject_SetItem(puVar6,DAT_0015e94c/*=pres_state*/,&_Py_TrueStruct);
          if (iVar4 < 0) {
            uVar14 = 0x31d6;
            local_c4 = 0xe7;
            puVar3 = puVar6;
            goto LAB_000b4af4;
          }
          FUN_00026bb0/*=Py_DECREF*/(puVar6);
          puVar3 = (undefined *)PyList_New(0);
          if (puVar3 == (undefined *)0x0) {
            uVar14 = 0x31e0;
            puVar5 = (undefined *)0x0;
            local_a0 = (undefined *)0x0;
LAB_000b4c00:
            local_ac = (undefined *)0x0;
            local_c4 = 0xe8;
            puVar6 = local_ac;
            puVar10 = local_ac;
            puVar16 = local_ac;
            puVar18 = local_ac;
            puVar11 = local_ac;
            local_c0 = local_ac;
            local_b4 = local_ac;
            local_b0 = local_ac;
            goto LAB_000b4758;
          }
          puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a8/*=test_pres_amplitude_cnt*/);
          if (puVar5 == (undefined *)0x0) {
            uVar14 = 0x31e2;
            local_a0 = (undefined *)0x0;
            goto LAB_000b4c00;
          }
          local_64 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,puVar5);
          if (local_64 == (undefined *)0x0) {
            uVar14 = 0x31e4;
            local_a0 = (undefined *)0x0;
            goto LAB_000b4c00;
          }
          FUN_00026bb0/*=Py_DECREF*/(puVar5);
          puVar5 = local_64;
          uVar14 = *(undefined4 *)(local_64 + 4);
          iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyList_Type);
          if ((iVar4 != 0) ||
             (iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyTuple_Type,&__DT_PLTGOT,&PyTuple_Type,&PyTuple_Type),
             iVar4 != 0)) {
            pcVar15 = (code *)0x0;
            iVar4 = 0;
            FUN_00027a8c/*=Py_INCREF*/(puVar5);
LAB_000af79c:
            FUN_00026bb0/*=Py_DECREF*/(local_64);
            local_64 = (undefined *)0x0;
            local_a0 = (undefined *)0x0;
LAB_000af7bc:
            if (pcVar15 == (code *)0x0) {
              iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyList_Type);
              if (iVar7 == 0) {
                if (*(int *)(puVar5 + 8) <= iVar4) goto LAB_000af8c8;
                local_64 = *(undefined **)(puVar5 + iVar4 * 4 + 0xc);
              }
              else {
                if (*(int *)(puVar5 + 8) <= iVar4) goto LAB_000af8c8;
                local_64 = *(undefined **)(*(int *)(puVar5 + 0xc) + iVar4 * 4);
              }
              iVar4 = iVar4 + 1;
              FUN_00027a8c/*=Py_INCREF*/();
            }
            else {
              local_64 = (undefined *)(*pcVar15)(puVar5);
              if (local_64 == (undefined *)0x0) {
                iVar4 = PyErr_Occurred();
                if (iVar4 == 0) goto LAB_000af8c8;
                iVar4 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar4,PyExc_StopIteration);
                if (iVar4 == 0) {
                  uVar14 = 0x3209;
                  goto LAB_000b4c00;
                }
                PyErr_Clear();
LAB_000af8c8:
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                if (puVar5 == (undefined *)0x0) {
                  uVar14 = 0x3214;
                  goto LAB_000b4c00;
                }
                local_64 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015dae0/*=prtouch_state*/);
                if (local_64 == (undefined *)0x0) {
                  uVar14 = 0x3216;
                  goto LAB_000b4c00;
                }
                puVar6 = (undefined *)0x0;
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                iVar4 = PyObject_SetItem(local_64,DAT_0015e198/*=pres_data*/,puVar3);
                if (iVar4 < 0) {
                  uVar14 = 0x3219;
                  local_c4 = 0xe8;
LAB_000b4d2c:
                  local_b0 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  puVar5 = puVar6;
                  puVar10 = puVar6;
                  puVar16 = (undefined *)0x0;
                  puVar18 = puVar6;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000b4758;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_64);
                local_64 = (undefined *)0x0;
                FUN_00026bb0/*=Py_DECREF*/(puVar3);
                puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a8/*=test_pres_amplitude_cnt*/);
                if (puVar3 == (undefined *)0x0) {
                  uVar14 = 0x3224;
                  local_c4 = 0xe9;
                  puVar6 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = puVar6;
                  puVar16 = puVar6;
                  puVar18 = puVar6;
                  puVar11 = puVar6;
                  local_c0 = puVar6;
                  local_b4 = puVar6;
                  local_b0 = puVar6;
                  local_ac = puVar6;
                  goto LAB_000b4758;
                }
                iVar4 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e1a0/*=test_pres_amplitude_loop_cnt*/,puVar3);
                if (iVar4 < 0) {
                  uVar14 = 0x3226;
                  local_c4 = 0xe9;
                  goto LAB_000b4d2c;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar3);
                iVar4 = _PyThreadState_UncheckedGet();
                FUN_00029e44(iVar4,&local_60,&local_5c,&local_58);
                FUN_00027a8c/*=Py_INCREF*/(DAT_0015eaa0/*=/mnt/UDISK*/);
                puVar3 = DAT_0015eaa0/*=/mnt/UDISK*/;
                local_ac = DAT_0015eaa0/*=/mnt/UDISK*/;
                local_64 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                if (local_64 == (undefined *)0x0) {
                  local_c4 = 0xec;
                  uVar14 = 0x324a;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_64,DAT_0015ea70/*=register_response*/);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xec;
                  uVar14 = 0x324c;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_64);
                local_64 = (undefined *)0x0;
                local_64 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d35c/*=_handle_resault*/);
                if (local_64 == (undefined *)0x0) {
                  local_c4 = 0xec;
                  uVar14 = 0x324f;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                puVar6 = puVar8;
                if (puVar8 == (undefined *)0x0) {
                  local_c4 = 0xec;
                  uVar14 = 0x3251;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                local_54 = (undefined *)0x0;
                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
                if (iVar7 != 0) {
                  local_54 = *(undefined **)(puVar5 + 0xc);
                  if (local_54 == (undefined *)0x0) {
                    iVar7 = 0;
                  }
                  else {
                    puVar16 = *(undefined **)(puVar5 + 8);
                    FUN_00027a8c/*=Py_INCREF*/();
                    iVar7 = 1;
                    FUN_00027a8c/*=Py_INCREF*/(puVar16);
                    FUN_00026bb0/*=Py_DECREF*/(puVar5);
                    puVar5 = puVar16;
                  }
                }
                iVar17 = iVar7 + 3;
                uVar14 = *(undefined4 *)(puVar5 + 4);
                iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyFunction_Type);
                if (iVar9 == 0) {
                  puVar16 = &PyCFunction_Type;
                  iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyCFunction_Type);
                  if (((iVar9 != 0) || (iVar9 = PyType_IsSubtype(uVar14,puVar16), iVar9 != 0)) &&
                     ((*(uint *)(*(int *)(puVar5 + 8) + 8) & 0xffffff8d) == 0x80)) {
                    local_4c = local_54;
                    local_48[0] = local_64;
                    local_48[1] = DAT_0015ea74/*=resault_prtouch_pres*/;
                    local_48[2] = puVar8;
                    local_b4 = (undefined *)FUN_000260b8(puVar5,local_48 + -iVar7,iVar17);
                    if (local_b4 != (undefined *)0x0) goto LAB_000b007c;
                    uVar14 = 0x326c;
                    local_c4 = 0xec;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    local_b4 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    puVar11 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
                  puVar11 = (undefined *)PyTuple_New(iVar17);
                  if (puVar11 == (undefined *)0x0) {
                    local_c4 = 0xec;
                    uVar14 = 0x3274;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    local_b4 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
                  if (local_54 != (undefined *)0x0) {
                    *(undefined **)(puVar11 + 0xc) = local_54;
                    local_54 = (undefined *)0x0;
                  }
                  puVar6 = DAT_0015ea74/*=resault_prtouch_pres*/;
                  *(undefined **)(puVar11 + iVar7 * 4 + 0xc) = local_64;
                  puVar16 = puVar11;
                  FUN_00027a8c/*=Py_INCREF*/(puVar6);
                  puVar6 = DAT_0015ea74/*=resault_prtouch_pres*/;
                  *(undefined **)(puVar11 + iVar7 * 4 + 0x14) = puVar8;
                  *(undefined **)(puVar11 + iVar7 * 4 + 0x10) = puVar6;
                  local_64 = (undefined *)0x0;
                  puVar8 = puVar16;
                  local_b4 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar5,puVar16);
                  if (local_b4 == (undefined *)0x0) {
                    local_c4 = 0xec;
                    uVar14 = 0x3282;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    local_b4 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    puVar6 = (undefined *)0x0;
                    puVar11 = puVar8;
                    goto LAB_000afb14;
                  }
                }
                else {
                  local_4c = local_54;
                  local_48[0] = local_64;
                  local_48[1] = DAT_0015ea74/*=resault_prtouch_pres*/;
                  local_48[2] = puVar8;
                  local_b4 = (undefined *)FUN_0002e684(puVar5,local_48 + -iVar7,iVar17);
                  if (local_b4 == (undefined *)0x0) {
                    uVar14 = 0x3262;
                    local_c4 = 0xec;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b4 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    puVar11 = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
LAB_000b007c:
                  FUN_00027104/*=Py_XDECREF*/(local_54);
                  local_54 = (undefined *)0x0;
                  FUN_00026bb0/*=Py_DECREF*/(local_64);
                  local_64 = (undefined *)0x0;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                FUN_00026bb0/*=Py_DECREF*/(local_b4);
                if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eaac &&
                    *(int *)(DAT_0015da8c + 0x10) == DAT_0015eaa8) {
                  if (DAT_0015eab0 == (undefined *)0x0) {
                    puVar5 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015e41c/*=os*/);
                  }
                  else {
                    FUN_00027a8c/*=Py_INCREF*/();
                    puVar5 = DAT_0015eab0;
                  }
                }
                else {
                  puVar5 = (undefined *)FUN_000283f4(DAT_0015e41c/*=os*/,&DAT_0015eaa8,&DAT_0015eab0);
                }
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xed;
                  uVar14 = 0x3290;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar11 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015dcbc/*=path*/);
                if (puVar11 == (undefined *)0x0) {
                  local_c4 = 0xed;
                  uVar14 = 0x3292;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar11,DAT_0015e420/*=join*/);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xed;
                  uVar14 = 0x3295;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar11);
                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
                if (iVar7 == 0) {
                  iVar7 = 0;
                  puVar11 = (undefined *)0x0;
                }
                else {
                  puVar11 = *(undefined **)(puVar5 + 0xc);
                  if (puVar11 == (undefined *)0x0) {
                    iVar7 = 0;
                  }
                  else {
                    puVar6 = *(undefined **)(puVar5 + 8);
                    FUN_00027a8c/*=Py_INCREF*/(puVar11);
                    FUN_00027a8c/*=Py_INCREF*/(puVar6);
                    iVar7 = 1;
                    FUN_00026bb0/*=Py_DECREF*/(puVar5);
                    puVar5 = puVar6;
                  }
                }
                uVar14 = *(undefined4 *)(puVar5 + 4);
                iVar17 = iVar7 + 2;
                iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyFunction_Type);
                if (iVar9 == 0) {
                  iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyCFunction_Type);
                  if (((iVar9 != 0) ||
                      (iVar9 = PyType_IsSubtype(uVar14,&PyCFunction_Type), iVar9 != 0)) &&
                     ((*(uint *)(*(int *)(puVar5 + 8) + 8) & 0xffffff8d) == 0x80)) {
                    local_48[1] = DAT_0015eab4/*=creality/userdata/pres_test/*/;
                    local_4c = puVar11;
                    local_48[0] = local_ac;
                    local_b4 = (undefined *)FUN_000260b8(puVar5,local_48 + -iVar7,iVar17);
                    if (local_b4 != (undefined *)0x0) goto LAB_000b044c;
                    uVar14 = 0x32af;
                    local_c4 = 0xed;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    puVar6 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
                  puVar6 = (undefined *)PyTuple_New(iVar17);
                  if (puVar6 == (undefined *)0x0) {
                    local_c4 = 0xed;
                    uVar14 = 0x32b5;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    local_b4 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
                  if (puVar11 != (undefined *)0x0) {
                    *(undefined **)(puVar6 + 0xc) = puVar11;
                  }
                  FUN_00027a8c/*=Py_INCREF*/(puVar3);
                  puVar16 = DAT_0015eab4/*=creality/userdata/pres_test/*/;
                  *(undefined **)(puVar6 + iVar7 * 4 + 0xc) = puVar3;
                  FUN_00027a8c/*=Py_INCREF*/(puVar16);
                  *(undefined **)(puVar6 + iVar7 * 4 + 0x10) = DAT_0015eab4/*=creality/userdata/pres_test/*/;
                  local_b4 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar5,puVar6,0);
                  if (local_b4 == (undefined *)0x0) {
                    local_c4 = 0xed;
                    uVar14 = 0x32c0;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    puVar11 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(puVar6);
                }
                else {
                  local_48[1] = DAT_0015eab4/*=creality/userdata/pres_test/*/;
                  local_4c = puVar11;
                  local_48[0] = local_ac;
                  local_b4 = (undefined *)FUN_0002e684(puVar5,local_48 + -iVar7,iVar17);
                  if (local_b4 == (undefined *)0x0) {
                    uVar14 = 0x32a7;
                    local_c4 = 0xed;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    puVar6 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
LAB_000b044c:
                  FUN_00027104/*=Py_XDECREF*/(puVar11);
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eabc &&
                    *(int *)(DAT_0015da8c + 0x10) == DAT_0015eab8) {
                  if (DAT_0015eac0 == (undefined *)0x0) {
                    puVar5 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015e41c/*=os*/);
                  }
                  else {
                    FUN_00027a8c/*=Py_INCREF*/();
                    puVar5 = DAT_0015eac0;
                  }
                }
                else {
                  puVar5 = (undefined *)FUN_000283f4(DAT_0015e41c/*=os*/,&DAT_0015eab8,&DAT_0015eac0);
                }
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xee;
                  uVar14 = 0x32cf;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015dcbc/*=path*/);
                if (puVar6 == (undefined *)0x0) {
                  local_c4 = 0xee;
                  uVar14 = 0x32d1;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar6,DAT_0015e67c/*=exists*/);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xee;
                  uVar14 = 0x32d4;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar6);
                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
                if ((iVar7 == 0) || (iVar9 = *(int *)(puVar5 + 0xc), iVar9 == 0)) {
                  iVar7 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar5,local_b4);
                  iVar9 = 0;
                }
                else {
                  puVar3 = *(undefined **)(puVar5 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar9);
                  FUN_00027a8c/*=Py_INCREF*/(puVar3);
                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                  iVar7 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar9,local_b4);
                  puVar5 = puVar3;
                }
                FUN_00027104/*=Py_XDECREF*/(iVar9);
                if (iVar7 == 0) {
                  local_c4 = 0xee;
                  uVar14 = 0x32e3;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                iVar9 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar7);
                if (iVar9 < 0) {
                  puVar3 = (undefined *)0x0;
                  local_c4 = 0xee;
                  uVar14 = 0x32e6;
                  local_bc = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar7);
                if (iVar9 == 0) {
                  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eacc &&
                      *(int *)(DAT_0015da8c + 0x10) == DAT_0015eac8) {
                    if (DAT_0015ead0 == (undefined *)0x0) {
                      puVar5 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015e41c/*=os*/);
                    }
                    else {
                      FUN_00027a8c/*=Py_INCREF*/();
                      puVar5 = DAT_0015ead0;
                    }
                  }
                  else {
                    puVar5 = (undefined *)FUN_000283f4(DAT_0015e41c/*=os*/,&DAT_0015eac8,&DAT_0015ead0);
                  }
                  if (puVar5 == (undefined *)0x0) {
                    local_c4 = 0xef;
                    uVar14 = 0x32f2;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    puVar6 = (undefined *)0x0;
                    puVar11 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
                  puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015e68c/*=mkdir*/);
                  if (puVar6 == (undefined *)0x0) {
                    local_c4 = 0xef;
                    uVar14 = 0x32f4;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    puVar11 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                  iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar6 + 4),&PyMethod_Type);
                  if ((iVar7 == 0) || (iVar7 = *(int *)(puVar6 + 0xc), iVar7 == 0)) {
                    iVar9 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar6,local_b4);
                    iVar7 = 0;
                  }
                  else {
                    puVar3 = *(undefined **)(puVar6 + 8);
                    FUN_00027a8c/*=Py_INCREF*/(iVar7);
                    FUN_00027a8c/*=Py_INCREF*/(puVar3);
                    FUN_00026bb0/*=Py_DECREF*/(puVar6);
                    iVar9 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar7,local_b4);
                    puVar6 = puVar3;
                  }
                  FUN_00027104/*=Py_XDECREF*/(iVar7);
                  if (iVar9 == 0) {
                    local_c4 = 0xef;
                    uVar14 = 0x3303;
                    iVar7 = 0;
                    puVar3 = (undefined *)0x0;
                    puVar5 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b8 = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    puVar11 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(puVar6);
                  FUN_00026bb0/*=Py_DECREF*/(iVar9);
                }
                iVar7 = PyNumber_Add(local_b4,DAT_0015ead4/*=test_pres_amplitude.csv*/);
                if (iVar7 == 0) {
                  local_c4 = 0xf1;
                  uVar14 = 0x3318;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar6 = (undefined *)PyTuple_New(2);
                if (puVar6 == (undefined *)0x0) {
                  local_c4 = 0xf1;
                  uVar14 = 0x331a;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                *(int *)(puVar6 + 0xc) = iVar7;
                FUN_00027a8c/*=Py_INCREF*/(DAT_0015e234/*=w*/);
                uVar14 = DAT_0015cc34;
                *(undefined4 *)(puVar6 + 0x10) = DAT_0015e234/*=w*/;
                iVar7 = FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar14,puVar6,0);
                if (iVar7 == 0) {
                  local_c4 = 0xf1;
                  uVar14 = 0x3322;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar6);
                iVar9 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e1a4/*=test_pres_amplitude_file*/,iVar7);
                if (iVar9 < 0) {
                  puVar3 = (undefined *)0x0;
                  local_c4 = 0xf1;
                  uVar14 = 0x3325;
                  local_bc = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar7);
                puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
                if (puVar6 == (undefined *)0x0) {
                  local_c4 = 0xf3;
                  uVar14 = 0x332f;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar6,DAT_0015d688/*=run_script_from_command*/);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xf3;
                  uVar14 = 0x3331;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar6);
                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
                if ((iVar7 == 0) || (iVar7 = *(int *)(puVar5 + 0xc), iVar7 == 0)) {
                  iVar7 = 0;
                  iVar9 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar5,DAT_0015ead8/*=M104 S50*/);
                }
                else {
                  puVar3 = *(undefined **)(puVar5 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar7);
                  FUN_00027a8c/*=Py_INCREF*/(puVar3);
                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                  iVar9 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar7,DAT_0015ead8/*=M104 S50*/);
                  puVar5 = puVar3;
                }
                FUN_00027104/*=Py_XDECREF*/(iVar7);
                if (iVar9 == 0) {
                  local_c4 = 0xf3;
                  uVar14 = 0x3340;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                FUN_00026bb0/*=Py_DECREF*/(iVar9);
                puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xf4;
                  uVar14 = 0x334c;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015d618/*=disturb_ctl*/);
                if (puVar6 == (undefined *)0x0) {
                  local_c4 = 0xf4;
                  uVar14 = 0x334e;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar6 + 4),&PyMethod_Type);
                if ((iVar7 == 0) || (iVar7 = *(int *)(puVar6 + 0xc), iVar7 == 0)) {
                  iVar9 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar6,&_Py_TrueStruct);
                  iVar7 = 0;
                }
                else {
                  puVar3 = *(undefined **)(puVar6 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar7);
                  FUN_00027a8c/*=Py_INCREF*/(puVar3);
                  FUN_00026bb0/*=Py_DECREF*/(puVar6);
                  iVar9 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar7,&_Py_TrueStruct);
                  puVar6 = puVar3;
                }
                FUN_00027104/*=Py_XDECREF*/(iVar7);
                if (iVar9 == 0) {
                  local_c4 = 0xf4;
                  uVar14 = 0x335d;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar6);
                FUN_00026bb0/*=Py_DECREF*/(iVar9);
                puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                if (puVar6 == (undefined *)0x0) {
                  local_c4 = 0xf5;
                  uVar14 = 0x3369;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar6,DAT_0015d694/*=delay_s*/);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xf5;
                  uVar14 = 0x336b;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar6);
                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
                if ((iVar7 == 0) || (iVar7 = *(int *)(puVar5 + 0xc), iVar7 == 0)) {
                  iVar7 = 0;
                  iVar9 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar5,DAT_0015d1b4);
                }
                else {
                  puVar3 = *(undefined **)(puVar5 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar7);
                  FUN_00027a8c/*=Py_INCREF*/(puVar3);
                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                  iVar9 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar7,DAT_0015d1b4);
                  puVar5 = puVar3;
                }
                FUN_00027104/*=Py_XDECREF*/(iVar7);
                if (iVar9 == 0) {
                  local_c4 = 0xf5;
                  uVar14 = 0x337a;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                FUN_00026bb0/*=Py_DECREF*/(iVar9);
                iVar7 = PyList_New(4);
                uVar14 = DAT_0015cc98;
                if (iVar7 == 0) {
                  local_c4 = 0xf6;
                  uVar14 = 0x3386;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                **(undefined4 **)(iVar7 + 0xc) = uVar14;
                FUN_00027a8c/*=Py_INCREF*/();
                *(undefined4 *)(*(int *)(iVar7 + 0xc) + 4) = uVar14;
                FUN_00027a8c/*=Py_INCREF*/();
                *(undefined4 *)(*(int *)(iVar7 + 0xc) + 8) = uVar14;
                FUN_00027a8c/*=Py_INCREF*/();
                *(undefined4 *)(*(int *)(iVar7 + 0xc) + 0xc) = uVar14;
                iVar9 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e1bc/*=pres_diff_isOK_cnt*/,iVar7);
                if (iVar9 < 0) {
                  puVar3 = (undefined *)0x0;
                  local_c4 = 0xf6;
                  uVar14 = 0x3394;
                  local_bc = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar7);
                iVar7 = PyList_New(0);
                if (iVar7 == 0) {
                  local_c4 = 0xf7;
                  uVar14 = 0x339e;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar5 = (undefined *)PyList_New(0);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xf7;
                  uVar14 = 0x33a0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar6 = (undefined *)PyList_New(0);
                if (puVar6 == (undefined *)0x0) {
                  local_c4 = 0xf7;
                  uVar14 = 0x33a2;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar11 = (undefined *)PyList_New(0);
                if (puVar11 == (undefined *)0x0) {
                  local_c4 = 0xf7;
                  uVar14 = 0x33a4;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                local_64 = (undefined *)PyList_New(4);
                if (local_64 == (undefined *)0x0) {
                  local_c4 = 0xf7;
                  uVar14 = 0x33a6;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                **(int **)(local_64 + 0xc) = iVar7;
                iVar7 = *(int *)(local_64 + 0xc);
                *(undefined **)(iVar7 + 0xc) = puVar11;
                *(undefined **)(iVar7 + 4) = puVar5;
                *(undefined **)(iVar7 + 8) = puVar6;
                puVar3 = (undefined *)0x0;
                iVar7 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e1c4/*=pres_data_amplitude*/);
                if (iVar7 < 0) {
                  local_bc = (undefined *)0x0;
                  local_c4 = 0xf7;
                  uVar14 = 0x33b4;
                  local_b8 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  iVar7 = 0;
                  puVar18 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_64);
                local_64 = (undefined *)0x0;
                local_64 = (undefined *)PyList_New(0);
                if (local_64 == (undefined *)0x0) {
                  puVar3 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  iVar7 = 0;
                  local_c0 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c4 = 0xf8;
                  uVar14 = 0x33be;
                  puVar16 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar11 = (undefined *)PyList_New(0);
                if (puVar11 == (undefined *)0x0) {
                  local_c4 = 0xf8;
                  uVar14 = 0x33c0;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar6 = (undefined *)PyList_New(0);
                if (puVar6 == (undefined *)0x0) {
                  local_c4 = 0xf8;
                  uVar14 = 0x33c2;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar5 = (undefined *)PyList_New(0);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xf8;
                  uVar14 = 0x33c4;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                iVar7 = PyList_New(4);
                if (iVar7 == 0) {
                  local_c4 = 0xf8;
                  uVar14 = 0x33c6;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar12 = *(undefined4 **)(iVar7 + 0xc);
                puVar12[3] = puVar5;
                *puVar12 = local_64;
                local_64 = (undefined *)0x0;
                puVar12[1] = puVar11;
                puVar12[2] = puVar6;
                puVar5 = (undefined *)PyList_New(0);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xf8;
                  uVar14 = 0x33d4;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar6 = (undefined *)PyList_New(0);
                if (puVar6 == (undefined *)0x0) {
                  local_c4 = 0xf8;
                  uVar14 = 0x33d6;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar11 = (undefined *)PyList_New(0);
                if (puVar11 == (undefined *)0x0) {
                  local_c4 = 0xf8;
                  uVar14 = 0x33d8;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                local_64 = (undefined *)PyList_New(0);
                if (local_64 == (undefined *)0x0) {
                  local_c4 = 0xf8;
                  uVar14 = 0x33da;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                local_54 = (undefined *)PyList_New(4);
                if (local_54 == (undefined *)0x0) {
                  local_c4 = 0xf8;
                  uVar14 = 0x33dc;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                **(undefined4 **)(local_54 + 0xc) = puVar5;
                iVar9 = *(int *)(local_54 + 0xc);
                *(undefined **)(iVar9 + 8) = puVar11;
                *(undefined **)(iVar9 + 4) = puVar6;
                *(undefined **)(iVar9 + 0xc) = local_64;
                local_64 = (undefined *)0x0;
                iVar9 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/,iVar7);
                if (iVar9 < 0) {
                  puVar3 = (undefined *)0x0;
                  local_c4 = 0xf8;
                  uVar14 = 0x33ea;
                  local_bc = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar7);
                iVar7 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/,local_54);
                if (iVar7 < 0) {
                  local_bc = (undefined *)0x0;
                  local_c4 = 0xf8;
                  uVar14 = 0x33ec;
                  local_b8 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  iVar7 = 0;
                  puVar18 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_54);
                local_54 = (undefined *)0x0;
                iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e200/*=cmd_start*/);
                if (iVar7 == 0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x33f6;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                local_64 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar7,DAT_0015e014/*=send*/);
                if (local_64 == (undefined *)0x0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x33f8;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar7);
                iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                if (iVar7 == 0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x33fb;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar11 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e184/*=cfg_regs*/);
                if (puVar11 == (undefined *)0x0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x33fd;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x33ff;
                  puVar3 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015ea84/*=seconds_to_clock*/);
                if (puVar10 == (undefined *)0x0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x3401;
                  puVar3 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e150/*=acq_tkms*/);
                if (puVar5 == (undefined *)0x0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x3404;
                  puVar3 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                iVar9 = FUN_000abbb0(0,puVar5,DAT_0015db80);
                if (iVar9 == 0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x3406;
                  puVar3 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                iVar17 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar10 + 4),&PyMethod_Type);
                if ((iVar17 == 0) || (iVar17 = *(int *)(puVar10 + 0xc), iVar17 == 0)) {
                  iVar17 = 0;
                  puVar6 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar10,iVar9);
                }
                else {
                  puVar3 = *(undefined **)(puVar10 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar17);
                  FUN_00027a8c/*=Py_INCREF*/(puVar3);
                  FUN_00026bb0/*=Py_DECREF*/(puVar10);
                  puVar6 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar17,iVar9);
                  puVar10 = puVar3;
                }
                FUN_00027104/*=Py_XDECREF*/(iVar17);
                FUN_00026bb0/*=Py_DECREF*/(iVar9);
                if (puVar6 == (undefined *)0x0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x3416;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar10);
                puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ea7c/*=ded_tkms*/);
                local_b8 = puVar10;
                if (puVar10 == (undefined *)0x0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x3419;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                iVar9 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar10 + 4),&PyLong_Type);
                if (iVar9 == 0) {
                  local_b8 = (undefined *)PyNumber_Long(puVar10);
                  if (local_b8 == (undefined *)0x0) {
                    local_c4 = 0xf9;
                    uVar14 = 0x341b;
                    puVar3 = (undefined *)0x0;
                    puVar5 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar18 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_bc = (undefined *)0x0;
                    local_b0 = (undefined *)0x0;
                    goto LAB_000afb14;
                  }
                }
                else {
                  FUN_00027a8c/*=Py_INCREF*/();
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar10);
                iVar9 = PyList_New(10);
                if (iVar9 == 0) {
                  local_c4 = 0xf9;
                  uVar14 = 0x341e;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                piVar13 = *(int **)(iVar9 + 0xc);
                *piVar13 = iVar7;
                uVar14 = DAT_0015cc98;
                piVar13[1] = (int)puVar11;
                piVar13[2] = (int)puVar6;
                FUN_00027a8c/*=Py_INCREF*/(uVar14);
                *(undefined4 *)(*(int *)(iVar9 + 0xc) + 0xc) = uVar14;
                FUN_00027a8c/*=Py_INCREF*/();
                *(undefined4 *)(*(int *)(iVar9 + 0xc) + 0x10) = uVar14;
                FUN_00027a8c/*=Py_INCREF*/();
                uVar1 = DAT_0015dbe8;
                *(undefined4 *)(*(int *)(iVar9 + 0xc) + 0x14) = uVar14;
                FUN_00027a8c/*=Py_INCREF*/(uVar1);
                *(undefined4 *)(*(int *)(iVar9 + 0xc) + 0x18) = uVar1;
                FUN_00027a8c/*=Py_INCREF*/();
                *(undefined4 *)(*(int *)(iVar9 + 0xc) + 0x1c) = uVar1;
                FUN_00027a8c/*=Py_INCREF*/(uVar14);
                puVar3 = local_64;
                iVar7 = *(int *)(iVar9 + 0xc);
                *(undefined4 *)(iVar7 + 0x20) = uVar14;
                *(undefined **)(iVar7 + 0x24) = local_b8;
                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_64 + 4),&PyMethod_Type);
                if ((iVar7 == 0) || (iVar7 = *(int *)(puVar3 + 0xc), iVar7 == 0)) {
                  iVar7 = 0;
                  local_54 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar3,iVar9);
                }
                else {
                  puVar5 = *(undefined **)(puVar3 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar7);
                  FUN_00027a8c/*=Py_INCREF*/(puVar5);
                  puVar3 = local_64;
                  local_64 = puVar5;
                  FUN_00026bb0/*=Py_DECREF*/(puVar3);
                  local_54 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_64,iVar7,iVar9);
                }
                FUN_00027104/*=Py_XDECREF*/(iVar7);
                FUN_00026bb0/*=Py_DECREF*/(iVar9);
                if (local_54 == (undefined *)0x0) {
                  local_bc = local_54;
                  local_b8 = local_54;
                  local_b0 = local_54;
                  local_c0 = local_54;
                  local_c4 = 0xf9;
                  uVar14 = 0x344b;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_64);
                local_64 = (undefined *)0x0;
                FUN_00026bb0/*=Py_DECREF*/(local_54);
                local_54 = (undefined *)0x0;
                local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a8/*=test_pres_amplitude_cnt*/);
                if (local_54 == (undefined *)0x0) {
                  local_c4 = 0xfc;
                  uVar14 = 0x3457;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                puVar16 = (undefined *)PyNumber_Multiply(local_54,DAT_0015dbc4);
                if (puVar16 == (undefined *)0x0) {
                  local_c4 = 0xfc;
                  uVar14 = 0x3459;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar18 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  local_64 = (undefined *)0x0;
                  puVar6 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                  goto LAB_000afb14;
                }
                local_64 = puVar16;
                FUN_00026bb0/*=Py_DECREF*/(local_54);
                local_54 = (undefined *)0x0;
                puVar16 = local_64;
                goto LAB_000b0e48;
              }
            }
            puVar6 = local_64;
            FUN_00027104/*=Py_XDECREF*/(local_a0);
            local_64 = (undefined *)0x0;
            iVar7 = FUN_00027f04(puVar3,DAT_0015cc98);
            local_a0 = puVar6;
            if (iVar7 != 0) goto code_r0x000af820;
            goto LAB_000af7bc;
          }
          puVar5 = (undefined *)PyObject_GetIter(puVar5);
          if (puVar5 == (undefined *)0x0) {
            uVar14 = 0x31eb;
            local_a0 = (undefined *)0x0;
            goto LAB_000b4c00;
          }
          pcVar15 = *(code **)(*(int *)(puVar5 + 4) + 0x70);
          if (pcVar15 != (code *)0x0) {
            iVar4 = -1;
            goto LAB_000af79c;
          }
          uVar14 = 0x31ed;
          local_c4 = 0xe8;
        }
        local_a0 = (undefined *)0x0;
        goto LAB_000b4b14;
      }
      uVar14 = 0x31c0;
    }
  }
LAB_000b4a7c:
  local_a0 = (undefined *)0x0;
  local_c4 = 0xe5;
  puVar5 = local_a0;
  puVar6 = local_a0;
  puVar10 = local_a0;
  puVar16 = local_a0;
  puVar18 = local_a0;
  puVar11 = local_a0;
  local_c0 = local_a0;
  local_b4 = local_a0;
  local_b0 = local_a0;
  local_ac = local_a0;
  goto LAB_000b4758;
LAB_000b1470:
  puVar3 = local_64;
  puVar5 = local_a0;
  if (local_9c == (code *)0x0) {
    iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_64 + 4),&PyList_Type);
    if (iVar7 == 0) {
      if (*(int *)(puVar3 + 8) <= local_c4) goto LAB_000b1934;
      local_54 = *(undefined **)(puVar3 + local_c4 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar3 + 8) <= local_c4) goto LAB_000b1934;
      local_54 = *(undefined **)(*(int *)(puVar3 + 0xc) + local_c4 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/();
    local_c4 = local_c4 + 1;
  }
  else {
    local_54 = (undefined *)(*local_9c)(local_64);
    if (local_54 == (undefined *)0x0) {
      iVar7 = PyErr_Occurred();
      if (iVar7 == 0) goto LAB_000b1934;
      iVar7 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar7,PyExc_StopIteration);
      if (iVar7 == 0) {
        local_c4 = 0x107;
        uVar14 = 0x3518;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      PyErr_Clear();
LAB_000b1934:
      FUN_00026bb0/*=Py_DECREF*/(local_64);
      local_64 = (undefined *)0x0;
      local_50 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
      if (local_50 == (undefined *)0x0) {
        local_c4 = 0x111;
        uVar14 = 0x367f;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015d688/*=run_script_from_command*/);
      if (local_54 == (undefined *)0x0) {
        local_c4 = 0x111;
        uVar14 = 0x3681;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_50);
      puVar3 = local_54;
      local_50 = (undefined *)0x0;
      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_54 + 4),&PyMethod_Type);
      if ((iVar7 != 0) && (local_50 = *(undefined **)(puVar3 + 0xc), local_50 != (undefined *)0x0))
      {
        puVar5 = *(undefined **)(puVar3 + 8);
        FUN_00027a8c/*=Py_INCREF*/();
        FUN_00027a8c/*=Py_INCREF*/(puVar5);
        puVar3 = local_54;
        local_54 = puVar5;
        FUN_00026bb0/*=Py_DECREF*/(puVar3);
      }
      if (local_50 == (undefined *)0x0) {
        local_64 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,DAT_0015e63c/*=M104 S0*/);
      }
      else {
        local_64 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
      }
      FUN_00027104/*=Py_XDECREF*/(local_50);
      local_50 = (undefined *)0x0;
      if (local_64 == (undefined *)0x0) {
        local_bc = local_64;
        local_b8 = local_64;
        local_c4 = 0x111;
        uVar14 = 0x3690;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_54);
      local_54 = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(local_64);
      local_64 = (undefined *)0x0;
      local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
      if (local_54 == (undefined *)0x0) {
        local_c4 = 0x112;
        uVar14 = 0x369c;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      local_50 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015d618/*=disturb_ctl*/);
      if (local_50 == (undefined *)0x0) {
        local_c4 = 0x112;
        uVar14 = 0x369e;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_54);
      puVar3 = local_50;
      local_54 = (undefined *)0x0;
      puVar5 = &PyMethod_Type;
      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_50 + 4),&PyMethod_Type);
      if ((iVar7 != 0) && (local_54 = *(undefined **)(puVar3 + 0xc), local_54 != (undefined *)0x0))
      {
        puVar6 = *(undefined **)(puVar3 + 8);
        FUN_00027a8c/*=Py_INCREF*/();
        FUN_00027a8c/*=Py_INCREF*/(puVar6);
        puVar3 = local_50;
        local_50 = puVar6;
        FUN_00026bb0/*=Py_DECREF*/(puVar3);
      }
      if (local_54 == (undefined *)0x0) {
        local_64 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,&_Py_FalseStruct);
      }
      else {
        local_64 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
      }
      FUN_00027104/*=Py_XDECREF*/(local_54);
      local_54 = (undefined *)0x0;
      if (local_64 == (undefined *)0x0) {
        local_bc = local_64;
        local_b8 = local_64;
        local_c4 = 0x112;
        uVar14 = 0x36ad;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_50);
      local_50 = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(local_64);
      local_64 = (undefined *)0x0;
      puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a4/*=test_pres_amplitude_file*/);
      if (puVar3 == (undefined *)0x0) {
        local_c4 = 0x113;
        uVar14 = 0x36b9;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        local_64 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      local_64 = puVar3;
      FUN_00026bb0/*=Py_DECREF*/();
      local_64 = (undefined *)0x0;
      if (puVar3 != &_Py_NoneStruct) {
        local_50 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a4/*=test_pres_amplitude_file*/);
        if (local_50 == (undefined *)0x0) {
          local_c4 = 0x114;
          uVar14 = 0x36c7;
          iVar7 = 0;
          puVar3 = (undefined *)0x0;
          puVar5 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_bc = (undefined *)0x0;
          puVar6 = (undefined *)0x0;
          puVar11 = (undefined *)0x0;
          local_b8 = (undefined *)0x0;
          goto LAB_000afb14;
        }
        local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015dac8/*=close*/);
        if (local_54 == (undefined *)0x0) {
          local_c4 = 0x114;
          uVar14 = 0x36c9;
          iVar7 = 0;
          puVar3 = (undefined *)0x0;
          puVar5 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_bc = (undefined *)0x0;
          puVar6 = (undefined *)0x0;
          puVar11 = (undefined *)0x0;
          local_b8 = (undefined *)0x0;
          goto LAB_000afb14;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_50);
        puVar3 = local_54;
        local_50 = (undefined *)0x0;
        iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_54 + 4),puVar5);
        if ((iVar7 != 0) && (local_50 = *(undefined **)(puVar3 + 0xc), local_50 != (undefined *)0x0)
           ) {
          puVar5 = *(undefined **)(puVar3 + 8);
          FUN_00027a8c/*=Py_INCREF*/();
          FUN_00027a8c/*=Py_INCREF*/(puVar5);
          puVar3 = local_54;
          local_54 = puVar5;
          FUN_00026bb0/*=Py_DECREF*/(puVar3);
        }
        if (local_50 == (undefined *)0x0) {
          local_64 = (undefined *)FUN_0004adcc(local_54);
        }
        else {
          local_64 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
        }
        FUN_00027104/*=Py_XDECREF*/(local_50);
        local_50 = (undefined *)0x0;
        if (local_64 == (undefined *)0x0) {
          local_bc = local_64;
          local_b8 = local_64;
          local_c4 = 0x114;
          uVar14 = 0x36d8;
          iVar7 = 0;
          puVar3 = (undefined *)0x0;
          puVar5 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar6 = (undefined *)0x0;
          puVar11 = (undefined *)0x0;
          goto LAB_000afb14;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_54);
        local_54 = (undefined *)0x0;
        FUN_00026bb0/*=Py_DECREF*/(local_64);
      }
      local_64 = (undefined *)0x0;
      local_64 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
      if (local_64 == (undefined *)0x0) {
        local_c4 = 0x115;
        uVar14 = 0x36ed;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      puVar3 = (undefined *)0x0;
      local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_64,DAT_0015d6ac/*=print_msg*/);
      if (local_54 == (undefined *)0x0) {
        local_c4 = 0x115;
        uVar14 = 0x36ef;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_64);
      local_64 = (undefined *)0x0;
      local_64 = (undefined *)PyDict_New();
      if (local_64 == (undefined *)0x0) {
        local_c4 = 0x115;
        uVar14 = 0x36f2;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      iVar7 = PyDict_SetItem(local_64,DAT_0015d69c/*=msg*/,DAT_0015eaec/*=Finish*/);
      if (iVar7 < 0) {
        local_bc = (undefined *)0x0;
        local_c4 = 0x115;
        local_b8 = (undefined *)0x0;
        uVar14 = 0x36f4;
        puVar10 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        iVar7 = 0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      iVar7 = PyDict_SetItem(local_64,DAT_0015d6a8/*=force*/,&_Py_TrueStruct,&_Py_TrueStruct,&_Py_TrueStruct);
      if (iVar7 < 0) {
        local_bc = (undefined *)0x0;
        local_c4 = 0x115;
        local_b8 = (undefined *)0x0;
        uVar14 = 0x36f5;
        puVar10 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        iVar7 = 0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      local_50 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(local_54,DAT_0015cd54,local_64);
      if (local_50 == (undefined *)0x0) {
        local_c4 = 0x115;
        uVar14 = 0x36f6;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        local_50 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_54);
      local_54 = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(local_64);
      local_64 = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(local_50);
      local_50 = (undefined *)0x0;
      FUN_00027104/*=Py_XDECREF*/(local_60);
      local_60 = 0;
      FUN_00027104/*=Py_XDECREF*/(local_5c);
      local_5c = 0;
      FUN_00027104/*=Py_XDECREF*/(local_58);
      local_58 = 0;
      puVar11 = (undefined *)0x0;
      goto LAB_000b1d44;
    }
  }
  puVar8 = local_54;
  puVar3 = (undefined *)0x0;
  local_a0 = local_54;
  FUN_00027104/*=Py_XDECREF*/(puVar5);
  local_54 = (undefined *)0x0;
  local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1bc/*=pres_diff_isOK_cnt*/);
  if (local_54 == (undefined *)0x0) {
    local_c4 = 0x108;
    uVar14 = 0x3528;
    iVar7 = 0;
    puVar3 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_bc = (undefined *)0x0;
    puVar6 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_b8 = (undefined *)0x0;
  }
  else {
    local_b8 = (undefined *)FUN_0002e468(local_54,puVar8);
    if (local_b8 == (undefined *)0x0) {
      local_c4 = 0x108;
      uVar14 = 0x352a;
      iVar7 = 0;
      puVar3 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_bc = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(local_54);
      local_54 = (undefined *)0x0;
      local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a8/*=test_pres_amplitude_cnt*/);
      if (local_54 == (undefined *)0x0) {
        local_c4 = 0x108;
        uVar14 = 0x352d;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
      }
      else {
        puVar10 = (undefined *)PyNumber_TrueDivide(local_b8,local_54);
        if (puVar10 == (undefined *)0x0) {
          local_c4 = 0x108;
          uVar14 = 0x352f;
          iVar7 = 0;
          puVar3 = (undefined *)0x0;
          puVar5 = (undefined *)0x0;
          local_bc = (undefined *)0x0;
          puVar6 = (undefined *)0x0;
          puVar11 = (undefined *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(local_b8);
          FUN_00026bb0/*=Py_DECREF*/(local_54);
          local_54 = (undefined *)0x0;
          local_54 = (undefined *)PyNumber_Multiply(puVar10,DAT_0015dbe4);
          if (local_54 == (undefined *)0x0) {
            local_c4 = 0x108;
            uVar14 = 0x3533;
            iVar7 = 0;
            puVar3 = (undefined *)0x0;
            puVar5 = (undefined *)0x0;
            local_bc = (undefined *)0x0;
            local_54 = (undefined *)0x0;
            puVar6 = (undefined *)0x0;
            puVar11 = (undefined *)0x0;
            local_b8 = (undefined *)0x0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(puVar10);
            puVar2 = local_54;
            FUN_00027104/*=Py_XDECREF*/(puVar18);
            local_54 = (undefined *)0x0;
            puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015eadc/*=CH{},PASS,{},Scale,{:.2f}%,ok_cnt,{},test_cnt,{},ok_thrs,...*/,DAT_0015dc74/*=format*/);
            puVar18 = puVar2;
            if (puVar10 == (undefined *)0x0) {
              local_c4 = 0x109;
              uVar14 = 0x3540;
              iVar7 = 0;
              puVar3 = (undefined *)0x0;
              puVar5 = (undefined *)0x0;
              local_bc = (undefined *)0x0;
              puVar6 = (undefined *)0x0;
              puVar11 = (undefined *)0x0;
              local_b8 = (undefined *)0x0;
            }
            else {
              puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015eae0/*=test_pres_amplitude_scale*/);
              if (puVar6 == (undefined *)0x0) {
                local_c4 = 0x109;
                uVar14 = 0x3542;
                iVar7 = 0;
                puVar3 = (undefined *)0x0;
                puVar5 = (undefined *)0x0;
                local_bc = (undefined *)0x0;
                puVar11 = (undefined *)0x0;
                local_b8 = (undefined *)0x0;
              }
              else {
                puVar11 = (undefined *)PyObject_RichCompare(puVar2,puVar6,5);
                if (puVar11 == (undefined *)0x0) {
                  local_c4 = 0x109;
                  uVar14 = 0x3544;
                  iVar7 = 0;
                  puVar3 = (undefined *)0x0;
                  puVar5 = (undefined *)0x0;
                  local_bc = (undefined *)0x0;
                  local_b8 = (undefined *)0x0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(puVar6);
                  iVar7 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar11);
                  if (iVar7 < 0) {
                    local_bc = (undefined *)0x0;
                    local_c4 = 0x109;
                    uVar14 = 0x3546;
                    local_b8 = (undefined *)0x0;
                    puVar5 = (undefined *)0x0;
                    iVar7 = 0;
                    puVar6 = (undefined *)0x0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(puVar11);
                    if (iVar7 == 0) {
                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015eae8/*=False*/);
                      local_b8 = DAT_0015eae8/*=False*/;
                    }
                    else {
                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015eae4/*=True*/);
                      local_b8 = DAT_0015eae4/*=True*/;
                    }
                    puVar11 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1bc/*=pres_diff_isOK_cnt*/);
                    if (puVar11 == (undefined *)0x0) {
                      local_c4 = 0x10a;
                      uVar14 = 0x3557;
                      iVar7 = 0;
                      puVar3 = (undefined *)0x0;
                      puVar5 = (undefined *)0x0;
                      local_bc = (undefined *)0x0;
                      puVar6 = (undefined *)0x0;
                    }
                    else {
                      puVar6 = (undefined *)FUN_0002e468(puVar11,puVar8);
                      if (puVar6 == (undefined *)0x0) {
                        local_c4 = 0x10a;
                        uVar14 = 0x3559;
                        iVar7 = 0;
                        puVar3 = (undefined *)0x0;
                        puVar5 = (undefined *)0x0;
                        local_bc = (undefined *)0x0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(puVar11);
                        puVar11 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a8/*=test_pres_amplitude_cnt*/);
                        if (puVar11 == (undefined *)0x0) {
                          local_c4 = 0x10a;
                          uVar14 = 0x355c;
                          iVar7 = 0;
                          puVar3 = (undefined *)0x0;
                          puVar5 = (undefined *)0x0;
                          local_bc = (undefined *)0x0;
                        }
                        else {
                          iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1c0/*=test_pres_amplitude_threshold*/);
                          if (iVar7 == 0) {
                            local_c4 = 0x10a;
                            uVar14 = 0x355e;
                            puVar3 = (undefined *)0x0;
                            puVar5 = (undefined *)0x0;
                            local_bc = (undefined *)0x0;
                          }
                          else {
                            puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015eae0/*=test_pres_amplitude_scale*/);
                            if (puVar5 == (undefined *)0x0) {
                              local_c4 = 0x10a;
                              uVar14 = 0x3560;
                              puVar3 = (undefined *)0x0;
                              local_bc = (undefined *)0x0;
                            }
                            else {
                              local_bc = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1c4/*=pres_data_amplitude*/);
                              if (local_bc == (undefined *)0x0) {
                                local_c4 = 0x10a;
                                uVar14 = 0x3562;
                                puVar3 = (undefined *)0x0;
                              }
                              else {
                                puVar3 = (undefined *)FUN_0002e468(local_bc,puVar8);
                                if (puVar3 == (undefined *)0x0) {
                                  uVar14 = 0x3564;
                                  local_c4 = 0x10a;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(local_bc);
                                  local_bc = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,puVar3);
                                  if (local_bc == (undefined *)0x0) {
                                    uVar14 = 0x3567;
                                    local_c4 = 0x10a;
                                  }
                                  else {
                                    FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                    puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_bc,DAT_0015e1d0/*=replace*/);
                                    if (puVar3 == (undefined *)0x0) {
                                      uVar14 = 0x356a;
                                      local_c4 = 0x10a;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(local_bc);
                                      local_bc = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar3,DAT_0015cd34,0);
                                      if (local_bc == (undefined *)0x0) {
                                        uVar14 = 0x356d;
                                        local_c4 = 0x10a;
                                      }
                                      else {
                                        FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                        puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_bc,DAT_0015e1d0/*=replace*/);
                                        if (puVar3 == (undefined *)0x0) {
                                          uVar14 = 0x3570;
                                          local_c4 = 0x10a;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(local_bc);
                                          local_bc = (undefined *)
                                                     FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar3,DAT_0015cd3c,0);
                                          if (local_bc != (undefined *)0x0) {
                                            FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                            iVar9 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar10 + 4),
                                                                 &PyMethod_Type);
                                            if (iVar9 == 0) {
                                              puVar3 = (undefined *)0x0;
                                              iVar9 = 0;
                                            }
                                            else {
                                              puVar3 = *(undefined **)(puVar10 + 0xc);
                                              if (puVar3 == (undefined *)0x0) {
                                                iVar9 = 0;
                                              }
                                              else {
                                                puVar19 = *(undefined **)(puVar10 + 8);
                                                FUN_00027a8c/*=Py_INCREF*/(puVar3);
                                                FUN_00027a8c/*=Py_INCREF*/(puVar19);
                                                iVar9 = 1;
                                                FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                puVar10 = puVar19;
                                              }
                                            }
                                            uVar14 = *(undefined4 *)(puVar10 + 4);
                                            iVar17 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyFunction_Type);
                                            if (iVar17 == 0) {
                                              iVar17 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyCFunction_Type);
                                              if (((iVar17 != 0) ||
                                                  (iVar17 = PyType_IsSubtype(uVar14,&
                                                  PyCFunction_Type), iVar17 != 0)) &&
                                                 ((*(uint *)(*(int *)(puVar10 + 8) + 8) & 0xffffff8d
                                                  ) == 0x80)) {
                                                local_48[0] = puVar8;
                                                local_48[2] = puVar2;
                                                local_4c = puVar3;
                                                local_48[1] = local_b8;
                                                local_48[3] = puVar6;
                                                local_38 = puVar11;
                                                local_34 = iVar7;
                                                local_30 = puVar5;
                                                local_2c = local_bc;
                                                local_54 = (undefined *)
                                                           FUN_000260b8(puVar10,local_48 + -iVar9,
                                                                        iVar9 + 8);
                                                if (local_54 != (undefined *)0x0) goto LAB_000b1f20;
                                                uVar14 = 0x3593;
                                                local_c4 = 0x109;
                                                local_54 = (undefined *)0x0;
                                                goto LAB_000afb14;
                                              }
                                              local_50 = (undefined *)PyTuple_New(iVar9 + 8);
                                              if (local_50 == (undefined *)0x0) {
                                                uVar14 = 0x359f;
                                                local_c4 = 0x109;
                                                goto LAB_000afb14;
                                              }
                                              if (puVar3 != (undefined *)0x0) {
                                                *(undefined **)(local_50 + 0xc) = puVar3;
                                              }
                                              iVar9 = iVar9 * 4;
                                              FUN_00027a8c/*=Py_INCREF*/(puVar8);
                                              *(undefined **)(local_50 + iVar9 + 0xc) = puVar8;
                                              *(undefined **)(local_50 + iVar9 + 0x10) = local_b8;
                                              FUN_00027a8c/*=Py_INCREF*/(puVar2);
                                              *(undefined **)(local_50 + iVar9 + 0x1c) = puVar11;
                                              *(int *)(local_50 + iVar9 + 0x20) = iVar7;
                                              *(undefined **)(local_50 + iVar9 + 0x14) = puVar2;
                                              *(undefined **)(local_50 + iVar9 + 0x18) = puVar6;
                                              *(undefined **)(local_50 + iVar9 + 0x24) = puVar5;
                                              *(undefined **)(local_50 + iVar9 + 0x28) = local_bc;
                                              local_54 = (undefined *)
                                                         FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar10,local_50,0);
                                              if (local_54 == (undefined *)0x0) {
                                                local_c4 = 0x109;
                                                uVar14 = 0x35bc;
                                                iVar7 = 0;
                                                puVar3 = (undefined *)0x0;
                                                puVar5 = (undefined *)0x0;
                                                local_bc = (undefined *)0x0;
                                                local_54 = (undefined *)0x0;
                                                puVar6 = (undefined *)0x0;
                                                puVar11 = (undefined *)0x0;
                                                local_b8 = (undefined *)0x0;
                                                goto LAB_000afb14;
                                              }
                                              FUN_00026bb0/*=Py_DECREF*/(local_50);
                                              local_50 = (undefined *)0x0;
                                            }
                                            else {
                                              local_48[0] = puVar8;
                                              local_48[2] = puVar2;
                                              local_4c = puVar3;
                                              local_48[1] = local_b8;
                                              local_48[3] = puVar6;
                                              local_38 = puVar11;
                                              local_34 = iVar7;
                                              local_30 = puVar5;
                                              local_2c = local_bc;
                                              local_54 = (undefined *)
                                                         FUN_0002e684(puVar10,local_48 + -iVar9,
                                                                      iVar9 + 8);
                                              if (local_54 == (undefined *)0x0) {
                                                uVar14 = 0x3585;
                                                local_c4 = 0x109;
                                                local_54 = (undefined *)0x0;
                                                goto LAB_000afb14;
                                              }
LAB_000b1f20:
                                              FUN_00027104/*=Py_XDECREF*/(puVar3);
                                              FUN_00026bb0/*=Py_DECREF*/(local_b8);
                                              FUN_00026bb0/*=Py_DECREF*/(puVar6);
                                              FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                              FUN_00026bb0/*=Py_DECREF*/(iVar7);
                                              FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                              FUN_00026bb0/*=Py_DECREF*/(local_bc);
                                            }
                                            puVar3 = (undefined *)0x0;
                                            FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                            puVar5 = local_54;
                                            FUN_00027104/*=Py_XDECREF*/(local_c0);
                                            local_54 = (undefined *)0x0;
                                            local_54 = (undefined *)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                                            if (local_54 == (undefined *)0x0) {
                                              local_c0 = puVar5;
                                              local_c4 = 0x10b;
                                              uVar14 = 0x35cb;
                                              iVar7 = 0;
                                              puVar3 = (undefined *)0x0;
                                              puVar5 = (undefined *)0x0;
                                              puVar10 = (undefined *)0x0;
                                              local_bc = (undefined *)0x0;
                                              puVar6 = (undefined *)0x0;
                                              puVar11 = (undefined *)0x0;
                                              local_b8 = (undefined *)0x0;
                                            }
                                            else {
                                              puVar10 = (undefined *)
                                                        FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015d6ac/*=print_msg*/);
                                              if (puVar10 == (undefined *)0x0) {
                                                local_c0 = puVar5;
                                                local_c4 = 0x10b;
                                                uVar14 = 0x35cd;
                                                iVar7 = 0;
                                                puVar3 = (undefined *)0x0;
                                                puVar5 = (undefined *)0x0;
                                                local_bc = (undefined *)0x0;
                                                puVar6 = (undefined *)0x0;
                                                puVar11 = (undefined *)0x0;
                                                local_b8 = (undefined *)0x0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                local_54 = (undefined *)0x0;
                                                local_54 = (undefined *)PyDict_New();
                                                if (local_54 == (undefined *)0x0) {
                                                  local_c0 = puVar5;
                                                  local_c4 = 0x10b;
                                                  uVar14 = 0x35d0;
                                                  iVar7 = 0;
                                                  puVar3 = (undefined *)0x0;
                                                  puVar5 = (undefined *)0x0;
                                                  local_bc = (undefined *)0x0;
                                                  puVar6 = (undefined *)0x0;
                                                  puVar11 = (undefined *)0x0;
                                                  local_b8 = (undefined *)0x0;
                                                }
                                                else {
                                                  iVar7 = PyDict_SetItem(local_54,DAT_0015d69c/*=msg*/,
                                                                         puVar5);
                                                  if (iVar7 < 0) {
                                                    local_c0 = puVar5;
                                                    local_c4 = 0x10b;
                                                    uVar14 = 0x35d2;
                                                    local_bc = (undefined *)0x0;
                                                    local_b8 = (undefined *)0x0;
                                                    puVar5 = (undefined *)0x0;
                                                    iVar7 = 0;
                                                    puVar6 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    iVar7 = PyDict_SetItem(local_54,DAT_0015d6a8/*=force*/,
                                                                           &_Py_TrueStruct);
                                                    if (iVar7 < 0) {
                                                      local_c0 = puVar5;
                                                      local_c4 = 0x10b;
                                                      uVar14 = 0x35d3;
                                                      local_bc = (undefined *)0x0;
                                                      local_b8 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      iVar7 = 0;
                                                      puVar6 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      goto LAB_000afb14;
                                                    }
                                                    local_50 = (undefined *)
                                                               FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar10,DAT_0015cd54,
                                                                            local_54);
                                                    if (local_50 == (undefined *)0x0) {
                                                      local_c0 = puVar5;
                                                      local_c4 = 0x10b;
                                                      uVar14 = 0x35d4;
                                                      iVar7 = 0;
                                                      puVar3 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_bc = (undefined *)0x0;
                                                      local_50 = (undefined *)0x0;
                                                      puVar6 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      local_b8 = (undefined *)0x0;
                                                      goto LAB_000afb14;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    local_54 = (undefined *)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                    local_50 = (undefined *)0x0;
                                                    local_54 = (undefined *)
                                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a4/*=test_pres_amplitude_file*/);
                                                    if (local_54 == (undefined *)0x0) {
                                                      local_c0 = puVar5;
                                                      local_c4 = 0x10c;
                                                      uVar14 = 0x35e1;
                                                      iVar7 = 0;
                                                      puVar3 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      local_bc = (undefined *)0x0;
                                                      puVar6 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      local_b8 = (undefined *)0x0;
                                                      goto LAB_000afb14;
                                                    }
                                                    puVar10 = (undefined *)
                                                              FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015e15c/*=write*/);
                                                    if (puVar10 == (undefined *)0x0) {
                                                      local_c0 = puVar5;
                                                      local_c4 = 0x10c;
                                                      uVar14 = 0x35e3;
                                                      iVar7 = 0;
                                                      puVar3 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_bc = (undefined *)0x0;
                                                      puVar6 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      local_b8 = (undefined *)0x0;
                                                      goto LAB_000afb14;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    local_54 = (undefined *)0x0;
                                                    iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                          (puVar10 + 4),
                                                                         &PyMethod_Type);
                                                    puVar11 = puVar10;
                                                    if ((iVar7 != 0) &&
                                                       (local_54 = *(undefined **)(puVar10 + 0xc),
                                                       local_54 != (undefined *)0x0)) {
                                                      puVar11 = *(undefined **)(puVar10 + 8);
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar11);
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                    }
                                                    if (local_54 == (undefined *)0x0) {
                                                      local_50 = (undefined *)
                                                                 FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar11,puVar5);
                                                    }
                                                    else {
                                                      local_50 = (undefined *)
                                                                 FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar11,local_54,
                                                                              puVar5);
                                                    }
                                                    puVar3 = (undefined *)0x0;
                                                    FUN_00027104/*=Py_XDECREF*/(local_54);
                                                    local_54 = (undefined *)0x0;
                                                    if (local_50 == (undefined *)0x0) {
                                                      local_c0 = puVar5;
                                                      local_bc = local_50;
                                                      local_b8 = local_50;
                                                      local_c4 = 0x10c;
                                                      uVar14 = 0x35f2;
                                                      iVar7 = 0;
                                                      puVar3 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      puVar6 = (undefined *)0x0;
                                                      puVar10 = puVar11;
                                                      puVar11 = (undefined *)0x0;
                                                      goto LAB_000afb14;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                    local_50 = (undefined *)0x0;
                                                    local_50 = (undefined *)
                                                               FUN_00029ee4(puVar8,DAT_0015cc98,0);
                                                    if (local_50 == (undefined *)0x0) {
                                                      local_c0 = puVar5;
                                                      local_c4 = 0x10d;
                                                      uVar14 = 0x35fe;
                                                      iVar7 = 0;
                                                      puVar3 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_bc = (undefined *)0x0;
                                                      puVar6 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      local_b8 = (undefined *)0x0;
                                                      goto LAB_000afb14;
                                                    }
                                                    iVar7 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                                    if (iVar7 < 0) {
                                                      local_c0 = puVar5;
                                                      local_c4 = 0x10d;
                                                      uVar14 = 0x3600;
                                                      local_bc = (undefined *)0x0;
                                                      local_b8 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      iVar7 = 0;
                                                      puVar6 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                      local_50 = (undefined *)0x0;
                                                      if (iVar7 == 0) goto LAB_000b24bc;
                                                      puVar10 = (undefined *)
                                                                FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015eae0/*=test_pres_amplitude_scale*/);
                                                      if (puVar10 == (undefined *)0x0) {
                                                        local_c0 = puVar5;
                                                        local_c4 = 0x10e;
                                                        uVar14 = 0x360b;
                                                        iVar7 = 0;
                                                        puVar3 = (undefined *)0x0;
                                                        puVar5 = (undefined *)0x0;
                                                        local_bc = (undefined *)0x0;
                                                        puVar6 = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                        local_b8 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        local_54 = (undefined *)
                                                                   PyObject_RichCompare
                                                                             (puVar2,puVar10,5);
                                                        if (local_54 == (undefined *)0x0) {
                                                          local_c0 = puVar5;
                                                          local_c4 = 0x10e;
                                                          uVar14 = 0x360d;
                                                          iVar7 = 0;
                                                          puVar3 = (undefined *)0x0;
                                                          puVar5 = (undefined *)0x0;
                                                          local_bc = (undefined *)0x0;
                                                          puVar6 = (undefined *)0x0;
                                                          puVar11 = (undefined *)0x0;
                                                          local_b8 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                          iVar7 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_54);
                                                          if (iVar7 < 0) {
                                                            local_c0 = puVar5;
                                                            local_c4 = 0x10e;
                                                            uVar14 = 0x360f;
                                                            local_bc = (undefined *)0x0;
                                                            local_b8 = (undefined *)0x0;
                                                            puVar5 = (undefined *)0x0;
                                                            iVar7 = 0;
                                                            puVar6 = (undefined *)0x0;
                                                            puVar10 = (undefined *)0x0;
                                                            puVar11 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                            local_54 = (undefined *)0x0;
                                                            if (iVar7 == 0) {
                                                              FUN_00027a8c/*=Py_INCREF*/(&_Py_FalseStruct);
                                                              local_50 = &_Py_FalseStruct;
                                                            }
                                                            else {
                                                              FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
                                                              local_50 = &_Py_TrueStruct;
                                                            }
                                                            local_54 = (undefined *)
                                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015d30c/*=prtouch*/);
                                                  if (local_54 == (undefined *)0x0) {
                                                    local_c0 = puVar5;
                                                    local_c4 = 0x10e;
                                                    uVar14 = 0x3618;
                                                    iVar7 = 0;
                                                    puVar3 = (undefined *)0x0;
                                                    puVar5 = (undefined *)0x0;
                                                    local_bc = (undefined *)0x0;
                                                    puVar6 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    local_b8 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    puVar3 = (undefined *)0x0;
                                                    puVar10 = (undefined *)
                                                              FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015dae0/*=prtouch_state*/);
                                                    if (puVar10 == (undefined *)0x0) {
                                                      local_c0 = puVar5;
                                                      local_c4 = 0x10e;
                                                      uVar14 = 0x361a;
                                                      iVar7 = 0;
                                                      puVar3 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_bc = (undefined *)0x0;
                                                      puVar6 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      local_b8 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                      local_54 = (undefined *)0x0;
                                                      iVar7 = PyObject_SetItem(puVar10,DAT_0015e94c/*=pres_state*/,
                                                                               local_50);
                                                      if (iVar7 < 0) {
                                                        local_c0 = puVar5;
                                                        local_c4 = 0x10e;
                                                        uVar14 = 0x361d;
                                                        local_bc = (undefined *)0x0;
                                                        local_b8 = (undefined *)0x0;
                                                        puVar5 = (undefined *)0x0;
                                                        iVar7 = 0;
                                                        puVar6 = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                        FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                        local_50 = (undefined *)0x0;
                                                        local_50 = (undefined *)PyList_New(0);
                                                        if (local_50 == (undefined *)0x0) {
                                                          local_c0 = puVar5;
                                                          local_c4 = 0x10f;
                                                          uVar14 = 0x3628;
                                                          iVar7 = 0;
                                                          puVar3 = (undefined *)0x0;
                                                          puVar5 = (undefined *)0x0;
                                                          local_bc = (undefined *)0x0;
                                                          puVar6 = (undefined *)0x0;
                                                          puVar10 = (undefined *)0x0;
                                                          puVar11 = (undefined *)0x0;
                                                          local_b8 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          puVar10 = (undefined *)
                                                                    FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015e1c4/*=pres_data_amplitude*/);
                                                  if (puVar10 != (undefined *)0x0) {
                                                    local_54 = (undefined *)
                                                               FUN_0002e468(puVar10,puVar8);
                                                    if (local_54 == (undefined *)0x0) {
                                                      local_c0 = puVar5;
                                                      local_c4 = 0x10f;
                                                      uVar14 = 0x362c;
                                                      iVar7 = 0;
                                                      puVar3 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_bc = (undefined *)0x0;
                                                      puVar6 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      local_b8 = (undefined *)0x0;
                                                      goto LAB_000afb14;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                    puVar10 = local_54;
                                                    uVar14 = *(undefined4 *)(local_54 + 4);
                                                    puVar3 = &PyList_Type;
                                                    iVar7 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyList_Type);
                                                    if ((iVar7 == 0) &&
                                                       (iVar7 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyTuple_Type),
                                                       iVar7 == 0)) {
                                                      puVar10 = (undefined *)
                                                                PyObject_GetIter(puVar10);
                                                      if (puVar10 == (undefined *)0x0) {
                                                        local_c0 = puVar5;
                                                        local_c4 = 0x10f;
                                                        uVar14 = 0x3633;
                                                        iVar7 = 0;
                                                        puVar3 = (undefined *)0x0;
                                                        puVar5 = (undefined *)0x0;
                                                        local_bc = (undefined *)0x0;
                                                        puVar6 = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                        local_b8 = (undefined *)0x0;
                                                        goto LAB_000afb14;
                                                      }
                                                      pcVar15 = *(code **)(*(int *)(puVar10 + 4) +
                                                                          0x70);
                                                      if (pcVar15 == (code *)0x0) {
                                                        local_c0 = puVar5;
                                                        puVar3 = (undefined *)0x0;
                                                        local_bc = (undefined *)0x0;
                                                        local_c4 = 0x10f;
                                                        uVar14 = 0x3635;
                                                        local_b8 = (undefined *)0x0;
                                                        puVar5 = (undefined *)0x0;
                                                        iVar7 = 0;
                                                        puVar6 = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                        goto LAB_000afb14;
                                                      }
                                                      iVar7 = -1;
                                                    }
                                                    else {
                                                      pcVar15 = (code *)0x0;
                                                      iVar7 = 0;
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar10);
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    local_54 = (undefined *)0x0;
                                                    do {
                                                      if (pcVar15 == (code *)0x0) {
                                                        iVar9 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                              (puVar10 + 4),puVar3);
                                                        if (iVar9 == 0) {
                                                          if (*(int *)(puVar10 + 8) <= iVar7)
                                                          goto LAB_000b243c;
                                                          local_54 = *(undefined **)
                                                                      (puVar10 + iVar7 * 4 + 0xc);
                                                        }
                                                        else {
                                                          if (*(int *)(puVar10 + 8) <= iVar7)
                                                          goto LAB_000b243c;
                                                          local_54 = *(undefined **)
                                                                      (*(int *)(puVar10 + 0xc) +
                                                                      iVar7 * 4);
                                                        }
                                                        iVar7 = iVar7 + 1;
                                                        FUN_00027a8c/*=Py_INCREF*/();
                                                      }
                                                      else {
                                                        local_54 = (undefined *)(*pcVar15)(puVar10);
                                                        if (local_54 == (undefined *)0x0)
                                                        goto code_r0x000b2410;
                                                      }
                                                      puVar6 = local_54;
                                                      FUN_00027104/*=Py_XDECREF*/(local_b0);
                                                      local_54 = (undefined *)0x0;
                                                      iVar9 = FUN_00027f04(local_50,puVar6);
                                                      local_b0 = puVar6;
                                                      if (iVar9 != 0) {
                                                        local_c0 = puVar5;
                                                        puVar3 = (undefined *)0x0;
                                                        local_bc = (undefined *)0x0;
                                                        local_c4 = 0x10f;
                                                        uVar14 = 0x3659;
                                                        local_b8 = (undefined *)0x0;
                                                        puVar5 = (undefined *)0x0;
                                                        iVar7 = 0;
                                                        puVar6 = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                        goto LAB_000afb14;
                                                      }
                                                    } while( true );
                                                  }
                                                  local_c0 = puVar5;
                                                  local_c4 = 0x10f;
                                                  uVar14 = 0x362a;
                                                  iVar7 = 0;
                                                  puVar3 = (undefined *)0x0;
                                                  puVar5 = (undefined *)0x0;
                                                  local_bc = (undefined *)0x0;
                                                  puVar6 = (undefined *)0x0;
                                                  puVar11 = (undefined *)0x0;
                                                  local_b8 = (undefined *)0x0;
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
                                            goto LAB_000afb14;
                                          }
                                          uVar14 = 0x3573;
                                          local_c4 = 0x10a;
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
  goto LAB_000afb14;
code_r0x000b2410:
  iVar7 = PyErr_Occurred();
  if (iVar7 != 0) {
    iVar7 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar7,PyExc_StopIteration);
    if (iVar7 == 0) {
      local_c0 = puVar5;
      local_c4 = 0x10f;
      uVar14 = 0x3651;
      iVar7 = 0;
      puVar3 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_bc = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      local_b8 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    PyErr_Clear();
  }
LAB_000b243c:
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (puVar10 == (undefined *)0x0) {
    local_c0 = puVar5;
    local_c4 = 0x10f;
    uVar14 = 0x365c;
    iVar7 = 0;
    puVar3 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_bc = (undefined *)0x0;
    puVar6 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_b8 = (undefined *)0x0;
    goto LAB_000afb14;
  }
  local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar10,DAT_0015dae0/*=prtouch_state*/);
  if (local_54 == (undefined *)0x0) {
    local_c0 = puVar5;
    local_c4 = 0x10f;
    uVar14 = 0x365e;
    iVar7 = 0;
    puVar3 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_bc = (undefined *)0x0;
    puVar6 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_b8 = (undefined *)0x0;
    goto LAB_000afb14;
  }
  puVar3 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  iVar7 = PyObject_SetItem(local_54,DAT_0015e198/*=pres_data*/,local_50);
  if (iVar7 < 0) {
    local_c0 = puVar5;
    local_c4 = 0x10f;
    uVar14 = 0x3661;
    local_bc = (undefined *)0x0;
    local_b8 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    iVar7 = 0;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    goto LAB_000afb14;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_50);
LAB_000b24bc:
  local_50 = (undefined *)0x0;
  local_c0 = puVar5;
  goto LAB_000b1470;
code_r0x000aff0c:
  local_c4 = 0x11b;
  uVar14 = 0x37ab;
  puVar10 = (undefined *)0x0;
  puVar3 = (undefined *)0x0;
  goto LAB_000b4744;
code_r0x000af820:
  local_c4 = 0xe8;
  uVar14 = 0x3211;
LAB_000b4b14:
  local_b0 = (undefined *)0x0;
  puVar6 = local_b0;
  puVar10 = local_b0;
  puVar16 = local_b0;
  puVar18 = local_b0;
  puVar11 = local_b0;
  local_c0 = local_b0;
  local_b4 = local_b0;
  local_ac = local_b0;
  goto LAB_000b4758;
  while( true ) {
    iVar7 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar16);
    if (iVar7 < 0) {
      local_bc = (undefined *)0x0;
      local_c4 = 0xfd;
      uVar14 = 0x3470;
      local_b8 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      iVar7 = 0;
      puVar18 = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    if (iVar7 == 0) goto LAB_000b125c;
    local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
    if (local_54 == (undefined *)0x0) {
      local_c4 = 0xfe;
      uVar14 = 0x347c;
      iVar7 = 0;
      puVar3 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      local_bc = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar18 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      local_b8 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015d694/*=delay_s*/);
    if (puVar10 == (undefined *)0x0) {
      local_c4 = 0xfe;
      uVar14 = 0x347e;
      iVar7 = 0;
      puVar3 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      local_bc = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar18 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      local_b8 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_54);
    local_54 = (undefined *)0x0;
    iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar10 + 4),&PyMethod_Type);
    puVar18 = puVar10;
    if ((iVar7 != 0) && (local_54 = *(undefined **)(puVar10 + 0xc), local_54 != (undefined *)0x0)) {
      puVar18 = *(undefined **)(puVar10 + 8);
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(puVar18);
      FUN_00026bb0/*=Py_DECREF*/(puVar10);
    }
    if (local_54 == (undefined *)0x0) {
      local_64 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar18,DAT_0015db6c);
    }
    else {
      local_64 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar18);
    }
    puVar3 = (undefined *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_54);
    local_54 = (undefined *)0x0;
    local_c0 = local_64;
    if (local_64 == (undefined *)0x0) {
      local_c4 = 0xfe;
      local_bc = local_64;
      local_b8 = local_64;
      local_b0 = local_64;
      uVar14 = 0x348d;
      iVar7 = 0;
      puVar3 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar10 = puVar18;
      puVar18 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar18);
    FUN_00026bb0/*=Py_DECREF*/(local_64);
    local_64 = (undefined *)0x0;
    puVar5 = (undefined *)FUN_0002a26c(puVar16,DAT_0015ccc4,1);
    if (puVar5 == (undefined *)0x0) {
      local_c4 = 0xff;
      uVar14 = 0x3499;
      iVar7 = 0;
      puVar3 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      local_bc = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_64 = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar18 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      local_b8 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    local_64 = puVar5;
    FUN_00026bb0/*=Py_DECREF*/(puVar16);
    local_64 = (undefined *)0x0;
    local_64 = (undefined *)FUN_00029ee4(puVar5,DAT_0015cc98,0);
    puVar16 = puVar5;
    if (local_64 == (undefined *)0x0) {
      local_c4 = 0x101;
      uVar14 = 0x34a5;
      iVar7 = 0;
      puVar3 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      local_bc = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar18 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      local_b8 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    iVar7 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
    if (iVar7 < 0) {
      local_c4 = 0x101;
      uVar14 = 0x34a7;
      local_bc = (undefined *)0x0;
      local_b8 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      iVar7 = 0;
      local_c0 = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar18 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_64);
    local_64 = (undefined *)0x0;
    if (iVar7 != 0) break;
LAB_000b0e48:
    local_64 = (undefined *)0x0;
    local_64 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a0/*=test_pres_amplitude_loop_cnt*/);
    if (local_64 == (undefined *)0x0) {
      local_c4 = 0xfd;
      uVar14 = 0x3467;
      iVar7 = 0;
      puVar3 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar18 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      local_bc = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      local_b8 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    puVar3 = (undefined *)0x0;
    iVar7 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
    if (iVar7 < 0) {
      local_bc = (undefined *)0x0;
      local_c4 = 0xfd;
      uVar14 = 0x3469;
      local_b8 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      iVar7 = 0;
      puVar18 = (undefined *)0x0;
      puVar6 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      goto LAB_000afb14;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_64);
    local_64 = (undefined *)0x0;
    if (iVar7 == 0) {
LAB_000b125c:
      puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e044/*=cmd_stop*/);
      if (puVar10 == (undefined *)0x0) {
        local_c4 = 0x104;
        uVar14 = 0x34c9;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar18 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar10,DAT_0015e014/*=send*/);
      if (local_54 == (undefined *)0x0) {
        local_c4 = 0x104;
        uVar14 = 0x34cb;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar18 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar10);
      puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
      if (puVar10 == (undefined *)0x0) {
        local_c4 = 0x104;
        uVar14 = 0x34ce;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar18 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      iVar7 = PyList_New(2);
      if (iVar7 == 0) {
        local_c4 = 0x104;
        uVar14 = 0x34d0;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar18 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      **(undefined4 **)(iVar7 + 0xc) = puVar10;
      uVar14 = DAT_0015ccc4;
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
      puVar3 = local_54;
      *(undefined4 *)(*(int *)(iVar7 + 0xc) + 4) = uVar14;
      iVar9 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_54 + 4),&PyMethod_Type);
      if ((iVar9 == 0) || (iVar9 = *(int *)(puVar3 + 0xc), iVar9 == 0)) {
        iVar9 = 0;
        local_64 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar3,iVar7);
      }
      else {
        puVar5 = *(undefined **)(puVar3 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar9);
        FUN_00027a8c/*=Py_INCREF*/(puVar5);
        puVar3 = local_54;
        local_54 = puVar5;
        FUN_00026bb0/*=Py_DECREF*/(puVar3);
        local_64 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_54,iVar9,iVar7);
      }
      FUN_00027104/*=Py_XDECREF*/(iVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar7);
      if (local_64 == (undefined *)0x0) {
        local_bc = local_64;
        local_b8 = local_64;
        local_b0 = local_64;
        local_c0 = local_64;
        local_c4 = 0x104;
        uVar14 = 0x34e5;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar18 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_54);
      local_54 = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(local_64);
      local_64 = (undefined *)0x0;
      local_64 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1b8/*=sen_cout*/);
      if (local_64 == (undefined *)0x0) {
        local_c4 = 0x107;
        uVar14 = 0x34f1;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar18 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      local_54 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,local_64);
      if (local_54 == (undefined *)0x0) {
        local_c4 = 0x107;
        uVar14 = 0x34f3;
        iVar7 = 0;
        puVar3 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar18 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        local_bc = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        puVar6 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        local_b8 = (undefined *)0x0;
        goto LAB_000afb14;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_64);
      puVar3 = local_54;
      local_64 = (undefined *)0x0;
      uVar14 = *(undefined4 *)(local_54 + 4);
      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyList_Type);
      if ((iVar7 == 0) &&
         (iVar7 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyTuple_Type,&__DT_PLTGOT,&PyTuple_Type,&PyTuple_Type),
         iVar7 == 0)) {
        local_64 = (undefined *)PyObject_GetIter(puVar3);
        if (local_64 == (undefined *)0x0) {
          local_c4 = 0x107;
          uVar14 = 0x34fa;
          iVar7 = 0;
          puVar3 = (undefined *)0x0;
          puVar5 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar18 = (undefined *)0x0;
          local_c0 = (undefined *)0x0;
          local_bc = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          puVar6 = (undefined *)0x0;
          puVar11 = (undefined *)0x0;
          local_b8 = (undefined *)0x0;
          goto LAB_000afb14;
        }
        local_9c = *(code **)(*(int *)(local_64 + 4) + 0x70);
        if (local_9c == (code *)0x0) {
          local_c4 = 0x107;
          uVar14 = 0x34fc;
          iVar7 = 0;
          puVar3 = (undefined *)0x0;
          puVar5 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar18 = (undefined *)0x0;
          local_c0 = (undefined *)0x0;
          local_bc = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          puVar6 = (undefined *)0x0;
          puVar11 = (undefined *)0x0;
          local_b8 = (undefined *)0x0;
          goto LAB_000afb14;
        }
        local_c4 = -1;
      }
      else {
        local_64 = puVar3;
        FUN_00027a8c/*=Py_INCREF*/(puVar3);
        local_c4 = 0;
        local_9c = (code *)0x0;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_54);
      local_54 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      puVar18 = (undefined *)0x0;
      goto LAB_000b1470;
    }
  }
  local_64 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc3c,DAT_0015cd5c,0);
  if (local_64 == (undefined *)0x0) {
    local_c4 = 0x102;
    uVar14 = 0x34b2;
    iVar7 = 0;
    puVar3 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_bc = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_64 = (undefined *)0x0;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar18 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_b8 = (undefined *)0x0;
  }
  else {
    uVar14 = 0x34b6;
    FUN_0002cd94(local_64,0,0);
    FUN_00026bb0/*=Py_DECREF*/(local_64);
    local_64 = (undefined *)0x0;
    local_c4 = 0x102;
    local_bc = (undefined *)0x0;
    iVar7 = 0;
    local_b8 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    puVar5 = puVar3;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar18 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
  }
LAB_000afb14:
  FUN_00027104/*=Py_XDECREF*/(iVar7);
  FUN_00027104/*=Py_XDECREF*/(local_54);
  local_54 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar11);
  FUN_00027104/*=Py_XDECREF*/(puVar10);
  FUN_00027104/*=Py_XDECREF*/(local_b8);
  FUN_00027104/*=Py_XDECREF*/(local_bc);
  FUN_00027104/*=Py_XDECREF*/(puVar3);
  FUN_00027104/*=Py_XDECREF*/(local_50);
  local_50 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(local_64);
  local_64 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar5);
  FUN_00027104/*=Py_XDECREF*/(puVar6);
  puVar5 = (undefined *)FUN_00029fdc(*(undefined4 *)(iVar4 + 0x34),PyExc_Exception);
  puVar6 = puVar5;
  puVar10 = puVar5;
  puVar3 = puVar5;
  puVar11 = puVar5;
  if (puVar5 != (undefined *)0x0) {
    FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.cmd_TEST_PRES_AMPLITUDE",uVar14,local_c4,
                 "klippy/extras/prtouch_v3_wrapper.py");
    iVar7 = FUN_00027aa8(iVar4,&local_50,&local_64,&local_54);
    if (iVar7 < 0) {
      uVar14 = 0x371f;
      puVar5 = (undefined *)0x0;
      local_c4 = 0x117;
      puVar6 = puVar5;
      puVar10 = puVar5;
      puVar3 = puVar5;
      puVar11 = puVar5;
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/(local_64);
      puVar11 = local_64;
      puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
      if (puVar10 == (undefined *)0x0) {
        uVar14 = 0x372d;
        puVar6 = (undefined *)0x0;
      }
      else {
        puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar10,DAT_0015d6ac/*=print_msg*/);
        if (puVar6 == (undefined *)0x0) {
          uVar14 = 0x372f;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(puVar10);
          puVar10 = (undefined *)PyDict_New();
          if (puVar10 != (undefined *)0x0) {
            iVar7 = PyDict_SetItem(puVar10,DAT_0015d69c/*=msg*/,DAT_0015ce64/*=ERROR*/);
            if (iVar7 < 0) {
              uVar14 = 0x3734;
LAB_000b4814:
              local_c4 = 0x118;
            }
            else {
              iVar7 = PyDict_SetItem(puVar10,DAT_0015d6a8/*=force*/,&_Py_TrueStruct);
              if (iVar7 < 0) {
                uVar14 = 0x3735;
                goto LAB_000b4814;
              }
              iVar7 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar6,DAT_0015cd54,puVar10);
              if (iVar7 == 0) {
                uVar14 = 0x3736;
                goto LAB_000b47e4;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar6);
              FUN_00026bb0/*=Py_DECREF*/(puVar10);
              FUN_00026bb0/*=Py_DECREF*/(iVar7);
              puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e044/*=cmd_stop*/);
              if (puVar10 == (undefined *)0x0) {
                uVar14 = 0x3743;
                puVar6 = (undefined *)0x0;
LAB_000b4848:
                puVar5 = (undefined *)0x0;
                local_c4 = 0x119;
                puVar3 = puVar5;
                goto LAB_000b4744;
              }
              puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar10,DAT_0015e014/*=send*/);
              if (puVar6 == (undefined *)0x0) {
                uVar14 = 0x3745;
                goto LAB_000b4848;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar10);
              puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
              if (puVar10 == (undefined *)0x0) {
                uVar14 = 0x3748;
                goto LAB_000b4848;
              }
              iVar7 = PyList_New(2);
              if (iVar7 == 0) {
                uVar14 = 0x374a;
                goto LAB_000b4848;
              }
              **(undefined4 **)(iVar7 + 0xc) = puVar10;
              uVar14 = DAT_0015ccc4;
              FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
              *(undefined4 *)(*(int *)(iVar7 + 0xc) + 4) = uVar14;
              iVar9 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar6 + 4),&PyMethod_Type);
              if ((iVar9 == 0) || (iVar9 = *(int *)(puVar6 + 0xc), iVar9 == 0)) {
                iVar9 = 0;
                iVar17 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar6,iVar7);
              }
              else {
                puVar3 = *(undefined **)(puVar6 + 8);
                FUN_00027a8c/*=Py_INCREF*/(iVar9);
                FUN_00027a8c/*=Py_INCREF*/(puVar3);
                FUN_00026bb0/*=Py_DECREF*/(puVar6);
                iVar17 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar9,iVar7);
                puVar6 = puVar3;
              }
              FUN_00027104/*=Py_XDECREF*/(iVar9);
              FUN_00026bb0/*=Py_DECREF*/(iVar7);
              if (iVar17 == 0) {
                uVar14 = 0x375f;
                puVar10 = (undefined *)0x0;
                goto LAB_000b4848;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar6);
              FUN_00026bb0/*=Py_DECREF*/(iVar17);
              puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
              if (puVar5 == (undefined *)0x0) {
                uVar14 = 0x376b;
                puVar6 = (undefined *)0x0;
LAB_000b489c:
                local_c4 = 0x11a;
                puVar10 = puVar6;
                puVar3 = puVar6;
                goto LAB_000b4744;
              }
              puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015dae0/*=prtouch_state*/);
              if (puVar6 == (undefined *)0x0) {
                uVar14 = 0x376d;
                goto LAB_000b489c;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar5);
              iVar7 = PyObject_SetItem(puVar6,DAT_0015e94c/*=pres_state*/,&_Py_FalseStruct);
              if (-1 < iVar7) {
                FUN_00026bb0/*=Py_DECREF*/(puVar6);
                puVar6 = (undefined *)PyList_New(0);
                if (puVar6 == (undefined *)0x0) {
                  uVar14 = 0x377a;
                  puVar5 = (undefined *)0x0;
                  puVar3 = (undefined *)0x0;
                }
                else {
                  puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a8/*=test_pres_amplitude_cnt*/);
                  if (puVar5 == (undefined *)0x0) {
                    uVar14 = 0x377c;
                    puVar3 = (undefined *)0x0;
                  }
                  else {
                    puVar3 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,puVar5);
                    if (puVar3 == (undefined *)0x0) {
                      uVar14 = 0x377e;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(puVar5);
                      uVar14 = *(undefined4 *)(puVar3 + 4);
                      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyList_Type);
                      if ((iVar7 != 0) || (iVar7 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyTuple_Type), iVar7 != 0))
                      {
                        pcVar15 = (code *)0x0;
                        iVar7 = 0;
                        FUN_00027a8c/*=Py_INCREF*/(puVar3);
                        puVar5 = puVar3;
LAB_000afe90:
                        FUN_00026bb0/*=Py_DECREF*/(puVar3);
LAB_000afea0:
                        if (pcVar15 == (code *)0x0) {
                          iVar9 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyList_Type);
                          if (iVar9 == 0) {
                            if (*(int *)(puVar5 + 8) <= iVar7) goto LAB_000b42ec;
                            puVar3 = *(undefined **)(puVar5 + iVar7 * 4 + 0xc);
                          }
                          else {
                            if (*(int *)(puVar5 + 8) <= iVar7) goto LAB_000b42ec;
                            puVar3 = *(undefined **)(*(int *)(puVar5 + 0xc) + iVar7 * 4);
                          }
                          iVar7 = iVar7 + 1;
                          FUN_00027a8c/*=Py_INCREF*/(puVar3);
                        }
                        else {
                          puVar3 = (undefined *)(*pcVar15)(puVar5);
                          if (puVar3 == (undefined *)0x0) {
                            iVar7 = PyErr_Occurred();
                            if (iVar7 == 0) goto LAB_000b42ec;
                            iVar7 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar7,PyExc_StopIteration);
                            if (iVar7 == 0) {
                              uVar14 = 0x37a3;
                              puVar3 = (undefined *)0x0;
                              goto LAB_000b48dc;
                            }
                            PyErr_Clear();
LAB_000b42ec:
                            FUN_00026bb0/*=Py_DECREF*/(puVar5);
                            puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                            if (puVar5 == (undefined *)0x0) {
                              uVar14 = 0x37ae;
                              puVar3 = (undefined *)0x0;
                              goto LAB_000b48dc;
                            }
                            puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015dae0/*=prtouch_state*/);
                            if (puVar3 == (undefined *)0x0) {
                              uVar14 = 0x37b0;
                              goto LAB_000b48dc;
                            }
                            FUN_00026bb0/*=Py_DECREF*/(puVar5);
                            iVar7 = PyObject_SetItem(puVar3,DAT_0015e198/*=pres_data*/,puVar6);
                            if (iVar7 < 0) {
                              puVar5 = (undefined *)0x0;
                              local_c4 = 0x11b;
                              uVar14 = 0x37b3;
                              puVar10 = puVar5;
                              goto LAB_000b4744;
                            }
                            FUN_00026bb0/*=Py_DECREF*/(puVar3);
                            FUN_00026bb0/*=Py_DECREF*/(puVar6);
                            puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
                            if (puVar3 == (undefined *)0x0) {
                              uVar14 = 0x37be;
                              puVar5 = (undefined *)0x0;
                            }
                            else {
                              puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015d688/*=run_script_from_command*/);
                              if (puVar5 == (undefined *)0x0) {
                                uVar14 = 0x37c0;
                              }
                              else {
                                FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
                                if ((iVar7 == 0) || (iVar7 = *(int *)(puVar5 + 0xc), iVar7 == 0)) {
                                  iVar7 = 0;
                                  iVar9 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar5,DAT_0015e63c/*=M104 S0*/);
                                }
                                else {
                                  puVar3 = *(undefined **)(puVar5 + 8);
                                  FUN_00027a8c/*=Py_INCREF*/(iVar7);
                                  FUN_00027a8c/*=Py_INCREF*/(puVar3);
                                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                  iVar9 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar7,DAT_0015e63c/*=M104 S0*/);
                                  puVar5 = puVar3;
                                }
                                FUN_00027104/*=Py_XDECREF*/(iVar7);
                                if (iVar9 != 0) {
                                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                  FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                  puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                                  if (puVar5 == (undefined *)0x0) {
                                    uVar14 = 0x37db;
                                    puVar3 = (undefined *)0x0;
                                  }
                                  else {
                                    puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015d618/*=disturb_ctl*/);
                                    if (puVar3 == (undefined *)0x0) {
                                      uVar14 = 0x37dd;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar3 + 4),
                                                           &PyMethod_Type);
                                      if ((iVar7 == 0) ||
                                         (iVar7 = *(int *)(puVar3 + 0xc), iVar7 == 0)) {
                                        iVar7 = 0;
                                        iVar9 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar3,&_Py_FalseStruct);
                                      }
                                      else {
                                        puVar5 = *(undefined **)(puVar3 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/(iVar7);
                                        FUN_00027a8c/*=Py_INCREF*/(puVar5);
                                        FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                        iVar9 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar5,iVar7,&_Py_FalseStruct);
                                        puVar3 = puVar5;
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(iVar7);
                                      if (iVar9 != 0) {
                                        FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                        FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                        puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a4/*=test_pres_amplitude_file*/);
                                        if (puVar3 == (undefined *)0x0) {
                                          uVar14 = 0x37f8;
                                          local_c4 = 0x11e;
                                          puVar5 = (undefined *)0x0;
                                          puVar6 = (undefined *)0x0;
                                          puVar10 = (undefined *)0x0;
                                          puVar3 = (undefined *)0x0;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/();
                                          if (puVar3 == &_Py_NoneStruct) {
LAB_000b4578:
                                            if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015eaf4 &&
                                                *(int *)(DAT_0015da8c + 0x10) == DAT_0015eaf0) {
                                              if (DAT_0015eaf8 == (undefined *)0x0) {
                                                puVar5 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                                              }
                                              else {
                                                FUN_00027a8c/*=Py_INCREF*/();
                                                puVar5 = DAT_0015eaf8;
                                              }
                                            }
                                            else {
                                              puVar5 = (undefined *)
                                                       FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015eaf0,
                                                                    &DAT_0015eaf8);
                                            }
                                            if (puVar5 == (undefined *)0x0) {
                                              uVar14 = 0x382c;
                                              puVar3 = (undefined *)0x0;
                                            }
                                            else {
                                              puVar3 = (undefined *)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015eafc/*=error*/);
                                              if (puVar3 == (undefined *)0x0) {
                                                uVar14 = 0x382e;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar3 + 4),
                                                                     &PyMethod_Type);
                                                if ((iVar7 == 0) ||
                                                   (iVar7 = *(int *)(puVar3 + 0xc), iVar7 == 0)) {
                                                  iVar7 = 0;
                                                  iVar9 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar3,puVar11);
                                                }
                                                else {
                                                  puVar5 = *(undefined **)(puVar3 + 8);
                                                  FUN_00027a8c/*=Py_INCREF*/(iVar7);
                                                  FUN_00027a8c/*=Py_INCREF*/(puVar5);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                                  iVar9 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar5,iVar7,puVar11);
                                                  puVar3 = puVar5;
                                                }
                                                FUN_00027104/*=Py_XDECREF*/(iVar7);
                                                if (iVar9 != 0) {
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                                  FUN_00027104/*=Py_XDECREF*/(local_50);
                                                  local_50 = (undefined *)0x0;
                                                  FUN_00027104/*=Py_XDECREF*/(local_64);
                                                  local_64 = (undefined *)0x0;
                                                  FUN_00027104/*=Py_XDECREF*/(local_54);
                                                  local_54 = (undefined *)0x0;
                                                  FUN_0002a784(*(undefined4 *)(iVar4 + 0x50),
                                                               local_60,local_5c,local_58);
LAB_000b1d44:
                                                  puVar3 = &_Py_NoneStruct;
                                                  FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                                  goto LAB_000b1d64;
                                                }
                                                uVar14 = 0x383d;
                                                puVar5 = (undefined *)0x0;
                                              }
                                            }
                                            local_c4 = 0x120;
                                            puVar6 = (undefined *)0x0;
                                            puVar10 = (undefined *)0x0;
                                          }
                                          else {
                                            puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1a4/*=test_pres_amplitude_file*/)
                                            ;
                                            if (puVar3 == (undefined *)0x0) {
                                              uVar14 = 0x3806;
                                              puVar5 = (undefined *)0x0;
                                            }
                                            else {
                                              puVar5 = (undefined *)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015dac8/*=close*/);
                                              if (puVar5 == (undefined *)0x0) {
                                                uVar14 = 0x3808;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                                iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),
                                                                     &PyMethod_Type);
                                                if ((iVar7 == 0) ||
                                                   (iVar7 = *(int *)(puVar5 + 0xc), iVar7 == 0)) {
                                                  iVar7 = 0;
                                                  iVar9 = FUN_0004adcc(puVar5);
                                                }
                                                else {
                                                  puVar3 = *(undefined **)(puVar5 + 8);
                                                  FUN_00027a8c/*=Py_INCREF*/(iVar7);
                                                  FUN_00027a8c/*=Py_INCREF*/(puVar3);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                                  iVar9 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar3,iVar7);
                                                  puVar5 = puVar3;
                                                }
                                                FUN_00027104/*=Py_XDECREF*/(iVar7);
                                                if (iVar9 != 0) {
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                                  goto LAB_000b4578;
                                                }
                                                uVar14 = 0x3817;
                                                puVar3 = (undefined *)0x0;
                                              }
                                            }
                                            local_c4 = 0x11f;
                                            puVar6 = (undefined *)0x0;
                                            puVar10 = (undefined *)0x0;
                                          }
                                        }
                                        goto LAB_000b4744;
                                      }
                                      uVar14 = 0x37ec;
                                      puVar5 = (undefined *)0x0;
                                    }
                                  }
                                  local_c4 = 0x11d;
                                  puVar6 = (undefined *)0x0;
                                  puVar10 = (undefined *)0x0;
                                  goto LAB_000b4744;
                                }
                                uVar14 = 0x37cf;
                                puVar3 = (undefined *)0x0;
                              }
                            }
                            local_c4 = 0x11c;
                            puVar6 = (undefined *)0x0;
                            puVar10 = (undefined *)0x0;
                            goto LAB_000b4744;
                          }
                        }
                        FUN_00027104/*=Py_XDECREF*/(local_a0);
                        iVar9 = FUN_00027f04(puVar6,DAT_0015cc98);
                        local_a0 = puVar3;
                        if (iVar9 != 0) goto code_r0x000aff0c;
                        goto LAB_000afea0;
                      }
                      puVar5 = (undefined *)PyObject_GetIter(puVar3);
                      if (puVar5 == (undefined *)0x0) {
                        uVar14 = 0x3785;
                      }
                      else {
                        pcVar15 = *(code **)(*(int *)(puVar5 + 4) + 0x70);
                        if (pcVar15 != (code *)0x0) {
                          iVar7 = -1;
                          goto LAB_000afe90;
                        }
                        uVar14 = 0x3787;
                      }
                    }
                  }
                }
LAB_000b48dc:
                local_c4 = 0x11b;
                puVar10 = (undefined *)0x0;
                goto LAB_000b4744;
              }
              puVar10 = (undefined *)0x0;
              local_c4 = 0x11a;
              uVar14 = 0x3770;
            }
            puVar5 = (undefined *)0x0;
            puVar3 = puVar5;
            goto LAB_000b4744;
          }
          uVar14 = 0x3732;
        }
      }
LAB_000b47e4:
      puVar5 = (undefined *)0x0;
      local_c4 = 0x118;
      puVar3 = puVar5;
    }
  }
LAB_000b4744:
  FUN_0002a784(*(undefined4 *)(iVar4 + 0x50),local_60,local_5c,local_58);
LAB_000b4758:
  FUN_00027104/*=Py_XDECREF*/(puVar3);
  FUN_00027104/*=Py_XDECREF*/(local_64);
  puVar3 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar5);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00027104/*=Py_XDECREF*/(puVar10);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00027104/*=Py_XDECREF*/(puVar6);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00027104/*=Py_XDECREF*/(local_50);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.cmd_TEST_PRES_AMPLITUDE",uVar14,local_c4,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_000b1d64:
  FUN_00027104/*=Py_XDECREF*/(local_ac);
  FUN_00027104/*=Py_XDECREF*/(local_b4);
  FUN_00027104/*=Py_XDECREF*/(puVar16);
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  FUN_00027104/*=Py_XDECREF*/(puVar18);
  FUN_00027104/*=Py_XDECREF*/(local_c0);
  FUN_00027104/*=Py_XDECREF*/(puVar11);
  FUN_00027104/*=Py_XDECREF*/(local_b0);
  return puVar3;
}

