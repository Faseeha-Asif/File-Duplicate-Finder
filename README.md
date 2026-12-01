# File Duplicate Finder

## Overview

File Duplicate Finder is a command-line application developed in C that identifies duplicate files within a specified directory by comparing their actual contents.

The application scans the selected directory, collects information about regular files, and compares files with matching sizes to determine whether their contents are identical. Duplicate files are organized into groups, making the results easier to read and understand.

## Features

- **Directory Scanning:** Scans a user-specified directory to identify files.
- **File Information Collection:** Retrieves file names, paths, and sizes using system calls.
- **Dynamic Memory Allocation:** Uses `malloc()`, `realloc()`, and `free()` to manage file information dynamically.
- **Content-Based Comparison:** Compares actual file contents rather than relying only on file names or sizes.
- **Duplicate Grouping:** Organizes identical files into groups instead of displaying every duplicate pair separately.
- **Command-Line Interface:** Provides a simple terminal-based interface for interacting with the application.

## Technologies Used

- **Programming Language:** C
- **Directory Handling:** `opendir()`, `readdir()`, `closedir()`
- **File Handling:** `fopen()`, `fread()`, `fclose()`
- **System Calls:** `stat()`
- **Memory Management:** `malloc()`, `realloc()`, `calloc()`, `free()`

## Project Structure

```text
File-Duplicate-Finder/
│
├── src/
│   └── main.c
│
├── .gitignore
│
└── README.md
```

## Compilation

Make sure GCC is installed on your system.

Compile the source code using:

```bash
gcc src/main.c -o file_duplicator
```

## Execution

Run the compiled application:

```bash
./file_duplicator
```

Enter the directory path when prompted.

## How It Works

1. The user provides the path of a directory.
2. The application opens the directory and reads its entries.
3. Regular files are identified, and their names, paths, and sizes are stored.
4. Dynamic memory allocation allows the application to accommodate a variable number of files.
5. Files with matching sizes are compared byte by byte to verify whether their contents are identical.
6. Identical files are grouped together and displayed in the terminal.

## Limitations

- The application scans only the specified directory and does not recursively scan subdirectories.
- Symbolic links and directories are not included as regular files.
- The application identifies duplicates but does not automatically delete or modify files.

## Future Improvements

- Add recursive directory scanning.
- Implement hash-based comparison to improve performance when handling large files.
- Provide an option to export duplicate reports to a text file.
- Add an option to select and remove duplicate files.

## Author

Developed as a C programming project to practice file handling, directory operations, dynamic memory allocation, and content-based file comparison.
