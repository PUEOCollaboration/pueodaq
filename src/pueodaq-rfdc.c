#include "pueodaq-rfdc.h"

#ifdef HAVE_UNIVRFDC

#include <stdio.h>
#include "xrfdc.h"
#include "pueodaq.h"
#include "pueodaq-private.h"

// we could create one XRFdc thingamajig per DAQ if we really wanted to, but we're not gonna do that right now
// since we have no use case for that...
static _Thread_local surf_t target_surf;
const uint32_t rfdc_base = 0x200000;


static void rfdc_daq_write (void * dev, uint32_t address, uint32_t value, uint32_t mask);
static uint32_t rfdc_daq_read (void * dev, uint32_t address);


static XRFdc rfdc = {
  .io = &(struct metal_io_region){
    .read_function = rfdc_daq_read,
    .write_function = rfdc_daq_write
  }
};

static XRFdc_Config rfdc_config =
{
  .ADCType = 1,
  .ADCSysRefSource = 1,
  .DACSysRefSource = 1,
  .IPType = 2,
  .SiRevision = 1,
  .DACTile_Config = {
    { //DAC0
      .Enable = 1,
      .SamplingRate = 0.5,
      .RefClkFreq = 500,
      .FabClkFreq = 31.25,
      .FeedbackDiv = 10,
      .OutputDiv = 1,
      .RefClkDiv = 1,
      .MaxSampleRate = 7,
      .NumSlices = 2,
      .DACBlock_Analog_Config = {
        { .BlockAvailable = 1, .MixMode = 2 },
        { .MixMode = 2 },
        { .MixMode = 2 },
        { .MixMode = 2 }
      },
      .DACBlock_Digital_Config = {
        { .DataWidth = 16, .InterpolationMode = 1, .MixerType = 1},
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3}
      }
    },
    { //DAC1
      .SamplingRate = 6.4,
      .RefClkFreq = 6400,
      .FabClkFreq = 0,
      .FeedbackDiv = 10,
      .OutputDiv = 1,
      .RefClkDiv = 1,
      .MaxSampleRate = 8.92,
      .NumSlices = 2,
      .DACBlock_Analog_Config = {
        { .MixMode = 2 },
        { .MixMode = 2 },
        { .MixMode = 2 },
        { .MixMode = 2 }
      },
      .DACBlock_Digital_Config = {
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3}
      }
    },
    { //DAC2
      .SamplingRate = 6.4,
      .RefClkFreq = 6400,
      .FabClkFreq = 0,
      .FeedbackDiv = 10,
      .OutputDiv = 1,
      .RefClkDiv = 1,
      .MaxSampleRate = 8.92,
      .NumSlices = 2,
      .DACBlock_Analog_Config = {
        { .MixMode = 2 },
        { .MixMode = 2 },
        { .MixMode = 2 },
        { .MixMode = 2 }
      },
      .DACBlock_Digital_Config = {
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3}
      }
    },
    { //DAC3
      .SamplingRate = 6.4,
      .RefClkFreq = 6400,
      .FabClkFreq = 0,
      .FeedbackDiv = 10,
      .OutputDiv = 1,
      .RefClkDiv = 1,
      .MaxSampleRate = 8.92,
      .NumSlices = 2,
      .DACBlock_Analog_Config = {
        { .MixMode = 2 },
        { .MixMode = 2 },
        { .MixMode = 2 },
        { .MixMode = 2 }
      },
      .DACBlock_Digital_Config = {
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3},
        { .DataWidth = 16,  .MixerType = 3}
      }
    },
  },

  .ADCTile_Config = {
    { //ADC0
      .Enable = 1,
      .SamplingRate = 3.0,
      .RefClkFreq = 3000,
      .FabClkFreq = 375,
      .FeedbackDiv = 36,
      .OutputDiv = 1,
      .RefClkDiv = 1,
      .MaxSampleRate = 5,
      .NumSlices = 2,
      .ADCBlock_Analog_Config = {
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 }
      },
      .ADCBlock_Digital_Config = {
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 1, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 0, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 1, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 0, .MixerType = 1 },
      }
    },
    { //ADC1
      .Enable = 1,
      .PLLEnable = 1,
      .SamplingRate = 3.0,
      .RefClkFreq = 375,
      .FabClkFreq = 375,
      .FeedbackDiv = 24,
      .OutputDiv = 3,
      .RefClkDiv = 1,
      .MaxSampleRate = 5,
      .NumSlices = 2,
      .ADCBlock_Analog_Config = {
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 }
      },
      .ADCBlock_Digital_Config = {
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 1, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 0, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 1, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 0, .MixerType = 1 },
      }
    },
    { //ADC2
      .Enable = 1,
      .SamplingRate = 3.0,
      .RefClkFreq = 3000,
      .FabClkFreq = 375,
      .FeedbackDiv = 36,
      .OutputDiv = 1,
      .RefClkDiv = 1,
      .MaxSampleRate = 5,
      .NumSlices = 2,
      .ADCBlock_Analog_Config = {
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 }
      },
      .ADCBlock_Digital_Config = {
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 1, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 0, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 1, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 0, .MixerType = 1 },
      }
    },
    { //ADC3
      .Enable = 1,
      .SamplingRate = 3.0,
      .RefClkFreq = 3000,
      .FabClkFreq = 375,
      .FeedbackDiv = 36,
      .OutputDiv = 1,
      .RefClkDiv = 1,
      .MaxSampleRate = 5,
      .NumSlices = 2,
      .ADCBlock_Analog_Config = {
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 },
        { .BlockAvailable = 1, .MixMode = 2 }
      },
      .ADCBlock_Digital_Config = {
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 1, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 0, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 1, .MixerType = 1 },
        { .DataWidth = 8, .DecimationMode = 1, .FifoEnable = 0, .MixerType = 1 },
      }
    }
  }
};


uint32_t rfdc_daq_read (void * dev, uint32_t address)
{
  uint32_t base = rfdc_base + SURF_BASE(target_surf.link, target_surf.slot);
  uint32_t val = (uint32_t) -1;
  int r = pueo_daq_read((pueo_daq_t*) dev, base + address, &val);
  if (r)
  {
    //boohoo
    printf("pueo_daq_read failed (%d) in rfdc_daq_read. You're gonna get 0xffffffffed\n", r);
  }
  return val;
}

void rfdc_daq_write (void * dev, uint32_t address, uint32_t value, uint32_t mask)
{
  // my eyes! the mask does nothing!
  (void) mask;

  uint32_t base = rfdc_base + SURF_BASE(target_surf.link, target_surf.slot);
  int r = pueo_daq_write((pueo_daq_t*) dev, base + address, value);
  if (r)
  {
    printf("pueo_daq_write failed (%d) in rfdc_daq_write.\n", r);
    //boohoo
  }
}


int pueo_rfdc_init(pueo_daq_t * daq)
{
  if (daq->rfdc_init) return 0;

  rfdc.io->dev = (void*) daq;
  int r =  XRFdc_CfgInitialize(&rfdc, &rfdc_config);
  if (r)
  {
    fprintf(stderr,"Biscuits, XRFdc_CfgInitialize failed (got %d).\n", r);
  }
  else 
  {
    daq->rfdc_init = 1;
  }

  return r;
}


int pueo_rfdc_read_cal_coeffs( surf_t surf, uint32_t t, uint32_t b, uint32_t c,  uint32_t coeffs[static 8])
{
  target_surf = surf;
  return XRFdc_GetCalCoefficients(&rfdc, t, b,c, (XRFdc_Calibration_Coefficients*) coeffs);
}




#else

//stub implementations
int pueo_rfdc_init(pueo_daq_t * daq)
{
  (void) daq;
  return 0;
}

int pueo_rfdc_read_cal_coeffs(surf_t surf, uint32_t t, uint32_t b, uint32_t c, uint32_t coeffs[static 8])
{
  (void) daq;
  (void) surf;
  (void) t;
  (void) b;
  (void) c;
  (void) out;
  return 0;
}



#endif



int pueo_daq_dump_cal_coeffs(FILE *f, const pueo_cal_coeffs_t * c)
{

  int ret = fprintf(f, "CAL CONSTANTS for L%dS%d at %lu.%09lu (%f seconds elapsed)\n", c->surf_link, c->surf_slot,  c->readout_time.tv_sec, c->readout_time.tv_nsec, c->readout_elapsed);
  for (int ch = 0; ch < 8; ch++)
  {
    if ( 0 == ( c->ch_mask & (1 << ch))) continue;


    ret += fprintf(f,"  CH%d:   OCB1     OCB2      GCB    TSCB\n", ch);
    for (int adc = 0; adc < 8; adc++)
    {
      ret += fprintf(f,"       %04x    %04x    %04x    %04x\n", c->chan[ch].OCB[0][adc], c->chan[ch].OCB[1][adc], c->chan[ch].GCB[adc], c->chan[ch].TSCB[adc]);
    }
  }

  return ret;
}

int pueo_daq_fill_cal_coeffs(pueo_daq_t* daq, int surf_link, int surf_slot, uint8_t ch_mask, pueo_cal_coeffs_t * coeffs)
{
  if (!coeffs || !daq) return -1;
  if (!daq->rfdc_init) pueo_rfdc_init(daq);

  coeffs->ch_mask = ch_mask;
  coeffs->surf_link = surf_link;
  coeffs->surf_slot = surf_link;

  clock_gettime(CLOCK_REALTIME, &coeffs->readout_time);
  for (int tile = 0; tile < 4; tile++)
  {
    for (int block = 0; block < 2; block ++)
    {
      int ch = tile * 2 + block ; //maybe?

      if (ch_mask & (1 << ch))
      {
        pueo_rfdc_read_cal_coeffs( (surf_t) { .link = surf_link, .slot = surf_slot }, tile, block, 0, coeffs->chan[ch].OCB[0]);
        pueo_rfdc_read_cal_coeffs( (surf_t) { .link = surf_link, .slot = surf_slot }, tile, block, 1, coeffs->chan[ch].OCB[1]);
        pueo_rfdc_read_cal_coeffs( (surf_t) { .link = surf_link, .slot = surf_slot }, tile, block, 2, coeffs->chan[ch].GCB);
        pueo_rfdc_read_cal_coeffs( (surf_t) { .link = surf_link, .slot = surf_slot }, tile, block, 2, coeffs->chan[ch].TSCB);
      }
    }
  }
  struct timespec end_times; 
  clock_gettime(CLOCK_REALTIME, &end_times);
  coeffs->readout_elapsed = end_times.tv_sec - coeffs->readout_time.tv_sec + 1e-9 * ( end_times.tv_nsec - coeffs->readout_time.tv_nsec);

  return 0;

}
