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
#endif
