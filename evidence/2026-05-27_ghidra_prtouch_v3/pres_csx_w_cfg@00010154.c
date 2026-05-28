/* pres_csx_w_cfg @ 00010154 */

/* WARNING: Unknown calling convention */

uint32_t pres_csx_w_cfg(int32_t ch,uint32_t cfg_regs)

{
  uint8_t uVar1;
  int iVar2;
  uint uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint uVar6;
  uint32_t j;
  uint32_t j_12;
  uint32_t j_13;
  uint32_t j_7;
  uint32_t j_8;
  uint32_t j_1;
  uint32_t j_2;
  uint32_t j_3;
  uint32_t j_4;
  uint32_t j_5;
  uint32_t j_6;
  uint32_t j_9;
  uint32_t j_10;
  uint32_t j_11;
  
  gpio_out_write(pr_pres.clk_pin[ch].pin,0);
  j = 10;
  do {
    j = j - 1;
  } while (j != 0);
  iVar2 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
  if (iVar2 != 0) {
    uVar6 = pr_pres.buf_pres.dly_tick[ch];
    uVar3 = timer_read_time();
    if (uVar6 < uVar3) {
      uVar3 = uVar3 - uVar6;
    }
    if (uVar3 < 14400000) {
      return 0x80000000;
    }
  }
  uVar4 = timer_read_time();
  j_1 = 10;
  pr_pres.buf_pres.dly_tick[ch] = uVar4;
  do {
    j_1 = j_1 - 1;
  } while (j_1 != 0);
  iVar2 = 0x1d;
  uVar3 = 0;
  do {
    gpio_out_write(pr_pres.clk_pin[ch].pin,1);
    j_2 = 10;
    do {
      j_2 = j_2 - 1;
    } while (j_2 != 0);
    uVar6 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
    uVar3 = uVar3 * 2 + (uVar6 & 1);
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    j_3 = 10;
    do {
      j_3 = j_3 - 1;
    } while (j_3 != 0);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  uVar4 = uVar3 >> 5;
  if ((int)(uVar3 * 8) < 0) {
    uVar4 = uVar4 | 0xff000000;
  }
  uVar5 = gpio_out_setup((char)pr_pres.sdx_pin_val[ch],0);
  pr_pres.sdo_pin[ch].pin = uVar5;
  uVar3 = 0;
  do {
    gpio_out_write(pr_pres.clk_pin[ch].pin,1);
    j_4 = 10;
    do {
      j_4 = j_4 - 1;
    } while (j_4 != 0);
    gpio_out_write(pr_pres.sdo_pin[ch].pin,(uint)((0x65 << (uVar3 & 0xff)) << 0x19) >> 0x1f);
    j_5 = 10;
    do {
      j_5 = j_5 - 1;
    } while (j_5 != 0);
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    j_6 = 10;
    do {
      j_6 = j_6 - 1;
    } while (j_6 != 0);
    uVar3 = uVar3 + 1;
  } while (uVar3 != 7);
  gpio_out_write(pr_pres.clk_pin[ch].pin,1);
  j_7 = 10;
  do {
    j_7 = j_7 - 1;
  } while (j_7 != 0);
  gpio_out_write(pr_pres.clk_pin[ch].pin,0);
  j_8 = 10;
  do {
    j_8 = j_8 - 1;
  } while (j_8 != 0);
  uVar3 = 0;
  do {
    gpio_out_write(pr_pres.clk_pin[ch].pin,1);
    j_9 = 10;
    do {
      j_9 = j_9 - 1;
    } while (j_9 != 0);
    gpio_out_write(pr_pres.sdo_pin[ch].pin,((cfg_regs << (uVar3 & 0xff)) << 0x18) >> 0x1f);
    j_10 = 10;
    do {
      j_10 = j_10 - 1;
    } while (j_10 != 0);
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    j_11 = 10;
    do {
      j_11 = j_11 - 1;
    } while (j_11 != 0);
    uVar3 = uVar3 + 1;
  } while (uVar3 != 8);
  uVar1 = gpio_in_setup((char)pr_pres.sdx_pin_val[ch],1);
  pr_pres.sdi_pin[ch].pin = uVar1;
  gpio_out_write(pr_pres.clk_pin[ch].pin,1);
  j_12 = 10;
  do {
    j_12 = j_12 - 1;
  } while (j_12 != 0);
  gpio_out_write(pr_pres.clk_pin[ch].pin,0);
  j_13 = 10;
  do {
    j_13 = j_13 - 1;
  } while (j_13 != 0);
  uVar5 = timer_read_time();
  pr_pres.buf_pres.dly_tick[ch] = uVar5;
  return uVar4;
}

