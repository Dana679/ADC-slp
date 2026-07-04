#include "adc.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>

/* main just runs the steps in order. no actual analysis in here (its in adc.c) */
int main(int argc, char *argv[])
{
    /* need the filename as an argument. argv[0] is the program name */
    if (argc != 2) {
        printf("usage: %s <adc_sensor_log.bin>\n", argv[0]);
        return 1;
    }
    const char *input_path = argv[1];

    /* load + check the file */
    ADCSample *samples = NULL;
    uint32_t   count   = 0;
    FileHeader header;
    IoStatus status = io_load_file(input_path, &samples, &count, &header);
    if (status != IO_OK) {
        printf("error: %s\n", io_status_message(status));
        return 1;
    }
    printf("loaded %u records from %s\n", count, input_path);

    /* do the analysis */
    adc_convert_all(samples, count);

    ChannelStats stats[ADC_CHANNELS];
    adc_compute_channel_stats(samples, count, stats);

    SequenceGap gaps[MAX_GAPS];
    uint32_t gap_count = adc_check_integrity(samples, count, gaps, MAX_GAPS);

    /* print a quick summary to the screen */
    printf("\ndone. results:\n");
    for (int c = 0; c < ADC_CHANNELS; ++c) {
        printf("  ch%d: %u samples, mean %.3fV, min %.3fV, max %.3fV, std %.3f\n",
               c, stats[c].count, stats[c].mean_voltage, stats[c].min_voltage,
               stats[c].max_voltage, stats[c].std_voltage);
    }
    if (gap_count == 0)
        printf("  sequence: all good\n");
    else
        printf("  sequence: %u problem(s), first at seq %u\n",
               gap_count, gaps[0].found_seq);

    /* write the results file */
    if (io_write_results("results.txt", &header, stats, gaps, gap_count) != 0) {
        printf("error: couldnt write results.txt\n");
        free(samples);
        return 1;
    }
    printf("\nsaved to results.txt\n");

    /* free the memory before we finish */
    free(samples);
    samples = NULL;
    return 0;
}
