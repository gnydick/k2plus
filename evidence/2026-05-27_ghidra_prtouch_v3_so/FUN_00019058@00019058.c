/* FUN_00019058 @ 00019058 */

int FUN_00019058(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined **ppuVar4;
  
  ppuVar4 = &__DT_PLTGOT;
  piVar2 = &DAT_00155010;
  do {
    piVar3 = piVar2 + 1;
    if (*piVar2 == 0) {
      iVar1 = PyObject_SetAttr(DAT_0015cbf8,param_2,param_1);
      return iVar1 >> 0x1f;
    }
    iVar1 = entry(param_3);
    piVar2 = piVar3;
  } while (iVar1 == 0);
  PyErr_Format(*(undefined4 *)ppuVar4[0x9d],"Cannot overwrite C type %s",param_3);
  return -1;
}

