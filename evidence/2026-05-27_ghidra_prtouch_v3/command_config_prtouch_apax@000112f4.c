/* command_config_prtouch_apax @ 000112f4 */

/* WARNING: Unknown calling convention */

void command_config_prtouch_apax(uint32_t *args)

{
  pr_apax.oid = *args;
  pr_apax.oid_estp = args[1];
  return;
}

