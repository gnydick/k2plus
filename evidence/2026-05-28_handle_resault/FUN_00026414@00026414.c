/* FUN_00026414 @ 00026414 (depth 0) */

bool FUN_00026414(undefined *param_1,undefined *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  
  if (param_1 != param_2) {
    iVar2 = *(int *)(param_1 + 0xac);
    if (iVar2 == 0) {
      do {
        if (param_1 == (undefined *)0x0) {
          return param_2 == &PyBaseObject_Type;
        }
        param_1 = *(undefined **)(param_1 + 0x80);
      } while (param_1 != param_2);
      return true;
    }
    iVar1 = 0;
    puVar3 = (undefined4 *)(iVar2 + 0xc);
    while( true ) {
      if (*(int *)(iVar2 + 8) <= iVar1) {
        return false;
      }
      if ((undefined *)*puVar3 == param_2) break;
      iVar1 = iVar1 + 1;
      puVar3 = puVar3 + 1;
    }
  }
  return true;
}

