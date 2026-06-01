/* FUN_00026bb0 @ 00026bb0 — 1800s budget, took ~0s */

void FUN_00026bb0(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  *param_1 = iVar1 + -1;
  if (iVar1 + -1 != 0) {
    return;
  }
  _Py_Dealloc();
  return;
}

