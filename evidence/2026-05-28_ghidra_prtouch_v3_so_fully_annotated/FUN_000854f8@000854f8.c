/* FUN_000854f8 @ 000854f8 */

undefined * FUN_000854f8(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined *puVar2;
  int iVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  undefined4 *puVar15;
  undefined *puVar16;
  code *pcVar17;
  int iVar18;
  undefined4 uVar19;
  int iVar20;
  undefined *local_c0;
  undefined *local_bc;
  undefined4 local_b8;
  int local_b4;
  undefined *local_b0;
  undefined *local_ac;
  undefined *local_a8;
  int local_a4;
  undefined *local_a0;
  undefined *local_9c;
  undefined *local_98;
  undefined *local_94;
  int local_90;
  int local_8c;
  undefined *local_88;
  undefined4 local_84;
  int local_7c;
  int local_78;
  int local_74;
  code *local_70;
  code *local_68;
  code *local_64;
  undefined *local_34 [4];
  
  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cea8/*=enable_accu_g28*/);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc3e7;
    local_b8 = 0x529;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_b4 = 0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a8 = (undefined *)0x0;
    local_a4 = 0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = 0;
    local_8c = 0;
    local_88 = (undefined *)0x0;
    local_84 = 0;
    local_7c = 0;
  }
  else {
    iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
    if (iVar3 < 0) {
      local_bc = (undefined *)0xc3e9;
      local_b8 = 0x529;
      puVar16 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_a4 = 0;
      puVar12 = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_a8 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      local_8c = 0;
      local_90 = 0;
      local_84 = 0;
      local_94 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_b4 = 0;
      local_7c = 0;
      local_a0 = (undefined *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(puVar2);
      if (iVar3 == 0) {
        FUN_00027104/*=Py_XDECREF*/(0);
        puVar2 = DAT_0015cc98;
        FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
        local_b4 = 0;
        local_ac = (undefined *)0x0;
        local_a8 = (undefined *)0x0;
        local_a4 = 0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = 0;
        local_8c = 0;
        local_88 = (undefined *)0x0;
        local_84 = 0;
        local_7c = 0;
        goto LAB_00085590;
      }
      local_a0 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e798/*=pos_home*/);
      puVar2 = local_a0;
      if (local_a0 == (undefined *)0x0) {
        local_bc = (undefined *)0xc40a;
        local_b8 = 0x52b;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        local_b4 = 0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (undefined *)0x0;
        local_a4 = 0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = 0;
        local_8c = 0;
        local_88 = (undefined *)0x0;
        local_84 = 0;
        local_7c = 0;
      }
      else {
        local_7c = PyList_New(0);
        if (local_7c == 0) {
          local_bc = (undefined *)0xc40c;
          local_b8 = 0x52b;
          puVar4 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar11 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar5 = (undefined *)0x0;
          local_c0 = (undefined *)0x0;
          local_b4 = 0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a8 = (undefined *)0x0;
          local_a4 = 0;
          local_9c = (undefined *)0x0;
          local_98 = (undefined *)0x0;
          local_94 = (undefined *)0x0;
          local_90 = 0;
          local_8c = 0;
          local_88 = (undefined *)0x0;
          local_84 = 0;
          local_a0 = (undefined *)0x0;
        }
        else {
          puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
          if (puVar2 == (undefined *)0x0) {
            local_bc = (undefined *)0xc41a;
            local_b8 = 0x52c;
            puVar4 = (undefined *)0x0;
            puVar16 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            puVar11 = (undefined *)0x0;
            puVar12 = (undefined *)0x0;
            puVar5 = (undefined *)0x0;
            local_c0 = (undefined *)0x0;
            local_b4 = 0;
            local_b0 = (undefined *)0x0;
            local_ac = (undefined *)0x0;
            local_a8 = (undefined *)0x0;
            local_a4 = 0;
            local_9c = (undefined *)0x0;
            local_98 = (undefined *)0x0;
            local_94 = (undefined *)0x0;
            local_90 = 0;
            local_8c = 0;
            local_88 = (undefined *)0x0;
            local_84 = 0;
          }
          else {
            local_b0 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
            if (local_b0 == (undefined *)0x0) {
              local_bc = (undefined *)0xc41c;
              local_b8 = 0x52c;
              puVar4 = (undefined *)0x0;
              puVar16 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              puVar10 = (undefined *)0x0;
              puVar11 = (undefined *)0x0;
              puVar12 = (undefined *)0x0;
              puVar5 = (undefined *)0x0;
              local_c0 = (undefined *)0x0;
              local_b4 = 0;
              local_ac = (undefined *)0x0;
              local_a8 = (undefined *)0x0;
              local_a4 = 0;
              local_9c = (undefined *)0x0;
              local_98 = (undefined *)0x0;
              local_94 = (undefined *)0x0;
              local_90 = 0;
              local_8c = 0;
              local_88 = (undefined *)0x0;
              local_84 = 0;
            }
            else {
              puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_b0,DAT_0015e3ec/*=get_position*/);
              if (puVar4 == (undefined *)0x0) {
                local_bc = (undefined *)0xc41e;
                local_b8 = 0x52c;
                puVar16 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                puVar10 = (undefined *)0x0;
                puVar11 = (undefined *)0x0;
                puVar12 = (undefined *)0x0;
                puVar5 = (undefined *)0x0;
                local_c0 = (undefined *)0x0;
                local_b4 = 0;
                local_ac = (undefined *)0x0;
                local_a8 = (undefined *)0x0;
                local_a4 = 0;
                local_9c = (undefined *)0x0;
                local_98 = (undefined *)0x0;
                local_94 = (undefined *)0x0;
                local_90 = 0;
                local_8c = 0;
                local_88 = (undefined *)0x0;
                local_84 = 0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(local_b0);
                iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyMethod_Type);
                if ((iVar3 == 0) || (iVar3 = *(int *)(puVar4 + 0xc), iVar3 == 0)) {
                  iVar3 = 0;
                  puVar5 = (undefined *)FUN_0004adcc(puVar4);
                }
                else {
                  puVar16 = *(undefined **)(puVar4 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar3);
                  FUN_00027a8c/*=Py_INCREF*/(puVar16);
                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                  puVar5 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar16,iVar3);
                  puVar4 = puVar16;
                }
                FUN_00027104/*=Py_XDECREF*/(iVar3);
                if (puVar5 == (undefined *)0x0) {
                  local_bc = (undefined *)0xc42d;
                  local_b8 = 0x52c;
                  puVar16 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  puVar11 = (undefined *)0x0;
                  puVar12 = (undefined *)0x0;
                  local_c0 = (undefined *)0x0;
                  local_b4 = 0;
                  local_b0 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a8 = (undefined *)0x0;
                  local_a4 = 0;
                  local_9c = (undefined *)0x0;
                  local_98 = (undefined *)0x0;
                  local_94 = (undefined *)0x0;
                  local_90 = 0;
                  local_8c = 0;
                  local_88 = (undefined *)0x0;
                  local_84 = 0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                  puVar4 = (undefined *)FUN_0002a7b4(puVar5,0,2,0,0,&DAT_0015d0b8,0,1);
                  if (puVar4 == (undefined *)0x0) {
                    local_bc = (undefined *)0xc430;
                    local_b8 = 0x52c;
                    puVar16 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    puVar10 = (undefined *)0x0;
                    puVar11 = (undefined *)0x0;
                    puVar12 = (undefined *)0x0;
                    local_c0 = (undefined *)0x0;
                    local_b4 = 0;
                    local_b0 = (undefined *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a8 = (undefined *)0x0;
                    local_a4 = 0;
                    local_9c = (undefined *)0x0;
                    local_98 = (undefined *)0x0;
                    local_94 = (undefined *)0x0;
                    local_90 = 0;
                    local_8c = 0;
                    local_88 = (undefined *)0x0;
                    local_84 = 0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(puVar5);
                    puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
                    if (puVar5 == (undefined *)0x0) {
                      local_bc = (undefined *)0xc433;
                      local_b8 = 0x52c;
                      puVar16 = (undefined *)0x0;
                      puVar7 = (undefined *)0x0;
                      puVar10 = (undefined *)0x0;
                      puVar11 = (undefined *)0x0;
                      puVar12 = (undefined *)0x0;
                      local_c0 = (undefined *)0x0;
                      local_b4 = 0;
                      local_b0 = (undefined *)0x0;
                      local_ac = (undefined *)0x0;
                      local_a8 = (undefined *)0x0;
                      local_a4 = 0;
                      local_9c = (undefined *)0x0;
                      local_98 = (undefined *)0x0;
                      local_94 = (undefined *)0x0;
                      local_90 = 0;
                      local_8c = 0;
                      local_88 = (undefined *)0x0;
                      local_84 = 0;
                    }
                    else {
                      local_b0 = (undefined *)PyList_New(1);
                      if (local_b0 == (undefined *)0x0) {
                        local_bc = (undefined *)0xc435;
                        local_b8 = 0x52c;
                        puVar16 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        puVar11 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        local_c0 = (undefined *)0x0;
                        local_b4 = 0;
                        local_ac = (undefined *)0x0;
                        local_a8 = (undefined *)0x0;
                        local_a4 = 0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_90 = 0;
                        local_8c = 0;
                        local_88 = (undefined *)0x0;
                        local_84 = 0;
                      }
                      else {
                        **(undefined4 **)(local_b0 + 0xc) = puVar5;
                        puVar5 = (undefined *)PyNumber_Add(puVar4,local_b0);
                        if (puVar5 == (undefined *)0x0) {
                          local_bc = (undefined *)0xc43a;
                          local_b8 = 0x52c;
                          puVar16 = (undefined *)0x0;
                          puVar7 = (undefined *)0x0;
                          puVar10 = (undefined *)0x0;
                          puVar11 = (undefined *)0x0;
                          puVar12 = (undefined *)0x0;
                          local_c0 = (undefined *)0x0;
                          local_b4 = 0;
                          local_ac = (undefined *)0x0;
                          local_a8 = (undefined *)0x0;
                          local_a4 = 0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          local_90 = 0;
                          local_8c = 0;
                          local_88 = (undefined *)0x0;
                          local_84 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(puVar4);
                          FUN_00026bb0/*=Py_DECREF*/(local_b0);
                          local_b0 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
                          if (local_b0 == (undefined *)0x0) {
                            local_bc = (undefined *)0xc43e;
                            local_b8 = 0x52c;
                            puVar4 = (undefined *)0x0;
                            puVar16 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            puVar10 = (undefined *)0x0;
                            puVar11 = (undefined *)0x0;
                            puVar12 = (undefined *)0x0;
                            local_c0 = (undefined *)0x0;
                            local_b4 = 0;
                            local_ac = (undefined *)0x0;
                            local_a8 = (undefined *)0x0;
                            local_a4 = 0;
                            local_9c = (undefined *)0x0;
                            local_98 = (undefined *)0x0;
                            local_94 = (undefined *)0x0;
                            local_90 = 0;
                            local_8c = 0;
                            local_88 = (undefined *)0x0;
                            local_84 = 0;
                          }
                          else {
                            puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_b0,DAT_0015cd60/*=speed*/);
                            if (puVar4 == (undefined *)0x0) {
                              local_bc = (undefined *)0xc440;
                              local_b8 = 0x52c;
                              puVar16 = (undefined *)0x0;
                              puVar7 = (undefined *)0x0;
                              puVar10 = (undefined *)0x0;
                              puVar11 = (undefined *)0x0;
                              puVar12 = (undefined *)0x0;
                              local_c0 = (undefined *)0x0;
                              local_b4 = 0;
                              local_ac = (undefined *)0x0;
                              local_a8 = (undefined *)0x0;
                              local_a4 = 0;
                              local_9c = (undefined *)0x0;
                              local_98 = (undefined *)0x0;
                              local_94 = (undefined *)0x0;
                              local_90 = 0;
                              local_8c = 0;
                              local_88 = (undefined *)0x0;
                              local_84 = 0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(local_b0);
                              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar2 + 4),&PyMethod_Type);
                              puVar16 = puVar2;
                              if (iVar3 == 0) {
                                iVar3 = 0;
                                local_b0 = (undefined *)0x0;
                              }
                              else {
                                local_b0 = *(undefined **)(puVar2 + 0xc);
                                if (local_b0 == (undefined *)0x0) {
                                  iVar3 = 0;
                                }
                                else {
                                  puVar16 = *(undefined **)(puVar2 + 8);
                                  FUN_00027a8c/*=Py_INCREF*/(local_b0);
                                  FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                  iVar3 = 1;
                                  FUN_00026bb0/*=Py_DECREF*/(puVar2);
                                }
                              }
                              iVar18 = iVar3 + 2;
                              uVar19 = *(undefined4 *)(puVar16 + 4);
                              iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyFunction_Type);
                              puVar2 = puVar16;
                              if (iVar6 == 0) {
                                iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyCFunction_Type);
                                if (((iVar6 == 0) &&
                                    (iVar6 = PyType_IsSubtype(uVar19,&PyCFunction_Type), iVar6 == 0)
                                    ) || ((*(uint *)(*(int *)(puVar16 + 8) + 8) & 0xffffff8d) !=
                                          0x80)) {
                                  local_c0 = (undefined *)PyTuple_New(iVar18);
                                  if (local_c0 == (undefined *)0x0) {
                                    local_bc = (undefined *)0xc464;
                                    local_b8 = 0x52c;
                                    puVar16 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    puVar10 = (undefined *)0x0;
                                    puVar11 = (undefined *)0x0;
                                    puVar12 = (undefined *)0x0;
                                    local_b4 = 0;
                                    local_ac = (undefined *)0x0;
                                    local_a8 = (undefined *)0x0;
                                    local_a4 = 0;
                                    local_9c = (undefined *)0x0;
                                    local_98 = (undefined *)0x0;
                                    local_94 = (undefined *)0x0;
                                    local_90 = 0;
                                    local_8c = 0;
                                    local_88 = (undefined *)0x0;
                                    local_84 = 0;
                                  }
                                  else {
                                    if (local_b0 != (undefined *)0x0) {
                                      *(undefined **)(local_c0 + 0xc) = local_b0;
                                    }
                                    *(undefined **)(local_c0 + iVar3 * 4 + 0xc) = puVar5;
                                    *(undefined **)(local_c0 + iVar3 * 4 + 0x10) = puVar4;
                                    local_b4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar16,local_c0,0);
                                    if (local_b4 != 0) goto LAB_00085a9c;
                                    local_bc = (undefined *)0xc46f;
                                    local_b8 = 0x52c;
                                    puVar4 = (undefined *)0x0;
                                    puVar16 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    puVar10 = (undefined *)0x0;
                                    puVar11 = (undefined *)0x0;
                                    puVar12 = (undefined *)0x0;
                                    puVar5 = (undefined *)0x0;
                                    local_b4 = 0;
                                    local_b0 = (undefined *)0x0;
                                    local_ac = (undefined *)0x0;
                                    local_a8 = (undefined *)0x0;
                                    local_a4 = 0;
                                    local_9c = (undefined *)0x0;
                                    local_98 = (undefined *)0x0;
                                    local_94 = (undefined *)0x0;
                                    local_90 = 0;
                                    local_8c = 0;
                                    local_88 = (undefined *)0x0;
                                    local_84 = 0;
                                  }
                                }
                                else {
                                  local_34[0] = puVar5;
                                  local_34[1] = puVar4;
                                  local_b4 = FUN_000260b8(puVar16,local_34 + -iVar3,iVar18);
                                  if (local_b4 != 0) goto LAB_00085a88;
                                  local_bc = (undefined *)0xc45c;
                                  local_b8 = 0x52c;
                                  puVar16 = (undefined *)0x0;
                                  puVar7 = (undefined *)0x0;
                                  puVar10 = (undefined *)0x0;
                                  puVar11 = (undefined *)0x0;
                                  puVar12 = (undefined *)0x0;
                                  local_c0 = (undefined *)0x0;
                                  local_b4 = 0;
                                  local_ac = (undefined *)0x0;
                                  local_a8 = (undefined *)0x0;
                                  local_a4 = 0;
                                  local_9c = (undefined *)0x0;
                                  local_98 = (undefined *)0x0;
                                  local_94 = (undefined *)0x0;
                                  local_90 = 0;
                                  local_8c = 0;
                                  local_88 = (undefined *)0x0;
                                  local_84 = 0;
                                }
                              }
                              else {
                                local_34[0] = puVar5;
                                local_34[1] = puVar4;
                                local_b4 = FUN_0002e684(puVar16,local_34 + -iVar3,iVar18);
                                if (local_b4 == 0) {
                                  local_bc = (undefined *)0xc452;
                                  local_b8 = 0x52c;
                                  puVar16 = (undefined *)0x0;
                                  local_b4 = 0;
                                  local_a8 = (undefined *)0x0;
                                  local_98 = (undefined *)0x0;
                                  local_90 = 0;
                                  local_84 = 0;
                                  puVar7 = (undefined *)0x0;
                                  puVar10 = (undefined *)0x0;
                                  puVar11 = (undefined *)0x0;
                                  puVar12 = (undefined *)0x0;
                                  local_c0 = (undefined *)0x0;
                                  local_ac = (undefined *)0x0;
                                  local_a4 = 0;
                                  local_9c = (undefined *)0x0;
                                  local_94 = (undefined *)0x0;
                                  local_8c = 0;
                                  local_88 = (undefined *)0x0;
                                }
                                else {
LAB_00085a88:
                                  FUN_00027104/*=Py_XDECREF*/(local_b0);
                                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                  local_c0 = puVar4;
LAB_00085a9c:
                                  FUN_00026bb0/*=Py_DECREF*/(local_c0);
                                  FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                  FUN_00026bb0/*=Py_DECREF*/(local_b4);
                                  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
                                  if (puVar2 == (undefined *)0x0) {
                                    local_bc = (undefined *)0xc47d;
                                    local_b8 = 0x52d;
                                    puVar4 = (undefined *)0x0;
                                    puVar16 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    puVar10 = (undefined *)0x0;
                                    puVar11 = (undefined *)0x0;
                                    puVar12 = (undefined *)0x0;
                                    puVar5 = (undefined *)0x0;
                                    local_c0 = (undefined *)0x0;
                                    local_b4 = 0;
                                    local_b0 = (undefined *)0x0;
                                    local_ac = (undefined *)0x0;
                                    local_a8 = (undefined *)0x0;
                                    local_a4 = 0;
                                    local_9c = (undefined *)0x0;
                                    local_98 = (undefined *)0x0;
                                    local_94 = (undefined *)0x0;
                                    local_90 = 0;
                                    local_8c = 0;
                                    local_88 = (undefined *)0x0;
                                    local_84 = 0;
                                  }
                                  else {
                                    local_c0 = (undefined *)
                                               FUN_0002a7b4(local_a0,0,2,0,0,&DAT_0015d0b8,0,1);
                                    if (local_c0 == (undefined *)0x0) {
                                      local_bc = (undefined *)0xc47f;
                                      local_b8 = 0x52d;
                                      puVar4 = (undefined *)0x0;
                                      puVar16 = (undefined *)0x0;
                                      puVar7 = (undefined *)0x0;
                                      puVar10 = (undefined *)0x0;
                                      puVar11 = (undefined *)0x0;
                                      puVar12 = (undefined *)0x0;
                                      puVar5 = (undefined *)0x0;
                                      local_b4 = 0;
                                      local_b0 = (undefined *)0x0;
                                      local_ac = (undefined *)0x0;
                                      local_a8 = (undefined *)0x0;
                                      local_a4 = 0;
                                      local_9c = (undefined *)0x0;
                                      local_98 = (undefined *)0x0;
                                      local_94 = (undefined *)0x0;
                                      local_90 = 0;
                                      local_8c = 0;
                                      local_88 = (undefined *)0x0;
                                      local_84 = 0;
                                    }
                                    else {
                                      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
                                      if (puVar4 == (undefined *)0x0) {
                                        local_bc = (undefined *)0xc481;
                                        local_b8 = 0x52d;
                                        puVar16 = (undefined *)0x0;
                                        puVar7 = (undefined *)0x0;
                                        puVar10 = (undefined *)0x0;
                                        puVar11 = (undefined *)0x0;
                                        puVar12 = (undefined *)0x0;
                                        puVar5 = (undefined *)0x0;
                                        local_b4 = 0;
                                        local_b0 = (undefined *)0x0;
                                        local_ac = (undefined *)0x0;
                                        local_a8 = (undefined *)0x0;
                                        local_a4 = 0;
                                        local_9c = (undefined *)0x0;
                                        local_98 = (undefined *)0x0;
                                        local_94 = (undefined *)0x0;
                                        local_90 = 0;
                                        local_8c = 0;
                                        local_88 = (undefined *)0x0;
                                        local_84 = 0;
                                      }
                                      else {
                                        puVar5 = (undefined *)PyList_New(1);
                                        if (puVar5 == (undefined *)0x0) {
                                          local_bc = (undefined *)0xc483;
                                          local_b8 = 0x52d;
                                          puVar16 = (undefined *)0x0;
                                          puVar7 = (undefined *)0x0;
                                          puVar10 = (undefined *)0x0;
                                          puVar11 = (undefined *)0x0;
                                          puVar12 = (undefined *)0x0;
                                          local_b4 = 0;
                                          local_b0 = (undefined *)0x0;
                                          local_ac = (undefined *)0x0;
                                          local_a8 = (undefined *)0x0;
                                          local_a4 = 0;
                                          local_9c = (undefined *)0x0;
                                          local_98 = (undefined *)0x0;
                                          local_94 = (undefined *)0x0;
                                          local_90 = 0;
                                          local_8c = 0;
                                          local_88 = (undefined *)0x0;
                                          local_84 = 0;
                                        }
                                        else {
                                          **(undefined4 **)(puVar5 + 0xc) = puVar4;
                                          puVar4 = (undefined *)PyNumber_Add(local_c0,puVar5);
                                          if (puVar4 == (undefined *)0x0) {
                                            local_bc = (undefined *)0xc488;
                                            local_b8 = 0x52d;
                                            puVar16 = (undefined *)0x0;
                                            puVar7 = (undefined *)0x0;
                                            puVar10 = (undefined *)0x0;
                                            puVar11 = (undefined *)0x0;
                                            puVar12 = (undefined *)0x0;
                                            local_b4 = 0;
                                            local_b0 = (undefined *)0x0;
                                            local_ac = (undefined *)0x0;
                                            local_a8 = (undefined *)0x0;
                                            local_a4 = 0;
                                            local_9c = (undefined *)0x0;
                                            local_98 = (undefined *)0x0;
                                            local_94 = (undefined *)0x0;
                                            local_90 = 0;
                                            local_8c = 0;
                                            local_88 = (undefined *)0x0;
                                            local_84 = 0;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(local_c0);
                                            FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                            puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b0/*=rdy_sped*/)
                                            ;
                                            if (puVar5 == (undefined *)0x0) {
                                              local_bc = (undefined *)0xc48c;
                                              local_b8 = 0x52d;
                                              puVar16 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              puVar10 = (undefined *)0x0;
                                              puVar11 = (undefined *)0x0;
                                              puVar12 = (undefined *)0x0;
                                              local_c0 = (undefined *)0x0;
                                              local_b4 = 0;
                                              local_b0 = (undefined *)0x0;
                                              local_ac = (undefined *)0x0;
                                              local_a8 = (undefined *)0x0;
                                              local_a4 = 0;
                                              local_9c = (undefined *)0x0;
                                              local_98 = (undefined *)0x0;
                                              local_94 = (undefined *)0x0;
                                              local_90 = 0;
                                              local_8c = 0;
                                              local_88 = (undefined *)0x0;
                                              local_84 = 0;
                                            }
                                            else {
                                              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar2 + 4),
                                                                   &PyMethod_Type);
                                              puVar16 = puVar2;
                                              if (iVar3 == 0) {
                                                iVar3 = 0;
                                                local_c0 = (undefined *)0x0;
                                              }
                                              else {
                                                local_c0 = *(undefined **)(puVar2 + 0xc);
                                                if (local_c0 == (undefined *)0x0) {
                                                  iVar3 = 0;
                                                }
                                                else {
                                                  puVar16 = *(undefined **)(puVar2 + 8);
                                                  FUN_00027a8c/*=Py_INCREF*/(local_c0);
                                                  FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                                  iVar3 = 1;
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar2);
                                                }
                                              }
                                              uVar19 = *(undefined4 *)(puVar16 + 4);
                                              iVar18 = iVar3 + 2;
                                              iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyFunction_Type);
                                              puVar2 = puVar16;
                                              if (iVar6 == 0) {
                                                iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyCFunction_Type);
                                                if (((iVar6 == 0) &&
                                                    (iVar6 = PyType_IsSubtype(uVar19,&
                                                  PyCFunction_Type), iVar6 == 0)) ||
                                                  ((*(uint *)(*(int *)(puVar16 + 8) + 8) &
                                                   0xffffff8d) != 0x80)) {
                                                  local_b0 = (undefined *)PyTuple_New(iVar18);
                                                  if (local_b0 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc4af;
                                                    local_b8 = 0x52d;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    local_b4 = 0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a4 = 0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = 0;
                                                    local_8c = 0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = 0;
                                                  }
                                                  else {
                                                    if (local_c0 != (undefined *)0x0) {
                                                      *(undefined **)(local_b0 + 0xc) = local_c0;
                                                    }
                                                    *(undefined **)(local_b0 + iVar3 * 4 + 0xc) =
                                                         puVar4;
                                                    *(undefined **)(local_b0 + iVar3 * 4 + 0x10) =
                                                         puVar5;
                                                    local_b4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar16,local_b0,0);
                                                    if (local_b4 != 0) goto LAB_00085e44;
                                                    local_bc = (undefined *)0xc4ba;
                                                    local_b8 = 0x52d;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar5 = (undefined *)0x0;
                                                    local_c0 = (undefined *)0x0;
                                                    local_b4 = 0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a4 = 0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = 0;
                                                    local_8c = 0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = 0;
                                                  }
                                                }
                                                else {
                                                  local_34[0] = puVar4;
                                                  local_34[1] = puVar5;
                                                  local_b4 = FUN_000260b8(puVar16,local_34 + -iVar3,
                                                                          iVar18);
                                                  if (local_b4 != 0) goto LAB_00085e30;
                                                  local_bc = (undefined *)0xc4a7;
                                                  local_b8 = 0x52d;
                                                  puVar16 = (undefined *)0x0;
                                                  puVar7 = (undefined *)0x0;
                                                  puVar10 = (undefined *)0x0;
                                                  puVar11 = (undefined *)0x0;
                                                  puVar12 = (undefined *)0x0;
                                                  local_b4 = 0;
                                                  local_b0 = (undefined *)0x0;
                                                  local_ac = (undefined *)0x0;
                                                  local_a8 = (undefined *)0x0;
                                                  local_a4 = 0;
                                                  local_9c = (undefined *)0x0;
                                                  local_98 = (undefined *)0x0;
                                                  local_94 = (undefined *)0x0;
                                                  local_90 = 0;
                                                  local_8c = 0;
                                                  local_88 = (undefined *)0x0;
                                                  local_84 = 0;
                                                }
                                              }
                                              else {
                                                local_34[0] = puVar4;
                                                local_34[1] = puVar5;
                                                local_b4 = FUN_0002e684(puVar16,local_34 + -iVar3,
                                                                        iVar18);
                                                if (local_b4 == 0) {
                                                  local_bc = (undefined *)0xc49d;
                                                  local_b8 = 0x52d;
                                                  puVar16 = (undefined *)0x0;
                                                  local_b4 = 0;
                                                  local_b0 = (undefined *)0x0;
                                                  local_a8 = (undefined *)0x0;
                                                  local_98 = (undefined *)0x0;
                                                  local_90 = 0;
                                                  local_84 = 0;
                                                  puVar7 = (undefined *)0x0;
                                                  puVar10 = (undefined *)0x0;
                                                  puVar11 = (undefined *)0x0;
                                                  puVar12 = (undefined *)0x0;
                                                  local_ac = (undefined *)0x0;
                                                  local_a4 = 0;
                                                  local_9c = (undefined *)0x0;
                                                  local_94 = (undefined *)0x0;
                                                  local_8c = 0;
                                                  local_88 = (undefined *)0x0;
                                                }
                                                else {
LAB_00085e30:
                                                  FUN_00027104/*=Py_XDECREF*/(local_c0);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                  local_b0 = puVar5;
LAB_00085e44:
                                                  FUN_00026bb0/*=Py_DECREF*/(local_b0);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                                  FUN_00026bb0/*=Py_DECREF*/(local_b4);
                                                  puVar7 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc4c8;
                                                    local_b8 = 0x52e;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar5 = (undefined *)0x0;
                                                    local_c0 = (undefined *)0x0;
                                                    local_b4 = 0;
                                                    local_b0 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a4 = 0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = 0;
                                                    local_8c = 0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = 0;
                                                    puVar2 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    puVar2 = (undefined *)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar7,DAT_0015e580/*=smoothed_temp*/);
                                                    if (puVar2 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc4ca;
                                                      local_b8 = 0x52e;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_c0 = (undefined *)0x0;
                                                      local_b4 = 0;
                                                      local_b0 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a4 = 0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = 0;
                                                      local_8c = 0;
                                                      local_88 = (undefined *)0x0;
                                                      local_84 = 0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                      puVar7 = DAT_0015cc98;
                                                      local_b0 = DAT_0015cc98;
                                                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                                      iVar3 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc88/*=g28_temp*/,
                                                                           puVar2);
                                                      if (iVar3 < 0) {
                                                        puVar16 = (undefined *)0x0;
                                                        local_c0 = (undefined *)0x0;
                                                        local_a4 = 0;
                                                        local_bc = (undefined *)0xc4d1;
                                                        local_b8 = 0x52e;
                                                        local_88 = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                        local_a8 = (undefined *)0x0;
                                                        puVar10 = (undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        local_8c = 0;
                                                        puVar4 = (undefined *)0x0;
                                                        local_90 = 0;
                                                        puVar5 = (undefined *)0x0;
                                                        local_84 = 0;
                                                        local_94 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                        local_b4 = 0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(puVar2);
                                                        iVar3 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc90/*=lst_temp*/,
                                                                             puVar7);
                                                        if (iVar3 < 0) {
                                                          puVar16 = (undefined *)0x0;
                                                          local_c0 = (undefined *)0x0;
                                                          local_a4 = 0;
                                                          local_bc = (undefined *)0xc4d3;
                                                          local_b8 = 0x52e;
                                                          local_88 = (undefined *)0x0;
                                                          puVar11 = (undefined *)0x0;
                                                          local_a8 = (undefined *)0x0;
                                                          puVar10 = (undefined *)0x0;
                                                          local_ac = (undefined *)0x0;
                                                          puVar12 = (undefined *)0x0;
                                                          local_8c = 0;
                                                          puVar4 = (undefined *)0x0;
                                                          local_90 = 0;
                                                          puVar5 = (undefined *)0x0;
                                                          local_84 = 0;
                                                          local_94 = (undefined *)0x0;
                                                          local_9c = (undefined *)0x0;
                                                          local_98 = (undefined *)0x0;
                                                          local_b4 = 0;
                                                          puVar2 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                          iVar3 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc8c/*=now_comp*/,
                                                                               puVar7);
                                                          if (iVar3 < 0) {
                                                            local_bc = (undefined *)0xc4d5;
                                                            local_b8 = 0x52e;
                                                            puVar16 = (undefined *)0x0;
                                                            local_c0 = (undefined *)0x0;
                                                            puVar11 = (undefined *)0x0;
                                                            local_a4 = 0;
                                                            puVar10 = (undefined *)0x0;
                                                            local_88 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            local_a8 = (undefined *)0x0;
                                                            puVar4 = (undefined *)0x0;
                                                            local_ac = (undefined *)0x0;
                                                            puVar5 = (undefined *)0x0;
                                                            local_8c = 0;
                                                            puVar7 = (undefined *)0x0;
                                                            local_90 = 0;
                                                            local_84 = 0;
                                                            local_94 = (undefined *)0x0;
                                                            local_9c = (undefined *)0x0;
                                                            local_98 = (undefined *)0x0;
                                                            local_b4 = 0;
                                                            puVar2 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                            local_b0 = (undefined *)
                                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015cf4c/*=accu_g28_retry_times*/);
                                                  if (local_b0 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc4df;
                                                    local_b8 = 0x530;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar5 = (undefined *)0x0;
                                                    local_c0 = (undefined *)0x0;
                                                    local_b4 = 0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a4 = 0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = 0;
                                                    local_8c = 0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = 0;
                                                    puVar2 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    puVar7 = (undefined *)
                                                             FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,local_b0);
                                                    if (puVar7 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc4e1;
                                                      local_b8 = 0x530;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_c0 = (undefined *)0x0;
                                                      local_b4 = 0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a4 = 0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = 0;
                                                      local_8c = 0;
                                                      local_88 = (undefined *)0x0;
                                                      local_84 = 0;
                                                      puVar2 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_b0);
                                                      uVar19 = *(undefined4 *)(puVar7 + 4);
                                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyList_Type);
                                                      if ((iVar3 != 0) ||
                                                         (iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyTuple_Type)
                                                         , iVar3 != 0)) {
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                                        local_78 = 0;
                                                        local_68 = (code *)0x0;
                                                        local_b0 = puVar7;
LAB_00085fa0:
                                                        FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                        local_a4 = 0;
                                                        local_88 = (undefined *)0x0;
                                                        local_a8 = (undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_8c = 0;
                                                        local_90 = 0;
                                                        local_84 = 0;
                                                        local_94 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                        local_bc = (undefined *)0x0;
LAB_00085ff4:
                                                        if (local_68 == (code *)0x0) {
                                                          iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                                (local_b0 + 4),
                                                                               &PyList_Type);
                                                          if (iVar3 == 0) {
                                                            if (local_78 < *(int *)(local_b0 + 8)) {
                                                              local_b4 = *(int *)(local_b0 +
                                                                                 local_78 * 4 + 0xc)
                                                              ;
                                                              goto LAB_00086038;
                                                            }
                                                          }
                                                          else if (local_78 < *(int *)(local_b0 + 8)
                                                                  ) {
                                                            local_b4 = *(int *)(*(int *)(local_b0 +
                                                                                        0xc) +
                                                                               local_78 * 4);
LAB_00086038:
                                                            FUN_00027a8c/*=Py_INCREF*/(local_b4);
                                                            local_78 = local_78 + 1;
                                                            goto LAB_00086050;
                                                          }
                                                          goto LAB_00086660;
                                                        }
                                                        local_b4 = (*local_68)(local_b0);
                                                        if (local_b4 != 0) {
LAB_00086050:
                                                          FUN_00027104/*=Py_XDECREF*/(local_bc);
                                                          puVar7 = (undefined *)
                                                                   FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,param_2
                                                                               );
                                                          puVar2 = puVar7;
                                                          if (puVar7 == (undefined *)0x0) {
                                                            local_bc = (undefined *)0xc516;
                                                            local_b8 = 0x531;
                                                            puVar4 = (undefined *)0x0;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar10 = (undefined *)0x0;
                                                            puVar11 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar5 = (undefined *)0x0;
                                                            local_c0 = (undefined *)0x0;
                                                            goto LAB_000858cc;
                                                          }
                                                          uVar19 = *(undefined4 *)(puVar7 + 4);
                                                          iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyList_Type);
                                                          if ((iVar3 == 0) &&
                                                             (iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&
                                                  PyTuple_Type), iVar3 == 0)) {
                                                    puVar2 = (undefined *)PyObject_GetIter(puVar7);
                                                    if (puVar2 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc51c;
                                                      local_b8 = 0x531;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_c0 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                    local_64 = *(code **)(*(int *)(puVar2 + 4) +
                                                                         0x70);
                                                    if (local_64 == (code *)0x0) {
                                                      local_bc = (undefined *)0xc51e;
                                                      local_b8 = 0x531;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_c0 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                    local_74 = -1;
                                                  }
                                                  else {
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                                    local_74 = 0;
                                                    local_64 = (code *)0x0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar7);
LAB_000860dc:
                                                  puVar4 = local_98;
                                                  if (local_64 == (code *)0x0) {
                                                    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar2 + 4)
                                                                         ,&PyList_Type);
                                                    if (iVar3 == 0) {
                                                      if (*(int *)(puVar2 + 8) <= local_74)
                                                      goto LAB_00086738;
                                                      puVar16 = *(undefined **)
                                                                 (puVar2 + local_74 * 4 + 0xc);
                                                    }
                                                    else {
                                                      if (*(int *)(puVar2 + 8) <= local_74)
                                                      goto LAB_00086738;
                                                      puVar16 = *(undefined **)
                                                                 (*(int *)(puVar2 + 0xc) +
                                                                 local_74 * 4);
                                                    }
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                                    local_74 = local_74 + 1;
                                                  }
                                                  else {
                                                    local_c0 = (undefined *)(*local_64)(puVar2);
                                                    puVar16 = local_c0;
                                                    if (local_c0 == (undefined *)0x0) {
                                                      iVar3 = PyErr_Occurred();
                                                      if (iVar3 == 0) goto LAB_00086738;
                                                      iVar3 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar3,PyExc_StopIteration
                                                                          );
                                                      if (iVar3 == 0) {
                                                        local_bc = (undefined *)0xc53a;
                                                        local_b8 = 0x531;
                                                        puVar4 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        puVar10 = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar5 = (undefined *)0x0;
                                                        goto LAB_000858cc;
                                                      }
                                                      PyErr_Clear();
                                                      goto LAB_00086738;
                                                    }
                                                  }
                                                  local_98 = puVar16;
                                                  FUN_00027104/*=Py_XDECREF*/(puVar4);
                                                  puVar8 = (undefined *)PyList_New(0);
                                                  puVar7 = puVar8;
                                                  if (puVar8 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc54a;
                                                    local_b8 = 0x532;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar5 = (undefined *)0x0;
                                                    local_c0 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    puVar5 = (undefined *)PyList_New(0);
                                                    if (puVar5 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc54c;
                                                      local_b8 = 0x532;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      local_c0 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00027104/*=Py_XDECREF*/(local_9c);
                                                      iVar3 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc6c/*=pro_idxs*/,
                                                                           puVar5);
                                                      local_9c = puVar8;
                                                      if (iVar3 < 0) {
                                                        local_bc = (undefined *)0xc550;
                                                        local_b8 = 0x532;
                                                        puVar16 = (undefined *)0x0;
                                                        local_c0 = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                        puVar10 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar4 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                                        puVar5 = DAT_0015cc98;
                                                        FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                        puVar7 = (undefined *)PyList_New(2);
                                                        uVar19 = DAT_0015dba4;
                                                        if (puVar7 == (undefined *)0x0) {
                                                          local_bc = (undefined *)0xc55c;
                                                          local_b8 = 0x533;
                                                          puVar4 = (undefined *)0x0;
                                                          puVar16 = (undefined *)0x0;
                                                          puVar10 = (undefined *)0x0;
                                                          puVar11 = (undefined *)0x0;
                                                          puVar12 = (undefined *)0x0;
                                                          local_c0 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          FUN_00027a8c/*=Py_INCREF*/(DAT_0015dba4);
                                                          **(undefined4 **)(puVar7 + 0xc) = uVar19;
                                                          puVar4 = DAT_0015cc98;
                                                          FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                          *(undefined **)
                                                           (*(int *)(puVar7 + 0xc) + 4) = puVar4;
                                                          puVar4 = (undefined *)PyList_New(2);
                                                          uVar19 = DAT_0015db34;
                                                          if (puVar4 == (undefined *)0x0) {
                                                            local_bc = (undefined *)0xc564;
                                                            local_b8 = 0x533;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar10 = (undefined *)0x0;
                                                            puVar11 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            local_c0 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015db34);
                                                            **(undefined4 **)(puVar4 + 0xc) = uVar19
                                                            ;
                                                            puVar16 = DAT_0015cc98;
                                                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                            *(undefined **)
                                                             (*(int *)(puVar4 + 0xc) + 4) = puVar16;
                                                            local_c0 = (undefined *)PyList_New(2);
                                                            puVar16 = DAT_0015cc98;
                                                            if (local_c0 == (undefined *)0x0) {
                                                              local_bc = (undefined *)0xc56c;
                                                              local_b8 = 0x533;
                                                              puVar16 = (undefined *)0x0;
                                                              puVar10 = (undefined *)0x0;
                                                              puVar11 = (undefined *)0x0;
                                                              puVar12 = (undefined *)0x0;
                                                            }
                                                            else {
                                                              FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                              **(undefined4 **)(local_c0 + 0xc) =
                                                                   puVar16;
                                                              FUN_00027a8c/*=Py_INCREF*/();
                                                              *(undefined **)
                                                               (*(int *)(local_c0 + 0xc) + 4) =
                                                                   puVar16;
                                                              puVar9 = (undefined *)PyList_New(3);
                                                              if (puVar9 == (undefined *)0x0) {
                                                                local_bc = (undefined *)0xc574;
                                                                local_b8 = 0x533;
                                                                puVar16 = (undefined *)0x0;
                                                                puVar10 = (undefined *)0x0;
                                                                puVar11 = (undefined *)0x0;
                                                                puVar12 = (undefined *)0x0;
                                                              }
                                                              else {
                                                                puVar15 = *(undefined4 **)
                                                                           (puVar9 + 0xc);
                                                                *puVar15 = puVar7;
                                                                puVar15[1] = puVar4;
                                                                puVar15[2] = local_c0;
                                                                FUN_00027a8c/*=Py_INCREF*/();
                                                                FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                                local_bc = (undefined *)0x0;
                                                                puVar4 = local_94;
                                                                uVar19 = local_84;
                                                                do {
                                                                  local_94 = puVar5;
                                                                  iVar3 = local_90;
                                                                  local_84 = *(undefined4 *)
                                                                              (*(int *)(puVar9 + 0xc
                                                                                       ) +
                                                                              (int)local_bc);
                                                                  FUN_00027a8c/*=Py_INCREF*/(local_84);
                                                                  FUN_00027104/*=Py_XDECREF*/(uVar19);
                                                                  FUN_00027a8c/*=Py_INCREF*/(local_94);
                                                                  FUN_00027104/*=Py_XDECREF*/(puVar4);
                                                                  puVar5 = (undefined *)
                                                                           FUN_0002a030(local_94,
                                                  DAT_0015ccc4,1,0);
                                                  local_c0 = puVar9;
                                                  if (puVar5 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc58d;
                                                    local_b8 = 0x533;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    puVar5 = local_94;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_94);
                                                  puVar4 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
                                                  if (puVar4 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc59a;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar7 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015e494/*=create_gcode_command*/);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc59c;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                  puVar4 = (undefined *)PyDict_New();
                                                  if (puVar4 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc59f;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar10 = (undefined *)
                                                            FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
                                                  if (puVar10 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc5a1;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar11 = (undefined *)
                                                            FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar10,DAT_0015cd60/*=speed*/);
                                                  if (puVar11 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc5a3;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                  puVar16 = DAT_0015e498/*=%.3f*/;
                                                  if (DAT_0015e498/*=%.3f*/ == &_Py_NoneStruct) {
LAB_0008679c:
                                                    puVar10 = (undefined *)
                                                              PyNumber_Remainder(puVar16,puVar11);
                                                  }
                                                  else {
                                                    iVar18 = *(int *)(puVar11 + 4);
                                                    iVar6 = FUN_00029378(*(undefined4 *)
                                                                          (iVar18 + 0x54),0x10000000
                                                                        );
                                                    if ((iVar6 != 0) &&
                                                       (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar18,&PyUnicode_Type)
                                                       , iVar6 == 0)) goto LAB_0008679c;
                                                    puVar10 = (undefined *)
                                                              PyUnicode_Format(puVar16,puVar11);
                                                  }
                                                  if (puVar10 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc5a6;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                  iVar6 = PyDict_SetItem(puVar4,DAT_0015e49c/*=PROBE_SPEED*/,puVar10
                                                                        );
                                                  if (iVar6 < 0) {
                                                    local_bc = (undefined *)0xc5a9;
                                                    local_b8 = 0x534;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                  puVar10 = (undefined *)
                                                            FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
                                                  if (puVar10 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc5ab;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar11 = (undefined *)
                                                            FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar10,DAT_0015e4a0/*=lift_speed*/);
                                                  if (puVar11 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc5ad;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                  puVar16 = DAT_0015e498/*=%.3f*/;
                                                  if (DAT_0015e498/*=%.3f*/ == &_Py_NoneStruct) {
LAB_000867ac:
                                                    puVar10 = (undefined *)
                                                              PyNumber_Remainder(puVar16,puVar11);
                                                  }
                                                  else {
                                                    iVar18 = *(int *)(puVar11 + 4);
                                                    iVar6 = FUN_00029378(*(undefined4 *)
                                                                          (iVar18 + 0x54),0x10000000
                                                                        );
                                                    if ((iVar6 != 0) &&
                                                       (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar18,&PyUnicode_Type)
                                                       , iVar6 == 0)) goto LAB_000867ac;
                                                    puVar10 = (undefined *)
                                                              PyUnicode_Format(puVar16,puVar11);
                                                  }
                                                  if (puVar10 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc5b0;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                  iVar6 = PyDict_SetItem(puVar4,DAT_0015e4a4/*=LIFT_SPEED*/,puVar10
                                                                        );
                                                  if (iVar6 < 0) {
                                                    puVar11 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    local_bc = (undefined *)0xc5b3;
                                                    local_b8 = 0x534;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                  iVar6 = PyDict_SetItem(puVar4,DAT_0015e4ac/*=SAMPLES*/,
                                                                         DAT_0015e4a8/*=1*/);
                                                  if (iVar6 < 0) {
                                                    local_bc = (undefined *)0xc5b5;
                                                    local_b8 = 0x534;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),
                                                                       &PyMethod_Type);
                                                  puVar16 = puVar7;
                                                  if (iVar6 == 0) {
                                                    iVar6 = 0;
                                                    puVar10 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    puVar10 = *(undefined **)(puVar7 + 0xc);
                                                    if (puVar10 == (undefined *)0x0) {
                                                      iVar6 = 0;
                                                    }
                                                    else {
                                                      puVar16 = *(undefined **)(puVar7 + 8);
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar10);
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                                      iVar6 = 1;
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                    }
                                                  }
                                                  iVar20 = iVar6 + 3;
                                                  uVar19 = *(undefined4 *)(puVar16 + 4);
                                                  iVar18 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyFunction_Type);
                                                  puVar7 = puVar16;
                                                  if (iVar18 == 0) {
                                                    iVar18 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyCFunction_Type);
                                                    if (((iVar18 != 0) ||
                                                        (iVar18 = PyType_IsSubtype(uVar19,&
                                                  PyCFunction_Type), iVar18 != 0)) &&
                                                  ((*(uint *)(*(int *)(puVar16 + 8) + 8) &
                                                   0xffffff8d) == 0x80)) {
                                                    local_34[0] = DAT_0015e4b0/*=PROBE*/;
                                                    local_34[1] = local_34[0];
                                                    local_34[2] = puVar4;
                                                    iVar6 = FUN_000260b8(puVar16,local_34 + -iVar6,
                                                                         iVar20);
                                                    if (iVar6 != 0) goto LAB_000868cc;
                                                    local_bc = (undefined *)0xc5ce;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar11 = (undefined *)PyTuple_New(iVar20);
                                                  if (puVar11 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc5d5;
                                                    local_b8 = 0x534;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  if (puVar10 != (undefined *)0x0) {
                                                    *(undefined **)(puVar11 + 0xc) = puVar10;
                                                  }
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015e4b0/*=PROBE*/);
                                                  *(undefined **)(puVar11 + iVar6 * 4 + 0xc) =
                                                       DAT_0015e4b0/*=PROBE*/;
                                                  FUN_00027a8c/*=Py_INCREF*/();
                                                  puVar10 = DAT_0015e4b0/*=PROBE*/;
                                                  *(undefined **)(puVar11 + iVar6 * 4 + 0x14) =
                                                       puVar4;
                                                  *(undefined **)(puVar11 + iVar6 * 4 + 0x10) =
                                                       puVar10;
                                                  iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar16,puVar11,0);
                                                  if (iVar6 == 0) {
                                                    local_bc = (undefined *)0xc5e3;
                                                    local_b8 = 0x534;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                  local_90 = iVar6;
                                                  }
                                                  else {
                                                    local_34[0] = DAT_0015e4b0/*=PROBE*/;
                                                    local_34[1] = local_34[0];
                                                    local_34[2] = puVar4;
                                                    iVar6 = FUN_0002e684(puVar16,local_34 + -iVar6,
                                                                         iVar20);
                                                    if (iVar6 == 0) {
                                                      local_bc = (undefined *)0xc5c5;
                                                      local_b8 = 0x534;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
LAB_000868cc:
                                                    FUN_00027104/*=Py_XDECREF*/(puVar10);
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                    local_90 = iVar6;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                                  FUN_00027104/*=Py_XDECREF*/(iVar3);
                                                  puVar7 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc5f2;
                                                    local_b8 = 0x535;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar11 = (undefined *)
                                                            FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar7,DAT_0015e4b4/*=run_probe*/);
                                                  if (puVar11 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc5f4;
                                                    local_b8 = 0x535;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar11 + 4),
                                                                       &PyMethod_Type);
                                                  if ((iVar3 == 0) ||
                                                     (iVar3 = *(int *)(puVar11 + 0xc), iVar3 == 0))
                                                  {
                                                    puVar12 = (undefined *)
                                                              FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar11,local_90);
                                                    iVar3 = 0;
                                                  }
                                                  else {
                                                    puVar4 = *(undefined **)(puVar11 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                    puVar12 = (undefined *)
                                                              FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar4,iVar3,local_90);
                                                    puVar11 = puVar4;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar3);
                                                  if (puVar12 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc603;
                                                    local_b8 = 0x535;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar11);
                                                  iVar3 = FUN_0002d990/*=__Pyx_GetItemInt*/(puVar12,2,0);
                                                  if (iVar3 == 0) {
                                                    local_bc = (undefined *)0xc606;
                                                    local_b8 = 0x535;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar12);
                                                  FUN_00027104/*=Py_XDECREF*/(local_8c);
                                                  iVar6 = FUN_00027ea4(puVar8,iVar3);
                                                  local_8c = iVar3;
                                                  if (iVar6 == -1) {
                                                    puVar11 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    local_bc = (undefined *)0xc613;
                                                    local_b8 = 0x536;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar12 = (undefined *)
                                                            FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
                                                  if (puVar12 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc61c;
                                                    local_b8 = 0x537;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_a0,0);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc61e;
                                                    local_b8 = 0x537;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar10 = (undefined *)
                                                            FUN_00029ee4(local_94,DAT_0015d0b4,2);
                                                  if (puVar10 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc620;
                                                    local_b8 = 0x537;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                                  if (iVar6 < 0) {
                                                    puVar11 = (undefined *)0x0;
                                                    local_bc = (undefined *)0xc622;
                                                    local_b8 = 0x537;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar4 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                  puVar4 = DAT_0015cc98;
                                                  if (iVar6 == 0) {
                                                    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                  }
                                                  else {
                                                    puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_84,0);
                                                    if (puVar4 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc625;
                                                      local_b8 = 0x537;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                  }
                                                  puVar10 = (undefined *)PyNumber_Add(puVar7,puVar4)
                                                  ;
                                                  if (puVar10 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc62d;
                                                    local_b8 = 0x537;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                  puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_a0,1,0);
                                                  if (puVar4 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc631;
                                                    local_b8 = 0x537;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar16 = (undefined *)
                                                            FUN_00029ee4(local_94,DAT_0015d0b4,2);
                                                  if (puVar16 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc633;
                                                    local_b8 = 0x537;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                                  if (iVar6 < 0) {
                                                    local_bc = (undefined *)0xc635;
                                                    local_b8 = 0x537;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                                  puVar7 = DAT_0015cc98;
                                                  if (iVar6 == 0) {
                                                    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                  }
                                                  else {
                                                    puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_84,1,0)
                                                    ;
                                                    if (puVar7 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc638;
                                                      local_b8 = 0x537;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                  }
                                                  puVar16 = (undefined *)PyNumber_Add(puVar4,puVar7)
                                                  ;
                                                  if (puVar16 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc640;
                                                    local_b8 = 0x537;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                  puVar7 = (undefined *)PyList_New(2);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc644;
                                                    local_b8 = 0x537;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar15 = *(undefined4 **)(puVar7 + 0xc);
                                                  *puVar15 = puVar10;
                                                  puVar15[1] = puVar16;
                                                  puVar10 = (undefined *)
                                                            FUN_00029ee4(local_94,DAT_0015d0b4,2);
                                                  if (puVar10 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc64c;
                                                    local_b8 = 0x537;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                                  if (iVar6 < 0) {
                                                    local_bc = (undefined *)0xc64e;
                                                    local_b8 = 0x537;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar4 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                  if (iVar6 == 0) {
                                                    puVar10 = (undefined *)
                                                              FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e4d0/*=g2x_ahig*/);
                                                    if (puVar10 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc656;
                                                      local_b8 = 0x537;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                    puVar16 = (undefined *)
                                                              PyNumber_Add(iVar3,puVar10);
                                                    if (puVar16 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc658;
                                                      local_b8 = 0x537;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                  }
                                                  else {
                                                    puVar16 = (undefined *)
                                                              FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
                                                    if (puVar16 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc651;
                                                      local_b8 = 0x537;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                  }
                                                  puVar4 = (undefined *)PyList_New(1);
                                                  if (puVar4 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc65e;
                                                    local_b8 = 0x537;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  **(undefined4 **)(puVar4 + 0xc) = puVar16;
                                                  puVar16 = (undefined *)PyNumber_Add(puVar7,puVar4)
                                                  ;
                                                  if (puVar16 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc663;
                                                    local_b8 = 0x537;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                  puVar4 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
                                                  if (puVar4 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc667;
                                                    local_b8 = 0x537;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar7 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015e4a0/*=lift_speed*/);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc669;
                                                    local_b8 = 0x537;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar12 + 4),
                                                                       &PyMethod_Type);
                                                  if (iVar3 == 0) {
                                                    puVar4 = (undefined *)0x0;
                                                    iVar3 = 0;
                                                  }
                                                  else {
                                                    puVar4 = *(undefined **)(puVar12 + 0xc);
                                                    if (puVar4 == (undefined *)0x0) {
                                                      iVar3 = 0;
                                                    }
                                                    else {
                                                      puVar10 = *(undefined **)(puVar12 + 8);
                                                      iVar3 = 1;
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar4);
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar10);
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar12);
                                                      puVar12 = puVar10;
                                                    }
                                                  }
                                                  uVar19 = *(undefined4 *)(puVar12 + 4);
                                                  iVar18 = iVar3 + 2;
                                                  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyFunction_Type);
                                                  if (iVar6 == 0) {
                                                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyCFunction_Type);
                                                    if (((iVar6 != 0) ||
                                                        (iVar6 = PyType_IsSubtype(uVar19,&
                                                  PyCFunction_Type), iVar6 != 0)) &&
                                                  ((*(uint *)(*(int *)(puVar12 + 8) + 8) &
                                                   0xffffff8d) == 0x80)) {
                                                    local_34[0] = puVar16;
                                                    local_34[1] = puVar7;
                                                    iVar3 = FUN_000260b8(puVar12,local_34 + -iVar3,
                                                                         iVar18);
                                                    if (iVar3 != 0) goto LAB_00086e34;
                                                    local_bc = (undefined *)0xc685;
                                                    local_b8 = 0x537;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  puVar10 = (undefined *)PyTuple_New(iVar18);
                                                  if (puVar10 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc68d;
                                                    local_b8 = 0x537;
                                                    puVar11 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  if (puVar4 != (undefined *)0x0) {
                                                    *(undefined **)(puVar10 + 0xc) = puVar4;
                                                  }
                                                  *(undefined **)(puVar10 + iVar3 * 4 + 0x10) =
                                                       puVar7;
                                                  *(undefined **)(puVar10 + iVar3 * 4 + 0xc) =
                                                       puVar16;
                                                  iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar12,puVar10,0);
                                                  if (iVar3 == 0) {
                                                    local_bc = (undefined *)0xc698;
                                                    local_b8 = 0x537;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                  }
                                                  else {
                                                    local_34[0] = puVar16;
                                                    local_34[1] = puVar7;
                                                    iVar3 = FUN_0002e684(puVar12,local_34 + -iVar3,
                                                                         iVar18);
                                                    if (iVar3 == 0) {
                                                      local_bc = (undefined *)0xc67b;
                                                      local_b8 = 0x537;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
LAB_00086e34:
                                                    FUN_00027104/*=Py_XDECREF*/(puVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar12);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  local_bc = (undefined *)((int)local_bc + 4);
                                                  puVar4 = local_94;
                                                  uVar19 = local_84;
                                                  } while (local_bc != (undefined *)0xc);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                                  puVar9 = (undefined *)PyList_New(0);
                                                  puVar5 = puVar9;
                                                  if (puVar9 == (undefined *)0x0) {
                                                    local_bc = (undefined *)0xc6b1;
                                                    local_b8 = 0x539;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    puVar11 = puVar9;
                                                    local_c0 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    local_c0 = (undefined *)PyList_New(0);
                                                    puVar11 = DAT_0015cc98;
                                                    if (local_c0 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc6b3;
                                                      local_b8 = 0x539;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar10 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      puVar11 = local_c0;
                                                    }
                                                    else {
                                                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                      puVar12 = (undefined *)PyList_New(0);
                                                      if (puVar12 != (undefined *)0x0) {
                                                        puVar10 = (undefined *)
                                                                  FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc6c/*=pro_idxs*/)
                                                        ;
                                                        puVar7 = puVar10;
                                                        if (puVar10 == (undefined *)0x0) {
                                                          local_bc = (undefined *)0xc6b9;
                                                          local_b8 = 0x539;
                                                          puVar4 = (undefined *)0x0;
                                                          puVar16 = (undefined *)0x0;
                                                          goto LAB_000858cc;
                                                        }
                                                        uVar19 = *(undefined4 *)(puVar10 + 4);
                                                        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyList_Type);
                                                        if ((iVar3 == 0) &&
                                                           (iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&
                                                  PyTuple_Type), iVar3 == 0)) {
                                                    puVar7 = (undefined *)PyObject_GetIter(puVar10);
                                                    if (puVar7 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc6bf;
                                                      local_b8 = 0x539;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                    pcVar17 = *(code **)(*(int *)(puVar7 + 4) + 0x70
                                                                        );
                                                    if (pcVar17 == (code *)0x0) {
                                                      local_bc = (undefined *)0xc6c1;
                                                      local_b8 = 0x539;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                    iVar3 = -1;
                                                  }
                                                  else {
                                                    pcVar17 = (code *)0x0;
                                                    iVar3 = 0;
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar10);
                                                  }
                                                  do {
                                                    iVar6 = local_a4;
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                    if (pcVar17 == (code *)0x0) {
                                                      iVar18 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                             (puVar7 + 4),
                                                                            &PyList_Type);
                                                      if (iVar18 == 0) {
                                                        if (*(int *)(puVar7 + 8) <= iVar3)
                                                        goto LAB_0008707c;
                                                        iVar18 = *(int *)(puVar7 + iVar3 * 4 + 0xc);
                                                      }
                                                      else {
                                                        if (*(int *)(puVar7 + 8) <= iVar3)
                                                        goto LAB_0008707c;
                                                        iVar18 = *(int *)(*(int *)(puVar7 + 0xc) +
                                                                         iVar3 * 4);
                                                      }
                                                      iVar3 = iVar3 + 1;
                                                      FUN_00027a8c/*=Py_INCREF*/(iVar18);
                                                    }
                                                    else {
                                                      iVar18 = (*pcVar17)(puVar7);
                                                      if (iVar18 == 0) goto code_r0x00087050;
                                                    }
                                                    local_a4 = iVar18;
                                                    FUN_00027104/*=Py_XDECREF*/(iVar6);
                                                    puVar10 = (undefined *)
                                                              FUN_0002d990/*=__Pyx_GetItemInt*/(local_a4,2,0);
                                                    if (puVar10 == (undefined *)0x0) {
                                                      local_bc = (undefined *)0xc6e5;
                                                      local_b8 = 0x539;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                    iVar6 = FUN_00027f04(puVar12,puVar10);
                                                    if (iVar6 != 0) {
                                                      local_bc = (undefined *)0xc6e7;
                                                      local_b8 = 0x539;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      goto LAB_000858cc;
                                                    }
                                                  } while( true );
                                                  }
                                                  local_bc = (undefined *)0xc6b7;
                                                  local_b8 = 0x539;
                                                  puVar4 = (undefined *)0x0;
                                                  puVar16 = (undefined *)0x0;
                                                  puVar10 = (undefined *)0x0;
                                                  puVar7 = puVar12;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  goto LAB_000858cc;
                                                  }
                                                  iVar3 = PyErr_Occurred();
                                                  if (iVar3 == 0) goto LAB_00086660;
                                                  iVar3 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar3,PyExc_StopIteration);
                                                  if (iVar3 == 0) {
                                                    local_b4 = (int)local_bc;
                                                    local_bc = (undefined *)0xc506;
                                                    local_b8 = 0x530;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar5 = (undefined *)0x0;
                                                    local_c0 = (undefined *)0x0;
                                                    puVar2 = (undefined *)0x0;
                                                    goto LAB_000858cc;
                                                  }
                                                  PyErr_Clear();
LAB_00086660:
                                                  FUN_00026bb0/*=Py_DECREF*/(local_b0);
                                                  puVar2 = &_Py_NoneStruct;
                                                  FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                                  local_b4 = (int)local_bc;
                                                  goto LAB_00085590;
                                                  }
                                                  local_b0 = (undefined *)PyObject_GetIter(puVar7);
                                                  if (local_b0 == (undefined *)0x0) {
                                                    puVar16 = (undefined *)0x0;
                                                    local_c0 = (undefined *)0x0;
                                                    local_a4 = 0;
                                                    puVar11 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    puVar4 = (undefined *)0x0;
                                                    local_8c = 0;
                                                    puVar5 = (undefined *)0x0;
                                                    local_90 = 0;
                                                    local_84 = 0;
                                                    local_94 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_b4 = 0;
                                                    local_bc = (undefined *)0xc4e8;
                                                    local_b8 = 0x530;
                                                    puVar2 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    local_68 = *(code **)(*(int *)(local_b0 + 4) +
                                                                         0x70);
                                                    if (local_68 != (code *)0x0) {
                                                      local_78 = -1;
                                                      goto LAB_00085fa0;
                                                    }
                                                    local_bc = (undefined *)0xc4ea;
                                                    local_b8 = 0x530;
                                                    puVar4 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar10 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar5 = (undefined *)0x0;
                                                    local_c0 = (undefined *)0x0;
                                                    local_b4 = 0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a4 = 0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = 0;
                                                    local_8c = 0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = 0;
                                                    puVar2 = (undefined *)0x0;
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
        }
      }
    }
  }
  goto LAB_000858cc;
code_r0x00087050:
  iVar3 = PyErr_Occurred();
  if (iVar3 != 0) {
    iVar3 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar3,PyExc_StopIteration);
    if (iVar3 == 0) {
      local_bc = (undefined *)0xc6dd;
      local_b8 = 0x539;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    PyErr_Clear();
  }
LAB_0008707c:
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00027a8c/*=Py_INCREF*/(puVar12);
  FUN_00026bb0/*=Py_DECREF*/();
  for (iVar3 = 0; puVar14 = puVar11, iVar3 < *(int *)(puVar12 + 8); iVar3 = iVar3 + 1) {
    iVar6 = *(int *)(*(int *)(puVar12 + 0xc) + iVar3 * 4);
    FUN_00027a8c/*=Py_INCREF*/(iVar6);
    FUN_00027104/*=Py_XDECREF*/(local_a4);
    FUN_00027a8c/*=Py_INCREF*/(puVar14);
    FUN_00027104/*=Py_XDECREF*/(local_88);
    puVar11 = (undefined *)FUN_0002a030(puVar14,DAT_0015ccc4,1,0);
    local_a4 = iVar6;
    local_88 = puVar14;
    if (puVar11 == (undefined *)0x0) {
      local_bc = (undefined *)0xc6f9;
      local_b8 = 0x539;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar7 = puVar12;
      puVar10 = (undefined *)0x0;
      puVar11 = puVar14;
      puVar12 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar14);
    puVar13 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e4b8/*=max_chps*/);
    if (puVar13 == (undefined *)0x0) {
      local_bc = (undefined *)0xc6fe;
      local_b8 = 0x539;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar7 = puVar12;
      puVar10 = (undefined *)0x0;
      puVar12 = puVar13;
      goto LAB_000858cc;
    }
    puVar10 = (undefined *)PyObject_RichCompare(iVar6,puVar13,0);
    if (puVar10 == (undefined *)0x0) {
      local_bc = (undefined *)0xc700;
      local_b8 = 0x539;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar7 = puVar12;
      puVar12 = puVar13;
      goto LAB_000858cc;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar13);
    iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar10);
    if (iVar6 < 0) {
      puVar16 = (undefined *)0x0;
      local_bc = (undefined *)0xc702;
      local_b8 = 0x539;
      puVar4 = (undefined *)0x0;
      puVar7 = puVar12;
      puVar12 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar10);
    if ((iVar6 != 0) && (iVar6 = FUN_00027f04(local_c0,puVar14), iVar6 != 0)) {
      local_bc = (undefined *)0xc705;
      local_b8 = 0x539;
      puVar16 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar7 = puVar12;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      goto LAB_000858cc;
    }
  }
  iVar3 = 0;
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  FUN_00026bb0/*=Py_DECREF*/(puVar14);
  FUN_00027a8c/*=Py_INCREF*/(local_c0);
  FUN_00026bb0/*=Py_DECREF*/(local_c0);
  while (iVar3 < *(int *)(local_c0 + 8)) {
    puVar4 = *(undefined **)(*(int *)(local_c0 + 0xc) + iVar3 * 4);
    iVar3 = iVar3 + 1;
    FUN_00027a8c/*=Py_INCREF*/(puVar4);
    FUN_00027104/*=Py_XDECREF*/(local_94);
    puVar14 = (undefined *)FUN_0002e468(puVar8,puVar4);
    local_94 = puVar4;
    if (puVar14 == (undefined *)0x0) {
      local_bc = (undefined *)0xc716;
      local_b8 = 0x539;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar11 = local_c0;
      local_c0 = puVar14;
      goto LAB_000858cc;
    }
    iVar6 = FUN_00027f04(puVar9,puVar14);
    if (iVar6 != 0) {
      puVar16 = (undefined *)0x0;
      local_bc = (undefined *)0xc718;
      local_b8 = 0x539;
      puVar12 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar11 = local_c0;
      local_c0 = puVar14;
      goto LAB_000858cc;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar14);
  }
  FUN_00026bb0/*=Py_DECREF*/(local_c0);
  FUN_00027104/*=Py_XDECREF*/(local_ac);
  iVar3 = *(int *)(puVar9 + 8);
  local_ac = puVar9;
  if (iVar3 == -1) {
    local_bc = (undefined *)0xc726;
    local_b8 = 0x53a;
    puVar16 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  if (iVar3 < 3) {
    if (iVar3 == 0) {
      puVar10 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc24,puVar8);
      if (puVar10 == (undefined *)0x0) {
        local_bc = (undefined *)0xc74d;
        local_b8 = 0x53a;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        goto LAB_000858cc;
      }
      if (*(int *)(puVar8 + 8) == -1) {
        local_bc = (undefined *)0xc74f;
        local_b8 = 0x53a;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        goto LAB_000858cc;
      }
      local_c0 = (undefined *)PyLong_FromSsize_t();
      if (local_c0 == (undefined *)0x0) {
        local_bc = (undefined *)0xc750;
        local_b8 = 0x53a;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        goto LAB_000858cc;
      }
      puVar11 = (undefined *)PyNumber_TrueDivide(puVar10,local_c0);
      if (puVar11 == (undefined *)0x0) {
        local_bc = (undefined *)0xc752;
        local_b8 = 0x53a;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar5 = (undefined *)0x0;
        goto LAB_000858cc;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar10);
      FUN_00026bb0/*=Py_DECREF*/(local_c0);
      local_bc = puVar11;
      goto LAB_00087378;
    }
    puVar7 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc24,puVar9);
    if (puVar7 == (undefined *)0x0) {
      local_bc = (undefined *)0xc741;
      local_b8 = 0x53a;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    if (*(int *)(puVar9 + 8) == -1) {
      local_bc = (undefined *)0xc743;
      local_b8 = 0x53a;
      puVar16 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    puVar5 = (undefined *)PyLong_FromSsize_t();
    local_c0 = puVar5;
    if (puVar5 == (undefined *)0x0) {
      local_bc = (undefined *)0xc744;
      local_b8 = 0x53a;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    puVar11 = (undefined *)PyNumber_TrueDivide(puVar7,puVar5);
    if (puVar11 == (undefined *)0x0) {
      local_bc = (undefined *)0xc746;
      local_b8 = 0x53a;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
  }
  else {
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e7a4 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015e7a0) {
      if (DAT_0015e7a8 == (undefined *)0x0) {
        local_c0 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc8/*=statistics*/);
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/();
        local_c0 = DAT_0015e7a8;
      }
    }
    else {
      local_c0 = (undefined *)FUN_000283f4(DAT_0015dcc8/*=statistics*/,&DAT_0015e7a0,&DAT_0015e7a8);
    }
    if (local_c0 == (undefined *)0x0) {
      local_bc = (undefined *)0xc728;
      local_b8 = 0x53a;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_c0,DAT_0015d750/*=median*/);
    if (puVar5 == (undefined *)0x0) {
      local_bc = (undefined *)0xc72a;
      local_b8 = 0x53a;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = puVar5;
      puVar11 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_c0);
    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
    if ((iVar3 == 0) || (iVar3 = *(int *)(puVar5 + 0xc), iVar3 == 0)) {
      iVar3 = 0;
      puVar11 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar5,puVar9);
    }
    else {
      puVar4 = *(undefined **)(puVar5 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar3);
      FUN_00027a8c/*=Py_INCREF*/(puVar4);
      FUN_00026bb0/*=Py_DECREF*/(puVar5);
      puVar11 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar4,iVar3,puVar9);
      puVar5 = puVar4;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar3);
    if (puVar11 == (undefined *)0x0) {
      local_bc = (undefined *)0xc739;
      local_b8 = 0x53a;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = puVar5;
      puVar5 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      goto LAB_000858cc;
    }
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  local_bc = puVar11;
LAB_00087378:
  puVar4 = local_bc;
  FUN_00027104/*=Py_XDECREF*/(local_a8);
  puVar5 = (undefined *)PyList_New(0);
  if (puVar5 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc766;
    local_b8 = 0x53b;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
  }
  else {
    FUN_00027a8c/*=Py_INCREF*/(puVar9);
    for (iVar3 = 0; iVar3 < *(int *)(puVar9 + 8); iVar3 = iVar3 + 1) {
      iVar6 = *(int *)(*(int *)(puVar9 + 0xc) + iVar3 * 4);
      FUN_00027a8c/*=Py_INCREF*/(iVar6);
      FUN_00027104/*=Py_XDECREF*/(local_a4);
      puVar7 = (undefined *)PyTuple_New(2);
      local_a4 = iVar6;
      if (puVar7 == (undefined *)0x0) {
        local_a8 = local_bc;
        local_bc = (undefined *)0xc773;
        local_b8 = 0x53b;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar11 = puVar9;
        local_c0 = (undefined *)0x0;
        goto LAB_000858cc;
      }
      FUN_00027a8c/*=Py_INCREF*/(iVar6);
      uVar19 = DAT_0015cca0;
      *(int *)(puVar7 + 0xc) = iVar6;
      FUN_00027a8c/*=Py_INCREF*/(uVar19);
      *(undefined4 *)(puVar7 + 0x10) = uVar19;
      local_c0 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc2c,puVar7,0);
      if (local_c0 == (undefined *)0x0) {
        local_a8 = local_bc;
        local_bc = (undefined *)0xc77b;
        local_b8 = 0x53b;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar11 = puVar9;
        goto LAB_000858cc;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      puVar7 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,local_c0);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = local_bc;
        local_bc = (undefined *)0xc77e;
        local_b8 = 0x53b;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar11 = puVar9;
        goto LAB_000858cc;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_c0);
      iVar6 = FUN_00027f04(puVar5,puVar7);
      if (iVar6 != 0) {
        local_a8 = local_bc;
        local_bc = (undefined *)0xc781;
        local_b8 = 0x53b;
        puVar16 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar11 = puVar9;
        goto LAB_000858cc;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar9);
    puVar11 = (undefined *)PyUnicode_Join(DAT_0015e7ac/*=,*/,puVar5);
    if (puVar11 == (undefined *)0x0) {
      local_a8 = local_bc;
      local_bc = (undefined *)0xc785;
      local_b8 = 0x53b;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(puVar5);
      puVar5 = (undefined *)PyList_New(0);
      if (puVar5 == (undefined *)0x0) {
        local_a8 = local_bc;
        local_bc = (undefined *)0xc788;
        local_b8 = 0x53b;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(puVar8);
        for (iVar3 = 0; iVar3 < *(int *)(puVar8 + 8); iVar3 = iVar3 + 1) {
          iVar6 = *(int *)(*(int *)(puVar8 + 0xc) + iVar3 * 4);
          FUN_00027a8c/*=Py_INCREF*/(iVar6);
          FUN_00027104/*=Py_XDECREF*/(local_a4);
          local_c0 = (undefined *)PyTuple_New(2);
          local_a4 = iVar6;
          if (local_c0 == (undefined *)0x0) {
            local_a8 = local_bc;
            local_bc = (undefined *)0xc795;
            local_b8 = 0x53b;
            puVar4 = (undefined *)0x0;
            puVar16 = (undefined *)0x0;
            puVar12 = (undefined *)0x0;
            puVar7 = puVar8;
            puVar10 = (undefined *)0x0;
            goto LAB_000858cc;
          }
          FUN_00027a8c/*=Py_INCREF*/(iVar6);
          uVar1 = DAT_0015cca0;
          *(int *)(local_c0 + 0xc) = iVar6;
          FUN_00027a8c/*=Py_INCREF*/(uVar1);
          uVar19 = DAT_0015cc2c;
          *(undefined4 *)(local_c0 + 0x10) = uVar1;
          puVar10 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar19,local_c0,0);
          if (puVar10 == (undefined *)0x0) {
            local_a8 = local_bc;
            local_bc = (undefined *)0xc79d;
            local_b8 = 0x53b;
            puVar4 = (undefined *)0x0;
            puVar16 = (undefined *)0x0;
            puVar12 = (undefined *)0x0;
            puVar7 = puVar8;
            goto LAB_000858cc;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_c0);
          local_c0 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,puVar10);
          if (local_c0 == (undefined *)0x0) {
            local_a8 = local_bc;
            local_bc = (undefined *)0xc7a0;
            local_b8 = 0x53b;
            puVar4 = (undefined *)0x0;
            puVar16 = (undefined *)0x0;
            puVar12 = (undefined *)0x0;
            puVar7 = puVar8;
            goto LAB_000858cc;
          }
          FUN_00026bb0/*=Py_DECREF*/(puVar10);
          iVar6 = FUN_00027f04(puVar5,local_c0);
          if (iVar6 != 0) {
            local_bc = (undefined *)0xc7a3;
            local_b8 = 0x53b;
            puVar16 = (undefined *)0x0;
            local_a8 = puVar4;
            puVar12 = (undefined *)0x0;
            puVar4 = (undefined *)0x0;
            puVar7 = puVar8;
            puVar10 = (undefined *)0x0;
            goto LAB_000858cc;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_c0);
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
        puVar7 = (undefined *)PyUnicode_Join(DAT_0015e7ac/*=,*/,puVar5);
        if (puVar7 == (undefined *)0x0) {
          local_a8 = local_bc;
          local_bc = (undefined *)0xc7a7;
          local_b8 = 0x53b;
          puVar4 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          local_c0 = (undefined *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(puVar5);
          puVar5 = (undefined *)PyList_New(0);
          if (puVar5 != (undefined *)0x0) {
            local_c0 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc6c/*=pro_idxs*/);
            puVar10 = local_c0;
            if (local_c0 == (undefined *)0x0) {
              local_a8 = local_bc;
              local_bc = (undefined *)0xc7ac;
              local_b8 = 0x53b;
              puVar4 = (undefined *)0x0;
              puVar16 = (undefined *)0x0;
              puVar12 = (undefined *)0x0;
              goto LAB_000858cc;
            }
            uVar19 = *(undefined4 *)(local_c0 + 4);
            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyList_Type);
            if ((iVar3 == 0) && (iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyTuple_Type), iVar3 == 0)) {
              puVar10 = (undefined *)PyObject_GetIter(local_c0);
              if (puVar10 == (undefined *)0x0) {
                local_a8 = local_bc;
                local_bc = (undefined *)0xc7b2;
                local_b8 = 0x53b;
                puVar4 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                puVar12 = (undefined *)0x0;
                goto LAB_000858cc;
              }
              local_70 = *(code **)(*(int *)(puVar10 + 4) + 0x70);
              if (local_70 == (code *)0x0) {
                local_bc = (undefined *)0xc7b4;
                local_b8 = 0x53b;
                local_a8 = puVar4;
                puVar4 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                puVar12 = (undefined *)0x0;
                goto LAB_000858cc;
              }
              local_ac = (undefined *)0xffffffff;
            }
            else {
              FUN_00027a8c/*=Py_INCREF*/(local_c0);
              local_ac = (undefined *)0x0;
              local_70 = (code *)0x0;
            }
            FUN_00026bb0/*=Py_DECREF*/(local_c0);
            do {
              if (local_70 == (code *)0x0) {
                iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar10 + 4),&PyList_Type);
                if (iVar3 == 0) {
                  if (*(int *)(puVar10 + 8) <= (int)local_ac) goto LAB_000878a4;
                  iVar3 = *(int *)(puVar10 + (int)local_ac * 4 + 0xc);
                }
                else {
                  if (*(int *)(puVar10 + 8) <= (int)local_ac) goto LAB_000878a4;
                  iVar3 = *(int *)(*(int *)(puVar10 + 0xc) + (int)local_ac * 4);
                }
                FUN_00027a8c/*=Py_INCREF*/(iVar3);
                local_ac = (undefined *)((int)local_ac + 1);
              }
              else {
                iVar3 = (*local_70)(puVar10);
                if (iVar3 == 0) goto code_r0x00087878;
              }
              FUN_00027104/*=Py_XDECREF*/(local_a4);
              local_c0 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(iVar3,2,0);
              local_a4 = iVar3;
              if (local_c0 == (undefined *)0x0) {
                local_a8 = local_bc;
                local_bc = (undefined *)0xc7d8;
                local_b8 = 0x53b;
                puVar4 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                puVar12 = (undefined *)0x0;
                local_ac = puVar9;
                goto LAB_000858cc;
              }
              puVar12 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,local_c0);
              if (puVar12 == (undefined *)0x0) {
                local_a8 = local_bc;
                local_bc = (undefined *)0xc7da;
                local_b8 = 0x53b;
                puVar4 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                local_ac = puVar9;
                goto LAB_000858cc;
              }
              FUN_00026bb0/*=Py_DECREF*/(local_c0);
              iVar3 = FUN_00027f04(puVar5,puVar12);
              if (iVar3 != 0) {
                local_a8 = local_bc;
                local_bc = (undefined *)0xc7dd;
                local_b8 = 0x53b;
                puVar16 = (undefined *)0x0;
                local_c0 = (undefined *)0x0;
                puVar4 = (undefined *)0x0;
                local_ac = puVar9;
                goto LAB_000858cc;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar12);
            } while( true );
          }
          local_a8 = local_bc;
          local_bc = (undefined *)0xc7aa;
          local_b8 = 0x53b;
          puVar4 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          local_c0 = (undefined *)0x0;
        }
      }
    }
  }
  goto LAB_000858cc;
code_r0x00087878:
  iVar3 = PyErr_Occurred();
  if (iVar3 != 0) {
    iVar3 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar3,PyExc_StopIteration);
    if (iVar3 == 0) {
      local_a8 = local_bc;
      local_bc = (undefined *)0xc7d0;
      local_b8 = 0x53b;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      local_ac = puVar9;
      goto LAB_000858cc;
    }
    PyErr_Clear();
  }
LAB_000878a4:
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  puVar10 = (undefined *)PyUnicode_Join(DAT_0015e7ac/*=,*/,puVar5);
  if (puVar10 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc7e1;
    local_b8 = 0x53b;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  puVar5 = (undefined *)PyTuple_New(4);
  if (puVar5 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc7e4;
    local_b8 = 0x53b;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00027a8c/*=Py_INCREF*/(local_bc);
  *(undefined **)(puVar5 + 0x14) = puVar7;
  *(undefined **)(puVar5 + 0x18) = puVar10;
  *(undefined **)(puVar5 + 0xc) = local_bc;
  *(undefined **)(puVar5 + 0x10) = puVar11;
  puVar10 = (undefined *)PyUnicode_Format(DAT_0015e7b0/*=bst_z=%.3f bst_zps=[%s] pro_zs=[%s] pro_idxs=[%s]*/,puVar5);
  if (puVar10 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc7f2;
    local_b8 = 0x53b;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  iVar3 = FUN_00027ea4(local_7c,puVar10);
  if (iVar3 == -1) {
    local_bc = (undefined *)0xc7f5;
    local_b8 = 0x53b;
    local_a8 = puVar4;
    puVar16 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
  if (puVar5 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc7ff;
    local_b8 = 0x53c;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar5,DAT_0015e3ec/*=get_position*/);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc801;
    local_b8 = 0x53c;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),&PyMethod_Type);
  if ((iVar3 == 0) || (iVar3 = *(int *)(puVar7 + 0xc), iVar3 == 0)) {
    iVar3 = 0;
    puVar16 = (undefined *)FUN_0004adcc(puVar7);
  }
  else {
    puVar10 = *(undefined **)(puVar7 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar3);
    FUN_00027a8c/*=Py_INCREF*/(puVar10);
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
    puVar16 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar10,iVar3);
    puVar7 = puVar10;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  if (puVar16 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc810;
    local_b8 = 0x53c;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(local_a0);
  puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
  local_a0 = puVar16;
  if (puVar10 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc81d;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar10,DAT_0015e7b4/*=set_position*/);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc81f;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  puVar10 = (undefined *)FUN_0002a7b4(puVar16,0,2,0,0,&DAT_0015d0b8,0,1);
  if (puVar10 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc822;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar5 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar16,2,0);
  if (puVar5 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc824;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar11 = (undefined *)PyNumber_Subtract(puVar5,local_bc);
  if (puVar11 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc826;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  puVar5 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar16,3,0);
  if (puVar5 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc829;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar12 = (undefined *)PyList_New(2);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc82b;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar15 = *(undefined4 **)(puVar12 + 0xc);
  puVar15[1] = puVar5;
  *puVar15 = puVar11;
  puVar5 = (undefined *)PyNumber_Add(puVar10,puVar12);
  if (puVar5 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc833;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  puVar12 = (undefined *)PyTuple_New(1);
  if (puVar12 == (undefined *)0x0) {
    local_c0 = (undefined *)0x0;
    local_a8 = local_bc;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_bc = (undefined *)0xc837;
    local_b8 = 0x53d;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  *(undefined **)(puVar12 + 0xc) = puVar5;
  puVar5 = (undefined *)PyDict_New();
  if (puVar5 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc83c;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar10 = (undefined *)PyList_New(1);
  uVar19 = DAT_0015d0b4;
  if (puVar10 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc83e;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00027a8c/*=Py_INCREF*/(DAT_0015d0b4);
  **(undefined4 **)(puVar10 + 0xc) = uVar19;
  iVar3 = PyDict_SetItem(puVar5,DAT_0015e7b8/*=homing_axes*/,puVar10);
  if (iVar3 < 0) {
    local_bc = (undefined *)0xc843;
    local_b8 = 0x53d;
    puVar16 = (undefined *)0x0;
    local_a8 = puVar4;
    puVar4 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar7,puVar12,puVar5);
  if (iVar3 == 0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc845;
    local_b8 = 0x53d;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
  if (puVar10 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc853;
    local_b8 = 0x53e;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar5 = (undefined *)PyDict_New();
  if (puVar5 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc855;
    local_b8 = 0x53e;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar12 = (undefined *)PyNumber_Multiply(local_b4,param_2);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc857;
    local_b8 = 0x53e;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar7 = (undefined *)PyNumber_Add(puVar12,local_98);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc859;
    local_b8 = 0x53e;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  puVar12 = (undefined *)FUN_0002a030(puVar7,DAT_0015ccc4,1,0);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc85c;
    local_b8 = 0x53e;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar16 = DAT_0015e7bc/*=\nTry Times=%d\n*/;
  if (DAT_0015e7bc/*=\nTry Times=%d\n*/ == &_Py_NoneStruct) {
LAB_00087e18:
    puVar7 = (undefined *)PyNumber_Remainder(puVar16,puVar12);
  }
  else {
    iVar6 = *(int *)(puVar12 + 4);
    iVar3 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar3 != 0) && (iVar3 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar3 == 0))
    goto LAB_00087e18;
    puVar7 = (undefined *)PyUnicode_Format(puVar16,puVar12);
  }
  if (puVar7 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc85f;
    local_b8 = 0x53e;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  puVar12 = (undefined *)PyUnicode_Join(DAT_0015e1b0/*=\n*/,local_7c);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc862;
    local_b8 = 0x53e;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar11 = (undefined *)PyNumber_Add(puVar7,puVar12);
  if (puVar11 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc864;
    local_b8 = 0x53e;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  iVar3 = PyDict_SetItem(puVar5,DAT_0015d69c/*=msg*/,puVar11);
  if (iVar3 < 0) {
    puVar16 = (undefined *)0x0;
    local_a8 = local_bc;
    local_bc = (undefined *)0xc868;
    local_b8 = 0x53e;
    local_c0 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar11);
  iVar3 = PyDict_SetItem(puVar5,DAT_0015d6a8/*=force*/,&_Py_TrueStruct);
  if (iVar3 < 0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc86a;
    local_b8 = 0x53e;
    puVar16 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar10,DAT_0015d14c,puVar5);
  if (iVar3 == 0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc86b;
    local_b8 = 0x53e;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  if (*(int *)(puVar9 + 8) == -1) {
    local_bc = (undefined *)0xc878;
    local_b8 = 0x53f;
    puVar16 = (undefined *)0x0;
    local_a8 = puVar4;
    local_c0 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  if (*(int *)(puVar9 + 8) == 0) goto LAB_000866c4;
  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_bc + 4),&PyLong_Type);
  if (iVar3 == 0) {
    puVar11 = (undefined *)PyNumber_Absolute(local_bc);
LAB_00087e2c:
    if (puVar11 == (undefined *)0x0) {
      local_a8 = local_bc;
      local_bc = (undefined *)0xc87f;
      local_b8 = 0x53f;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar5 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      local_ac = puVar9;
      goto LAB_000858cc;
    }
  }
  else {
    if (*(int *)(local_bc + 8) < 0) {
      puVar11 = (undefined *)FUN_00027a50(local_bc);
      goto LAB_00087e2c;
    }
    FUN_00027a8c/*=Py_INCREF*/();
    puVar11 = local_bc;
  }
  puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e7c0/*=g28_prec*/);
  if (puVar5 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc881;
    local_b8 = 0x53f;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  puVar10 = (undefined *)PyObject_RichCompare(puVar11,puVar5,1);
  if (puVar10 == (undefined *)0x0) {
    local_a8 = local_bc;
    local_bc = (undefined *)0xc883;
    local_b8 = 0x53f;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar11);
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar10);
  if (iVar3 < 0) {
    local_bc = (undefined *)0xc886;
    local_b8 = 0x53f;
    puVar16 = (undefined *)0x0;
    local_a8 = puVar4;
    local_c0 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_ac = puVar9;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  if (iVar3 != 0) goto code_r0x00087dec;
LAB_000866c4:
  local_a8 = local_bc;
  local_ac = puVar9;
  goto LAB_000860dc;
code_r0x00087dec:
  local_a8 = local_bc;
  local_ac = puVar9;
LAB_00086738:
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  if (local_98 == (undefined *)0x0) {
    FUN_00026758(&DAT_00143230);
    local_c0 = local_98;
    local_bc = (undefined *)0xc8b0;
    local_b8 = 0x542;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar2 = (undefined *)FUN_0002a26c(param_2,DAT_0015ccc4,1,0);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8b1;
    local_b8 = 0x542;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar10 = (undefined *)PyObject_RichCompare(local_98,puVar2,5);
  if (puVar10 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8b3;
    local_b8 = 0x542;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar10);
  if (iVar3 < 0) {
    local_bc = (undefined *)0xc8b5;
    local_b8 = 0x542;
    puVar16 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  if (iVar3 == 0) {
    local_bc = (undefined *)local_b4;
    goto LAB_00086660;
  }
  puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6c0/*=check_reise*/);
  if (puVar10 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8c0;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cf4c/*=accu_g28_retry_times*/);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8c2;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar5 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar5 = (undefined *)FUN_0002a26c(puVar2,DAT_0015ccc4,1,0);
  if (puVar5 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8c4;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  puVar2 = (undefined *)PyObject_RichCompare(local_b4,puVar5,5);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8c7;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e7cc && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e7c8
     ) {
    if (DAT_0015e7d0 == (undefined *)0x0) {
      puVar5 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd6c/*=PR_ERR_CODE_G28_Z_DETECTION_TIMEOUT*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      puVar5 = DAT_0015e7d0;
    }
  }
  else {
    puVar5 = (undefined *)FUN_000283f4(DAT_0015dd6c/*=PR_ERR_CODE_G28_Z_DETECTION_TIMEOUT*/,&DAT_0015e7c8);
  }
  if (puVar5 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8c9;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar11 = (undefined *)PyTuple_New(3);
  if (puVar11 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8cb;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  *(undefined **)(puVar11 + 0xc) = puVar2;
  FUN_00027a8c/*=Py_INCREF*/(DAT_0015e7d4/*=G28_RETRY_TIMEOUT*/);
  uVar19 = DAT_0015e7d4/*=G28_RETRY_TIMEOUT*/;
  *(undefined **)(puVar11 + 0x14) = puVar5;
  *(undefined4 *)(puVar11 + 0x10) = uVar19;
  puVar5 = (undefined *)PyDict_New();
  if (puVar5 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8d6;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015e7d8/*=ACCURACY G28 retry out of:{} times still error!!*/,DAT_0015dc74/*=format*/);
  if (puVar12 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8d8;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cf54/*=g28_retry_times*/);
  if (iVar3 == 0) {
    local_bc = (undefined *)0xc8da;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar12 + 4),&PyMethod_Type);
  if ((iVar6 == 0) || (iVar6 = *(int *)(puVar12 + 0xc), iVar6 == 0)) {
    iVar6 = 0;
    puVar2 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar12,iVar3);
  }
  else {
    puVar4 = *(undefined **)(puVar12 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar6);
    FUN_00027a8c/*=Py_INCREF*/(puVar4);
    FUN_00026bb0/*=Py_DECREF*/(puVar12);
    puVar2 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar4,iVar6,iVar3);
    puVar12 = puVar4;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8e9;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  puVar12 = (undefined *)PyList_New(1);
  if (puVar12 == (undefined *)0x0) {
    local_bc = (undefined *)0xc8ec;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  **(undefined4 **)(puVar12 + 0xc) = puVar2;
  iVar3 = PyDict_SetItem(puVar5,DAT_0015d44c/*=vals*/,puVar12);
  if (iVar3 < 0) {
    local_bc = (undefined *)0xc8f1;
    local_b8 = 0x544;
    puVar16 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar10,puVar11,puVar5);
  if (iVar3 == 0) {
    local_bc = (undefined *)0xc8f3;
    local_b8 = 0x544;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  FUN_00026bb0/*=Py_DECREF*/(puVar11);
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  if (puVar5 == (undefined *)0x0) {
    local_bc = (undefined *)0xc901;
    local_b8 = 0x545;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar11 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc88/*=g28_temp*/);
  puVar2 = DAT_0015e7dc/*=NOZZLE_CLEAR HOT_MIN_TEMP=%.2f*/;
  if (puVar11 == (undefined *)0x0) {
    local_bc = (undefined *)0xc903;
    local_b8 = 0x545;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  if (DAT_0015e7dc/*=NOZZLE_CLEAR HOT_MIN_TEMP=%.2f*/ == &_Py_NoneStruct) {
LAB_00088550:
    iVar3 = PyNumber_Remainder(puVar2,puVar11);
  }
  else {
    iVar6 = *(int *)(puVar11 + 4);
    iVar3 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar3 != 0) && (iVar3 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar3 == 0))
    goto LAB_00088550;
    iVar3 = PyUnicode_Format(puVar2,puVar11);
  }
  if (iVar3 == 0) {
    local_bc = (undefined *)0xc905;
    local_b8 = 0x545;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar11);
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
  if ((iVar6 == 0) || (iVar6 = *(int *)(puVar5 + 0xc), iVar6 == 0)) {
    iVar6 = 0;
    iVar18 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar5,iVar3);
  }
  else {
    puVar2 = *(undefined **)(puVar5 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar6);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar5);
    iVar18 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar6,iVar3);
    puVar5 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  if (iVar18 == 0) {
    local_bc = (undefined *)0xc915;
    local_b8 = 0x545;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar5);
  FUN_00026bb0/*=Py_DECREF*/(iVar18);
  puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
  if (puVar5 == (undefined *)0x0) {
    local_bc = (undefined *)0xc921;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar11 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
  if (puVar11 == (undefined *)0x0) {
    local_bc = (undefined *)0xc923;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar11,DAT_0015e3ec/*=get_position*/);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc925;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar11);
  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar2 + 4),&PyMethod_Type);
  if ((iVar3 == 0) || (iVar3 = *(int *)(puVar2 + 0xc), iVar3 == 0)) {
    iVar3 = 0;
    puVar10 = (undefined *)FUN_0004adcc(puVar2);
  }
  else {
    puVar4 = *(undefined **)(puVar2 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar3);
    FUN_00027a8c/*=Py_INCREF*/(puVar4);
    FUN_00026bb0/*=Py_DECREF*/(puVar2);
    puVar10 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar4,iVar3);
    puVar2 = puVar4;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  if (puVar10 == (undefined *)0x0) {
    local_bc = (undefined *)0xc934;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  puVar2 = (undefined *)FUN_0002a7b4(puVar10,0,2,0,0,&DAT_0015d0b8,0,1);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc937;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
  if (puVar10 == (undefined *)0x0) {
    local_bc = (undefined *)0xc93a;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar11 = (undefined *)PyList_New(1);
  if (puVar11 == (undefined *)0x0) {
    local_bc = (undefined *)0xc93c;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  **(undefined4 **)(puVar11 + 0xc) = puVar10;
  puVar10 = (undefined *)PyNumber_Add(puVar2,puVar11);
  if (puVar10 == (undefined *)0x0) {
    local_bc = (undefined *)0xc941;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  FUN_00026bb0/*=Py_DECREF*/(puVar11);
  puVar11 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
  if (puVar11 == (undefined *)0x0) {
    local_bc = (undefined *)0xc945;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar11,DAT_0015cd60/*=speed*/);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc947;
    local_b8 = 0x546;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar11);
  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
  puVar4 = puVar5;
  if (iVar3 == 0) {
    iVar3 = 0;
    puVar11 = (undefined *)0x0;
  }
  else {
    puVar11 = *(undefined **)(puVar5 + 0xc);
    if (puVar11 == (undefined *)0x0) {
      iVar3 = 0;
    }
    else {
      puVar4 = *(undefined **)(puVar5 + 8);
      FUN_00027a8c/*=Py_INCREF*/(puVar11);
      FUN_00027a8c/*=Py_INCREF*/(puVar4);
      iVar3 = 1;
      FUN_00026bb0/*=Py_DECREF*/(puVar5);
    }
  }
  iVar18 = iVar3 + 2;
  uVar19 = *(undefined4 *)(puVar4 + 4);
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyFunction_Type);
  puVar5 = puVar4;
  if (iVar6 == 0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyCFunction_Type);
    if (((iVar6 != 0) || (iVar6 = PyType_IsSubtype(uVar19,&PyCFunction_Type), iVar6 != 0)) &&
       ((*(uint *)(*(int *)(puVar4 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_34[0] = puVar10;
      local_34[1] = puVar2;
      iVar3 = FUN_000260b8(puVar4,local_34 + -iVar3,iVar18);
      if (iVar3 == 0) {
        local_bc = (undefined *)0xc963;
        local_b8 = 0x546;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        goto LAB_000858cc;
      }
      goto LAB_00088670;
    }
    puVar7 = (undefined *)PyTuple_New(iVar18);
    if (puVar7 == (undefined *)0x0) {
      local_bc = (undefined *)0xc96b;
      local_b8 = 0x546;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    if (puVar11 != (undefined *)0x0) {
      *(undefined **)(puVar7 + 0xc) = puVar11;
    }
    *(undefined **)(puVar7 + iVar3 * 4 + 0x10) = puVar2;
    *(undefined **)(puVar7 + iVar3 * 4 + 0xc) = puVar10;
    iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar4,puVar7,0);
    if (iVar3 == 0) {
      local_bc = (undefined *)0xc976;
      local_b8 = 0x546;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      goto LAB_000858cc;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
  }
  else {
    local_34[0] = puVar10;
    local_34[1] = puVar2;
    iVar3 = FUN_0002e684(puVar4,local_34 + -iVar3,iVar18);
    if (iVar3 == 0) {
      local_bc = (undefined *)0xc959;
      local_b8 = 0x546;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      goto LAB_000858cc;
    }
LAB_00088670:
    FUN_00027104/*=Py_XDECREF*/(puVar11);
    FUN_00026bb0/*=Py_DECREF*/(puVar10);
    FUN_00026bb0/*=Py_DECREF*/(puVar2);
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  puVar5 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
  if (puVar5 == (undefined *)0x0) {
    local_bc = (undefined *)0xc984;
    local_b8 = 0x547;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar7 = (undefined *)FUN_0002a7b4(local_a0,0,2,0,0,&DAT_0015d0b8,0,1);
  if (puVar7 == (undefined *)0x0) {
    local_bc = (undefined *)0xc986;
    local_b8 = 0x547;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc988;
    local_b8 = 0x547;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  puVar10 = (undefined *)PyList_New(1);
  if (puVar10 == (undefined *)0x0) {
    local_bc = (undefined *)0xc98a;
    local_b8 = 0x547;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  **(undefined4 **)(puVar10 + 0xc) = puVar2;
  puVar2 = (undefined *)PyNumber_Add(puVar7,puVar10);
  if (puVar2 == (undefined *)0x0) {
    local_bc = (undefined *)0xc98f;
    local_b8 = 0x547;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  puVar10 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b0/*=rdy_sped*/);
  if (puVar10 == (undefined *)0x0) {
    local_bc = (undefined *)0xc993;
    local_b8 = 0x547;
    puVar4 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    local_c0 = (undefined *)0x0;
    goto LAB_000858cc;
  }
  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar5 + 4),&PyMethod_Type);
  puVar4 = puVar5;
  if (iVar3 == 0) {
    iVar3 = 0;
    puVar7 = (undefined *)0x0;
  }
  else {
    puVar7 = *(undefined **)(puVar5 + 0xc);
    if (puVar7 == (undefined *)0x0) {
      iVar3 = 0;
    }
    else {
      puVar4 = *(undefined **)(puVar5 + 8);
      FUN_00027a8c/*=Py_INCREF*/(puVar7);
      FUN_00027a8c/*=Py_INCREF*/(puVar4);
      iVar3 = 1;
      FUN_00026bb0/*=Py_DECREF*/(puVar5);
    }
  }
  uVar19 = *(undefined4 *)(puVar4 + 4);
  iVar18 = iVar3 + 2;
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyFunction_Type);
  puVar5 = puVar4;
  if (iVar6 == 0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar19,&PyCFunction_Type);
    if (((iVar6 == 0) && (iVar6 = PyType_IsSubtype(uVar19,&PyCFunction_Type), iVar6 == 0)) ||
       ((*(uint *)(*(int *)(puVar4 + 8) + 8) & 0xffffff8d) != 0x80)) {
      puVar11 = (undefined *)PyTuple_New(iVar18);
      if (puVar11 == (undefined *)0x0) {
        local_bc = (undefined *)0xc9b6;
        local_b8 = 0x547;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        goto LAB_000858cc;
      }
      if (puVar7 != (undefined *)0x0) {
        *(undefined **)(puVar11 + 0xc) = puVar7;
      }
      *(undefined **)(puVar11 + iVar3 * 4 + 0xc) = puVar2;
      *(undefined **)(puVar11 + iVar3 * 4 + 0x10) = puVar10;
      iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar4,puVar11,0);
      if (iVar3 == 0) {
        local_bc = (undefined *)0xc9c1;
        local_b8 = 0x547;
        puVar4 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        local_c0 = (undefined *)0x0;
        goto LAB_000858cc;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar11);
      goto LAB_0008890c;
    }
    local_34[0] = puVar2;
    local_34[1] = puVar10;
    iVar3 = FUN_000260b8(puVar4,local_34 + -iVar3,iVar18);
    if (iVar3 == 0) {
      local_bc = (undefined *)0xc9ae;
      local_b8 = 0x547;
      puVar4 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar11 = (undefined *)0x0;
      local_c0 = (undefined *)0x0;
      goto LAB_000858cc;
    }
  }
  else {
    local_34[0] = puVar2;
    local_34[1] = puVar10;
    iVar3 = FUN_0002e684(puVar4,local_34 + -iVar3,iVar18);
    if (iVar3 == 0) goto code_r0x000887ec;
  }
  FUN_00027104/*=Py_XDECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
LAB_0008890c:
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  local_bc = (undefined *)local_b4;
  goto LAB_00085ff4;
code_r0x000887ec:
  local_bc = (undefined *)0xc9a4;
  local_b8 = 0x547;
  puVar4 = (undefined *)0x0;
  puVar16 = (undefined *)0x0;
  puVar12 = (undefined *)0x0;
  puVar11 = (undefined *)0x0;
  local_c0 = (undefined *)0x0;
LAB_000858cc:
  FUN_00027104/*=Py_XDECREF*/(puVar2);
  FUN_00027104/*=Py_XDECREF*/(puVar7);
  FUN_00027104/*=Py_XDECREF*/(puVar5);
  FUN_00027104/*=Py_XDECREF*/(local_b0);
  puVar2 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar4);
  FUN_00027104/*=Py_XDECREF*/(local_c0);
  FUN_00027104/*=Py_XDECREF*/(puVar12);
  FUN_00027104/*=Py_XDECREF*/(puVar10);
  FUN_00027104/*=Py_XDECREF*/(puVar11);
  FUN_00027104/*=Py_XDECREF*/(puVar16);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.prec_get_zeor_z",local_bc,local_b8,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_00085590:
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  FUN_00027104/*=Py_XDECREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(local_b4);
  FUN_00027104/*=Py_XDECREF*/(local_98);
  FUN_00027104/*=Py_XDECREF*/(local_9c);
  FUN_00027104/*=Py_XDECREF*/(local_94);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(local_90);
  FUN_00027104/*=Py_XDECREF*/(local_8c);
  FUN_00027104/*=Py_XDECREF*/(local_ac);
  FUN_00027104/*=Py_XDECREF*/(local_a8);
  FUN_00027104/*=Py_XDECREF*/(local_88);
  FUN_00027104/*=Py_XDECREF*/(local_a4);
  return puVar2;
}

