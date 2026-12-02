#include "delete.h"
#include "create.h"
#include "fat.h"
#include "openfile.h"
#include <stdio.h>
#include <stdlib.h>

// Frees every cluster in a chain (sets each FAT entry to 0)
static void free_chain(FAT32 *fs, uint32_t cluster)
{
    while (!is_end_of_chain(cluster)) {
        uint32_t next = get_next_cluster(fs, cluster);  // read before clearing
        set_fat(fs, cluster, 0);
        cluster = next;
    }
}

// Marks a directory entry as deleted, plus any long-name entries right before it
static void delete_entry(FAT32 *fs, long offset)
{
    long data_start = cluster_offset(fs, 2);
    long cluster_start = offset - (offset - data_start) % cluster_size(fs);
    uint8_t deleted = ENTRY_FREE;
    DirEntry prev;

    fseek(fs->image, offset, SEEK_SET);
    fwrite(&deleted, 1, 1, fs->image);

    for (long p = offset - 32; p >= cluster_start; p -= 32) {
        fseek(fs->image, p, SEEK_SET);
        fread(&prev, sizeof(prev), 1, fs->image);
        if (prev.DIR_Attr != ATTR_LONG_NAME || prev.DIR_Name[0] == ENTRY_FREE)
            break;
        fseek(fs->image, p, SEEK_SET);
        fwrite(&deleted, 1, 1, fs->image);
    }
    fflush(fs->image);
}

// Deletes a file in the current directory (rm FILENAME)
void cmd_rm(FAT32 *fs, const char *name)
{
    DirEntry entry;
    long offset;

    if (!find_entry(fs, fs->current_dir_cluster, name, &entry, &offset)) {
        printf("rm: %s: No such file\n", name);
        return;
    }
    if (entry.DIR_Attr & ATTR_DIRECTORY) {
        printf("rm: %s: Is a directory\n", name);
        return;
    }
    if (is_file_open(fs->current_dir_cluster, name)) {
        printf("rm: %s: File is open\n", name);
        return;
    }
    free_chain(fs, entry_first_cluster(&entry));
    delete_entry(fs, offset);
}

// Deletes an empty directory in the current directory (rmdir DIRNAME)
void cmd_rmdir(FAT32 *fs, const char *name)
{
    DirEntry entry;
    long offset;
    size_t count;

    if (name[0] == '.') {
        printf("rmdir: %s: Cannot remove this directory\n", name);
        return;
    }
    if (!find_entry(fs, fs->current_dir_cluster, name, &entry, &offset)) {
        printf("rmdir: %s: No such directory\n", name);
        return;
    }
    if (!(entry.DIR_Attr & ATTR_DIRECTORY)) {
        printf("rmdir: %s: Not a directory\n", name);
        return;
    }

    uint32_t cluster = entry_first_cluster(&entry);
    if (dir_has_open_files(cluster)) {
        printf("rmdir: %s: A file in this directory is open\n", name);
        return;
    }
    free(read_directory(fs, cluster, &count));
    if (count > 2) {  // more than "." and ".."
        printf("rmdir: %s: Directory is not empty\n", name);
        return;
    }
    free_chain(fs, cluster);
    delete_entry(fs, offset);
}
