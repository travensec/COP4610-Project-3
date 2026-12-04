#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "imager.h"

#define MAX_OPEN_FILES 10  //spec says max 10 open files

bool is_file_open(uint32_t dir_cluster, const char *name);
bool dir_has_open_files(uint32_t dir_cluster);

void cmd_open(FAT32 *fs, const char *name, const char *flag);
void cmd_close(FAT32 *fs, const char *name);
void cmd_lsof(void);
void cmd_lseek(FAT32 *fs, const char *name, const char *offset_str);
void cmd_read(FAT32 *fs, const char *name, const char *size_str);
void cmd_write(FAT32 *fs, const char *name, const char *text);