# minishell

## 📖 Project Overview

minishell is a simplified bash-like shell implementation. This project teaches you how shells work, including parsing, process execution, redirections, pipes, environment variables, and signal handling.

## 🎯 Objectives

- Understand how shells work internally
- Learn process creation and management
- Master file descriptor manipulation
- Implement command parsing
- Handle pipes and redirections
- Manage environment variables
- Deal with signals properly

## 🚀 Features

### Basic Shell Features
- Display a prompt when waiting for commands
- Command history (up/down arrows)
- Execute programs based on PATH or absolute/relative paths
- Handle single `'` and double `"` quotes
- Implement redirections (`<`, `>`, `>>`)
- Implement pipes (`|`)
- Handle environment variables (`$VAR`)
- Handle `$?` (exit status of last command)
- Handle `Ctrl-C`, `Ctrl-D`, `Ctrl-\` signals

### Built-in Commands
Must implement these built-ins:
- `echo` with option `-n`
- `cd` with relative or absolute path
- `pwd` (print working directory)
- `export` (set environment variables)
- `unset` (remove environment variables)
- `env` (print environment variables)
- `exit` (exit the shell)

## 🛠️ Compilation

```bash
make        # Compile minishell
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Recompile everything
```

## 📝 Usage Example

```bash
$ ./minishell
minishell$ echo "Hello, World!"
Hello, World!

minishell$ pwd
/home/user/minishell

minishell$ export VAR=hello
minishell$ echo $VAR
hello

minishell$ cd ..
minishell$ pwd
/home/user

minishell$ ls -la | grep minishell | wc -l
1

minishell$ cat < input.txt > output.txt
minishell$ echo $?
0

minishell$ echo "text" >> file.txt
minishell$ cat file.txt
text

minishell$ env | grep USER
USER=username

minishell$ exit 42
$ echo $?
42
```

## 🧩 Key Components

### 1. Lexer/Tokenizer
Convert input string into tokens:
```c
Input:  echo "hello" | cat -e > file.txt
Tokens: [echo] ["hello"] [|] [cat] [-e] [>] [file.txt]
```

### 2. Parser
Build command structure from tokens:
```c
typedef struct s_cmd
{
    char **args;           // Command and arguments
    int in_fd;             // Input file descriptor
    int out_fd;            // Output file descriptor
    struct s_cmd *next;    // Next command (for pipes)
}   t_cmd;
```

### 3. Expander
Handle variable expansion and quote removal:
```bash
"$USER says: '$PWD'"  →  john says: '$PWD'
'$USER says: "$PWD"'  →  $USER says: "$PWD"
$HOME/files           →  /home/user/files
```

### 4. Executor
Execute commands with proper setup:
- Fork processes for external commands
- Setup pipes between commands
- Setup redirections
- Execute built-ins directly (no fork)

### 5. Signal Handler
Handle signals correctly:
- `Ctrl-C`: Display new prompt on new line
- `Ctrl-D`: Exit shell
- `Ctrl-\`: Do nothing

## 💻 Implementation Details

### Built-in Commands

#### echo
```bash
echo hello world           # Output: hello world
echo -n hello             # Output: hello (no newline)
echo -n -n -n hello       # Multiple -n flags
echo "$USER"              # Expand variables
echo '$USER'              # Literal string
```

#### cd
```bash
cd /path/to/directory     # Absolute path
cd ../relative            # Relative path
cd                        # Go to HOME
cd ~                      # Go to HOME
```

#### pwd
```bash
pwd                       # Print current directory
```

#### export
```bash
export VAR=value          # Set variable
export VAR="hello world"  # With spaces
export VAR                # Mark variable for export
export                    # List all exported variables
```

#### unset
```bash
unset VAR                 # Remove variable
unset VAR1 VAR2          # Remove multiple
```

#### env
```bash
env                       # Print all environment variables
```

#### exit
```bash
exit                      # Exit with status 0
exit 42                   # Exit with status 42
exit abc                  # Error: numeric argument required
```

### Redirections

```bash
# Input redirection
< file.txt cat              # Read from file.txt
cat < file1.txt < file2.txt # Last one takes precedence

# Output redirection
echo hello > file.txt       # Overwrite file
echo hello >> file.txt      # Append to file
ls > out1.txt > out2.txt    # Last one takes precedence

# Combined
cat < input.txt > output.txt
```

### Pipes

```bash
# Simple pipe
ls | wc -l

# Multiple pipes
cat file.txt | grep keyword | sort | uniq

# With redirections
< input.txt cat | grep pattern > output.txt
```

### Environment Variables

```bash
echo $HOME                  # Expand HOME
echo "$USER $HOME"          # Multiple in double quotes
echo '$USER'                # No expansion in single quotes
echo $NONEXISTENT          # Empty string if doesn't exist
echo $?                    # Exit status of last command
```

### Quote Handling

```bash
echo "Hello 'World'"       # Output: Hello 'World'
echo 'Hello "World"'       # Output: Hello "World"
echo "User: $USER"         # Expand in double quotes
echo 'User: $USER'         # No expand in single quotes
echo Hello\ \ \ World      # Escape spaces
```

## 🧪 Testing

### Basic Commands
```bash
ls
ls -la
pwd
cd ..
echo hello
cat file.txt
grep pattern file.txt
```

### Pipes
```bash
ls | cat
ls | wc -l
cat file | grep pattern | sort
echo hello | cat | cat | cat
```

### Redirections
```bash
echo hello > file.txt
cat < file.txt
ls > out.txt
cat < in.txt > out.txt
echo text >> file.txt
```

### Variables
```bash
export VAR=hello
echo $VAR
export VAR="hello world"
echo "$VAR"
echo '$VAR'
unset VAR
echo $VAR
echo $?
```

### Built-ins
```bash
cd /tmp
pwd
cd -          # (if implemented)
export A=1 B=2
env | grep "A="
unset A
exit 42
```

### Edge Cases
```bash
# Empty command
<enter>

# Only spaces
   <enter>

# Unclosed quotes
echo "hello    # Error

# Invalid syntax
| ls           # Error
ls |           # Error
ls > > file    # Error

# Multiple redirections
< f1 < f2 < f3 cat

# Nonexistent commands
nonexistent_cmd
```

## ⚠️ Common Challenges

1. **Parsing Complexity**: Handling all quote and operator combinations
   - Solution: Implement a robust lexer/parser

2. **Pipe Implementation**: Setting up file descriptors correctly
   - Solution: Understand `pipe()`, `dup2()`, and proper fd closing

3. **Memory Management**: Many allocations in parsing
   - Solution: Consistent free strategy, track all allocations

4. **Signal Handling**: Different behavior during execution
   - Solution: Different signal handlers for different contexts

5. **Environment Variables**: Managing and expanding correctly
   - Solution: Maintain environment copy, handle `$` properly

6. **Built-ins**: Executing in parent process
   - Solution: Don't fork for built-ins

## 💡 Key Functions

### Process Management
```c
fork()        // Create new process
execve()      // Execute program
wait()        // Wait for child process
waitpid()     // Wait for specific child
```

### File Descriptors
```c
open()        // Open file
close()       // Close file descriptor
dup2()        // Duplicate file descriptor
pipe()        // Create pipe
```

### Signals
```c
signal()      // Basic signal handling
sigaction()   // Advanced signal handling
```

### Environment
```c
getenv()      // Get environment variable
// Need to implement own env management
```

### Terminal
```c
readline()    // Read line with history (external lib)
add_history() // Add to history (external lib)
```

## ✅ Key Learnings

- Shell internals and architecture
- Process creation and management
- File descriptor manipulation
- Pipe implementation
- Redirection handling
- Command parsing
- Environment variable management
- Signal handling in different contexts
- Error handling and cleanup

## 🎓 Skills

`C` `Process Management` `Parsing` `File Descriptors` `Pipes` `Signals` `Shell Programming`

## 📂 Project Files

```
minishell/
├── src/
│   ├── main.c              # Main loop
│   ├── lexer.c             # Tokenization
│   ├── parser.c            # Parsing
│   ├── expander.c          # Variable expansion
│   ├── executor.c          # Command execution
│   ├── builtin/
│   │   ├── echo.c
│   │   ├── cd.c
│   │   ├── pwd.c
│   │   ├── export.c
│   │   ├── unset.c
│   │   ├── env.c
│   │   └── exit.c
│   ├── redirections.c      # Handle <, >, >>
│   ├── pipes.c             # Handle |
│   ├── signals.c           # Signal handling
│   ├── env_utils.c         # Environment management
│   └── utils.c             # Helper functions
├── include/
│   └── minishell.h         # Header file
└── Makefile
```

## 🔍 Debugging Tips

```bash
# Compile with debug flags
gcc -g -fsanitize=address

# Check for memory leaks
valgrind --leak-check=full ./minishell

# Test against real bash
diff <(echo "cmd" | ./minishell) <(echo "cmd" | bash)

# Use strace to see system calls
strace -f ./minishell
```

## 🏁 Success Criteria

- All basic shell features work correctly
- All built-in commands implemented
- Pipes and redirections work properly
- Environment variables handled correctly
- Signals behave like bash
- No memory leaks
- Clean error handling
- Proper exit statuses
- Command history works
- Passes all edge cases

## 📚 Useful Resources

- GNU Bash Manual
- POSIX Shell Specification
- `man bash`
- `man execve`, `man fork`, `man pipe`, `man dup2`

---

**Note**: This is one of the most challenging projects in the curriculum. Take your time to understand each component before implementing!
