/* FUN_00026af0 @ 00026af0 — 1800s budget, took ~0s */

int FUN_00026af0(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_00026ad8(DAT_0015cbfc,param_1);
  if (iVar1 == 0) {
    PyErr_Format(PyExc_NameError,"name \'%U\' is not defined",param_1);
  }
  return iVar1;
}

