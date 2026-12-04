#pragma once

#include "imager.h"

void delete_entry(FAT32 *fs, long offset);
void cmd_rm(FAT32 *fs, const char *name);
void cmd_rmdir(FAT32 *fs, const char *name);