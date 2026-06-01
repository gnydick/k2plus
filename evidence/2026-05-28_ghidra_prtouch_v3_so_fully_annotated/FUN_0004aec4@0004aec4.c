/* FUN_0004aec4 @ 0004aec4 */

undefined * FUN_0004aec4(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  int iVar9;
  int *piVar10;
  int *piVar11;
  undefined4 extraout_r2;
  code *pcVar12;
  int iVar13;
  int *piVar14;
  int *piVar15;
  int *piVar16;
  undefined *puVar17;
  int *piVar18;
  int iVar19;
  undefined4 uVar20;
  int *piVar21;
  undefined4 uVar22;
  int iVar23;
  int *piVar24;
  undefined4 uVar25;
  int *piVar26;
  int local_f4;
  int *local_f0;
  int local_ec;
  int *local_e8;
  int *local_e4;
  int *local_e0;
  int *local_dc;
  int *local_d8;
  int *local_d4;
  int *local_d0;
  int *local_cc;
  int *local_c8;
  int *local_c4;
  int *local_c0;
  int *local_bc;
  int *local_b8;
  int *local_b4;
  int *local_b0;
  int local_ac;
  int *local_a8;
  int *local_a4;
  int *local_a0;
  int local_98;
  int local_90;
  code *local_8c;
  code *local_88;
  code *local_80;
  code *local_7c;
  code *local_78;
  int *local_6c;
  int *local_68;
  int *local_54;
  int *local_50;
  int *local_4c;
  int *local_48;
  int local_44;
  undefined4 local_40;
  int local_3c;
  int *local_38;
  int *local_34;
  int local_30;
  int *local_2c;
  
  iVar13 = 0;
  local_54 = (int *)0x0;
  local_50 = (int *)0x0;
  local_4c = (int *)0x0;
  local_48 = (int *)0x0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = (int *)0x0;
  local_54 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
  if (local_54 == (int *)0x0) {
    uVar25 = 0x82e;
    uVar22 = 0x12845;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f4 = 0;
    local_f0 = (int *)0x0;
    local_ec = 0;
    local_e8 = (int *)0x0;
    local_e4 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    goto LAB_0004c994;
  }
  local_50 = (int *)PyDict_New();
  if (local_50 == (int *)0x0) {
    uVar25 = 0x82e;
    uVar22 = 0x12847;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f4 = 0;
    local_f0 = (int *)0x0;
    local_ec = 0;
    local_e8 = (int *)0x0;
    local_e4 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    goto LAB_0004c994;
  }
  iVar3 = PyDict_SetItem(local_50,DAT_0015d13c/*=default*/,DAT_0015ccc4);
  if (iVar3 < 0) {
    uVar22 = 0x12849;
    uVar25 = 0x82e;
    local_cc = (int *)0x0;
    piVar4 = (int *)0x0;
    local_b8 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_a8 = (int *)0x0;
    piVar6 = (int *)0x0;
    local_b0 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_dc = (int *)0x0;
    local_e0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_98 = 0;
    local_d8 = (int *)0x0;
    local_ec = 0;
    local_e4 = (int *)0x0;
    local_f4 = 0;
    goto LAB_0004c994;
  }
  local_f4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_54,DAT_0015d168,local_50);
  if (local_f4 == 0) {
    uVar25 = 0x82e;
    uVar22 = 0x1284a;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_ec = 0;
    local_e8 = (int *)0x0;
    local_e4 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = (int *)0x0;
  piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
  if (piVar4 == (int *)0x0) {
    uVar25 = 0x82f;
    uVar22 = 0x12858;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_ec = 0;
    local_e8 = (int *)0x0;
    local_e4 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    goto LAB_0004c994;
  }
  local_50 = (int *)PyDict_New();
  if (local_50 == (int *)0x0) {
    uVar25 = 0x82f;
    uVar22 = 0x1285a;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_ec = 0;
    local_e8 = (int *)0x0;
    local_e4 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    goto LAB_0004c994;
  }
  iVar3 = PyDict_SetItem(local_50,DAT_0015d13c/*=default*/,DAT_0015dbec);
  if (iVar3 < 0) {
    uVar22 = 0x1285c;
    uVar25 = 0x82f;
    local_cc = (int *)0x0;
    piVar26 = (int *)0x0;
    local_b8 = (int *)0x0;
    piVar6 = (int *)0x0;
    local_a8 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_dc = (int *)0x0;
    local_e0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_98 = 0;
    local_d8 = (int *)0x0;
    local_ec = 0;
    local_e4 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_e4 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar4,DAT_0015d2f8,local_50);
  if (local_e4 == (int *)0x0) {
    uVar25 = 0x82f;
    uVar22 = 0x1285d;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_ec = 0;
    local_e8 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    local_54 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_54 = local_e4;
  FUN_00026bb0/*=Py_DECREF*/(piVar4);
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  piVar16 = local_54;
  local_50 = (int *)0x0;
  local_e4 = local_54;
  local_54 = (int *)0x0;
  local_54 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
  if (local_54 == (int *)0x0) {
    uVar25 = 0x830;
    uVar22 = 0x1286b;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_ec = 0;
    local_e8 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    goto LAB_0004c994;
  }
  local_50 = (int *)PyDict_New();
  if (local_50 == (int *)0x0) {
    uVar22 = 0x1286d;
    iVar13 = 0;
    local_cc = (int *)0x0;
    piVar4 = (int *)0x0;
    local_b8 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_a8 = (int *)0x0;
    piVar6 = (int *)0x0;
    local_b0 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_b4 = (int *)0x0;
    uVar25 = 0x830;
    local_c0 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_dc = (int *)0x0;
    local_e0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_98 = 0;
    local_d8 = (int *)0x0;
    local_ec = 0;
    goto LAB_0004c994;
  }
  iVar3 = PyDict_SetItem(local_50,DAT_0015d13c/*=default*/,DAT_0015cec8);
  if (iVar3 < 0) {
    uVar22 = 0x1286f;
    iVar13 = 0;
    local_cc = (int *)0x0;
    uVar25 = 0x830;
    local_b8 = (int *)0x0;
    piVar4 = (int *)0x0;
    local_a8 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_b0 = (int *)0x0;
    piVar6 = (int *)0x0;
    local_b4 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_dc = (int *)0x0;
    local_e0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_98 = 0;
    local_d8 = (int *)0x0;
    local_ec = 0;
    goto LAB_0004c994;
  }
  local_ec = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_54,DAT_0015d300,local_50);
  if (local_ec == 0) {
    uVar25 = 0x830;
    uVar22 = 0x12870;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = (int *)0x0;
  piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
  if (piVar4 == (int *)0x0) {
    uVar25 = 0x831;
    uVar22 = 0x1287e;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    goto LAB_0004c994;
  }
  local_50 = (int *)PyDict_New();
  if (local_50 == (int *)0x0) {
    uVar25 = 0x831;
    uVar22 = 0x12880;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    goto LAB_0004c994;
  }
  iVar3 = PyDict_SetItem(local_50,DAT_0015d13c/*=default*/,DAT_0015ccc4);
  if (iVar3 < 0) {
    uVar22 = 0x12882;
    uVar25 = 0x831;
    local_cc = (int *)0x0;
    piVar26 = (int *)0x0;
    local_b8 = (int *)0x0;
    piVar6 = (int *)0x0;
    local_a8 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_dc = (int *)0x0;
    local_e0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c8 = (int *)0x0;
    local_d4 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_98 = 0;
    local_d8 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_d8 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(piVar4,DAT_0015d308,local_50);
  if (local_d8 == (int *)0x0) {
    uVar25 = 0x831;
    uVar22 = 0x12883;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_98 = 0;
    local_54 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_54 = local_d8;
  FUN_00026bb0/*=Py_DECREF*/(piVar4);
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  piVar1 = local_54;
  local_d8 = local_54;
  local_50 = (int *)0x0;
  local_54 = (int *)0x0;
  FUN_00027a8c/*=Py_INCREF*/(DAT_0015e204/*=/mnt/UDISK/creality/userdata/bed_mesh_cal_loop*/);
  iVar3 = DAT_0015e204/*=/mnt/UDISK/creality/userdata/bed_mesh_cal_loop*/;
  local_98 = DAT_0015e204/*=/mnt/UDISK/creality/userdata/bed_mesh_cal_loop*/;
  local_e8 = (int *)PyList_New(0);
  local_54 = local_e8;
  if (local_e8 == (int *)0x0) {
    uVar25 = 0x833;
    uVar22 = 0x1289b;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_d4 = (int *)PyList_New(0);
  local_50 = local_d4;
  if (local_d4 == (int *)0x0) {
    uVar25 = 0x833;
    uVar22 = 0x1289d;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    piVar5 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  piVar5 = (int *)PyList_New(0);
  piVar2 = local_54;
  if (piVar5 == (int *)0x0) {
    uVar25 = 0x833;
    uVar22 = 0x1289f;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e8 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d4 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_e8 = local_54;
  local_54 = (int *)0x0;
  local_d4 = local_50;
  local_50 = (int *)0x0;
  local_50 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  puVar17 = DAT_0015e208/*=M104 S%f*/;
  if (local_50 == (int *)0x0) {
    uVar22 = 0x128af;
    iVar13 = 0;
    local_cc = (int *)0x0;
    piVar4 = (int *)0x0;
    local_b8 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_a8 = (int *)0x0;
    uVar25 = 0x835;
    local_b0 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_d0 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_dc = (int *)0x0;
    local_e0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c8 = (int *)0x0;
    piVar6 = (int *)0x0;
    goto LAB_0004c994;
  }
  if (DAT_0015e208/*=M104 S%f*/ == &_Py_NoneStruct) {
LAB_0004c470:
    local_54 = (int *)PyNumber_Remainder(puVar17,piVar16);
  }
  else {
    iVar19 = piVar16[1];
    iVar13 = FUN_00029378(*(undefined4 *)(iVar19 + 0x54),0x10000000);
    if ((iVar13 != 0) && (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyUnicode_Type), iVar13 == 0))
    goto LAB_0004c470;
    local_54 = (int *)PyUnicode_Format(puVar17,piVar16);
  }
  piVar6 = local_50;
  if (local_54 == (int *)0x0) {
    uVar25 = 0x835;
    uVar22 = 0x128b1;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_54 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_4c = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_50[1],&PyMethod_Type);
  if ((iVar13 != 0) && (local_4c = (int *)piVar6[3], local_4c != (int *)0x0)) {
    piVar4 = (int *)piVar6[2];
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(piVar4);
    piVar6 = local_50;
    local_50 = piVar4;
    FUN_00026bb0/*=Py_DECREF*/(piVar6);
  }
  if (local_4c == (int *)0x0) {
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,local_54);
  }
  else {
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
  }
  FUN_00027104/*=Py_XDECREF*/(local_4c);
  local_4c = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (int *)0x0;
  if (iVar13 == 0) {
    uVar25 = 0x835;
    uVar22 = 0x128c0;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  local_50 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  puVar17 = DAT_0015e20c/*=M140 S%f*/;
  if (local_50 == (int *)0x0) {
    uVar25 = 0x836;
    uVar22 = 0x128cc;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  if (DAT_0015e20c/*=M140 S%f*/ == &_Py_NoneStruct) {
LAB_0004c48c:
    local_54 = (int *)PyNumber_Remainder(puVar17,local_ec);
  }
  else {
    iVar19 = *(int *)(local_ec + 4);
    iVar13 = FUN_00029378(*(undefined4 *)(iVar19 + 0x54),0x10000000);
    if ((iVar13 != 0) && (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyUnicode_Type), iVar13 == 0))
    goto LAB_0004c48c;
    local_54 = (int *)PyUnicode_Format(puVar17,local_ec);
  }
  piVar6 = local_50;
  if (local_54 == (int *)0x0) {
    uVar25 = 0x836;
    uVar22 = 0x128ce;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_54 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_4c = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_50[1],&PyMethod_Type);
  if ((iVar13 != 0) && (local_4c = (int *)piVar6[3], local_4c != (int *)0x0)) {
    piVar4 = (int *)piVar6[2];
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(piVar4);
    piVar6 = local_50;
    local_50 = piVar4;
    FUN_00026bb0/*=Py_DECREF*/(piVar6);
  }
  if (local_4c == (int *)0x0) {
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,local_54);
  }
  else {
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
  }
  FUN_00027104/*=Py_XDECREF*/(local_4c);
  local_4c = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (int *)0x0;
  if (iVar13 == 0) {
    uVar25 = 0x836;
    uVar22 = 0x128dd;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  piVar6 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  local_50 = piVar6;
  if (piVar6 == (int *)0x0) {
    uVar25 = 0x837;
    uVar22 = 0x128e9;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_54 = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar6[1],&PyMethod_Type);
  if ((iVar13 != 0) && (local_54 = (int *)piVar6[3], local_54 != (int *)0x0)) {
    piVar4 = (int *)piVar6[2];
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(piVar4);
    piVar6 = local_50;
    local_50 = piVar4;
    FUN_00026bb0/*=Py_DECREF*/(piVar6);
  }
  if (local_54 == (int *)0x0) {
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,DAT_0015e210/*=G28 Z*/);
  }
  else {
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
  }
  FUN_00027104/*=Py_XDECREF*/(local_54);
  local_54 = (int *)0x0;
  if (iVar13 == 0) {
    uVar25 = 0x837;
    uVar22 = 0x128f7;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  piVar6 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  local_50 = piVar6;
  if (piVar6 == (int *)0x0) {
    uVar25 = 0x838;
    uVar22 = 0x12903;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_54 = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar6[1],&PyMethod_Type);
  if ((iVar13 != 0) && (local_54 = (int *)piVar6[3], local_54 != (int *)0x0)) {
    piVar4 = (int *)piVar6[2];
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(piVar4);
    piVar6 = local_50;
    local_50 = piVar4;
    FUN_00026bb0/*=Py_DECREF*/(piVar6);
  }
  if (local_54 == (int *)0x0) {
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,DAT_0015e214/*=BED_MESH_CLEAR*/);
  }
  else {
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
  }
  FUN_00027104/*=Py_XDECREF*/(local_54);
  local_54 = (int *)0x0;
  if (iVar13 == 0) {
    uVar25 = 0x838;
    uVar22 = 0x12911;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  local_50 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  puVar17 = DAT_0015e218/*=M109 S%f*/;
  if (local_50 == (int *)0x0) {
    uVar25 = 0x839;
    uVar22 = 0x1291d;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  if (DAT_0015e218/*=M109 S%f*/ == &_Py_NoneStruct) {
LAB_0004c4c0:
    local_54 = (int *)PyNumber_Remainder(puVar17,piVar16);
  }
  else {
    iVar19 = piVar16[1];
    iVar13 = FUN_00029378(*(undefined4 *)(iVar19 + 0x54),0x10000000);
    if ((iVar13 != 0) && (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyUnicode_Type), iVar13 == 0))
    goto LAB_0004c4c0;
    local_54 = (int *)PyUnicode_Format(puVar17,piVar16);
  }
  piVar6 = local_50;
  if (local_54 == (int *)0x0) {
    uVar25 = 0x839;
    uVar22 = 0x1291f;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_54 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_4c = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_50[1],&PyMethod_Type);
  if ((iVar13 != 0) && (local_4c = (int *)piVar6[3], local_4c != (int *)0x0)) {
    piVar4 = (int *)piVar6[2];
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(piVar4);
    piVar6 = local_50;
    local_50 = piVar4;
    FUN_00026bb0/*=Py_DECREF*/(piVar6);
  }
  if (local_4c == (int *)0x0) {
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,local_54);
  }
  else {
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
  }
  FUN_00027104/*=Py_XDECREF*/(local_4c);
  local_4c = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (int *)0x0;
  if (iVar13 == 0) {
    uVar25 = 0x839;
    uVar22 = 0x1292e;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  local_50 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  puVar17 = DAT_0015e21c/*=M190 S%f*/;
  if (local_50 == (int *)0x0) {
    uVar25 = 0x83a;
    uVar22 = 0x1293a;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    goto LAB_0004c994;
  }
  if (DAT_0015e21c/*=M190 S%f*/ == &_Py_NoneStruct) {
LAB_0004c4dc:
    local_54 = (int *)PyNumber_Remainder(puVar17,local_ec);
  }
  else {
    iVar19 = *(int *)(local_ec + 4);
    iVar13 = FUN_00029378(*(undefined4 *)(iVar19 + 0x54),0x10000000);
    if ((iVar13 != 0) && (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyUnicode_Type), iVar13 == 0))
    goto LAB_0004c4dc;
    local_54 = (int *)PyUnicode_Format(puVar17,local_ec);
  }
  piVar6 = local_50;
  if (local_54 == (int *)0x0) {
    uVar25 = 0x83a;
    uVar22 = 0x1293c;
    iVar13 = 0;
    piVar6 = (int *)0x0;
    piVar4 = (int *)0x0;
    piVar26 = (int *)0x0;
    local_f0 = (int *)0x0;
    local_e0 = (int *)0x0;
    local_dc = (int *)0x0;
    local_d0 = (int *)0x0;
    local_cc = (int *)0x0;
    local_c8 = (int *)0x0;
    local_c4 = (int *)0x0;
    local_c0 = (int *)0x0;
    local_bc = (int *)0x0;
    local_b8 = (int *)0x0;
    local_b4 = (int *)0x0;
    local_b0 = (int *)0x0;
    local_a8 = (int *)0x0;
    local_a4 = (int *)0x0;
    local_a0 = (int *)0x0;
    local_54 = (int *)0x0;
  }
  else {
    local_4c = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_50[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_4c = (int *)piVar6[3], local_4c != (int *)0x0)) {
      piVar4 = (int *)piVar6[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar4);
      piVar6 = local_50;
      local_50 = piVar4;
      FUN_00026bb0/*=Py_DECREF*/(piVar6);
    }
    if (local_4c == (int *)0x0) {
      iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,local_54);
    }
    else {
      iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    local_4c = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_54);
    local_54 = (int *)0x0;
    if (iVar13 == 0) {
      uVar25 = 0x83a;
      uVar22 = 0x1294b;
      iVar13 = 0;
      piVar6 = (int *)0x0;
      piVar4 = (int *)0x0;
      piVar26 = (int *)0x0;
      local_f0 = (int *)0x0;
      local_e0 = (int *)0x0;
      local_dc = (int *)0x0;
      local_d0 = (int *)0x0;
      local_cc = (int *)0x0;
      local_c8 = (int *)0x0;
      local_c4 = (int *)0x0;
      local_c0 = (int *)0x0;
      local_bc = (int *)0x0;
      local_b8 = (int *)0x0;
      local_b4 = (int *)0x0;
      local_b0 = (int *)0x0;
      local_a8 = (int *)0x0;
      local_a4 = (int *)0x0;
      local_a0 = (int *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(local_50);
      local_50 = (int *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(iVar13);
      piVar6 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      local_50 = piVar6;
      if (piVar6 == (int *)0x0) {
        uVar25 = 0x83b;
        uVar22 = 0x12957;
        iVar13 = 0;
        piVar6 = (int *)0x0;
        piVar4 = (int *)0x0;
        piVar26 = (int *)0x0;
        local_f0 = (int *)0x0;
        local_e0 = (int *)0x0;
        local_dc = (int *)0x0;
        local_d0 = (int *)0x0;
        local_cc = (int *)0x0;
        local_c8 = (int *)0x0;
        local_c4 = (int *)0x0;
        local_c0 = (int *)0x0;
        local_bc = (int *)0x0;
        local_b8 = (int *)0x0;
        local_b4 = (int *)0x0;
        local_b0 = (int *)0x0;
        local_a8 = (int *)0x0;
        local_a4 = (int *)0x0;
        local_a0 = (int *)0x0;
      }
      else {
        local_54 = (int *)0x0;
        iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar6[1],&PyMethod_Type);
        if ((iVar13 != 0) && (local_54 = (int *)piVar6[3], local_54 != (int *)0x0)) {
          piVar4 = (int *)piVar6[2];
          FUN_00027a8c/*=Py_INCREF*/();
          FUN_00027a8c/*=Py_INCREF*/(piVar4);
          piVar6 = local_50;
          local_50 = piVar4;
          FUN_00026bb0/*=Py_DECREF*/(piVar6);
        }
        if (local_54 == (int *)0x0) {
          iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,DAT_0015d1c4/*=NOZZLE_CLEAR*/);
        }
        else {
          iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
        }
        FUN_00027104/*=Py_XDECREF*/(local_54);
        local_54 = (int *)0x0;
        if (iVar13 == 0) {
          uVar25 = 0x83b;
          uVar22 = 0x12965;
          iVar13 = 0;
          piVar6 = (int *)0x0;
          piVar4 = (int *)0x0;
          piVar26 = (int *)0x0;
          local_f0 = (int *)0x0;
          local_e0 = (int *)0x0;
          local_dc = (int *)0x0;
          local_d0 = (int *)0x0;
          local_cc = (int *)0x0;
          local_c8 = (int *)0x0;
          local_c4 = (int *)0x0;
          local_c0 = (int *)0x0;
          local_bc = (int *)0x0;
          local_b8 = (int *)0x0;
          local_b4 = (int *)0x0;
          local_b0 = (int *)0x0;
          local_a8 = (int *)0x0;
          local_a4 = (int *)0x0;
          local_a0 = (int *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(local_50);
          local_50 = (int *)0x0;
          FUN_00026bb0/*=Py_DECREF*/(iVar13);
          piVar4 = (int *)FUN_0002a030(local_f4,DAT_0015ccc4,1,0);
          if (piVar4 == (int *)0x0) {
            uVar25 = 0x83d;
            uVar22 = 0x12971;
            iVar13 = 0;
            piVar6 = (int *)0x0;
            piVar26 = (int *)0x0;
            local_f0 = (int *)0x0;
            local_e0 = (int *)0x0;
            local_dc = (int *)0x0;
            local_d0 = (int *)0x0;
            local_cc = (int *)0x0;
            local_c8 = (int *)0x0;
            local_c4 = (int *)0x0;
            local_c0 = (int *)0x0;
            local_bc = (int *)0x0;
            local_b8 = (int *)0x0;
            local_b4 = (int *)0x0;
            local_b0 = (int *)0x0;
            local_a8 = (int *)0x0;
            local_a4 = (int *)0x0;
            local_a0 = (int *)0x0;
          }
          else {
            local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,piVar4);
            if (local_50 != (int *)0x0) {
              FUN_00026bb0/*=Py_DECREF*/(piVar4);
              piVar4 = local_50;
              iVar19 = local_50[1];
              iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyList_Type);
              if ((iVar13 == 0) && (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyTuple_Type), iVar13 == 0)) {
                piVar4 = (int *)PyObject_GetIter(piVar4);
                if (piVar4 == (int *)0x0) {
                  uVar25 = 0x83d;
                  uVar22 = 0x1297a;
                  iVar13 = 0;
                  piVar6 = (int *)0x0;
                  piVar26 = (int *)0x0;
                  local_f0 = (int *)0x0;
                  local_e0 = (int *)0x0;
                  local_dc = (int *)0x0;
                  local_d0 = (int *)0x0;
                  local_cc = (int *)0x0;
                  local_c8 = (int *)0x0;
                  local_c4 = (int *)0x0;
                  local_c0 = (int *)0x0;
                  local_bc = (int *)0x0;
                  local_b8 = (int *)0x0;
                  local_b4 = (int *)0x0;
                  local_b0 = (int *)0x0;
                  local_a8 = (int *)0x0;
                  local_a4 = (int *)0x0;
                  local_a0 = (int *)0x0;
                  goto LAB_0004c994;
                }
                local_80 = *(code **)(piVar4[1] + 0x70);
                if (local_80 == (code *)0x0) {
                  uVar25 = 0x83d;
                  uVar22 = 0x1297c;
                  iVar13 = 0;
                  piVar6 = (int *)0x0;
                  piVar26 = (int *)0x0;
                  local_f0 = (int *)0x0;
                  local_e0 = (int *)0x0;
                  local_dc = (int *)0x0;
                  local_d0 = (int *)0x0;
                  local_cc = (int *)0x0;
                  local_c8 = (int *)0x0;
                  local_c4 = (int *)0x0;
                  local_c0 = (int *)0x0;
                  local_bc = (int *)0x0;
                  local_b8 = (int *)0x0;
                  local_b4 = (int *)0x0;
                  local_b0 = (int *)0x0;
                  local_a8 = (int *)0x0;
                  local_a4 = (int *)0x0;
                  local_a0 = (int *)0x0;
                  goto LAB_0004c994;
                }
                local_90 = -1;
              }
              else {
                FUN_00027a8c/*=Py_INCREF*/(piVar4);
                local_90 = 0;
                local_80 = (code *)0x0;
              }
              FUN_00026bb0/*=Py_DECREF*/(local_50);
              local_50 = (int *)0x0;
              local_cc = (int *)0x0;
              local_b8 = (int *)0x0;
              local_a8 = (int *)0x0;
              local_b0 = (int *)0x0;
              local_b4 = (int *)0x0;
              local_c0 = (int *)0x0;
              local_d0 = (int *)0x0;
              local_f0 = (int *)0x0;
              local_a0 = (int *)0x0;
              local_a4 = (int *)0x0;
              local_dc = (int *)0x0;
              local_e0 = (int *)0x0;
              local_bc = (int *)0x0;
              local_c4 = (int *)0x0;
              local_c8 = (int *)0x0;
              piVar6 = (int *)0x0;
              piVar26 = (int *)0x0;
LAB_0004b980:
              piVar8 = local_d4;
              if (local_80 == (code *)0x0) {
                iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar4[1],&PyList_Type);
                if (iVar13 == 0) {
                  if (piVar4[2] <= local_90) goto LAB_0004c58c;
                  local_50 = (int *)piVar4[local_90 + 3];
                }
                else {
                  if (piVar4[2] <= local_90) goto LAB_0004c58c;
                  local_50 = *(int **)(piVar4[3] + local_90 * 4);
                }
                FUN_00027a8c/*=Py_INCREF*/();
                local_90 = local_90 + 1;
              }
              else {
                local_50 = (int *)(*local_80)(piVar4);
                if (local_50 == (int *)0x0) {
                  iVar13 = PyErr_Occurred();
                  if (iVar13 != 0) {
                    iVar13 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar13,PyExc_StopIteration);
                    if (iVar13 != 0) {
                      PyErr_Clear();
                      goto LAB_0004c58c;
                    }
                    uVar22 = 0x12998;
                    uVar25 = 0x83d;
                    iVar13 = 0;
                    goto LAB_0004c994;
                  }
LAB_0004c58c:
                  FUN_00026bb0/*=Py_DECREF*/(piVar4);
                  piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                  local_4c = piVar4;
                  if (piVar4 == (int *)0x0) {
                    uVar22 = 0x130da;
                    uVar25 = 0x87c;
                    iVar13 = 0;
                    piVar4 = (int *)0x0;
                    goto LAB_0004c994;
                  }
                  local_48 = (int *)0x0;
                  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar4[1],&PyMethod_Type);
                  if ((iVar13 != 0) && (local_48 = (int *)piVar4[3], local_48 != (int *)0x0)) {
                    piVar16 = (int *)piVar4[2];
                    FUN_00027a8c/*=Py_INCREF*/();
                    FUN_00027a8c/*=Py_INCREF*/(piVar16);
                    piVar4 = local_4c;
                    local_4c = piVar16;
                    FUN_00026bb0/*=Py_DECREF*/(piVar4);
                  }
                  if (local_48 == (int *)0x0) {
                    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_4c,DAT_0015e2bc/*=BOX_MOVE_TO_SAFE_POS*/);
                  }
                  else {
                    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                  }
                  FUN_00027104/*=Py_XDECREF*/(local_48);
                  local_48 = (int *)0x0;
                  if (iVar13 == 0) {
                    uVar22 = 0x130e8;
                    uVar25 = 0x87c;
                    iVar13 = 0;
                    piVar4 = (int *)0x0;
                    goto LAB_0004c994;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(local_4c);
                  local_4c = (int *)0x0;
                  FUN_00026bb0/*=Py_DECREF*/(iVar13);
                  piVar4 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                  local_4c = piVar4;
                  if (piVar4 == (int *)0x0) {
                    uVar22 = 0x130f4;
                    uVar25 = 0x87d;
                    iVar13 = 0;
                    piVar4 = (int *)0x0;
                    goto LAB_0004c994;
                  }
                  local_48 = (int *)0x0;
                  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar4[1],&PyMethod_Type);
                  if ((iVar13 != 0) && (local_48 = (int *)piVar4[3], local_48 != (int *)0x0)) {
                    piVar16 = (int *)piVar4[2];
                    FUN_00027a8c/*=Py_INCREF*/();
                    FUN_00027a8c/*=Py_INCREF*/(piVar16);
                    piVar4 = local_4c;
                    local_4c = piVar16;
                    FUN_00026bb0/*=Py_DECREF*/(piVar4);
                  }
                  if (local_48 == (int *)0x0) {
                    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_4c,DAT_0015e2c0/*=TURN_OFF_HEATERS*/);
                  }
                  else {
                    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                  }
                  FUN_00027104/*=Py_XDECREF*/(local_48);
                  local_48 = (int *)0x0;
                  if (iVar13 != 0) {
                    FUN_00026bb0/*=Py_DECREF*/(local_4c);
                    local_4c = (int *)0x0;
                    FUN_00026bb0/*=Py_DECREF*/(iVar13);
                    puVar17 = &_Py_NoneStruct;
                    FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                    goto LAB_0004c72c;
                  }
                  uVar22 = 0x13102;
                  uVar25 = 0x87d;
                  iVar13 = 0;
                  piVar4 = (int *)0x0;
                  goto LAB_0004c994;
                }
              }
              piVar15 = local_50;
              FUN_00027104/*=Py_XDECREF*/(piVar6);
              local_50 = (int *)0x0;
              piVar7 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
              piVar6 = piVar15;
              local_54 = piVar7;
              if (piVar7 == (int *)0x0) {
                uVar22 = 0x129a8;
                uVar25 = 0x83e;
                iVar13 = 0;
              }
              else {
                local_4c = (int *)0x0;
                iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar7[1],&PyMethod_Type);
                if ((iVar13 != 0) && (local_4c = (int *)piVar7[3], local_4c != (int *)0x0)) {
                  piVar14 = (int *)piVar7[2];
                  FUN_00027a8c/*=Py_INCREF*/();
                  FUN_00027a8c/*=Py_INCREF*/(piVar14);
                  piVar7 = local_54;
                  local_54 = piVar14;
                  FUN_00026bb0/*=Py_DECREF*/(piVar7);
                }
                if (local_4c == (int *)0x0) {
                  local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,DAT_0015e210/*=G28 Z*/);
                }
                else {
                  local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                }
                FUN_00027104/*=Py_XDECREF*/(local_4c);
                local_4c = (int *)0x0;
                if (local_50 == (int *)0x0) {
                  uVar22 = 0x129b6;
                  uVar25 = 0x83e;
                  iVar13 = 0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                  local_54 = (int *)0x0;
                  FUN_00026bb0/*=Py_DECREF*/(local_50);
                  local_50 = (int *)0x0;
                  piVar7 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                  local_54 = piVar7;
                  if (piVar7 == (int *)0x0) {
                    uVar22 = 0x129c2;
                    uVar25 = 0x83f;
                    iVar13 = 0;
                  }
                  else {
                    local_4c = (int *)0x0;
                    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar7[1],&PyMethod_Type);
                    if ((iVar13 != 0) && (local_4c = (int *)piVar7[3], local_4c != (int *)0x0)) {
                      piVar14 = (int *)piVar7[2];
                      FUN_00027a8c/*=Py_INCREF*/();
                      FUN_00027a8c/*=Py_INCREF*/(piVar14);
                      piVar7 = local_54;
                      local_54 = piVar14;
                      FUN_00026bb0/*=Py_DECREF*/(piVar7);
                    }
                    if (local_4c == (int *)0x0) {
                      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,DAT_0015e214/*=BED_MESH_CLEAR*/);
                    }
                    else {
                      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                    }
                    FUN_00027104/*=Py_XDECREF*/(local_4c);
                    local_4c = (int *)0x0;
                    if (local_50 == (int *)0x0) {
                      uVar22 = 0x129d0;
                      uVar25 = 0x83f;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                    local_54 = (int *)0x0;
                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                    local_50 = (int *)0x0;
                    piVar7 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                    local_54 = piVar7;
                    if (piVar7 == (int *)0x0) {
                      uVar22 = 0x129dc;
                      uVar25 = 0x840;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    local_4c = (int *)0x0;
                    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar7[1],&PyMethod_Type);
                    if ((iVar13 != 0) && (local_4c = (int *)piVar7[3], local_4c != (int *)0x0)) {
                      piVar14 = (int *)piVar7[2];
                      FUN_00027a8c/*=Py_INCREF*/();
                      FUN_00027a8c/*=Py_INCREF*/(piVar14);
                      piVar7 = local_54;
                      local_54 = piVar14;
                      FUN_00026bb0/*=Py_DECREF*/(piVar7);
                    }
                    if (local_4c == (int *)0x0) {
                      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,DAT_0015e220/*=NEXT_HOMEZ_NACCU*/);
                    }
                    else {
                      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                    }
                    FUN_00027104/*=Py_XDECREF*/(local_4c);
                    local_4c = (int *)0x0;
                    if (local_50 == (int *)0x0) {
                      uVar22 = 0x129ea;
                      uVar25 = 0x840;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                    local_54 = (int *)0x0;
                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                    local_50 = (int *)0x0;
                    piVar7 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                    local_54 = piVar7;
                    if (piVar7 == (int *)0x0) {
                      uVar22 = 0x129f6;
                      uVar25 = 0x841;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    local_4c = (int *)0x0;
                    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar7[1],&PyMethod_Type);
                    if ((iVar13 != 0) && (local_4c = (int *)piVar7[3], local_4c != (int *)0x0)) {
                      piVar14 = (int *)piVar7[2];
                      FUN_00027a8c/*=Py_INCREF*/();
                      FUN_00027a8c/*=Py_INCREF*/(piVar14);
                      piVar7 = local_54;
                      local_54 = piVar14;
                      FUN_00026bb0/*=Py_DECREF*/(piVar7);
                    }
                    if (local_4c == (int *)0x0) {
                      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,DAT_0015e210/*=G28 Z*/);
                    }
                    else {
                      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                    }
                    FUN_00027104/*=Py_XDECREF*/(local_4c);
                    local_4c = (int *)0x0;
                    if (local_50 == (int *)0x0) {
                      uVar22 = 0x12a04;
                      uVar25 = 0x841;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                    local_54 = (int *)0x0;
                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                    local_50 = (int *)0x0;
                    piVar7 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                    local_54 = piVar7;
                    if (piVar7 == (int *)0x0) {
                      uVar22 = 0x12a10;
                      uVar25 = 0x842;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    local_4c = (int *)0x0;
                    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar7[1],&PyMethod_Type);
                    if ((iVar13 != 0) && (local_4c = (int *)piVar7[3], local_4c != (int *)0x0)) {
                      piVar14 = (int *)piVar7[2];
                      FUN_00027a8c/*=Py_INCREF*/();
                      FUN_00027a8c/*=Py_INCREF*/(piVar14);
                      piVar7 = local_54;
                      local_54 = piVar14;
                      FUN_00026bb0/*=Py_DECREF*/(piVar7);
                    }
                    if (local_4c == (int *)0x0) {
                      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,DAT_0015e224/*=SET_VELOCITY_LIMIT ACCEL=5000 ACCEL_TO_DECEL=3000*/);
                    }
                    else {
                      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                    }
                    FUN_00027104/*=Py_XDECREF*/(local_4c);
                    local_4c = (int *)0x0;
                    if (local_50 == (int *)0x0) {
                      uVar22 = 0x12a1e;
                      uVar25 = 0x842;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                    local_54 = (int *)0x0;
                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                    local_50 = (int *)0x0;
                    piVar7 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                    local_54 = piVar7;
                    if (piVar7 == (int *)0x0) {
                      uVar22 = 0x12a2a;
                      uVar25 = 0x843;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    local_4c = (int *)0x0;
                    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar7[1],&PyMethod_Type);
                    if ((iVar13 != 0) && (local_4c = (int *)piVar7[3], local_4c != (int *)0x0)) {
                      piVar14 = (int *)piVar7[2];
                      FUN_00027a8c/*=Py_INCREF*/();
                      FUN_00027a8c/*=Py_INCREF*/(piVar14);
                      piVar7 = local_54;
                      local_54 = piVar14;
                      FUN_00026bb0/*=Py_DECREF*/(piVar7);
                    }
                    if (local_4c == (int *)0x0) {
                      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,DAT_0015d090/*=BED_MESH_CALIBRATE*/);
                    }
                    else {
                      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                    }
                    FUN_00027104/*=Py_XDECREF*/(local_4c);
                    local_4c = (int *)0x0;
                    if (local_50 == (int *)0x0) {
                      uVar22 = 0x12a38;
                      uVar25 = 0x843;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                    local_54 = (int *)0x0;
                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                    local_50 = (int *)0x0;
                    piVar7 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                    local_54 = piVar7;
                    if (piVar7 == (int *)0x0) {
                      uVar22 = 0x12a44;
                      uVar25 = 0x844;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    local_4c = (int *)0x0;
                    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar7[1],&PyMethod_Type);
                    if ((iVar13 != 0) && (local_4c = (int *)piVar7[3], local_4c != (int *)0x0)) {
                      piVar14 = (int *)piVar7[2];
                      FUN_00027a8c/*=Py_INCREF*/();
                      FUN_00027a8c/*=Py_INCREF*/(piVar14);
                      piVar7 = local_54;
                      local_54 = piVar14;
                      FUN_00026bb0/*=Py_DECREF*/(piVar7);
                    }
                    if (local_4c == (int *)0x0) {
                      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,DAT_0015e228/*=G1 Z5 F600*/);
                    }
                    else {
                      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                    }
                    FUN_00027104/*=Py_XDECREF*/(local_4c);
                    local_4c = (int *)0x0;
                    if (local_50 == (int *)0x0) {
                      uVar22 = 0x12a52;
                      uVar25 = 0x844;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                    local_54 = (int *)0x0;
                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                    local_50 = (int *)0x0;
                    local_50 = (int *)FUN_00029ee4(piVar15,DAT_0015cc98,0);
                    if (local_50 == (int *)0x0) {
                      uVar22 = 0x12a5e;
                      uVar25 = 0x846;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    piVar7 = (int *)FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                    if ((int)piVar7 < 0) {
                      uVar22 = 0x12a60;
                      uVar25 = 0x846;
                      iVar13 = 0;
                      goto LAB_0004c994;
                    }
                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                    local_50 = (int *)0x0;
                    if (piVar7 != (int *)0x0) {
                      local_54 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcdc/*=bed_mesh*/);
                      if (local_54 == (int *)0x0) {
                        uVar22 = 0x12a6b;
                        uVar25 = 0x848;
                        iVar13 = 0;
                      }
                      else {
                        local_4c = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015e22c/*=get_mesh*/);
                        if (local_4c == (int *)0x0) {
                          uVar22 = 0x12a6d;
                          uVar25 = 0x848;
                          iVar13 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(local_54);
                          piVar8 = local_4c;
                          local_54 = (int *)0x0;
                          iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_4c[1],&PyMethod_Type);
                          if ((iVar13 != 0) && (local_54 = (int *)piVar8[3], local_54 != (int *)0x0)
                             ) {
                            piVar15 = (int *)piVar8[2];
                            FUN_00027a8c/*=Py_INCREF*/();
                            FUN_00027a8c/*=Py_INCREF*/(piVar15);
                            piVar8 = local_4c;
                            local_4c = piVar15;
                            FUN_00026bb0/*=Py_DECREF*/(piVar8);
                          }
                          if (local_54 == (int *)0x0) {
                            local_50 = (int *)FUN_0004adcc(local_4c);
                          }
                          else {
                            local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
                          }
                          FUN_00027104/*=Py_XDECREF*/(local_54);
                          local_54 = (int *)0x0;
                          if (local_50 == (int *)0x0) {
                            uVar22 = 0x12a7c;
                            uVar25 = 0x848;
                            iVar13 = 0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(local_4c);
                            local_4c = (int *)0x0;
                            local_4c = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015e230/*=probed_matrix*/);
                            if (local_4c == (int *)0x0) {
                              uVar22 = 0x12a7f;
                              uVar25 = 0x848;
                              iVar13 = 0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(local_50);
                              local_50 = (int *)0x0;
                              local_50 = (int *)PySequence_List(local_4c);
                              if (local_50 == (int *)0x0) {
                                uVar22 = 0x12a82;
                                uVar25 = 0x848;
                                iVar13 = 0;
                                local_50 = (int *)0x0;
                              }
                              else {
                                FUN_00026bb0/*=Py_DECREF*/(local_4c);
                                piVar7 = local_50;
                                local_4c = (int *)0x0;
                                FUN_00026bb0/*=Py_DECREF*/(piVar5);
                                local_50 = (int *)0x0;
                                local_50 = (int *)PyTuple_New(2);
                                piVar5 = piVar7;
                                if (local_50 == (int *)0x0) {
                                  uVar22 = 0x12a90;
                                  uVar25 = 0x849;
                                  iVar13 = 0;
                                }
                                else {
                                  FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                  iVar13 = DAT_0015e234/*=w*/;
                                  local_50[3] = iVar3;
                                  FUN_00027a8c/*=Py_INCREF*/(iVar13);
                                  local_50[4] = DAT_0015e234/*=w*/;
                                  local_4c = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc34,local_50,0);
                                  if (local_4c == (int *)0x0) {
                                    uVar22 = 0x12a98;
                                    uVar25 = 0x849;
                                    iVar13 = 0;
                                  }
                                  else {
                                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                                    local_50 = (int *)0x0;
                                    iVar13 = FUN_00027f4c(local_4c,DAT_0015e238/*=__exit__*/);
                                    if (iVar13 == 0) {
                                      uVar22 = 0x12a9b;
                                      uVar25 = 0x849;
                                      iVar13 = 0;
                                    }
                                    else {
                                      piVar8 = (int *)FUN_00027f4c(local_4c,DAT_0015e23c/*=__enter__*/);
                                      local_54 = piVar8;
                                      if (piVar8 == (int *)0x0) {
                                        uVar22 = 0x12a9d;
LAB_0004cb8c:
                                        uVar25 = 0x849;
                                        FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                        iVar13 = 0;
                                      }
                                      else {
                                        local_48 = (int *)0x0;
                                        iVar19 = FUN_00027688/*=Py_IS_TYPE*/(piVar8[1],&PyMethod_Type);
                                        if ((iVar19 != 0) &&
                                           (local_48 = (int *)piVar8[3], local_48 != (int *)0x0)) {
                                          piVar15 = (int *)piVar8[2];
                                          FUN_00027a8c/*=Py_INCREF*/();
                                          FUN_00027a8c/*=Py_INCREF*/(piVar15);
                                          piVar8 = local_54;
                                          local_54 = piVar15;
                                          FUN_00026bb0/*=Py_DECREF*/(piVar8);
                                        }
                                        if (local_48 == (int *)0x0) {
                                          local_50 = (int *)FUN_0004adcc(local_54);
                                        }
                                        else {
                                          local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
                                        }
                                        FUN_00027104/*=Py_XDECREF*/(local_48);
                                        local_48 = (int *)0x0;
                                        if (local_50 == (int *)0x0) {
                                          uVar22 = 0x12aab;
                                          goto LAB_0004cb8c;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(local_54);
                                        local_54 = local_50;
                                        local_50 = (int *)0x0;
                                        FUN_00026bb0/*=Py_DECREF*/(local_4c);
                                        local_4c = (int *)0x0;
                                        iVar19 = _PyThreadState_UncheckedGet();
                                        FUN_00029e44(iVar19,&local_44,&local_40,&local_3c);
                                        piVar8 = local_54;
                                        FUN_00027104/*=Py_XDECREF*/(piVar26);
                                        local_54 = (int *)0x0;
                                        piVar15 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar8,DAT_0015e15c/*=write*/);
                                        piVar26 = piVar8;
                                        local_4c = piVar15;
                                        if (piVar15 == (int *)0x0) {
                                          uVar22 = 0x12ac4;
LAB_0004c874:
                                          FUN_00027104/*=Py_XDECREF*/(local_54);
                                          local_54 = (int *)0x0;
                                          FUN_00027104/*=Py_XDECREF*/(local_50);
                                          local_50 = (int *)0x0;
                                          FUN_00027104/*=Py_XDECREF*/(local_4c);
                                          local_4c = (int *)0x0;
                                          FUN_00027104/*=Py_XDECREF*/(local_48);
                                          local_48 = (int *)0x0;
                                          FUN_00028ae4(
                                                  "extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CAL_LOOP"
                                                  ,uVar22,0x84a,
                                                  "klippy/extras/prtouch_v3_wrapper.py");
                                          iVar9 = FUN_00027aa8(iVar19,&local_54,&local_4c,&local_50)
                                          ;
                                          if (iVar9 < 0) {
                                            uVar22 = 0x12aea;
                                          }
                                          else {
                                            local_48 = (int *)PyTuple_Pack(3,local_54,local_4c,
                                                                           local_50);
                                            if (local_48 == (int *)0x0) {
                                              uVar22 = 0x12aee;
                                              local_48 = (int *)0x0;
                                            }
                                            else {
                                              iVar9 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar13,local_48,0);
                                              FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                              FUN_00026bb0/*=Py_DECREF*/(local_48);
                                              local_48 = (int *)0x0;
                                              if (iVar9 == 0) {
                                                uVar22 = 0x12af3;
                                              }
                                              else {
                                                iVar13 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar9);
                                                FUN_00026bb0/*=Py_DECREF*/(iVar9);
                                                if (iVar13 < 0) {
                                                  uVar22 = 0x12af7;
                                                }
                                                else {
                                                  if (iVar13 != 0) {
                                                    FUN_00027104/*=Py_XDECREF*/(local_54);
                                                    local_54 = (int *)0x0;
                                                    FUN_00027104/*=Py_XDECREF*/(local_4c);
                                                    local_4c = (int *)0x0;
                                                    FUN_00027104/*=Py_XDECREF*/(local_50);
                                                    local_50 = (int *)0x0;
                                                    FUN_0002a784(*(undefined4 *)(iVar19 + 0x50),
                                                                 local_44,local_40,local_3c);
                                                    goto LAB_0004ca38;
                                                  }
                                                  uVar22 = 0x12aff;
                                                  uVar25 = PyThreadState_Get();
                                                  FUN_00027110(uVar25,local_54,local_4c,local_50);
                                                  local_54 = (int *)0x0;
                                                  local_50 = (int *)0x0;
                                                  local_4c = (int *)0x0;
                                                }
                                              }
                                            }
                                          }
                                          uVar25 = 0x849;
                                          iVar13 = 0;
                                          FUN_0002a784(*(undefined4 *)(iVar19 + 0x50),local_44,
                                                       local_40,local_3c);
                                        }
                                        else {
                                          local_50 = (int *)0x0;
                                          iVar9 = FUN_00027688/*=Py_IS_TYPE*/(piVar15[1],&PyMethod_Type);
                                          if ((iVar9 != 0) &&
                                             (local_50 = (int *)piVar15[3], local_50 != (int *)0x0))
                                          {
                                            piVar14 = (int *)piVar15[2];
                                            FUN_00027a8c/*=Py_INCREF*/();
                                            FUN_00027a8c/*=Py_INCREF*/(piVar14);
                                            piVar15 = local_4c;
                                            local_4c = piVar14;
                                            FUN_00026bb0/*=Py_DECREF*/(piVar15);
                                          }
                                          if (local_50 == (int *)0x0) {
                                            local_54 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_4c,DAT_0015cd2c);
                                          }
                                          else {
                                            local_54 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                                          }
                                          FUN_00027104/*=Py_XDECREF*/(local_50);
                                          local_50 = (int *)0x0;
                                          if (local_54 == (int *)0x0) {
                                            uVar22 = 0x12ad2;
                                            goto LAB_0004c874;
                                          }
                                          FUN_00026bb0/*=Py_DECREF*/(local_4c);
                                          local_4c = (int *)0x0;
                                          FUN_00026bb0/*=Py_DECREF*/(local_54);
                                          local_54 = (int *)0x0;
                                          FUN_00027104/*=Py_XDECREF*/(local_44);
                                          local_44 = 0;
                                          FUN_00027104/*=Py_XDECREF*/(local_40);
                                          local_40 = 0;
                                          FUN_00027104/*=Py_XDECREF*/(local_3c);
                                          local_3c = 0;
                                          local_3c = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar13,DAT_0015d1cc,0);
                                          FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                          if (local_3c != 0) {
                                            FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                            local_3c = 0;
                                            goto LAB_0004ca38;
                                          }
                                          uVar22 = 0x12b19;
                                          uVar25 = 0x849;
                                          iVar13 = 0;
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
                      goto LAB_0004c994;
                    }
                    local_4c = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcdc/*=bed_mesh*/);
                    if (local_4c == (int *)0x0) {
                      uVar22 = 0x12b3a;
                      uVar25 = 0x84c;
                      iVar13 = 0;
                    }
                    else {
                      local_54 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_4c,DAT_0015e22c/*=get_mesh*/);
                      if (local_54 == (int *)0x0) {
                        uVar22 = 0x12b3c;
                        uVar25 = 0x84c;
                        iVar13 = 0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(local_4c);
                        piVar14 = local_54;
                        local_4c = piVar7;
                        iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_54[1],&PyMethod_Type);
                        if ((iVar13 != 0) && (local_4c = (int *)piVar14[3], local_4c != (int *)0x0))
                        {
                          piVar14 = (int *)piVar14[2];
                          FUN_00027a8c/*=Py_INCREF*/();
                          FUN_00027a8c/*=Py_INCREF*/(piVar14);
                          piVar7 = local_54;
                          local_54 = piVar14;
                          FUN_00026bb0/*=Py_DECREF*/(piVar7);
                        }
                        if (local_4c == (int *)0x0) {
                          local_50 = (int *)FUN_0004adcc(local_54);
                        }
                        else {
                          local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
                        }
                        FUN_00027104/*=Py_XDECREF*/(local_4c);
                        local_4c = (int *)0x0;
                        if (local_50 == (int *)0x0) {
                          uVar22 = 0x12b4b;
                          uVar25 = 0x84c;
                          iVar13 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(local_54);
                          local_54 = (int *)0x0;
                          local_54 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015e230/*=probed_matrix*/);
                          if (local_54 == (int *)0x0) {
                            uVar22 = 0x12b4e;
                            uVar25 = 0x84c;
                            iVar13 = 0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(local_50);
                            local_50 = (int *)0x0;
                            local_50 = (int *)PySequence_List(local_54);
                            if (local_50 == (int *)0x0) {
                              uVar22 = 0x12b51;
                              uVar25 = 0x84c;
                              iVar13 = 0;
                              local_50 = (int *)0x0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(local_54);
                              piVar7 = local_50;
                              local_54 = (int *)0x0;
                              local_d4 = local_50;
                              FUN_00026bb0/*=Py_DECREF*/(piVar8);
                              local_50 = DAT_0015e240/*=\nBefore Probed_matrix:\n*/;
                              FUN_00027a8c/*=Py_INCREF*/();
                              local_54 = DAT_0015e244/*=Now Probed_matrix:\n*/;
                              FUN_00027a8c/*=Py_INCREF*/();
                              local_4c = DAT_0015e248/*=Now - Before : \n*/;
                              FUN_00027a8c/*=Py_INCREF*/();
                              piVar14 = local_50;
                              FUN_00027104/*=Py_XDECREF*/(local_c8);
                              piVar8 = local_54;
                              local_50 = (int *)0x0;
                              FUN_00027104/*=Py_XDECREF*/(local_c4);
                              piVar21 = local_4c;
                              local_54 = (int *)0x0;
                              FUN_00027104/*=Py_XDECREF*/(local_bc);
                              local_4c = (int *)0x0;
                              local_4c = (int *)PyTuple_New(2);
                              if (local_4c != (int *)0x0) {
                                FUN_00027a8c/*=Py_INCREF*/(piVar5);
                                local_4c[3] = (int)piVar5;
                                FUN_00027a8c/*=Py_INCREF*/(piVar7);
                                local_4c[4] = (int)piVar7;
                                local_54 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc44,local_4c,0);
                                if (local_54 == (int *)0x0) {
                                  local_c4 = piVar8;
                                  uVar25 = 0x850;
                                  local_c8 = piVar14;
                                  local_bc = piVar21;
                                  uVar22 = 0x12b7a;
                                  iVar13 = 0;
                                  goto LAB_0004c994;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(local_4c);
                                piVar10 = local_54;
                                local_4c = (int *)0x0;
                                iVar19 = local_54[1];
                                iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyList_Type);
                                if ((iVar13 == 0) &&
                                   (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyTuple_Type), iVar13 == 0)) {
                                  local_4c = (int *)PyObject_GetIter(piVar10);
                                  if (local_4c == (int *)0x0) {
                                    local_c4 = piVar8;
                                    uVar25 = 0x850;
                                    local_c8 = piVar14;
                                    local_bc = piVar21;
                                    uVar22 = 0x12b81;
                                    iVar13 = 0;
                                    goto LAB_0004c994;
                                  }
                                  local_7c = *(code **)(local_4c[1] + 0x70);
                                  if (local_7c == (code *)0x0) {
                                    local_bc = piVar21;
                                    local_c4 = piVar8;
                                    uVar25 = 0x850;
                                    local_c8 = piVar14;
                                    uVar22 = 0x12b83;
                                    iVar13 = 0;
                                    goto LAB_0004c994;
                                  }
                                  local_ac = -1;
                                }
                                else {
                                  local_4c = piVar10;
                                  FUN_00027a8c/*=Py_INCREF*/(piVar10);
                                  local_ac = 0;
                                  local_7c = (code *)0x0;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(local_54);
                                local_c4 = piVar8;
                                local_54 = (int *)0x0;
                                local_c8 = piVar14;
                                local_bc = piVar21;
LAB_0004ce50:
                                piVar8 = local_4c;
                                if (local_7c == (code *)0x0) {
                                  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_4c[1],&PyList_Type);
                                  if (iVar13 == 0) {
                                    if (piVar8[2] <= local_ac) goto LAB_0004cfa4;
                                    local_54 = (int *)piVar8[local_ac + 3];
                                  }
                                  else {
                                    if (piVar8[2] <= local_ac) goto LAB_0004cfa4;
                                    local_54 = *(int **)(piVar8[3] + local_ac * 4);
                                  }
                                  FUN_00027a8c/*=Py_INCREF*/();
                                  local_ac = local_ac + 1;
                                }
                                else {
                                  local_54 = (int *)(*local_7c)(local_4c);
                                  if (local_54 == (int *)0x0) goto code_r0x0004cf78;
                                }
                                piVar8 = local_54;
                                iVar19 = local_54[1];
                                iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyTuple_Type);
                                if ((iVar13 != 0) ||
                                   (piVar14 = (int *)FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyList_Type),
                                   piVar14 != (int *)0x0)) {
                                  iVar19 = piVar8[2];
                                  if (iVar19 == 2) {
                                    piVar14 = (int *)piVar8[3];
                                    if (iVar13 == 0) {
                                      local_50 = (int *)*piVar14;
                                      local_48 = (int *)piVar14[1];
                                    }
                                    else {
                                      local_48 = (int *)piVar8[4];
                                      local_50 = piVar14;
                                    }
                                    FUN_00027a8c/*=Py_INCREF*/(local_50);
                                    FUN_00027a8c/*=Py_INCREF*/(local_48);
                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                    local_54 = (int *)0x0;
LAB_0004d198:
                                    piVar8 = local_50;
                                    FUN_00027104/*=Py_XDECREF*/(local_e0);
                                    piVar14 = local_48;
                                    local_50 = (int *)0x0;
                                    FUN_00027104/*=Py_XDECREF*/(local_dc);
                                    local_48 = (int *)0x0;
                                    local_54 = (int *)PyTuple_New(2);
                                    if (local_54 != (int *)0x0) {
                                      FUN_00027a8c/*=Py_INCREF*/(piVar8);
                                      local_54[3] = (int)piVar8;
                                      FUN_00027a8c/*=Py_INCREF*/(piVar14);
                                      local_54[4] = (int)piVar14;
                                      local_48 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc44,local_54,0);
                                      if (local_48 == (int *)0x0) {
                                        local_e0 = piVar8;
                                        local_dc = piVar14;
                                        uVar22 = 0x12be7;
                                        uVar25 = 0x851;
                                        iVar13 = 0;
                                        goto LAB_0004c994;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                                      piVar21 = local_48;
                                      local_54 = (int *)0x0;
                                      iVar19 = local_48[1];
                                      iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyList_Type);
                                      if ((iVar13 == 0) &&
                                         (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyTuple_Type), iVar13 == 0))
                                      {
                                        local_54 = (int *)PyObject_GetIter(piVar21);
                                        if (local_54 == (int *)0x0) {
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          uVar22 = 0x12bee;
                                          uVar25 = 0x851;
                                          iVar13 = 0;
                                          goto LAB_0004c994;
                                        }
                                        local_78 = *(code **)(local_54[1] + 0x70);
                                        if (local_78 == (code *)0x0) {
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          uVar25 = 0x851;
                                          uVar22 = 0x12bf0;
                                          iVar13 = 0;
                                          goto LAB_0004c994;
                                        }
                                        local_e0 = (int *)0xffffffff;
                                      }
                                      else {
                                        local_54 = piVar21;
                                        FUN_00027a8c/*=Py_INCREF*/(piVar21);
                                        local_e0 = (int *)0x0;
                                        local_78 = (code *)0x0;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_48);
                                      local_48 = (int *)0x0;
                                      local_68 = local_a0;
                                      local_6c = local_a4;
                                      do {
                                        piVar21 = local_54;
                                        local_dc = piVar14;
                                        local_a4 = local_6c;
                                        local_a0 = local_68;
                                        if (local_78 == (code *)0x0) {
                                          iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_54[1],&PyList_Type);
                                          if (iVar13 == 0) {
                                            if (piVar21[2] <= (int)local_e0) goto LAB_0004d494;
                                            local_48 = (int *)piVar21[(int)local_e0 + 3];
                                          }
                                          else {
                                            if (piVar21[2] <= (int)local_e0) goto LAB_0004d494;
                                            local_48 = *(int **)(piVar21[3] + (int)local_e0 * 4);
                                          }
                                          FUN_00027a8c/*=Py_INCREF*/();
                                          local_e0 = (int *)((int)local_e0 + 1);
                                        }
                                        else {
                                          local_48 = (int *)(*local_78)(local_54);
                                          if (local_48 == (int *)0x0) goto code_r0x0004d468;
                                        }
                                        piVar21 = local_48;
                                        iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyTuple_Type,local_48[1])
                                        ;
                                        if ((iVar13 == 0) &&
                                           (piVar10 = (int *)FUN_00027688/*=Py_IS_TYPE*/(extraout_r2,&PyList_Type),
                                           piVar10 == (int *)0x0)) {
                                          iVar13 = PyObject_GetIter(piVar21);
                                          if (iVar13 == 0) {
                                            local_e0 = piVar8;
                                            local_dc = piVar14;
                                            uVar22 = 0x12c2d;
                                            uVar25 = 0x851;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(local_48);
                                            pcVar12 = *(code **)(*(int *)(iVar13 + 4) + 0x70);
                                            local_48 = piVar10;
                                            local_50 = (int *)(*pcVar12)(iVar13);
                                            local_dc = (int *)0x0;
                                            if (local_50 != (int *)0x0) {
                                              local_38 = (int *)(*pcVar12)(iVar13);
                                              if (local_38 != (int *)0x0) {
                                                uVar22 = (*pcVar12)(iVar13);
                                                iVar19 = FUN_00029b70(uVar22,2);
                                                if (-1 < iVar19) {
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                                  goto LAB_0004d5c0;
                                                }
                                                local_e0 = piVar8;
                                                local_dc = piVar14;
                                                uVar22 = 0x12c35;
                                                uVar25 = 0x851;
                                                goto LAB_0004c994;
                                              }
                                              local_dc = (int *)0x1;
                                            }
                                            FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                            iVar13 = FUN_00029ae4();
                                            if (iVar13 == 0) {
                                              uVar25 = 0x851;
                                              FUN_0002662c(local_dc);
                                              local_e0 = piVar8;
                                              local_dc = piVar14;
                                              uVar22 = 0x12c3d;
                                              iVar13 = 0;
                                            }
                                            else {
                                              local_e0 = piVar8;
                                              local_dc = piVar14;
                                              uVar22 = 0x12c3d;
                                              uVar25 = 0x851;
                                              iVar13 = 0;
                                            }
                                          }
                                          goto LAB_0004c994;
                                        }
                                        iVar19 = piVar21[2];
                                        if (iVar19 != 2) {
                                          if (iVar19 < 3) {
                                            if (iVar19 < 0) {
                                              local_e0 = piVar8;
                                              local_dc = piVar14;
                                              uVar22 = 0x12c18;
                                              uVar25 = 0x851;
                                              iVar13 = 0;
                                            }
                                            else {
                                              uVar25 = 0x851;
                                              FUN_0002662c();
                                              iVar13 = 0;
                                              local_e0 = piVar8;
                                              local_dc = piVar14;
                                              uVar22 = 0x12c18;
                                            }
                                          }
                                          else {
                                            uVar25 = 0x851;
                                            iVar13 = 0;
                                            FUN_000265fc(2);
                                            uVar22 = 0x12c18;
                                            local_e0 = piVar8;
                                          }
                                          goto LAB_0004c994;
                                        }
                                        piVar10 = (int *)piVar21[3];
                                        if (iVar13 == 0) {
                                          local_50 = (int *)*piVar10;
                                          local_38 = (int *)piVar10[1];
                                        }
                                        else {
                                          local_38 = (int *)piVar21[4];
                                          local_50 = piVar10;
                                        }
                                        FUN_00027a8c/*=Py_INCREF*/(local_50);
                                        FUN_00027a8c/*=Py_INCREF*/(local_38);
                                        FUN_00026bb0/*=Py_DECREF*/(local_48);
                                        local_48 = (int *)0x0;
LAB_0004d5c0:
                                        piVar21 = local_50;
                                        local_a4 = local_50;
                                        FUN_00027104/*=Py_XDECREF*/(local_6c);
                                        piVar10 = local_38;
                                        local_a0 = local_38;
                                        local_50 = (int *)0x0;
                                        FUN_00027104/*=Py_XDECREF*/(local_68);
                                        local_38 = (int *)0x0;
                                        local_48 = (int *)FUN_00027698(piVar21,DAT_0015e24c/*=+.3f*/);
                                        if (local_48 == (int *)0x0) {
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          uVar22 = 0x12c4c;
                                          uVar25 = 0x852;
                                          iVar13 = 0;
                                          goto LAB_0004c994;
                                        }
                                        local_38 = (int *)PyUnicode_Concat(DAT_0015e250/*=\t*/,local_48);
                                        if (local_38 == (int *)0x0) {
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          uVar22 = 0x12c4e;
                                          uVar25 = 0x852;
                                          iVar13 = 0;
                                          goto LAB_0004c994;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(local_48);
                                        local_48 = (int *)0x0;
                                        local_48 = (int *)PyNumber_InPlaceAdd(local_c8,local_38);
                                        if (local_48 == (int *)0x0) {
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          uVar22 = 0x12c51;
                                          uVar25 = 0x852;
                                          iVar13 = 0;
                                          local_48 = (int *)0x0;
                                          goto LAB_0004c994;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(local_38);
                                        piVar11 = local_48;
                                        local_38 = (int *)0x0;
                                        FUN_00026bb0/*=Py_DECREF*/(local_c8);
                                        local_48 = (int *)0x0;
                                        local_48 = (int *)FUN_00027698(piVar10,DAT_0015e24c/*=+.3f*/);
                                        if (local_48 == (int *)0x0) {
                                          uVar25 = 0x853;
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          local_c8 = piVar11;
                                          uVar22 = 0x12c5e;
                                          iVar13 = 0;
                                          goto LAB_0004c994;
                                        }
                                        local_38 = (int *)PyUnicode_Concat(DAT_0015e250/*=\t*/,local_48);
                                        if (local_38 == (int *)0x0) {
                                          uVar25 = 0x853;
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          local_c8 = piVar11;
                                          uVar22 = 0x12c60;
                                          iVar13 = 0;
                                          goto LAB_0004c994;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(local_48);
                                        local_48 = (int *)0x0;
                                        local_48 = (int *)PyNumber_InPlaceAdd(local_c4,local_38);
                                        if (local_48 == (int *)0x0) {
                                          uVar25 = 0x853;
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          local_c8 = piVar11;
                                          uVar22 = 0x12c63;
                                          iVar13 = 0;
                                          local_48 = (int *)0x0;
                                          goto LAB_0004c994;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(local_38);
                                        piVar24 = local_48;
                                        local_38 = (int *)0x0;
                                        FUN_00026bb0/*=Py_DECREF*/(local_c4);
                                        local_48 = (int *)0x0;
                                        local_48 = (int *)PyNumber_Subtract(piVar10,piVar21);
                                        if (local_48 == (int *)0x0) {
                                          uVar25 = 0x854;
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          local_c4 = piVar24;
                                          uVar22 = 0x12c70;
                                          local_c8 = piVar11;
                                          iVar13 = 0;
                                          goto LAB_0004c994;
                                        }
                                        local_38 = (int *)FUN_00027698(local_48,DAT_0015e24c/*=+.3f*/);
                                        if (local_38 == (int *)0x0) {
                                          uVar25 = 0x854;
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          local_c4 = piVar24;
                                          uVar22 = 0x12c72;
                                          local_c8 = piVar11;
                                          iVar13 = 0;
                                          goto LAB_0004c994;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(local_48);
                                        local_48 = (int *)0x0;
                                        local_48 = (int *)PyUnicode_Concat(DAT_0015e250/*=\t*/,local_38);
                                        if (local_48 == (int *)0x0) {
                                          uVar25 = 0x854;
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          local_c4 = piVar24;
                                          uVar22 = 0x12c75;
                                          local_c8 = piVar11;
                                          iVar13 = 0;
                                          goto LAB_0004c994;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(local_38);
                                        local_38 = (int *)0x0;
                                        local_38 = (int *)PyNumber_InPlaceAdd(local_bc,local_48);
                                        if (local_38 == (int *)0x0) {
                                          local_c4 = piVar24;
                                          uVar25 = 0x854;
                                          local_e0 = piVar8;
                                          local_dc = piVar14;
                                          local_c8 = piVar11;
                                          uVar22 = 0x12c78;
                                          iVar13 = 0;
                                          local_38 = (int *)0x0;
                                          goto LAB_0004c994;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(local_48);
                                        piVar18 = local_38;
                                        local_48 = (int *)0x0;
                                        FUN_00026bb0/*=Py_DECREF*/(local_bc);
                                        local_68 = piVar10;
                                        local_38 = (int *)0x0;
                                        local_6c = piVar21;
                                        local_c4 = piVar24;
                                        local_c8 = piVar11;
                                        local_bc = piVar18;
                                      } while( true );
                                    }
                                    local_e0 = piVar8;
                                    local_dc = piVar14;
                                    uVar22 = 0x12bdf;
                                    uVar25 = 0x851;
                                    iVar13 = 0;
                                  }
                                  else if (iVar19 < 3) {
                                    if (iVar19 < 0) {
                                      uVar22 = 0x12bab;
                                      uVar25 = 0x850;
                                      iVar13 = 0;
                                    }
                                    else {
                                      uVar22 = 0x12bab;
                                      FUN_0002662c();
                                      uVar25 = 0x850;
                                      iVar13 = 0;
                                    }
                                  }
                                  else {
                                    uVar22 = 0x12bab;
                                    uVar25 = 0x850;
                                    FUN_000265fc(2);
                                    iVar13 = 0;
                                  }
                                  goto LAB_0004c994;
                                }
                                local_38 = (int *)PyObject_GetIter(piVar8);
                                if (local_38 == (int *)0x0) {
                                  uVar22 = 0x12bc0;
                                  uVar25 = 0x850;
                                  iVar13 = 0;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                                  pcVar12 = *(code **)(local_38[1] + 0x70);
                                  local_54 = piVar14;
                                  local_50 = (int *)(*pcVar12)();
                                  uVar20 = 0;
                                  if (local_50 != (int *)0x0) {
                                    local_48 = (int *)(*pcVar12)(local_38);
                                    if (local_48 != (int *)0x0) {
                                      uVar22 = (*pcVar12)(local_38);
                                      iVar13 = FUN_00029b70(uVar22,2);
                                      if (-1 < iVar13) {
                                        FUN_00026bb0/*=Py_DECREF*/(local_38);
                                        local_38 = (int *)0x0;
                                        goto LAB_0004d198;
                                      }
                                      uVar22 = 0x12bc8;
                                      uVar25 = 0x850;
                                      iVar13 = 0;
                                      goto LAB_0004c994;
                                    }
                                    uVar20 = 1;
                                  }
                                  iVar13 = 0;
                                  FUN_00026bb0/*=Py_DECREF*/(local_38);
                                  local_38 = (int *)0x0;
                                  iVar3 = FUN_00029ae4();
                                  if (iVar3 == 0) {
                                    uVar22 = 0x12bd0;
                                    uVar25 = 0x850;
                                    FUN_0002662c(uVar20);
                                    iVar13 = 0;
                                  }
                                  else {
                                    uVar25 = 0x850;
                                    uVar22 = 0x12bd0;
                                  }
                                }
                                goto LAB_0004c994;
                              }
                              local_c4 = piVar8;
                              uVar25 = 0x850;
                              local_c8 = piVar14;
                              local_bc = piVar21;
                              uVar22 = 0x12b72;
                              iVar13 = 0;
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
              goto LAB_0004c994;
            }
            uVar25 = 0x83d;
            uVar22 = 0x12973;
            iVar13 = 0;
            piVar6 = (int *)0x0;
            piVar26 = (int *)0x0;
            local_f0 = (int *)0x0;
            local_e0 = (int *)0x0;
            local_dc = (int *)0x0;
            local_d0 = (int *)0x0;
            local_cc = (int *)0x0;
            local_c8 = (int *)0x0;
            local_c4 = (int *)0x0;
            local_c0 = (int *)0x0;
            local_bc = (int *)0x0;
            local_b8 = (int *)0x0;
            local_b4 = (int *)0x0;
            local_b0 = (int *)0x0;
            local_a8 = (int *)0x0;
            local_a4 = (int *)0x0;
            local_a0 = (int *)0x0;
          }
        }
      }
    }
  }
LAB_0004c994:
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(local_50);
  FUN_00027104/*=Py_XDECREF*/(piVar4);
  FUN_00027104/*=Py_XDECREF*/(local_4c);
  FUN_00027104/*=Py_XDECREF*/(local_48);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  puVar17 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(iVar13);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CAL_LOOP",uVar22,uVar25
               ,"klippy/extras/prtouch_v3_wrapper.py");
LAB_0004c72c:
  FUN_00027104/*=Py_XDECREF*/(local_f4);
  FUN_00027104/*=Py_XDECREF*/(local_e4);
  FUN_00027104/*=Py_XDECREF*/(local_ec);
  FUN_00027104/*=Py_XDECREF*/(local_d8);
  FUN_00027104/*=Py_XDECREF*/(local_98);
  FUN_00027104/*=Py_XDECREF*/(local_e8);
  FUN_00027104/*=Py_XDECREF*/(local_d4);
  FUN_00027104/*=Py_XDECREF*/(piVar5);
  FUN_00027104/*=Py_XDECREF*/(piVar6);
  FUN_00027104/*=Py_XDECREF*/(piVar26);
  FUN_00027104/*=Py_XDECREF*/(local_c8);
  FUN_00027104/*=Py_XDECREF*/(local_c4);
  FUN_00027104/*=Py_XDECREF*/(local_bc);
  FUN_00027104/*=Py_XDECREF*/(local_e0);
  FUN_00027104/*=Py_XDECREF*/(local_dc);
  FUN_00027104/*=Py_XDECREF*/(local_a4);
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  FUN_00027104/*=Py_XDECREF*/(local_f0);
  FUN_00027104/*=Py_XDECREF*/(local_d0);
  FUN_00027104/*=Py_XDECREF*/(local_c0);
  FUN_00027104/*=Py_XDECREF*/(local_b4);
  FUN_00027104/*=Py_XDECREF*/(local_b0);
  FUN_00027104/*=Py_XDECREF*/(local_a8);
  FUN_00027104/*=Py_XDECREF*/(local_b8);
  FUN_00027104/*=Py_XDECREF*/(local_cc);
  return puVar17;
code_r0x0004cf78:
  iVar13 = PyErr_Occurred();
  if (iVar13 != 0) {
    iVar13 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar13,PyExc_StopIteration);
    if (iVar13 == 0) {
      uVar22 = 0x12b9f;
      uVar25 = 0x850;
      iVar13 = 0;
      goto LAB_0004c994;
    }
    PyErr_Clear();
  }
LAB_0004cfa4:
  FUN_00026bb0/*=Py_DECREF*/(local_4c);
  local_4c = (int *)0x0;
  local_48 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
  if (local_48 == (int *)0x0) {
    uVar22 = 0x12cad;
    uVar25 = 0x857;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  local_38 = (int *)PyNumber_Add(local_c8,DAT_0015e1b0/*=\n*/);
  if (local_38 == (int *)0x0) {
    uVar22 = 0x12caf;
    uVar25 = 0x857;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  local_54 = (int *)PyNumber_Add(local_38,local_c4);
  if (local_54 == (int *)0x0) {
    uVar22 = 0x12cb1;
    uVar25 = 0x857;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (int *)0x0;
  local_38 = (int *)PyNumber_Add(local_54,DAT_0015e1b0/*=\n*/);
  if (local_38 == (int *)0x0) {
    uVar22 = 0x12cb4;
    uVar25 = 0x857;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (int *)0x0;
  local_54 = (int *)PyNumber_Add(local_38,local_bc);
  if (local_54 == (int *)0x0) {
    uVar22 = 0x12cb7;
    uVar25 = 0x857;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (int *)0x0;
  local_38 = (int *)PyNumber_Add(local_54,DAT_0015e1b0/*=\n*/);
  if (local_38 == (int *)0x0) {
    uVar22 = 0x12cba;
    uVar25 = 0x857;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  piVar8 = local_48;
  local_54 = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyMethod_Type);
  if ((iVar13 == 0) || (local_54 = (int *)piVar8[3], local_54 == (int *)0x0)) {
    iVar13 = 0;
  }
  else {
    piVar14 = (int *)piVar8[2];
    FUN_00027a8c/*=Py_INCREF*/();
    iVar13 = 1;
    FUN_00027a8c/*=Py_INCREF*/(piVar14);
    piVar8 = local_48;
    local_48 = piVar14;
    FUN_00026bb0/*=Py_DECREF*/(piVar8);
  }
  piVar8 = local_48;
  iVar9 = iVar13 + 2;
  iVar23 = local_48[1];
  iVar19 = FUN_00027688/*=Py_IS_TYPE*/(iVar23,&PyFunction_Type);
  if (iVar19 == 0) {
    iVar19 = FUN_00027688/*=Py_IS_TYPE*/(iVar23,&PyCFunction_Type);
    if (((iVar19 != 0) || (iVar19 = PyType_IsSubtype(iVar23,&PyCFunction_Type), iVar19 != 0)) &&
       ((*(uint *)(local_48[2] + 8) & 0xffffff8d) == 0x80)) {
      local_34 = local_54;
      local_30 = DAT_0015e254/*=BED_MESH_VALS*/;
      local_2c = local_38;
      local_4c = (int *)FUN_000260b8(local_48,&local_30 + -iVar13,iVar9);
      if (local_4c == (int *)0x0) {
        uVar22 = 0x12cd5;
        uVar25 = 0x857;
        iVar13 = 0;
        local_4c = (int *)0x0;
        goto LAB_0004c994;
      }
      goto LAB_0004d9dc;
    }
    local_50 = (int *)PyTuple_New(iVar9);
    if (local_50 == (int *)0x0) {
      uVar22 = 0x12cdc;
      uVar25 = 0x857;
      iVar13 = 0;
      goto LAB_0004c994;
    }
    if (local_54 != (int *)0x0) {
      local_50[3] = (int)local_54;
      local_54 = (int *)0x0;
    }
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015e254/*=BED_MESH_VALS*/);
    local_50[iVar13 + 3] = DAT_0015e254/*=BED_MESH_VALS*/;
    local_50[iVar13 + 4] = (int)local_38;
    local_38 = (int *)0x0;
    local_4c = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(local_48,local_50,0);
    if (local_4c == (int *)0x0) {
      uVar22 = 0x12ce7;
      uVar25 = 0x857;
      iVar13 = 0;
      local_4c = (int *)0x0;
      goto LAB_0004c994;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
  }
  else {
    local_34 = local_54;
    local_30 = DAT_0015e254/*=BED_MESH_VALS*/;
    local_2c = local_38;
    local_4c = (int *)FUN_0002e684(piVar8,&local_30 + -iVar13,iVar9);
    if (local_4c == (int *)0x0) {
      uVar22 = 0x12ccc;
      uVar25 = 0x857;
      iVar13 = 0;
      local_4c = (int *)0x0;
      goto LAB_0004c994;
    }
LAB_0004d9dc:
    FUN_00027104/*=Py_XDECREF*/(local_54);
    local_54 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_38);
    local_38 = (int *)0x0;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_48);
  local_48 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_4c);
  local_4c = (int *)0x0;
  local_4c = (int *)PyTuple_New(2);
  if (local_4c == (int *)0x0) {
    uVar22 = 0x12cf6;
    uVar25 = 0x859;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00027a8c/*=Py_INCREF*/(iVar3);
  iVar13 = DAT_0015d428/*=a*/;
  local_4c[3] = iVar3;
  FUN_00027a8c/*=Py_INCREF*/(iVar13);
  uVar22 = DAT_0015cc34;
  local_4c[4] = DAT_0015d428/*=a*/;
  local_48 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar22,local_4c,0);
  if (local_48 == (int *)0x0) {
    uVar22 = 0x12cfe;
    uVar25 = 0x859;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_4c);
  local_4c = (int *)0x0;
  iVar19 = FUN_00027f4c(local_48,DAT_0015e238/*=__exit__*/);
  if (iVar19 == 0) {
    uVar22 = 0x12d01;
    uVar25 = 0x859;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  piVar8 = (int *)FUN_00027f4c(local_48,DAT_0015e23c/*=__enter__*/);
  local_50 = piVar8;
  if (piVar8 == (int *)0x0) {
    uVar22 = 0x12d03;
LAB_0004e364:
    uVar25 = 0x859;
    iVar13 = 0;
    FUN_00026bb0/*=Py_DECREF*/(iVar19);
    goto LAB_0004c994;
  }
  local_38 = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar8[1],&PyMethod_Type);
  if ((iVar13 != 0) && (local_38 = (int *)piVar8[3], local_38 != (int *)0x0)) {
    piVar14 = (int *)piVar8[2];
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(piVar14);
    piVar8 = local_50;
    local_50 = piVar14;
    FUN_00026bb0/*=Py_DECREF*/(piVar8);
  }
  if (local_38 == (int *)0x0) {
    local_4c = (int *)FUN_0004adcc(local_50);
  }
  else {
    local_4c = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
  }
  FUN_00027104/*=Py_XDECREF*/(local_38);
  local_38 = (int *)0x0;
  if (local_4c == (int *)0x0) {
    uVar22 = 0x12d11;
    goto LAB_0004e364;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = local_4c;
  local_4c = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_48);
  local_48 = (int *)0x0;
  iVar9 = _PyThreadState_UncheckedGet();
  FUN_00029e44(iVar9,&local_3c,&local_40,&local_44);
  piVar8 = local_50;
  FUN_00027104/*=Py_XDECREF*/(piVar26);
  local_50 = (int *)0x0;
  local_48 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar8,DAT_0015e15c/*=write*/);
  puVar17 = DAT_0015e258/*=******************* No.%s *******************\n*/;
  piVar26 = piVar8;
  if (local_48 == (int *)0x0) {
    uVar22 = 0x12d2a;
LAB_0004e11c:
    uVar25 = 0x85a;
LAB_0004e120:
    FUN_00027104/*=Py_XDECREF*/(local_54);
    local_54 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_38);
    local_38 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_50);
    local_50 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(0);
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    local_4c = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CAL_LOOP",uVar22,
                 uVar25,"klippy/extras/prtouch_v3_wrapper.py");
    iVar13 = FUN_00027aa8(iVar9,&local_50,&local_48,&local_38);
    if (iVar13 < 0) {
      uVar22 = 0x12db2;
LAB_0004e234:
      uVar25 = 0x859;
      iVar13 = 0;
      FUN_0002a784(*(undefined4 *)(iVar9 + 0x50),local_3c,local_40,local_44);
      goto LAB_0004c994;
    }
    local_4c = (int *)PyTuple_Pack(3,local_50,local_48,local_38);
    if (local_4c == (int *)0x0) {
      uVar22 = 0x12db6;
      local_4c = (int *)0x0;
      goto LAB_0004e234;
    }
    iVar13 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar19,local_4c,0);
    FUN_00026bb0/*=Py_DECREF*/(iVar19);
    FUN_00026bb0/*=Py_DECREF*/(local_4c);
    local_4c = (int *)0x0;
    if (iVar13 == 0) {
      uVar22 = 0x12dbb;
      goto LAB_0004e234;
    }
    iVar19 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar13);
    FUN_00026bb0/*=Py_DECREF*/(iVar13);
    if (iVar19 < 0) {
      uVar22 = 0x12dbf;
      goto LAB_0004e234;
    }
    if (iVar19 == 0) {
      uVar22 = 0x12dc7;
      uVar25 = PyThreadState_Get();
      FUN_00027110(uVar25,local_50,local_48,local_38);
      local_50 = (int *)0x0;
      local_48 = (int *)0x0;
      local_38 = (int *)0x0;
      goto LAB_0004e234;
    }
    FUN_00027104/*=Py_XDECREF*/(local_50);
    local_50 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_38);
    local_38 = (int *)0x0;
    FUN_0002a784(*(undefined4 *)(iVar9 + 0x50),local_3c,local_40,local_44);
  }
  else {
    if (DAT_0015e258/*=******************* No.%s *******************\n*/ == &_Py_NoneStruct) {
LAB_0004dfd4:
      local_4c = (int *)PyNumber_Remainder(puVar17,piVar15);
    }
    else {
      iVar23 = piVar15[1];
      iVar13 = FUN_00029378(*(undefined4 *)(iVar23 + 0x54),0x10000000);
      if ((iVar13 != 0) && (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar23,&PyUnicode_Type), iVar13 == 0))
      goto LAB_0004dfd4;
      local_4c = (int *)PyUnicode_Format(puVar17,piVar15);
    }
    piVar14 = local_48;
    if (local_4c == (int *)0x0) {
      uVar22 = 0x12d2c;
      local_4c = (int *)0x0;
      goto LAB_0004e11c;
    }
    local_38 = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_38 = (int *)piVar14[3], local_38 != (int *)0x0)) {
      piVar21 = (int *)piVar14[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar21);
      piVar14 = local_48;
      local_48 = piVar21;
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
    }
    if (local_38 == (int *)0x0) {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,local_4c);
    }
    else {
      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_38);
    local_38 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_4c);
    local_4c = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x12d3b;
      goto LAB_0004e11c;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    local_48 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar8,DAT_0015e15c/*=write*/);
    if (local_48 == (int *)0x0) {
      uVar22 = 0x12d47;
LAB_0004e270:
      uVar25 = 0x85b;
      goto LAB_0004e120;
    }
    local_4c = (int *)PyTuple_New(3);
    if (local_4c == (int *)0x0) {
      uVar22 = 0x12d49;
      goto LAB_0004e270;
    }
    FUN_00027a8c/*=Py_INCREF*/(local_c8);
    local_4c[3] = (int)local_c8;
    FUN_00027a8c/*=Py_INCREF*/(local_c4);
    local_4c[4] = (int)local_c4;
    FUN_00027a8c/*=Py_INCREF*/(local_bc);
    uVar22 = DAT_0015e25c/*=%s\n%s\n%s\n*/;
    local_4c[5] = (int)local_bc;
    local_38 = (int *)PyUnicode_Format(uVar22);
    if (local_38 == (int *)0x0) {
      uVar22 = 0x12d54;
      local_38 = (int *)0x0;
      goto LAB_0004e270;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_4c);
    piVar14 = local_48;
    local_4c = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_4c = (int *)piVar14[3], local_4c != (int *)0x0)) {
      piVar21 = (int *)piVar14[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar21);
      piVar14 = local_48;
      local_48 = piVar21;
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
    }
    if (local_4c == (int *)0x0) {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,local_38);
    }
    else {
      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    local_4c = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_38);
    local_38 = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x12d64;
      goto LAB_0004e270;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    piVar14 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar8,DAT_0015e15c/*=write*/);
    local_48 = piVar14;
    if (piVar14 == (int *)0x0) {
      uVar22 = 0x12d70;
LAB_0004e294:
      uVar25 = 0x85c;
      goto LAB_0004e120;
    }
    local_38 = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar14[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_38 = (int *)piVar14[3], local_38 != (int *)0x0)) {
      piVar21 = (int *)piVar14[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar21);
      piVar14 = local_48;
      local_48 = piVar21;
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
    }
    if (local_38 == (int *)0x0) {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,DAT_0015e260/*=*******************  END  *******************\n\n\n*/);
    }
    else {
      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_38);
    local_38 = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x12d7e;
      goto LAB_0004e294;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    piVar14 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar8,DAT_0015e264/*=flush*/);
    local_48 = piVar14;
    if (piVar14 == (int *)0x0) {
      uVar22 = 0x12d8a;
LAB_0004e2a8:
      uVar25 = 0x85d;
      goto LAB_0004e120;
    }
    local_38 = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar14[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_38 = (int *)piVar14[3], local_38 != (int *)0x0)) {
      piVar21 = (int *)piVar14[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar21);
      piVar14 = local_48;
      local_48 = piVar21;
      FUN_00026bb0/*=Py_DECREF*/(piVar14);
    }
    if (local_38 == (int *)0x0) {
      local_50 = (int *)FUN_0004adcc(local_48);
    }
    else {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_38);
    local_38 = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x12d98;
      goto LAB_0004e2a8;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_3c);
    local_3c = 0;
    FUN_00027104/*=Py_XDECREF*/(local_40);
    local_40 = 0;
    FUN_00027104/*=Py_XDECREF*/(local_44);
    local_44 = 0;
    local_44 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar19,DAT_0015d1cc,0);
    FUN_00026bb0/*=Py_DECREF*/(iVar19);
    if (local_44 == 0) {
      uVar25 = 0x859;
      uVar22 = 0x12de1;
      iVar13 = 0;
      goto LAB_0004c994;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_44);
    local_44 = 0;
  }
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e26c && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e268
     ) {
    if (DAT_0015e270 == (int *)0x0) {
      local_48 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      local_48 = DAT_0015e270;
    }
  }
  else {
    local_48 = (int *)FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e268);
  }
  if (local_48 == (int *)0x0) {
    uVar25 = 0x860;
    uVar22 = 0x12df7;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  local_50 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_48,DAT_0015e274/*=array*/);
  if (local_50 == (int *)0x0) {
    uVar25 = 0x860;
    uVar22 = 0x12df9;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_48);
  piVar14 = local_50;
  local_48 = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_50[1],&PyMethod_Type);
  if ((iVar13 != 0) && (local_48 = (int *)piVar14[3], local_48 != (int *)0x0)) {
    piVar21 = (int *)piVar14[2];
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(piVar21);
    piVar14 = local_50;
    local_50 = piVar21;
    FUN_00026bb0/*=Py_DECREF*/(piVar14);
  }
  if (local_48 == (int *)0x0) {
    local_38 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,piVar7);
  }
  else {
    local_38 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_50,local_48,piVar7);
  }
  FUN_00027104/*=Py_XDECREF*/(local_48);
  local_48 = (int *)0x0;
  if (local_38 == (int *)0x0) {
    uVar25 = 0x860;
    uVar22 = 0x12e08;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = (int *)0x0;
  iVar13 = FUN_00027ea4(piVar2,local_38);
  if (iVar13 == -1) {
    uVar25 = 0x860;
    uVar22 = 0x12e0b;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (int *)0x0;
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e27c && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e278
     ) {
    if (DAT_0015e280 == (int *)0x0) {
      local_50 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      local_50 = DAT_0015e280;
    }
  }
  else {
    local_50 = (int *)FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e278);
  }
  if (local_50 == (int *)0x0) {
    uVar25 = 0x861;
    uVar22 = 0x12e15;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  local_48 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015e284/*=stack*/);
  if (local_48 == (int *)0x0) {
    uVar25 = 0x861;
    uVar22 = 0x12e17;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  piVar14 = local_48;
  local_50 = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyMethod_Type);
  if ((iVar13 != 0) && (local_50 = (int *)piVar14[3], local_50 != (int *)0x0)) {
    piVar21 = (int *)piVar14[2];
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(piVar21);
    piVar14 = local_48;
    local_48 = piVar21;
    FUN_00026bb0/*=Py_DECREF*/(piVar14);
  }
  if (local_50 == (int *)0x0) {
    local_38 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,piVar2);
  }
  else {
    local_38 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_48,local_50,piVar2);
  }
  FUN_00027104/*=Py_XDECREF*/(local_50);
  local_50 = (int *)0x0;
  if (local_38 == (int *)0x0) {
    uVar25 = 0x861;
    uVar22 = 0x12e26;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_48);
  piVar14 = local_38;
  local_48 = (int *)0x0;
  FUN_00027104/*=Py_XDECREF*/(local_f0);
  local_38 = (int *)0x0;
  FUN_00027a8c/*=Py_INCREF*/(piVar7);
  FUN_00026bb0/*=Py_DECREF*/(piVar5);
  piVar5 = piVar7;
  if (piVar2[2] == -1) {
    local_f0 = piVar14;
    iVar13 = 0;
    uVar25 = 0x865;
    uVar22 = 0x12e3d;
    goto LAB_0004c994;
  }
  if (1 < piVar2[2]) {
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e28c &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015e288) {
      if (DAT_0015e290 == (int *)0x0) {
        local_38 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/();
        local_38 = DAT_0015e290;
      }
    }
    else {
      local_38 = (int *)FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e288);
    }
    if (local_38 == (int *)0x0) {
      local_f0 = piVar14;
      uVar25 = 0x866;
      uVar22 = 0x12e48;
      iVar13 = 0;
    }
    else {
      local_48 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_38,DAT_0015cc10/*=max*/);
      if (local_48 == (int *)0x0) {
        local_f0 = piVar14;
        uVar25 = 0x866;
        uVar22 = 0x12e4a;
        iVar13 = 0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(local_38);
        local_38 = (int *)0x0;
        local_38 = (int *)PyTuple_New(1);
        if (local_38 == (int *)0x0) {
          local_f0 = piVar14;
          uVar25 = 0x866;
          uVar22 = 0x12e4d;
          iVar13 = 0;
        }
        else {
          FUN_00027a8c/*=Py_INCREF*/(piVar14);
          local_38[3] = (int)piVar14;
          local_50 = (int *)PyDict_New();
          if (local_50 == (int *)0x0) {
            local_f0 = piVar14;
            uVar25 = 0x866;
            uVar22 = 0x12e52;
            iVar13 = 0;
          }
          else {
            iVar13 = PyDict_SetItem(local_50,DAT_0015e294/*=axis*/,DAT_0015cc98);
            if (iVar13 < 0) {
              local_f0 = piVar14;
              iVar13 = 0;
              uVar25 = 0x866;
              uVar22 = 0x12e54;
            }
            else {
              local_4c = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(local_48,local_38,local_50);
              if (local_4c == (int *)0x0) {
                local_f0 = piVar14;
                uVar25 = 0x866;
                uVar22 = 0x12e55;
                iVar13 = 0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(local_48);
                local_48 = (int *)0x0;
                FUN_00026bb0/*=Py_DECREF*/(local_38);
                local_38 = (int *)0x0;
                FUN_00026bb0/*=Py_DECREF*/(local_50);
                local_50 = (int *)0x0;
                if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e29c &&
                    *(int *)(DAT_0015da8c + 0x10) == DAT_0015e298) {
                  if (DAT_0015e2a0 == (int *)0x0) {
                    local_50 = (int *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd0c/*=np*/);
                  }
                  else {
                    FUN_00027a8c/*=Py_INCREF*/();
                    local_50 = DAT_0015e2a0;
                  }
                }
                else {
                  local_50 = (int *)FUN_000283f4(DAT_0015dd0c/*=np*/,&DAT_0015e298);
                }
                if (local_50 == (int *)0x0) {
                  local_f0 = piVar14;
                  uVar25 = 0x866;
                  uVar22 = 0x12e5a;
                  iVar13 = 0;
                }
                else {
                  local_38 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015cc18/*=min*/);
                  if (local_38 == (int *)0x0) {
                    local_f0 = piVar14;
                    uVar25 = 0x866;
                    uVar22 = 0x12e5c;
                    iVar13 = 0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                    local_50 = (int *)0x0;
                    local_50 = (int *)PyTuple_New(1);
                    if (local_50 == (int *)0x0) {
                      local_f0 = piVar14;
                      uVar25 = 0x866;
                      uVar22 = 0x12e5f;
                      iVar13 = 0;
                    }
                    else {
                      FUN_00027a8c/*=Py_INCREF*/(piVar14);
                      local_50[3] = (int)piVar14;
                      local_48 = (int *)PyDict_New();
                      if (local_48 == (int *)0x0) {
                        local_f0 = piVar14;
                        uVar25 = 0x866;
                        uVar22 = 0x12e64;
                        iVar13 = 0;
                      }
                      else {
                        iVar13 = PyDict_SetItem(local_48,DAT_0015e294/*=axis*/,DAT_0015cc98);
                        if (iVar13 < 0) {
                          local_f0 = piVar14;
                          iVar13 = 0;
                          uVar25 = 0x866;
                          uVar22 = 0x12e66;
                        }
                        else {
                          local_54 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(local_38,local_50,local_48);
                          if (local_54 != (int *)0x0) {
                            FUN_00026bb0/*=Py_DECREF*/(local_38);
                            local_38 = (int *)0x0;
                            FUN_00026bb0/*=Py_DECREF*/(local_50);
                            local_50 = (int *)0x0;
                            FUN_00026bb0/*=Py_DECREF*/(local_48);
                            local_48 = (int *)0x0;
                            local_48 = (int *)PyNumber_Subtract(local_4c,local_54);
                            if (local_48 == (int *)0x0) {
                              local_f0 = piVar14;
                              uVar25 = 0x866;
                              uVar22 = 0x12e6c;
                              iVar13 = 0;
                              local_48 = (int *)0x0;
                              goto LAB_0004c994;
                            }
                            FUN_00026bb0/*=Py_DECREF*/(local_4c);
                            local_4c = (int *)0x0;
                            FUN_00026bb0/*=Py_DECREF*/(local_54);
                            piVar10 = local_48;
                            local_54 = (int *)0x0;
                            FUN_00027104/*=Py_XDECREF*/(local_d0);
                            local_48 = (int *)0x0;
                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015e2a4/*=Mesh_diff Max - Min: \n*/);
                            piVar24 = DAT_0015e2a4/*=Mesh_diff Max - Min: \n*/;
                            FUN_00027104/*=Py_XDECREF*/(local_c0);
                            local_48 = DAT_0015db00;
                            FUN_00027a8c/*=Py_INCREF*/();
                            local_54 = DAT_0015cc98;
                            FUN_00027a8c/*=Py_INCREF*/();
                            piVar11 = local_48;
                            FUN_00027104/*=Py_XDECREF*/(local_b4);
                            piVar21 = local_54;
                            local_48 = (int *)0x0;
                            FUN_00027104/*=Py_XDECREF*/(local_b0);
                            local_54 = (int *)0x0;
                            iVar19 = piVar10[1];
                            iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyList_Type);
                            local_c0 = piVar24;
                            if ((iVar13 == 0) &&
                               (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar19,&PyTuple_Type), iVar13 == 0)) {
                              local_54 = (int *)PyObject_GetIter(piVar10);
                              if (local_54 == (int *)0x0) {
                                local_b4 = piVar11;
                                local_d0 = piVar10;
                                local_f0 = piVar14;
                                uVar25 = 0x869;
                                local_b0 = piVar21;
                                uVar22 = 0x12e98;
                                iVar13 = 0;
                                goto LAB_0004c994;
                              }
                              local_8c = *(code **)(local_54[1] + 0x70);
                              if (local_8c == (code *)0x0) {
                                local_b0 = piVar21;
                                local_b4 = piVar11;
                                local_d0 = piVar10;
                                local_f0 = piVar14;
                                uVar25 = 0x869;
                                uVar22 = 0x12e9a;
                                iVar13 = 0;
                                goto LAB_0004c994;
                              }
                              iVar13 = -1;
                            }
                            else {
                              local_54 = piVar10;
                              iVar13 = 0;
                              FUN_00027a8c/*=Py_INCREF*/(piVar10);
                              local_8c = (code *)0x0;
                            }
                            local_b4 = piVar11;
                            local_b0 = piVar21;
LAB_0004e90c:
                            piVar11 = local_54;
                            piVar21 = local_a8;
                            if (local_8c == (code *)0x0) {
                              iVar19 = FUN_00027688/*=Py_IS_TYPE*/(local_54[1],&PyList_Type);
                              if (iVar19 == 0) {
                                if (piVar11[2] <= iVar13) goto LAB_0004eca4;
                                local_48 = (int *)piVar11[iVar13 + 3];
                              }
                              else {
                                if (piVar11[2] <= iVar13) goto LAB_0004eca4;
                                local_48 = *(int **)(piVar11[3] + iVar13 * 4);
                              }
                              iVar13 = iVar13 + 1;
                              FUN_00027a8c/*=Py_INCREF*/();
                            }
                            else {
                              local_48 = (int *)(*local_8c)(local_54);
                              if (local_48 == (int *)0x0) goto code_r0x0004ec78;
                            }
                            piVar11 = local_48;
                            local_a8 = local_48;
                            FUN_00027104/*=Py_XDECREF*/(piVar21);
                            local_48 = (int *)0x0;
                            iVar9 = piVar11[1];
                            iVar19 = FUN_00027688/*=Py_IS_TYPE*/(iVar9,&PyList_Type);
                            if ((iVar19 == 0) &&
                               (iVar19 = FUN_00027688/*=Py_IS_TYPE*/(iVar9,&PyTuple_Type), iVar19 == 0)) {
                              local_48 = (int *)PyObject_GetIter(piVar11);
                              if (local_48 == (int *)0x0) {
                                local_d0 = piVar10;
                                local_f0 = piVar14;
                                uVar25 = 0x86a;
                                uVar22 = 0x12ec9;
                                iVar13 = 0;
                                goto LAB_0004c994;
                              }
                              local_88 = *(code **)(local_48[1] + 0x70);
                              if (local_88 == (code *)0x0) {
                                local_d0 = piVar10;
                                local_f0 = piVar14;
                                uVar25 = 0x86a;
                                uVar22 = 0x12ecb;
                                iVar13 = 0;
                                goto LAB_0004c994;
                              }
                              iVar19 = -1;
                            }
                            else {
                              iVar19 = 0;
                              local_48 = piVar11;
                              FUN_00027a8c/*=Py_INCREF*/(piVar11);
                              local_88 = (code *)0x0;
                            }
                            do {
                              piVar11 = local_48;
                              piVar21 = local_b8;
                              if (local_88 == (code *)0x0) {
                                iVar9 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyList_Type);
                                if (iVar9 == 0) {
                                  if (piVar11[2] <= iVar19) goto LAB_0004f5e8;
                                  local_4c = (int *)piVar11[iVar19 + 3];
                                }
                                else {
                                  if (piVar11[2] <= iVar19) goto LAB_0004f5e8;
                                  local_4c = *(int **)(piVar11[3] + iVar19 * 4);
                                }
                                iVar19 = iVar19 + 1;
                                FUN_00027a8c/*=Py_INCREF*/();
                              }
                              else {
                                local_4c = (int *)(*local_88)(local_48);
                                if (local_4c == (int *)0x0) goto code_r0x0004f5bc;
                              }
                              piVar11 = local_4c;
                              local_b8 = local_4c;
                              FUN_00027104/*=Py_XDECREF*/(piVar21);
                              local_4c = (int *)0x0;
                              local_4c = (int *)FUN_00027698(piVar11,DAT_0015e24c/*=+.3f*/);
                              if (local_4c == (int *)0x0) {
                                local_d0 = piVar10;
                                local_f0 = piVar14;
                                uVar25 = 0x86b;
                                uVar22 = 0x12ef6;
                                iVar13 = 0;
                                goto LAB_0004c994;
                              }
                              local_50 = (int *)PyUnicode_Concat(DAT_0015e250/*=\t*/,local_4c);
                              if (local_50 == (int *)0x0) {
                                local_d0 = piVar10;
                                local_f0 = piVar14;
                                uVar25 = 0x86b;
                                uVar22 = 0x12ef8;
                                iVar13 = 0;
                                goto LAB_0004c994;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_4c);
                              local_4c = (int *)0x0;
                              local_4c = (int *)PyNumber_InPlaceAdd(local_c0,local_50);
                              if (local_4c == (int *)0x0) {
                                local_d0 = piVar10;
                                local_f0 = piVar14;
                                uVar25 = 0x86b;
                                uVar22 = 0x12efb;
                                iVar13 = 0;
                                local_4c = (int *)0x0;
                                goto LAB_0004c994;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_50);
                              piVar21 = local_4c;
                              local_50 = (int *)0x0;
                              FUN_00026bb0/*=Py_DECREF*/(local_c0);
                              local_4c = (int *)0x0;
                              iVar9 = FUN_00027688/*=Py_IS_TYPE*/(piVar11[1],&PyLong_Type);
                              if (iVar9 == 0) {
                                piVar11 = (int *)PyNumber_Absolute(piVar11);
                              }
                              else if (piVar11[2] < 0) {
                                piVar11 = (int *)FUN_00027a50(piVar11);
                              }
                              else {
                                FUN_00027a8c/*=Py_INCREF*/();
                              }
                              local_4c = piVar11;
                              if (piVar11 == (int *)0x0) {
                                local_d0 = piVar10;
                                local_f0 = piVar14;
                                uVar25 = 0x86c;
                                local_c0 = piVar21;
                                uVar22 = 0x12f08;
                                iVar13 = 0;
                                goto LAB_0004c994;
                              }
                              local_50 = (int *)PyNumber_InPlaceAdd(local_b4,piVar11);
                              if (local_50 == (int *)0x0) {
                                local_d0 = piVar10;
                                local_f0 = piVar14;
                                uVar25 = 0x86c;
                                local_c0 = piVar21;
                                uVar22 = 0x12f0a;
                                iVar13 = 0;
                                local_50 = (int *)0x0;
                                goto LAB_0004c994;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_4c);
                              piVar11 = local_50;
                              local_4c = (int *)0x0;
                              FUN_00026bb0/*=Py_DECREF*/(local_b4);
                              local_50 = (int *)0x0;
                              piVar24 = (int *)FUN_0002a030(local_b0,DAT_0015ccc4,1);
                              if (piVar24 == (int *)0x0) {
                                local_b4 = piVar11;
                                uVar25 = 0x86d;
                                uVar22 = 0x12f17;
                                iVar13 = 0;
                                local_f0 = piVar14;
                                local_d0 = piVar10;
                                local_c0 = piVar21;
                                local_50 = (int *)0x0;
                                goto LAB_0004c994;
                              }
                              local_50 = piVar24;
                              FUN_00026bb0/*=Py_DECREF*/(local_b0);
                              local_50 = (int *)0x0;
                              local_b4 = piVar11;
                              local_c0 = piVar21;
                              local_b0 = piVar24;
                            } while( true );
                          }
                          local_f0 = piVar14;
                          uVar25 = 0x866;
                          uVar22 = 0x12e67;
                          iVar13 = 0;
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
    goto LAB_0004c994;
  }
LAB_0004f928:
  local_f0 = piVar14;
LAB_0004ca38:
  local_4c = (int *)FUN_00029ee4(piVar1,DAT_0015cc98,0);
  piVar26 = piVar8;
  piVar5 = piVar7;
  if (local_4c == (int *)0x0) {
    uVar22 = 0x130a0;
    uVar25 = 0x879;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  iVar13 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
  if (iVar13 < 0) goto LAB_00051484;
  FUN_00026bb0/*=Py_DECREF*/(local_4c);
  local_4c = (int *)0x0;
  if (iVar13 != 0) {
    piVar8 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
    local_48 = piVar8;
    if (piVar8 == (int *)0x0) {
      uVar22 = 0x130ad;
      uVar25 = 0x87a;
      iVar13 = 0;
      goto LAB_0004c994;
    }
    local_50 = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar8[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_50 = (int *)piVar8[3], local_50 != (int *)0x0)) {
      piVar15 = (int *)piVar8[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar15);
      piVar8 = local_48;
      local_48 = piVar15;
      FUN_00026bb0/*=Py_DECREF*/(piVar8);
    }
    if (local_50 == (int *)0x0) {
      local_4c = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,DAT_0015e2b8/*=M84*/);
    }
    else {
      local_4c = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_50);
    local_50 = (int *)0x0;
    if (local_4c == (int *)0x0) {
      uVar22 = 0x130bb;
      uVar25 = 0x87a;
      iVar13 = 0;
      goto LAB_0004c994;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_4c);
  }
  local_4c = (int *)0x0;
  goto LAB_0004b980;
code_r0x0004ec78:
  iVar13 = PyErr_Occurred();
  if (iVar13 != 0) {
    iVar13 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar13,PyExc_StopIteration);
    if (iVar13 == 0) {
      local_d0 = piVar10;
      local_f0 = piVar14;
      uVar25 = 0x869;
      uVar22 = 0x12eb5;
      iVar13 = 0;
      goto LAB_0004c994;
    }
    PyErr_Clear();
  }
LAB_0004eca4:
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (int *)0x0;
  local_48 = (int *)PyObject_RichCompare(local_b0,DAT_0015cc98,4);
  if (local_48 == (int *)0x0) {
    local_d0 = piVar10;
    local_f0 = piVar14;
    uVar25 = 0x86f;
    uVar22 = 0x12f43;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  iVar13 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
  if (iVar13 < 0) {
    local_d0 = piVar10;
    iVar13 = 0;
    local_f0 = piVar14;
    uVar25 = 0x86f;
    uVar22 = 0x12f44;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_48);
  local_48 = (int *)0x0;
  if (iVar13 == 0) {
    piVar21 = DAT_0015db00;
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015db00);
    local_54 = piVar21;
  }
  else {
    piVar21 = (int *)PyNumber_TrueDivide(local_b4,local_b0);
    if (piVar21 == (int *)0x0) {
      local_d0 = piVar10;
      local_f0 = piVar14;
      uVar25 = 0x86f;
      uVar22 = 0x12f47;
      iVar13 = 0;
      local_48 = (int *)0x0;
      goto LAB_0004c994;
    }
    local_48 = (int *)0x0;
    local_54 = piVar21;
  }
  piVar21 = local_54;
  FUN_00027104/*=Py_XDECREF*/(local_cc);
  local_54 = (int *)0x0;
  local_54 = (int *)PyTuple_New(2);
  if (local_54 == (int *)0x0) {
    local_d0 = piVar10;
    local_f0 = piVar14;
    uVar25 = 0x871;
    local_cc = piVar21;
    uVar22 = 0x12f5a;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00027a8c/*=Py_INCREF*/(iVar3);
  iVar13 = DAT_0015d428/*=a*/;
  local_54[3] = iVar3;
  FUN_00027a8c/*=Py_INCREF*/(iVar13);
  uVar22 = DAT_0015cc34;
  local_54[4] = DAT_0015d428/*=a*/;
  local_48 = (int *)FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar22,local_54,0);
  if (local_48 == (int *)0x0) {
    local_d0 = piVar10;
    local_f0 = piVar14;
    uVar25 = 0x871;
    local_cc = piVar21;
    uVar22 = 0x12f62;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (int *)0x0;
  iVar19 = FUN_00027f4c(local_48,DAT_0015e238/*=__exit__*/);
  if (iVar19 == 0) {
    local_d0 = piVar10;
    local_f0 = piVar14;
    uVar25 = 0x871;
    local_cc = piVar21;
    uVar22 = 0x12f65;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  piVar11 = (int *)FUN_00027f4c(local_48,DAT_0015e23c/*=__enter__*/);
  local_50 = piVar11;
  if (piVar11 == (int *)0x0) {
    uVar22 = 0x12f67;
LAB_0004f964:
    iVar13 = 0;
    FUN_00026bb0/*=Py_DECREF*/(iVar19);
    local_d0 = piVar10;
    local_f0 = piVar14;
    uVar25 = 0x871;
    local_cc = piVar21;
    goto LAB_0004c994;
  }
  local_4c = (int *)0x0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar11[1],&PyMethod_Type);
  if ((iVar13 != 0) && (local_4c = (int *)piVar11[3], local_4c != (int *)0x0)) {
    piVar24 = (int *)piVar11[2];
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(piVar24);
    piVar11 = local_50;
    local_50 = piVar24;
    FUN_00026bb0/*=Py_DECREF*/(piVar11);
  }
  if (local_4c == (int *)0x0) {
    local_54 = (int *)FUN_0004adcc(local_50);
  }
  else {
    local_54 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
  }
  FUN_00027104/*=Py_XDECREF*/(local_4c);
  local_4c = (int *)0x0;
  if (local_54 == (int *)0x0) {
    uVar22 = 0x12f75;
    goto LAB_0004f964;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_50);
  local_50 = local_54;
  local_54 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_48);
  local_48 = (int *)0x0;
  iVar9 = _PyThreadState_UncheckedGet();
  FUN_00029e44(iVar9,&local_44,&local_40,&local_3c);
  piVar26 = local_50;
  FUN_00027104/*=Py_XDECREF*/(piVar8);
  local_50 = (int *)0x0;
  local_48 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar26,DAT_0015e15c/*=write*/);
  puVar17 = DAT_0015e2a8/*=***************** Max - Min (Summary till %s) ***********...*/;
  if (local_48 == (int *)0x0) {
    uVar22 = 0x12f8e;
LAB_0004f6e4:
    uVar25 = 0x872;
LAB_0004f6e8:
    FUN_00027104/*=Py_XDECREF*/(local_54);
    local_54 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_38);
    local_38 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_50);
    local_50 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(0);
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    local_4c = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CAL_LOOP",uVar22,
                 uVar25,"klippy/extras/prtouch_v3_wrapper.py");
    iVar13 = FUN_00027aa8(iVar9,&local_50,&local_48,&local_4c);
    if (iVar13 < 0) {
      uVar22 = 0x13050;
LAB_0004f810:
      iVar13 = 0;
      FUN_0002a784(*(undefined4 *)(iVar9 + 0x50),local_44,local_40,local_3c);
      local_d0 = piVar10;
      local_f0 = piVar14;
      uVar25 = 0x871;
      local_cc = piVar21;
      goto LAB_0004c994;
    }
    local_54 = (int *)PyTuple_Pack(3,local_50,local_48,local_4c);
    if (local_54 == (int *)0x0) {
      uVar22 = 0x13054;
      local_54 = (int *)0x0;
      goto LAB_0004f810;
    }
    iVar13 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar19,local_54,0);
    FUN_00026bb0/*=Py_DECREF*/(iVar19);
    FUN_00026bb0/*=Py_DECREF*/(local_54);
    local_54 = (int *)0x0;
    if (iVar13 == 0) {
      uVar22 = 0x13059;
      goto LAB_0004f810;
    }
    iVar19 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar13);
    FUN_00026bb0/*=Py_DECREF*/(iVar13);
    if (iVar19 < 0) {
      uVar22 = 0x1305d;
      goto LAB_0004f810;
    }
    if (iVar19 == 0) {
      uVar22 = 0x13065;
      uVar25 = PyThreadState_Get();
      FUN_00027110(uVar25,local_50,local_48,local_4c);
      local_50 = (int *)0x0;
      local_4c = (int *)0x0;
      local_48 = (int *)0x0;
      goto LAB_0004f810;
    }
    FUN_00027104/*=Py_XDECREF*/(local_50);
    local_50 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    local_4c = (int *)0x0;
    FUN_0002a784(*(undefined4 *)(iVar9 + 0x50),local_44,local_40,local_3c);
  }
  else {
    if (DAT_0015e2a8/*=***************** Max - Min (Summary till %s) ***********...*/ == &_Py_NoneStruct) {
LAB_0004f66c:
      local_54 = (int *)PyNumber_Remainder(puVar17,piVar15);
    }
    else {
      iVar23 = piVar15[1];
      iVar13 = FUN_00029378(*(undefined4 *)(iVar23 + 0x54),0x10000000);
      if ((iVar13 != 0) && (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar23,&PyUnicode_Type), iVar13 == 0))
      goto LAB_0004f66c;
      local_54 = (int *)PyUnicode_Format(puVar17,piVar15);
    }
    piVar8 = local_48;
    if (local_54 == (int *)0x0) {
      uVar22 = 0x12f90;
      local_54 = (int *)0x0;
      goto LAB_0004f6e4;
    }
    local_4c = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_4c = (int *)piVar8[3], local_4c != (int *)0x0)) {
      piVar15 = (int *)piVar8[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar15);
      piVar8 = local_48;
      local_48 = piVar15;
      FUN_00026bb0/*=Py_DECREF*/(piVar8);
    }
    if (local_4c == (int *)0x0) {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,local_54);
    }
    else {
      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    local_4c = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_54);
    local_54 = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x12f9f;
      goto LAB_0004f6e4;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    local_48 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar26,DAT_0015e15c/*=write*/);
    if (local_48 == (int *)0x0) {
      uVar22 = 0x12fab;
LAB_0004f858:
      uVar25 = 0x873;
      goto LAB_0004f6e8;
    }
    local_54 = (int *)PyTuple_New(3);
    if (local_54 == (int *)0x0) {
      uVar22 = 0x12fad;
      goto LAB_0004f858;
    }
    FUN_00027a8c/*=Py_INCREF*/(piVar16);
    local_54[3] = (int)piVar16;
    FUN_00027a8c/*=Py_INCREF*/(local_ec);
    local_54[4] = local_ec;
    FUN_00027a8c/*=Py_INCREF*/(piVar1);
    uVar22 = DAT_0015e2ac/*=extrude_temp=%s, bed_temp=%s, motor_enable=%s\n\n*/;
    local_54[5] = (int)piVar1;
    local_4c = (int *)PyUnicode_Format(uVar22);
    if (local_4c == (int *)0x0) {
      uVar22 = 0x12fb8;
      local_4c = (int *)0x0;
      goto LAB_0004f858;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_54);
    piVar8 = local_48;
    local_54 = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_54 = (int *)piVar8[3], local_54 != (int *)0x0)) {
      piVar15 = (int *)piVar8[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar15);
      piVar8 = local_48;
      local_48 = piVar15;
      FUN_00026bb0/*=Py_DECREF*/(piVar8);
    }
    if (local_54 == (int *)0x0) {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,local_4c);
    }
    else {
      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_54);
    local_54 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_4c);
    local_4c = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x12fc8;
      goto LAB_0004f858;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    local_48 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar26,DAT_0015e15c/*=write*/);
    puVar17 = DAT_0015e2b0/*=%s\n*/;
    if (local_48 == (int *)0x0) {
      uVar22 = 0x12fd4;
LAB_0004f87c:
      uVar25 = 0x874;
      goto LAB_0004f6e8;
    }
    if (DAT_0015e2b0/*=%s\n*/ == &_Py_NoneStruct) {
LAB_0004f694:
      local_4c = (int *)PyNumber_Remainder(puVar17,local_c0);
    }
    else {
      iVar23 = local_c0[1];
      iVar13 = FUN_00029378(*(undefined4 *)(iVar23 + 0x54),0x10000000);
      if ((iVar13 != 0) && (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar23,&PyUnicode_Type), iVar13 == 0))
      goto LAB_0004f694;
      local_4c = (int *)PyUnicode_Format(puVar17,local_c0);
    }
    piVar8 = local_48;
    if (local_4c == (int *)0x0) {
      uVar22 = 0x12fd6;
      local_4c = (int *)0x0;
      goto LAB_0004f87c;
    }
    local_54 = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_54 = (int *)piVar8[3], local_54 != (int *)0x0)) {
      piVar15 = (int *)piVar8[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar15);
      piVar8 = local_48;
      local_48 = piVar15;
      FUN_00026bb0/*=Py_DECREF*/(piVar8);
    }
    if (local_54 == (int *)0x0) {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,local_4c);
    }
    else {
      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_54);
    local_54 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_4c);
    local_4c = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x12fe5;
      goto LAB_0004f87c;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    local_48 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar26,DAT_0015e15c/*=write*/);
    puVar17 = DAT_0015e2b4/*=Average error: %.3f\n*/;
    if (local_48 == (int *)0x0) {
      uVar22 = 0x12ff1;
LAB_0004f898:
      uVar25 = 0x875;
      goto LAB_0004f6e8;
    }
    if (DAT_0015e2b4/*=Average error: %.3f\n*/ == &_Py_NoneStruct) {
LAB_0004f6b0:
      local_4c = (int *)PyNumber_Remainder(puVar17,piVar21);
    }
    else {
      iVar23 = piVar21[1];
      iVar13 = FUN_00029378(*(undefined4 *)(iVar23 + 0x54),0x10000000);
      if ((iVar13 != 0) && (iVar13 = FUN_00027688/*=Py_IS_TYPE*/(iVar23,&PyUnicode_Type), iVar13 == 0))
      goto LAB_0004f6b0;
      local_4c = (int *)PyUnicode_Format(puVar17,piVar21);
    }
    piVar8 = local_48;
    if (local_4c == (int *)0x0) {
      uVar22 = 0x12ff3;
      local_4c = (int *)0x0;
      goto LAB_0004f898;
    }
    local_54 = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(local_48[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_54 = (int *)piVar8[3], local_54 != (int *)0x0)) {
      piVar15 = (int *)piVar8[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar15);
      piVar8 = local_48;
      local_48 = piVar15;
      FUN_00026bb0/*=Py_DECREF*/(piVar8);
    }
    if (local_54 == (int *)0x0) {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,local_4c);
    }
    else {
      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_54);
    local_54 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_4c);
    local_4c = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x13002;
      goto LAB_0004f898;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    piVar8 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar26,DAT_0015e15c/*=write*/);
    local_48 = piVar8;
    if (piVar8 == (int *)0x0) {
      uVar22 = 0x1300e;
LAB_0004f8b4:
      uVar25 = 0x876;
      goto LAB_0004f6e8;
    }
    local_4c = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar8[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_4c = (int *)piVar8[3], local_4c != (int *)0x0)) {
      piVar15 = (int *)piVar8[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar15);
      piVar8 = local_48;
      local_48 = piVar15;
      FUN_00026bb0/*=Py_DECREF*/(piVar8);
    }
    if (local_4c == (int *)0x0) {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,DAT_0015e260/*=*******************  END  *******************\n\n\n*/);
    }
    else {
      local_50 = (int *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    local_4c = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x1301c;
      goto LAB_0004f8b4;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    piVar8 = (int *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(piVar26,DAT_0015e264/*=flush*/);
    local_48 = piVar8;
    if (piVar8 == (int *)0x0) {
      uVar22 = 0x13028;
LAB_0004f8c8:
      uVar25 = 0x877;
      goto LAB_0004f6e8;
    }
    local_4c = (int *)0x0;
    iVar13 = FUN_00027688/*=Py_IS_TYPE*/(piVar8[1],&PyMethod_Type);
    if ((iVar13 != 0) && (local_4c = (int *)piVar8[3], local_4c != (int *)0x0)) {
      piVar15 = (int *)piVar8[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(piVar15);
      piVar8 = local_48;
      local_48 = piVar15;
      FUN_00026bb0/*=Py_DECREF*/(piVar8);
    }
    if (local_4c == (int *)0x0) {
      local_50 = (int *)FUN_0004adcc(local_48);
    }
    else {
      local_50 = (int *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
    }
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    local_4c = (int *)0x0;
    if (local_50 == (int *)0x0) {
      uVar22 = 0x13036;
      goto LAB_0004f8c8;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_48);
    local_48 = (int *)0x0;
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (int *)0x0;
    FUN_00027104/*=Py_XDECREF*/(local_44);
    local_44 = 0;
    FUN_00027104/*=Py_XDECREF*/(local_40);
    local_40 = 0;
    FUN_00027104/*=Py_XDECREF*/(local_3c);
    local_3c = 0;
    local_3c = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar19,DAT_0015d1cc,0);
    FUN_00026bb0/*=Py_DECREF*/(iVar19);
    if (local_3c == 0) {
      local_cc = piVar21;
      local_d0 = piVar10;
      local_f0 = piVar14;
      uVar25 = 0x871;
      uVar22 = 0x1307f;
      iVar13 = 0;
      goto LAB_0004c994;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = 0;
  }
  local_d0 = piVar10;
  local_cc = piVar21;
  piVar8 = piVar26;
  goto LAB_0004f928;
code_r0x0004f5bc:
  iVar19 = PyErr_Occurred();
  if (iVar19 != 0) {
    iVar19 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar19,PyExc_StopIteration);
    if (iVar19 == 0) {
      local_d0 = piVar10;
      local_f0 = piVar14;
      uVar25 = 0x86a;
      uVar22 = 0x12ee6;
      iVar13 = 0;
      goto LAB_0004c994;
    }
    PyErr_Clear();
  }
LAB_0004f5e8:
  FUN_00026bb0/*=Py_DECREF*/(local_48);
  local_48 = (int *)0x0;
  piVar21 = (int *)PyNumber_InPlaceAdd(local_c0,DAT_0015e1b0/*=\n*/);
  if (piVar21 == (int *)0x0) {
    local_d0 = piVar10;
    local_f0 = piVar14;
    uVar25 = 0x86e;
    uVar22 = 0x12f2d;
    iVar13 = 0;
    local_48 = (int *)0x0;
    goto LAB_0004c994;
  }
  local_48 = piVar21;
  FUN_00026bb0/*=Py_DECREF*/(local_c0);
  local_48 = (int *)0x0;
  local_c0 = piVar21;
  goto LAB_0004e90c;
LAB_00051484:
  uVar22 = 0x130a2;
  uVar25 = 0x879;
  iVar13 = 0;
  goto LAB_0004c994;
code_r0x0004d468:
  iVar13 = PyErr_Occurred();
  if (iVar13 != 0) {
    iVar13 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar13,PyExc_StopIteration);
    if (iVar13 == 0) {
      local_e0 = piVar8;
      local_dc = piVar14;
      uVar22 = 0x12c0c;
      uVar25 = 0x851;
      iVar13 = 0;
      goto LAB_0004c994;
    }
    PyErr_Clear();
  }
LAB_0004d494:
  FUN_00026bb0/*=Py_DECREF*/(local_54);
  local_54 = (int *)0x0;
  local_54 = (int *)PyNumber_Add(local_c8,DAT_0015e1b0/*=\n*/);
  if (local_54 == (int *)0x0) {
    local_e0 = piVar8;
    local_dc = piVar14;
    uVar22 = 0x12c8f;
    uVar25 = 0x855;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  local_38 = (int *)PyNumber_Add(local_c4,DAT_0015e1b0/*=\n*/);
  if (local_38 == (int *)0x0) {
    local_e0 = piVar8;
    local_dc = piVar14;
    uVar22 = 0x12c91;
    uVar25 = 0x855;
    iVar13 = 0;
    goto LAB_0004c994;
  }
  local_48 = (int *)PyNumber_Add(local_bc,DAT_0015e1b0/*=\n*/);
  if (local_48 == (int *)0x0) {
    local_e0 = piVar8;
    local_dc = piVar14;
    uVar22 = 0x12c93;
    uVar25 = 0x855;
    iVar13 = 0;
    local_48 = (int *)0x0;
    goto LAB_0004c994;
  }
  piVar10 = local_54;
  FUN_00026bb0/*=Py_DECREF*/(local_c8);
  piVar21 = local_38;
  local_54 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_c4);
  piVar14 = local_48;
  local_38 = (int *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(local_bc);
  local_bc = piVar14;
  local_48 = (int *)0x0;
  local_c4 = piVar21;
  local_e0 = piVar8;
  local_c8 = piVar10;
  goto LAB_0004ce50;
}

