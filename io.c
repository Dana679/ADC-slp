#include "io.h"
#include <stdio.h>
#include <stdlib.h>

/* turn an error code into a message to print */
const char *io_status_message(IoStatus status)
{
    switch (status) {
        case IO_OK:            return "ok";
        case IO_ERR_OPEN:      return "could not open file";
        case IO_ERR_HEADER:    return "file too small for a header";
        case IO_ERR_MAGIC:     return "wrong magic number, not an adc file";
        case IO_ERR_EMPTY:     return "header says 0 records";
        case IO_ERR_ALLOC:     return "malloc failed";
        case IO_ERR_TRUNCATED: return "file is truncated";
        default:               return "unknown error";
    }
}

IoStatus io_load_file(const char *path,
                      ADCSample **out_samples,
                      uint32_t *out_count,
                      FileHeader *out_header)
{
    *out_samples = NULL;
    *out_count   = 0;

    /* "rb" = read binary. important - text mode would mess up the bytes */
    FILE *fp = fopen(path, "rb");
    if (fp == NULL) return IO_ERR_OPEN;

    /* read the header and check it */
    FileHeader header;
    if (fread(&header, sizeof(FileHeader), 1, fp) != 1) {
        fclose(fp);
        return IO_ERR_HEADER;
    }
    if (header.magic != ADC_MAGIC) {   /* make sure its actually our file */
        fclose(fp);
        return IO_ERR_MAGIC;
    }
    if (header.record_count == 0) {
        fclose(fp);
        return IO_ERR_EMPTY;
    }

    /* malloc the array using the count from the header */
    uint32_t n = header.record_count;
    ADCSample *samples = malloc((size_t)n * sizeof(ADCSample));
    if (samples == NULL) {
        fclose(fp);
        return IO_ERR_ALLOC;
    }

    /* read each 16 byte record into a packed RawRecord, then copy into my
       ADCSample. voltage stays 0 for now, i work it out later */
    for (uint32_t i = 0; i < n; ++i) {
        RawRecord raw;
        if (fread(&raw, sizeof(RawRecord), 1, fp) != 1) {
            free(samples);   /* file ended early - clean up first */
            fclose(fp);
            return IO_ERR_TRUNCATED;
        }
        samples[i].timestamp       = raw.timestamp;
        samples[i].channel_id      = raw.channel_id;
        samples[i].raw_value       = raw.raw_value;
        samples[i].voltage         = 0.0f;
        samples[i].temperature     = raw.temperature;
        samples[i].status_flags    = raw.status_flags;
        samples[i].sequence_number = raw.sequence_number;
    }

    fclose(fp);

    *out_samples = samples;   /* caller owns this now, has to free it */
    *out_count   = n;
    if (out_header) *out_header = header;
    return IO_OK;
}

int io_write_results(const char *path,
                     const FileHeader *header,
                     const ChannelStats stats[ADC_CHANNELS],
                     const SequenceGap *gaps,
                     uint32_t gap_count)
{
    FILE *fp = fopen(path, "w");
    if (fp == NULL) return 1;

    fprintf(fp, "ADC Sensor Log - Results\n");
    fprintf(fp, "========================\n\n");

    fprintf(fp, "Header\n");
    fprintf(fp, "  version      : %u\n", header->version);
    fprintf(fp, "  channels     : %u\n", header->channel_count);
    fprintf(fp, "  records      : %u\n", header->record_count);
    fprintf(fp, "  sample rate  : %u Hz\n\n", header->sample_rate_hz);

    fprintf(fp, "Per channel stats (volts)\n");
    fprintf(fp, "  CH  samples     mean      min      max   stddev\n");
    for (int c = 0; c < ADC_CHANNELS; ++c) {
        fprintf(fp, "  %d   %6u  %7.4f  %7.4f  %7.4f  %7.4f\n",
                c, stats[c].count, stats[c].mean_voltage, stats[c].min_voltage,
                stats[c].max_voltage, stats[c].std_voltage);
    }
    fprintf(fp, "\n");

    fprintf(fp, "Fault Counts\n");
    fprintf(fp, "  CH  Overvoltage  Undervoltage  Sensor Fault  Out of Range\n");
    for (int c = 0; c < ADC_CHANNELS; ++c) {
        fprintf(fp, "  %d   %11u  %12u  %12u  %12u\n",
                c, stats[c].overvoltage_count, stats[c].undervoltage_count,
                stats[c].sensor_fault_count, stats[c].oor_count);
    }
    fprintf(fp, "\n");

    fprintf(fp, "Sequence check\n");
    if (gap_count == 0) {
        fprintf(fp, "  all good, no gaps\n");
    } else {
        fprintf(fp, "  found %u problem(s)\n", gap_count);
        fprintf(fp, "  Expected Seq    Found Seq    Missing    At Time(s)\n");
        for (uint32_t i = 0; i < gap_count; ++i) {
            fprintf(fp, "  %12u  %11u  %9u  %12.4f\n",
                    gaps[i].expected_seq, gaps[i].found_seq,
                    gaps[i].gap_size, gaps[i].timestamp);
        }
    }

    fclose(fp);
    return 0;
}
