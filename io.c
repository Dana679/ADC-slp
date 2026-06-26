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
    return IO_OK;
}
