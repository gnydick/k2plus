/* FUN_0010d360 @ 0010d360 */

int FUN_0010d360(undefined4 param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined4 *puVar11;
  int iVar12;
  undefined4 uVar13;
  code *pcVar14;
  undefined *puVar15;
  undefined *puVar16;
  code *pcVar17;
  int iVar18;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined *local_ac;
  code *local_a8;
  code *local_a4;
  code *local_a0;
  code *local_9c;
  code *local_98;
  undefined *local_94;
  undefined *local_90;
  undefined *local_8c;
  undefined *local_88;
  undefined *local_84;
  undefined *local_80;
  undefined *local_7c;
  undefined *local_78;
  code *local_74;
  code *local_70;
  undefined *local_6c;
  undefined *local_68;
  undefined *local_64;
  int local_5c;
  code *local_58;
  code *local_54;
  code *local_50;
  undefined *local_40;
  undefined *local_3c;
  undefined *local_38;
  undefined *local_34;
  undefined *local_30 [3];
  
  local_40 = (undefined *)0x0;
  local_3c = (undefined *)0x0;
  local_38 = (undefined *)0x0;
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e168/*=cmd_read*/);
  if (puVar4 == (undefined *)0x0) {
    local_b4 = 0x20e9;
    local_b0 = 0x87;
    puVar15 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a8 = (code *)0x0;
    local_a4 = (code *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_64 = (undefined *)0x0;
  }
  else {
    local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015e014/*=send*/);
    if (local_38 == (undefined *)0x0) {
      local_b4 = 0x20eb;
      local_b0 = 0x87;
      puVar15 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a8 = (code *)0x0;
      local_a4 = (code *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
      local_64 = (undefined *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
      if (puVar4 == (undefined *)0x0) {
        local_b4 = 0x20ee;
        local_b0 = 0x87;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (code *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        local_7c = (undefined *)0x0;
        local_78 = (undefined *)0x0;
        local_6c = (undefined *)0x0;
        local_68 = (undefined *)0x0;
        local_64 = (undefined *)0x0;
      }
      else {
        iVar5 = PyList_New(5);
        if (iVar5 == 0) {
          local_b4 = 0x20f0;
          local_b0 = 0x87;
          puVar15 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a8 = (code *)0x0;
          local_a4 = (code *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_94 = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          local_7c = (undefined *)0x0;
          local_78 = (undefined *)0x0;
          local_6c = (undefined *)0x0;
          local_68 = (undefined *)0x0;
          local_64 = (undefined *)0x0;
        }
        else {
          **(undefined4 **)(iVar5 + 0xc) = puVar4;
          uVar13 = DAT_0015d0b4;
          FUN_00027a8c/*=Py_INCREF*/(DAT_0015d0b4);
          puVar4 = DAT_0015cc98;
          *(undefined4 *)(*(int *)(iVar5 + 0xc) + 4) = uVar13;
          FUN_00027a8c/*=Py_INCREF*/(puVar4);
          *(undefined **)(*(int *)(iVar5 + 0xc) + 8) = puVar4;
          FUN_00027a8c/*=Py_INCREF*/();
          *(undefined **)(*(int *)(iVar5 + 0xc) + 0xc) = puVar4;
          FUN_00027a8c/*=Py_INCREF*/();
          puVar15 = local_38;
          *(undefined **)(*(int *)(iVar5 + 0xc) + 0x10) = puVar4;
          iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_38 + 4),&PyMethod_Type);
          if ((iVar6 == 0) || (iVar6 = *(int *)(puVar15 + 0xc), iVar6 == 0)) {
            iVar6 = 0;
            local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar15,iVar5);
          }
          else {
            puVar15 = *(undefined **)(puVar15 + 8);
            FUN_00027a8c/*=Py_INCREF*/(iVar6);
            FUN_00027a8c/*=Py_INCREF*/(puVar15);
            puVar4 = local_38;
            local_38 = puVar15;
            FUN_00026bb0/*=Py_DECREF*/(puVar4);
            local_3c = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_38,iVar6,iVar5);
          }
          FUN_00027104/*=Py_XDECREF*/(iVar6);
          FUN_00026bb0/*=Py_DECREF*/(iVar5);
          local_7c = local_3c;
          if (local_3c == (undefined *)0x0) {
            local_88 = local_3c;
            local_8c = local_3c;
            local_80 = local_3c;
            local_78 = local_3c;
            local_9c = (code *)local_3c;
            local_a0 = (code *)local_3c;
            local_ac = local_3c;
            local_98 = (code *)local_3c;
            local_a4 = (code *)local_3c;
            local_a8 = (code *)local_3c;
            local_84 = local_3c;
            local_90 = local_3c;
            local_6c = local_3c;
            local_94 = local_3c;
            local_64 = local_3c;
            local_68 = local_3c;
            local_b4 = 0x210e;
            local_b0 = 0x87;
            puVar15 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            puVar16 = (undefined *)0x0;
            iVar5 = 0;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            pcVar14 = (code *)0x0;
            puVar4 = (undefined *)0x0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(local_38);
            puVar4 = local_3c;
            local_7c = local_3c;
            local_38 = (undefined *)0x0;
            local_3c = (undefined *)0x0;
            iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyDict_Type);
            if (iVar5 == 0) {
              local_68 = (undefined *)PyObject_GetItem(puVar4,DAT_0015d364/*=buf_len*/);
            }
            else {
              local_68 = (undefined *)FUN_00029448(puVar4,DAT_0015d364/*=buf_len*/);
            }
            local_3c = local_68;
            if (local_68 == (undefined *)0x0) {
              local_b4 = 0x211b;
              local_b0 = 0x88;
              puVar15 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar16 = (undefined *)0x0;
              iVar5 = 0;
              puVar9 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              pcVar14 = (code *)0x0;
              puVar4 = (undefined *)0x0;
              local_ac = (undefined *)0x0;
              local_a8 = (code *)0x0;
              local_a4 = (code *)0x0;
              local_a0 = (code *)0x0;
              local_9c = (code *)0x0;
              local_98 = (code *)0x0;
              local_94 = (undefined *)0x0;
              local_90 = (undefined *)0x0;
              local_8c = (undefined *)0x0;
              local_88 = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              local_80 = (undefined *)0x0;
              local_78 = (undefined *)0x0;
              local_6c = (undefined *)0x0;
              local_64 = (undefined *)0x0;
            }
            else {
              iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyDict_Type);
              if (iVar5 == 0) {
                local_64 = (undefined *)PyObject_GetItem(puVar4,DAT_0015d3a0/*=tri_chxs*/);
              }
              else {
                local_64 = (undefined *)FUN_00029448();
              }
              puVar1 = local_3c;
              puVar15 = (undefined *)0x0;
              local_68 = local_3c;
              if (local_64 == (undefined *)0x0) {
                local_b4 = 0x211d;
                local_b0 = 0x88;
                puVar15 = (undefined *)0x0;
                puVar8 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                iVar5 = 0;
                puVar9 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                pcVar14 = (code *)0x0;
                puVar4 = (undefined *)0x0;
                local_ac = (undefined *)0x0;
                local_a8 = (code *)0x0;
                local_a4 = (code *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                local_94 = (undefined *)0x0;
                local_90 = (undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                local_78 = (undefined *)0x0;
                local_6c = (undefined *)0x0;
                local_68 = (undefined *)0x0;
                local_38 = (undefined *)0x0;
              }
              else {
                local_3c = (undefined *)0x0;
                local_38 = (undefined *)0x0;
                local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                if (local_38 == (undefined *)0x0) {
                  local_b4 = 0x212b;
                  local_b0 = 0x8a;
                  puVar15 = (undefined *)0x0;
                  puVar8 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  pcVar14 = (code *)0x0;
                  puVar4 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a8 = (code *)0x0;
                  local_a4 = (code *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  local_94 = (undefined *)0x0;
                  local_90 = (undefined *)0x0;
                  local_8c = (undefined *)0x0;
                  local_88 = (undefined *)0x0;
                  local_84 = (undefined *)0x0;
                  local_80 = (undefined *)0x0;
                  local_78 = (undefined *)0x0;
                  local_6c = (undefined *)0x0;
                }
                else {
                  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_38,DAT_0015e154/*=msg_show*/);
                  if (local_3c == (undefined *)0x0) {
                    local_b4 = 0x212d;
                    local_b0 = 0x8a;
                    puVar15 = (undefined *)0x0;
                    puVar8 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    iVar5 = 0;
                    puVar9 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    pcVar14 = (code *)0x0;
                    puVar4 = (undefined *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a8 = (code *)0x0;
                    local_a4 = (code *)0x0;
                    local_a0 = (code *)0x0;
                    local_9c = (code *)0x0;
                    local_98 = (code *)0x0;
                    local_94 = (undefined *)0x0;
                    local_90 = (undefined *)0x0;
                    local_8c = (undefined *)0x0;
                    local_88 = (undefined *)0x0;
                    local_84 = (undefined *)0x0;
                    local_80 = (undefined *)0x0;
                    local_78 = (undefined *)0x0;
                    local_6c = (undefined *)0x0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(local_38);
                    local_38 = (undefined *)0x0;
                    iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_3c);
                    if (iVar5 < 0) {
                      local_88 = (undefined *)0x0;
                      local_8c = (undefined *)0x0;
                      local_b4 = 0x2130;
                      local_b0 = 0x8a;
                      local_80 = (undefined *)0x0;
                      pcVar14 = (code *)0x0;
                      local_78 = (undefined *)0x0;
                      puVar9 = (undefined *)0x0;
                      local_9c = (code *)0x0;
                      puVar8 = (undefined *)0x0;
                      local_a0 = (code *)0x0;
                      puVar7 = (undefined *)0x0;
                      local_ac = (undefined *)0x0;
                      puVar4 = (undefined *)0x0;
                      local_98 = (code *)0x0;
                      iVar5 = 0;
                      local_a4 = (code *)0x0;
                      puVar16 = (undefined *)0x0;
                      local_a8 = (code *)0x0;
                      local_84 = (undefined *)0x0;
                      local_90 = (undefined *)0x0;
                      local_6c = (undefined *)0x0;
                      local_94 = (undefined *)0x0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(local_3c);
                      local_3c = (undefined *)0x0;
                      if (iVar5 == 0) {
                        local_74 = (code *)0x0;
                        local_78 = (undefined *)0x0;
                        local_6c = (undefined *)0x0;
LAB_0010e054:
                        puVar9 = (undefined *)PyList_New(0);
                        local_94 = local_74;
                        if (puVar9 == (undefined *)0x0) {
                          local_b4 = 0x2347;
                          local_b0 = 0x98;
                          puVar15 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar16 = (undefined *)0x0;
                          iVar5 = 0;
                          puVar7 = (undefined *)0x0;
                          pcVar14 = (code *)0x0;
                          puVar4 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a8 = (code *)0x0;
                          local_a4 = (code *)0x0;
                          local_a0 = (code *)0x0;
                          local_9c = (code *)0x0;
                          local_98 = (code *)0x0;
                          local_90 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          local_88 = (undefined *)0x0;
                          local_84 = (undefined *)0x0;
                          local_80 = (undefined *)0x0;
                        }
                        else {
                          puVar8 = (undefined *)PyList_New(0);
                          if (puVar8 == (undefined *)0x0) {
                            local_b4 = 0x2349;
                            local_b0 = 0x98;
                            puVar15 = (undefined *)0x0;
                            puVar16 = (undefined *)0x0;
                            iVar5 = 0;
                            puVar7 = (undefined *)0x0;
                            pcVar14 = (code *)0x0;
                            puVar4 = (undefined *)0x0;
                            local_ac = (undefined *)0x0;
                            local_a8 = (code *)0x0;
                            local_a4 = (code *)0x0;
                            local_a0 = (code *)0x0;
                            local_9c = (code *)0x0;
                            local_98 = (code *)0x0;
                            local_90 = (undefined *)0x0;
                            local_8c = (undefined *)0x0;
                            local_88 = (undefined *)0x0;
                            local_84 = (undefined *)0x0;
                            local_80 = (undefined *)0x0;
                          }
                          else {
                            local_3c = (undefined *)PyList_New(0);
                            if (local_3c == (undefined *)0x0) {
                              local_b4 = 0x234b;
                              local_b0 = 0x98;
                              puVar15 = (undefined *)0x0;
                              puVar16 = (undefined *)0x0;
                              iVar5 = 0;
                              puVar7 = (undefined *)0x0;
                              pcVar14 = (code *)0x0;
                              puVar4 = (undefined *)0x0;
                              local_ac = (undefined *)0x0;
                              local_a8 = (code *)0x0;
                              local_a4 = (code *)0x0;
                              local_a0 = (code *)0x0;
                              local_9c = (code *)0x0;
                              local_98 = (code *)0x0;
                              local_90 = (undefined *)0x0;
                              local_8c = (undefined *)0x0;
                              local_88 = (undefined *)0x0;
                              local_84 = (undefined *)0x0;
                              local_80 = (undefined *)0x0;
                            }
                            else {
                              puVar7 = (undefined *)PyList_New(0);
                              if (puVar7 == (undefined *)0x0) {
                                local_b4 = 0x234d;
                                local_b0 = 0x98;
                                puVar15 = (undefined *)0x0;
                                puVar16 = (undefined *)0x0;
                                iVar5 = 0;
                                pcVar14 = (code *)0x0;
                                puVar4 = (undefined *)0x0;
                                local_ac = (undefined *)0x0;
                                local_a8 = (code *)0x0;
                                local_a4 = (code *)0x0;
                                local_a0 = (code *)0x0;
                                local_9c = (code *)0x0;
                                local_98 = (code *)0x0;
                                local_90 = (undefined *)0x0;
                                local_8c = (undefined *)0x0;
                                local_88 = (undefined *)0x0;
                                local_84 = (undefined *)0x0;
                                local_80 = (undefined *)0x0;
                              }
                              else {
                                local_38 = (undefined *)PyList_New(4);
                                puVar4 = local_3c;
                                if (local_38 == (undefined *)0x0) {
                                  local_b4 = 0x234f;
                                  local_b0 = 0x98;
                                  puVar15 = (undefined *)0x0;
                                  puVar16 = (undefined *)0x0;
                                  iVar5 = 0;
                                  pcVar14 = (code *)0x0;
                                  puVar4 = (undefined *)0x0;
                                  local_ac = (undefined *)0x0;
                                  local_a8 = (code *)0x0;
                                  local_a4 = (code *)0x0;
                                  local_a0 = (code *)0x0;
                                  local_9c = (code *)0x0;
                                  local_98 = (code *)0x0;
                                  local_90 = (undefined *)0x0;
                                  local_8c = (undefined *)0x0;
                                  local_88 = (undefined *)0x0;
                                  local_84 = (undefined *)0x0;
                                  local_80 = (undefined *)0x0;
                                }
                                else {
                                  puVar15 = (undefined *)0x0;
                                  **(undefined4 **)(local_38 + 0xc) = puVar9;
                                  iVar5 = *(int *)(local_38 + 0xc);
                                  local_3c = (undefined *)0x0;
                                  *(undefined **)(iVar5 + 0xc) = puVar7;
                                  *(undefined **)(iVar5 + 4) = puVar8;
                                  *(undefined **)(iVar5 + 8) = puVar4;
                                  puVar7 = (undefined *)PyList_New(0);
                                  if (puVar7 == (undefined *)0x0) {
                                    local_b4 = 0x235d;
                                    local_b0 = 0x98;
                                    puVar15 = (undefined *)0x0;
                                    puVar8 = (undefined *)0x0;
                                    puVar16 = (undefined *)0x0;
                                    iVar5 = 0;
                                    puVar9 = (undefined *)0x0;
                                    pcVar14 = (code *)0x0;
                                    puVar4 = (undefined *)0x0;
                                    local_ac = (undefined *)0x0;
                                    local_a8 = (code *)0x0;
                                    local_a4 = (code *)0x0;
                                    local_a0 = (code *)0x0;
                                    local_9c = (code *)0x0;
                                    local_98 = (code *)0x0;
                                    local_90 = (undefined *)0x0;
                                    local_8c = (undefined *)0x0;
                                    local_88 = (undefined *)0x0;
                                    local_84 = (undefined *)0x0;
                                    local_80 = (undefined *)0x0;
                                  }
                                  else {
                                    local_3c = (undefined *)PyList_New(0);
                                    if (local_3c == (undefined *)0x0) {
                                      local_b4 = 0x235f;
                                      local_b0 = 0x98;
                                      puVar15 = (undefined *)0x0;
                                      puVar8 = (undefined *)0x0;
                                      puVar16 = (undefined *)0x0;
                                      iVar5 = 0;
                                      puVar9 = (undefined *)0x0;
                                      pcVar14 = (code *)0x0;
                                      puVar4 = (undefined *)0x0;
                                      local_ac = (undefined *)0x0;
                                      local_a8 = (code *)0x0;
                                      local_a4 = (code *)0x0;
                                      local_a0 = (code *)0x0;
                                      local_9c = (code *)0x0;
                                      local_98 = (code *)0x0;
                                      local_90 = (undefined *)0x0;
                                      local_8c = (undefined *)0x0;
                                      local_88 = (undefined *)0x0;
                                      local_84 = (undefined *)0x0;
                                      local_80 = (undefined *)0x0;
                                    }
                                    else {
                                      puVar8 = (undefined *)PyList_New(0);
                                      if (puVar8 == (undefined *)0x0) {
                                        local_b4 = 0x2361;
                                        local_b0 = 0x98;
                                        puVar15 = (undefined *)0x0;
                                        puVar16 = (undefined *)0x0;
                                        iVar5 = 0;
                                        puVar9 = (undefined *)0x0;
                                        pcVar14 = (code *)0x0;
                                        puVar4 = (undefined *)0x0;
                                        local_ac = (undefined *)0x0;
                                        local_a8 = (code *)0x0;
                                        local_a4 = (code *)0x0;
                                        local_a0 = (code *)0x0;
                                        local_9c = (code *)0x0;
                                        local_98 = (code *)0x0;
                                        local_90 = (undefined *)0x0;
                                        local_8c = (undefined *)0x0;
                                        local_88 = (undefined *)0x0;
                                        local_84 = (undefined *)0x0;
                                        local_80 = (undefined *)0x0;
                                      }
                                      else {
                                        puVar9 = (undefined *)PyList_New(0);
                                        if (puVar9 == (undefined *)0x0) {
                                          local_b4 = 0x2363;
                                          local_b0 = 0x98;
                                          puVar15 = (undefined *)0x0;
                                          puVar16 = (undefined *)0x0;
                                          iVar5 = 0;
                                          pcVar14 = (code *)0x0;
                                          puVar4 = (undefined *)0x0;
                                          local_ac = (undefined *)0x0;
                                          local_a8 = (code *)0x0;
                                          local_a4 = (code *)0x0;
                                          local_a0 = (code *)0x0;
                                          local_9c = (code *)0x0;
                                          local_98 = (code *)0x0;
                                          local_90 = (undefined *)0x0;
                                          local_8c = (undefined *)0x0;
                                          local_88 = (undefined *)0x0;
                                          local_84 = (undefined *)0x0;
                                          local_80 = (undefined *)0x0;
                                        }
                                        else {
                                          puVar4 = (undefined *)PyList_New(4);
                                          puVar16 = local_3c;
                                          if (puVar4 == (undefined *)0x0) {
                                            puVar15 = (undefined *)0x0;
                                            local_88 = (undefined *)0x0;
                                            local_8c = (undefined *)0x0;
                                            pcVar14 = (code *)0x0;
                                            local_80 = (undefined *)0x0;
                                            iVar5 = 0;
                                            local_9c = (code *)0x0;
                                            puVar16 = (undefined *)0x0;
                                            local_a0 = (code *)0x0;
                                            local_ac = (undefined *)0x0;
                                            local_98 = (code *)0x0;
                                            local_a4 = (code *)0x0;
                                            local_a8 = (code *)0x0;
                                            local_84 = (undefined *)0x0;
                                            local_90 = (undefined *)0x0;
                                            local_b4 = 0x2365;
                                            local_b0 = 0x98;
                                          }
                                          else {
                                            puVar11 = *(undefined4 **)(puVar4 + 0xc);
                                            *puVar11 = puVar7;
                                            local_3c = (undefined *)0x0;
                                            puVar11[1] = puVar16;
                                            puVar11[2] = puVar8;
                                            puVar11[3] = puVar9;
                                            iVar5 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/,local_38);
                                            if (iVar5 < 0) {
                                              local_88 = (undefined *)0x0;
                                              local_8c = (undefined *)0x0;
                                              local_b4 = 0x2373;
                                              local_b0 = 0x98;
                                              local_80 = (undefined *)0x0;
                                              pcVar14 = (code *)0x0;
                                              local_9c = (code *)0x0;
                                              puVar9 = (undefined *)0x0;
                                              local_a0 = (code *)0x0;
                                              puVar8 = (undefined *)0x0;
                                              local_ac = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              local_98 = (code *)0x0;
                                              iVar5 = 0;
                                              local_a4 = (code *)0x0;
                                              puVar16 = (undefined *)0x0;
                                              local_a8 = (code *)0x0;
                                              local_84 = (undefined *)0x0;
                                              local_90 = (undefined *)0x0;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(local_38);
                                              local_38 = (undefined *)0x0;
                                              iVar5 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/,puVar4);
                                              if (iVar5 < 0) {
                                                local_88 = (undefined *)0x0;
                                                local_8c = (undefined *)0x0;
                                                local_b4 = 0x2375;
                                                local_b0 = 0x98;
                                                local_80 = (undefined *)0x0;
                                                pcVar14 = (code *)0x0;
                                                local_9c = (code *)0x0;
                                                puVar9 = (undefined *)0x0;
                                                local_a0 = (code *)0x0;
                                                puVar8 = (undefined *)0x0;
                                                local_ac = (undefined *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                local_98 = (code *)0x0;
                                                iVar5 = 0;
                                                local_a4 = (code *)0x0;
                                                puVar16 = (undefined *)0x0;
                                                local_a8 = (code *)0x0;
                                                local_84 = (undefined *)0x0;
                                                local_90 = (undefined *)0x0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                puVar4 = (undefined *)
                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1b8/*=sen_cout*/);
                                                if (puVar4 == (undefined *)0x0) {
                                                  local_b4 = 0x237f;
                                                  local_b0 = 0x99;
                                                  puVar15 = (undefined *)0x0;
                                                  puVar8 = (undefined *)0x0;
                                                  puVar16 = (undefined *)0x0;
                                                  iVar5 = 0;
                                                  puVar9 = (undefined *)0x0;
                                                  puVar7 = (undefined *)0x0;
                                                  pcVar14 = (code *)0x0;
                                                  local_ac = (undefined *)0x0;
                                                  local_a8 = (code *)0x0;
                                                  local_a4 = (code *)0x0;
                                                  local_a0 = (code *)0x0;
                                                  local_9c = (code *)0x0;
                                                  local_98 = (code *)0x0;
                                                  local_90 = (undefined *)0x0;
                                                  local_8c = (undefined *)0x0;
                                                  local_88 = (undefined *)0x0;
                                                  local_84 = (undefined *)0x0;
                                                  local_80 = (undefined *)0x0;
                                                }
                                                else {
                                                  local_38 = (undefined *)
                                                             FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,puVar4);
                                                  if (local_38 != (undefined *)0x0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                    puVar4 = local_38;
                                                    uVar13 = *(undefined4 *)(local_38 + 4);
                                                    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                                                    if ((iVar5 == 0) &&
                                                       (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type),
                                                       iVar5 == 0)) {
                                                      puVar4 = (undefined *)PyObject_GetIter(puVar4)
                                                      ;
                                                      if (puVar4 == (undefined *)0x0) {
                                                        local_b4 = 0x2388;
                                                        local_b0 = 0x99;
                                                        puVar15 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        iVar5 = 0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        pcVar14 = (code *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a8 = (code *)0x0;
                                                        local_a4 = (code *)0x0;
                                                        local_a0 = (code *)0x0;
                                                        local_9c = (code *)0x0;
                                                        local_98 = (code *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_8c = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_84 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        goto LAB_0010f534;
                                                      }
                                                      pcVar14 = *(code **)(*(int *)(puVar4 + 4) +
                                                                          0x70);
                                                      if (pcVar14 == (code *)0x0) {
                                                        local_b4 = 0x238a;
                                                        local_b0 = 0x99;
                                                        puVar15 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        iVar5 = 0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        pcVar14 = (code *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a8 = (code *)0x0;
                                                        local_a4 = (code *)0x0;
                                                        local_a0 = (code *)0x0;
                                                        local_9c = (code *)0x0;
                                                        local_98 = (code *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_8c = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_84 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        goto LAB_0010f534;
                                                      }
                                                      iVar5 = -1;
                                                    }
                                                    else {
                                                      pcVar14 = (code *)0x0;
                                                      iVar5 = 0;
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar4);
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(local_38);
LAB_0010e260:
                                                    puVar15 = local_94;
                                                    local_38 = (undefined *)0x0;
                                                    if (pcVar14 == (code *)0x0) {
                                                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (puVar4 + 4),
                                                                           &PyList_Type);
                                                      if (iVar6 == 0) {
                                                        if (*(int *)(puVar4 + 8) <= iVar5)
                                                        goto LAB_0010ec74;
                                                        local_38 = *(undefined **)
                                                                    (puVar4 + iVar5 * 4 + 0xc);
                                                      }
                                                      else {
                                                        if (*(int *)(puVar4 + 8) <= iVar5)
                                                        goto LAB_0010ec74;
                                                        local_38 = *(undefined **)
                                                                    (*(int *)(puVar4 + 0xc) +
                                                                    iVar5 * 4);
                                                      }
                                                      iVar5 = iVar5 + 1;
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                    }
                                                    else {
                                                      local_38 = (undefined *)(*pcVar14)(puVar4);
                                                      if (local_38 == (undefined *)0x0) {
                                                        iVar5 = PyErr_Occurred();
                                                        if (iVar5 == 0) goto LAB_0010ec74;
                                                        iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,
                                                  PyExc_StopIteration);
                                                  if (iVar5 == 0) {
                                                    local_b4 = 0x23a6;
                                                    local_b0 = 0x99;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    iVar5 = 0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (code *)0x0;
                                                    local_a4 = (code *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  PyErr_Clear();
LAB_0010ec74:
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                  puVar4 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1b8/*=sen_cout*/);
                                                  if (puVar4 == (undefined *)0x0) {
                                                    local_b4 = 0x2435;
                                                    local_b0 = 0xa1;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    iVar5 = 0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (code *)0x0;
                                                    local_a4 = (code *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  puVar8 = (undefined *)
                                                           FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,puVar4);
                                                  if (puVar8 == (undefined *)0x0) {
                                                    local_b4 = 0x2437;
                                                    local_b0 = 0xa1;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    iVar5 = 0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (code *)0x0;
                                                    local_a4 = (code *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                  uVar13 = *(undefined4 *)(puVar8 + 4);
                                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                                                  if ((iVar5 == 0) &&
                                                     (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type),
                                                     iVar5 == 0)) {
                                                    puVar4 = (undefined *)PyObject_GetIter(puVar8);
                                                    if (puVar4 == (undefined *)0x0) {
                                                      local_b4 = 0x243e;
                                                      local_b0 = 0xa1;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a8 = (code *)0x0;
                                                      local_a4 = (code *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    local_a8 = *(code **)(*(int *)(puVar4 + 4) +
                                                                         0x70);
                                                    if (local_a8 == (code *)0x0) {
                                                      local_b4 = 0x2440;
                                                      local_b0 = 0xa1;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a8 = (code *)0x0;
                                                      local_a4 = (code *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    local_ac = (undefined *)0xffffffff;
                                                  }
                                                  else {
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar8);
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (code *)0x0;
                                                    puVar4 = puVar8;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                  goto LAB_0010ed30;
                                                  }
                                                  }
                                                  puVar16 = local_38;
                                                  local_94 = local_38;
                                                  FUN_00027104/*=Py_XDECREF*/(puVar15);
                                                  local_38 = (undefined *)0x0;
                                                  puVar15 = DAT_0015cc98;
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                  FUN_00027104/*=Py_XDECREF*/(local_6c);
                                                  local_6c = puVar15;
                                                  while( true ) {
                                                    local_38 = (undefined *)
                                                               PyObject_RichCompare
                                                                         (local_6c,puVar1,0);
                                                    if (local_38 == (undefined *)0x0) {
                                                      local_b4 = 0x23c1;
                                                      local_b0 = 0x9b;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                                    if (iVar6 < 0) {
                                                      local_88 = (undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_b4 = 0x23c2;
                                                      local_b0 = 0x9b;
                                                      local_80 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_98 = (code *)0x0;
                                                      iVar5 = 0;
                                                      local_a4 = (code *)0x0;
                                                      local_a8 = (code *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(local_38);
                                                    local_38 = (undefined *)0x0;
                                                    if (iVar6 == 0) break;
                                                    puVar9 = (undefined *)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e168/*=cmd_read*/);
                                                    if (puVar9 == (undefined *)0x0) {
                                                      local_b4 = 0x23cd;
                                                      local_b0 = 0x9c;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    puVar8 = (undefined *)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e014/*=send*/);
                                                    if (puVar8 == (undefined *)0x0) {
                                                      local_b4 = 0x23cf;
                                                      local_b0 = 0x9c;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                    puVar9 = (undefined *)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                                    if (puVar9 == (undefined *)0x0) {
                                                      local_b4 = 0x23d2;
                                                      local_b0 = 0x9c;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    local_3c = (undefined *)
                                                               PyNumber_Subtract(puVar1,local_6c);
                                                    if (local_3c == (undefined *)0x0) {
                                                      local_b4 = 0x23d4;
                                                      local_b0 = 0x9c;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    iVar6 = PyList_New(5);
                                                    if (iVar6 == 0) {
                                                      local_b4 = 0x23d6;
                                                      local_b0 = 0x9c;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    **(undefined4 **)(iVar6 + 0xc) = puVar9;
                                                    uVar13 = DAT_0015ccc4;
                                                    FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
                                                    *(undefined4 *)(*(int *)(iVar6 + 0xc) + 4) =
                                                         uVar13;
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                                    *(undefined **)(*(int *)(iVar6 + 0xc) + 8) =
                                                         puVar16;
                                                    FUN_00027a8c/*=Py_INCREF*/(local_6c);
                                                    puVar15 = local_3c;
                                                    iVar12 = *(int *)(iVar6 + 0xc);
                                                    uVar13 = *(undefined4 *)(puVar8 + 4);
                                                    *(undefined **)(iVar12 + 0xc) = local_6c;
                                                    local_3c = (undefined *)0x0;
                                                    *(undefined **)(iVar12 + 0x10) = puVar15;
                                                    iVar12 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyMethod_Type);
                                                    if ((iVar12 != 0) &&
                                                       (local_3c = *(undefined **)(puVar8 + 0xc),
                                                       local_3c != (undefined *)0x0)) {
                                                      puVar15 = *(undefined **)(puVar8 + 8);
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar15);
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                      puVar8 = puVar15;
                                                    }
                                                    if (local_3c == (undefined *)0x0) {
                                                      local_38 = (undefined *)
                                                                 FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,iVar6);
                                                    }
                                                    else {
                                                      local_38 = (undefined *)
                                                                 FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar8,local_3c,iVar6)
                                                      ;
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(local_3c);
                                                    local_3c = (undefined *)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar6);
                                                    if (local_38 == (undefined *)0x0) {
                                                      local_88 = local_38;
                                                      local_8c = local_38;
                                                      local_80 = local_38;
                                                      local_9c = (code *)local_38;
                                                      local_a0 = (code *)local_38;
                                                      local_ac = local_38;
                                                      local_98 = (code *)local_38;
                                                      local_a4 = (code *)local_38;
                                                      local_a8 = (code *)local_38;
                                                      local_84 = local_38;
                                                      local_90 = local_38;
                                                      local_b4 = 0x23f4;
                                                      local_b0 = 0x9c;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                    puVar15 = local_38;
                                                    FUN_00026bb0/*=Py_DECREF*/(local_7c);
                                                    local_38 = (undefined *)0x0;
                                                    puVar8 = (undefined *)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d35c/*=_handle_resault*/);
                                                    if (puVar8 == (undefined *)0x0) {
                                                      local_7c = puVar15;
                                                      local_b4 = 0x2401;
                                                      local_b0 = 0x9d;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4)
                                                                         ,&PyMethod_Type);
                                                    if ((iVar6 == 0) ||
                                                       (iVar6 = *(int *)(puVar8 + 0xc), iVar6 == 0))
                                                    {
                                                      local_38 = (undefined *)
                                                                 FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,puVar15);
                                                      iVar6 = 0;
                                                    }
                                                    else {
                                                      puVar9 = *(undefined **)(puVar8 + 8);
                                                      FUN_00027a8c/*=Py_INCREF*/(iVar6);
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar9);
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                      local_38 = (undefined *)
                                                                 FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar9,iVar6,puVar15);
                                                      puVar8 = puVar9;
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(iVar6);
                                                    if (local_38 == (undefined *)0x0) {
                                                      local_88 = local_38;
                                                      local_8c = local_38;
                                                      local_80 = local_38;
                                                      local_9c = (code *)local_38;
                                                      local_a0 = (code *)local_38;
                                                      local_ac = local_38;
                                                      local_98 = (code *)local_38;
                                                      local_a4 = (code *)local_38;
                                                      local_a8 = (code *)local_38;
                                                      local_84 = local_38;
                                                      local_90 = local_38;
                                                      local_7c = puVar15;
                                                      local_b4 = 0x240f;
                                                      local_b0 = 0x9d;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                    FUN_00026bb0/*=Py_DECREF*/(local_38);
                                                    local_38 = (undefined *)0x0;
                                                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                          (puVar15 + 4),&PyDict_Type
                                                                        );
                                                    if (iVar6 == 0) {
                                                      local_38 = (undefined *)
                                                                 PyObject_GetItem(puVar15,
                                                  DAT_0015e120/*=len*/);
                                                  }
                                                  else {
                                                    local_38 = (undefined *)
                                                               FUN_00029448(puVar15,DAT_0015e120/*=len*/);
                                                  }
                                                  if (local_38 == (undefined *)0x0) {
                                                    local_7c = puVar15;
                                                    local_b4 = 0x241b;
                                                    local_b0 = 0x9e;
                                                    puVar8 = (undefined *)0x0;
                                                    iVar5 = 0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  puVar8 = (undefined *)
                                                           PyNumber_InPlaceAdd(local_6c,local_38);
                                                  if (puVar8 == (undefined *)0x0) {
                                                    local_7c = puVar15;
                                                    local_b4 = 0x241d;
                                                    local_b0 = 0x9e;
                                                    puVar8 = (undefined *)0x0;
                                                    iVar5 = 0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_38);
                                                  local_38 = (undefined *)0x0;
                                                  FUN_00026bb0/*=Py_DECREF*/(local_6c);
                                                  local_7c = puVar15;
                                                  local_6c = puVar8;
                                                  }
                                                  goto LAB_0010e260;
                                                  }
                                                  local_b4 = 0x2381;
                                                  local_b0 = 0x99;
                                                  puVar15 = (undefined *)0x0;
                                                  puVar8 = (undefined *)0x0;
                                                  puVar16 = (undefined *)0x0;
                                                  iVar5 = 0;
                                                  puVar9 = (undefined *)0x0;
                                                  puVar7 = (undefined *)0x0;
                                                  pcVar14 = (code *)0x0;
                                                  local_ac = (undefined *)0x0;
                                                  local_a8 = (code *)0x0;
                                                  local_a4 = (code *)0x0;
                                                  local_a0 = (code *)0x0;
                                                  local_9c = (code *)0x0;
                                                  local_98 = (code *)0x0;
                                                  local_90 = (undefined *)0x0;
                                                  local_8c = (undefined *)0x0;
                                                  local_88 = (undefined *)0x0;
                                                  local_84 = (undefined *)0x0;
                                                  local_80 = (undefined *)0x0;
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
                        local_3c = (undefined *)PyList_New(0);
                        if (local_3c == (undefined *)0x0) {
                          local_b4 = 0x213b;
                          local_b0 = 0x8b;
                          puVar15 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar16 = (undefined *)0x0;
                          iVar5 = 0;
                          puVar9 = (undefined *)0x0;
                          puVar7 = (undefined *)0x0;
                          pcVar14 = (code *)0x0;
                          puVar4 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a8 = (code *)0x0;
                          local_a4 = (code *)0x0;
                          local_a0 = (code *)0x0;
                          local_9c = (code *)0x0;
                          local_98 = (code *)0x0;
                          local_94 = (undefined *)0x0;
                          local_90 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          local_88 = (undefined *)0x0;
                          local_84 = (undefined *)0x0;
                          local_80 = (undefined *)0x0;
                          local_78 = (undefined *)0x0;
                          local_6c = (undefined *)0x0;
                        }
                        else {
                          local_38 = (undefined *)PyList_New(0);
                          if (local_38 == (undefined *)0x0) {
                            local_b4 = 0x213d;
                            local_b0 = 0x8b;
                            puVar15 = (undefined *)0x0;
                            puVar8 = (undefined *)0x0;
                            puVar16 = (undefined *)0x0;
                            iVar5 = 0;
                            puVar9 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            pcVar14 = (code *)0x0;
                            puVar4 = (undefined *)0x0;
                            local_ac = (undefined *)0x0;
                            local_a8 = (code *)0x0;
                            local_a4 = (code *)0x0;
                            local_a0 = (code *)0x0;
                            local_9c = (code *)0x0;
                            local_98 = (code *)0x0;
                            local_94 = (undefined *)0x0;
                            local_90 = (undefined *)0x0;
                            local_8c = (undefined *)0x0;
                            local_88 = (undefined *)0x0;
                            local_84 = (undefined *)0x0;
                            local_80 = (undefined *)0x0;
                            local_78 = (undefined *)0x0;
                            local_6c = (undefined *)0x0;
                          }
                          else {
                            puVar7 = (undefined *)PyList_New(0);
                            if (puVar7 == (undefined *)0x0) {
                              local_b4 = 0x213f;
                              local_b0 = 0x8b;
                              puVar15 = (undefined *)0x0;
                              puVar8 = (undefined *)0x0;
                              puVar16 = (undefined *)0x0;
                              iVar5 = 0;
                              puVar9 = (undefined *)0x0;
                              pcVar14 = (code *)0x0;
                              puVar4 = (undefined *)0x0;
                              local_ac = (undefined *)0x0;
                              local_a8 = (code *)0x0;
                              local_a4 = (code *)0x0;
                              local_a0 = (code *)0x0;
                              local_9c = (code *)0x0;
                              local_98 = (code *)0x0;
                              local_94 = (undefined *)0x0;
                              local_90 = (undefined *)0x0;
                              local_8c = (undefined *)0x0;
                              local_88 = (undefined *)0x0;
                              local_84 = (undefined *)0x0;
                              local_80 = (undefined *)0x0;
                              local_78 = (undefined *)0x0;
                              local_6c = (undefined *)0x0;
                            }
                            else {
                              puVar4 = (undefined *)PyList_New(0);
                              if (puVar4 == (undefined *)0x0) {
                                local_b4 = 0x2141;
                                local_b0 = 0x8b;
                                puVar15 = (undefined *)0x0;
                                puVar8 = (undefined *)0x0;
                                puVar16 = (undefined *)0x0;
                                iVar5 = 0;
                                puVar9 = (undefined *)0x0;
                                pcVar14 = (code *)0x0;
                                local_ac = (undefined *)0x0;
                                local_a8 = (code *)0x0;
                                local_a4 = (code *)0x0;
                                local_a0 = (code *)0x0;
                                local_9c = (code *)0x0;
                                local_98 = (code *)0x0;
                                local_94 = (undefined *)0x0;
                                local_90 = (undefined *)0x0;
                                local_8c = (undefined *)0x0;
                                local_88 = (undefined *)0x0;
                                local_84 = (undefined *)0x0;
                                local_80 = (undefined *)0x0;
                                local_78 = (undefined *)0x0;
                                local_6c = (undefined *)0x0;
                              }
                              else {
                                puVar8 = (undefined *)PyList_New(4);
                                if (puVar8 == (undefined *)0x0) {
                                  puVar15 = (undefined *)0x0;
                                  local_88 = (undefined *)0x0;
                                  local_8c = (undefined *)0x0;
                                  pcVar14 = (code *)0x0;
                                  local_80 = (undefined *)0x0;
                                  puVar9 = (undefined *)0x0;
                                  local_78 = (undefined *)0x0;
                                  iVar5 = 0;
                                  local_9c = (code *)0x0;
                                  puVar16 = (undefined *)0x0;
                                  local_a0 = (code *)0x0;
                                  local_ac = (undefined *)0x0;
                                  local_98 = (code *)0x0;
                                  local_a4 = (code *)0x0;
                                  local_a8 = (code *)0x0;
                                  local_84 = (undefined *)0x0;
                                  local_90 = (undefined *)0x0;
                                  local_6c = (undefined *)0x0;
                                  local_94 = (undefined *)0x0;
                                  local_b4 = 0x2143;
                                  local_b0 = 0x8b;
                                }
                                else {
                                  puVar11 = *(undefined4 **)(puVar8 + 0xc);
                                  *puVar11 = local_3c;
                                  local_3c = (undefined *)0x0;
                                  puVar11[1] = local_38;
                                  puVar11[2] = puVar7;
                                  puVar11[3] = puVar4;
                                  local_38 = (undefined *)0x0;
                                  puVar4 = (undefined *)PyList_New(0);
                                  if (puVar4 == (undefined *)0x0) {
                                    local_b4 = 0x2151;
                                    local_b0 = 0x8b;
                                    puVar15 = (undefined *)0x0;
                                    puVar16 = (undefined *)0x0;
                                    iVar5 = 0;
                                    puVar9 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    pcVar14 = (code *)0x0;
                                    local_ac = (undefined *)0x0;
                                    local_a8 = (code *)0x0;
                                    local_a4 = (code *)0x0;
                                    local_a0 = (code *)0x0;
                                    local_9c = (code *)0x0;
                                    local_98 = (code *)0x0;
                                    local_94 = (undefined *)0x0;
                                    local_90 = (undefined *)0x0;
                                    local_8c = (undefined *)0x0;
                                    local_88 = (undefined *)0x0;
                                    local_84 = (undefined *)0x0;
                                    local_80 = (undefined *)0x0;
                                    local_78 = (undefined *)0x0;
                                    local_6c = (undefined *)0x0;
                                  }
                                  else {
                                    puVar7 = (undefined *)PyList_New(0);
                                    if (puVar7 == (undefined *)0x0) {
                                      local_b4 = 0x2153;
                                      local_b0 = 0x8b;
                                      puVar15 = (undefined *)0x0;
                                      puVar16 = (undefined *)0x0;
                                      iVar5 = 0;
                                      puVar9 = (undefined *)0x0;
                                      pcVar14 = (code *)0x0;
                                      local_ac = (undefined *)0x0;
                                      local_a8 = (code *)0x0;
                                      local_a4 = (code *)0x0;
                                      local_a0 = (code *)0x0;
                                      local_9c = (code *)0x0;
                                      local_98 = (code *)0x0;
                                      local_94 = (undefined *)0x0;
                                      local_90 = (undefined *)0x0;
                                      local_8c = (undefined *)0x0;
                                      local_88 = (undefined *)0x0;
                                      local_84 = (undefined *)0x0;
                                      local_80 = (undefined *)0x0;
                                      local_78 = (undefined *)0x0;
                                      local_6c = (undefined *)0x0;
                                    }
                                    else {
                                      local_38 = (undefined *)PyList_New(0);
                                      if (local_38 == (undefined *)0x0) {
                                        local_b4 = 0x2155;
                                        local_b0 = 0x8b;
                                        puVar15 = (undefined *)0x0;
                                        puVar16 = (undefined *)0x0;
                                        iVar5 = 0;
                                        puVar9 = (undefined *)0x0;
                                        pcVar14 = (code *)0x0;
                                        local_ac = (undefined *)0x0;
                                        local_a8 = (code *)0x0;
                                        local_a4 = (code *)0x0;
                                        local_a0 = (code *)0x0;
                                        local_9c = (code *)0x0;
                                        local_98 = (code *)0x0;
                                        local_94 = (undefined *)0x0;
                                        local_90 = (undefined *)0x0;
                                        local_8c = (undefined *)0x0;
                                        local_88 = (undefined *)0x0;
                                        local_84 = (undefined *)0x0;
                                        local_80 = (undefined *)0x0;
                                        local_78 = (undefined *)0x0;
                                        local_6c = (undefined *)0x0;
                                      }
                                      else {
                                        local_3c = (undefined *)PyList_New(0);
                                        if (local_3c == (undefined *)0x0) {
                                          local_b4 = 0x2157;
                                          local_b0 = 0x8b;
                                          puVar15 = (undefined *)0x0;
                                          puVar16 = (undefined *)0x0;
                                          iVar5 = 0;
                                          puVar9 = (undefined *)0x0;
                                          pcVar14 = (code *)0x0;
                                          local_ac = (undefined *)0x0;
                                          local_a8 = (code *)0x0;
                                          local_a4 = (code *)0x0;
                                          local_a0 = (code *)0x0;
                                          local_9c = (code *)0x0;
                                          local_98 = (code *)0x0;
                                          local_94 = (undefined *)0x0;
                                          local_90 = (undefined *)0x0;
                                          local_8c = (undefined *)0x0;
                                          local_88 = (undefined *)0x0;
                                          local_84 = (undefined *)0x0;
                                          local_80 = (undefined *)0x0;
                                          local_78 = (undefined *)0x0;
                                          local_6c = (undefined *)0x0;
                                        }
                                        else {
                                          puVar9 = (undefined *)PyList_New(4);
                                          if (puVar9 == (undefined *)0x0) {
                                            local_b4 = 0x2159;
                                            local_b0 = 0x8b;
                                            puVar15 = (undefined *)0x0;
                                            puVar16 = (undefined *)0x0;
                                            iVar5 = 0;
                                            pcVar14 = (code *)0x0;
                                            local_ac = (undefined *)0x0;
                                            local_a8 = (code *)0x0;
                                            local_a4 = (code *)0x0;
                                            local_a0 = (code *)0x0;
                                            local_9c = (code *)0x0;
                                            local_98 = (code *)0x0;
                                            local_94 = (undefined *)0x0;
                                            local_90 = (undefined *)0x0;
                                            local_8c = (undefined *)0x0;
                                            local_88 = (undefined *)0x0;
                                            local_84 = (undefined *)0x0;
                                            local_80 = (undefined *)0x0;
                                            local_78 = (undefined *)0x0;
                                            local_6c = (undefined *)0x0;
                                          }
                                          else {
                                            puVar11 = *(undefined4 **)(puVar9 + 0xc);
                                            *puVar11 = puVar4;
                                            puVar11[2] = local_38;
                                            puVar11[1] = puVar7;
                                            puVar11[3] = local_3c;
                                            local_38 = (undefined *)0x0;
                                            local_3c = (undefined *)0x0;
                                            iVar5 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/,puVar8);
                                            if (iVar5 < 0) {
                                              local_88 = (undefined *)0x0;
                                              local_8c = (undefined *)0x0;
                                              local_b4 = 0x2167;
                                              local_b0 = 0x8b;
                                              local_80 = (undefined *)0x0;
                                              pcVar14 = (code *)0x0;
                                              local_78 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              local_9c = (code *)0x0;
                                              puVar4 = (undefined *)0x0;
                                              local_a0 = (code *)0x0;
                                              iVar5 = 0;
                                              local_ac = (undefined *)0x0;
                                              puVar16 = (undefined *)0x0;
                                              local_98 = (code *)0x0;
                                              local_a4 = (code *)0x0;
                                              local_a8 = (code *)0x0;
                                              local_84 = (undefined *)0x0;
                                              local_90 = (undefined *)0x0;
                                              local_6c = (undefined *)0x0;
                                              local_94 = (undefined *)0x0;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                              iVar5 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/,puVar9);
                                              if (iVar5 < 0) {
                                                local_88 = (undefined *)0x0;
                                                local_8c = (undefined *)0x0;
                                                local_b4 = 0x2169;
                                                local_b0 = 0x8b;
                                                local_80 = (undefined *)0x0;
                                                pcVar14 = (code *)0x0;
                                                local_78 = (undefined *)0x0;
                                                puVar8 = (undefined *)0x0;
                                                local_9c = (code *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                local_a0 = (code *)0x0;
                                                puVar4 = (undefined *)0x0;
                                                local_ac = (undefined *)0x0;
                                                iVar5 = 0;
                                                local_98 = (code *)0x0;
                                                puVar16 = (undefined *)0x0;
                                                local_a4 = (code *)0x0;
                                                local_a8 = (code *)0x0;
                                                local_84 = (undefined *)0x0;
                                                local_90 = (undefined *)0x0;
                                                local_6c = (undefined *)0x0;
                                                local_94 = (undefined *)0x0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                puVar9 = (undefined *)
                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1b8/*=sen_cout*/);
                                                if (puVar9 == (undefined *)0x0) {
                                                  local_b4 = 0x2173;
                                                  local_b0 = 0x8c;
                                                  puVar15 = (undefined *)0x0;
                                                  puVar8 = (undefined *)0x0;
                                                  puVar16 = (undefined *)0x0;
                                                  iVar5 = 0;
                                                  puVar7 = (undefined *)0x0;
                                                  pcVar14 = (code *)0x0;
                                                  puVar4 = (undefined *)0x0;
                                                  local_ac = (undefined *)0x0;
                                                  local_a8 = (code *)0x0;
                                                  local_a4 = (code *)0x0;
                                                  local_a0 = (code *)0x0;
                                                  local_9c = (code *)0x0;
                                                  local_98 = (code *)0x0;
                                                  local_94 = (undefined *)0x0;
                                                  local_90 = (undefined *)0x0;
                                                  local_8c = (undefined *)0x0;
                                                  local_88 = (undefined *)0x0;
                                                  local_84 = (undefined *)0x0;
                                                  local_80 = (undefined *)0x0;
                                                  local_78 = (undefined *)0x0;
                                                  local_6c = (undefined *)0x0;
                                                }
                                                else {
                                                  puVar8 = (undefined *)
                                                           FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,puVar9);
                                                  if (puVar8 != (undefined *)0x0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                    uVar13 = *(undefined4 *)(puVar8 + 4);
                                                    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                                                    if ((iVar5 == 0) &&
                                                       (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type),
                                                       iVar5 == 0)) {
                                                      puVar9 = (undefined *)PyObject_GetIter(puVar8)
                                                      ;
                                                      if (puVar9 == (undefined *)0x0) {
                                                        local_b4 = 0x217c;
                                                        local_b0 = 0x8c;
                                                        puVar15 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        iVar5 = 0;
                                                        puVar7 = (undefined *)0x0;
                                                        pcVar14 = (code *)0x0;
                                                        puVar4 = (undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a8 = (code *)0x0;
                                                        local_a4 = (code *)0x0;
                                                        local_a0 = (code *)0x0;
                                                        local_9c = (code *)0x0;
                                                        local_98 = (code *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_8c = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_84 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_78 = (undefined *)0x0;
                                                        local_6c = (undefined *)0x0;
                                                        goto LAB_0010f534;
                                                      }
                                                      pcVar14 = *(code **)(*(int *)(puVar9 + 4) +
                                                                          0x70);
                                                      if (pcVar14 == (code *)0x0) {
                                                        local_b4 = 0x217e;
                                                        local_b0 = 0x8c;
                                                        puVar15 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        iVar5 = 0;
                                                        puVar7 = (undefined *)0x0;
                                                        pcVar14 = (code *)0x0;
                                                        puVar4 = (undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a8 = (code *)0x0;
                                                        local_a4 = (code *)0x0;
                                                        local_a0 = (code *)0x0;
                                                        local_9c = (code *)0x0;
                                                        local_98 = (code *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_8c = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_84 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_78 = (undefined *)0x0;
                                                        local_6c = (undefined *)0x0;
                                                        goto LAB_0010f534;
                                                      }
                                                      iVar5 = -1;
                                                    }
                                                    else {
                                                      pcVar14 = (code *)0x0;
                                                      iVar5 = 0;
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar8);
                                                      puVar9 = puVar8;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                    local_6c = (undefined *)0x0;
                                                    local_74 = (code *)0x0;
LAB_0010d810:
                                                    if (pcVar14 == (code *)0x0) {
                                                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (puVar9 + 4),
                                                                           &PyList_Type);
                                                      if (iVar6 == 0) {
                                                        if (*(int *)(puVar9 + 8) <= iVar5)
                                                        goto LAB_0010dc14;
                                                        local_94 = *(undefined **)
                                                                    (puVar9 + iVar5 * 4 + 0xc);
                                                      }
                                                      else {
                                                        if (*(int *)(puVar9 + 8) <= iVar5)
                                                        goto LAB_0010dc14;
                                                        local_94 = *(undefined **)
                                                                    (*(int *)(puVar9 + 0xc) +
                                                                    iVar5 * 4);
                                                      }
                                                      iVar5 = iVar5 + 1;
                                                      FUN_00027a8c/*=Py_INCREF*/(local_94);
                                                    }
                                                    else {
                                                      local_94 = (undefined *)(*pcVar14)(puVar9);
                                                      if (local_94 == (undefined *)0x0) {
                                                        iVar5 = PyErr_Occurred();
                                                        if (iVar5 == 0) goto LAB_0010dc14;
                                                        iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,
                                                  PyExc_StopIteration);
                                                  if (iVar5 == 0) {
                                                    local_94 = local_74;
                                                    local_b4 = 0x219a;
                                                    local_b0 = 0x8c;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    puVar4 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (code *)0x0;
                                                    local_a4 = (code *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  PyErr_Clear();
LAB_0010dc14:
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                  puVar9 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1b8/*=sen_cout*/);
                                                  if (puVar9 == (undefined *)0x0) {
                                                    local_94 = local_74;
                                                    local_b4 = 0x2229;
                                                    local_b0 = 0x93;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    puVar4 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (code *)0x0;
                                                    local_a4 = (code *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  local_38 = (undefined *)
                                                             FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,puVar9);
                                                  if (local_38 == (undefined *)0x0) {
                                                    local_94 = local_74;
                                                    local_b4 = 0x222b;
                                                    local_b0 = 0x93;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    puVar4 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a8 = (code *)0x0;
                                                    local_a4 = (code *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                  puVar9 = local_38;
                                                  uVar13 = *(undefined4 *)(local_38 + 4);
                                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                                                  if ((iVar5 == 0) &&
                                                     (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type),
                                                     iVar5 == 0)) {
                                                    puVar9 = (undefined *)PyObject_GetIter(puVar9);
                                                    if (puVar9 == (undefined *)0x0) {
                                                      local_94 = local_74;
                                                      local_b4 = 0x2232;
                                                      local_b0 = 0x93;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a8 = (code *)0x0;
                                                      local_a4 = (code *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    local_a4 = *(code **)(*(int *)(puVar9 + 4) +
                                                                         0x70);
                                                    if (local_a4 == (code *)0x0) {
                                                      local_b4 = 0x2234;
                                                      local_b0 = 0x93;
                                                      local_94 = local_74;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a8 = (code *)0x0;
                                                      local_a4 = (code *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    local_ac = (undefined *)0xffffffff;
                                                  }
                                                  else {
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar9);
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (code *)0x0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_38);
                                                  local_38 = (undefined *)0x0;
                                                  local_78 = (undefined *)0x0;
                                                  goto LAB_0010dce4;
                                                  }
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(local_74);
                                                  puVar4 = DAT_0015cc98;
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                  FUN_00027104/*=Py_XDECREF*/(local_6c);
                                                  local_6c = puVar4;
                                                  while( true ) {
                                                    puVar8 = (undefined *)
                                                             PyObject_RichCompare(local_6c,puVar1,0)
                                                    ;
                                                    if (puVar8 == (undefined *)0x0) {
                                                      local_b4 = 0x21b5;
                                                      local_b0 = 0x8e;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                                    if (iVar6 < 0) {
                                                      local_88 = (undefined *)0x0;
                                                      local_b4 = 0x21b6;
                                                      local_b0 = 0x8e;
                                                      local_8c = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_9c = (code *)0x0;
                                                      iVar5 = 0;
                                                      local_a0 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_a4 = (code *)0x0;
                                                      local_a8 = (code *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                    local_74 = (code *)local_94;
                                                    if (iVar6 == 0) break;
                                                    local_3c = (undefined *)
                                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e168/*=cmd_read*/);
                                                    if (local_3c == (undefined *)0x0) {
                                                      local_b4 = 0x21c1;
                                                      local_b0 = 0x8f;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    local_38 = (undefined *)
                                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015e014/*=send*/);
                                                    if (local_38 == (undefined *)0x0) {
                                                      local_b4 = 0x21c3;
                                                      local_b0 = 0x8f;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                                    local_3c = (undefined *)0x0;
                                                    local_3c = (undefined *)
                                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                                    if (local_3c == (undefined *)0x0) {
                                                      local_b4 = 0x21c6;
                                                      local_b0 = 0x8f;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    puVar7 = (undefined *)
                                                             PyNumber_Subtract(puVar1,local_6c);
                                                    if (puVar7 == (undefined *)0x0) {
                                                      local_b4 = 0x21c8;
                                                      local_b0 = 0x8f;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    iVar6 = PyList_New(5);
                                                    if (iVar6 == 0) {
                                                      local_b4 = 0x21ca;
                                                      local_b0 = 0x8f;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    **(undefined4 **)(iVar6 + 0xc) = local_3c;
                                                    puVar4 = DAT_0015cc98;
                                                    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                    *(undefined **)(*(int *)(iVar6 + 0xc) + 4) =
                                                         puVar4;
                                                    FUN_00027a8c/*=Py_INCREF*/(local_94);
                                                    *(undefined **)(*(int *)(iVar6 + 0xc) + 8) =
                                                         local_94;
                                                    FUN_00027a8c/*=Py_INCREF*/(local_6c);
                                                    puVar4 = local_38;
                                                    iVar12 = *(int *)(iVar6 + 0xc);
                                                    *(undefined **)(iVar12 + 0x10) = puVar7;
                                                    *(undefined **)(iVar12 + 0xc) = local_6c;
                                                    local_3c = (undefined *)0x0;
                                                    iVar12 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                           (local_38 + 4),
                                                                          &PyMethod_Type);
                                                    if ((iVar12 == 0) ||
                                                       (iVar12 = *(int *)(puVar4 + 0xc), iVar12 == 0
                                                       )) {
                                                      iVar12 = 0;
                                                      local_90 = (undefined *)
                                                                 FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar4,iVar6);
                                                    }
                                                    else {
                                                      puVar15 = *(undefined **)(puVar4 + 8);
                                                      FUN_00027a8c/*=Py_INCREF*/(iVar12);
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar15);
                                                      puVar4 = local_38;
                                                      local_38 = puVar15;
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                      local_90 = (undefined *)
                                                                 FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_38,iVar12,iVar6)
                                                      ;
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(iVar12);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar6);
                                                    if (local_90 == (undefined *)0x0) {
                                                      local_88 = local_90;
                                                      local_8c = local_90;
                                                      local_80 = local_90;
                                                      local_78 = local_90;
                                                      local_9c = (code *)local_90;
                                                      local_a0 = (code *)local_90;
                                                      local_ac = local_90;
                                                      local_98 = (code *)local_90;
                                                      local_a4 = (code *)local_90;
                                                      local_a8 = (code *)local_90;
                                                      local_84 = local_90;
                                                      local_b4 = 0x21e8;
                                                      local_b0 = 0x8f;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(local_38);
                                                    local_38 = (undefined *)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(local_7c);
                                                    puVar4 = (undefined *)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d35c/*=_handle_resault*/);
                                                    local_38 = puVar4;
                                                    if (puVar4 == (undefined *)0x0) {
                                                      local_7c = local_90;
                                                      local_b4 = 0x21f5;
                                                      local_b0 = 0x90;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4)
                                                                         ,&PyMethod_Type);
                                                    if ((iVar6 == 0) ||
                                                       (iVar6 = *(int *)(puVar4 + 0xc), iVar6 == 0))
                                                    {
                                                      iVar6 = 0;
                                                      iVar12 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar4,local_90);
                                                    }
                                                    else {
                                                      puVar15 = *(undefined **)(puVar4 + 8);
                                                      FUN_00027a8c/*=Py_INCREF*/(iVar6);
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar15);
                                                      puVar4 = local_38;
                                                      local_38 = puVar15;
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                      iVar12 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_38,iVar6,local_90)
                                                      ;
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(iVar6);
                                                    if (iVar12 == 0) {
                                                      local_7c = local_90;
                                                      local_b4 = 0x2203;
                                                      local_b0 = 0x90;
                                                      puVar8 = (undefined *)0x0;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      local_8c = (undefined *)0x0;
                                                      local_84 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(local_38);
                                                    local_38 = (undefined *)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar12);
                                                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                          (local_90 + 4),
                                                                         &PyDict_Type);
                                                    if (iVar6 == 0) {
                                                      puVar8 = (undefined *)
                                                               PyObject_GetItem(local_90,
                                                  DAT_0015e120/*=len*/);
                                                  }
                                                  else {
                                                    puVar8 = (undefined *)
                                                             FUN_00029448(local_90,DAT_0015e120/*=len*/);
                                                  }
                                                  if (puVar8 == (undefined *)0x0) {
                                                    local_7c = local_90;
                                                    local_b4 = 0x220f;
                                                    local_b0 = 0x91;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    puVar4 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  local_38 = (undefined *)
                                                             PyNumber_InPlaceAdd(local_6c,puVar8);
                                                  if (local_38 == (undefined *)0x0) {
                                                    local_7c = local_90;
                                                    local_b4 = 0x2211;
                                                    local_b0 = 0x91;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    puVar4 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    puVar15 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    local_8c = (undefined *)0x0;
                                                    local_84 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    local_38 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                  puVar4 = local_38;
                                                  FUN_00026bb0/*=Py_DECREF*/(local_6c);
                                                  local_38 = (undefined *)0x0;
                                                  local_7c = local_90;
                                                  local_6c = puVar4;
                                                  }
                                                  goto LAB_0010d810;
                                                  }
                                                  local_b4 = 0x2175;
                                                  local_b0 = 0x8c;
                                                  puVar15 = (undefined *)0x0;
                                                  puVar16 = (undefined *)0x0;
                                                  iVar5 = 0;
                                                  puVar7 = (undefined *)0x0;
                                                  pcVar14 = (code *)0x0;
                                                  puVar4 = (undefined *)0x0;
                                                  local_ac = (undefined *)0x0;
                                                  local_a8 = (code *)0x0;
                                                  local_a4 = (code *)0x0;
                                                  local_a0 = (code *)0x0;
                                                  local_9c = (code *)0x0;
                                                  local_98 = (code *)0x0;
                                                  local_94 = (undefined *)0x0;
                                                  local_90 = (undefined *)0x0;
                                                  local_8c = (undefined *)0x0;
                                                  local_88 = (undefined *)0x0;
                                                  local_84 = (undefined *)0x0;
                                                  local_80 = (undefined *)0x0;
                                                  local_78 = (undefined *)0x0;
                                                  local_6c = (undefined *)0x0;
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
  goto LAB_0010f534;
LAB_0010dce4:
  if (local_a4 == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(puVar9 + 8) <= (int)local_ac) goto LAB_0010e048;
      local_38 = *(undefined **)(puVar9 + (int)local_ac * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar9 + 8) <= (int)local_ac) goto LAB_0010e048;
      local_38 = *(undefined **)(*(int *)(puVar9 + 0xc) + (int)local_ac * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/();
    local_ac = (undefined *)((int)local_ac + 1);
  }
  else {
    local_38 = (undefined *)(*local_a4)(puVar9);
    if (local_38 == (undefined *)0x0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_0010e048;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        local_94 = local_74;
        local_b4 = 0x2250;
        local_b0 = 0x93;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        iVar5 = 0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        puVar4 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (code *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      PyErr_Clear();
LAB_0010e048:
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      goto LAB_0010e054;
    }
  }
  puVar16 = local_38;
  local_94 = local_38;
  FUN_00027104/*=Py_XDECREF*/(local_74);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)PyList_New();
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x2260;
    local_b0 = 0x94;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
  }
  else {
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
    if (puVar8 != (undefined *)0x0) {
      puVar4 = (undefined *)FUN_0002e468(puVar8,puVar16);
      if (puVar4 == (undefined *)0x0) {
        local_b4 = 0x2264;
        local_b0 = 0x94;
        iVar5 = 0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_90 = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        puVar15 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        local_a8 = (code *)(undefined *)0x0;
        local_a4 = (code *)(undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      uVar13 = *(undefined4 *)(puVar4 + 4);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
      if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar5 == 0)) {
        puVar8 = (undefined *)PyObject_GetIter(puVar4);
        if (puVar8 == (undefined *)0x0) {
          local_b4 = 0x226b;
          local_b0 = 0x94;
          iVar5 = 0;
          puVar7 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        pcVar14 = *(code **)(*(int *)(puVar8 + 4) + 0x70);
        if (pcVar14 == (code *)0x0) {
          local_b4 = 0x226d;
          local_b0 = 0x94;
          iVar5 = 0;
          puVar7 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        iVar5 = -1;
      }
      else {
        pcVar14 = (code *)0x0;
        iVar5 = 0;
        FUN_00027a8c/*=Py_INCREF*/(puVar4);
        puVar8 = puVar4;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      do {
        if (pcVar14 == (code *)0x0) {
          iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyList_Type);
          if (iVar6 == 0) {
            if (*(int *)(puVar8 + 8) <= iVar5) goto LAB_0010e628;
            puVar15 = *(undefined **)(puVar8 + iVar5 * 4 + 0xc);
          }
          else {
            if (*(int *)(puVar8 + 8) <= iVar5) goto LAB_0010e628;
            puVar15 = *(undefined **)(*(int *)(puVar8 + 0xc) + iVar5 * 4);
          }
          iVar5 = iVar5 + 1;
          FUN_00027a8c/*=Py_INCREF*/(puVar15);
        }
        else {
          puVar15 = (undefined *)(*pcVar14)(puVar8);
          if (puVar15 == (undefined *)0x0) goto code_r0x0010e5fc;
        }
        FUN_00027104/*=Py_XDECREF*/(local_78);
        puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
        local_78 = puVar15;
        if (puVar4 == (undefined *)0x0) {
          local_b4 = 0x2291;
          local_b0 = 0x94;
          iVar5 = 0;
          puVar7 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        puVar7 = (undefined *)FUN_0002e468(puVar4,puVar16);
        if (puVar7 == (undefined *)0x0) {
          local_b4 = 0x2293;
          local_b0 = 0x94;
          iVar5 = 0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,0xffffffff,1);
        if (puVar4 == (undefined *)0x0) {
          local_b4 = 0x2296;
          local_b0 = 0x94;
          iVar5 = 0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar7);
        puVar7 = (undefined *)PyNumber_Subtract(puVar15,puVar4);
        if (puVar7 == (undefined *)0x0) {
          local_b4 = 0x2299;
          local_b0 = 0x94;
          iVar5 = 0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        iVar6 = FUN_00027f04(local_38,puVar7);
        if (iVar6 != 0) {
          local_88 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_b4 = 0x229c;
          local_b0 = 0x94;
          local_80 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_9c = (code *)0x0;
          puVar4 = (undefined *)0x0;
          local_a0 = (code *)0x0;
          iVar5 = 0;
          local_ac = (undefined *)0x0;
          local_98 = (code *)0x0;
          local_a4 = (code *)0x0;
          local_a8 = (code *)0x0;
          local_84 = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar7);
      } while( true );
    }
    local_b4 = 0x2262;
    local_b0 = 0x94;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
  }
  goto LAB_0010f534;
code_r0x0010e5fc:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      local_b4 = 0x2289;
      local_b0 = 0x94;
      iVar5 = 0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      puVar4 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      local_90 = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      puVar15 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_0010e628:
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x22a0;
    local_b0 = 0x94;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  iVar5 = PyObject_SetItem(puVar8,puVar16,local_38);
  if (iVar5 < 0) {
    local_88 = (undefined *)0x0;
    local_b4 = 0x22a2;
    local_b0 = 0x94;
    local_8c = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_80 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_9c = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_a0 = (code *)0x0;
    iVar5 = 0;
    local_ac = (undefined *)0x0;
    local_98 = (code *)0x0;
    local_a4 = (code *)0x0;
    local_a8 = (code *)0x0;
    local_84 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x22ad;
    local_b0 = 0x95;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_38,DAT_0015d6ac/*=print_msg*/);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x22af;
    local_b0 = 0x95;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  puVar4 = DAT_0015edbc/*=PRES_TIME_CH%d_FTR*/;
  local_38 = (undefined *)0x0;
  if (DAT_0015edbc/*=PRES_TIME_CH%d_FTR*/ != &_Py_NoneStruct) {
    iVar6 = *(int *)(puVar16 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar5 == 0) || (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar5 != 0)) {
      local_38 = (undefined *)PyUnicode_Format(puVar4,puVar16);
      goto LAB_0010e720;
    }
  }
  local_38 = (undefined *)PyNumber_Remainder(puVar4,puVar16);
LAB_0010e720:
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x22b2;
    local_b0 = 0x95;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
  }
  else {
    puVar7 = (undefined *)PyTuple_New(1);
    puVar4 = local_38;
    if (puVar7 == (undefined *)0x0) {
      local_b4 = 0x22b4;
      local_b0 = 0x95;
      iVar5 = 0;
      pcVar14 = (code *)0x0;
      puVar4 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      local_90 = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      puVar15 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_84 = (undefined *)0x0;
    }
    else {
      local_38 = (undefined *)0x0;
      *(undefined **)(puVar7 + 0xc) = puVar4;
      local_38 = (undefined *)PyDict_New();
      if (local_38 == (undefined *)0x0) {
        local_b4 = 0x22b9;
        local_b0 = 0x95;
        iVar5 = 0;
        pcVar14 = (code *)0x0;
        puVar4 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_90 = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        puVar15 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        local_a8 = (code *)(undefined *)0x0;
        local_a4 = (code *)(undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_84 = (undefined *)0x0;
      }
      else {
        puVar4 = (undefined *)PyList_New(0);
        if (puVar4 == (undefined *)0x0) {
          local_b4 = 0x22bb;
          local_b0 = 0x95;
          iVar5 = 0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
        }
        else {
          local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
          if (local_3c != (undefined *)0x0) {
            pcVar14 = (code *)FUN_0002e468(local_3c,puVar16);
            if (pcVar14 == (code *)0x0) {
              local_b4 = 0x22bf;
              local_b0 = 0x95;
              iVar5 = 0;
              local_ac = (undefined *)0x0;
              local_a0 = (code *)0x0;
              local_9c = (code *)0x0;
              local_98 = (code *)0x0;
              local_90 = (undefined *)0x0;
              local_88 = (undefined *)0x0;
              local_80 = (undefined *)0x0;
              puVar15 = (undefined *)0x0;
              puVar16 = (undefined *)0x0;
              local_a8 = (code *)(undefined *)0x0;
              local_a4 = (code *)(undefined *)0x0;
              local_8c = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              goto LAB_0010f534;
            }
            FUN_00026bb0/*=Py_DECREF*/(local_3c);
            local_3c = (undefined *)0x0;
            uVar13 = *(undefined4 *)(pcVar14 + 4);
            iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
            if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar5 == 0)) {
              local_3c = (undefined *)PyObject_GetIter(pcVar14);
              if (local_3c == (undefined *)0x0) {
                local_b4 = 0x22c6;
                local_b0 = 0x95;
                iVar5 = 0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                local_90 = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                puVar15 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              local_a0 = *(code **)(*(int *)(local_3c + 4) + 0x70);
              if (local_a0 == (code *)0x0) {
                local_88 = (undefined *)0x0;
                local_b4 = 0x22c8;
                local_b0 = 0x95;
                local_8c = (undefined *)0x0;
                iVar5 = 0;
                local_80 = (undefined *)0x0;
                local_9c = (code *)0x0;
                local_a0 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_98 = (code *)0x0;
                local_a4 = (code *)0x0;
                local_a8 = (code *)0x0;
                local_84 = (undefined *)0x0;
                local_90 = (undefined *)0x0;
                puVar15 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              iVar5 = -1;
            }
            else {
              local_3c = pcVar14;
              FUN_00027a8c/*=Py_INCREF*/(pcVar14);
              local_a0 = (code *)0x0;
              iVar5 = 0;
            }
            FUN_00026bb0/*=Py_DECREF*/(pcVar14);
            do {
              puVar15 = local_3c;
              if (local_a0 == (code *)0x0) {
                iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyList_Type);
                if (iVar6 == 0) {
                  if (*(int *)(puVar15 + 8) <= iVar5) goto LAB_0010e978;
                  puVar15 = *(undefined **)(puVar15 + iVar5 * 4 + 0xc);
                }
                else {
                  if (*(int *)(puVar15 + 8) <= iVar5) goto LAB_0010e978;
                  puVar15 = *(undefined **)(*(int *)(puVar15 + 0xc) + iVar5 * 4);
                }
                iVar5 = iVar5 + 1;
                FUN_00027a8c/*=Py_INCREF*/(puVar15);
              }
              else {
                puVar15 = (undefined *)(*local_a0)(local_3c);
                if (puVar15 == (undefined *)0x0) goto code_r0x0010e94c;
              }
              FUN_00027104/*=Py_XDECREF*/(local_78);
              pcVar14 = (code *)PyTuple_New(2);
              local_78 = puVar15;
              if (pcVar14 == (code *)0x0) {
                local_b4 = 0x22ec;
                local_b0 = 0x95;
                iVar5 = 0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                local_90 = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                puVar15 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00027a8c/*=Py_INCREF*/(puVar15);
              *(undefined **)(pcVar14 + 0xc) = puVar15;
              uVar13 = DAT_0015dbb0;
              FUN_00027a8c/*=Py_INCREF*/(DAT_0015dbb0);
              *(undefined4 *)(pcVar14 + 0x10) = uVar13;
              puVar15 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc2c,pcVar14,0);
              if (puVar15 == (undefined *)0x0) {
                local_b4 = 0x22f4;
                local_b0 = 0x95;
                iVar5 = 0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                local_90 = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(pcVar14);
              iVar6 = FUN_00027f04(puVar4,puVar15);
              if (iVar6 != 0) {
                pcVar14 = (code *)0x0;
                local_88 = (undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_b4 = 0x22f7;
                local_b0 = 0x95;
                local_80 = (undefined *)0x0;
                iVar5 = 0;
                local_9c = (code *)0x0;
                local_a0 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_98 = (code *)0x0;
                local_a4 = (code *)0x0;
                local_a8 = (code *)0x0;
                local_84 = (undefined *)0x0;
                local_90 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar15);
            } while( true );
          }
          local_b4 = 0x22bd;
          local_b0 = 0x95;
          iVar5 = 0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
        }
      }
    }
  }
  goto LAB_0010f534;
code_r0x0010e94c:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      local_b4 = 0x22e4;
      local_b0 = 0x95;
      iVar5 = 0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      local_90 = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      puVar15 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_0010e978:
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,puVar4);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x22fb;
    local_b0 = 0x95;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  iVar5 = PyDict_SetItem(local_38,DAT_0015d69c/*=msg*/,local_3c);
  if (iVar5 < 0) {
    local_88 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_b4 = 0x22fe;
    local_b0 = 0x95;
    local_80 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_9c = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_a0 = (code *)0x0;
    iVar5 = 0;
    local_ac = (undefined *)0x0;
    local_98 = (code *)0x0;
    local_a4 = (code *)0x0;
    local_a8 = (code *)0x0;
    local_84 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar8,puVar7,local_38);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2300;
    local_b0 = 0x95;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_3c = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x230e;
    local_b0 = 0x96;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015d6ac/*=print_msg*/);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x2310;
    local_b0 = 0x96;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  puVar4 = DAT_0015ea90/*=PRES_DATA_CH%d_FTR_WAVE*/;
  local_3c = (undefined *)0x0;
  if (DAT_0015ea90/*=PRES_DATA_CH%d_FTR_WAVE*/ != &_Py_NoneStruct) {
    iVar6 = *(int *)(puVar16 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar5 == 0) || (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar5 != 0)) {
      local_3c = (undefined *)PyUnicode_Format(puVar4,puVar16);
      goto LAB_0010eac4;
    }
  }
  local_3c = (undefined *)PyNumber_Remainder(puVar4,puVar16);
LAB_0010eac4:
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2313;
    local_b0 = 0x96;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar7 = (undefined *)PyTuple_New(1);
  puVar4 = local_3c;
  if (puVar7 == (undefined *)0x0) {
    local_b4 = 0x2315;
    local_b0 = 0x96;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  local_3c = (undefined *)0x0;
  *(undefined **)(puVar7 + 0xc) = puVar4;
  local_3c = (undefined *)PyDict_New();
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x231a;
    local_b0 = 0x96;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x231c;
    local_b0 = 0x96;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar4 = (undefined *)FUN_0002e468(puVar8,puVar16);
  if (puVar4 == (undefined *)0x0) {
    local_b4 = 0x231e;
    local_b0 = 0x96;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,puVar4);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x2321;
    local_b0 = 0x96;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  iVar5 = PyDict_SetItem(local_3c,DAT_0015d69c/*=msg*/,puVar8);
  if (iVar5 < 0) {
    local_88 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_b4 = 0x2324;
    local_b0 = 0x96;
    local_80 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_9c = (code *)0x0;
    puVar4 = (undefined *)0x0;
    local_a0 = (code *)0x0;
    iVar5 = 0;
    local_ac = (undefined *)0x0;
    local_98 = (code *)0x0;
    local_a4 = (code *)0x0;
    local_a8 = (code *)0x0;
    local_84 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_38,puVar7,local_3c);
  if (iVar5 == 0) goto LAB_00114eec;
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  local_74 = (code *)puVar16;
  goto LAB_0010dce4;
LAB_00114eec:
  local_b4 = 0x2326;
  local_b0 = 0x96;
  puVar8 = (undefined *)0x0;
  iVar5 = 0;
  pcVar14 = (code *)0x0;
  puVar4 = (undefined *)0x0;
  local_ac = (undefined *)0x0;
  local_a0 = (code *)0x0;
  local_9c = (code *)0x0;
  local_98 = (code *)0x0;
  local_90 = (undefined *)0x0;
  local_88 = (undefined *)0x0;
  local_80 = (undefined *)0x0;
  puVar15 = (undefined *)0x0;
  puVar16 = (undefined *)0x0;
  local_a8 = (code *)(undefined *)0x0;
  local_a4 = (code *)(undefined *)0x0;
  local_8c = (undefined *)0x0;
  local_84 = (undefined *)0x0;
  goto LAB_0010f534;
LAB_0010ed30:
  puVar15 = local_94;
  if (local_a8 == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(puVar4 + 8) <= (int)local_ac) goto LAB_0010efe4;
      puVar8 = *(undefined **)(puVar4 + (int)local_ac * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar4 + 8) <= (int)local_ac) goto LAB_0010efe4;
      puVar8 = *(undefined **)(*(int *)(puVar4 + 0xc) + (int)local_ac * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/(puVar8);
    local_ac = (undefined *)((int)local_ac + 1);
  }
  else {
    puVar8 = (undefined *)(*local_a8)(puVar4);
    if (puVar8 == (undefined *)0x0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_0010efe4;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        local_b4 = 0x245c;
        local_b0 = 0xa1;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (code *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      PyErr_Clear();
LAB_0010efe4:
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
      if (puVar4 == (undefined *)0x0) {
        local_b4 = 0x254a;
        local_b0 = 0xa7;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (code *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      iVar5 = PyObject_Size();
      if (iVar5 == -1) {
        local_b4 = 0x254c;
        local_b0 = 0xa7;
        puVar15 = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_8c = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_9c = (code *)0x0;
        puVar7 = (undefined *)0x0;
        local_a0 = (code *)0x0;
        iVar5 = 0;
        local_ac = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        local_98 = (code *)0x0;
        local_a4 = (code *)0x0;
        local_a8 = (code *)0x0;
        local_84 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      puVar4 = (undefined *)PyLong_FromSsize_t(iVar5);
      if (puVar4 == (undefined *)0x0) {
        local_b4 = 0x254e;
        local_b0 = 0xa7;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (code *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      local_38 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,puVar4);
      if (local_38 == (undefined *)0x0) {
        local_b4 = 0x2550;
        local_b0 = 0xa7;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (code *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      puVar4 = local_38;
      uVar13 = *(undefined4 *)(local_38 + 4);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
      if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar5 == 0)) {
        puVar4 = (undefined *)PyObject_GetIter(puVar4);
        if (puVar4 == (undefined *)0x0) {
          local_b4 = 0x2557;
          local_b0 = 0xa7;
          puVar15 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a8 = (code *)0x0;
          local_a4 = (code *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        local_9c = *(code **)(*(int *)(puVar4 + 4) + 0x70);
        if (local_9c == (code *)0x0) {
          local_b4 = 0x2559;
          local_b0 = 0xa7;
          puVar15 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a8 = (code *)0x0;
          local_a4 = (code *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        local_a4 = (code *)0xffffffff;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(puVar4);
        local_a4 = (code *)0x0;
        local_9c = (code *)0x0;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_38);
      local_38 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      goto LAB_0010f0e4;
    }
  }
  local_94 = puVar8;
  FUN_00027104/*=Py_XDECREF*/(puVar15);
  puVar8 = (undefined *)PyList_New(0);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x246c;
    local_b0 = 0xa2;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
  }
  else {
    local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
    if (local_38 != (undefined *)0x0) {
      puVar7 = (undefined *)FUN_0002e468(local_38,local_94);
      if (puVar7 == (undefined *)0x0) {
        local_b4 = 0x2470;
        local_b0 = 0xa2;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_90 = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        puVar15 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        local_a8 = (code *)(undefined *)0x0;
        local_a4 = (code *)(undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_38);
      uVar13 = *(undefined4 *)(puVar7 + 4);
      local_38 = (undefined *)0x0;
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
      if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar5 == 0)) {
        local_38 = (undefined *)PyObject_GetIter(puVar7);
        if (local_38 == (undefined *)0x0) {
          local_b4 = 0x2477;
          local_b0 = 0xa2;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        pcVar14 = *(code **)(*(int *)(local_38 + 4) + 0x70);
        if (pcVar14 == (code *)0x0) {
          local_b4 = 0x2479;
          local_b0 = 0xa2;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        iVar6 = -1;
      }
      else {
        pcVar14 = (code *)0x0;
        iVar6 = 0;
        local_38 = puVar7;
        FUN_00027a8c/*=Py_INCREF*/(puVar7);
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      do {
        puVar15 = local_38;
        if (pcVar14 == (code *)0x0) {
          iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_38 + 4),&PyList_Type);
          if (iVar5 == 0) {
            if (*(int *)(puVar15 + 8) <= iVar6) goto LAB_0010f630;
            puVar15 = *(undefined **)(puVar15 + iVar6 * 4 + 0xc);
          }
          else {
            if (*(int *)(puVar15 + 8) <= iVar6) goto LAB_0010f630;
            puVar15 = *(undefined **)(*(int *)(puVar15 + 0xc) + iVar6 * 4);
          }
          iVar6 = iVar6 + 1;
          FUN_00027a8c/*=Py_INCREF*/(puVar15);
        }
        else {
          puVar15 = (undefined *)(*pcVar14)(local_38);
          if (puVar15 == (undefined *)0x0) goto code_r0x0010f604;
        }
        FUN_00027104/*=Py_XDECREF*/(local_78);
        puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
        local_78 = puVar15;
        if (puVar7 == (undefined *)0x0) {
          local_b4 = 0x249d;
          local_b0 = 0xa2;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        local_3c = (undefined *)FUN_0002e468(puVar7,local_94);
        if (local_3c == (undefined *)0x0) {
          local_b4 = 0x249f;
          local_b0 = 0xa2;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        iVar5 = 0;
        FUN_00026bb0/*=Py_DECREF*/(puVar7);
        puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,0xffffffff,1);
        if (puVar7 == (undefined *)0x0) {
          local_b4 = 0x24a2;
          local_b0 = 0xa2;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        local_3c = (undefined *)PyNumber_Subtract(puVar15,puVar7);
        if (local_3c == (undefined *)0x0) {
          local_b4 = 0x24a5;
          local_b0 = 0xa2;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar7);
        iVar12 = FUN_00027f04(puVar8,local_3c);
        if (iVar12 != 0) {
          local_88 = (undefined *)0x0;
          local_b4 = 0x24a8;
          local_b0 = 0xa2;
          local_8c = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_9c = (code *)0x0;
          puVar9 = (undefined *)0x0;
          local_a0 = (code *)0x0;
          puVar7 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_98 = (code *)0x0;
          local_a4 = (code *)0x0;
          local_a8 = (code *)0x0;
          local_84 = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
      } while( true );
    }
    local_b4 = 0x246e;
    local_b0 = 0xa2;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
  }
  goto LAB_0010f534;
LAB_0010f0e4:
  puVar15 = local_94;
  if (local_9c == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(puVar4 + 8) <= (int)local_a4) goto LAB_0010fc30;
      local_38 = *(undefined **)(puVar4 + (int)local_a4 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar4 + 8) <= (int)local_a4) goto LAB_0010fc30;
      local_38 = *(undefined **)(*(int *)(puVar4 + 0xc) + (int)local_a4 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/();
    local_a4 = (code *)((int)local_a4 + 1);
  }
  else {
    local_38 = (undefined *)(*local_9c)(puVar4);
    if (local_38 == (undefined *)0x0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_0010fc30;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        local_b4 = 0x2575;
        local_b0 = 0xa7;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (code *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        goto LAB_0010f534;
      }
      PyErr_Clear();
LAB_0010fc30:
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      iVar5 = PyList_New(0);
      if (iVar5 == 0) {
        local_b4 = 0x28b6;
        local_b0 = 0xbc;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        puVar4 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (code *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        goto LAB_0010f534;
      }
      local_a8 = (code *)DAT_0015cc98;
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
      pcVar14 = (code *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
      if (pcVar14 == (code *)0x0) {
        local_b4 = 0x28c8;
        local_b0 = 0xbd;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        goto LAB_0010f534;
      }
      iVar6 = PyObject_Size();
      if (iVar6 == -1) {
        local_b4 = 0x28ca;
        local_b0 = 0xbd;
        puVar15 = (undefined *)0x0;
        local_9c = (code *)0x0;
        puVar9 = (undefined *)0x0;
        local_a0 = (code *)0x0;
        puVar8 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_98 = (code *)0x0;
        puVar4 = (undefined *)0x0;
        local_a4 = (code *)0x0;
        goto LAB_0010f534;
      }
      FUN_00026bb0/*=Py_DECREF*/(pcVar14);
      pcVar14 = (code *)PyLong_FromSsize_t(iVar6);
      if (pcVar14 == (code *)0x0) {
        local_b4 = 0x28cc;
        local_b0 = 0xbd;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        goto LAB_0010f534;
      }
      puVar4 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,pcVar14);
      if (puVar4 == (undefined *)0x0) {
        local_b4 = 0x28ce;
        local_b0 = 0xbd;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (code *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        goto LAB_0010f534;
      }
      FUN_00026bb0/*=Py_DECREF*/(pcVar14);
      uVar13 = *(undefined4 *)(puVar4 + 4);
      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
      if ((iVar6 == 0) && (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar6 == 0)) {
        pcVar14 = (code *)PyObject_GetIter(puVar4);
        if (pcVar14 == (code *)0x0) {
          local_b4 = 0x28d5;
          local_b0 = 0xbd;
          puVar15 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a4 = (code *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          goto LAB_0010f534;
        }
        local_58 = *(code **)(*(int *)(pcVar14 + 4) + 0x70);
        if (local_58 == (code *)0x0) {
          local_b4 = 0x28d7;
          local_b0 = 0xbd;
          puVar15 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a4 = (code *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          goto LAB_0010f534;
        }
        local_5c = -1;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(puVar4);
        local_5c = 0;
        local_58 = (code *)0x0;
        pcVar14 = (code *)puVar4;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      local_9c = (code *)0x0;
      local_a0 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_70 = (code *)0x0;
      local_74 = (code *)0x0;
      goto LAB_0010fd4c;
    }
  }
  puVar2 = local_38;
  local_94 = local_38;
  FUN_00027104/*=Py_XDECREF*/(puVar15);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)PyNumber_Lshift(DAT_0015ccc4,puVar2);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x2585;
    local_b0 = 0xa8;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar9 = (undefined *)PyNumber_And(local_38,local_64);
  if (puVar9 == (undefined *)0x0) {
    local_b4 = 0x2587;
    local_b0 = 0xa8;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_00029ee4(puVar9,DAT_0015cc98,0);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x258a;
    local_b0 = 0xa8;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  puVar15 = (undefined *)FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_38);
  if ((int)puVar15 < 0) goto LAB_00116990;
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  if (puVar15 == (undefined *)0x0) {
    puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
    if (puVar9 == (undefined *)0x0) {
      local_b4 = 0x25aa;
      local_b0 = 0xaa;
      puVar8 = (undefined *)0x0;
      iVar5 = 0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      puVar15 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
    }
    else {
      local_3c = (undefined *)FUN_0002e468(puVar9,puVar2);
      if (local_3c == (undefined *)0x0) {
        local_b4 = 0x25ac;
        local_b0 = 0xaa;
        puVar8 = (undefined *)0x0;
        iVar5 = 0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        puVar15 = (undefined *)0x0;
        local_a8 = (code *)(undefined *)0x0;
        local_a4 = (code *)(undefined *)0x0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,0);
        if (puVar9 == (undefined *)0x0) {
          local_b4 = 0x25af;
          local_b0 = 0xaa;
          puVar8 = (undefined *)0x0;
          iVar5 = 0;
          puVar7 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          puVar15 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(local_3c);
          local_3c = puVar15;
          local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
          if (local_3c == (undefined *)0x0) {
            local_b4 = 0x25b2;
            local_b0 = 0xaa;
            puVar8 = (undefined *)0x0;
            iVar5 = 0;
            puVar7 = (undefined *)0x0;
            pcVar14 = (code *)0x0;
            local_ac = (undefined *)0x0;
            local_a0 = (code *)0x0;
            local_9c = (code *)0x0;
            local_98 = (code *)0x0;
            puVar15 = (undefined *)0x0;
            local_a8 = (code *)(undefined *)0x0;
            local_a4 = (code *)(undefined *)0x0;
          }
          else {
            puVar8 = (undefined *)FUN_0002e468(local_3c,puVar2);
            if (puVar8 == (undefined *)0x0) {
              local_9c = (code *)0x0;
              local_a0 = (code *)0x0;
              pcVar14 = (code *)0x0;
              local_ac = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              local_98 = (code *)0x0;
              iVar5 = 0;
              local_a4 = (code *)0x0;
              local_a8 = (code *)0x0;
              local_b4 = 0x25b4;
              local_b0 = 0xaa;
              puVar15 = (undefined *)0x0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(local_3c);
              local_3c = puVar15;
              local_3c = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,0xffffffff,1);
              if (local_3c == (undefined *)0x0) {
                local_b4 = 0x25b7;
                local_b0 = 0xaa;
                iVar5 = 0;
                puVar7 = (undefined *)0x0;
                pcVar14 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                puVar15 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar8);
              puVar8 = (undefined *)PyObject_RichCompare(puVar9,local_3c,0);
              if (puVar8 == (undefined *)0x0) {
                local_b4 = 0x25ba;
                local_b0 = 0xaa;
                iVar5 = 0;
                puVar7 = (undefined *)0x0;
                pcVar14 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                puVar15 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar9);
              FUN_00026bb0/*=Py_DECREF*/(local_3c);
              local_3c = puVar15;
              iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar8);
              if (iVar5 < 0) {
                local_9c = (code *)0x0;
                local_b4 = 0x25bd;
                local_b0 = 0xaa;
                local_a0 = (code *)0x0;
                pcVar14 = (code *)0x0;
                local_ac = (undefined *)0x0;
                puVar9 = (undefined *)0x0;
                local_98 = (code *)0x0;
                puVar7 = (undefined *)0x0;
                local_a4 = (code *)0x0;
                iVar5 = 0;
                local_a8 = (code *)0x0;
                puVar15 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar8);
              if (iVar5 != 0) {
                puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                if (puVar8 == (undefined *)0x0) {
                  local_b4 = 0x25c0;
                  local_b0 = 0xaa;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  pcVar14 = (code *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                }
                else {
                  local_3c = (undefined *)FUN_0002e468(puVar8,puVar2);
                  if (local_3c != (undefined *)0x0) {
                    FUN_00026bb0/*=Py_DECREF*/(puVar8);
                    local_38 = local_3c;
                    goto LAB_0010f338;
                  }
                  local_b4 = 0x25c2;
                  local_b0 = 0xaa;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  pcVar14 = (code *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  local_3c = (undefined *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                }
                goto LAB_0010f534;
              }
              local_3c = (undefined *)PyList_New(0);
              if (local_3c == (undefined *)0x0) {
                local_b4 = 0x25c8;
                local_b0 = 0xaa;
                puVar8 = (undefined *)0x0;
                iVar5 = 0;
                puVar9 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                pcVar14 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                puVar15 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
              }
              else {
                puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                if (puVar8 != (undefined *)0x0) {
                  puVar9 = (undefined *)FUN_0002e468(puVar8,puVar2);
                  if (puVar9 == (undefined *)0x0) {
                    local_b4 = 0x25cc;
                    local_b0 = 0xaa;
                    iVar5 = 0;
                    puVar7 = (undefined *)0x0;
                    pcVar14 = (code *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a0 = (code *)0x0;
                    local_9c = (code *)0x0;
                    local_98 = (code *)0x0;
                    puVar15 = (undefined *)0x0;
                    local_a8 = (code *)(undefined *)0x0;
                    local_a4 = (code *)(undefined *)0x0;
                    goto LAB_0010f534;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                  uVar13 = *(undefined4 *)(puVar9 + 4);
                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                  if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar5 == 0)) {
                    puVar8 = (undefined *)PyObject_GetIter(puVar9);
                    if (puVar8 == (undefined *)0x0) {
                      local_9c = (code *)0x0;
                      local_a0 = (code *)0x0;
                      pcVar14 = (code *)0x0;
                      local_ac = (undefined *)0x0;
                      puVar7 = (undefined *)0x0;
                      local_98 = (code *)0x0;
                      iVar5 = 0;
                      local_a4 = (code *)0x0;
                      local_a8 = (code *)0x0;
                      local_b4 = 0x25d3;
                      local_b0 = 0xaa;
                      puVar15 = (undefined *)0x0;
                      goto LAB_0010f534;
                    }
                    pcVar14 = *(code **)(*(int *)(puVar8 + 4) + 0x70);
                    if (pcVar14 == (code *)0x0) {
                      local_b4 = 0x25d5;
                      local_b0 = 0xaa;
                      iVar5 = 0;
                      puVar7 = (undefined *)0x0;
                      pcVar14 = (code *)0x0;
                      local_ac = (undefined *)0x0;
                      local_a0 = (code *)0x0;
                      local_9c = (code *)0x0;
                      local_98 = (code *)0x0;
                      puVar15 = (undefined *)0x0;
                      local_a8 = (code *)(undefined *)0x0;
                      local_a4 = (code *)(undefined *)0x0;
                      goto LAB_0010f534;
                    }
                    iVar5 = -1;
                  }
                  else {
                    pcVar14 = (code *)0x0;
                    FUN_00027a8c/*=Py_INCREF*/(puVar9);
                    iVar5 = 0;
                    puVar8 = puVar9;
                  }
                  do {
                    puVar15 = local_80;
                    FUN_00026bb0/*=Py_DECREF*/(puVar9);
                    if (pcVar14 == (code *)0x0) {
                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyList_Type);
                      if (iVar6 == 0) {
                        if (*(int *)(puVar8 + 8) <= iVar5) goto LAB_0011029c;
                        puVar9 = *(undefined **)(puVar8 + iVar5 * 4 + 0xc);
                      }
                      else {
                        if (*(int *)(puVar8 + 8) <= iVar5) goto LAB_0011029c;
                        puVar9 = *(undefined **)(*(int *)(puVar8 + 0xc) + iVar5 * 4);
                      }
                      iVar5 = iVar5 + 1;
                      FUN_00027a8c/*=Py_INCREF*/(puVar9);
                    }
                    else {
                      puVar9 = (undefined *)(*pcVar14)(puVar8);
                      if (puVar9 == (undefined *)0x0) goto code_r0x00110270;
                    }
                    local_80 = puVar9;
                    FUN_00027104/*=Py_XDECREF*/(puVar15);
                    puVar9 = (undefined *)PyNumber_Negative(local_80);
                    if (puVar9 == (undefined *)0x0) {
                      local_b4 = 0x25f9;
                      local_b0 = 0xaa;
                      iVar5 = 0;
                      puVar7 = (undefined *)0x0;
                      pcVar14 = (code *)0x0;
                      local_ac = (undefined *)0x0;
                      local_a0 = (code *)0x0;
                      local_9c = (code *)0x0;
                      local_98 = (code *)0x0;
                      puVar15 = (undefined *)0x0;
                      local_a8 = (code *)(undefined *)0x0;
                      local_a4 = (code *)(undefined *)0x0;
                      goto LAB_0010f534;
                    }
                    iVar6 = FUN_00027f04(local_3c,puVar9);
                    if (iVar6 != 0) {
                      local_9c = (code *)0x0;
                      local_b4 = 0x25fb;
                      local_b0 = 0xaa;
                      local_a0 = (code *)0x0;
                      pcVar14 = (code *)0x0;
                      local_ac = (undefined *)0x0;
                      puVar7 = (undefined *)0x0;
                      local_98 = (code *)0x0;
                      iVar5 = 0;
                      local_a4 = (code *)0x0;
                      local_a8 = (code *)0x0;
                      puVar15 = (undefined *)0x0;
                      goto LAB_0010f534;
                    }
                  } while( true );
                }
                local_b4 = 0x25ca;
                local_b0 = 0xaa;
                iVar5 = 0;
                puVar9 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                pcVar14 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                puVar15 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
              }
            }
          }
        }
      }
    }
    goto LAB_0010f534;
  }
  goto LAB_0010f0e4;
LAB_0010fd4c:
  puVar4 = local_94;
  if (local_58 == (code *)0x0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(pcVar14 + 4),&PyList_Type);
    if (iVar6 == 0) {
      if (*(int *)(pcVar14 + 8) <= local_5c) goto LAB_00111880;
      puVar15 = *(undefined **)(pcVar14 + local_5c * 4 + 0xc);
    }
    else {
      if (*(int *)(pcVar14 + 8) <= local_5c) goto LAB_00111880;
      puVar15 = *(undefined **)(*(int *)(pcVar14 + 0xc) + local_5c * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/(puVar15);
    local_5c = local_5c + 1;
  }
  else {
    puVar15 = (undefined *)(*local_58)(pcVar14);
    if (puVar15 == (undefined *)0x0) {
      iVar6 = PyErr_Occurred();
      if (iVar6 == 0) goto LAB_00111880;
      iVar6 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar6,PyExc_StopIteration);
      if (iVar6 == 0) {
        local_98 = local_70;
        local_a4 = local_74;
        local_b4 = 0x28f3;
        local_b0 = 0xbd;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      PyErr_Clear();
LAB_00111880:
      FUN_00026bb0/*=Py_DECREF*/(pcVar14);
      FUN_00027104/*=Py_XDECREF*/(0);
      iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_64);
      pcVar14 = (code *)DAT_0015d11c;
      if (iVar6 < 0) {
        pcVar14 = (code *)0x0;
        local_98 = local_70;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_b4 = 0x2bd4;
        local_b0 = 0xcc;
        local_a4 = local_74;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      if (iVar6 == 0) {
        FUN_00027a8c/*=Py_INCREF*/(DAT_0015d11c);
      }
      else {
        puVar15 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc24,iVar5);
        if (puVar15 == (undefined *)0x0) {
          local_98 = local_70;
          local_a4 = local_74;
          local_b4 = 0x2bd6;
          local_b0 = 0xcc;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          puVar4 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        if (*(int *)(iVar5 + 8) == -1) {
          pcVar14 = (code *)0x0;
          local_98 = local_70;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_b4 = 0x2bd8;
          local_b0 = 0xcc;
          local_a4 = local_74;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        puVar8 = (undefined *)PyLong_FromSsize_t();
        if (puVar8 == (undefined *)0x0) {
          local_98 = local_70;
          local_a4 = local_74;
          local_b4 = 0x2bd9;
          local_b0 = 0xcc;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          puVar4 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        pcVar14 = (code *)PyNumber_TrueDivide(puVar15,puVar8);
        if (pcVar14 == (code *)0x0) {
          local_98 = local_70;
          local_b4 = 0x2bdb;
          local_b0 = 0xcc;
          local_a4 = local_74;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar15);
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
      }
      puVar7 = (undefined *)PyLong_FromLong(0);
      if (puVar7 == (undefined *)0x0) {
        local_98 = local_70;
        local_a4 = local_74;
        local_b4 = 0x2be5;
        local_b0 = 0xcc;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      iVar6 = PyTuple_New(4);
      if (iVar6 == 0) {
        local_98 = local_70;
        local_b4 = 0x2be7;
        local_b0 = 0xcc;
        local_a4 = local_74;
        puVar15 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      FUN_00027a8c/*=Py_INCREF*/(local_a8);
      *(code **)(iVar6 + 0x10) = pcVar14;
      *(code **)(iVar6 + 0xc) = local_a8;
      *(undefined **)(iVar6 + 0x14) = puVar7;
      FUN_00027a8c/*=Py_INCREF*/(puVar1);
      *(undefined **)(iVar6 + 0x18) = puVar1;
      goto LAB_00111948;
    }
  }
  local_94 = puVar15;
  FUN_00027104/*=Py_XDECREF*/(puVar4);
  puVar4 = (undefined *)PyNumber_Lshift(DAT_0015ccc4,local_94);
  if (puVar4 == (undefined *)0x0) {
    local_98 = local_70;
    local_a4 = local_74;
    local_b4 = 0x2903;
    local_b0 = 0xbe;
    puVar15 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar8 = (undefined *)PyNumber_And(puVar4,local_64);
  if (puVar8 == (undefined *)0x0) {
    local_98 = local_70;
    local_b4 = 0x2905;
    local_b0 = 0xbe;
    local_a4 = local_74;
    puVar15 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_00029ee4(puVar8,DAT_0015cc98,0);
  if (puVar4 == (undefined *)0x0) {
    local_98 = local_70;
    local_b4 = 0x2908;
    local_b0 = 0xbe;
    local_a4 = local_74;
    puVar15 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar4);
  if (iVar6 < 0) goto LAB_00118c40;
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  if (iVar6 == 0) {
    puVar4 = (undefined *)PyList_New(0);
    if (puVar4 == (undefined *)0x0) {
      local_98 = local_70;
      local_a4 = local_74;
      local_b4 = 0x2928;
      local_b0 = 0xc0;
      puVar15 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
    }
    else {
      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
      if (puVar8 != (undefined *)0x0) {
        local_3c = (undefined *)FUN_0002e468(puVar8,local_94);
        if (local_3c == (undefined *)0x0) {
          local_98 = local_70;
          local_b4 = 0x292c;
          local_b0 = 0xc0;
          local_a4 = local_74;
          puVar15 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          goto LAB_0010f534;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
        puVar8 = local_3c;
        uVar13 = *(undefined4 *)(local_3c + 4);
        iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
        if ((iVar6 == 0) && (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar6 == 0)) {
          puVar8 = (undefined *)PyObject_GetIter(puVar8);
          if (puVar8 == (undefined *)0x0) {
            local_98 = local_70;
            local_b4 = 0x2933;
            local_b0 = 0xc0;
            local_a4 = local_74;
            puVar15 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            goto LAB_0010f534;
          }
          pcVar17 = *(code **)(*(int *)(puVar8 + 4) + 0x70);
          if (pcVar17 == (code *)0x0) {
            local_98 = local_70;
            local_b4 = 0x2935;
            local_b0 = 0xc0;
            local_a4 = local_74;
            puVar15 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            goto LAB_0010f534;
          }
          iVar6 = -1;
        }
        else {
          iVar6 = 0;
          pcVar17 = (code *)0x0;
          FUN_00027a8c/*=Py_INCREF*/(puVar8);
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        do {
          if (pcVar17 == (code *)0x0) {
            iVar12 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyList_Type);
            if (iVar12 == 0) {
              if (*(int *)(puVar8 + 8) <= iVar6) goto LAB_00111a7c;
              local_3c = *(undefined **)(puVar8 + iVar6 * 4 + 0xc);
            }
            else {
              if (*(int *)(puVar8 + 8) <= iVar6) goto LAB_00111a7c;
              local_3c = *(undefined **)(*(int *)(puVar8 + 0xc) + iVar6 * 4);
            }
            iVar6 = iVar6 + 1;
            FUN_00027a8c/*=Py_INCREF*/();
          }
          else {
            local_3c = (undefined *)(*pcVar17)(puVar8);
            if (local_3c == (undefined *)0x0) goto code_r0x00111a50;
          }
          puVar15 = local_3c;
          FUN_00027104/*=Py_XDECREF*/(local_78);
          local_3c = (undefined *)0x0;
          local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
          if (local_3c == (undefined *)0x0) {
            local_78 = puVar15;
            local_b4 = 0x2959;
            local_b0 = 0xc0;
            local_98 = local_70;
            local_a4 = local_74;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            puVar15 = (undefined *)0x0;
            goto LAB_0010f534;
          }
          local_38 = (undefined *)FUN_0002e468(local_3c,local_94);
          if (local_38 == (undefined *)0x0) {
            local_78 = puVar15;
            local_b4 = 0x295b;
            local_b0 = 0xc0;
            local_98 = local_70;
            local_a4 = local_74;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            puVar15 = (undefined *)0x0;
            goto LAB_0010f534;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_3c);
          local_3c = (undefined *)0x0;
          local_3c = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_38,0xffffffff,1);
          if (local_3c == (undefined *)0x0) {
            local_78 = puVar15;
            local_b4 = 0x295e;
            local_b0 = 0xc0;
            local_98 = local_70;
            local_a4 = local_74;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            puVar15 = (undefined *)0x0;
            goto LAB_0010f534;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_38);
          local_38 = (undefined *)0x0;
          local_38 = (undefined *)PyNumber_Subtract(puVar15,local_3c);
          if (local_38 == (undefined *)0x0) {
            local_78 = puVar15;
            local_b4 = 0x2961;
            local_b0 = 0xc0;
            local_98 = local_70;
            local_a4 = local_74;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            puVar15 = (undefined *)0x0;
            goto LAB_0010f534;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_3c);
          local_3c = (undefined *)0x0;
          iVar12 = FUN_00027f04(puVar4,local_38);
          if (iVar12 != 0) {
            local_78 = puVar15;
            local_b4 = 0x2964;
            local_b0 = 0xc0;
            local_98 = local_70;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            local_a4 = local_74;
            puVar15 = (undefined *)0x0;
            goto LAB_0010f534;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_38);
          local_78 = puVar15;
          local_38 = (undefined *)0x0;
        } while( true );
      }
      local_98 = local_70;
      local_b4 = 0x292a;
      local_b0 = 0xc0;
      local_a4 = local_74;
      puVar15 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
    }
    goto LAB_0010f534;
  }
  goto LAB_0010fd4c;
LAB_00118c40:
  local_98 = local_70;
  local_b4 = 0x290b;
  local_b0 = 0xbe;
  local_a4 = local_74;
  puVar15 = (undefined *)0x0;
  puVar9 = (undefined *)0x0;
  puVar8 = (undefined *)0x0;
  puVar7 = (undefined *)0x0;
  goto LAB_0010f534;
code_r0x00111a50:
  iVar6 = PyErr_Occurred();
  if (iVar6 != 0) {
    iVar6 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar6,PyExc_StopIteration);
    if (iVar6 == 0) {
      local_98 = local_70;
      local_b4 = 0x2951;
      local_b0 = 0xc0;
      local_a4 = local_74;
      puVar15 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_00111a7c:
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
  if (puVar8 == (undefined *)0x0) {
    local_98 = local_70;
    local_b4 = 0x2968;
    local_b0 = 0xc0;
    local_a4 = local_74;
    puVar15 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  iVar6 = PyObject_SetItem(puVar8,local_94,puVar4);
  if (iVar6 < 0) {
    puVar15 = (undefined *)0x0;
    local_98 = local_70;
    local_b4 = 0x296a;
    local_b0 = 0xc0;
    local_a4 = local_74;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (puVar4 == (undefined *)0x0) {
    local_98 = local_70;
    local_a4 = local_74;
    local_b4 = 0x2975;
    local_b0 = 0xc1;
    puVar15 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015d6ac/*=print_msg*/);
  if (puVar8 == (undefined *)0x0) {
    local_98 = local_70;
    local_b4 = 0x2977;
    local_b0 = 0xc1;
    local_a4 = local_74;
    puVar15 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = DAT_0015edc8/*=PRES_DATA_CH%d_CAL_WAVE*/;
  if (DAT_0015edc8/*=PRES_DATA_CH%d_CAL_WAVE*/ != &_Py_NoneStruct) {
    iVar12 = *(int *)(local_94 + 4);
    iVar6 = FUN_00029378(*(undefined4 *)(iVar12 + 0x54),0x10000000);
    if ((iVar6 == 0) || (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar12,&PyUnicode_Type), iVar6 != 0)) {
      puVar4 = (undefined *)PyUnicode_Format(puVar4,local_94);
      goto LAB_00111b5c;
    }
  }
  puVar4 = (undefined *)PyNumber_Remainder(puVar4,local_94);
LAB_00111b5c:
  if (puVar4 == (undefined *)0x0) {
    local_98 = local_70;
    local_b4 = 0x297a;
    local_b0 = 0xc1;
    local_a4 = local_74;
    puVar15 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
  }
  else {
    local_38 = (undefined *)PyTuple_New(1);
    if (local_38 == (undefined *)0x0) {
      local_98 = local_70;
      local_b4 = 0x297c;
      local_b0 = 0xc1;
      local_a4 = local_74;
      puVar15 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
    }
    else {
      *(undefined **)(local_38 + 0xc) = puVar4;
      puVar4 = (undefined *)PyDict_New();
      if (puVar4 == (undefined *)0x0) {
        local_98 = local_70;
        local_b4 = 0x2981;
        local_b0 = 0xc1;
        local_a4 = local_74;
        puVar15 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
      }
      else {
        local_3c = (undefined *)PyList_New(0);
        if (local_3c == (undefined *)0x0) {
          local_98 = local_70;
          local_b4 = 0x2983;
          local_b0 = 0xc1;
          local_a4 = local_74;
          puVar15 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
        }
        else {
          puVar15 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
          if (puVar15 != (undefined *)0x0) {
            puVar9 = (undefined *)FUN_0002e468(puVar15,local_94);
            if (puVar9 == (undefined *)0x0) {
              local_98 = local_70;
              local_b4 = 0x2987;
              local_b0 = 0xc1;
              local_a4 = local_74;
              puVar7 = (undefined *)0x0;
              goto LAB_0010f534;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar15);
            uVar13 = *(undefined4 *)(puVar9 + 4);
            iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
            if ((iVar6 == 0) && (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar6 == 0)) {
              puVar15 = (undefined *)PyObject_GetIter(puVar9);
              if (puVar15 == (undefined *)0x0) {
                local_98 = local_70;
                local_b4 = 0x298e;
                local_b0 = 0xc1;
                local_a4 = local_74;
                puVar7 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              local_50 = *(code **)(*(int *)(puVar15 + 4) + 0x70);
              if (local_50 == (code *)0x0) {
                puVar7 = (undefined *)0x0;
                local_98 = local_70;
                local_b4 = 0x2990;
                local_b0 = 0xc1;
                local_a4 = local_74;
                goto LAB_0010f534;
              }
              local_98 = (code *)0xffffffff;
            }
            else {
              FUN_00027a8c/*=Py_INCREF*/(puVar9);
              local_98 = (code *)0x0;
              local_50 = (code *)0x0;
              puVar15 = puVar9;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar9);
            do {
              if (local_50 == (code *)0x0) {
                iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar15 + 4),&PyList_Type);
                if (iVar6 == 0) {
                  if (*(int *)(puVar15 + 8) <= (int)local_98) goto LAB_00111db4;
                  local_a4 = *(code **)(puVar15 + (int)local_98 * 4 + 0xc);
                }
                else {
                  if (*(int *)(puVar15 + 8) <= (int)local_98) goto LAB_00111db4;
                  local_a4 = *(code **)(*(int *)(puVar15 + 0xc) + (int)local_98 * 4);
                }
                FUN_00027a8c/*=Py_INCREF*/(local_a4);
                local_98 = (code *)((int)local_98 + 1);
              }
              else {
                local_a4 = (code *)(*local_50)(puVar15);
                if (local_a4 == (code *)0x0) goto code_r0x00111d88;
              }
              FUN_00027104/*=Py_XDECREF*/(local_88);
              puVar9 = (undefined *)PyTuple_New(2);
              if (puVar9 == (undefined *)0x0) {
                local_88 = local_a4;
                local_b4 = 0x29b4;
                local_b0 = 0xc1;
                local_98 = local_70;
                local_a4 = local_74;
                puVar7 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00027a8c/*=Py_INCREF*/(local_a4);
              *(code **)(puVar9 + 0xc) = local_a4;
              puVar7 = DAT_0015cc98;
              FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
              *(undefined **)(puVar9 + 0x10) = puVar7;
              puVar7 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc2c,puVar9,0);
              if (puVar7 == (undefined *)0x0) {
                local_88 = local_a4;
                local_b4 = 0x29bc;
                local_b0 = 0xc1;
                local_98 = local_70;
                local_a4 = local_74;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar9);
              iVar6 = FUN_00027f04(local_3c,puVar7);
              if (iVar6 != 0) {
                puVar9 = (undefined *)0x0;
                local_88 = local_a4;
                local_b4 = 0x29bf;
                local_b0 = 0xc1;
                local_98 = local_70;
                local_a4 = local_74;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar7);
              local_88 = local_a4;
            } while( true );
          }
          local_98 = local_70;
          local_b4 = 0x2985;
          local_b0 = 0xc1;
          local_a4 = local_74;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
        }
      }
    }
  }
  goto LAB_0010f534;
code_r0x00111d88:
  iVar6 = PyErr_Occurred();
  if (iVar6 != 0) {
    iVar6 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar6,PyExc_StopIteration);
    if (iVar6 == 0) {
      local_98 = local_70;
      local_b4 = 0x29ac;
      local_b0 = 0xc1;
      local_a4 = local_74;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_00111db4:
  puVar9 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(puVar15);
  puVar15 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,local_3c);
  if (puVar15 == (undefined *)0x0) {
    local_98 = local_70;
    local_b4 = 0x29c3;
    local_b0 = 0xc1;
    local_a4 = local_74;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
  }
  else {
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    iVar6 = PyDict_SetItem(puVar4,DAT_0015d69c/*=msg*/,puVar15);
    if (iVar6 < 0) {
      puVar7 = (undefined *)0x0;
      local_98 = local_70;
      local_b4 = 0x29c6;
      local_b0 = 0xc1;
      local_a4 = local_74;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(puVar15);
      iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar8,local_38,puVar4);
      if (iVar6 == 0) {
        local_98 = local_70;
        local_b4 = 0x29c8;
        local_b0 = 0xc1;
        local_a4 = local_74;
        puVar15 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
        FUN_00026bb0/*=Py_DECREF*/(local_38);
        local_38 = (undefined *)0x0;
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        FUN_00026bb0/*=Py_DECREF*/(iVar6);
        puVar15 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
        if (puVar15 == (undefined *)0x0) {
          local_98 = local_70;
          local_a4 = local_74;
          local_b4 = 0x29d6;
          local_b0 = 0xc2;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
        }
        else {
          puVar4 = (undefined *)FUN_0002e468(puVar15,local_94);
          if (puVar4 == (undefined *)0x0) {
            local_98 = local_70;
            local_b4 = 0x29d8;
            local_b0 = 0xc2;
            local_a4 = local_74;
            puVar8 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(puVar15);
            puVar9 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc1c,puVar4);
            puVar15 = puVar9;
            if (puVar9 == (undefined *)0x0) {
              local_98 = local_70;
              local_a4 = local_74;
              local_b4 = 0x29db;
              local_b0 = 0xc2;
              puVar8 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(puVar4);
              puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
              if (puVar4 == (undefined *)0x0) {
                local_98 = local_70;
                local_a4 = local_74;
                local_b4 = 0x29de;
                local_b0 = 0xc2;
                puVar8 = (undefined *)0x0;
                puVar9 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
              }
              else {
                local_38 = (undefined *)FUN_0002e468(puVar4,local_94);
                if (local_38 == (undefined *)0x0) {
                  local_98 = local_70;
                  local_b4 = 0x29e0;
                  local_b0 = 0xc2;
                  local_a4 = local_74;
                  puVar8 = (undefined *)0x0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                  local_98 = (code *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc14,local_38);
                  if (local_98 == (code *)0x0) {
                    local_98 = local_70;
                    local_a4 = local_74;
                    local_b4 = 0x29e3;
                    local_b0 = 0xc2;
                    puVar8 = (undefined *)0x0;
                    puVar9 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    puVar4 = (undefined *)0x0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(local_38);
                    local_38 = (undefined *)0x0;
                    FUN_00027104/*=Py_XDECREF*/(local_74);
                    FUN_00027104/*=Py_XDECREF*/(local_70);
                    puVar4 = (undefined *)PyList_New(0);
                    local_a4 = (code *)puVar9;
                    if (puVar4 == (undefined *)0x0) {
                      puVar9 = (undefined *)0x0;
                      puVar8 = (undefined *)0x0;
                      puVar7 = (undefined *)0x0;
                      local_b4 = 0x29f2;
                      local_b0 = 0xc3;
                      puVar15 = (undefined *)0x0;
                    }
                    else {
                      puVar15 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                      if (puVar15 != (undefined *)0x0) {
                        local_38 = (undefined *)FUN_0002e468(puVar15,local_94);
                        if (local_38 == (undefined *)0x0) {
                          local_b4 = 0x29f6;
                          local_b0 = 0xc3;
                          puVar8 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          puVar7 = (undefined *)0x0;
                          goto LAB_0010f534;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(puVar15);
                        puVar15 = local_38;
                        uVar13 = *(undefined4 *)(local_38 + 4);
                        iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                        if ((iVar6 == 0) && (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar6 == 0)
                           ) {
                          puVar15 = (undefined *)PyObject_GetIter(puVar15);
                          if (puVar15 == (undefined *)0x0) {
                            local_b4 = 0x29fd;
                            local_b0 = 0xc3;
                            puVar8 = (undefined *)0x0;
                            puVar9 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            goto LAB_0010f534;
                          }
                          local_70 = *(code **)(*(int *)(puVar15 + 4) + 0x70);
                          if (local_70 == (code *)0x0) {
                            local_b4 = 0x29ff;
                            local_b0 = 0xc3;
                            puVar8 = (undefined *)0x0;
                            puVar9 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            goto LAB_0010f534;
                          }
                          iVar6 = -1;
                        }
                        else {
                          iVar6 = 0;
                          FUN_00027a8c/*=Py_INCREF*/(puVar15);
                          local_70 = (code *)0x0;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(local_38);
                        local_38 = (undefined *)0x0;
                        do {
                          if (local_70 == (code *)0x0) {
                            iVar12 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar15 + 4),&PyList_Type);
                            if (iVar12 == 0) {
                              if (*(int *)(puVar15 + 8) <= iVar6) goto LAB_00112204;
                              local_38 = *(undefined **)(puVar15 + iVar6 * 4 + 0xc);
                            }
                            else {
                              if (*(int *)(puVar15 + 8) <= iVar6) goto LAB_00112204;
                              local_38 = *(undefined **)(*(int *)(puVar15 + 0xc) + iVar6 * 4);
                            }
                            iVar6 = iVar6 + 1;
                            FUN_00027a8c/*=Py_INCREF*/();
                          }
                          else {
                            local_38 = (undefined *)(*local_70)(puVar15);
                            if (local_38 == (undefined *)0x0) goto code_r0x001121d8;
                          }
                          puVar7 = local_38;
                          FUN_00027104/*=Py_XDECREF*/(local_88);
                          local_38 = (undefined *)0x0;
                          local_38 = (undefined *)PyNumber_Subtract(puVar7,puVar9);
                          if (local_38 == (undefined *)0x0) {
                            local_88 = puVar7;
                            local_b4 = 0x2a23;
                            local_b0 = 0xc3;
                            puVar8 = (undefined *)0x0;
                            puVar9 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            goto LAB_0010f534;
                          }
                          puVar8 = (undefined *)PyNumber_Subtract(local_98,puVar9);
                          if (puVar8 == (undefined *)0x0) {
                            local_88 = puVar7;
                            local_b4 = 0x2a25;
                            local_b0 = 0xc3;
                            puVar9 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            goto LAB_0010f534;
                          }
                          local_3c = (undefined *)PyNumber_TrueDivide(local_38,puVar8);
                          if (local_3c == (undefined *)0x0) {
                            local_88 = puVar7;
                            local_b4 = 0x2a27;
                            local_b0 = 0xc3;
                            puVar9 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            goto LAB_0010f534;
                          }
                          FUN_00026bb0/*=Py_DECREF*/(local_38);
                          local_38 = (undefined *)0x0;
                          FUN_00026bb0/*=Py_DECREF*/(puVar8);
                          iVar12 = FUN_00027f04(puVar4,local_3c);
                          if (iVar12 != 0) {
                            local_b4 = 0x2a2b;
                            local_b0 = 0xc3;
                            local_88 = puVar7;
                            puVar9 = (undefined *)0x0;
                            puVar8 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            goto LAB_0010f534;
                          }
                          FUN_00026bb0/*=Py_DECREF*/(local_3c);
                          local_88 = puVar7;
                          local_3c = (undefined *)0x0;
                        } while( true );
                      }
                      local_b4 = 0x29f4;
                      local_b0 = 0xc3;
                      puVar8 = (undefined *)0x0;
                      puVar9 = (undefined *)0x0;
                      puVar7 = (undefined *)0x0;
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
  goto LAB_0010f534;
code_r0x001121d8:
  iVar6 = PyErr_Occurred();
  if (iVar6 != 0) {
    iVar6 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar6,PyExc_StopIteration);
    if (iVar6 == 0) {
      local_b4 = 0x2a1b;
      local_b0 = 0xc3;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_00112204:
  FUN_00026bb0/*=Py_DECREF*/(puVar15);
  puVar15 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (puVar15 == (undefined *)0x0) {
    local_b4 = 0x2a2f;
    local_b0 = 0xc3;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
  }
  else {
    iVar6 = PyObject_SetItem(puVar15,local_94,puVar4);
    if (iVar6 < 0) {
      local_b4 = 0x2a31;
      local_b0 = 0xc3;
      puVar9 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(puVar15);
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015edd4 &&
          *(int *)(DAT_0015da8c + 0x10) == DAT_0015edd0) {
        if (DAT_0015edd8 == (undefined *)0x0) {
          puVar15 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015daa4/*=math*/);
        }
        else {
          FUN_00027a8c/*=Py_INCREF*/();
          puVar15 = DAT_0015edd8;
        }
      }
      else {
        puVar15 = (undefined *)FUN_000283f4(DAT_0015daa4/*=math*/,&DAT_0015edd0,&DAT_0015edd8);
      }
      if (puVar15 == (undefined *)0x0) {
        local_b4 = 0x2a3c;
        local_b0 = 0xc4;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
      }
      else {
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar15,DAT_0015eddc/*=atan*/);
        if (local_3c == (undefined *)0x0) {
          local_b4 = 0x2a3e;
          local_b0 = 0xc4;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(puVar15);
          puVar15 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
          if (puVar15 == (undefined *)0x0) {
            local_b4 = 0x2a41;
            local_b0 = 0xc4;
            puVar8 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            puVar4 = (undefined *)0x0;
          }
          else {
            puVar8 = (undefined *)FUN_0002e468(puVar15,local_94);
            if (puVar8 == (undefined *)0x0) {
              local_b4 = 0x2a43;
              local_b0 = 0xc4;
              puVar9 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              puVar4 = (undefined *)0x0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(puVar15);
              puVar15 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,0xffffffff,1);
              if (puVar15 == (undefined *)0x0) {
                local_b4 = 0x2a46;
                local_b0 = 0xc4;
                puVar9 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                puVar4 = (undefined *)0x0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                if (puVar8 == (undefined *)0x0) {
                  local_b4 = 0x2a49;
                  local_b0 = 0xc4;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  puVar4 = (undefined *)0x0;
                }
                else {
                  local_38 = (undefined *)FUN_0002e468(puVar8,local_94);
                  if (local_38 == (undefined *)0x0) {
                    local_b4 = 0x2a4b;
                    local_b0 = 0xc4;
                    puVar9 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    puVar4 = (undefined *)0x0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(puVar8);
                    puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_38,0);
                    if (puVar8 == (undefined *)0x0) {
                      local_b4 = 0x2a4e;
                      local_b0 = 0xc4;
                      puVar9 = (undefined *)0x0;
                      puVar7 = (undefined *)0x0;
                      puVar4 = (undefined *)0x0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(local_38);
                      local_38 = (undefined *)0x0;
                      local_38 = (undefined *)PyNumber_Subtract(puVar15,puVar8);
                      if (local_38 == (undefined *)0x0) {
                        local_b4 = 0x2a51;
                        local_b0 = 0xc4;
                        puVar9 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        puVar4 = (undefined *)0x0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(puVar15);
                        FUN_00026bb0/*=Py_DECREF*/(puVar8);
                        iVar6 = FUN_000abbb0(0,local_38,DAT_0015db14);
                        if (iVar6 == 0) {
                          puVar9 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar4 = (undefined *)0x0;
                          local_b4 = 0x2a55;
                          local_b0 = 0xc4;
                          puVar7 = (undefined *)0x0;
                          puVar15 = (undefined *)0x0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(local_38);
                          puVar4 = local_3c;
                          local_38 = (undefined *)0x0;
                          iVar12 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
                          if ((iVar12 != 0) &&
                             (local_38 = *(undefined **)(puVar4 + 0xc), local_38 != (undefined *)0x0
                             )) {
                            puVar15 = *(undefined **)(puVar4 + 8);
                            FUN_00027a8c/*=Py_INCREF*/();
                            FUN_00027a8c/*=Py_INCREF*/(puVar15);
                            puVar4 = local_3c;
                            local_3c = puVar15;
                            FUN_00026bb0/*=Py_DECREF*/(puVar4);
                          }
                          if (local_38 == (undefined *)0x0) {
                            puVar4 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_3c,iVar6);
                          }
                          else {
                            puVar4 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_3c,local_38,iVar6);
                          }
                          FUN_00027104/*=Py_XDECREF*/(local_38);
                          local_38 = (undefined *)0x0;
                          FUN_00026bb0/*=Py_DECREF*/(iVar6);
                          if (puVar4 == (undefined *)0x0) {
                            local_b4 = 0x2a65;
                            local_b0 = 0xc4;
                            puVar8 = (undefined *)0x0;
                            puVar9 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            puVar15 = (undefined *)0x0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(local_3c);
                            local_3c = (undefined *)0x0;
                            local_3c = (undefined *)PyNumber_Multiply(puVar4,DAT_0015db1c);
                            if (local_3c == (undefined *)0x0) {
                              local_b4 = 0x2a68;
                              local_b0 = 0xc4;
                              puVar8 = (undefined *)0x0;
                              puVar9 = (undefined *)0x0;
                              puVar7 = (undefined *)0x0;
                              local_3c = (undefined *)0x0;
                              puVar15 = (undefined *)0x0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(puVar4);
                              puVar2 = local_3c;
                              FUN_00027104/*=Py_XDECREF*/(local_ac);
                              local_3c = (undefined *)0x0;
                              if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015ede4 &&
                                  *(int *)(DAT_0015da8c + 0x10) == DAT_0015ede0) {
                                if (DAT_0015ede8 == (undefined *)0x0) {
                                  puVar4 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015daa4/*=math*/);
                                }
                                else {
                                  FUN_00027a8c/*=Py_INCREF*/();
                                  puVar4 = DAT_0015ede8;
                                }
                              }
                              else {
                                puVar4 = (undefined *)
                                         FUN_000283f4(DAT_0015daa4/*=math*/,&DAT_0015ede0,&DAT_0015ede8);
                              }
                              if (puVar4 == (undefined *)0x0) {
                                local_ac = puVar2;
                                local_b4 = 0x2a75;
                                local_b0 = 0xc5;
                                puVar8 = (undefined *)0x0;
                                puVar9 = (undefined *)0x0;
                                puVar7 = (undefined *)0x0;
                                puVar15 = (undefined *)0x0;
                              }
                              else {
                                puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015edec/*=sin*/);
                                if (puVar8 == (undefined *)0x0) {
                                  local_ac = puVar2;
                                  local_b4 = 0x2a77;
                                  local_b0 = 0xc5;
                                  puVar9 = (undefined *)0x0;
                                  puVar7 = (undefined *)0x0;
                                  puVar15 = (undefined *)0x0;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                  iVar6 = PyNumber_Negative(puVar2);
                                  if (iVar6 == 0) {
                                    local_ac = puVar2;
                                    local_b4 = 0x2a7a;
                                    local_b0 = 0xc5;
                                    puVar9 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    puVar4 = (undefined *)0x0;
                                    puVar15 = (undefined *)0x0;
                                  }
                                  else {
                                    local_38 = (undefined *)0x0;
                                    iVar12 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type
                                                         );
                                    if ((iVar12 != 0) &&
                                       (local_38 = *(undefined **)(puVar8 + 0xc),
                                       local_38 != (undefined *)0x0)) {
                                      puVar4 = *(undefined **)(puVar8 + 8);
                                      FUN_00027a8c/*=Py_INCREF*/();
                                      FUN_00027a8c/*=Py_INCREF*/(puVar4);
                                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                      puVar8 = puVar4;
                                    }
                                    if (local_38 == (undefined *)0x0) {
                                      local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,iVar6);
                                    }
                                    else {
                                      local_3c = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar8,local_38,iVar6);
                                    }
                                    FUN_00027104/*=Py_XDECREF*/(local_38);
                                    local_38 = (undefined *)0x0;
                                    FUN_00026bb0/*=Py_DECREF*/(iVar6);
                                    if (local_3c == (undefined *)0x0) {
                                      local_ac = puVar2;
                                      local_b4 = 0x2a89;
                                      local_b0 = 0xc5;
                                      puVar9 = (undefined *)0x0;
                                      puVar7 = (undefined *)0x0;
                                      puVar4 = (undefined *)0x0;
                                      puVar15 = (undefined *)0x0;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                      if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015edf4 &&
                                          *(int *)(DAT_0015da8c + 0x10) == DAT_0015edf0) {
                                        if (DAT_0015edf8 == (undefined *)0x0) {
                                          puVar4 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015daa4/*=math*/);
                                        }
                                        else {
                                          FUN_00027a8c/*=Py_INCREF*/();
                                          puVar4 = DAT_0015edf8;
                                        }
                                      }
                                      else {
                                        puVar4 = (undefined *)
                                                 FUN_000283f4(DAT_0015daa4/*=math*/,&DAT_0015edf0,
                                                              &DAT_0015edf8);
                                      }
                                      if (puVar4 == (undefined *)0x0) {
                                        local_ac = puVar2;
                                        local_b4 = 0x2a8c;
                                        local_b0 = 0xc5;
                                        puVar8 = (undefined *)0x0;
                                        puVar9 = (undefined *)0x0;
                                        puVar7 = (undefined *)0x0;
                                        puVar15 = (undefined *)0x0;
                                      }
                                      else {
                                        local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015edfc/*=cos*/);
                                        if (local_38 == (undefined *)0x0) {
                                          local_ac = puVar2;
                                          local_b4 = 0x2a8e;
                                          local_b0 = 0xc5;
                                          puVar8 = (undefined *)0x0;
                                          puVar9 = (undefined *)0x0;
                                          puVar7 = (undefined *)0x0;
                                          puVar15 = (undefined *)0x0;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                          iVar6 = PyNumber_Negative(puVar2);
                                          puVar4 = local_38;
                                          if (iVar6 == 0) {
                                            local_ac = puVar2;
                                            local_b4 = 0x2a91;
                                            local_b0 = 0xc5;
                                            puVar8 = (undefined *)0x0;
                                            puVar9 = (undefined *)0x0;
                                            puVar7 = (undefined *)0x0;
                                            puVar4 = (undefined *)0x0;
                                            puVar15 = (undefined *)0x0;
                                          }
                                          else {
                                            iVar12 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_38 + 4),
                                                                  &PyMethod_Type);
                                            if ((iVar12 == 0) ||
                                               (iVar12 = *(int *)(puVar4 + 0xc), iVar12 == 0)) {
                                              iVar12 = 0;
                                              local_ac = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar4,iVar6);
                                            }
                                            else {
                                              puVar15 = *(undefined **)(puVar4 + 8);
                                              FUN_00027a8c/*=Py_INCREF*/(iVar12);
                                              FUN_00027a8c/*=Py_INCREF*/(puVar15);
                                              puVar4 = local_38;
                                              local_38 = puVar15;
                                              FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                              local_ac = (undefined *)
                                                         FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_38,iVar12,iVar6);
                                            }
                                            FUN_00027104/*=Py_XDECREF*/(iVar12);
                                            FUN_00026bb0/*=Py_DECREF*/(iVar6);
                                            if (local_ac == (undefined *)0x0) {
                                              local_ac = puVar2;
                                              local_b4 = 0x2aa0;
                                              local_b0 = 0xc5;
                                              puVar8 = (undefined *)0x0;
                                              puVar9 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              puVar4 = (undefined *)0x0;
                                              puVar15 = (undefined *)0x0;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(local_38);
                                              puVar3 = local_3c;
                                              local_38 = (undefined *)0x0;
                                              FUN_00027104/*=Py_XDECREF*/(local_a0);
                                              local_3c = (undefined *)0x0;
                                              FUN_00027104/*=Py_XDECREF*/(local_9c);
                                              puVar8 = (undefined *)PyList_New(0);
                                              if (puVar8 == (undefined *)0x0) {
                                                local_9c = (code *)local_ac;
                                                local_a0 = (code *)puVar3;
                                                local_b4 = 0x2aaf;
                                                local_b0 = 0xc6;
                                                local_ac = puVar2;
                                                puVar9 = (undefined *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                puVar4 = (undefined *)0x0;
                                                puVar15 = (undefined *)0x0;
                                              }
                                              else {
                                                puVar4 = DAT_0015cc98;
                                                FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                local_3c = puVar4;
                                                local_38 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                                                if (local_38 != (undefined *)0x0) {
                                                  puVar4 = (undefined *)
                                                           FUN_0002e468(local_38,local_94);
                                                  if (puVar4 == (undefined *)0x0) {
                                                    local_9c = (code *)local_ac;
                                                    local_b4 = 0x2ab5;
                                                    local_b0 = 0xc6;
                                                    local_a0 = (code *)puVar3;
                                                    local_ac = puVar2;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    puVar15 = (undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_38);
                                                  local_38 = (undefined *)0x0;
                                                  uVar13 = *(undefined4 *)(puVar4 + 4);
                                                  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                                                  if ((iVar6 == 0) &&
                                                     (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type),
                                                     iVar6 == 0)) {
                                                    local_38 = (undefined *)PyObject_GetIter(puVar4)
                                                    ;
                                                    if (local_38 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 0x2abc;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    local_54 = *(code **)(*(int *)(local_38 + 4) +
                                                                         0x70);
                                                    if (local_54 == (code *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 0x2abe;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    local_a0 = (code *)0xffffffff;
                                                  }
                                                  else {
                                                    local_38 = puVar4;
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar4);
                                                    local_a0 = (code *)0x0;
                                                    local_54 = (code *)0x0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                  do {
                                                    puVar4 = local_38;
                                                    if (local_54 == (code *)0x0) {
                                                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (local_38 + 4),
                                                                           &PyList_Type);
                                                      if (iVar6 == 0) {
                                                        if (*(int *)(puVar4 + 8) <= (int)local_a0)
                                                        goto LAB_00112ad0;
                                                        puVar7 = *(undefined **)
                                                                  (puVar4 + (int)local_a0 * 4 + 0xc)
                                                        ;
                                                      }
                                                      else {
                                                        if (*(int *)(puVar4 + 8) <= (int)local_a0)
                                                        goto LAB_00112ad0;
                                                        puVar7 = *(undefined **)
                                                                  (*(int *)(puVar4 + 0xc) +
                                                                  (int)local_a0 * 4);
                                                      }
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                                      local_a0 = (code *)((int)local_a0 + 1);
                                                    }
                                                    else {
                                                      puVar7 = (undefined *)(*local_54)(local_38);
                                                      if (puVar7 == (undefined *)0x0)
                                                      goto code_r0x00112aa4;
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(local_8c);
                                                    FUN_00027a8c/*=Py_INCREF*/(local_3c);
                                                    puVar4 = local_40;
                                                    local_40 = local_3c;
                                                    FUN_00027104/*=Py_XDECREF*/(puVar4);
                                                    puVar4 = (undefined *)
                                                             FUN_0002a030(local_3c,DAT_0015ccc4,1,0)
                                                    ;
                                                    local_8c = puVar7;
                                                    if (puVar4 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_a0 = (code *)puVar3;
                                                      local_b4 = 0x2ae4;
                                                      local_b0 = 0xc6;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                                    local_3c = puVar4;
                                                    puVar4 = (undefined *)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                                                    if (puVar4 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_a0 = (code *)puVar3;
                                                      local_b4 = 0x2ae9;
                                                      local_b0 = 0xc6;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    puVar15 = (undefined *)
                                                              FUN_0002e468(puVar4,local_94);
                                                    if (puVar15 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 0x2aeb;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                    iVar6 = PyObject_Size(puVar15);
                                                    if (iVar6 == -1) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 0x2aee;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = puVar2;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                    puVar15 = (undefined *)PyLong_FromSsize_t(iVar6)
                                                    ;
                                                    if (puVar15 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_a0 = (code *)puVar3;
                                                      local_b4 = 0x2af0;
                                                      local_b0 = 0xc6;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    puVar4 = (undefined *)
                                                             PyNumber_TrueDivide(local_40,puVar15);
                                                    if (puVar4 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 0x2af2;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                    puVar15 = (undefined *)
                                                              FUN_0002a26c(puVar4,DAT_0015cc98,0);
                                                    if (puVar15 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 0x2af5;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                    puVar4 = (undefined *)
                                                             PyNumber_Multiply(puVar15,puVar3);
                                                    if (puVar4 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 11000;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                    puVar15 = (undefined *)
                                                              FUN_0002a26c(puVar7,DAT_0015cc98,0);
                                                    if (puVar15 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 0x2afb;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    puVar7 = (undefined *)
                                                             PyNumber_Multiply(puVar15,local_ac);
                                                    if (puVar7 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      puVar9 = (undefined *)0x0;
                                                      local_b4 = 0x2afd;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                    puVar15 = (undefined *)
                                                              PyNumber_Add(puVar4,puVar7);
                                                    if (puVar15 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 0x2b00;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                    puVar7 = (undefined *)
                                                             FUN_0002a030(puVar15,DAT_0015cc98,0);
                                                    if (puVar7 == (undefined *)0x0) {
                                                      local_9c = (code *)local_ac;
                                                      local_b4 = 0x2b04;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      local_ac = puVar2;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar4 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                    iVar6 = FUN_00027f04(puVar8,puVar7);
                                                    if (iVar6 != 0) {
                                                      local_9c = (code *)local_ac;
                                                      puVar9 = (undefined *)0x0;
                                                      local_b4 = 0x2b07;
                                                      local_b0 = 0xc6;
                                                      local_a0 = (code *)puVar3;
                                                      puVar4 = (undefined *)0x0;
                                                      local_ac = puVar2;
                                                      puVar15 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                  } while( true );
                                                }
                                                local_9c = (code *)local_ac;
                                                local_b4 = 0x2ab3;
                                                local_b0 = 0xc6;
                                                local_a0 = (code *)puVar3;
                                                local_ac = puVar2;
                                                puVar9 = (undefined *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                puVar4 = (undefined *)0x0;
                                                puVar15 = (undefined *)0x0;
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
  goto LAB_0010f534;
code_r0x00112aa4:
  iVar6 = PyErr_Occurred();
  if (iVar6 != 0) {
    iVar6 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar6,PyExc_StopIteration);
    if (iVar6 == 0) {
      local_9c = (code *)local_ac;
      local_b4 = 0x2ada;
      local_b0 = 0xc6;
      local_a0 = (code *)puVar3;
      local_ac = puVar2;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar15 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_00112ad0:
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (local_3c == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_b4 = 0x2b0c;
    local_b0 = 0xc6;
    local_a0 = (code *)puVar3;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  iVar6 = PyObject_SetItem(local_3c,local_94,puVar8);
  if (iVar6 < 0) {
    puVar4 = (undefined *)0x0;
    local_9c = (code *)local_ac;
    local_b4 = 0x2b0e;
    local_b0 = 0xc6;
    local_a0 = (code *)puVar3;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = puVar2;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (local_3c == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b19;
    local_b0 = 199;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  local_38 = (undefined *)FUN_0002e468(local_3c,local_94);
  if (local_38 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b1b;
    local_b0 = 199;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_38,DAT_0015ee00/*=index*/);
  if (local_3c == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b1e;
    local_b0 = 199;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (local_38 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b21;
    local_b0 = 199;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar7 = (undefined *)FUN_0002e468(local_38,local_94);
  if (puVar7 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b23;
    local_b0 = 199;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc1c,puVar7);
  if (local_38 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_b4 = 0x2b26;
    local_b0 = 199;
    local_a0 = (code *)puVar3;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_38 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar4 = local_3c;
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
  if ((iVar6 == 0) || (iVar6 = *(int *)(puVar4 + 0xc), iVar6 == 0)) {
    iVar6 = 0;
    puVar10 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar4,local_38);
  }
  else {
    puVar15 = *(undefined **)(puVar4 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar6);
    FUN_00027a8c/*=Py_INCREF*/(puVar15);
    puVar4 = local_3c;
    local_3c = puVar15;
    FUN_00026bb0/*=Py_DECREF*/(puVar4);
    puVar10 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_3c,iVar6,local_38);
  }
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  if (puVar10 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b36;
    local_b0 = 199;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_a8);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
  local_a8 = (code *)puVar10;
  if (puVar8 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b43;
    local_b0 = 200;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  local_3c = (undefined *)FUN_0002e468(puVar8,local_94);
  if (local_3c == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b45;
    local_b0 = 200;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_0002e468(local_3c,puVar10);
  if (puVar8 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b48;
    local_b0 = 200;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  iVar6 = FUN_00027ea4(iVar5,puVar8);
  if (iVar6 == -1) {
    local_9c = (code *)local_ac;
    puVar4 = (undefined *)0x0;
    local_b4 = 0x2b4b;
    local_b0 = 200;
    local_a0 = (code *)puVar3;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = puVar2;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (local_3c == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b55;
    local_b0 = 0xc9;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015d6ac/*=print_msg*/);
  if (local_38 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b57;
    local_b0 = 0xc9;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  puVar4 = DAT_0015ee04/*=PRES_BEST_CH%d*/;
  local_3c = (undefined *)0x0;
  if (DAT_0015ee04/*=PRES_BEST_CH%d*/ == &_Py_NoneStruct) {
LAB_00112f4c:
    local_3c = (undefined *)PyNumber_Remainder(puVar4,local_94);
  }
  else {
    iVar12 = *(int *)(local_94 + 4);
    iVar6 = FUN_00029378(*(undefined4 *)(iVar12 + 0x54),0x10000000);
    if ((iVar6 != 0) && (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar12,&PyUnicode_Type), iVar6 == 0))
    goto LAB_00112f4c;
    local_3c = (undefined *)PyUnicode_Format(puVar4,local_94);
  }
  if (local_3c == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b5a;
    local_b0 = 0xc9;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar7 = (undefined *)FUN_0002d7f8(iVar5,0xffffffff,1);
  if (puVar7 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b5c;
    local_b0 = 0xc9;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar15 = (undefined *)PyLong_FromLong(0);
  if (puVar15 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b5e;
    local_b0 = 0xc9;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar4 = (undefined *)PyTuple_New(3);
  if (puVar4 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_b4 = 0x2b60;
    local_b0 = 0xc9;
    local_a0 = (code *)puVar3;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00027a8c/*=Py_INCREF*/(puVar10);
  *(undefined **)(puVar4 + 0x14) = puVar15;
  *(undefined **)(puVar4 + 0xc) = puVar10;
  *(undefined **)(puVar4 + 0x10) = puVar7;
  puVar15 = (undefined *)PyUnicode_Format(DAT_0015ee08/*=best_indx=%d best_time=%.3f tri_time=%.3f*/,puVar4);
  if (puVar15 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2b6b;
    local_b0 = 0xc9;
    local_ac = puVar2;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar8 = local_38;
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_38 + 4),&PyMethod_Type);
  if (iVar6 == 0) {
    iVar6 = 0;
    puVar4 = (undefined *)0x0;
  }
  else {
    puVar4 = *(undefined **)(puVar8 + 0xc);
    if (puVar4 == (undefined *)0x0) {
      iVar6 = 0;
    }
    else {
      puVar7 = *(undefined **)(puVar8 + 8);
      FUN_00027a8c/*=Py_INCREF*/(puVar4);
      FUN_00027a8c/*=Py_INCREF*/(puVar7);
      puVar8 = local_38;
      iVar6 = 1;
      local_38 = puVar7;
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
    }
  }
  puVar8 = local_38;
  iVar18 = iVar6 + 2;
  uVar13 = *(undefined4 *)(local_38 + 4);
  iVar12 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyFunction_Type);
  if (iVar12 == 0) {
    iVar12 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyCFunction_Type);
    if (((iVar12 != 0) || (iVar12 = PyType_IsSubtype(uVar13,&PyCFunction_Type), iVar12 != 0)) &&
       ((*(uint *)(*(int *)(local_38 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_30[0] = local_3c;
      local_34 = puVar4;
      local_30[1] = puVar15;
      iVar6 = FUN_000260b8(local_38,local_30 + -iVar6,iVar18);
      if (iVar6 == 0) {
        local_9c = (code *)local_ac;
        local_b4 = 0x2b87;
        local_b0 = 0xc9;
        local_a0 = (code *)puVar3;
        local_ac = puVar2;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        goto LAB_0010f534;
      }
      goto LAB_00113060;
    }
    puVar7 = (undefined *)PyTuple_New(iVar18);
    if (puVar7 == (undefined *)0x0) {
      local_9c = (code *)local_ac;
      local_b4 = 0x2b8f;
      local_b0 = 0xc9;
      local_a0 = (code *)puVar3;
      local_ac = puVar2;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    if (puVar4 != (undefined *)0x0) {
      *(undefined **)(puVar7 + 0xc) = puVar4;
    }
    *(undefined **)(puVar7 + iVar6 * 4 + 0xc) = local_3c;
    *(undefined **)(puVar7 + iVar6 * 4 + 0x10) = puVar15;
    local_3c = (undefined *)0x0;
    iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_38,puVar7);
    if (iVar6 == 0) {
      local_9c = (code *)local_ac;
      local_a0 = (code *)puVar3;
      local_b4 = 0x2b9a;
      local_b0 = 0xc9;
      local_ac = puVar2;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar15 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
  }
  else {
    local_30[0] = local_3c;
    local_34 = puVar4;
    local_30[1] = puVar15;
    iVar6 = FUN_0002e684(puVar8,local_30 + -iVar6,iVar18);
    if (iVar6 == 0) {
      local_9c = (code *)local_ac;
      local_b4 = 0x2b7d;
      local_b0 = 0xc9;
      local_a0 = (code *)puVar3;
      local_ac = puVar2;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      goto LAB_0010f534;
    }
LAB_00113060:
    FUN_00027104/*=Py_XDECREF*/(puVar4);
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(puVar15);
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (puVar8 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2ba8;
    local_b0 = 0xca;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015d6ac/*=print_msg*/);
  if (local_38 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2baa;
    local_b0 = 0xca;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar4 = DAT_0015ee0c/*=PRES_DATA_CH%d_CAL_TURN*/;
  if (DAT_0015ee0c/*=PRES_DATA_CH%d_CAL_TURN*/ != &_Py_NoneStruct) {
    iVar12 = *(int *)(local_94 + 4);
    iVar6 = FUN_00029378(*(undefined4 *)(iVar12 + 0x54),0x10000000);
    if ((iVar6 == 0) || (iVar6 = FUN_00027688/*=Py_IS_TYPE*/(iVar12,&PyUnicode_Type), iVar6 != 0)) {
      puVar8 = (undefined *)PyUnicode_Format(puVar4,local_94);
      goto LAB_0011313c;
    }
  }
  puVar8 = (undefined *)PyNumber_Remainder(puVar4,local_94);
LAB_0011313c:
  if (puVar8 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2bad;
    local_b0 = 0xca;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar7 = (undefined *)PyTuple_New(1);
  if (puVar7 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2baf;
    local_b0 = 0xca;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  *(undefined **)(puVar7 + 0xc) = puVar8;
  puVar8 = (undefined *)PyDict_New();
  if (puVar8 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_a0 = (code *)puVar3;
    local_b4 = 0x2bb4;
    local_b0 = 0xca;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar15 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,puVar10);
  if (puVar15 == (undefined *)0x0) {
    local_9c = (code *)local_ac;
    local_b4 = 0x2bb6;
    local_b0 = 0xca;
    local_a0 = (code *)puVar3;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  iVar6 = PyDict_SetItem(puVar8,DAT_0015d69c/*=msg*/,puVar15);
  if (iVar6 < 0) {
    local_9c = (code *)local_ac;
    puVar9 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_b4 = 0x2bb8;
    local_b0 = 0xca;
    local_a0 = (code *)puVar3;
    local_ac = puVar2;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar15);
  iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_38,puVar7,puVar8);
  if (iVar6 == 0) {
    local_9c = (code *)local_ac;
    local_b4 = 0x2bba;
    local_b0 = 0xca;
    local_a0 = (code *)puVar3;
    local_ac = puVar2;
    puVar9 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  local_9c = (code *)local_ac;
  local_a0 = (code *)puVar3;
  local_ac = puVar2;
  local_74 = (code *)puVar9;
  local_70 = local_98;
  goto LAB_0010fd4c;
LAB_00116990:
  local_9c = (code *)0x0;
  local_a0 = (code *)0x0;
  local_b4 = 0x258d;
  local_b0 = 0xa8;
  local_ac = (undefined *)0x0;
  pcVar14 = (code *)0x0;
  local_98 = (code *)0x0;
  puVar9 = (undefined *)0x0;
  local_a4 = (code *)0x0;
  puVar8 = (undefined *)0x0;
  local_a8 = (code *)0x0;
  puVar7 = (undefined *)0x0;
  iVar5 = 0;
  puVar15 = (undefined *)0x0;
  goto LAB_0010f534;
code_r0x00110270:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      local_b4 = 0x25f1;
      local_b0 = 0xaa;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      puVar15 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_0011029c:
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  local_38 = local_3c;
LAB_0010f338:
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2602;
    local_b0 = 0xaa;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar15 = (undefined *)0x0;
  iVar5 = PyObject_SetItem(local_3c,puVar2,local_38);
  if (iVar5 < 0) {
    local_9c = (code *)0x0;
    local_a0 = (code *)0x0;
    local_b4 = 0x2604;
    local_b0 = 0xaa;
    local_ac = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_98 = (code *)0x0;
    puVar9 = (undefined *)0x0;
    local_a4 = (code *)0x0;
    puVar8 = (undefined *)0x0;
    local_a8 = (code *)0x0;
    puVar7 = (undefined *)0x0;
    iVar5 = 0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed4c/*=cal_fter*/);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x260f;
    local_b0 = 0xac;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  local_3c = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_38,0,0);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2611;
    local_b0 = 0xac;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_0010d28c(local_3c,DAT_0015cc98);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x2614;
    local_b0 = 0xac;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_38);
  if (iVar5 < 0) {
    local_9c = (code *)0x0;
    local_a0 = (code *)0x0;
    local_b4 = 0x2617;
    local_b0 = 0xac;
    local_ac = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_98 = (code *)0x0;
    puVar9 = (undefined *)0x0;
    local_a4 = (code *)0x0;
    puVar8 = (undefined *)0x0;
    local_a8 = (code *)0x0;
    puVar7 = (undefined *)0x0;
    iVar5 = 0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  if (iVar5 != 0) {
    local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
    if (local_3c == (undefined *)0x0) {
      local_b4 = 0x2622;
      local_b0 = 0xad;
      puVar8 = (undefined *)0x0;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      puVar15 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
    }
    else {
      puVar8 = (undefined *)FUN_0002e468(local_3c,puVar2);
      if (puVar8 == (undefined *)0x0) {
        local_b4 = 0x2624;
        local_b0 = 0xad;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        puVar15 = (undefined *)0x0;
        local_a8 = (code *)(undefined *)0x0;
        local_a4 = (code *)(undefined *)0x0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        local_3c = (undefined *)FUN_0002a7b4(puVar8,0,5,0,0,&DAT_0015cd40,0,1);
        if (local_3c == (undefined *)0x0) {
          local_9c = (code *)0x0;
          local_a0 = (code *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_98 = (code *)0x0;
          puVar7 = (undefined *)0x0;
          local_a4 = (code *)0x0;
          local_a8 = (code *)0x0;
          local_b4 = 0x2627;
          local_b0 = 0xad;
          iVar5 = 0;
          puVar15 = (undefined *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(puVar8);
          puVar8 = (undefined *)PySequence_List(local_3c);
          if (puVar8 == (undefined *)0x0) {
            local_b4 = 0x262a;
            local_b0 = 0xad;
            puVar8 = (undefined *)0x0;
            iVar5 = 0;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            pcVar14 = (code *)0x0;
            local_ac = (undefined *)0x0;
            local_a0 = (code *)0x0;
            local_9c = (code *)0x0;
            local_98 = (code *)0x0;
            puVar15 = (undefined *)0x0;
            local_a8 = (code *)(undefined *)0x0;
            local_a4 = (code *)(undefined *)0x0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(local_3c);
            local_3c = (undefined *)0x0;
            local_38 = puVar8;
            iVar5 = PyList_Sort(puVar8);
            if (iVar5 == -1) {
              local_9c = (code *)0x0;
              local_a0 = (code *)0x0;
              local_b4 = 0x262f;
              local_b0 = 0xad;
              local_ac = (undefined *)0x0;
              pcVar14 = (code *)0x0;
              local_98 = (code *)0x0;
              puVar9 = (undefined *)0x0;
              local_a4 = (code *)0x0;
              puVar8 = (undefined *)0x0;
              local_a8 = (code *)0x0;
              puVar7 = (undefined *)0x0;
              iVar5 = 0;
            }
            else if (local_38 == &_Py_NoneStruct) {
              pcVar14 = (code *)0x0;
              puVar9 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              iVar5 = 0;
              PyErr_SetString(PyExc_TypeError,"\'NoneType\' object is not subscriptable");
              local_9c = (code *)0x0;
              local_a0 = (code *)0x0;
              local_b4 = 0x2632;
              local_b0 = 0xad;
              local_ac = (undefined *)0x0;
              local_98 = (code *)0x0;
              local_a4 = (code *)0x0;
              local_a8 = (code *)0x0;
            }
            else {
              puVar8 = (undefined *)FUN_0002d7f8(local_38,2,0);
              if (puVar8 == (undefined *)0x0) {
                local_b4 = 0x2634;
                local_b0 = 0xad;
                iVar5 = 0;
                puVar9 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                pcVar14 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                puVar15 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(local_38);
                local_38 = (undefined *)0x0;
                local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                if (local_38 == (undefined *)0x0) {
                  local_b4 = 0x2637;
                  local_b0 = 0xad;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  pcVar14 = (code *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                }
                else {
                  local_3c = (undefined *)FUN_0002e468(local_38,puVar2);
                  if (local_3c == (undefined *)0x0) {
                    local_b4 = 0x2639;
                    local_b0 = 0xad;
                    iVar5 = 0;
                    puVar9 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    pcVar14 = (code *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a0 = (code *)0x0;
                    local_9c = (code *)0x0;
                    local_98 = (code *)0x0;
                    puVar15 = (undefined *)0x0;
                    local_a8 = (code *)(undefined *)0x0;
                    local_a4 = (code *)(undefined *)0x0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(local_38);
                    local_38 = (undefined *)0x0;
                    iVar5 = FUN_0002d850(local_3c,0,puVar8,0,0);
                    if (iVar5 < 0) {
                      local_9c = (code *)0x0;
                      local_a0 = (code *)0x0;
                      local_b4 = 0x263c;
                      local_b0 = 0xad;
                      local_ac = (undefined *)0x0;
                      pcVar14 = (code *)0x0;
                      local_98 = (code *)0x0;
                      puVar9 = (undefined *)0x0;
                      local_a4 = (code *)0x0;
                      puVar7 = (undefined *)0x0;
                      local_a8 = (code *)0x0;
                      iVar5 = 0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(local_3c);
                      local_3c = (undefined *)0x0;
                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                      if (puVar8 == (undefined *)0x0) {
                        local_b4 = 0x2647;
                        local_b0 = 0xae;
                        iVar5 = 0;
                        puVar9 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        pcVar14 = (code *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (code *)0x0;
                        local_9c = (code *)0x0;
                        local_98 = (code *)0x0;
                        puVar15 = (undefined *)0x0;
                        local_a8 = (code *)(undefined *)0x0;
                        local_a4 = (code *)(undefined *)0x0;
                      }
                      else {
                        local_3c = (undefined *)FUN_0002e468(puVar8,puVar2);
                        if (local_3c == (undefined *)0x0) {
                          local_b4 = 0x2649;
                          local_b0 = 0xae;
                          iVar5 = 0;
                          puVar9 = (undefined *)0x0;
                          puVar7 = (undefined *)0x0;
                          pcVar14 = (code *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (code *)0x0;
                          local_9c = (code *)0x0;
                          local_98 = (code *)0x0;
                          puVar15 = (undefined *)0x0;
                          local_a8 = (code *)(undefined *)0x0;
                          local_a4 = (code *)(undefined *)0x0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(puVar8);
                          iVar5 = PyObject_Size(local_3c);
                          if (iVar5 == -1) {
                            local_b4 = 0x264c;
                            local_b0 = 0xae;
                            local_9c = (code *)0x0;
                            pcVar14 = (code *)0x0;
                            local_a0 = (code *)0x0;
                            puVar9 = (undefined *)0x0;
                            local_ac = (undefined *)0x0;
                            puVar8 = (undefined *)0x0;
                            local_98 = (code *)0x0;
                            puVar7 = (undefined *)0x0;
                            local_a4 = (code *)0x0;
                            iVar5 = 0;
                            local_a8 = (code *)0x0;
                            puVar15 = (undefined *)0x0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(local_3c);
                            local_3c = (undefined *)0x0;
                            local_3c = (undefined *)PyLong_FromSsize_t(iVar5 + -2);
                            if (local_3c == (undefined *)0x0) {
                              local_b4 = 0x264e;
                              local_b0 = 0xae;
                              puVar8 = (undefined *)0x0;
                              iVar5 = 0;
                              puVar9 = (undefined *)0x0;
                              puVar7 = (undefined *)0x0;
                              pcVar14 = (code *)0x0;
                              local_ac = (undefined *)0x0;
                              local_a0 = (code *)0x0;
                              local_9c = (code *)0x0;
                              local_98 = (code *)0x0;
                              puVar15 = (undefined *)0x0;
                              local_a8 = (code *)(undefined *)0x0;
                              local_a4 = (code *)(undefined *)0x0;
                            }
                            else {
                              puVar8 = (undefined *)PyTuple_New(3);
                              uVar13 = DAT_0015ccc4;
                              if (puVar8 != (undefined *)0x0) {
                                FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
                                *(undefined4 *)(puVar8 + 0xc) = uVar13;
                                *(undefined **)(puVar8 + 0x10) = local_3c;
                                FUN_00027a8c/*=Py_INCREF*/();
                                *(undefined4 *)(puVar8 + 0x14) = uVar13;
                                local_3c = (undefined *)0x0;
                                local_3c = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc04,puVar8,0);
                                if (local_3c == (undefined *)0x0) {
                                  local_b4 = 0x265b;
                                  local_b0 = 0xae;
                                  iVar5 = 0;
                                  puVar9 = (undefined *)0x0;
                                  puVar7 = (undefined *)0x0;
                                  pcVar14 = (code *)0x0;
                                  local_ac = (undefined *)0x0;
                                  local_a0 = (code *)0x0;
                                  local_9c = (code *)0x0;
                                  local_98 = (code *)0x0;
                                  puVar15 = (undefined *)0x0;
                                  local_a8 = (code *)(undefined *)0x0;
                                  local_a4 = (code *)(undefined *)0x0;
                                  goto LAB_0010f534;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                puVar8 = local_3c;
                                uVar13 = *(undefined4 *)(local_3c + 4);
                                iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                                if ((iVar5 == 0) &&
                                   (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar5 == 0)) {
                                  puVar8 = (undefined *)PyObject_GetIter(puVar8);
                                  if (puVar8 == (undefined *)0x0) {
                                    local_b4 = 0x2662;
                                    local_b0 = 0xae;
                                    iVar5 = 0;
                                    puVar9 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    pcVar14 = (code *)0x0;
                                    local_ac = (undefined *)0x0;
                                    local_a0 = (code *)0x0;
                                    local_9c = (code *)0x0;
                                    local_98 = (code *)0x0;
                                    puVar15 = (undefined *)0x0;
                                    local_a8 = (code *)(undefined *)0x0;
                                    local_a4 = (code *)(undefined *)0x0;
                                    goto LAB_0010f534;
                                  }
                                  local_98 = *(code **)(*(int *)(puVar8 + 4) + 0x70);
                                  if (local_98 == (code *)0x0) {
                                    local_b4 = 0x2664;
                                    local_b0 = 0xae;
                                    iVar5 = 0;
                                    puVar9 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    pcVar14 = (code *)0x0;
                                    local_ac = (undefined *)0x0;
                                    local_a0 = (code *)0x0;
                                    local_9c = (code *)0x0;
                                    local_98 = (code *)0x0;
                                    puVar15 = (undefined *)0x0;
                                    local_a8 = (code *)(undefined *)0x0;
                                    local_a4 = (code *)(undefined *)0x0;
                                    goto LAB_0010f534;
                                  }
                                  local_a0 = (code *)0xffffffff;
                                }
                                else {
                                  FUN_00027a8c/*=Py_INCREF*/(puVar8);
                                  local_a0 = (code *)0x0;
                                  local_98 = (code *)0x0;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(local_3c);
LAB_001104ac:
                                local_3c = (undefined *)0x0;
                                if (local_98 == (code *)0x0) {
                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyList_Type);
                                  if (iVar5 == 0) {
                                    if (*(int *)(puVar8 + 8) <= (int)local_a0) goto LAB_0011092c;
                                    local_3c = *(undefined **)(puVar8 + (int)local_a0 * 4 + 0xc);
                                  }
                                  else {
                                    if (*(int *)(puVar8 + 8) <= (int)local_a0) goto LAB_0011092c;
                                    local_3c = *(undefined **)
                                                (*(int *)(puVar8 + 0xc) + (int)local_a0 * 4);
                                  }
                                  FUN_00027a8c/*=Py_INCREF*/();
                                  local_a0 = (code *)((int)local_a0 + 1);
                                }
                                else {
                                  local_3c = (undefined *)(*local_98)(puVar8);
                                  if (local_3c == (undefined *)0x0) goto code_r0x00110900;
                                }
                                puVar15 = local_40;
                                local_40 = local_3c;
                                FUN_00027104/*=Py_XDECREF*/(puVar15);
                                local_3c = (undefined *)0x0;
                                local_3c = (undefined *)PyList_New(0);
                                if (local_3c == (undefined *)0x0) {
                                  local_b4 = 0x2690;
                                  local_b0 = 0xaf;
                                  iVar5 = 0;
                                  puVar9 = (undefined *)0x0;
                                  puVar7 = (undefined *)0x0;
                                  pcVar14 = (code *)0x0;
                                  local_ac = (undefined *)0x0;
                                  local_a0 = (code *)0x0;
                                  local_9c = (code *)0x0;
                                  local_98 = (code *)0x0;
                                  puVar15 = (undefined *)0x0;
                                  local_a8 = (code *)(undefined *)0x0;
                                  local_a4 = (code *)(undefined *)0x0;
                                }
                                else {
                                  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                                  if (local_38 == (undefined *)0x0) {
                                    local_b4 = 0x2692;
                                    local_b0 = 0xaf;
                                    iVar5 = 0;
                                    puVar9 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    pcVar14 = (code *)0x0;
                                    local_ac = (undefined *)0x0;
                                    local_a0 = (code *)0x0;
                                    local_9c = (code *)0x0;
                                    local_98 = (code *)0x0;
                                    puVar15 = (undefined *)0x0;
                                    local_a8 = (code *)(undefined *)0x0;
                                    local_a4 = (code *)(undefined *)0x0;
                                  }
                                  else {
                                    puVar9 = (undefined *)FUN_0002e468(local_38,puVar2);
                                    if (puVar9 == (undefined *)0x0) {
                                      local_b4 = 0x2694;
                                      local_b0 = 0xaf;
                                      iVar5 = 0;
                                      puVar7 = (undefined *)0x0;
                                      pcVar14 = (code *)0x0;
                                      local_ac = (undefined *)0x0;
                                      local_a0 = (code *)0x0;
                                      local_9c = (code *)0x0;
                                      local_98 = (code *)0x0;
                                      puVar15 = (undefined *)0x0;
                                      local_a8 = (code *)(undefined *)0x0;
                                      local_a4 = (code *)(undefined *)0x0;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(local_38);
                                      local_38 = (undefined *)0x0;
                                      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed4c/*=cal_fter*/);
                                      if (puVar7 == (undefined *)0x0) {
                                        local_b4 = 0x2697;
                                        local_b0 = 0xaf;
                                        iVar5 = 0;
                                        pcVar14 = (code *)0x0;
                                        local_ac = (undefined *)0x0;
                                        local_a0 = (code *)0x0;
                                        local_9c = (code *)0x0;
                                        local_98 = (code *)0x0;
                                        puVar15 = (undefined *)0x0;
                                        local_a8 = (code *)(undefined *)0x0;
                                        local_a4 = (code *)(undefined *)0x0;
                                      }
                                      else {
                                        pcVar14 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,0,0);
                                        if (pcVar14 == (code *)0x0) {
                                          local_b4 = 0x2699;
                                          local_b0 = 0xaf;
                                          iVar5 = 0;
                                          local_ac = (undefined *)0x0;
                                          local_a0 = (code *)0x0;
                                          local_9c = (code *)0x0;
                                          local_98 = (code *)0x0;
                                          puVar15 = (undefined *)0x0;
                                          local_a8 = (code *)(undefined *)0x0;
                                          local_a4 = (code *)(undefined *)0x0;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                          puVar7 = (undefined *)PyNumber_Add(local_40,pcVar14);
                                          if (puVar7 == (undefined *)0x0) {
                                            local_b4 = 0x269c;
                                            local_b0 = 0xaf;
                                            iVar5 = 0;
                                            local_ac = (undefined *)0x0;
                                            local_a0 = (code *)0x0;
                                            local_9c = (code *)0x0;
                                            local_98 = (code *)0x0;
                                            puVar15 = (undefined *)0x0;
                                            local_a8 = (code *)(undefined *)0x0;
                                            local_a4 = (code *)(undefined *)0x0;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                                            pcVar14 = (code *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                                            if (pcVar14 == (code *)0x0) {
                                              local_b4 = 0x269f;
                                              local_b0 = 0xaf;
                                              iVar5 = 0;
                                              local_ac = (undefined *)0x0;
                                              local_a0 = (code *)0x0;
                                              local_9c = (code *)0x0;
                                              local_98 = (code *)0x0;
                                              puVar15 = (undefined *)0x0;
                                              local_a8 = (code *)(undefined *)0x0;
                                              local_a4 = (code *)(undefined *)0x0;
                                            }
                                            else {
                                              puVar15 = (undefined *)FUN_0002e468(pcVar14,puVar2);
                                              if (puVar15 == (undefined *)0x0) {
                                                local_b4 = 0x26a1;
                                                local_b0 = 0xaf;
                                                iVar5 = 0;
                                                local_ac = (undefined *)0x0;
                                                local_a0 = (code *)0x0;
                                                local_9c = (code *)0x0;
                                                local_98 = (code *)0x0;
                                                local_a8 = (code *)(undefined *)0x0;
                                                local_a4 = (code *)(undefined *)0x0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                                                iVar5 = PyObject_Size(puVar15);
                                                if (iVar5 == -1) {
                                                  pcVar14 = (code *)0x0;
                                                  local_9c = (code *)0x0;
                                                  local_b4 = 0x26a4;
                                                  local_b0 = 0xaf;
                                                  local_a0 = (code *)0x0;
                                                  iVar5 = 0;
                                                  local_ac = (undefined *)0x0;
                                                  local_98 = (code *)0x0;
                                                  local_a4 = (code *)0x0;
                                                  local_a8 = (code *)0x0;
                                                }
                                                else {
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                  puVar15 = (undefined *)PyLong_FromSsize_t(iVar5);
                                                  if (puVar15 == (undefined *)0x0) {
                                                    pcVar14 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    iVar5 = 0;
                                                    local_ac = (undefined *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_a4 = (code *)0x0;
                                                    local_a8 = (code *)0x0;
                                                    local_b4 = 0x26a6;
                                                    local_b0 = 0xaf;
                                                  }
                                                  else {
                                                    pcVar14 = (code *)PyObject_RichCompare
                                                                                (puVar7,puVar15,1);
                                                    if (pcVar14 == (code *)0x0) {
                                                      local_b4 = 0x26a8;
                                                      local_b0 = 0xaf;
                                                      iVar5 = 0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                      iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(pcVar14);
                                                      if (-1 < iVar5) {
                                                        FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                                                        if (iVar5 == 0) {
                                                          pcVar14 = (code *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015e198/*=pres_data*/);
                                                  if (pcVar14 == (code *)0x0) {
                                                    local_b4 = 0x26b9;
                                                    local_b0 = 0xaf;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    puVar15 = (undefined *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  puVar15 = (undefined *)
                                                            FUN_0002e468(pcVar14,puVar2);
                                                  if (puVar15 == (undefined *)0x0) {
                                                    local_b4 = 0x26bb;
                                                    local_b0 = 0xaf;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                                                  iVar5 = PyObject_Size(puVar15);
                                                  if (iVar5 == -1) {
                                                    local_b4 = 0x26be;
                                                    local_b0 = 0xaf;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                  puVar7 = (undefined *)PyLong_FromSsize_t(iVar5);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_b4 = 0x26c0;
                                                    local_b0 = 0xaf;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    puVar15 = (undefined *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  }
                                                  else {
                                                    pcVar14 = (code *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015ed4c/*=cal_fter*/);
                                                  if (pcVar14 == (code *)0x0) {
                                                    local_b4 = 0x26ae;
                                                    local_b0 = 0xaf;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    puVar15 = (undefined *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  puVar15 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar14,0);
                                                  if (puVar15 == (undefined *)0x0) {
                                                    local_b4 = 0x26b0;
                                                    local_b0 = 0xaf;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                                                  puVar7 = (undefined *)
                                                           PyNumber_Add(local_40,puVar15);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_b4 = 0x26b3;
                                                    local_b0 = 0xaf;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                  }
                                                  local_38 = puVar7;
                                                  puVar15 = (undefined *)
                                                            FUN_0002a7b4(puVar9,0,0,&local_40,
                                                                         &local_38,0,0,0);
                                                  if (puVar15 == (undefined *)0x0) {
                                                    local_b4 = 0x26c5;
                                                    local_b0 = 0xaf;
                                                    iVar5 = 0;
                                                    puVar7 = (undefined *)0x0;
                                                    pcVar14 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a0 = (code *)0x0;
                                                    local_9c = (code *)0x0;
                                                    local_98 = (code *)0x0;
                                                    local_a8 = (code *)(undefined *)0x0;
                                                    local_a4 = (code *)(undefined *)0x0;
                                                    goto LAB_0010f534;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                  FUN_00026bb0/*=Py_DECREF*/(local_38);
                                                  local_38 = (undefined *)0x0;
                                                  uVar13 = *(undefined4 *)(puVar15 + 4);
                                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                                                  if ((iVar5 == 0) &&
                                                     (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type),
                                                     iVar5 == 0)) {
                                                    local_38 = (undefined *)
                                                               PyObject_GetIter(puVar15);
                                                    if (local_38 == (undefined *)0x0) {
                                                      local_b4 = 0x26cd;
                                                      local_b0 = 0xaf;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    local_74 = *(code **)(*(int *)(local_38 + 4) +
                                                                         0x70);
                                                    if (local_74 == (code *)0x0) {
                                                      local_b4 = 0x26cf;
                                                      local_b0 = 0xaf;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    iVar5 = -1;
                                                  }
                                                  else {
                                                    iVar5 = 0;
                                                    local_38 = puVar15;
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar15);
                                                    local_74 = (code *)0x0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                  do {
                                                    puVar15 = local_38;
                                                    if (local_74 == (code *)0x0) {
                                                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (local_38 + 4),
                                                                           &PyList_Type);
                                                      if (iVar6 == 0) {
                                                        if (*(int *)(puVar15 + 8) <= iVar5)
                                                        goto LAB_00110bb0;
                                                        puVar7 = *(undefined **)
                                                                  (puVar15 + iVar5 * 4 + 0xc);
                                                      }
                                                      else {
                                                        if (*(int *)(puVar15 + 8) <= iVar5)
                                                        goto LAB_00110bb0;
                                                        puVar7 = *(undefined **)
                                                                  (*(int *)(puVar15 + 0xc) +
                                                                  iVar5 * 4);
                                                      }
                                                      iVar5 = iVar5 + 1;
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                                    }
                                                    else {
                                                      puVar7 = (undefined *)(*local_74)(local_38);
                                                      if (puVar7 == (undefined *)0x0)
                                                      goto code_r0x00110b84;
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(local_8c);
                                                    puVar15 = (undefined *)
                                                              FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                                                    local_8c = puVar7;
                                                    if (puVar15 == (undefined *)0x0) {
                                                      local_b4 = 0x26f3;
                                                      local_b0 = 0xaf;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    puVar9 = (undefined *)
                                                             FUN_0002e468(puVar15,puVar2);
                                                    if (puVar9 == (undefined *)0x0) {
                                                      local_b4 = 0x26f5;
                                                      local_b0 = 0xaf;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                    puVar15 = (undefined *)
                                                              FUN_0002a26c(local_40,DAT_0015ccc4,1,0
                                                                          );
                                                    if (puVar15 == (undefined *)0x0) {
                                                      local_b4 = 0x26f8;
                                                      local_b0 = 0xaf;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      pcVar14 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    pcVar14 = (code *)FUN_0002e468(puVar9,puVar15);
                                                    if (pcVar14 == (code *)0x0) {
                                                      local_b4 = 0x26fa;
                                                      local_b0 = 0xaf;
                                                      iVar5 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                    puVar15 = (undefined *)
                                                              PyNumber_Subtract(puVar7,pcVar14);
                                                    if (puVar15 == (undefined *)0x0) {
                                                      local_b4 = 0x26fe;
                                                      local_b0 = 0xaf;
                                                      iVar5 = 0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a0 = (code *)0x0;
                                                      local_9c = (code *)0x0;
                                                      local_98 = (code *)0x0;
                                                      local_a8 = (code *)(undefined *)0x0;
                                                      local_a4 = (code *)(undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                                                    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                          (puVar15 + 4),&PyLong_Type
                                                                        );
                                                    if (iVar6 == 0) {
                                                      pcVar14 = (code *)PyNumber_Absolute(puVar15);
LAB_00110db0:
                                                      local_a8 = pcVar14;
                                                      if (pcVar14 == (code *)0x0) {
                                                        local_b4 = 0x2701;
                                                        local_b0 = 0xaf;
                                                        iVar5 = 0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a0 = (code *)0x0;
                                                        local_9c = (code *)0x0;
                                                        local_98 = (code *)0x0;
                                                        local_a8 = (code *)(undefined *)0x0;
                                                        local_a4 = (code *)(undefined *)0x0;
                                                        goto LAB_0010f534;
                                                      }
                                                    }
                                                    else {
                                                      if (*(int *)(puVar15 + 8) < 0) {
                                                        pcVar14 = (code *)FUN_00027a50(puVar15);
                                                        goto LAB_00110db0;
                                                      }
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      local_a8 = (code *)puVar15;
                                                    }
                                                    pcVar14 = local_a8;
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar15);
                                                    iVar6 = FUN_00027f04(local_3c,local_a8);
                                                    if (iVar6 != 0) {
                                                      local_9c = (code *)0x0;
                                                      local_b4 = 0x2704;
                                                      local_b0 = 0xaf;
                                                      local_a0 = (code *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_98 = (code *)0x0;
                                                      iVar5 = 0;
                                                      local_a4 = (code *)0x0;
                                                      local_a8 = (code *)0x0;
                                                      puVar15 = (undefined *)0x0;
                                                      goto LAB_0010f534;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(local_a8);
                                                  } while( true );
                                                  }
                                                  local_9c = (code *)0x0;
                                                  local_b4 = 0x26ab;
                                                  local_b0 = 0xaf;
                                                  local_a0 = (code *)0x0;
                                                  puVar7 = (undefined *)0x0;
                                                  local_ac = (undefined *)0x0;
                                                  iVar5 = 0;
                                                  local_98 = (code *)0x0;
                                                  local_a4 = (code *)0x0;
                                                  local_a8 = (code *)0x0;
                                                  puVar15 = (undefined *)0x0;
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
                                goto LAB_0010f534;
                              }
                              local_b4 = 0x2650;
                              local_b0 = 0xae;
                              iVar5 = 0;
                              puVar9 = (undefined *)0x0;
                              puVar7 = (undefined *)0x0;
                              pcVar14 = (code *)0x0;
                              local_ac = (undefined *)0x0;
                              local_a0 = (code *)0x0;
                              local_9c = (code *)0x0;
                              local_98 = (code *)0x0;
                              puVar15 = (undefined *)0x0;
                              local_a8 = (code *)(undefined *)0x0;
                              local_a4 = (code *)(undefined *)0x0;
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
    goto LAB_0010f534;
  }
LAB_00110934:
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed4c/*=cal_fter*/);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x274f;
    local_b0 = 0xb2;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  local_3c = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,1,0);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2751;
    local_b0 = 0xb2;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar15 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_0010d28c(local_3c,DAT_0015cc98);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x2754;
    local_b0 = 0xb2;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar8);
  if (iVar5 < 0) {
    local_9c = (code *)0x0;
    local_a0 = (code *)0x0;
    local_b4 = 0x2757;
    local_b0 = 0xb2;
    local_ac = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_98 = (code *)0x0;
    puVar9 = (undefined *)0x0;
    local_a4 = (code *)0x0;
    puVar7 = (undefined *)0x0;
    local_a8 = (code *)0x0;
    iVar5 = 0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  if (iVar5 != 0) {
    local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
    if (local_3c == (undefined *)0x0) {
      local_b4 = 0x2762;
      local_b0 = 0xb3;
      puVar8 = (undefined *)0x0;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      puVar15 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
    }
    else {
      pcVar14 = (code *)FUN_0002e468(local_3c,puVar2);
      if (pcVar14 == (code *)0x0) {
        local_b4 = 0x2764;
        local_b0 = 0xb3;
        puVar8 = (undefined *)0x0;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        puVar15 = (undefined *)0x0;
        local_a8 = (code *)(undefined *)0x0;
        local_a4 = (code *)(undefined *)0x0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        puVar8 = (undefined *)PySequence_List(pcVar14);
        if (puVar8 == (undefined *)0x0) {
          local_b4 = 0x2767;
          local_b0 = 0xb3;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_3c = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
        }
        else {
          local_3c = puVar8;
          FUN_00026bb0/*=Py_DECREF*/(pcVar14);
          puVar8 = local_3c;
          local_3c = (undefined *)0x0;
          iVar5 = PyList_Sort(puVar8);
          if (iVar5 == -1) {
            local_9c = (code *)0x0;
            local_a0 = (code *)0x0;
            local_b4 = 0x276c;
            local_b0 = 0xb3;
            local_ac = (undefined *)0x0;
            pcVar14 = (code *)0x0;
            local_98 = (code *)0x0;
            puVar9 = (undefined *)0x0;
            local_a4 = (code *)0x0;
            puVar7 = (undefined *)0x0;
            local_a8 = (code *)0x0;
            iVar5 = 0;
          }
          else if (puVar8 == &_Py_NoneStruct) {
            pcVar14 = (code *)0x0;
            iVar5 = 0;
            PyErr_SetString(PyExc_TypeError,"\'NoneType\' object is not subscriptable");
            local_b4 = 0x276f;
            local_b0 = 0xb3;
            local_9c = (code *)0x0;
            puVar9 = (undefined *)0x0;
            local_a0 = (code *)0x0;
            puVar7 = (undefined *)0x0;
            local_ac = (undefined *)0x0;
            local_98 = (code *)0x0;
            local_a4 = (code *)0x0;
            local_a8 = (code *)0x0;
          }
          else {
            local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
            if (local_3c == (undefined *)0x0) {
              local_b4 = 0x2771;
              local_b0 = 0xb3;
              iVar5 = 0;
              puVar9 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              pcVar14 = (code *)0x0;
              local_ac = (undefined *)0x0;
              local_a0 = (code *)0x0;
              local_9c = (code *)0x0;
              local_98 = (code *)0x0;
              puVar15 = (undefined *)0x0;
              local_a8 = (code *)(undefined *)0x0;
              local_a4 = (code *)(undefined *)0x0;
            }
            else {
              pcVar14 = (code *)FUN_0002e468(local_3c,puVar2);
              if (pcVar14 == (code *)0x0) {
                local_b4 = 0x2773;
                local_b0 = 0xb3;
                iVar5 = 0;
                puVar9 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                puVar15 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(local_3c);
                local_3c = (undefined *)0x0;
                iVar5 = PyObject_Size(pcVar14);
                puVar15 = (undefined *)0x0;
                if (iVar5 == -1) {
                  local_9c = (code *)0x0;
                  local_a0 = (code *)0x0;
                  local_b4 = 0x2776;
                  local_b0 = 0xb3;
                  local_ac = (undefined *)0x0;
                  puVar9 = (undefined *)0x0;
                  local_98 = (code *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_a4 = (code *)0x0;
                  iVar5 = 0;
                  local_a8 = (code *)0x0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                  FUN_000262b4(iVar5,3);
                  pcVar14 = (code *)PyLong_FromSsize_t();
                  if (pcVar14 == (code *)0x0) {
                    local_b4 = 0x2778;
                    local_b0 = 0xb3;
                    iVar5 = 0;
                    puVar9 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a0 = (code *)0x0;
                    local_9c = (code *)0x0;
                    local_98 = (code *)0x0;
                    puVar15 = (undefined *)0x0;
                    local_a8 = (code *)(undefined *)0x0;
                    local_a4 = (code *)(undefined *)0x0;
                  }
                  else {
                    local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyLong_Type,pcVar14);
                    if (local_3c != (undefined *)0x0) {
                      FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                      if (local_3c == &_Py_NoneStruct) {
                        iVar5 = 0;
                      }
                      else {
                        iVar5 = FUN_00027788();
                        if ((iVar5 == -1) && (iVar6 = PyErr_Occurred(), iVar6 != 0)) {
                          local_9c = (code *)0x0;
                          local_a0 = (code *)0x0;
                          local_b4 = 0x2781;
                          local_b0 = 0xb3;
                          local_ac = (undefined *)0x0;
                          pcVar14 = (code *)0x0;
                          local_98 = (code *)0x0;
                          puVar9 = (undefined *)0x0;
                          local_a4 = (code *)0x0;
                          puVar7 = (undefined *)0x0;
                          local_a8 = (code *)0x0;
                          iVar5 = 0;
                          goto LAB_0010f534;
                        }
                      }
                      FUN_00026bb0/*=Py_DECREF*/(local_3c);
                      local_3c = (undefined *)0x0;
                      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                      if (local_3c == (undefined *)0x0) {
                        local_b4 = 0x2785;
                        local_b0 = 0xb3;
                        iVar5 = 0;
                        puVar9 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        pcVar14 = (code *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (code *)0x0;
                        local_9c = (code *)0x0;
                        local_98 = (code *)0x0;
                        puVar15 = (undefined *)0x0;
                        local_a8 = (code *)(undefined *)0x0;
                        local_a4 = (code *)(undefined *)0x0;
                      }
                      else {
                        pcVar14 = (code *)FUN_0002e468(local_3c,puVar2);
                        if (pcVar14 == (code *)0x0) {
                          local_b4 = 0x2787;
                          local_b0 = 0xb3;
                          iVar5 = 0;
                          puVar9 = (undefined *)0x0;
                          puVar7 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (code *)0x0;
                          local_9c = (code *)0x0;
                          local_98 = (code *)0x0;
                          puVar15 = (undefined *)0x0;
                          local_a8 = (code *)(undefined *)0x0;
                          local_a4 = (code *)(undefined *)0x0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(local_3c);
                          local_3c = (undefined *)0x0;
                          iVar6 = PyObject_Size(pcVar14);
                          puVar15 = (undefined *)0x0;
                          if (iVar6 == -1) {
                            local_9c = (code *)0x0;
                            local_a0 = (code *)0x0;
                            local_b4 = 0x278a;
                            local_b0 = 0xb3;
                            local_ac = (undefined *)0x0;
                            puVar9 = (undefined *)0x0;
                            local_98 = (code *)0x0;
                            puVar7 = (undefined *)0x0;
                            local_a4 = (code *)0x0;
                            iVar5 = 0;
                            local_a8 = (code *)0x0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                            FUN_000262b4(iVar6 << 1,3);
                            pcVar14 = (code *)PyLong_FromSsize_t();
                            if (pcVar14 == (code *)0x0) {
                              local_b4 = 0x278c;
                              local_b0 = 0xb3;
                              iVar5 = 0;
                              puVar9 = (undefined *)0x0;
                              puVar7 = (undefined *)0x0;
                              local_ac = (undefined *)0x0;
                              local_a0 = (code *)0x0;
                              local_9c = (code *)0x0;
                              local_98 = (code *)0x0;
                              puVar15 = (undefined *)0x0;
                              local_a8 = (code *)(undefined *)0x0;
                              local_a4 = (code *)(undefined *)0x0;
                            }
                            else {
                              local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyLong_Type,pcVar14);
                              if (local_3c != (undefined *)0x0) {
                                FUN_00026bb0/*=Py_DECREF*/(pcVar14);
                                if (local_3c == &_Py_NoneStruct) {
                                  iVar6 = 0x7fffffff;
                                }
                                else {
                                  iVar6 = FUN_00027788();
                                  if ((iVar6 == -1) && (iVar12 = PyErr_Occurred(), iVar12 != 0)) {
                                    local_9c = (code *)0x0;
                                    local_a0 = (code *)0x0;
                                    local_b4 = 0x2795;
                                    local_b0 = 0xb3;
                                    local_ac = (undefined *)0x0;
                                    pcVar14 = (code *)0x0;
                                    local_98 = (code *)0x0;
                                    puVar9 = (undefined *)0x0;
                                    local_a4 = (code *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    local_a8 = (code *)0x0;
                                    iVar5 = 0;
                                    goto LAB_0010f534;
                                  }
                                }
                                FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                local_3c = (undefined *)0x0;
                                local_3c = (undefined *)FUN_00027cb4(puVar8,iVar5,iVar6);
                                if (local_3c == (undefined *)0x0) {
                                  local_b4 = 0x2799;
                                  local_b0 = 0xb3;
                                  iVar5 = 0;
                                  puVar9 = (undefined *)0x0;
                                  puVar7 = (undefined *)0x0;
                                  pcVar14 = (code *)0x0;
                                  local_ac = (undefined *)0x0;
                                  local_a0 = (code *)0x0;
                                  local_9c = (code *)0x0;
                                  local_98 = (code *)0x0;
                                  local_3c = (undefined *)0x0;
                                  puVar15 = (undefined *)0x0;
                                  local_a8 = (code *)(undefined *)0x0;
                                  local_a4 = (code *)(undefined *)0x0;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                  puVar15 = local_3c;
                                  FUN_00027104/*=Py_XDECREF*/(local_90);
                                  local_3c = (undefined *)0x0;
                                  local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc24,puVar15);
                                  if (local_3c == (undefined *)0x0) {
                                    local_90 = puVar15;
                                    local_b4 = 0x27a6;
                                    local_b0 = 0xb4;
                                    puVar8 = (undefined *)0x0;
                                    iVar5 = 0;
                                    puVar9 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    pcVar14 = (code *)0x0;
                                    local_ac = (undefined *)0x0;
                                    local_a0 = (code *)0x0;
                                    local_9c = (code *)0x0;
                                    local_98 = (code *)0x0;
                                    puVar15 = (undefined *)0x0;
                                    local_a8 = (code *)(undefined *)0x0;
                                    local_a4 = (code *)(undefined *)0x0;
                                  }
                                  else if (*(int *)(puVar15 + 8) == -1) {
                                    local_9c = (code *)0x0;
                                    local_b4 = 0x27a8;
                                    local_b0 = 0xb4;
                                    local_90 = puVar15;
                                    pcVar14 = (code *)0x0;
                                    local_a0 = (code *)0x0;
                                    puVar9 = (undefined *)0x0;
                                    local_ac = (undefined *)0x0;
                                    puVar8 = (undefined *)0x0;
                                    local_98 = (code *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    local_a4 = (code *)0x0;
                                    iVar5 = 0;
                                    local_a8 = (code *)0x0;
                                    puVar15 = (undefined *)0x0;
                                  }
                                  else {
                                    puVar8 = (undefined *)PyLong_FromSsize_t();
                                    if (puVar8 == (undefined *)0x0) {
                                      local_90 = puVar15;
                                      local_b4 = 0x27a9;
                                      local_b0 = 0xb4;
                                      iVar5 = 0;
                                      puVar9 = (undefined *)0x0;
                                      puVar7 = (undefined *)0x0;
                                      pcVar14 = (code *)0x0;
                                      local_ac = (undefined *)0x0;
                                      local_a0 = (code *)0x0;
                                      local_9c = (code *)0x0;
                                      local_98 = (code *)0x0;
                                      puVar15 = (undefined *)0x0;
                                      local_a8 = (code *)(undefined *)0x0;
                                      local_a4 = (code *)(undefined *)0x0;
                                    }
                                    else {
                                      puVar9 = (undefined *)PyNumber_TrueDivide(local_3c,puVar8);
                                      if (puVar9 == (undefined *)0x0) {
                                        local_90 = puVar15;
                                        local_b4 = 0x27ab;
                                        local_b0 = 0xb4;
                                        iVar5 = 0;
                                        puVar9 = (undefined *)0x0;
                                        puVar7 = (undefined *)0x0;
                                        pcVar14 = (code *)0x0;
                                        local_ac = (undefined *)0x0;
                                        local_a0 = (code *)0x0;
                                        local_9c = (code *)0x0;
                                        local_98 = (code *)0x0;
                                        puVar15 = (undefined *)0x0;
                                        local_a8 = (code *)(undefined *)0x0;
                                        local_a4 = (code *)(undefined *)0x0;
                                      }
                                      else {
                                        FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                        local_3c = (undefined *)0x0;
                                        FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                        FUN_00027104/*=Py_XDECREF*/(local_84);
                                        pcVar14 = (code *)PyList_New(0);
                                        local_84 = puVar9;
                                        if (pcVar14 == (code *)0x0) {
                                          local_90 = puVar15;
                                          local_b4 = 0x27b9;
                                          local_b0 = 0xb5;
                                          puVar8 = (undefined *)0x0;
                                          iVar5 = 0;
                                          puVar9 = (undefined *)0x0;
                                          puVar7 = (undefined *)0x0;
                                          local_ac = (undefined *)0x0;
                                          local_a0 = (code *)0x0;
                                          local_9c = (code *)0x0;
                                          local_98 = (code *)0x0;
                                          puVar15 = (undefined *)0x0;
                                          local_a8 = (code *)(undefined *)0x0;
                                          local_a4 = (code *)(undefined *)0x0;
                                        }
                                        else {
                                          puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                                          if (puVar8 != (undefined *)0x0) {
                                            local_3c = (undefined *)FUN_0002e468(puVar8,puVar2);
                                            if (local_3c == (undefined *)0x0) {
                                              local_90 = puVar15;
                                              local_b4 = 0x27bd;
                                              local_b0 = 0xb5;
                                              iVar5 = 0;
                                              puVar9 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              local_ac = (undefined *)0x0;
                                              local_a0 = (code *)0x0;
                                              local_9c = (code *)0x0;
                                              local_98 = (code *)0x0;
                                              puVar15 = (undefined *)0x0;
                                              local_a8 = (code *)(undefined *)0x0;
                                              local_a4 = (code *)(undefined *)0x0;
                                              goto LAB_0010f534;
                                            }
                                            FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                            puVar8 = local_3c;
                                            uVar13 = *(undefined4 *)(local_3c + 4);
                                            iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
                                            if ((iVar5 == 0) &&
                                               (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type),
                                               iVar5 == 0)) {
                                              puVar8 = (undefined *)PyObject_GetIter(puVar8);
                                              if (puVar8 == (undefined *)0x0) {
                                                local_90 = puVar15;
                                                local_b4 = 0x27c4;
                                                local_b0 = 0xb5;
                                                iVar5 = 0;
                                                puVar9 = (undefined *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                local_ac = (undefined *)0x0;
                                                local_a0 = (code *)0x0;
                                                local_9c = (code *)0x0;
                                                local_98 = (code *)0x0;
                                                puVar15 = (undefined *)0x0;
                                                local_a8 = (code *)(undefined *)0x0;
                                                local_a4 = (code *)(undefined *)0x0;
                                                goto LAB_0010f534;
                                              }
                                              pcVar17 = *(code **)(*(int *)(puVar8 + 4) + 0x70);
                                              if (pcVar17 == (code *)0x0) {
                                                local_b4 = 0x27c6;
                                                local_b0 = 0xb5;
                                                local_90 = puVar15;
                                                iVar5 = 0;
                                                puVar9 = (undefined *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                local_ac = (undefined *)0x0;
                                                local_a0 = (code *)0x0;
                                                local_9c = (code *)0x0;
                                                local_98 = (code *)0x0;
                                                puVar15 = (undefined *)0x0;
                                                local_a8 = (code *)(undefined *)0x0;
                                                local_a4 = (code *)(undefined *)0x0;
                                                goto LAB_0010f534;
                                              }
                                              iVar5 = -1;
                                            }
                                            else {
                                              iVar5 = 0;
                                              pcVar17 = (code *)0x0;
                                              FUN_00027a8c/*=Py_INCREF*/(puVar8);
                                            }
                                            FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                            do {
                                              local_3c = (undefined *)0x0;
                                              if (pcVar17 == (code *)0x0) {
                                                iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                                     &PyList_Type);
                                                if (iVar6 == 0) {
                                                  if (*(int *)(puVar8 + 8) <= iVar5)
                                                  goto LAB_001112b4;
                                                  local_3c = *(undefined **)
                                                              (puVar8 + iVar5 * 4 + 0xc);
                                                }
                                                else {
                                                  if (*(int *)(puVar8 + 8) <= iVar5)
                                                  goto LAB_001112b4;
                                                  local_3c = *(undefined **)
                                                              (*(int *)(puVar8 + 0xc) + iVar5 * 4);
                                                }
                                                iVar5 = iVar5 + 1;
                                                FUN_00027a8c/*=Py_INCREF*/();
                                              }
                                              else {
                                                local_3c = (undefined *)(*pcVar17)(puVar8);
                                                if (local_3c == (undefined *)0x0)
                                                goto code_r0x00111288;
                                              }
                                              puVar7 = local_3c;
                                              FUN_00027104/*=Py_XDECREF*/(local_88);
                                              local_3c = (undefined *)0x0;
                                              local_3c = (undefined *)
                                                         PyNumber_Subtract(puVar7,puVar9);
                                              if (local_3c == (undefined *)0x0) {
                                                local_88 = puVar7;
                                                local_90 = puVar15;
                                                local_b4 = 0x27ea;
                                                local_b0 = 0xb5;
                                                iVar5 = 0;
                                                puVar9 = (undefined *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                local_ac = (undefined *)0x0;
                                                local_a0 = (code *)0x0;
                                                local_9c = (code *)0x0;
                                                local_98 = (code *)0x0;
                                                puVar15 = (undefined *)0x0;
                                                local_a8 = (code *)(undefined *)0x0;
                                                local_a4 = (code *)(undefined *)0x0;
                                                goto LAB_0010f534;
                                              }
                                              iVar6 = FUN_00027f04(pcVar14,local_3c);
                                              if (iVar6 != 0) {
                                                local_9c = (code *)0x0;
                                                local_88 = puVar7;
                                                iVar5 = 0;
                                                local_b4 = 0x27ec;
                                                local_b0 = 0xb5;
                                                puVar9 = (undefined *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                local_a0 = (code *)0x0;
                                                local_90 = puVar15;
                                                local_ac = (undefined *)0x0;
                                                local_98 = (code *)0x0;
                                                local_a4 = (code *)0x0;
                                                local_a8 = (code *)0x0;
                                                puVar15 = (undefined *)0x0;
                                                goto LAB_0010f534;
                                              }
                                              FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                              local_88 = puVar7;
                                            } while( true );
                                          }
                                          local_90 = puVar15;
                                          local_b4 = 0x27bb;
                                          local_b0 = 0xb5;
                                          iVar5 = 0;
                                          puVar9 = (undefined *)0x0;
                                          puVar7 = (undefined *)0x0;
                                          local_ac = (undefined *)0x0;
                                          local_a0 = (code *)0x0;
                                          local_9c = (code *)0x0;
                                          local_98 = (code *)0x0;
                                          puVar15 = (undefined *)0x0;
                                          local_a8 = (code *)(undefined *)0x0;
                                          local_a4 = (code *)(undefined *)0x0;
                                        }
                                      }
                                    }
                                  }
                                }
                                goto LAB_0010f534;
                              }
                              local_b4 = 0x278e;
                              local_b0 = 0xb3;
                              iVar5 = 0;
                              puVar9 = (undefined *)0x0;
                              puVar7 = (undefined *)0x0;
                              local_ac = (undefined *)0x0;
                              local_a0 = (code *)0x0;
                              local_9c = (code *)0x0;
                              local_98 = (code *)0x0;
                              puVar15 = (undefined *)0x0;
                              local_a8 = (code *)(undefined *)0x0;
                              local_a4 = (code *)(undefined *)0x0;
                            }
                          }
                        }
                      }
                      goto LAB_0010f534;
                    }
                    local_b4 = 0x277a;
                    local_b0 = 0xb3;
                    iVar5 = 0;
                    puVar9 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a0 = (code *)0x0;
                    local_9c = (code *)0x0;
                    local_98 = (code *)0x0;
                    puVar15 = (undefined *)0x0;
                    local_a8 = (code *)(undefined *)0x0;
                    local_a4 = (code *)(undefined *)0x0;
                  }
                }
              }
            }
          }
        }
      }
    }
    goto LAB_0010f534;
  }
LAB_0011130c:
  pcVar14 = (code *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed4c/*=cal_fter*/);
  if (pcVar14 == (code *)0x0) {
    local_b4 = 0x2806;
    local_b0 = 0xb7;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(pcVar14,2,0);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x2808;
    local_b0 = 0xb7;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
  pcVar14 = (code *)FUN_0010d28c(puVar8,DAT_0015cc98);
  if (pcVar14 == (code *)0x0) {
    local_b4 = 0x280b;
    local_b0 = 0xb7;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(pcVar14);
  if (iVar5 < 0) {
    local_b4 = 0x280e;
    local_b0 = 0xb7;
    local_9c = (code *)0x0;
    puVar9 = (undefined *)0x0;
    local_a0 = (code *)0x0;
    puVar8 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_98 = (code *)0x0;
    iVar5 = 0;
    local_a4 = (code *)0x0;
    local_a8 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
  if (iVar5 != 0) {
    pcVar14 = (code *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
    if (pcVar14 == (code *)0x0) {
      local_b4 = 0x2819;
      local_b0 = 0xb8;
      puVar8 = (undefined *)0x0;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      puVar15 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
    }
    else {
      puVar8 = (undefined *)FUN_0002e468(pcVar14,puVar2);
      if (puVar8 == (undefined *)0x0) {
        local_b4 = 0x281b;
        local_b0 = 0xb8;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        puVar15 = (undefined *)0x0;
        local_a8 = (code *)(undefined *)0x0;
        local_a4 = (code *)(undefined *)0x0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(pcVar14);
        iVar5 = PyObject_Size(puVar8);
        if (iVar5 == -1) {
          local_9c = (code *)0x0;
          local_b4 = 0x281e;
          local_b0 = 0xb8;
          local_a0 = (code *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_98 = (code *)0x0;
          puVar7 = (undefined *)0x0;
          local_a4 = (code *)0x0;
          iVar5 = 0;
          local_a8 = (code *)0x0;
          puVar15 = (undefined *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(puVar8);
          puVar8 = (undefined *)PyLong_FromSsize_t(iVar5);
          if (puVar8 == (undefined *)0x0) {
            local_b4 = 0x2820;
            local_b0 = 0xb8;
            iVar5 = 0;
            puVar9 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            pcVar14 = (code *)0x0;
            local_ac = (undefined *)0x0;
            local_a0 = (code *)0x0;
            local_9c = (code *)0x0;
            local_98 = (code *)0x0;
            puVar15 = (undefined *)0x0;
            local_a8 = (code *)(undefined *)0x0;
            local_a4 = (code *)(undefined *)0x0;
          }
          else {
            pcVar14 = (code *)PyTuple_New(2);
            uVar13 = DAT_0015ccc4;
            if (pcVar14 != (code *)0x0) {
              FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
              *(undefined **)(pcVar14 + 0x10) = puVar8;
              *(undefined4 *)(pcVar14 + 0xc) = uVar13;
              puVar8 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc04,pcVar14,0);
              if (puVar8 == (undefined *)0x0) {
                local_b4 = 0x282a;
                local_b0 = 0xb8;
                iVar5 = 0;
                puVar9 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                puVar15 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(pcVar14);
              uVar13 = *(undefined4 *)(puVar8 + 4);
              iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
              if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar5 == 0)) {
                pcVar14 = (code *)PyObject_GetIter(puVar8);
                if (pcVar14 == (code *)0x0) {
                  local_b4 = 0x2831;
                  local_b0 = 0xb8;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                pcVar17 = *(code **)(*(int *)(pcVar14 + 4) + 0x70);
                if (pcVar17 == (code *)0x0) {
                  local_b4 = 0x2833;
                  local_b0 = 0xb8;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                local_ac = (undefined *)0xffffffff;
              }
              else {
                pcVar17 = (code *)0x0;
                FUN_00027a8c/*=Py_INCREF*/(puVar8);
                local_ac = (undefined *)0x0;
                pcVar14 = (code *)puVar8;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar8);
              do {
                if (pcVar17 == (code *)0x0) {
                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(pcVar14 + 4),&PyList_Type);
                  if (iVar5 == 0) {
                    if (*(int *)(pcVar14 + 8) <= (int)local_ac) goto LAB_001117f0;
                    puVar15 = *(undefined **)(pcVar14 + (int)local_ac * 4 + 0xc);
                  }
                  else {
                    if (*(int *)(pcVar14 + 8) <= (int)local_ac) goto LAB_001117f0;
                    puVar15 = *(undefined **)(*(int *)(pcVar14 + 0xc) + (int)local_ac * 4);
                  }
                  FUN_00027a8c/*=Py_INCREF*/(puVar15);
                  local_ac = (undefined *)((int)local_ac + 1);
                }
                else {
                  puVar15 = (undefined *)(*pcVar17)(pcVar14);
                  if (puVar15 == (undefined *)0x0) goto code_r0x001117c4;
                }
                puVar8 = local_40;
                local_40 = puVar15;
                FUN_00027104/*=Py_XDECREF*/(puVar8);
                puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                if (puVar8 == (undefined *)0x0) {
                  local_b4 = 0x285f;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                local_3c = (undefined *)FUN_0002e468(puVar8,puVar2);
                if (local_3c == (undefined *)0x0) {
                  local_b4 = 0x2861;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                puVar8 = (undefined *)FUN_0002e468(local_3c,local_40);
                if (puVar8 == (undefined *)0x0) {
                  local_b4 = 0x2864;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_3c);
                local_3c = (undefined *)0x0;
                local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed4c/*=cal_fter*/);
                if (local_3c == (undefined *)0x0) {
                  local_b4 = 0x2867;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                local_38 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,2,0);
                if (local_38 == (undefined *)0x0) {
                  local_b4 = 0x2869;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_3c);
                local_3c = (undefined *)0x0;
                local_3c = (undefined *)PyNumber_Multiply(puVar8,local_38);
                if (local_3c == (undefined *)0x0) {
                  local_b4 = 0x286c;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                FUN_00026bb0/*=Py_DECREF*/(local_38);
                local_38 = (undefined *)0x0;
                local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                if (local_38 == (undefined *)0x0) {
                  local_b4 = 0x2870;
                  local_b0 = 0xb9;
                  puVar8 = (undefined *)0x0;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                puVar8 = (undefined *)FUN_0002e468(local_38,puVar2);
                if (puVar8 == (undefined *)0x0) {
                  local_b4 = 0x2872;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_38);
                local_38 = (undefined *)0x0;
                local_38 = (undefined *)FUN_0002a26c(local_40,DAT_0015ccc4,1,0);
                if (local_38 == (undefined *)0x0) {
                  local_b4 = 0x2875;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                puVar15 = (undefined *)FUN_0002e468(puVar8,local_38);
                if (puVar15 == (undefined *)0x0) {
                  puVar9 = (undefined *)0x0;
                  local_9c = (code *)0x0;
                  local_a0 = (code *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  iVar5 = 0;
                  local_98 = (code *)0x0;
                  local_a4 = (code *)0x0;
                  local_a8 = (code *)0x0;
                  local_b4 = 0x2877;
                  local_b0 = 0xb9;
                  goto LAB_0010f534;
                }
                puVar9 = (undefined *)0x0;
                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                FUN_00026bb0/*=Py_DECREF*/(local_38);
                local_38 = (undefined *)0x0;
                local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed4c/*=cal_fter*/);
                if (local_38 == (undefined *)0x0) {
                  local_b4 = 0x287b;
                  local_b0 = 0xb9;
                  puVar8 = (undefined *)0x0;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_38,2,0);
                if (puVar8 == (undefined *)0x0) {
                  local_b4 = 0x287d;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_38);
                local_38 = (undefined *)0x0;
                local_38 = (undefined *)PyNumber_Multiply(puVar15,puVar8);
                if (local_38 == (undefined *)0x0) {
                  local_b4 = 0x2880;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(puVar15);
                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                puVar8 = (undefined *)PyNumber_Add(local_3c,local_38);
                if (puVar8 == (undefined *)0x0) {
                  local_b4 = 0x2884;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_3c);
                local_3c = (undefined *)0x0;
                FUN_00026bb0/*=Py_DECREF*/(local_38);
                local_38 = (undefined *)0x0;
                local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
                if (local_38 == (undefined *)0x0) {
                  local_b4 = 0x2888;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                local_3c = (undefined *)FUN_0002e468(local_38,puVar2);
                if (local_3c == (undefined *)0x0) {
                  local_b4 = 0x288a;
                  local_b0 = 0xb9;
                  iVar5 = 0;
                  puVar9 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (code *)0x0;
                  local_9c = (code *)0x0;
                  local_98 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  local_a8 = (code *)(undefined *)0x0;
                  local_a4 = (code *)(undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_38);
                local_38 = (undefined *)0x0;
                iVar5 = PyObject_SetItem(local_3c,local_40,puVar8);
                if (iVar5 < 0) {
                  local_9c = (code *)0x0;
                  local_a0 = (code *)0x0;
                  local_b4 = 0x288d;
                  local_b0 = 0xb9;
                  local_ac = (undefined *)0x0;
                  local_98 = (code *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_a4 = (code *)0x0;
                  iVar5 = 0;
                  local_a8 = (code *)0x0;
                  puVar15 = (undefined *)0x0;
                  goto LAB_0010f534;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_3c);
                local_3c = (undefined *)0x0;
                FUN_00026bb0/*=Py_DECREF*/(puVar8);
              } while( true );
            }
            local_9c = (code *)0x0;
            local_a0 = (code *)0x0;
            puVar9 = (undefined *)0x0;
            local_ac = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            local_98 = (code *)0x0;
            iVar5 = 0;
            local_a4 = (code *)0x0;
            local_a8 = (code *)0x0;
            local_b4 = 0x2822;
            local_b0 = 0xb8;
            puVar15 = (undefined *)0x0;
          }
        }
      }
    }
    goto LAB_0010f534;
  }
  goto LAB_0010f0e4;
code_r0x00110900:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      local_b4 = 0x2680;
      local_b0 = 0xae;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      puVar15 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_0011092c:
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  goto LAB_00110934;
code_r0x00110b84:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      local_b4 = 0x26eb;
      local_b0 = 0xaf;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      puVar15 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_00110bb0:
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  puVar15 = local_3c;
  local_38 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar16);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  puVar16 = puVar15;
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2712;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  local_38 = (undefined *)FUN_0002e468(local_3c,puVar2);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x2714;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ed4c/*=cal_fter*/);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2717;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  pcVar14 = (code *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,0,0);
  if (pcVar14 == (code *)0x0) {
    local_b4 = 0x2719;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)PyNumber_Add(local_40,pcVar14);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x271c;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
  pcVar14 = (code *)FUN_0002a7b4(local_38,0,0,&local_40,&local_3c,0,0,0);
  if (pcVar14 == (code *)0x0) {
    local_b4 = 0x271f;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc1c,puVar15);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2723;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  local_38 = (undefined *)FUN_0002c920(puVar15,local_3c);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x2725;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_0002e468(pcVar14,local_38);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2728;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (local_38 == (undefined *)0x0) {
    local_9c = (code *)0x0;
    local_a0 = (code *)0x0;
    local_ac = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_98 = (code *)0x0;
    puVar9 = (undefined *)0x0;
    local_a4 = (code *)0x0;
    puVar7 = (undefined *)0x0;
    local_a8 = (code *)0x0;
    local_b4 = 0x272c;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  pcVar14 = (code *)FUN_0002e468(local_38,puVar2);
  if (pcVar14 == (code *)0x0) {
    local_b4 = 0x272e;
    local_b0 = 0xb0;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  iVar5 = PyObject_SetItem(pcVar14,local_40,local_3c);
  if (iVar5 < 0) {
    local_9c = (code *)0x0;
    local_b4 = 0x2731;
    local_b0 = 0xb0;
    local_a0 = (code *)0x0;
    puVar9 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_98 = (code *)0x0;
    iVar5 = 0;
    local_a4 = (code *)0x0;
    local_a8 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  goto LAB_001104ac;
code_r0x00111288:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      local_90 = puVar15;
      local_b4 = 0x27e2;
      local_b0 = 0xb5;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      puVar15 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_001112b4:
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (puVar8 == (undefined *)0x0) {
    local_90 = puVar15;
    local_b4 = 0x27f0;
    local_b0 = 0xb5;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    goto LAB_0010f534;
  }
  iVar5 = PyObject_SetItem(puVar8,puVar2,pcVar14);
  if (iVar5 < 0) {
    local_9c = (code *)0x0;
    iVar5 = 0;
    local_b4 = 0x27f2;
    local_b0 = 0xb5;
    local_90 = puVar15;
    puVar9 = (undefined *)0x0;
    local_a0 = (code *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_98 = (code *)0x0;
    local_a4 = (code *)0x0;
    local_a8 = (code *)0x0;
    puVar15 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
  local_90 = puVar15;
  goto LAB_0011130c;
code_r0x001117c4:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      local_b4 = 0x284f;
      local_b0 = 0xb8;
      puVar8 = (undefined *)0x0;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      puVar15 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_001117f0:
  FUN_00026bb0/*=Py_DECREF*/(pcVar14);
  goto LAB_0010f0e4;
code_r0x0010f604:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      local_b4 = 0x2495;
      local_b0 = 0xa2;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      local_90 = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      puVar15 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_0010f630:
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x24ac;
    local_b0 = 0xa2;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  iVar5 = PyObject_SetItem(local_38,local_94,puVar8);
  if (iVar5 < 0) {
    local_88 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_b4 = 0x24ae;
    local_b0 = 0xa2;
    local_80 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_9c = (code *)0x0;
    puVar9 = (undefined *)0x0;
    local_a0 = (code *)0x0;
    puVar7 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    iVar5 = 0;
    local_98 = (code *)0x0;
    local_a4 = (code *)0x0;
    local_a8 = (code *)0x0;
    local_84 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x24b9;
    local_b0 = 0xa3;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015d6ac/*=print_msg*/);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x24bb;
    local_b0 = 0xa3;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar15 = DAT_0015edc0/*=PRES_TIME_CH%d_SRC*/;
  if (DAT_0015edc0/*=PRES_TIME_CH%d_SRC*/ != &_Py_NoneStruct) {
    iVar6 = *(int *)(local_94 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar5 == 0) || (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar5 != 0)) {
      puVar8 = (undefined *)PyUnicode_Format(puVar15,local_94);
      goto LAB_0010f730;
    }
  }
  puVar8 = (undefined *)PyNumber_Remainder(puVar15,local_94);
LAB_0010f730:
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x24be;
    local_b0 = 0xa3;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
  }
  else {
    local_3c = (undefined *)PyTuple_New(1);
    if (local_3c == (undefined *)0x0) {
      local_b4 = 0x24c0;
      local_b0 = 0xa3;
      iVar5 = 0;
      puVar9 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      local_90 = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      puVar15 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_84 = (undefined *)0x0;
    }
    else {
      *(undefined **)(local_3c + 0xc) = puVar8;
      puVar8 = (undefined *)PyDict_New();
      if (puVar8 == (undefined *)0x0) {
        local_b4 = 0x24c5;
        local_b0 = 0xa3;
        iVar5 = 0;
        puVar9 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        pcVar14 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (code *)0x0;
        local_9c = (code *)0x0;
        local_98 = (code *)0x0;
        local_90 = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        puVar15 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        local_a8 = (code *)(undefined *)0x0;
        local_a4 = (code *)(undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_84 = (undefined *)0x0;
      }
      else {
        puVar7 = (undefined *)PyList_New(0);
        if (puVar7 == (undefined *)0x0) {
          local_b4 = 0x24c7;
          local_b0 = 0xa3;
          iVar5 = 0;
          puVar9 = (undefined *)0x0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
        }
        else {
          puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e194/*=pres_time*/);
          if (puVar9 != (undefined *)0x0) {
            puVar15 = (undefined *)FUN_0002e468(puVar9,local_94);
            if (puVar15 == (undefined *)0x0) {
              local_b4 = 0x24cb;
              local_b0 = 0xa3;
              iVar5 = 0;
              pcVar14 = (code *)0x0;
              local_ac = (undefined *)0x0;
              local_a0 = (code *)0x0;
              local_9c = (code *)0x0;
              local_98 = (code *)0x0;
              local_90 = (undefined *)0x0;
              local_88 = (undefined *)0x0;
              local_80 = (undefined *)0x0;
              puVar16 = (undefined *)0x0;
              local_a8 = (code *)(undefined *)0x0;
              local_a4 = (code *)(undefined *)0x0;
              local_8c = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              goto LAB_0010f534;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar9);
            uVar13 = *(undefined4 *)(puVar15 + 4);
            iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyList_Type);
            if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar13,&PyTuple_Type), iVar5 == 0)) {
              puVar9 = (undefined *)PyObject_GetIter(puVar15);
              if (puVar9 == (undefined *)0x0) {
                local_b4 = 0x24d2;
                local_b0 = 0xa3;
                iVar5 = 0;
                pcVar14 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                local_90 = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              local_a4 = *(code **)(*(int *)(puVar9 + 4) + 0x70);
              if (local_a4 == (code *)0x0) {
                pcVar14 = (code *)0x0;
                local_88 = (undefined *)0x0;
                local_b4 = 0x24d4;
                local_b0 = 0xa3;
                local_8c = (undefined *)0x0;
                iVar5 = 0;
                local_80 = (undefined *)0x0;
                local_9c = (code *)0x0;
                local_a0 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_98 = (code *)0x0;
                local_a4 = (code *)0x0;
                local_a8 = (code *)0x0;
                local_84 = (undefined *)0x0;
                local_90 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              iVar5 = -1;
            }
            else {
              FUN_00027a8c/*=Py_INCREF*/(puVar15);
              local_a4 = (code *)0x0;
              iVar5 = 0;
              puVar9 = puVar15;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar15);
            do {
              if (local_a4 == (code *)0x0) {
                iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyList_Type);
                if (iVar6 == 0) {
                  if (*(int *)(puVar9 + 8) <= iVar5) goto LAB_0010f960;
                  puVar16 = *(undefined **)(puVar9 + iVar5 * 4 + 0xc);
                }
                else {
                  if (*(int *)(puVar9 + 8) <= iVar5) goto LAB_0010f960;
                  puVar16 = *(undefined **)(*(int *)(puVar9 + 0xc) + iVar5 * 4);
                }
                iVar5 = iVar5 + 1;
                FUN_00027a8c/*=Py_INCREF*/(puVar16);
              }
              else {
                puVar16 = (undefined *)(*local_a4)(puVar9);
                if (puVar16 == (undefined *)0x0) goto code_r0x0010f934;
              }
              FUN_00027104/*=Py_XDECREF*/(local_78);
              puVar15 = (undefined *)PyTuple_New(2);
              local_78 = puVar16;
              if (puVar15 == (undefined *)0x0) {
                local_b4 = 0x24f8;
                local_b0 = 0xa3;
                iVar5 = 0;
                pcVar14 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                local_90 = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00027a8c/*=Py_INCREF*/(puVar16);
              *(undefined **)(puVar15 + 0xc) = puVar16;
              uVar13 = DAT_0015dbb0;
              FUN_00027a8c/*=Py_INCREF*/(DAT_0015dbb0);
              *(undefined4 *)(puVar15 + 0x10) = uVar13;
              pcVar14 = (code *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc2c,puVar15,0);
              if (pcVar14 == (code *)0x0) {
                local_b4 = 0x2500;
                local_b0 = 0xa3;
                iVar5 = 0;
                local_ac = (undefined *)0x0;
                local_a0 = (code *)0x0;
                local_9c = (code *)0x0;
                local_98 = (code *)0x0;
                local_90 = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                local_a8 = (code *)(undefined *)0x0;
                local_a4 = (code *)(undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(puVar15);
              iVar6 = FUN_00027f04(puVar7,pcVar14);
              if (iVar6 != 0) {
                local_88 = (undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_b4 = 0x2503;
                local_b0 = 0xa3;
                local_80 = (undefined *)0x0;
                iVar5 = 0;
                local_9c = (code *)0x0;
                local_a0 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_98 = (code *)0x0;
                local_a4 = (code *)0x0;
                local_a8 = (code *)0x0;
                local_84 = (undefined *)0x0;
                local_90 = (undefined *)0x0;
                puVar15 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                goto LAB_0010f534;
              }
              FUN_00026bb0/*=Py_DECREF*/(pcVar14);
            } while( true );
          }
          local_b4 = 0x24c9;
          local_b0 = 0xa3;
          iVar5 = 0;
          pcVar14 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (code *)0x0;
          local_9c = (code *)0x0;
          local_98 = (code *)0x0;
          local_90 = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          puVar15 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          local_a8 = (code *)(undefined *)0x0;
          local_a4 = (code *)(undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_84 = (undefined *)0x0;
        }
      }
    }
  }
  goto LAB_0010f534;
code_r0x0010f934:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      local_b4 = 0x24f0;
      local_b0 = 0xa3;
      iVar5 = 0;
      pcVar14 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (code *)0x0;
      local_9c = (code *)0x0;
      local_98 = (code *)0x0;
      local_90 = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      puVar15 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      local_a8 = (code *)(undefined *)0x0;
      local_a4 = (code *)(undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      goto LAB_0010f534;
    }
    PyErr_Clear();
  }
LAB_0010f960:
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  puVar9 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,puVar7);
  if (puVar9 == (undefined *)0x0) {
    local_b4 = 0x2507;
    local_b0 = 0xa3;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  iVar5 = PyDict_SetItem(puVar8,DAT_0015d69c/*=msg*/,puVar9);
  if (iVar5 < 0) {
    local_88 = (undefined *)0x0;
    local_b4 = 0x250a;
    local_b0 = 0xa3;
    local_8c = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_80 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_9c = (code *)0x0;
    iVar5 = 0;
    local_a0 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_98 = (code *)0x0;
    local_a4 = (code *)0x0;
    local_a8 = (code *)0x0;
    local_84 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_38,local_3c,puVar8);
  if (iVar5 == 0) {
    local_b4 = 0x250c;
    local_b0 = 0xa3;
    iVar5 = 0;
    puVar9 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (puVar9 == (undefined *)0x0) {
    local_b4 = 0x251a;
    local_b0 = 0xa4;
    puVar8 = (undefined *)0x0;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015d6ac/*=print_msg*/);
  if (puVar8 == (undefined *)0x0) {
    local_b4 = 0x251c;
    local_b0 = 0xa4;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  puVar15 = DAT_0015edc4/*=PRES_DATA_CH%d_SRC_WAVE*/;
  if (DAT_0015edc4/*=PRES_DATA_CH%d_SRC_WAVE*/ != &_Py_NoneStruct) {
    iVar6 = *(int *)(local_94 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar5 == 0) || (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar5 != 0)) {
      puVar9 = (undefined *)PyUnicode_Format(puVar15,local_94);
      goto LAB_0010fa80;
    }
  }
  puVar9 = (undefined *)PyNumber_Remainder(puVar15,local_94);
LAB_0010fa80:
  if (puVar9 == (undefined *)0x0) {
    local_b4 = 0x251f;
    local_b0 = 0xa4;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  local_3c = (undefined *)PyTuple_New(1);
  if (local_3c == (undefined *)0x0) {
    local_b4 = 0x2521;
    local_b0 = 0xa4;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  *(undefined **)(local_3c + 0xc) = puVar9;
  puVar9 = (undefined *)PyDict_New();
  if (puVar9 == (undefined *)0x0) {
    local_b4 = 0x2526;
    local_b0 = 0xa4;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e198/*=pres_data*/);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x2528;
    local_b0 = 0xa4;
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  puVar7 = (undefined *)FUN_0002e468(local_38,local_94);
  if (puVar7 == (undefined *)0x0) {
    local_b4 = 0x252a;
    local_b0 = 0xa4;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,puVar7);
  if (local_38 == (undefined *)0x0) {
    local_b4 = 0x252d;
    local_b0 = 0xa4;
    iVar5 = 0;
    pcVar14 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (code *)0x0;
    local_9c = (code *)0x0;
    local_98 = (code *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    local_a8 = (code *)(undefined *)0x0;
    local_a4 = (code *)(undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  iVar5 = PyDict_SetItem(puVar9,DAT_0015d69c/*=msg*/,local_38);
  if (iVar5 < 0) {
    local_88 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_b4 = 0x2530;
    local_b0 = 0xa4;
    local_80 = (undefined *)0x0;
    pcVar14 = (code *)0x0;
    local_9c = (code *)0x0;
    puVar7 = (undefined *)0x0;
    local_a0 = (code *)0x0;
    iVar5 = 0;
    local_ac = (undefined *)0x0;
    local_98 = (code *)0x0;
    local_a4 = (code *)0x0;
    local_a8 = (code *)0x0;
    local_84 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar15 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    goto LAB_0010f534;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar8,local_3c,puVar9);
  if (local_38 == (undefined *)0x0) goto LAB_00116650;
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  goto LAB_0010ed30;
LAB_00116650:
  local_b4 = 0x2532;
  local_b0 = 0xa4;
  iVar5 = 0;
  puVar7 = (undefined *)0x0;
  pcVar14 = (code *)0x0;
  local_ac = (undefined *)0x0;
  local_a0 = (code *)0x0;
  local_9c = (code *)0x0;
  local_98 = (code *)0x0;
  local_90 = (undefined *)0x0;
  local_88 = (undefined *)0x0;
  local_80 = (undefined *)0x0;
  local_38 = (undefined *)0x0;
  puVar15 = (undefined *)0x0;
  puVar16 = (undefined *)0x0;
  local_a8 = (code *)(undefined *)0x0;
  local_a4 = (code *)(undefined *)0x0;
  local_8c = (undefined *)0x0;
  local_84 = (undefined *)0x0;
LAB_0010f534:
  FUN_00027104/*=Py_XDECREF*/(local_3c);
  iVar6 = 0;
  FUN_00027104/*=Py_XDECREF*/(puVar4);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  FUN_00027104/*=Py_XDECREF*/(puVar7);
  FUN_00027104/*=Py_XDECREF*/(puVar8);
  FUN_00027104/*=Py_XDECREF*/(puVar9);
  FUN_00027104/*=Py_XDECREF*/(pcVar14);
  FUN_00027104/*=Py_XDECREF*/(puVar15);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.get_bst_time",local_b4,local_b0,
               "klippy/extras/prtouch_v3_wrapper.py");
  local_70 = local_98;
  local_74 = local_a4;
LAB_00111948:
  FUN_00027104/*=Py_XDECREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00027104/*=Py_XDECREF*/(local_64);
  FUN_00027104/*=Py_XDECREF*/(local_94);
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  FUN_00027104/*=Py_XDECREF*/(local_40);
  FUN_00027104/*=Py_XDECREF*/(puVar16);
  FUN_00027104/*=Py_XDECREF*/(local_90);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(local_a8);
  FUN_00027104/*=Py_XDECREF*/(local_74);
  FUN_00027104/*=Py_XDECREF*/(local_70);
  FUN_00027104/*=Py_XDECREF*/(local_ac);
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  FUN_00027104/*=Py_XDECREF*/(local_9c);
  FUN_00027104/*=Py_XDECREF*/(local_78);
  FUN_00027104/*=Py_XDECREF*/(local_80);
  FUN_00027104/*=Py_XDECREF*/(local_8c);
  FUN_00027104/*=Py_XDECREF*/(local_88);
  return iVar6;
}

