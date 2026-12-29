/* vec_io.h
 * Small helpers shared by the C tests: read the .hex vector files made by gen_vectors.py.
 * One 16-bit hex number per line (two's complement).
 */
#ifndef VEC_IO_H
#define VEC_IO_H

#include <stdint.h>
#include <stdio.h>

#define VEC_MAX_BLOCKS 1000  /* the biggest set (random1000) has 1000 blocks */

/* Read a .hex file. Returns how many numbers were read, or -1 if the file could not be opened. */
static inline int vec_read_hex(const char *path, int16_t *buffer, int max_count)
{
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        printf("cannot open %s\n", path);
        return -1;
    }
    int count = 0;
    unsigned int value;
    while (count < max_count && fscanf(f, "%x", &value) == 1) {
        buffer[count++] = (int16_t)(uint16_t)value;   /* two's complement -> signed */
    }
    fclose(f);
    return count;
}

#endif
