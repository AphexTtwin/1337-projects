# get_next_line

## 📖 Project Overview

get_next_line is a function that reads a line from a file descriptor, one line at a time. This project teaches you about static variables, file I/O, and efficient buffer management in C.

## 🎯 Objectives

- Implement a function that reads from a file descriptor line by line
- Learn about static variables and their lifetime
- Master file I/O operations
- Understand and implement efficient buffer management
- Handle edge cases (multiple file descriptors, varying buffer sizes)

## 📚 Function Prototype

```c
char *get_next_line(int fd);
```

### Parameters
- `fd`: The file descriptor to read from

### Return Value
- Returns the line that was read (including the terminating `\n` if present)
- Returns `NULL` if there is nothing else to read or if an error occurred

## 🔧 Features

- Reads from files, standard input, or any valid file descriptor
- Handles multiple file descriptors simultaneously (bonus)
- Works with different buffer sizes (defined at compile time)
- Memory efficient - only allocates what's needed
- Properly handles EOF and errors

## 🛠️ Compilation

```bash
# Basic compilation with buffer size 42
gcc -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c

# With different buffer sizes
gcc -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c
gcc -D BUFFER_SIZE=1000 get_next_line.c get_next_line_utils.c

# Bonus (multiple file descriptors)
gcc -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c
```

## 📝 Usage Example

### Reading from a file
```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### Reading from standard input
```c
#include "get_next_line.h"
#include <stdio.h>

int main(void)
{
    char *line;

    while ((line = get_next_line(0)) != NULL)
    {
        printf("You entered: %s", line);
        free(line);
    }
    return (0);
}
```

## 🧪 Testing Scenarios

The function should handle:
- ✅ Files with varying line lengths
- ✅ Files with and without newlines at the end
- ✅ Empty files
- ✅ Very large files
- ✅ Different buffer sizes (1, 42, 10000)
- ✅ Multiple file descriptors (bonus)
- ✅ Standard input
- ✅ Binary files

## 💡 Implementation Challenges

1. **Static Variables**: Managing persistent state between function calls
2. **Buffer Management**: Efficiently handling leftover data from previous reads
3. **Memory Leaks**: Ensuring all allocated memory is properly freed
4. **Edge Cases**: Handling EOF, errors, and unusual buffer sizes
5. **Multiple FDs**: Keeping track of multiple file descriptors simultaneously (bonus)

## ✅ Key Learnings

- Static variables and their scope
- File I/O operations (`read` system call)
- Dynamic memory allocation and management
- Buffer handling and string manipulation
- Edge case handling
- Memory leak prevention

## 🎓 Skills

`C` `File I/O` `Static Variables` `Buffer Management` `Memory Management`

## 📂 Project Files

- `get_next_line.c` - Main function implementation
- `get_next_line_utils.c` - Helper functions
- `get_next_line.h` - Header file with prototypes
- `get_next_line_bonus.c` - Bonus implementation (multiple FDs)
- `get_next_line_utils_bonus.c` - Bonus helper functions
- `get_next_line_bonus.h` - Bonus header file

## 🔍 Common Pitfalls

- Not handling the buffer correctly when it contains multiple lines
- Memory leaks when errors occur
- Not properly handling EOF
- Issues with different buffer sizes
- Not freeing static variables properly at the end
