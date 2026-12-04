#include "openfile.h"
#include "fat.h"
#include "update.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//one slot in the open file table
typedef struct{
    bool     used;          //slot taken?
    char     name[13];      //name as stored in the image ("HELLO")
    char     mode[4];       //-r, -w, -rw or -wr
    bool     can_read;
    bool     can_write;
    uint32_t offset;        //current read/write position (bytes)
    uint32_t dir_cluster;   //directory the file is in
    long     entry_offset;  //where its dir entry is in the image (size gets read from here)
    char     path[270];     //absolute path for lsof ("/RED/NOTE") = cwd_path + / + name
}OpenFile;

//open file table; closing a file just clears its slot, nothing gets shifted
static OpenFile open_files[MAX_OPEN_FILES];

//returns table index of the file in that directory, -1 if not open
static int find_open(uint32_t dir_cluster, const char *name){
    char wanted[13];
    size_t len = strlen(name);

    if(len > 12) return -1;
    for(size_t i = 0; i <= len; i++){ //stored names are uppercase
        wanted[i] = toupper((unsigned char)name[i]);
    }        

    for(int i = 0; i < MAX_OPEN_FILES; i++){
        if(open_files[i].used && open_files[i].dir_cluster == dir_cluster
            && strcmp(open_files[i].name, wanted) == 0)
            return i;
    }
    return -1;
}

//mv, rm and rmdir need this later
bool is_file_open(uint32_t dir_cluster, const char *name){
    return find_open(dir_cluster, name) >= 0;
}

//true if any open file lives in that directory (used by rmdir)
bool dir_has_open_files(uint32_t dir_cluster){
    for(int i = 0; i < MAX_OPEN_FILES; i++){
        if(open_files[i].used && open_files[i].dir_cluster == dir_cluster)
            return true;
    }
    return false;
}

//flag -> read/write permissions; false if invalid flag
static bool parse_flag(const char *flag, bool *can_read, bool *can_write){
    *can_read = (strcmp(flag, "-r") == 0 || strcmp(flag, "-rw") == 0
                 || strcmp(flag, "-wr") == 0);
    *can_write = (strcmp(flag, "-w") == 0 || strcmp(flag, "-rw") == 0
                  || strcmp(flag, "-wr") == 0);
    return *can_read || *can_write;
}


//only accepts plain non-negative numbers ("-5", "abc" = false)
//huge values get capped, no file is that big anyway
static bool parse_number(const char *str, uint32_t *out){
    if(str[0] == '\0')return false;
    for(int i = 0; str[i]; i++){
        if(!isdigit((unsigned char)str[i])) return false;
    }
    unsigned long long value = strtoull(str, NULL, 10);
    *out = (value > UINT32_MAX) ? UINT32_MAX : (uint32_t)value;
    return true;
}

//re-reads the dir entry so the size is always current (write in part 5 changes it)
static void load_entry(FAT32 *fs, const OpenFile *file, DirEntry *out){
    fseek(fs->image, file->entry_offset, SEEK_SET);
    if(fread(out, sizeof(DirEntry), 1, fs->image) != 1) memset(out, 0, sizeof(DirEntry));
}

//shared checks for close, lseek & read: exists in cwd, not a directory, is open
//prints the error & returns NULL if a check fails
static OpenFile *get_open_file(FAT32 *fs, const char *cmd, const char *name){
    DirEntry entry;

    if (!find_entry(fs, fs->current_dir_cluster, name, &entry, NULL)){
        printf("%s: %s: No such file\n", cmd, name);
        return NULL;
    }
    if (entry.DIR_Attr & ATTR_DIRECTORY){
        printf("%s: %s: Is a directory\n", cmd, name);
        return NULL;
    }
    int index = find_open(fs->current_dir_cluster, name);
    if(index < 0){
        printf("%s: %s: File is not open\n", cmd, name);
        return NULL;
    }
    return &open_files[index];
}

//open FILENAME FLAGS
void cmd_open(FAT32 *fs, const char *name, const char *flag){
    DirEntry entry;
    long entry_offset;
    bool can_read, can_write;
    int slot = -1;
    char stored_name[13];

    if(!parse_flag(flag, &can_read, &can_write)){
        printf("open: %s: Invalid mode (use -r, -w, -rw or -wr)\n", flag);
        return;
    }
    if(!find_entry(fs, fs->current_dir_cluster, name, &entry, &entry_offset)){
        printf("open: %s: No such file\n", name);
        return;
    }
    if(entry.DIR_Attr & ATTR_DIRECTORY){
        printf("open: %s: Is a directory\n", name);
        return;
    }
    if(is_file_open(fs->current_dir_cluster, name)){
        printf("open: %s: File is already open\n", name);
        return;
    }

    for(int i = 0; i < MAX_OPEN_FILES && slot < 0; i++){  //lowest free index
        if(!open_files[i].used)
            slot = i;
    }
    if(slot < 0){
        printf("open: Too many open files (max %d)\n", MAX_OPEN_FILES);
        return;
    }

    OpenFile *file = &open_files[slot];
    format_name(&entry, stored_name);  //"hello" -> "HELLO"
    file->used = true;
    strcpy(file->name, stored_name);
    strcpy(file->mode, flag);
    file->can_read = can_read;
    file->can_write = can_write;
    file->offset = 0;
    file->dir_cluster = fs->current_dir_cluster;
    file->entry_offset = entry_offset;
    snprintf(file->path, sizeof(file->path), "%s/%s", fs->cwd_path, stored_name);
}

//close FILENAME
void cmd_close(FAT32 *fs, const char *name){
    OpenFile *file = get_open_file(fs, "close", name);

    if(file) memset(file, 0, sizeof(OpenFile));  //frees slot, other files keep their index
}

//lsof
void cmd_lsof(void){
    bool any_open = false;

    for(int i = 0; i < MAX_OPEN_FILES; i++){
        if(!open_files[i].used) continue;
        if(!any_open){
            printf("%-6s %-12s %-5s %-10s %s\n", "INDEX", "NAME", "MODE", "OFFSET", "PATH");
        }
        
        any_open = true;
        printf("%-6d %-12s %-5s %-10u %s\n", i, open_files[i].name, open_files[i].mode,
               open_files[i].offset, open_files[i].path);
    }
    if(!any_open) printf("No files are currently open.\n");
}


//lseek FILENAME OFFSET (can't go past end of file)
void cmd_lseek(FAT32 *fs, const char *name, const char *offset_str){
    uint32_t offset;
    DirEntry entry;

    if(!parse_number(offset_str, &offset)){
        printf("lseek: %s: Invalid offset\n", offset_str);
        return;
    }
    OpenFile *file = get_open_file(fs, "lseek", name);
    if(!file) return;

    load_entry(fs, file, &entry);
    if(offset > entry.DIR_FileSize){
        printf("lseek: Offset %u is larger than the file size (%u bytes)\n",
               offset, entry.DIR_FileSize);
        return;
    }
    file->offset = offset;
}

//read FILENAME SIZE: prints from offset, stops at end of file, moves offset forward
void cmd_read(FAT32 *fs, const char *name, const char *size_str){
    uint32_t size;
    DirEntry entry;

    if(!parse_number(size_str, &size)){
        printf("read: %s: Invalid size\n", size_str);
        return;
    }
    OpenFile *file = get_open_file(fs, "read", name);
    if(!file) return;
    if(!file->can_read){
        printf("read: %s: File is not open for reading\n", name);
        return;
    }

    load_entry(fs, file, &entry);
    if(file->offset >= entry.DIR_FileSize) return; //already at end = nothing to read

    uint32_t to_read = entry.DIR_FileSize - file->offset;
    if(size < to_read) to_read = size;

    uint8_t *buffer = malloc(to_read);
    uint32_t bytes_read = read_file_data(fs, entry_first_cluster(&entry), file->offset,
                                         to_read, buffer);
    fwrite(buffer, 1, bytes_read, stdout);
    printf("\n");
    file->offset += bytes_read;
    free(buffer);
}

//write FILENAME "STRING": writes at offset (overwrites), grows the file if needed
void cmd_write(FAT32 *fs, const char *name, const char *text){
    DirEntry entry;
    uint32_t len = strlen(text);

    OpenFile *file = get_open_file(fs, "write", name);
    if(!file) return;
    if(!file->can_write){
        printf("write: %s: File is not open for writing\n", name);
        return;
    }
    if(len == 0) return;  //"" = nothing to write

    load_entry(fs, file, &entry);
    uint32_t first = entry_first_cluster(&entry);
    uint32_t written = write_file_data(fs, &first, file->offset, (const uint8_t *)text, len);
    if(written < len)
        printf("write: %s: Image is full, only %u bytes written\n", name, written);

    //update the dir entry: first cluster (new if the file was empty) & size if it grew
    entry.DIR_FstClusHI = first >> 16;
    entry.DIR_FstClusLO = first & 0xFFFF;
    if(file->offset + written > entry.DIR_FileSize)
        entry.DIR_FileSize = file->offset + written;
    fseek(fs->image, file->entry_offset, SEEK_SET);
    fwrite(&entry, sizeof(DirEntry), 1, fs->image);
    fflush(fs->image);

    file->offset += written;
}