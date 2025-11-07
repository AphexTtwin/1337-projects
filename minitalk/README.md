# minitalk

## 📖 Project Overview

minitalk is a small data exchange program using UNIX signals. You'll create a communication system where a client can send strings to a server using only two signals: `SIGUSR1` and `SIGUSR2`.

## 🎯 Objectives

- Learn about UNIX signals and signal handling
- Implement inter-process communication (IPC)
- Understand bit manipulation and binary encoding
- Master asynchronous communication
- Handle process synchronization

## 🔧 Project Structure

The project consists of two programs:

### Server
- Starts first and displays its PID
- Receives signals from clients
- Reconstructs and displays received messages
- Can handle multiple clients sequentially

### Client
- Takes two parameters: server PID and string to send
- Sends the string to the server using signals
- Converts characters to binary and sends bit by bit

## 📡 Signal Communication

### Available Signals
- `SIGUSR1` - Represents bit `0`
- `SIGUSR2` - Represents bit `1`

### Communication Process
```
1. Client converts each character to binary (8 bits)
2. For each bit:
   - Send SIGUSR1 for bit 0
   - Send SIGUSR2 for bit 1
3. Server receives signals and reconstructs bits
4. After 8 bits, server reconstructs the character
5. Process repeats for each character in the string
```

## 🛠️ Compilation

```bash
make        # Compile both server and client
make clean  # Remove object files
make fclean # Remove object files and executables
make re     # Recompile everything
```

## 📝 Usage Example

### Terminal 1 - Start Server
```bash
./server
Server PID: 12345
Waiting for messages...
```

### Terminal 2 - Send Messages
```bash
./client 12345 "Hello, World!"
# Server receives and displays: Hello, World!

./client 12345 "1337 School"
# Server receives and displays: 1337 School

./client 12345 "Testing signals! 🚀"
# Server receives and displays: Testing signals! 🚀
```

## 🧪 Implementation Details

### Server Implementation
```c
// Key components:
1. Signal handler setup (sigaction)
2. Bit reception and reconstruction
3. Character buffering
4. Message display
5. State management for multiple messages

// Signal handler
void handle_signal(int sig, siginfo_t *info, void *context)
{
    // Reconstruct bits based on SIGUSR1 (0) or SIGUSR2 (1)
    // Build character bit by bit
    // Display when complete character received
}
```

### Client Implementation
```c
// Key components:
1. Convert characters to binary
2. Send each bit as a signal
3. Wait between signals to avoid overflow
4. Handle all characters in the string

// Sending process
void send_char(int pid, char c)
{
    // For each of 8 bits:
    // Send SIGUSR1 or SIGUSR2 based on bit value
    // Small delay between signals (usleep)
}
```

## 💡 Key Concepts

### Signal Handling
```c
#include <signal.h>

// Setup signal handler
struct sigaction sa;
sa.sa_sigaction = handler_function;
sa.sa_flags = SA_SIGINFO;  // Use sa_sigaction instead of sa_handler
sigaction(SIGUSR1, &sa, NULL);
sigaction(SIGUSR2, &sa, NULL);
```

### Sending Signals
```c
#include <signal.h>

kill(pid, SIGUSR1);  // Send signal to process
kill(pid, SIGUSR2);
```

### Bit Manipulation
```c
// Extract bit at position
int bit = (character >> position) & 1;

// Set bit at position
character |= (1 << position);   // Set to 1
character &= ~(1 << position);  // Set to 0
```

## 🏆 Bonus Features

### Acknowledgment System
- Server sends acknowledgment signal back to client
- Client waits for ACK before sending next bit
- Ensures reliable communication
- Prevents signal loss

### Unicode Support
- Handle multibyte characters (UTF-8)
- Display emojis and special characters
- Requires handling multiple bytes per character

## 🧪 Testing Scenarios

Test your implementation with:
- ✅ Short strings ("Hi")
- ✅ Long strings (1000+ characters)
- ✅ Empty strings
- ✅ Special characters ("!@#$%^&*()")
- ✅ Numbers ("0123456789")
- ✅ Unicode characters ("Hello 🌍")
- ✅ Multiple consecutive messages
- ✅ Invalid PID (error handling)

## ⚠️ Common Challenges

1. **Signal Loss**: Signals sent too fast may be lost
   - Solution: Add small delays between signals (`usleep`)

2. **Signal Order**: Signals may arrive out of order
   - Solution: Use proper bit ordering (MSB/LSB first)

3. **Server State**: Managing state between signals
   - Solution: Use static variables to maintain state

4. **Multiple Clients**: Handling overlapping messages
   - Solution: Process messages sequentially

5. **Signal Queue**: Signals can queue up
   - Solution: Proper signal handling and timing

## ✅ Key Learnings

- UNIX signal mechanism
- Inter-process communication
- Bit manipulation and binary operations
- Process synchronization
- Asynchronous programming
- Signal handling with `sigaction`
- Client-server architecture

## 🎓 Skills

`C` `UNIX Signals` `IPC` `Bit Manipulation` `Process Management` `Client-Server`

## 📂 Project Files

- `server.c` - Server implementation
- `client.c` - Client implementation
- `minitalk.h` - Header file with prototypes
- `utils.c` - Helper functions
- `Makefile` - Build configuration

## 🔍 Debugging Tips

```bash
# Monitor signals in real-time (in another terminal)
strace -e trace=signal -p <server_pid>

# Check if signals are being sent
kill -SIGUSR1 <pid>  # Manually send signal

# Debug output
# Add temporary printf statements to track:
# - Bits received
# - Characters reconstructed
# - Signal handler calls
```

## 📚 Useful Functions

```c
// Signal handling
signal()         // Basic signal handler (not recommended)
sigaction()      // Advanced signal handler (recommended)
kill()           // Send signal to process
getpid()         // Get current process ID

// Bit manipulation
>> (right shift)
<< (left shift)
& (bitwise AND)
| (bitwise OR)

// Timing
usleep()         // Microsecond sleep
sleep()          // Second sleep

// Output
write()          // Write to file descriptor
ft_printf()      // Your printf (if using)
```

## 🏁 Success Criteria

- Server displays its PID on startup
- Client successfully sends strings to server
- Server correctly displays received messages
- No signal loss (even with long messages)
- Clean exit with no memory leaks
- Handles errors gracefully
- Bonus: Acknowledgment system works
- Bonus: Unicode characters display correctly

---

**Note**: This project is an excellent introduction to low-level system programming and signal-based IPC!
