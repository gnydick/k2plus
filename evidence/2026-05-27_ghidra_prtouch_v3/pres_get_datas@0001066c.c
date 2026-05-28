/* pres_get_datas @ 0001066c */

/* WARNING: Unknown calling convention */

uint32_t pres_get_datas(int32_t ch)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint32_t j;
  uint32_t j_2;
  uint32_t j_1;
  uint32_t j_3;
  uint32_t j_4;
  
  if (pr_pres.use_adcx == 0) {
    gpio_out_write(pr_pres.clk_pin[ch].pin,0);
    j_1 = 10;
    do {
      j_1 = j_1 - 1;
    } while (j_1 != 0);
    iVar4 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
    if (iVar4 != 0) {
      uVar5 = pr_pres.buf_pres.dly_tick[ch];
      uVar3 = timer_read_time();
      if (uVar5 < uVar3) {
        uVar3 = uVar3 - uVar5;
      }
      if (uVar3 < 600000) {
        return 0x80000000;
      }
    }
    uVar2 = timer_read_time();
    j_2 = 10;
    pr_pres.buf_pres.dly_tick[ch] = uVar2;
    do {
      j_2 = j_2 - 1;
    } while (j_2 != 0);
    iVar4 = 0x1b;
    uVar3 = 0;
    do {
      gpio_out_write(pr_pres.clk_pin[ch].pin,1);
      j_3 = 10;
      do {
        j_3 = j_3 - 1;
      } while (j_3 != 0);
      uVar5 = gpio_in_read(pr_pres.sdi_pin[ch].pin);
      uVar3 = uVar3 * 2 + (uVar5 & 1);
      gpio_out_write(pr_pres.clk_pin[ch].pin,0);
      j_4 = 10;
      do {
        j_4 = j_4 - 1;
      } while (j_4 != 0);
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    uVar2 = uVar3 >> 3;
    if ((int)(uVar3 * 0x20) < 0) {
      return uVar2 | 0xff000000;
    }
  }
  else {
    iVar4 = 0x1f6;
    iVar1 = gpio_adc_sample(pr_pres.adc_pin[ch].chan);
    while ((iVar1 != 0 && (iVar4 = iVar4 + -1, iVar4 != 0))) {
      j = 10;
      do {
        j = j - 1;
      } while (j != 0);
      iVar1 = gpio_adc_sample(pr_pres.adc_pin[ch].chan);
    }
    uVar2 = gpio_adc_read(pr_pres.adc_pin[ch].chan);
  }
  return uVar2;
}

