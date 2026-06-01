/* FUN_0001e21c @ 0001e21c */

undefined4 FUN_0001e21c(void)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  puVar4 = &DAT_00156374;
  while( true ) {
    puVar5 = (undefined4 *)puVar4[-5];
    if (puVar5 == (undefined4 *)0x0) {
      return 0;
    }
    if (*(char *)(puVar4 + -1) == '\0' && *(char *)((int)puVar4 + -3) == '\0') {
      uVar1 = PyBytes_FromStringAndSize(puVar4[-4],puVar4[-3] + -1);
    }
    else if (*(char *)((int)puVar4 + -2) == '\0') {
      if (puVar4[-2] == 0) {
        uVar1 = PyUnicode_FromStringAndSize(puVar4[-4],puVar4[-3] + -1);
      }
      else {
        uVar1 = PyUnicode_Decode();
      }
    }
    else {
      uVar1 = PyUnicode_InternFromString();
    }
    piVar3 = (int *)puVar4[-5];
    *puVar5 = uVar1;
    if (*piVar3 == 0) break;
    puVar4 = puVar4 + 5;
    iVar2 = PyObject_Hash();
    if (iVar2 == -1) {
      return 0xffffffff;
    }
  }
  return 0xffffffff;
}

