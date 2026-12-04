#include "update.h"
#include "fat.h"
#include "create.h"
#include "delete.h"
#include "openfile.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

//next cluster in the chain; if this is the last one, allocates a new one and links it
//returns 0 if the image is full
static uint32_t next_or_alloc(FAT32 *fs, uint32_t cluster){
    uint32_t next = get_next_cluster(fs, cluster);

    if(!is_end_of_chain(next)) return next;
    next = alloc_cluster(fs);  //new cluster is zeroed & marked end of chain
    if(next != 0) set_fat(fs, cluster, next);  //old last cluster -> new one
    return next;
}

//writes len bytes into a file starting at offset, growing the cluster chain if needed
//*first_cluster gets set if the file had no clusters yet (empty file from creat)
//same walk as read_file_data: skip offset / cluster_size clusters, then go chunk by chunk
//returns bytes written (less than len only if the image runs out of space)
uint32_t write_file_data(FAT32 *fs, uint32_t *first_cluster, uint32_t offset,
                         const uint8_t *data, uint32_t len){
    uint32_t csize = cluster_size(fs);
    uint32_t done = 0;

    if(len == 0) return 0;
    if(is_end_of_chain(*first_cluster)){  //empty file = no clusters yet
        *first_cluster = alloc_cluster(fs);
        if(*first_cluster == 0) return 0;
    }

    uint32_t cluster = *first_cluster;
    for(uint32_t i = 0; i < offset / csize; i++){
        cluster = next_or_alloc(fs, cluster);
        if(cluster == 0) return 0;
    }

    uint32_t pos = offset % csize;  //where to start in the current cluster
    while(done < len){
        uint32_t chunk = csize - pos;  //space left in this cluster
        if(chunk > len - done) chunk = len - done;

        fseek(fs->image, cluster_offset(fs, cluster) + pos, SEEK_SET);
        fwrite(data + done, 1, chunk, fs->image);
        done += chunk;
        pos = 0;  //later clusters get written from the start

        if(done < len){
            cluster = next_or_alloc(fs, cluster);
            if(cluster == 0) break;
        }
    }
    fflush(fs->image);
    return done;
}

//names follow the same rules as mkdir/creat: 1-8 chars, no '.' or '/'
static bool valid_name(const char *name){
    size_t len = strlen(name);
    return len > 0 && len <= 8 && !strchr(name, '.') && !strchr(name, '/');
}

//"foo" -> "FOO        " (11 bytes, uppercase, space padded)
static void set_name(DirEntry *entry, const char *name){
    memset(entry->DIR_Name, ' ', 11);
    for(int i = 0; name[i]; i++){
        entry->DIR_Name[i] = toupper((unsigned char)name[i]);
    }
}

//writes the entry into a free slot of dest_cluster, then deletes the old one
//new entry goes in first so the file is never missing if something fails halfway
static void move_entry(FAT32 *fs, DirEntry *entry, long old_offset, uint32_t dest_cluster){
    long slot = find_free_slot(fs, dest_cluster);

    fseek(fs->image, slot, SEEK_SET);
    fwrite(entry, sizeof(DirEntry), 1, fs->image);

    //a moved directory's ".." has to point to its new parent (0 = root)
    if(entry->DIR_Attr & ATTR_DIRECTORY){
        uint32_t parent = (dest_cluster == fs->bpb.BPB_RootClus) ? 0 : dest_cluster;
        DirEntry dotdot;
        long dotdot_offset = cluster_offset(fs, entry_first_cluster(entry)) + 32;

        fseek(fs->image, dotdot_offset, SEEK_SET);
        if(fread(&dotdot, sizeof(DirEntry), 1, fs->image) == 1){
            dotdot.DIR_FstClusHI = parent >> 16;
            dotdot.DIR_FstClusLO = parent & 0xFFFF;
            fseek(fs->image, dotdot_offset, SEEK_SET);
            fwrite(&dotdot, sizeof(DirEntry), 1, fs->image);
        }
    }
    delete_entry(fs, old_offset);  //old entry + its long name pieces = 0xE5
}

//mv SOURCE DEST: DEST is a directory = move into it, DEST doesn't exist = rename
void cmd_mv(FAT32 *fs, const char *src, const char *dest){
    DirEntry entry, target;
    long src_offset;
    uint32_t cwd = fs->current_dir_cluster;

    if(!strcmp(src, ".") || !strcmp(src, "..")){
        printf("mv: %s: Cannot move this directory\n", src);
        return;
    }
    //root has no "." or ".." entries, so catch these before they look like a rename
    if(!strcmp(dest, ".") || (!strcmp(dest, "..") && cwd == fs->bpb.BPB_RootClus)){
        printf("mv: %s: Already in that directory\n", src);
        return;
    }
    if(!find_entry(fs, cwd, src, &entry, &src_offset)){
        printf("mv: %s: No such file or directory\n", src);
        return;
    }
    if(is_file_open(cwd, src)){
        printf("mv: %s: File is open, close it first\n", src);
        return;
    }

    if(find_entry(fs, cwd, dest, &target, NULL)){  //DEST exists: move into it
        if(!(target.DIR_Attr & ATTR_DIRECTORY)){
            printf("mv: %s: Is a file, not a directory\n", dest);
            return;
        }
        uint32_t dest_cluster = entry_first_cluster(&target);
        if(dest_cluster == 0) dest_cluster = fs->bpb.BPB_RootClus;  //".." of a top folder

        if(dest_cluster == cwd){
            printf("mv: %s: Already in that directory\n", src);
            return;
        }
        if(dest_cluster == entry_first_cluster(&entry)){
            printf("mv: %s: Cannot move a directory into itself\n", src);
            return;
        }
        if(find_entry(fs, dest_cluster, src, NULL, NULL)){
            printf("mv: %s: Already exists in %s\n", src, dest);
            return;
        }
        move_entry(fs, &entry, src_offset, dest_cluster);
    }else{  //DEST doesn't exist: rename
        if(!valid_name(dest)){
            printf("mv: %s: Invalid name\n", dest);
            return;
        }
        set_name(&entry, dest);
        move_entry(fs, &entry, src_offset, cwd);  //same folder, new name
    }
    fflush(fs->image);
}