# FAT32 File System Utility

[Description]

## Group Members
- **Alexey Cherepanov**: ac23i@fsu.edu
- **Devan Erle**: de24a@fsu.edu
- **Traven Martini**: tvm23a@fsu.edu
## Division of Labor

### Part 1: Mounting the Image
- **Responsibilities**: Read the image file and implement the correct structure to store the format of FAT32 and how to navigate it; implement exiting the program and greeting user
- **Assigned to**: Devan Erle, Traven Martini

### Part 2: Navigation
- **Responsibilities**: Implement _cd_ and _ls_ commands
- **Assigned to**: Alexey Cherepanov, Traven Martini

### Part 3: Create
- **Responsibilities**: Implement _mkdir_ and _create_ commands
- **Assigned to**: Traven Martini, Devan Erle

### Part 4: Read
- **Responsibilities**: Implement _open_ (with flags), _close_, _lsof_, _lseek_, _read_ commands
- **Assigned to**: Alexey Cherepanov

### Part 5: Update
- **Responsibilities**: Implement _write_, _mv_ commands
- **Assigned to**: Alexey Cherepanov, Devan Erle

### Part 6: Delete
- **Responsibilities**: Implement _rm_ and _rmdir_ commands
- **Assigned to**: Devan Erle, Alexey Cherepanov

### Extra Credit
- **Responsibilities**: ---
- **Assigned to**: Devan Erle, Alexey Cherepanov, Traven Martini

## File Listing
```
filesys/
│
├── src/
│ ├── lexer.c
│ └── ...
│
├── include/
│ └── lexer.h
│ └── ...
│
├── README.md
└── Makefile
```
## How to Compile & Execute

### Requirements
- **Compiler**: e.g., `gcc` for C/C++, `rustc` for Rust.
- **Dependencies**: List any libraries or frameworks necessary (rust only).

### Compilation
For a C/C++ example:
```bash
make
```
This will build the executable in ...
### Execution
```bash
make run
```
This will run the program ...

## Development Log

### [Devan Erle]

| Date       | Work Completed / Notes |
|------------|------------------------|
| 2026-11-22 | [Began work on project, set up environment, and implemented part 1. Might revise further after learning more about FAT32 specification.]  |

### [Traven Martini]

| Date       | Work Completed / Notes |
|------------|------------------------|
| XXXX-XX-XX | [info]  |


### [Alexey Cherepanov]

| Date       | Work Completed / Notes |
|------------|------------------------|
| 2026-11-25 | [Implemented part 2 of the project (cd and ls commands) after learning more about FAT32 spec sheet. Implemented minor changes to part 1]  |

## Bugs
- **Bug 1**: This is bug 1.
- **Bug 2**: This is bug 2.
- **Bug 3**: This is bug 3.

## Extra Credit
- **Extra Credit 1**: [Extra Credit Option]
- **Extra Credit 2**: [Extra Credit Option]
- **Extra Credit 3**: [Extra Credit Option]

## Considerations
[Description]
