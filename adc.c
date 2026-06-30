#include "adc.h"
#include "stats.h"
#include <stdlib.h>

/* turn a raw 0-4095 reading into volts.
   12 bit adc: 0 = 0V, 4095 = 3.3V, so voltage = raw/4095 * 3.3.
   have to use 4095.0 (float) or integer division just gives 0 */
double adc_raw_to_voltage(uint16_t raw_value)
{
    return ((double)raw_value / ADC_MAX_RAW) * ADC_VREF;
}

/* fill in the voltage for every sample */
void adc_convert_all(ADCSample *samples, uint32_t count)
{
    ADCSample *end = samples + count;
    for (ADCSample *p = samples; p < end; ++p) {
        p->voltage = (float)adc_raw_to_voltage(p->raw_value);
    }
}
