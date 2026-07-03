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

/* work out mean/min/max/std for each channel, AND count separate fault types.
   grab one channel's voltages into a temp buffer then use the stats functions */
void adc_compute_channel_stats(const ADCSample *samples, uint32_t count,
                               ChannelStats stats[ADC_CHANNELS])
{
    /* buffer big enough if every sample was the same channel */
    double *buf = malloc((size_t)count * sizeof(double));
    if (buf == NULL) {
        /* no memory - just zero everything so we still get output */
        for (int c = 0; c < ADC_CHANNELS; ++c) {
            stats[c].count = 0;
            stats[c].mean_voltage = stats[c].min_voltage = 0.0;
            stats[c].max_voltage = stats[c].std_voltage = 0.0;
            stats[c].overvoltage_count = 0;
            stats[c].undervoltage_count = 0;
            stats[c].sensor_fault_count = 0;
            stats[c].oor_count = 0;
        }
        return;
    }

    for (int ch = 0; ch < ADC_CHANNELS; ++ch) {
        size_t n = 0;
        uint32_t over = 0, under = 0, sensor = 0, oor = 0;
        const ADCSample *end = samples + count;
        
        for (const ADCSample *p = samples; p < end; ++p) {
            if (p->channel_id == ch) {
                buf[n++] = p->voltage;
                
                if (p->voltage > ADC_OVERVOLTAGE) over++;
                if (p->voltage < ADC_UNDERVOLTAGE) under++;
                if ((p->status_flags & STATUS_FAULT) != 0) sensor++;
                if ((p->status_flags & STATUS_OUTRANGE) != 0) oor++;
            }
        }

        stats[ch].count              = (uint32_t)n;
        stats[ch].mean_voltage       = stats_mean(buf, n);
        stats[ch].min_voltage        = stats_min(buf, n);
        stats[ch].max_voltage        = stats_max(buf, n);
        stats[ch].std_voltage        = stats_std_dev(buf, n);
        stats[ch].overvoltage_count  = over;
        stats[ch].undervoltage_count = under;
        stats[ch].sensor_fault_count = sensor;
        stats[ch].oor_count          = oor;
    }

    free(buf);   /* done with the temp buffer */
}

/* check the sequence numbers go up by 1 each time.
   if not it means a record got lost or came out of order.
   returns how many gaps were found and fills the gaps array */
uint32_t adc_check_integrity(const ADCSample *samples, uint32_t count,
                             SequenceGap *gaps, int max_gaps)
{
    uint32_t gap_count = 0;
    if (count < 2 || gaps == NULL) return 0;

    for (uint32_t i = 1; i < count; ++i) {
        uint32_t prev = samples[i - 1].sequence_number;
        uint32_t curr = samples[i].sequence_number;
        if (curr != prev + 1) {
            if (gap_count < (uint32_t)max_gaps) {
                gaps[gap_count].expected_seq = prev + 1;
                gaps[gap_count].found_seq    = curr;
                gaps[gap_count].gap_size     = curr - (prev + 1);
                gaps[gap_count].timestamp    = samples[i].timestamp;
                gap_count++;
            }
        }
    }
    return gap_count;
}
