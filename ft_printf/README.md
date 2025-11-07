# ft_printf

## 📖 Project Overview

ft_printf is a reimplementation of the standard C library's `printf` function. This project teaches you about variadic functions, formatting, and type conversions.

## 🎯 Objectives

- Recreate the printf function with various format specifiers
- Learn about variadic functions in C
- Master string formatting and conversions
- Understand type conversion and output formatting
- Handle multiple format specifiers in a single string

## 📚 Function Prototype

```c
int ft_printf(const char *format, ...);
```

### Return Value
Returns the total number of characters printed (excluding the null terminator).

## 🔧 Supported Format Specifiers

| Specifier | Description | Example |
|-----------|-------------|---------|
| `%c` | Character | `'a'` |
| `%s` | String | `"Hello"` |
| `%p` | Pointer address | `0x7ffe5367e044` |
| `%d` | Signed decimal integer | `42` or `-42` |
| `%i` | Signed decimal integer | `42` or `-42` |
| `%u` | Unsigned decimal integer | `42` |
| `%x` | Hexadecimal (lowercase) | `2a` |
| `%X` | Hexadecimal (uppercase) | `2A` |
| `%%` | Percent sign | `%` |

## 🛠️ Compilation

```bash
make        # Compile the library
make clean  # Remove object files
make fclean # Remove object files and library
make re     # Recompile everything
```

## 📝 Usage Example

```c
#include "ft_printf.h"

int main(void)
{
    int count;
    
    count = ft_printf("Character: %c\n", 'A');
    ft_printf("String: %s\n", "Hello, 1337!");
    ft_printf("Pointer: %p\n", &count);
    ft_printf("Decimal: %d\n", 42);
    ft_printf("Integer: %i\n", -42);
    ft_printf("Unsigned: %u\n", 4294967295u);
    ft_printf("Hex (lower): %x\n", 255);
    ft_printf("Hex (upper): %X\n", 255);
    ft_printf("Percent: %%\n");
    
    // Mixed formats
    ft_printf("Name: %s, Age: %d, Score: %u%%\n", "Alice", 25, 95);
    
    return (0);
}
```

Output:
```
Character: A
String: Hello, 1337!
Pointer: 0x7ffe5367e044
Decimal: 42
Integer: -42
Unsigned: 4294967295
Hex (lower): ff
Hex (upper): FF
Percent: %
Name: Alice, Age: 25, Score: 95%
```

Compile with your program:
```bash
gcc your_program.c -L. -lftprintf -o program
```

## 🧪 Implementation Details

### Key Functions Needed

1. **Main Parser**: Parse the format string and identify format specifiers
2. **Type Handlers**: Handle each format specifier type:
   - Character output (`%c`)
   - String output (`%s`)
   - Pointer output (`%p`)
   - Integer conversions (`%d`, `%i`, `%u`)
   - Hexadecimal conversions (`%x`, `%X`)
3. **Helper Functions**:
   - Number to string conversions
   - Base conversions (decimal, hexadecimal)
   - Character/string output to stdout

### Implementation Challenges

1. **Variadic Functions**: Using `va_start`, `va_arg`, `va_end` macros
2. **Type Conversion**: Converting different types to strings
3. **Base Conversion**: Converting numbers to hexadecimal
4. **Pointer Formatting**: Handling pointer address display
5. **Return Value**: Counting and returning total characters printed
6. **Edge Cases**: Handling NULL strings, zero values, negative numbers

## ✅ Key Learnings

- Variadic functions (`stdarg.h`)
- Type conversion and casting
- String manipulation and formatting
- Base conversion algorithms
- Output operations (`write` system call)
- Parsing and state machines
- Return value management

## 🎓 Skills

`C` `Variadic Functions` `String Formatting` `Type Conversion` `Parsing`

## 📂 Project Files

- `ft_printf.c` - Main printf function
- `ft_printf.h` - Header file with prototypes
- `ft_printf_utils.c` - Helper functions
- `ft_print_char.c` - Character handling
- `ft_print_str.c` - String handling
- `ft_print_ptr.c` - Pointer handling
- `ft_print_nbr.c` - Number handling
- `ft_print_hex.c` - Hexadecimal handling
- `Makefile` - Build configuration

## 🔍 Testing

```c
// Compare with real printf
printf("Real: %d %s\n", 42, "test");
ft_printf("Mine: %d %s\n", 42, "test");

// Test return values
int r1 = printf("Test");
int r2 = ft_printf("Test");
printf("\nReal returned: %d, Mine returned: %d\n", r1, r2);
```

## 💡 Bonus Ideas

While not required, you might consider:
- Width and precision specifiers (`.`, number)
- Flags (`-`, `0`, `+`, ` `, `#`)
- Field width
- Left/right justification

## 🏆 Success Criteria

- All mandatory format specifiers work correctly
- Return value matches the real printf
- No memory leaks
- Handles edge cases properly
- Passes all comparison tests with real printf
