#ifndef ADC_H
#define ADC_H

#include <stdint.h>

/* structs that match the file exactly - pack(1) so there's no padding gaps.
   without this the 16 byte record becomes 20 in memory and everything breaks */
#pragma pack(push, 1)

/* the 24 byte header at the start of the file */
typedef struct {
    uint32_t magic;
    uint16_t version;
    uint16_t channel_count;
    uint32_t record_count;
    uint32_t sample_rate_hz;
    uint8_t  reserved[8];
} FileHeader;

/* one 16 byte record, same order as the file */
typedef struct {
    float    timestamp;
    uint8_t  channel_id;
    uint16_t raw_value;
    int16_t  temperature;
    uint8_t  status_flags;
    uint32_t sequence_number;
    uint8_t  reserved[2];
} RawRecord;

#pragma pack(pop)

/* my own sample struct in memory - not packed because i'm not reading into this */
typedef struct {
    float    timestamp;
    uint8_t  channel_id;
    uint16_t raw_value;
    float    voltage;
    int16_t  temperature;
    uint8_t  status_flags;
    uint32_t sequence_number;
} ADCSample;

/* stats for one channel - separate counts for each fault type */
typedef struct {
    uint32_t count;
    double   mean_voltage;
    double   min_voltage;
    double   max_voltage;
    double   std_voltage;
    uint32_t overvoltage_count;
    uint32_t undervoltage_count;
    uint32_t sensor_fault_count;
    uint32_t oor_count;
} ChannelStats;

/* one sequence gap - stores what was expected vs what was found */
typedef struct {
    uint32_t expected_seq;
    uint32_t found_seq;
    uint32_t gap_size;
    float    timestamp;
} SequenceGap;

#define ADC_MAGIC        0xADC1BEEFu
#define ADC_VREF         3.3
#define ADC_MAX_RAW      4095.0
#define ADC_CHANNELS     4
#define ADC_OVERVOLTAGE  3.0
#define ADC_UNDERVOLTAGE 0.3
#define STATUS_FAULT     0x01
#define STATUS_OUTRANGE  0x02
#define MAX_GAPS         64

/* analysis functions (in adc.c) */
double adc_raw_to_voltage(uint16_t raw_value);
void adc_convert_all(ADCSample *samples, uint32_t count);
void adc_compute_channel_stats(const ADCSample *samples, uint32_t count,
                               ChannelStats stats[ADC_CHANNELS]);
uint32_t adc_check_integrity(const ADCSample *samples, uint32_t count,
                             SequenceGap *gaps, int max_gaps);

#endif
