# philosophers

## 📖 Project Overview

The Dining Philosophers Problem is a classic synchronization problem in computer science. This project teaches you about threads, mutexes, and concurrent programming by simulating philosophers sitting at a round table doing one of three things: eating, thinking, or sleeping.

## 🎯 Objectives

- Learn about multithreading
- Master mutexes and synchronization
- Understand race conditions and deadlocks
- Prevent data races
- Handle concurrent resource access
- Implement proper cleanup and error handling

## 🍝 The Problem

### Setup
- One or more philosophers sit at a round table
- A large bowl of spaghetti is placed in the center
- Forks are placed between each pair of philosophers
- A philosopher needs **two forks** to eat

### Rules
1. Philosophers alternate between **eating**, **thinking**, and **sleeping**
2. When eating, a philosopher needs both left and right forks
3. After eating, they put down both forks and sleep
4. After sleeping, they start thinking
5. Simulation stops when a philosopher dies of starvation
6. Philosophers don't communicate with each other

### Timing
- `time_to_die`: Time (ms) before a philosopher dies without eating
- `time_to_eat`: Time (ms) a philosopher spends eating
- `time_to_sleep`: Time (ms) a philosopher spends sleeping
- `number_of_times_each_philosopher_must_eat`: (optional) Simulation stops after this

## 🛠️ Compilation

```bash
make        # Compile philosophers
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Recompile everything
```

## 📝 Usage Example

```bash
# Basic usage: philo_num time_to_die time_to_eat time_to_sleep [must_eat_count]

# 4 philosophers, 410ms to die, 200ms eating, 200ms sleeping
./philo 4 410 200 200
# Output: Philosophers will die eventually

# 5 philosophers, 800ms to die, 200ms eating, 200ms sleeping
./philo 5 800 200 200
# Output: Philosophers should survive indefinitely

# With must_eat count: Stop after each ate 5 times
./philo 5 800 200 200 5
# Output: Simulation stops when all ate 5 times

# Edge case: 1 philosopher (should die with only 1 fork)
./philo 1 800 200 200
# Output: Philosopher dies (can't eat with 1 fork)

# Invalid arguments
./philo 4 -100 200 200    # Error: negative values
./philo 0 800 200 200     # Error: need at least 1 philosopher
./philo 4 800 200         # Error: missing arguments
```

## 📊 Output Format

Each state change must be printed:
```
[timestamp_in_ms] [philosopher_id] has taken a fork
[timestamp_in_ms] [philosopher_id] is eating
[timestamp_in_ms] [philosopher_id] is sleeping
[timestamp_in_ms] [philosopher_id] is thinking
[timestamp_in_ms] [philosopher_id] died
```

Example output:
```
0 1 has taken a fork
0 1 has taken a fork
0 1 is eating
0 3 has taken a fork
0 3 has taken a fork
0 3 is eating
200 1 is sleeping
200 3 is sleeping
200 2 has taken a fork
200 2 has taken a fork
200 2 is eating
400 1 is thinking
```

### Output Rules
- Timestamps are in milliseconds since simulation start
- No philosopher message should be delayed by more than 10ms
- Death message should appear within 10ms of actual death
- Messages should not overlap or get mixed
- Death message is the last message printed

## 🧵 Mandatory Part - Threads & Mutexes

### Requirements
- Each philosopher is a **thread**
- Each fork is protected by a **mutex**
- Prevent philosophers from duplicating forks
- Avoid race conditions and deadlocks

### Key Challenges
1. **Deadlock Prevention**: All philosophers can't pick up left fork first
2. **Data Races**: Protect shared data (death flag, last meal time)
3. **Precise Timing**: Death detection must be accurate
4. **Clean Exit**: Properly join threads and destroy mutexes

### Implementation Strategy
```c
// Main structures
typedef struct s_philo
{
    int id;
    int meals_eaten;
    long last_meal_time;
    pthread_t thread;
    pthread_mutex_t *left_fork;
    pthread_mutex_t *right_fork;
    struct s_data *data;
}   t_philo;

typedef struct s_data
{
    int philo_count;
    int time_to_die;
    int time_to_eat;
    int time_to_sleep;
    int must_eat_count;
    long start_time;
    int someone_died;
    pthread_mutex_t *forks;
    pthread_mutex_t write_mutex;
    pthread_mutex_t death_mutex;
    t_philo *philos;
}   t_data;
```

### Philosopher Routine
```c
void *philosopher_routine(void *arg)
{
    t_philo *philo = (t_philo *)arg;
    
    while (!simulation_ended(philo->data))
    {
        think(philo);
        take_forks(philo);
        eat(philo);
        put_down_forks(philo);
        sleep_philo(philo);
    }
    return (NULL);
}
```

## 🏆 Bonus Part - Processes & Semaphores

### Requirements
- Each philosopher is a **process** (not thread)
- Use **semaphores** instead of mutexes
- Forks are available in the middle of the table
- All forks are represented by a single semaphore

### Differences from Mandatory
- `fork()` instead of `pthread_create()`
- `sem_open()` / `sem_wait()` / `sem_post()` instead of mutex functions
- Semaphore for available forks
- Need to clean up semaphores: `sem_unlink()`

## 💡 Key Concepts

### Thread Synchronization
```c
#include <pthread.h>

// Create thread
pthread_create(&thread, NULL, routine, arg);

// Wait for thread
pthread_join(thread, NULL);

// Mutex operations
pthread_mutex_init(&mutex, NULL);
pthread_mutex_lock(&mutex);
pthread_mutex_unlock(&mutex);
pthread_mutex_destroy(&mutex);
```

### Semaphores (Bonus)
```c
#include <semaphore.h>

// Create/open semaphore
sem_t *sem = sem_open("/forks", O_CREAT, 0644, fork_count);

// Wait (decrement)
sem_wait(sem);

// Post (increment)
sem_post(sem);

// Clean up
sem_close(sem);
sem_unlink("/forks");
```

### Timing Functions
```c
#include <sys/time.h>

long get_time(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void precise_usleep(long time_ms)
{
    long start = get_time();
    while (get_time() - start < time_ms)
        usleep(500);  // Sleep in small increments
}
```

## 🧪 Testing Scenarios

### Should NOT Die
```bash
./philo 4 410 200 200     # Tight but possible
./philo 5 800 200 200     # Comfortable timing
./philo 4 410 200 100     # Quick sleep
```

### Should Die
```bash
./philo 4 310 200 100     # Not enough time
./philo 2 400 200 200     # Even number, tight timing
```

### Edge Cases
```bash
./philo 1 800 200 200     # One philosopher (dies)
./philo 2 800 200 200     # Two philosophers (edge case)
./philo 200 800 200 200   # Many philosophers
./philo 5 800 200 200 7   # With must_eat count
```

### Stress Tests
```bash
# No death for 10 seconds
timeout 10 ./philo 5 800 200 200

# Large numbers
./philo 200 410 200 200

# Long simulation
./philo 4 410 200 200 50
```

## ⚠️ Common Pitfalls

1. **Data Races**: Not protecting shared variables
   - Solution: Use mutexes for all shared data

2. **Deadlock**: All philosophers hold one fork and wait for another
   - Solution: Odd/even philosopher strategy or limit concurrent access

3. **Late Death Detection**: Death message comes too late
   - Solution: Separate monitoring thread checking continuously

4. **Busy Waiting**: Using `usleep` incorrectly
   - Solution: Use precise timing with small sleep intervals

5. **Resource Leaks**: Not freeing memory or destroying mutexes
   - Solution: Proper cleanup in all exit paths

6. **Message Overlapping**: Mixed output
   - Solution: Protect print statements with mutex

## ✅ Key Learnings

- Multithreading concepts
- Mutex usage and synchronization
- Deadlock and race condition prevention
- Semaphores (bonus)
- Process vs Thread differences
- Precise timing in concurrent programs
- Resource management in multithreaded environment

## 🎓 Skills

`C` `Multithreading` `Mutexes` `Semaphores` `Synchronization` `Concurrent Programming` `Deadlock Prevention`

## 📂 Project Files

- `philo.c` - Main program
- `init.c` - Initialization
- `routine.c` - Philosopher routine
- `monitor.c` - Death monitoring
- `utils.c` - Helper functions (timing, printing)
- `philo.h` - Header file
- `Makefile` - Build configuration

## 🔍 Debugging Tips

```bash
# Use valgrind for thread errors
valgrind --tool=helgrind ./philo 4 410 200 200

# Check for data races
valgrind --tool=drd ./philo 4 410 200 200

# Add debug output
# Print philosopher states and timing information

# Use thread sanitizer
gcc -fsanitize=thread -g philo.c
```

## 🏁 Success Criteria

- No philosopher dies when they shouldn't
- Death is detected within 10ms
- No data races (pass helgrind/drd)
- No memory leaks
- Clean thread termination
- Proper mutex/semaphore usage
- Output messages not mixed
- Handles all edge cases

---

**Note**: This project teaches you that concurrency is hard, but with proper synchronization and careful design, complex systems can work smoothly!
