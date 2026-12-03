#include "pueodaq.h"
#include <stdio.h>
#include <stdlib.h>


int main (int nargs, char ** args)
{
  int surf_link = nargs > 1 ? atoi(args[1]) : 0;
  int surf_slot = nargs > 2 ? atoi(args[2]) : 0;
  int ch_mask =   nargs > 3 ? atoi(args[3]) : 0xff;

  pueo_daq_config_t cfg = { PUEO_DAQ_CONFIG_DFLT } ;

  pueo_daq_t * daq = pueo_daq_init(&cfg);

  pueo_cal_coeffs_t c = {0};

  pueo_daq_fill_cal_coeffs(daq, surf_link, surf_slot, ch_mask, &c);
  pueo_daq_dump_cal_coeffs(stdout,&c);

  return 0;


}


