/* FUN_00093034 @ 00093034 */

undefined * FUN_00093034(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  undefined *puVar8;
  code *pcVar9;
  int iVar10;
  undefined4 uVar11;
  int *piVar12;
  int iVar13;
  int *piVar14;
  int *piVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  int *piVar18;
  int *local_a4;
  int *local_a0;
  int *local_9c;
  int *local_98;
  int *local_94;
  int *local_90;
  int *local_8c;
  int *local_88;
  int *local_84;
  int *local_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  int *local_68;
  int local_60;
  code *local_5c;
  int *local_58;
  int *local_3c [4];
  int *local_2c;
  
  piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
  if (piVar1 == (int *)0x0) {
    uVar16 = 0x8639;
    uVar17 = 0x38f;
    piVar15 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar3 = (int *)0x0;
    piVar12 = (int *)0x0;
    piVar14 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_9c = (int *)0x0;
    local_98 = (int *)0x0;
    local_94 = (int *)0x0;
    local_90 = (int *)0x0;
    local_8c = (int *)0x0;
    local_88 = (int *)0x0;
    local_84 = (int *)0x0;
    local_80 = (int *)0x0;
    local_7c = (int *)0x0;
    local_78 = (int *)0x0;
    local_74 = (int *)0x0;
    local_68 = (int *)0x0;
  }
  else {
    iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar1,DAT_0015d0b0,0);
    if (iVar2 == 0) {
      uVar16 = 0x863b;
      uVar17 = 0x38f;
      piVar15 = (int *)0x0;
      piVar4 = (int *)0x0;
      piVar3 = (int *)0x0;
      piVar12 = (int *)0x0;
      piVar14 = (int *)0x0;
      local_a4 = (int *)0x0;
      local_a0 = (int *)0x0;
      local_9c = (int *)0x0;
      local_98 = (int *)0x0;
      local_94 = (int *)0x0;
      local_90 = (int *)0x0;
      local_8c = (int *)0x0;
      local_88 = (int *)0x0;
      local_84 = (int *)0x0;
      local_80 = (int *)0x0;
      local_7c = (int *)0x0;
      local_78 = (int *)0x0;
      local_74 = (int *)0x0;
      local_68 = (int *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      piVar3 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e8e4/*=z_full_movement_flag*/);
      if (piVar3 == (int *)0x0) {
        uVar16 = 0x8647;
        uVar17 = 0x392;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        local_a0 = (int *)0x0;
        local_9c = (int *)0x0;
        local_98 = (int *)0x0;
        local_94 = (int *)0x0;
        local_90 = (int *)0x0;
        local_8c = (int *)0x0;
        local_88 = (int *)0x0;
        local_84 = (int *)0x0;
        local_80 = (int *)0x0;
        local_7c = (int *)0x0;
        local_78 = (int *)0x0;
        local_74 = (int *)0x0;
        local_68 = (int *)0x0;
      }
      else {
        iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
        if (iVar2 < 0) {
          piVar15 = (int *)0x0;
          uVar16 = 0x8649;
          local_a4 = (int *)0x0;
          uVar17 = 0x392;
          local_a0 = (int *)0x0;
          piVar12 = (int *)0x0;
          local_84 = (int *)0x0;
          piVar14 = (int *)0x0;
          local_68 = (int *)0x0;
          piVar4 = (int *)0x0;
          local_9c = (int *)0x0;
          piVar1 = (int *)0x0;
          local_98 = (int *)0x0;
          local_8c = (int *)0x0;
          local_80 = (int *)0x0;
          local_7c = (int *)0x0;
          local_88 = (int *)0x0;
          local_74 = (int *)0x0;
          local_94 = (int *)0x0;
          local_78 = (int *)0x0;
          local_90 = (int *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(piVar3);
          if (iVar2 == 0) {
            local_9c = (int *)0x0;
            local_98 = (int *)0x0;
            local_94 = (int *)0x0;
            local_90 = (int *)0x0;
            local_8c = (int *)0x0;
            local_88 = (int *)0x0;
            local_84 = (int *)0x0;
            local_80 = (int *)0x0;
            local_7c = (int *)0x0;
            local_78 = (int *)0x0;
            local_74 = (int *)0x0;
            local_68 = (int *)0x0;
LAB_00093e54:
            puVar8 = &_Py_NoneStruct;
            FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
            goto LAB_00093e70;
          }
          piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
          if (piVar1 == (int *)0x0) {
            uVar16 = 0x8654;
            uVar17 = 0x393;
            piVar15 = (int *)0x0;
            piVar4 = (int *)0x0;
            piVar3 = (int *)0x0;
            piVar12 = (int *)0x0;
            piVar14 = (int *)0x0;
            local_a4 = (int *)0x0;
            local_a0 = (int *)0x0;
            local_9c = (int *)0x0;
            local_98 = (int *)0x0;
            local_94 = (int *)0x0;
            local_90 = (int *)0x0;
            local_8c = (int *)0x0;
            local_88 = (int *)0x0;
            local_84 = (int *)0x0;
            local_80 = (int *)0x0;
            local_7c = (int *)0x0;
            local_78 = (int *)0x0;
            local_74 = (int *)0x0;
            local_68 = (int *)0x0;
          }
          else {
            local_a0 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar1,DAT_0015e3ec/*=get_position*/);
            if (local_a0 == (int *)0x0) {
              uVar16 = 0x8656;
              uVar17 = 0x393;
              piVar15 = (int *)0x0;
              piVar4 = (int *)0x0;
              piVar3 = (int *)0x0;
              piVar12 = (int *)0x0;
              piVar14 = (int *)0x0;
              local_a4 = (int *)0x0;
              local_9c = (int *)0x0;
              local_98 = (int *)0x0;
              local_94 = (int *)0x0;
              local_90 = (int *)0x0;
              local_8c = (int *)0x0;
              local_88 = (int *)0x0;
              local_84 = (int *)0x0;
              local_80 = (int *)0x0;
              local_7c = (int *)0x0;
              local_78 = (int *)0x0;
              local_74 = (int *)0x0;
              local_68 = (int *)0x0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(piVar1);
              iVar2 = FUN_00027688/*=Py_IS_TYPE*/(local_a0[1],&PyMethod_Type);
              if ((iVar2 == 0) || (iVar2 = local_a0[3], iVar2 == 0)) {
                iVar2 = 0;
                local_90 = (int *)FUN_0004adcc(local_a0);
              }
              else {
                piVar1 = (int *)local_a0[2];
                FUN_00027a8c/*=Py_INCREF*/(iVar2);
                FUN_00027a8c/*=Py_INCREF*/(piVar1);
                FUN_00026bb0/*=Py_DECREF*/(local_a0);
                local_90 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(piVar1,iVar2);
                local_a0 = piVar1;
              }
              FUN_00027104/*=Py_XDECREF*/(iVar2);
              if (local_90 == (int *)0x0) {
                uVar16 = 0x8665;
                uVar17 = 0x393;
                local_a4 = local_90;
                local_84 = local_90;
                local_68 = local_90;
                local_9c = local_90;
                local_98 = local_90;
                local_8c = local_90;
                local_80 = local_90;
                local_7c = local_90;
                local_88 = local_90;
                local_74 = local_90;
                local_94 = local_90;
                local_78 = local_90;
                piVar1 = (int *)0x0;
                piVar15 = (int *)0x0;
                piVar4 = (int *)0x0;
                piVar3 = (int *)0x0;
                piVar12 = (int *)0x0;
                piVar14 = (int *)0x0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(local_a0);
                piVar3 = (int *)PyList_New(0);
                local_78 = piVar3;
                if (piVar3 == (int *)0x0) {
                  uVar16 = 0x8672;
                  uVar17 = 0x394;
                  piVar1 = (int *)0x0;
                  piVar15 = (int *)0x0;
                  piVar4 = (int *)0x0;
                  piVar12 = (int *)0x0;
                  piVar14 = (int *)0x0;
                  local_a4 = (int *)0x0;
                  local_a0 = (int *)0x0;
                  local_9c = (int *)0x0;
                  local_98 = (int *)0x0;
                  local_94 = (int *)0x0;
                  local_8c = (int *)0x0;
                  local_88 = (int *)0x0;
                  local_84 = (int *)0x0;
                  local_80 = (int *)0x0;
                  local_7c = (int *)0x0;
                  local_74 = (int *)0x0;
                  local_68 = (int *)0x0;
                }
                else {
                  local_a0 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
                  if (local_a0 == (int *)0x0) {
                    uVar16 = 0x8674;
                    uVar17 = 0x394;
                    piVar1 = (int *)0x0;
                    piVar15 = (int *)0x0;
                    piVar4 = (int *)0x0;
                    piVar12 = (int *)0x0;
                    piVar14 = (int *)0x0;
                    local_a4 = (int *)0x0;
                    local_9c = (int *)0x0;
                    local_98 = (int *)0x0;
                    local_94 = (int *)0x0;
                    local_8c = (int *)0x0;
                    local_88 = (int *)0x0;
                    local_84 = (int *)0x0;
                    local_80 = (int *)0x0;
                    local_7c = (int *)0x0;
                    local_74 = (int *)0x0;
                    local_68 = (int *)0x0;
                    local_78 = (int *)0x0;
                  }
                  else {
                    piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_a0,DAT_0015e4f0/*=kin*/);
                    if (piVar1 == (int *)0x0) {
                      uVar16 = 0x8676;
                      uVar17 = 0x394;
                      piVar15 = (int *)0x0;
                      piVar4 = (int *)0x0;
                      piVar12 = (int *)0x0;
                      piVar14 = (int *)0x0;
                      local_a4 = (int *)0x0;
                      local_9c = (int *)0x0;
                      local_98 = (int *)0x0;
                      local_94 = (int *)0x0;
                      local_8c = (int *)0x0;
                      local_88 = (int *)0x0;
                      local_84 = (int *)0x0;
                      local_80 = (int *)0x0;
                      local_7c = (int *)0x0;
                      local_74 = (int *)0x0;
                      local_68 = (int *)0x0;
                      local_78 = (int *)0x0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(local_a0);
                      local_a0 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar1,DAT_0015d534/*=rails*/);
                      if (local_a0 == (int *)0x0) {
                        uVar16 = 0x8679;
                        uVar17 = 0x394;
                        piVar15 = (int *)0x0;
                        piVar4 = (int *)0x0;
                        piVar12 = (int *)0x0;
                        piVar14 = (int *)0x0;
                        local_a4 = (int *)0x0;
                        local_9c = (int *)0x0;
                        local_98 = (int *)0x0;
                        local_94 = (int *)0x0;
                        local_8c = (int *)0x0;
                        local_88 = (int *)0x0;
                        local_84 = (int *)0x0;
                        local_80 = (int *)0x0;
                        local_7c = (int *)0x0;
                        local_74 = (int *)0x0;
                        local_68 = (int *)0x0;
                        local_78 = (int *)0x0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(piVar1);
                        iVar7 = local_a0[1];
                        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar7,&PyList_Type);
                        if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar7,&PyTuple_Type), iVar2 == 0))
                        {
                          piVar1 = (int *)PyObject_GetIter(local_a0);
                          if (piVar1 == (int *)0x0) {
                            uVar16 = 0x8680;
                            uVar17 = 0x394;
                            piVar15 = (int *)0x0;
                            piVar4 = (int *)0x0;
                            piVar12 = (int *)0x0;
                            piVar14 = (int *)0x0;
                            local_a4 = (int *)0x0;
                            local_9c = (int *)0x0;
                            local_98 = (int *)0x0;
                            local_94 = (int *)0x0;
                            local_8c = (int *)0x0;
                            local_88 = (int *)0x0;
                            local_84 = (int *)0x0;
                            local_80 = (int *)0x0;
                            local_7c = (int *)0x0;
                            local_74 = (int *)0x0;
                            local_68 = (int *)0x0;
                            local_78 = (int *)0x0;
                          }
                          else {
                            pcVar9 = *(code **)(piVar1[1] + 0x70);
                            if (pcVar9 != (code *)0x0) {
                              iVar2 = -1;
                              goto LAB_00093250;
                            }
                            uVar16 = 0x8682;
                            uVar17 = 0x394;
                            piVar15 = (int *)0x0;
                            piVar4 = (int *)0x0;
                            piVar12 = (int *)0x0;
                            piVar14 = (int *)0x0;
                            local_a4 = (int *)0x0;
                            local_9c = (int *)0x0;
                            local_98 = (int *)0x0;
                            local_94 = (int *)0x0;
                            local_8c = (int *)0x0;
                            local_88 = (int *)0x0;
                            local_84 = (int *)0x0;
                            local_80 = (int *)0x0;
                            local_7c = (int *)0x0;
                            local_74 = (int *)0x0;
                            local_68 = (int *)0x0;
                            local_78 = (int *)0x0;
                          }
                        }
                        else {
                          pcVar9 = (code *)0x0;
                          iVar2 = 0;
                          FUN_00027a8c/*=Py_INCREF*/(local_a0);
                          piVar1 = local_a0;
LAB_00093250:
                          FUN_00026bb0/*=Py_DECREF*/(local_a0);
                          local_68 = (int *)0x0;
LAB_00093270:
                          if (pcVar9 == (code *)0x0) {
                            iVar7 = FUN_00027688/*=Py_IS_TYPE*/(piVar1[1],&PyList_Type);
                            if (iVar7 == 0) {
                              if (piVar1[2] <= iVar2) goto LAB_00093468;
                              piVar15 = (int *)piVar1[iVar2 + 3];
                            }
                            else {
                              if (piVar1[2] <= iVar2) goto LAB_00093468;
                              piVar15 = *(int **)(piVar1[3] + iVar2 * 4);
                            }
                            iVar2 = iVar2 + 1;
                            FUN_00027a8c/*=Py_INCREF*/(piVar15);
                          }
                          else {
                            piVar15 = (int *)(*pcVar9)(piVar1);
                            if (piVar15 == (int *)0x0) {
                              iVar2 = PyErr_Occurred();
                              if (iVar2 == 0) goto LAB_00093468;
                              iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
                              if (iVar2 == 0) {
                                uVar16 = 0x869e;
                                uVar17 = 0x394;
                                piVar15 = (int *)0x0;
                                piVar4 = (int *)0x0;
                                piVar12 = (int *)0x0;
                                piVar14 = (int *)0x0;
                                local_a4 = (int *)0x0;
                                local_a0 = (int *)0x0;
                                local_9c = (int *)0x0;
                                local_98 = (int *)0x0;
                                local_94 = (int *)0x0;
                                local_8c = (int *)0x0;
                                local_88 = (int *)0x0;
                                local_84 = (int *)0x0;
                                local_80 = (int *)0x0;
                                local_7c = (int *)0x0;
                                local_74 = (int *)0x0;
                                local_78 = (int *)0x0;
                                goto LAB_000935b8;
                              }
                              PyErr_Clear();
LAB_00093468:
                              FUN_00026bb0/*=Py_DECREF*/(piVar1);
                              piVar1 = (int *)FUN_0002d7f8(piVar3,0);
                              if (piVar1 == (int *)0x0) {
                                uVar16 = 0x86c8;
                                uVar17 = 0x395;
                                piVar15 = (int *)0x0;
                                piVar4 = (int *)0x0;
                                piVar12 = (int *)0x0;
                                piVar14 = (int *)0x0;
                                local_a4 = (int *)0x0;
                                local_a0 = (int *)0x0;
                                local_9c = (int *)0x0;
                                local_98 = (int *)0x0;
                                local_94 = (int *)0x0;
                                local_8c = (int *)0x0;
                                local_88 = (int *)0x0;
                                local_84 = (int *)0x0;
                                local_80 = (int *)0x0;
                                local_7c = (int *)0x0;
                                local_74 = (int *)0x0;
                                piVar3 = (int *)0x0;
                                goto LAB_000935b8;
                              }
                              local_a0 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar1,DAT_0015e504/*=get_range*/);
                              if (local_a0 == (int *)0x0) {
                                uVar16 = 0x86ca;
                                uVar17 = 0x395;
                                piVar15 = (int *)0x0;
                                piVar4 = (int *)0x0;
                                piVar12 = (int *)0x0;
                                piVar14 = (int *)0x0;
                                local_a4 = (int *)0x0;
                                local_9c = (int *)0x0;
                                local_98 = (int *)0x0;
                                local_94 = (int *)0x0;
                                local_8c = (int *)0x0;
                                local_88 = (int *)0x0;
                                local_84 = (int *)0x0;
                                local_80 = (int *)0x0;
                                local_7c = (int *)0x0;
                                local_74 = (int *)0x0;
                                piVar3 = (int *)0x0;
                                goto LAB_000935b8;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(piVar1);
                              iVar2 = FUN_00027688/*=Py_IS_TYPE*/(local_a0[1],&PyMethod_Type);
                              if ((iVar2 == 0) || (iVar2 = local_a0[3], iVar2 == 0)) {
                                iVar2 = 0;
                                piVar3 = (int *)FUN_0004adcc(local_a0);
                              }
                              else {
                                piVar1 = (int *)local_a0[2];
                                FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                FUN_00027a8c/*=Py_INCREF*/(piVar1);
                                FUN_00026bb0/*=Py_DECREF*/(local_a0);
                                piVar3 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(piVar1,iVar2);
                                local_a0 = piVar1;
                              }
                              FUN_00027104/*=Py_XDECREF*/(iVar2);
                              if (piVar3 == (int *)0x0) {
                                uVar16 = 0x86d9;
                                uVar17 = 0x395;
                                piVar1 = (int *)0x0;
                                piVar15 = (int *)0x0;
                                piVar4 = (int *)0x0;
                                piVar12 = (int *)0x0;
                                piVar14 = (int *)0x0;
                                local_a4 = (int *)0x0;
                                local_9c = (int *)0x0;
                                local_98 = (int *)0x0;
                                local_94 = (int *)0x0;
                                local_8c = (int *)0x0;
                                local_88 = (int *)0x0;
                                local_84 = (int *)0x0;
                                local_80 = (int *)0x0;
                                local_7c = (int *)0x0;
                                local_74 = (int *)0x0;
                                goto LAB_000935b8;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_a0);
                              iVar7 = piVar3[1];
                              iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar7,&PyTuple_Type);
                              if ((iVar2 == 0) &&
                                 (iVar7 = FUN_00027688/*=Py_IS_TYPE*/(iVar7,&PyList_Type), iVar7 == 0)) {
                                piVar4 = (int *)PyObject_GetIter(piVar3);
                                if (piVar4 == (int *)0x0) {
                                  uVar16 = 0x86f7;
                                  uVar17 = 0x395;
                                  piVar1 = (int *)0x0;
                                  piVar15 = (int *)0x0;
                                  piVar12 = (int *)0x0;
                                  piVar14 = (int *)0x0;
                                  local_a4 = (int *)0x0;
                                  local_a0 = (int *)0x0;
                                  local_9c = (int *)0x0;
                                  local_98 = (int *)0x0;
                                  local_94 = (int *)0x0;
                                  local_8c = (int *)0x0;
                                  local_88 = (int *)0x0;
                                  local_84 = (int *)0x0;
                                  local_80 = (int *)0x0;
                                  local_7c = (int *)0x0;
                                  local_74 = (int *)0x0;
                                  goto LAB_000935b8;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(piVar3);
                                pcVar9 = *(code **)(piVar4[1] + 0x70);
                                local_a0 = (int *)(*pcVar9)(piVar4);
                                uVar11 = 0;
                                if (local_a0 != (int *)0x0) {
                                  piVar1 = (int *)(*pcVar9)(piVar4);
                                  if (piVar1 != (int *)0x0) {
                                    uVar16 = (*pcVar9)(piVar4);
                                    iVar2 = FUN_00029b70(uVar16,2);
                                    if (-1 < iVar2) {
                                      FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                      local_94 = local_a0;
                                      local_74 = piVar1;
                                      goto LAB_000936f4;
                                    }
                                    uVar16 = 0x86ff;
                                    uVar17 = 0x395;
                                    piVar15 = (int *)0x0;
                                    piVar12 = (int *)0x0;
                                    piVar14 = (int *)0x0;
                                    local_a4 = (int *)0x0;
                                    local_9c = (int *)0x0;
                                    local_98 = (int *)0x0;
                                    local_94 = (int *)0x0;
                                    local_8c = (int *)0x0;
                                    local_88 = (int *)0x0;
                                    local_84 = (int *)0x0;
                                    local_80 = (int *)0x0;
                                    local_7c = (int *)0x0;
                                    local_74 = (int *)0x0;
                                    piVar3 = (int *)0x0;
                                    goto LAB_000935b8;
                                  }
                                  uVar11 = 1;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                iVar2 = FUN_00029ae4();
                                if (iVar2 == 0) {
                                  uVar16 = 0x8707;
                                  uVar17 = 0x395;
                                  FUN_0002662c(uVar11);
                                  piVar1 = (int *)0x0;
                                  piVar15 = (int *)0x0;
                                  piVar4 = (int *)0x0;
                                  piVar12 = (int *)0x0;
                                  piVar14 = (int *)0x0;
                                  local_a4 = (int *)0x0;
                                  local_9c = (int *)0x0;
                                  local_98 = (int *)0x0;
                                  local_94 = (int *)0x0;
                                  local_8c = (int *)0x0;
                                  local_88 = (int *)0x0;
                                  local_84 = (int *)0x0;
                                  local_80 = (int *)0x0;
                                  local_7c = (int *)0x0;
                                  local_74 = (int *)0x0;
                                  piVar3 = (int *)0x0;
                                }
                                else {
                                  piVar15 = (int *)0x0;
                                  uVar16 = 0x8707;
                                  local_a4 = (int *)0x0;
                                  uVar17 = 0x395;
                                  local_84 = (int *)0x0;
                                  piVar12 = (int *)0x0;
                                  local_9c = (int *)0x0;
                                  piVar14 = (int *)0x0;
                                  local_98 = (int *)0x0;
                                  piVar4 = (int *)0x0;
                                  local_8c = (int *)0x0;
                                  local_80 = (int *)0x0;
                                  piVar1 = (int *)0x0;
                                  local_7c = (int *)0x0;
                                  local_88 = (int *)0x0;
                                  local_74 = (int *)0x0;
                                  local_94 = (int *)0x0;
                                  piVar3 = (int *)0x0;
                                }
                                goto LAB_000935b8;
                              }
                              iVar7 = piVar3[2];
                              if (iVar7 != 2) {
                                if (iVar7 < 3) {
                                  if (iVar7 < 0) {
                                    piVar15 = (int *)0x0;
                                    uVar16 = 0x86e2;
                                    local_a4 = (int *)0x0;
                                    uVar17 = 0x395;
                                    local_a0 = (int *)0x0;
                                    piVar12 = (int *)0x0;
                                    local_84 = (int *)0x0;
                                    piVar14 = (int *)0x0;
                                    local_9c = (int *)0x0;
                                    piVar4 = (int *)0x0;
                                    local_98 = (int *)0x0;
                                    piVar1 = (int *)0x0;
                                    local_8c = (int *)0x0;
                                    local_80 = (int *)0x0;
                                    local_7c = (int *)0x0;
                                    local_88 = (int *)0x0;
                                    local_74 = (int *)0x0;
                                    local_94 = (int *)0x0;
                                  }
                                  else {
                                    piVar1 = (int *)0x0;
                                    FUN_0002662c();
                                    local_a4 = (int *)0x0;
                                    uVar16 = 0x86e2;
                                    local_a0 = (int *)0x0;
                                    uVar17 = 0x395;
                                    local_84 = (int *)0x0;
                                    piVar12 = (int *)0x0;
                                    local_9c = (int *)0x0;
                                    piVar14 = (int *)0x0;
                                    local_98 = (int *)0x0;
                                    piVar4 = (int *)0x0;
                                    local_8c = (int *)0x0;
                                    local_80 = (int *)0x0;
                                    local_7c = (int *)0x0;
                                    local_88 = (int *)0x0;
                                    local_74 = (int *)0x0;
                                    local_94 = (int *)0x0;
                                    piVar15 = piVar1;
                                  }
                                }
                                else {
                                  uVar16 = 0x86e2;
                                  uVar17 = 0x395;
                                  piVar12 = (int *)0x0;
                                  piVar14 = (int *)0x0;
                                  piVar4 = (int *)0x0;
                                  piVar1 = (int *)0x0;
                                  FUN_000265fc(2);
                                  local_a4 = (int *)0x0;
                                  local_a0 = (int *)0x0;
                                  local_84 = (int *)0x0;
                                  local_9c = (int *)0x0;
                                  local_98 = (int *)0x0;
                                  local_8c = (int *)0x0;
                                  local_80 = (int *)0x0;
                                  local_7c = (int *)0x0;
                                  local_88 = (int *)0x0;
                                  local_74 = (int *)0x0;
                                  local_94 = (int *)0x0;
                                  piVar15 = (int *)0x0;
                                }
                                goto LAB_000935b8;
                              }
                              local_94 = (int *)piVar3[3];
                              if (iVar2 == 0) {
                                local_74 = (int *)local_94[1];
                                local_94 = (int *)*local_94;
                              }
                              else {
                                local_74 = (int *)piVar3[4];
                              }
                              FUN_00027a8c/*=Py_INCREF*/(local_94);
                              FUN_00027a8c/*=Py_INCREF*/(local_74);
                              FUN_00026bb0/*=Py_DECREF*/(piVar3);
LAB_000936f4:
                              local_88 = (int *)PyList_New(0);
                              piVar3 = local_88;
                              if (local_88 == (int *)0x0) {
                                uVar16 = 0x8716;
                                uVar17 = 0x396;
                                piVar1 = (int *)0x0;
                                piVar15 = (int *)0x0;
                                piVar4 = (int *)0x0;
                                piVar12 = (int *)0x0;
                                piVar14 = (int *)0x0;
                                local_a4 = (int *)0x0;
                                local_a0 = (int *)0x0;
                                local_9c = (int *)0x0;
                                local_98 = (int *)0x0;
                                local_8c = (int *)0x0;
                                local_84 = (int *)0x0;
                                local_80 = (int *)0x0;
                                local_7c = (int *)0x0;
                                goto LAB_000935b8;
                              }
                              piVar1 = (int *)PyList_New(0);
                              if (piVar1 == (int *)0x0) {
                                uVar16 = 0x8718;
                                uVar17 = 0x396;
                                piVar15 = (int *)0x0;
                                piVar4 = (int *)0x0;
                                piVar12 = (int *)0x0;
                                piVar14 = (int *)0x0;
                                local_a4 = (int *)0x0;
                                local_a0 = (int *)0x0;
                                local_9c = (int *)0x0;
                                local_98 = (int *)0x0;
                                local_8c = (int *)0x0;
                                local_84 = (int *)0x0;
                                local_80 = (int *)0x0;
                                local_7c = (int *)0x0;
                                local_88 = (int *)0x0;
                                goto LAB_000935b8;
                              }
                              piVar6 = DAT_0015cc98;
                              FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                              iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dc6c/*=pro_idxs*/,piVar1);
                              if (iVar2 < 0) {
                                piVar15 = (int *)0x0;
                                local_a4 = (int *)0x0;
                                uVar16 = 0x871e;
                                uVar17 = 0x396;
                                local_84 = (int *)0x0;
                                piVar12 = (int *)0x0;
                                local_9c = (int *)0x0;
                                piVar14 = (int *)0x0;
                                local_98 = (int *)0x0;
                                piVar4 = (int *)0x0;
                                local_8c = (int *)0x0;
                                local_80 = (int *)0x0;
                                local_7c = (int *)0x0;
                                piVar3 = (int *)0x0;
                                local_a0 = piVar6;
                                goto LAB_000935b8;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(piVar1);
                              local_a0 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cf54/*=g28_retry_times*/);
                              local_7c = piVar6;
                              if (local_a0 == (int *)0x0) {
                                uVar16 = 0x872a;
                                uVar17 = 0x397;
                                piVar1 = (int *)0x0;
                                piVar15 = (int *)0x0;
                                piVar4 = (int *)0x0;
                                piVar12 = (int *)0x0;
                                piVar14 = (int *)0x0;
                                local_a4 = (int *)0x0;
                                local_9c = (int *)0x0;
                                local_98 = (int *)0x0;
                                local_8c = (int *)0x0;
                                local_84 = (int *)0x0;
                                local_80 = (int *)0x0;
                                piVar3 = (int *)0x0;
                                goto LAB_000935b8;
                              }
                              piVar1 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,local_a0);
                              if (piVar1 == (int *)0x0) {
                                uVar16 = 0x872c;
                                uVar17 = 0x397;
                                piVar15 = (int *)0x0;
                                piVar4 = (int *)0x0;
                                piVar12 = (int *)0x0;
                                piVar14 = (int *)0x0;
                                local_a4 = (int *)0x0;
                                local_9c = (int *)0x0;
                                local_98 = (int *)0x0;
                                local_8c = (int *)0x0;
                                local_84 = (int *)0x0;
                                local_80 = (int *)0x0;
                                piVar3 = (int *)0x0;
                                goto LAB_000935b8;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_a0);
                              iVar7 = piVar1[1];
                              iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar7,&PyList_Type);
                              if ((iVar2 == 0) &&
                                 (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar7,&PyTuple_Type), iVar2 == 0)) {
                                local_a0 = (int *)PyObject_GetIter(piVar1);
                                if (local_a0 == (int *)0x0) {
                                  uVar16 = 0x8733;
                                  uVar17 = 0x397;
                                  piVar15 = (int *)0x0;
                                  piVar4 = (int *)0x0;
                                  piVar12 = (int *)0x0;
                                  piVar14 = (int *)0x0;
                                  local_a4 = (int *)0x0;
                                  local_9c = (int *)0x0;
                                  local_98 = (int *)0x0;
                                  local_8c = (int *)0x0;
                                  local_84 = (int *)0x0;
                                  local_80 = (int *)0x0;
                                  piVar3 = (int *)0x0;
                                  goto LAB_000935b8;
                                }
                                local_5c = *(code **)(local_a0[1] + 0x70);
                                if (local_5c == (code *)0x0) {
                                  uVar16 = 0x8735;
                                  uVar17 = 0x397;
                                  piVar15 = (int *)0x0;
                                  piVar4 = (int *)0x0;
                                  piVar12 = (int *)0x0;
                                  piVar14 = (int *)0x0;
                                  local_a4 = (int *)0x0;
                                  local_9c = (int *)0x0;
                                  local_98 = (int *)0x0;
                                  local_8c = (int *)0x0;
                                  local_84 = (int *)0x0;
                                  local_80 = (int *)0x0;
                                  piVar3 = (int *)0x0;
                                  goto LAB_000935b8;
                                }
                                local_60 = -1;
                              }
                              else {
                                FUN_00027a8c/*=Py_INCREF*/(piVar1);
                                local_60 = 0;
                                local_5c = (code *)0x0;
                                local_a0 = piVar1;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(piVar1);
                              local_84 = (int *)0x0;
                              local_70 = (int *)0x0;
                              local_58 = (int *)0x0;
                              piVar6 = (int *)0x0;
                              piVar18 = (int *)0x0;
                              goto LAB_00093818;
                            }
                          }
                          FUN_00027104/*=Py_XDECREF*/(local_68);
                          piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar15,DAT_0015e4fc/*=get_name*/);
                          local_68 = piVar15;
                          if (piVar4 == (int *)0x0) {
                            uVar17 = 0x394;
                            uVar16 = 0x86a6;
                            piVar12 = (int *)0x0;
                            piVar14 = (int *)0x0;
                            local_a4 = (int *)0x0;
                            local_94 = (int *)0x0;
                            local_8c = (int *)0x0;
                            local_80 = (int *)0x0;
                            local_74 = (int *)0x0;
                            piVar15 = (int *)0x0;
                            local_a0 = (int *)0x0;
                            local_9c = (int *)0x0;
                            local_98 = (int *)0x0;
                            local_88 = (int *)0x0;
                            local_84 = (int *)0x0;
                            local_7c = (int *)0x0;
                            local_78 = (int *)0x0;
                            goto LAB_000935b8;
                          }
                          iVar7 = FUN_00027688/*=Py_IS_TYPE*/(piVar4[1],&PyMethod_Type);
                          if ((iVar7 == 0) || (iVar7 = piVar4[3], iVar7 == 0)) {
                            iVar7 = 0;
                            local_a0 = (int *)FUN_0004adcc(piVar4);
                          }
                          else {
                            piVar12 = (int *)piVar4[2];
                            FUN_00027a8c/*=Py_INCREF*/(iVar7);
                            FUN_00027a8c/*=Py_INCREF*/(piVar12);
                            FUN_00026bb0/*=Py_DECREF*/(piVar4);
                            local_a0 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(piVar12,iVar7);
                            piVar4 = piVar12;
                          }
                          FUN_00027104/*=Py_XDECREF*/(iVar7);
                          if (local_a0 == (int *)0x0) {
                            local_a4 = local_a0;
                            uVar17 = 0x394;
                            uVar16 = 0x86b4;
                            piVar12 = (int *)0x0;
                            piVar14 = (int *)0x0;
                            piVar15 = (int *)0x0;
                            local_9c = local_a4;
                            local_98 = local_a4;
                            local_94 = local_a4;
                            local_8c = local_a4;
                            local_88 = local_a4;
                            local_84 = local_a4;
                            local_80 = local_a4;
                            local_7c = local_a4;
                            local_78 = local_a4;
                            local_74 = local_a4;
                            goto LAB_000935b8;
                          }
                          FUN_00026bb0/*=Py_DECREF*/(piVar4);
                          iVar7 = FUN_0002785c(local_a0,DAT_0015e500/*=stepper_z*/,2);
                          if (iVar7 < 0) {
                            piVar4 = (int *)0x0;
                            uVar17 = 0x394;
                            local_a4 = (int *)0x0;
                            uVar16 = 0x86b7;
                            local_84 = (int *)0x0;
                            local_9c = (int *)0x0;
                            local_98 = (int *)0x0;
                            local_8c = (int *)0x0;
                            local_80 = (int *)0x0;
                            local_7c = (int *)0x0;
                            local_88 = (int *)0x0;
                            local_74 = (int *)0x0;
                            local_94 = (int *)0x0;
                            local_78 = (int *)0x0;
                            piVar15 = piVar4;
                            piVar12 = piVar4;
                            piVar14 = piVar4;
                            goto LAB_000935b8;
                          }
                          FUN_00026bb0/*=Py_DECREF*/(local_a0);
                          if ((iVar7 == 0) || (iVar7 = FUN_00027f04(piVar3,piVar15), iVar7 == 0))
                          goto LAB_00093270;
                          uVar17 = 0x394;
                          local_a4 = (int *)0x0;
                          uVar16 = 0x86ba;
                          local_a0 = (int *)0x0;
                          local_84 = (int *)0x0;
                          local_9c = (int *)0x0;
                          piVar4 = (int *)0x0;
                          local_98 = (int *)0x0;
                          local_8c = (int *)0x0;
                          local_80 = (int *)0x0;
                          local_7c = (int *)0x0;
                          local_88 = (int *)0x0;
                          local_74 = (int *)0x0;
                          local_94 = (int *)0x0;
                          local_78 = (int *)0x0;
                          piVar15 = (int *)0x0;
                          piVar12 = (int *)0x0;
                          piVar14 = (int *)0x0;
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
  goto LAB_000935b8;
LAB_00093818:
  local_9c = piVar18;
  local_98 = piVar6;
  if (local_5c == (code *)0x0) {
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(local_a0[1],&PyList_Type);
    if (iVar2 == 0) {
      if (local_60 < local_a0[2]) {
        local_80 = (int *)local_a0[local_60 + 3];
        goto LAB_0009385c;
      }
    }
    else if (local_60 < local_a0[2]) {
      local_80 = *(int **)(local_a0[3] + local_60 * 4);
LAB_0009385c:
      FUN_00027a8c/*=Py_INCREF*/(local_80);
      local_60 = local_60 + 1;
      goto LAB_00093874;
    }
  }
  else {
    local_80 = (int *)(*local_5c)(local_a0);
    if (local_80 != (int *)0x0) {
LAB_00093874:
      FUN_00027104/*=Py_XDECREF*/(local_58);
      piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
      if (piVar1 == (int *)0x0) {
        local_8c = local_70;
        uVar16 = 0x8761;
        uVar17 = 0x398;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar3 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar1,DAT_0015e7b4/*=set_position*/);
      if (piVar3 == (int *)0x0) {
        local_8c = local_70;
        uVar16 = 0x8763;
        uVar17 = 0x398;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      piVar1 = (int *)FUN_0002a7b4(local_90,0,2,0,0,&DAT_0015d0b8,0,1);
      if (piVar1 == (int *)0x0) {
        local_8c = local_70;
        uVar16 = 0x8766;
        uVar17 = 0x398;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar4 = (int *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_90,3,0);
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x8768;
        local_8c = local_70;
        uVar17 = 0x398;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14 = (int *)PyList_New(2);
      if (piVar14 == (int *)0x0) {
        uVar17 = 0x398;
        uVar16 = 0x876a;
        local_8c = local_70;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00027a8c/*=Py_INCREF*/(local_74);
      piVar15 = (int *)piVar14[3];
      *piVar15 = (int)local_74;
      piVar15[1] = (int)piVar4;
      piVar4 = (int *)PyNumber_Add(piVar1,piVar14);
      if (piVar4 == (int *)0x0) {
        uVar17 = 0x398;
        uVar16 = 0x8772;
        local_8c = local_70;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      piVar14 = (int *)PyTuple_New(1);
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x8776;
        local_8c = local_70;
        uVar17 = 0x398;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14[3] = (int)piVar4;
      piVar4 = (int *)PyDict_New();
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x877b;
        local_8c = local_70;
        uVar17 = 0x398;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar1 = (int *)PyList_New(1);
      uVar16 = DAT_0015d0b4;
      if (piVar1 == (int *)0x0) {
        uVar17 = 0x398;
        uVar16 = 0x877d;
        local_8c = local_70;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015d0b4);
      *(undefined4 *)piVar1[3] = uVar16;
      iVar2 = PyDict_SetItem(piVar4,DAT_0015e7b8/*=homing_axes*/,piVar1);
      if (iVar2 < 0) {
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        uVar17 = 0x398;
        local_8c = local_70;
        uVar16 = 0x8782;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar3,piVar14,piVar4);
      if (iVar2 == 0) {
        uVar17 = 0x398;
        uVar16 = 0x8784;
        local_8c = local_70;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar3);
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      FUN_00026bb0/*=Py_DECREF*/(piVar4);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
      if (piVar4 == (int *)0x0) {
        local_8c = local_70;
        uVar16 = 0x8792;
        uVar17 = 0x399;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar4,DAT_0015e494/*=create_gcode_command*/);
      if (piVar14 == (int *)0x0) {
        local_8c = local_70;
        uVar16 = 0x8794;
        uVar17 = 0x399;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar4);
      piVar4 = (int *)PyDict_New();
      if (piVar4 == (int *)0x0) {
        local_8c = local_70;
        uVar16 = 0x8797;
        uVar17 = 0x399;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar3 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
      if (piVar3 == (int *)0x0) {
        uVar16 = 0x8799;
        local_8c = local_70;
        uVar17 = 0x399;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar12 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar3,DAT_0015cd60/*=speed*/);
      if (piVar12 == (int *)0x0) {
        uVar17 = 0x399;
        uVar16 = 0x879b;
        local_8c = local_70;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar3);
      puVar8 = DAT_0015e498/*=%.3f*/;
      if (DAT_0015e498/*=%.3f*/ == &_Py_NoneStruct) {
LAB_00093ee4:
        piVar3 = (int *)PyNumber_Remainder(puVar8,piVar12);
      }
      else {
        iVar7 = piVar12[1];
        iVar2 = FUN_00029378(*(undefined4 *)(iVar7 + 0x54),0x10000000);
        if ((iVar2 != 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar7,&PyUnicode_Type), iVar2 == 0))
        goto LAB_00093ee4;
        piVar3 = (int *)PyUnicode_Format(puVar8,piVar12);
      }
      if (piVar3 == (int *)0x0) {
        uVar17 = 0x399;
        uVar16 = 0x879e;
        local_8c = local_70;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      iVar2 = PyDict_SetItem(piVar4,DAT_0015e49c/*=PROBE_SPEED*/,piVar3);
      if (iVar2 < 0) {
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        uVar17 = 0x399;
        local_8c = local_70;
        uVar16 = 0x87a1;
        local_a4 = (int *)0x0;
        piVar1 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar3);
      piVar3 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
      if (piVar3 == (int *)0x0) {
        uVar16 = 0x87a3;
        local_8c = local_70;
        uVar17 = 0x399;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar12 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar3,DAT_0015e4a0/*=lift_speed*/);
      if (piVar12 == (int *)0x0) {
        uVar17 = 0x399;
        uVar16 = 0x87a5;
        local_8c = local_70;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar3);
      puVar8 = DAT_0015e498/*=%.3f*/;
      if (DAT_0015e498/*=%.3f*/ == &_Py_NoneStruct) {
LAB_00093ef4:
        piVar3 = (int *)PyNumber_Remainder(puVar8,piVar12);
      }
      else {
        iVar7 = piVar12[1];
        iVar2 = FUN_00029378(*(undefined4 *)(iVar7 + 0x54),0x10000000);
        if ((iVar2 != 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar7,&PyUnicode_Type), iVar2 == 0))
        goto LAB_00093ef4;
        piVar3 = (int *)PyUnicode_Format(puVar8,piVar12);
      }
      if (piVar3 == (int *)0x0) {
        uVar17 = 0x399;
        uVar16 = 0x87a8;
        local_8c = local_70;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      iVar2 = PyDict_SetItem(piVar4,DAT_0015e4a4/*=LIFT_SPEED*/,piVar3);
      if (iVar2 < 0) {
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        uVar17 = 0x399;
        local_8c = local_70;
        uVar16 = 0x87ab;
        local_a4 = (int *)0x0;
        piVar1 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar3);
      iVar2 = PyDict_SetItem(piVar4,DAT_0015e4ac/*=SAMPLES*/,DAT_0015e4a8/*=1*/);
      if (iVar2 < 0) {
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        uVar17 = 0x399;
        local_8c = local_70;
        uVar16 = 0x87ad;
        local_a4 = (int *)0x0;
        piVar1 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(piVar14[1],&PyMethod_Type);
      if (iVar2 == 0) {
        iVar2 = 0;
        piVar3 = (int *)0x0;
      }
      else {
        piVar3 = (int *)piVar14[3];
        if (piVar3 == (int *)0x0) {
          iVar2 = 0;
        }
        else {
          piVar1 = (int *)piVar14[2];
          FUN_00027a8c/*=Py_INCREF*/(piVar3);
          FUN_00027a8c/*=Py_INCREF*/(piVar1);
          iVar2 = 1;
          FUN_00026bb0/*=Py_DECREF*/(piVar14);
          piVar14 = piVar1;
        }
      }
      iVar10 = iVar2 + 3;
      iVar13 = piVar14[1];
      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(iVar13,&PyFunction_Type);
      if (iVar7 == 0) {
        iVar7 = FUN_00027688/*=Py_IS_TYPE*/(iVar13,&PyCFunction_Type);
        if (((iVar7 != 0) || (iVar7 = PyType_IsSubtype(iVar13,&PyCFunction_Type), iVar7 != 0)) &&
           ((*(uint *)(piVar14[2] + 8) & 0xffffff8d) == 0x80)) {
          local_3c[0] = DAT_0015e4b0/*=PROBE*/;
          local_3c[1] = local_3c[0];
          local_3c[2] = piVar4;
          local_8c = (int *)FUN_000260b8(piVar14,local_3c + -iVar2,iVar10);
          if (local_8c != (int *)0x0) goto LAB_00094104;
          uVar17 = 0x399;
          uVar16 = 0x87c6;
          local_8c = local_70;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar12 = (int *)0x0;
          local_a4 = (int *)0x0;
          goto LAB_000935b8;
        }
        piVar12 = (int *)PyTuple_New(iVar10);
        if (piVar12 == (int *)0x0) {
          uVar17 = 0x399;
          uVar16 = 0x87cd;
          local_8c = local_70;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          local_a4 = (int *)0x0;
          goto LAB_000935b8;
        }
        if (piVar3 != (int *)0x0) {
          piVar12[3] = (int)piVar3;
        }
        FUN_00027a8c/*=Py_INCREF*/(DAT_0015e4b0/*=PROBE*/);
        piVar12[iVar2 + 3] = (int)DAT_0015e4b0/*=PROBE*/;
        FUN_00027a8c/*=Py_INCREF*/();
        piVar1 = DAT_0015e4b0/*=PROBE*/;
        piVar12[iVar2 + 5] = (int)piVar4;
        piVar12[iVar2 + 4] = (int)piVar1;
        local_8c = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar14,piVar12,0);
        if (local_8c == (int *)0x0) {
          uVar16 = 0x87db;
          local_8c = local_70;
          uVar17 = 0x399;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar4 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
      }
      else {
        local_3c[0] = DAT_0015e4b0/*=PROBE*/;
        local_3c[1] = local_3c[0];
        local_3c[2] = piVar4;
        local_8c = (int *)FUN_0002e684(piVar14,local_3c + -iVar2,iVar10);
        if (local_8c == (int *)0x0) {
          uVar17 = 0x399;
          uVar16 = 0x87bd;
          local_8c = local_70;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar12 = (int *)0x0;
          local_a4 = (int *)0x0;
          goto LAB_000935b8;
        }
LAB_00094104:
        FUN_00027104/*=Py_XDECREF*/(piVar3);
        piVar12 = piVar4;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      FUN_00027104/*=Py_XDECREF*/(local_70);
      piVar14 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x87ea;
        uVar17 = 0x39a;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar12 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar14,DAT_0015e4b4/*=run_probe*/);
      if (piVar12 == (int *)0x0) {
        uVar16 = 0x87ec;
        uVar17 = 0x39a;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(piVar12[1],&PyMethod_Type);
      if ((iVar2 == 0) || (iVar2 = piVar12[3], iVar2 == 0)) {
        piVar1 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(piVar12,local_8c);
        iVar2 = 0;
      }
      else {
        piVar15 = (int *)piVar12[2];
        FUN_00027a8c/*=Py_INCREF*/(iVar2);
        FUN_00027a8c/*=Py_INCREF*/(piVar15);
        FUN_00026bb0/*=Py_DECREF*/(piVar12);
        piVar1 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(piVar15,iVar2,local_8c);
        piVar12 = piVar15;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar2);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x87fb;
        uVar17 = 0x39a;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      piVar12 = (int *)FUN_0002d990/*=__Pyx_GetItemInt*/(piVar1,2,0);
      if (piVar12 == (int *)0x0) {
        uVar16 = 0x87fe;
        uVar17 = 0x39a;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e4d0/*=g2x_ahig*/);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x8801;
        uVar17 = 0x39a;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14 = (int *)PyNumber_Subtract(local_74,piVar1);
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x8803;
        uVar17 = 0x39a;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      piVar1 = (int *)PyNumber_Subtract(piVar12,piVar14);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x8806;
        uVar17 = 0x39a;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      iVar2 = FUN_00027ea4(local_88,piVar1);
      if (iVar2 == -1) {
        piVar15 = (int *)0x0;
        uVar17 = 0x39a;
        local_a4 = (int *)0x0;
        uVar16 = 0x880a;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      piVar14 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc6c/*=pro_idxs*/);
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x8814;
        uVar17 = 0x39b;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      iVar2 = PyObject_Size();
      if (iVar2 == -1) {
        piVar15 = (int *)0x0;
        uVar17 = 0x39b;
        local_a4 = (int *)0x0;
        uVar16 = 0x8816;
        piVar12 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar1 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      piVar1 = DAT_0015cc98;
      if (0 < iVar2) {
        piVar14 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc6c/*=pro_idxs*/);
        if (piVar14 == (int *)0x0) {
          piVar15 = (int *)0x0;
          piVar12 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar4 = (int *)0x0;
          piVar1 = (int *)0x0;
          uVar16 = 0x881e;
          uVar17 = 0x39b;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        piVar12 = (int *)FUN_0002d990/*=__Pyx_GetItemInt*/(piVar14,0xffffffff,1);
        if (piVar12 == (int *)0x0) {
          uVar16 = 0x8820;
          uVar17 = 0x39b;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar4 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(piVar14);
        piVar14 = (int *)FUN_0002d990/*=__Pyx_GetItemInt*/(piVar12,2,0);
        if (piVar14 == (int *)0x0) {
          uVar16 = 0x8823;
          uVar17 = 0x39b;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar4 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(piVar12);
        piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e4b8/*=max_chps*/);
        if (piVar4 == (int *)0x0) {
          uVar16 = 0x8826;
          uVar17 = 0x39b;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar12 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
        if (iVar2 < 0) {
          piVar15 = (int *)0x0;
          uVar17 = 0x39b;
          local_a4 = (int *)0x0;
          uVar16 = 0x8828;
          piVar12 = (int *)0x0;
          piVar1 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(piVar4);
        piVar12 = DAT_0015cc98;
        if (iVar2 == 0) {
          FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
        }
        else {
          piVar12 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e4b8/*=max_chps*/);
          if (piVar12 == (int *)0x0) {
            uVar16 = 0x882b;
            uVar17 = 0x39b;
            piVar1 = (int *)0x0;
            piVar15 = (int *)0x0;
            piVar4 = (int *)0x0;
            local_a4 = (int *)0x0;
            piVar3 = (int *)0x0;
            goto LAB_000935b8;
          }
        }
        piVar4 = (int *)PyObject_RichCompare(piVar14,piVar12,1);
        if (piVar4 == (int *)0x0) {
          uVar16 = 0x8833;
          uVar17 = 0x39b;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(piVar14);
        FUN_00026bb0/*=Py_DECREF*/(piVar12);
        iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(piVar4);
        if (iVar2 < 0) {
          piVar15 = (int *)0x0;
          uVar17 = 0x39b;
          local_a4 = (int *)0x0;
          uVar16 = 0x8836;
          piVar12 = (int *)0x0;
          piVar14 = (int *)0x0;
          piVar1 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(piVar4);
        piVar1 = DAT_0015cc98;
        if (iVar2 != 0) {
          piVar1 = DAT_0015ccc4;
        }
      }
      FUN_00027a8c/*=Py_INCREF*/(piVar1);
      piVar5 = (int *)PyNumber_InPlaceAdd(local_7c,piVar1);
      if (piVar5 == (int *)0x0) {
        uVar16 = 0x8841;
        uVar17 = 0x39b;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      FUN_00026bb0/*=Py_DECREF*/(local_7c);
      local_7c = piVar5;
      if (local_88[2] == -1) {
        piVar15 = (int *)0x0;
        uVar17 = 0x39c;
        local_a4 = (int *)0x0;
        uVar16 = 0x884e;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar1 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      if (3 < local_88[2]) {
        iVar2 = FUN_00030438(local_88,DAT_0015cc98);
        if (iVar2 == 0) {
          uVar16 = 0x8859;
          uVar17 = 0x39d;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar4 = (int *)0x0;
          piVar12 = (int *)0x0;
          piVar14 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/();
      }
      piVar4 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc24,local_88);
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x886d;
        uVar17 = 0x39f;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      if (local_88[2] == -1) {
        piVar15 = (int *)0x0;
        uVar17 = 0x39f;
        local_a4 = (int *)0x0;
        uVar16 = 0x886f;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        piVar1 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar1 = (int *)PyLong_FromSsize_t();
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x8870;
        uVar17 = 0x39f;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar12 = (int *)PyNumber_TrueDivide(piVar4,piVar1);
      if (piVar12 == (int *)0x0) {
        uVar16 = 0x8872;
        uVar17 = 0x39f;
        piVar15 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar4);
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(piVar12[1],&PyLong_Type);
      if (iVar2 == 0) {
        local_98 = (int *)PyNumber_Absolute(piVar12);
LAB_0009459c:
        if (local_98 == (int *)0x0) {
          uVar16 = 0x8876;
          uVar17 = 0x39f;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar4 = (int *)0x0;
          piVar14 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar3 = (int *)0x0;
          local_98 = piVar6;
          goto LAB_000935b8;
        }
      }
      else {
        if (piVar12[2] < 0) {
          local_98 = (int *)FUN_00027a50(piVar12);
          goto LAB_0009459c;
        }
        FUN_00027a8c/*=Py_INCREF*/();
        local_98 = piVar12;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      FUN_00027104/*=Py_XDECREF*/(piVar6);
      piVar12 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cf64/*=g28_retry_okthr*/);
      if (piVar12 == (int *)0x0) {
        uVar16 = 0x8883;
        uVar17 = 0x3a0;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar4 = (int *)PyObject_RichCompare(piVar5,piVar12,5);
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x8885;
        uVar17 = 0x3a0;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(piVar4);
      if (iVar2 < 0) {
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        uVar16 = 0x8887;
        uVar17 = 0x3a0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        piVar1 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      if (iVar2 == 0) {
        FUN_00027a8c/*=Py_INCREF*/(piVar4);
        FUN_00026bb0/*=Py_DECREF*/();
        local_9c = piVar4;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/();
        piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cf5c/*=g28_retry_zthr*/);
        if (piVar4 == (int *)0x0) {
          uVar16 = 0x8890;
          uVar17 = 0x3a0;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar12 = (int *)0x0;
          piVar14 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        local_9c = (int *)PyObject_RichCompare(local_98,piVar4,0);
        if (local_9c == (int *)0x0) {
          uVar16 = 0x8892;
          uVar17 = 0x3a0;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar12 = (int *)0x0;
          piVar14 = (int *)0x0;
          local_a4 = (int *)0x0;
          piVar3 = (int *)0x0;
          local_9c = piVar18;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(piVar4);
        FUN_00027a8c/*=Py_INCREF*/(local_9c);
        FUN_00026bb0/*=Py_DECREF*/();
      }
      FUN_00027104/*=Py_XDECREF*/(piVar18);
      piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x88a2;
        uVar17 = 0x3a1;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar12 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar1,DAT_0015e7b4/*=set_position*/);
      if (piVar12 == (int *)0x0) {
        uVar16 = 0x88a4;
        uVar17 = 0x3a1;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      piVar1 = (int *)FUN_0002a7b4(local_90,0,2,0,0,&DAT_0015d0b8,0,1);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x88a7;
        uVar17 = 0x3a1;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar4 = (int *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_90,3,0);
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x88a9;
        uVar17 = 0x3a1;
        piVar15 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14 = (int *)PyList_New(2);
      piVar15 = DAT_0015cc98;
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x88ab;
        uVar17 = 0x3a1;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
      piVar3 = (int *)piVar14[3];
      piVar3[1] = (int)piVar4;
      *piVar3 = (int)piVar15;
      piVar4 = (int *)PyNumber_Add(piVar1,piVar14);
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x88b3;
        uVar17 = 0x3a1;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      piVar14 = (int *)PyTuple_New(1);
      if (piVar14 == (int *)0x0) {
        uVar16 = 34999;
        uVar17 = 0x3a1;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14[3] = (int)piVar4;
      piVar4 = (int *)PyDict_New();
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x88bc;
        uVar17 = 0x3a1;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar1 = (int *)PyList_New(1);
      uVar16 = DAT_0015d0b4;
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x88be;
        uVar17 = 0x3a1;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015d0b4);
      *(undefined4 *)piVar1[3] = uVar16;
      iVar2 = PyDict_SetItem(piVar4,DAT_0015e7b8/*=homing_axes*/,piVar1);
      if (iVar2 < 0) {
        piVar15 = (int *)0x0;
        uVar16 = 0x88c3;
        local_a4 = (int *)0x0;
        uVar17 = 0x3a1;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar12,piVar14,piVar4);
      if (iVar2 == 0) {
        uVar16 = 0x88c5;
        uVar17 = 0x3a1;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      FUN_00026bb0/*=Py_DECREF*/(piVar4);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x88d3;
        uVar17 = 0x3a3;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015e8e8/*=_handle_homing_move_end try reprobe:{} prozs:{} avg:{:.3f...*/,DAT_0015dc74/*=format*/);
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x88d5;
        uVar17 = 0x3a3;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar12 = (int *)PyList_New(0);
      if (piVar12 == (int *)0x0) {
        uVar16 = 0x88d7;
        uVar17 = 0x3a3;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00027a8c/*=Py_INCREF*/(local_88);
      for (iVar2 = 0; iVar2 < local_88[2]; iVar2 = iVar2 + 1) {
        piVar15 = *(int **)(local_88[3] + iVar2 * 4);
        FUN_00027a8c/*=Py_INCREF*/(piVar15);
        FUN_00027104/*=Py_XDECREF*/(local_84);
        local_a4 = (int *)PyTuple_New(2);
        local_84 = piVar15;
        if (local_a4 == (int *)0x0) {
          uVar17 = 0x3a3;
          uVar16 = 0x88e4;
          piVar15 = (int *)0x0;
          piVar4 = (int *)0x0;
          piVar3 = local_88;
          goto LAB_000935b8;
        }
        FUN_00027a8c/*=Py_INCREF*/(piVar15);
        iVar7 = DAT_0015dbb0;
        local_a4[3] = (int)piVar15;
        FUN_00027a8c/*=Py_INCREF*/(iVar7);
        uVar16 = DAT_0015cc2c;
        local_a4[4] = iVar7;
        piVar15 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar16,local_a4,0);
        if (piVar15 == (int *)0x0) {
          uVar16 = 0x88ec;
          uVar17 = 0x3a3;
          piVar4 = (int *)0x0;
          piVar3 = local_88;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_a4);
        iVar7 = FUN_00027f04(piVar12,piVar15);
        if (iVar7 != 0) {
          uVar16 = 0x88ef;
          local_a4 = (int *)0x0;
          uVar17 = 0x3a3;
          piVar4 = (int *)0x0;
          piVar3 = local_88;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(piVar15);
      }
      FUN_00026bb0/*=Py_DECREF*/(local_88);
      piVar3 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cf5c/*=g28_retry_zthr*/);
      if (piVar3 == (int *)0x0) {
        uVar16 = 0x88f3;
        uVar17 = 0x3a3;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(piVar14[1],&PyMethod_Type);
      if (iVar2 == 0) {
        piVar15 = (int *)0x0;
        iVar2 = 0;
      }
      else {
        piVar15 = (int *)piVar14[3];
        if (piVar15 == (int *)0x0) {
          iVar2 = 0;
        }
        else {
          piVar4 = (int *)piVar14[2];
          FUN_00027a8c/*=Py_INCREF*/(piVar15);
          FUN_00027a8c/*=Py_INCREF*/(piVar4);
          iVar2 = 1;
          FUN_00026bb0/*=Py_DECREF*/(piVar14);
          piVar14 = piVar4;
        }
      }
      iVar13 = iVar2 + 5;
      iVar10 = piVar14[1];
      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(iVar10,&PyFunction_Type);
      if (iVar7 == 0) {
        iVar7 = FUN_00027688/*=Py_IS_TYPE*/(iVar10,&PyCFunction_Type);
        if (((iVar7 != 0) || (iVar7 = PyType_IsSubtype(iVar10,&PyCFunction_Type), iVar7 != 0)) &&
           ((*(uint *)(piVar14[2] + 8) & 0xffffff8d) == 0x80)) {
          local_3c[0] = local_80;
          local_3c[2] = local_98;
          local_3c[1] = piVar12;
          local_3c[3] = piVar3;
          local_2c = piVar5;
          piVar4 = (int *)FUN_000260b8(piVar14,local_3c + -iVar2,iVar13);
          if (piVar4 != (int *)0x0) goto LAB_00094aa8;
          uVar16 = 0x890e;
          uVar17 = 0x3a3;
          local_a4 = (int *)0x0;
          goto LAB_000935b8;
        }
        local_a4 = (int *)PyTuple_New(iVar13);
        if (local_a4 == (int *)0x0) {
          uVar16 = 0x8916;
          uVar17 = 0x3a3;
          piVar4 = (int *)0x0;
          goto LAB_000935b8;
        }
        if (piVar15 != (int *)0x0) {
          local_a4[3] = (int)piVar15;
        }
        FUN_00027a8c/*=Py_INCREF*/(local_80);
        local_a4[iVar2 + 4] = (int)piVar12;
        local_a4[iVar2 + 3] = (int)local_80;
        FUN_00027a8c/*=Py_INCREF*/(local_98);
        local_a4[iVar2 + 6] = (int)piVar3;
        local_a4[iVar2 + 5] = (int)local_98;
        FUN_00027a8c/*=Py_INCREF*/(piVar5);
        local_a4[iVar2 + 7] = (int)piVar5;
        piVar4 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar14,local_a4,0);
        if (piVar4 == (int *)0x0) {
          uVar16 = 0x892a;
          uVar17 = 0x3a3;
          piVar15 = (int *)0x0;
          piVar12 = (int *)0x0;
          piVar3 = (int *)0x0;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_a4);
      }
      else {
        local_3c[0] = local_80;
        local_3c[2] = local_98;
        local_3c[1] = piVar12;
        local_3c[3] = piVar3;
        local_2c = piVar5;
        piVar4 = (int *)FUN_0002e684(piVar14,local_3c + -iVar2,iVar13);
        if (piVar4 == (int *)0x0) {
          uVar16 = 0x8904;
          uVar17 = 0x3a3;
          local_a4 = (int *)0x0;
          goto LAB_000935b8;
        }
LAB_00094aa8:
        FUN_00027104/*=Py_XDECREF*/(piVar15);
        FUN_00026bb0/*=Py_DECREF*/(piVar12);
        FUN_00026bb0/*=Py_DECREF*/(piVar3);
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      piVar14 = (int *)PyTuple_New(2);
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x892f;
        uVar17 = 0x3a3;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015d0a4/*=DEBUG*/);
      iVar2 = DAT_0015d0a4/*=DEBUG*/;
      piVar14[4] = (int)piVar4;
      piVar14[3] = iVar2;
      piVar4 = (int *)PyDict_New();
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x8937;
        uVar17 = 0x3a3;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      iVar2 = PyDict_SetItem(piVar4,DAT_0015d6a8/*=force*/,&_Py_TrueStruct);
      if (iVar2 < 0) {
        piVar15 = (int *)0x0;
        uVar16 = 0x8939;
        local_a4 = (int *)0x0;
        uVar17 = 0x3a3;
        piVar12 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar1,piVar14,piVar4);
      if (iVar2 == 0) {
        uVar16 = 0x893a;
        uVar17 = 0x3a3;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      FUN_00026bb0/*=Py_DECREF*/(piVar4);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_9c);
      if (iVar2 < 0) {
        piVar15 = (int *)0x0;
        uVar16 = 0x8948;
        local_a4 = (int *)0x0;
        uVar17 = 0x3a4;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar1 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar6 = local_98;
      piVar18 = local_9c;
      local_70 = local_8c;
      if (iVar2 != 0) {
        local_a4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
        if (local_a4 == (int *)0x0) {
          uVar16 = 0x8952;
          uVar17 = 0x3a5;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar4 = (int *)0x0;
          piVar12 = (int *)0x0;
          piVar14 = (int *)0x0;
          piVar3 = (int *)0x0;
        }
        else {
          piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_a4,DAT_0015e7b4/*=set_position*/);
          if (piVar4 == (int *)0x0) {
            uVar16 = 0x8954;
            uVar17 = 0x3a5;
            piVar1 = (int *)0x0;
            piVar15 = (int *)0x0;
            piVar12 = (int *)0x0;
            piVar14 = (int *)0x0;
            piVar3 = (int *)0x0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(local_a4);
            local_a4 = (int *)FUN_0002a7b4(local_90,0,2,0,0,&DAT_0015d0b8,0,1);
            if (local_a4 == (int *)0x0) {
              uVar16 = 0x8957;
              uVar17 = 0x3a5;
              piVar1 = (int *)0x0;
              piVar15 = (int *)0x0;
              piVar12 = (int *)0x0;
              piVar14 = (int *)0x0;
              piVar3 = (int *)0x0;
            }
            else {
              piVar14 = (int *)FUN_0002d7f8(local_88,0xffffffff,1);
              if (piVar14 == (int *)0x0) {
                piVar15 = (int *)0x0;
                uVar16 = 0x8959;
                piVar12 = (int *)0x0;
                piVar1 = (int *)0x0;
                uVar17 = 0x3a5;
                piVar3 = (int *)0x0;
              }
              else {
                piVar1 = (int *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_90,3,0);
                if (piVar1 == (int *)0x0) {
                  uVar16 = 0x895b;
                  uVar17 = 0x3a5;
                  piVar15 = (int *)0x0;
                  piVar12 = (int *)0x0;
                  piVar3 = (int *)0x0;
                }
                else {
                  piVar3 = (int *)PyList_New(2);
                  if (piVar3 == (int *)0x0) {
                    uVar16 = 0x895d;
                    uVar17 = 0x3a5;
                    piVar15 = (int *)0x0;
                    piVar12 = (int *)0x0;
                  }
                  else {
                    piVar15 = (int *)piVar3[3];
                    piVar15[1] = (int)piVar1;
                    *piVar15 = (int)piVar14;
                    piVar1 = (int *)PyNumber_Add(local_a4,piVar3);
                    if (piVar1 == (int *)0x0) {
                      uVar16 = 0x8965;
                      uVar17 = 0x3a5;
                      piVar15 = (int *)0x0;
                      piVar12 = (int *)0x0;
                      piVar14 = (int *)0x0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(local_a4);
                      FUN_00026bb0/*=Py_DECREF*/(piVar3);
                      piVar3 = (int *)PyTuple_New(1);
                      if (piVar3 == (int *)0x0) {
                        uVar16 = 0x8969;
                        uVar17 = 0x3a5;
                        piVar15 = (int *)0x0;
                        piVar12 = (int *)0x0;
                        piVar14 = (int *)0x0;
                        local_a4 = (int *)0x0;
                      }
                      else {
                        piVar3[3] = (int)piVar1;
                        piVar1 = (int *)PyDict_New();
                        if (piVar1 == (int *)0x0) {
                          uVar16 = 0x896e;
                          uVar17 = 0x3a5;
                          piVar15 = (int *)0x0;
                          piVar12 = (int *)0x0;
                          piVar14 = (int *)0x0;
                          local_a4 = (int *)0x0;
                        }
                        else {
                          local_a4 = (int *)PyList_New(1);
                          uVar16 = DAT_0015d0b4;
                          if (local_a4 == (int *)0x0) {
                            uVar16 = 0x8970;
                            uVar17 = 0x3a5;
                            piVar15 = (int *)0x0;
                            piVar12 = (int *)0x0;
                            piVar14 = (int *)0x0;
                          }
                          else {
                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015d0b4);
                            *(undefined4 *)local_a4[3] = uVar16;
                            iVar2 = PyDict_SetItem(piVar1,DAT_0015e7b8/*=homing_axes*/,local_a4);
                            if (iVar2 < 0) {
                              piVar15 = (int *)0x0;
                              uVar16 = 0x8975;
                              uVar17 = 0x3a5;
                              piVar12 = (int *)0x0;
                              piVar14 = (int *)0x0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(local_a4);
                              iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar4,piVar3,piVar1);
                              if (iVar2 != 0) {
                                FUN_00026bb0/*=Py_DECREF*/(piVar4);
                                FUN_00026bb0/*=Py_DECREF*/(piVar3);
                                FUN_00026bb0/*=Py_DECREF*/(piVar1);
                                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                local_58 = local_80;
                                goto LAB_00093e34;
                              }
                              uVar16 = 0x8977;
                              uVar17 = 0x3a5;
                              piVar15 = (int *)0x0;
                              piVar12 = (int *)0x0;
                              piVar14 = (int *)0x0;
                              local_a4 = (int *)0x0;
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
        goto LAB_000935b8;
      }
      piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x8998;
        uVar17 = 0x3a9;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar3 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar1,DAT_0015e8ec/*=manual_move*/);
      if (piVar3 == (int *)0x0) {
        uVar16 = 0x899a;
        uVar17 = 0x3a9;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      piVar1 = (int *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_90,0,0);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x899d;
        uVar17 = 0x3a9;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar4 = (int *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_90,1,0);
      if (piVar4 == (int *)0x0) {
        piVar15 = (int *)0x0;
        uVar16 = 0x899f;
        local_a4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        uVar17 = 0x3a9;
        goto LAB_000935b8;
      }
      piVar14 = (int *)PyList_New(2);
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x89a1;
        uVar17 = 0x3a9;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar15 = (int *)piVar14[3];
      *piVar15 = (int)piVar1;
      piVar15[1] = (int)piVar4;
      piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e4d0/*=g2x_ahig*/);
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x89a9;
        uVar17 = 0x3a9;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar1 = (int *)PyList_New(1);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x89ab;
        uVar17 = 0x3a9;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      *(int **)piVar1[3] = piVar4;
      piVar4 = (int *)PyNumber_Add(piVar14,piVar1);
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x89b0;
        uVar17 = 0x3a9;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      piVar1 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
      if (piVar1 == (int *)0x0) {
        uVar16 = 0x89b4;
        uVar17 = 0x3a9;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar1,DAT_0015e4a0/*=lift_speed*/);
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x89b6;
        uVar17 = 0x3a9;
        piVar15 = (int *)0x0;
        piVar12 = (int *)0x0;
        local_a4 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar1);
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(piVar3[1],&PyMethod_Type);
      piVar15 = piVar3;
      if (iVar2 == 0) {
        piVar1 = (int *)0x0;
        iVar2 = 0;
      }
      else {
        piVar1 = (int *)piVar3[3];
        if (piVar1 == (int *)0x0) {
          iVar2 = 0;
        }
        else {
          piVar15 = (int *)piVar3[2];
          FUN_00027a8c/*=Py_INCREF*/(piVar1);
          FUN_00027a8c/*=Py_INCREF*/(piVar15);
          iVar2 = 1;
          FUN_00026bb0/*=Py_DECREF*/(piVar3);
        }
      }
      iVar13 = piVar15[1];
      iVar10 = iVar2 + 2;
      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(iVar13,&PyFunction_Type);
      piVar3 = piVar15;
      if (iVar7 == 0) {
        iVar7 = FUN_00027688/*=Py_IS_TYPE*/(iVar13,&PyCFunction_Type);
        if (((iVar7 != 0) || (iVar7 = PyType_IsSubtype(iVar13,&PyCFunction_Type), iVar7 != 0)) &&
           ((*(uint *)(piVar15[2] + 8) & 0xffffff8d) == 0x80)) {
          local_3c[0] = piVar4;
          local_3c[1] = piVar14;
          iVar2 = FUN_000260b8(piVar15,local_3c + -iVar2,iVar10);
          if (iVar2 != 0) goto LAB_00094f98;
          uVar16 = 0x89d2;
          uVar17 = 0x3a9;
          piVar15 = (int *)0x0;
          piVar12 = (int *)0x0;
          local_a4 = (int *)0x0;
          goto LAB_000935b8;
        }
        piVar12 = (int *)PyTuple_New(iVar10);
        if (piVar12 == (int *)0x0) {
          uVar16 = 0x89da;
          uVar17 = 0x3a9;
          piVar15 = (int *)0x0;
          local_a4 = (int *)0x0;
          goto LAB_000935b8;
        }
        if (piVar1 != (int *)0x0) {
          piVar12[3] = (int)piVar1;
        }
        piVar12[iVar2 + 3] = (int)piVar4;
        piVar12[iVar2 + 4] = (int)piVar14;
        iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar15,piVar12,0);
        if (iVar2 == 0) {
          uVar16 = 0x89e5;
          uVar17 = 0x3a9;
          piVar1 = (int *)0x0;
          piVar15 = (int *)0x0;
          piVar4 = (int *)0x0;
          piVar14 = (int *)0x0;
          local_a4 = (int *)0x0;
          goto LAB_000935b8;
        }
        FUN_00026bb0/*=Py_DECREF*/(piVar12);
      }
      else {
        local_3c[0] = piVar4;
        local_3c[1] = piVar14;
        iVar2 = FUN_0002e684(piVar15,local_3c + -iVar2,iVar10);
        if (iVar2 == 0) {
          uVar16 = 0x89c8;
          uVar17 = 0x3a9;
          piVar15 = (int *)0x0;
          piVar12 = (int *)0x0;
          local_a4 = (int *)0x0;
          goto LAB_000935b8;
        }
LAB_00094f98:
        FUN_00027104/*=Py_XDECREF*/(piVar1);
        FUN_00026bb0/*=Py_DECREF*/(piVar4);
        FUN_00026bb0/*=Py_DECREF*/(piVar14);
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar15);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      local_a4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6c0/*=check_reise*/);
      if (local_a4 == (int *)0x0) {
        uVar16 = 0x89f4;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar3 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cf54/*=g28_retry_times*/);
      if (piVar3 == (int *)0x0) {
        uVar16 = 0x89f6;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar12 = (int *)0x0;
        piVar14 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar12 = (int *)FUN_0002a26c(piVar3,DAT_0015ccc4,1,0);
      if (piVar12 == (int *)0x0) {
        uVar16 = 0x89f8;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar14 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar3);
      piVar3 = (int *)PyObject_RichCompare(local_80,piVar12,5);
      if (piVar3 == (int *)0x0) {
        uVar16 = 0x89fb;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar14 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e8f4 &&
          *(int *)(DAT_0015da8c + 0x10) == DAT_0015e8f0) {
        if (DAT_0015e8f8 == (int *)0x0) {
          piVar12 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd6c/*=PR_ERR_CODE_G28_Z_DETECTION_TIMEOUT*/);
        }
        else {
          FUN_00027a8c/*=Py_INCREF*/();
          piVar12 = DAT_0015e8f8;
        }
      }
      else {
        piVar12 = (int *)FUN_000283f4(DAT_0015dd6c/*=PR_ERR_CODE_G28_Z_DETECTION_TIMEOUT*/,&DAT_0015e8f0,&DAT_0015e8f8);
      }
      if (piVar12 == (int *)0x0) {
        uVar16 = 0x89fd;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar14 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14 = (int *)PyTuple_New(3);
      if (piVar14 == (int *)0x0) {
        uVar16 = 0x89ff;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar14[3] = (int)piVar3;
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015e7d4/*=G28_RETRY_TIMEOUT*/);
      iVar2 = DAT_0015e7d4/*=G28_RETRY_TIMEOUT*/;
      piVar14[5] = (int)piVar12;
      piVar14[4] = iVar2;
      piVar12 = (int *)PyDict_New();
      if (piVar12 == (int *)0x0) {
        uVar16 = 0x8a0a;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015e8fc/*=G28 retry out of:{} times still error!!*/,DAT_0015dc74/*=format*/);
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x8a0c;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cf54/*=g28_retry_times*/);
      if (iVar2 == 0) {
        uVar16 = 0x8a0e;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(piVar4[1],&PyMethod_Type);
      if ((iVar7 == 0) || (iVar7 = piVar4[3], iVar7 == 0)) {
        iVar7 = 0;
        piVar3 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(piVar4,iVar2);
      }
      else {
        piVar1 = (int *)piVar4[2];
        FUN_00027a8c/*=Py_INCREF*/(iVar7);
        FUN_00027a8c/*=Py_INCREF*/(piVar1);
        FUN_00026bb0/*=Py_DECREF*/(piVar4);
        piVar3 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(piVar1,iVar7,iVar2);
        piVar4 = piVar1;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar7);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      if (piVar3 == (int *)0x0) {
        uVar16 = 0x8a1d;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar4);
      piVar4 = (int *)PyList_New(1);
      if (piVar4 == (int *)0x0) {
        uVar16 = 0x8a20;
        uVar17 = 0x3aa;
        piVar1 = (int *)0x0;
        piVar15 = (int *)0x0;
        goto LAB_000935b8;
      }
      *(int **)piVar4[3] = piVar3;
      iVar2 = PyDict_SetItem(piVar12,DAT_0015d44c/*=vals*/,piVar4);
      if (iVar2 < 0) {
        uVar16 = 0x8a25;
        uVar17 = 0x3aa;
        piVar15 = (int *)0x0;
        piVar1 = (int *)0x0;
        piVar3 = (int *)0x0;
        goto LAB_000935b8;
      }
      FUN_00026bb0/*=Py_DECREF*/(piVar4);
      iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_a4,piVar14,piVar12);
      if (iVar2 == 0) goto LAB_00096b38;
      FUN_00026bb0/*=Py_DECREF*/(local_a4);
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
      FUN_00026bb0/*=Py_DECREF*/(piVar12);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      local_58 = local_80;
      goto LAB_00093818;
    }
    iVar2 = PyErr_Occurred();
    if (iVar2 == 0) goto LAB_00093e34;
    iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
    if (iVar2 == 0) {
      local_8c = local_70;
      uVar16 = 0x8751;
      local_80 = local_58;
      uVar17 = 0x397;
      piVar1 = (int *)0x0;
      piVar15 = (int *)0x0;
      piVar4 = (int *)0x0;
      piVar12 = (int *)0x0;
      piVar14 = (int *)0x0;
      local_a4 = (int *)0x0;
      piVar3 = (int *)0x0;
      goto LAB_000935b8;
    }
    PyErr_Clear();
  }
LAB_00093e34:
  FUN_00026bb0/*=Py_DECREF*/(local_a0);
  local_8c = local_70;
  local_80 = local_58;
  local_9c = piVar18;
  local_98 = piVar6;
  goto LAB_00093e54;
LAB_00096b38:
  uVar16 = 0x8a27;
  uVar17 = 0x3aa;
  piVar1 = (int *)0x0;
  piVar15 = (int *)0x0;
  piVar4 = (int *)0x0;
  piVar3 = (int *)0x0;
LAB_000935b8:
  puVar8 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(piVar1);
  FUN_00027104/*=Py_XDECREF*/(piVar3);
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  FUN_00027104/*=Py_XDECREF*/(piVar4);
  FUN_00027104/*=Py_XDECREF*/(piVar14);
  FUN_00027104/*=Py_XDECREF*/(piVar12);
  FUN_00027104/*=Py_XDECREF*/(local_a4);
  FUN_00027104/*=Py_XDECREF*/(piVar15);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_homing_move_end",uVar16,
               uVar17,"klippy/extras/prtouch_v3_wrapper.py");
LAB_00093e70:
  FUN_00027104/*=Py_XDECREF*/(local_90);
  FUN_00027104/*=Py_XDECREF*/(local_78);
  FUN_00027104/*=Py_XDECREF*/(local_94);
  FUN_00027104/*=Py_XDECREF*/(local_74);
  FUN_00027104/*=Py_XDECREF*/(local_88);
  FUN_00027104/*=Py_XDECREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(local_80);
  FUN_00027104/*=Py_XDECREF*/(local_8c);
  FUN_00027104/*=Py_XDECREF*/(local_98);
  FUN_00027104/*=Py_XDECREF*/(local_9c);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  return puVar8;
}

