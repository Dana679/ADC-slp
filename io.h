#ifndef IO_H
#define IO_H

#include "adc.h"

/* file reading + writing lives here */

/* error codes for loading the file */
typedef enum {
    IO_OK = 0,
    IO_ERR_OPEN,        /* couldnt open the file */
    IO_ERR_HEADER,      /* file too small for a header */
    IO_ERR_MAGIC,       /* wrong magic number */
    IO_ERR_EMPTY,       /* header says 0 records */
    IO_ERR_ALLOC,       /* malloc failed */
    IO_ERR_TRUNCATED    /* file ended early, less records than it said */
} IoStatus;

/* opens the file, checks the header, mallocs the array, reads all records.
   caller has to free() the array afterwards */
IoStatus io_load_file(const char *path,
                      ADCSample **out_samples,
                      uint32_t *out_count,
                      FileHeader *out_header);

const char *io_status_message(IoStatus status);   /* text for an error code */

/* writes results.txt. returns 0 if ok, non-zero if the file wouldnt open */
int io_write_results(const char *path,
                     const FileHeader *header,
                     const ChannelStats stats[ADC_CHANNELS],
                     const SequenceGap *gaps,
                     uint32_t gap_count);

#endif
