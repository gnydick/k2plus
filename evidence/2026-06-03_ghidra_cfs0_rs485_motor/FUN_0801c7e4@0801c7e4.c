/* FUN_0801c7e4 @ 0801c7e4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0801c7e4(void)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  
  iVar2 = _DAT_0801c96c;
  iVar1 = _DAT_0801c94c;
  if (*(char *)(_DAT_0801c96c + 2) != *(char *)(_DAT_0801c94c + 4)) {
    if (*(char *)(_DAT_0801c94c + 4) == '\x02') {
      *(undefined1 *)(DAT_0801c968 + 8) = 0;
      FUN_0801e4e2();
    }
    FUN_0802cd4c(s_box_status__0801c96f + 1);
    switch(*(undefined1 *)(iVar2 + 2)) {
    case 0:
      pcVar3 = s_STATE_IDLE_0801c97c;
      break;
    case 1:
      pcVar3 = s_STATE_PRELOAD_0801c988;
      break;
    case 2:
      pcVar3 = s_STATE_PRINT_0801c998;
      break;
    case 3:
      pcVar3 = s_STATE_RELOAD_0801c9a8;
      break;
    case 4:
      pcVar3 = s_STATE_ERROR_0801c9b8;
      break;
    case 5:
      pcVar3 = s_STATE_TEST_0801c9c8;
      break;
    default:
      pcVar3 = s_unknown_0801c9d4;
    }
    FUN_0802cd4c(pcVar3);
  }
  *(undefined1 *)(iVar1 + 4) = *(undefined1 *)(iVar2 + 2);
  return;
}

