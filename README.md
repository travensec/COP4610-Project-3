# FAT32 File System Utility

A C shell utility that can execute basic operations and commands on a FAT32 image file without mounting it.

## Group Members
- **Alexey Cherepanov**: ac23i@fsu.edu
- **Devan Erle**: de24a@fsu.edu
- **Traven Martini**: tvm23a@fsu.edu
## Division of Labor

### Part 1: Mounting the Image
- **Responsibilities**: Read the image file and implement the correct structure to store the format of FAT32 and how to navigate it; implement exiting the program and greeting user
- **Assigned to**: Devan Erle

### Part 2: Navigation
- **Responsibilities**: Implement _cd_ and _ls_ commands
- **Assigned to**: Alexey Cherepanov, Traven Martini

### Part 3: Create
- **Responsibilities**: Implement _mkdir_ and _creat_ commands
- **Assigned to**: Traven Martini, Devan Erle

### Part 4: Read
- **Responsibilities**: Implement _open_ (with flags), _close_, _lsof_, _lseek_, _read_ commands
- **Assigned to**: Alexey Cherepanov

### Part 5: Update
- **Responsibilities**: Implement _write_, _mv_ commands
- **Assigned to**: Alexey Cherepanov, Devan Erle

### Part 6: Delete
- **Responsibilities**: Implement _rm_ and _rmdir_ commands
- **Assigned to**: Traven Martini, Devan Erle, Alexey Cherepanov

### Extra Credit
- **Responsibilities**: ---
- **Assigned to**: Devan Erle, Alexey Cherepanov, Traven Martini

## File Listing
```
COP4610-Project-3/
│
├── src/
│   ├── main.c          
│   ├── shell.c         
│   ├── lexer.c         
│   ├── imager.c        
│   ├── fat.c           
│   ├── navigation.c    
│   ├── create.c        
│   ├── openfile.c      
│   ├── update.c        
│   └── delete.c        
│
├── include/
│   ├── shell.h
│   ├── lexer.h
│   ├── imager.h        
│   ├── fat.h           
│   ├── navigation.h
│   ├── create.h
│   ├── openfile.h
│   ├── update.h
│   └── delete.h
│
├── .gitignore
├── Makefile
└── README.md
```
## How to Compile & Execute

### Requirements
- **Compiler**: `gcc` (C99)
- **Dependencies**: None (standard C library only)

### Compilation
```bash
make
```

### Execution
```bash
./bin/filesys [FAT32 IMAGE]
```
Example: `./bin/filesys fat32.img`

The program exits with an error if no image (or more than one argument) is given, or if the
image file does not exist. Otherwise it opens a prompt showing the image name and the
current path inside the image, e.g. `fat32.img/>` at the root and `fat32.img/RED/>` inside
`RED`.

Supported commands:

| Command | Description |
|---------|-------------|
| `info` | Print boot sector info (root cluster, sector/cluster sizes, cluster and FAT entry counts, image size) |
| `exit` | Close the image and quit |
| `cd DIRNAME` | Change the current directory (`..` goes up) |
| `ls` | List the current directory |
| `mkdir DIRNAME` | Create a directory |
| `creat FILENAME` | Create an empty file |
| `open FILENAME FLAGS` | Open a file; FLAGS is `-r`, `-w`, `-rw` or `-wr` |
| `close FILENAME` | Close an open file |
| `lsof` | List open files (index, name, mode, offset, path) |
| `lseek FILENAME OFFSET` | Move an open file's offset |
| `read FILENAME SIZE` | Print SIZE bytes from the file's offset |
| `write FILENAME "STRING"` | Write STRING at the file's offset, growing the file if needed |
| `mv SOURCE DEST` | Rename, or move into DEST if it is a directory |
| `rm FILENAME` | Delete a file (must be closed) |
| `rmdir DIRNAME` | Delete an empty directory |

## Development Log

### [Devan Erle]

| Date       | Work Completed / Notes |
|------------|------------------------|
| 2026-11-22 | [Began work on project, set up environment, and implemented part 1. Might revise further after learning more about FAT32 specification.]  |

### [Traven Martini]

| Date       | Work Completed / Notes |
|------------|------------------------|
| 2026-11-17 | [Created the GitHub repository, pushed the starter files, and submitted the division of labor]  |
| 2026-11-26 | [Implemented part 3 (mkdir and creat commands), including helper functions for allocating clusters, updating both FATs, and finding free directory entries that parts 5 and 6 reuse]  |
| 2026-12-02 | [Implemented part 6 (rm and rmdir commands), freeing cluster chains in both FATs and removing long name entries, and tested every error case against the rubric]  |


### [Alexey Cherepanov]

| Date       | Work Completed / Notes |
|------------|------------------------|
| 2026-11-25 | [Implemented part 2 of the project (cd and ls commands) after learning more about FAT32 spec sheet. Implemented minor changes to part 1]  |
| 2026-11-30 | [Implemented part 4, including open, close, lsof, lseek, and read]  |
| 2026-12-04 | [Implemented part 5, cleaned main.c, and tested the finalized version of the project on linprog]  |

### Considerations
Changes are written directly into the image file, so it is best to run the program
on a copy of the original image (e.g. `cp fat32.img test.img`).
