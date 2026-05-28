/* prtouch_delay_us @ 0001002c */

/* WARNING: Unknown calling convention */

void prtouch_delay_us(uint32_t us)

{
  uint32_t uVar1;
  uint32_t j;
  
  if (us == 0) {
    return;
  }
  uVar1 = 0;
  do {
    j = 10;
    do {
      j = j - 1;
    } while (j != 0);
    uVar1 = uVar1 + 1;
  } while (uVar1 != us);
  return;
}

