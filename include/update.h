#pragma once

#include <stdint.h>
#include "imager.h"

uint32_t write_file_data(FAT32 *fs, uint32_t *first_cluster, uint32_t offset,
    const uint8_t *data, uint32_t len);
void cmd_mv(FAT32 *fs, const char *src, const char *dest);