# Libft

## 📖 Project Overview

Libft is your very first project at 1337. The goal is to recreate a set of functions from the standard C library (libc) as well as some additional utility functions that will be useful throughout the curriculum.

## 🎯 Objectives

- Understand how standard C library functions work internally
- Learn proper memory management in C
- Practice string manipulation and linked list operations
- Build a personal library to use in future projects

## 📚 Function Categories

### Part 1 - Libc Functions
Reimplementation of standard C library functions:
- **Character checks**: `isalpha`, `isdigit`, `isalnum`, `isascii`, `isprint`
- **String manipulation**: `strlen`, `strcpy`, `strdup`, `strcat`, `strncat`, `strlcat`, `strchr`, `strrchr`, `strcmp`, `strncmp`, `strnstr`
- **Memory operations**: `memset`, `bzero`, `memcpy`, `memmove`, `memchr`, `memcmp`
- **Conversions**: `atoi`, `toupper`, `tolower`
- **Memory allocation**: `calloc`

### Part 2 - Additional Functions
Useful utility functions not in the standard library:
- `ft_substr` - Extract substring from string
- `ft_strjoin` - Concatenate two strings into a new string
- `ft_strtrim` - Trim characters from beginning and end
- `ft_split` - Split string into array using delimiter
- `ft_itoa` - Convert integer to string
- `ft_strmapi` - Apply function to each character
- `ft_striteri` - Apply function to each character with index
- `ft_putchar_fd` - Output character to file descriptor
- `ft_putstr_fd` - Output string to file descriptor
- `ft_putendl_fd` - Output string with newline to file descriptor
- `ft_putnbr_fd` - Output number to file descriptor

### Bonus Part - Linked Lists
Functions for manipulating linked lists:
- `ft_lstnew` - Create new list element
- `ft_lstadd_front` - Add element at beginning
- `ft_lstsize` - Count elements in list
- `ft_lstlast` - Get last element
- `ft_lstadd_back` - Add element at end
- `ft_lstdelone` - Delete element
- `ft_lstclear` - Delete all elements
- `ft_lstiter` - Apply function to each element
- `ft_lstmap` - Apply function and create new list

## 🛠️ Compilation

```bash
make        # Compile the library
make bonus  # Compile with bonus functions
make clean  # Remove object files
make fclean # Remove object files and library
make re     # Recompile everything
```

## 📝 Usage Example

```c
#include "libft.h"

int main(void)
{
    char *str = ft_strdup("Hello, 1337!");
    int len = ft_strlen(str);
    ft_putstr_fd(str, 1);
    free(str);
    return (0);
}
```

Compile with your program:
```bash
gcc your_program.c -L. -lft -o program
```

## ✅ Key Learnings

- Deep understanding of C standard library
- Memory allocation and deallocation
- Pointer manipulation
- Header files and libraries
- Makefile creation
- Code organization and modularity

## 🎓 Skills

`C` `Memory Management` `String Manipulation` `Linked Lists` `Makefiles`
