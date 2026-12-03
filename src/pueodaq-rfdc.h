#ifndef PUEODAQ_RFDC
#define PUEODAQ_RFDC


// for now we assume one instance only
// this could be relaxed if we want to but... meh

#include "daqregs.h"

#pragma GCC visibility push (hidden)

int pueo_rfdc_init(pueo_daq_t * daq);
int pueo_rfdc_read_cal_coeffs(surf_t surf, uint32_t tile, uint32_t block_id, uint32_t cal_block, uint32_t coeffs [static 8]);


#pragma GCC visibility pop

#endif

