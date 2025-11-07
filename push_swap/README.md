# push_swap

## 📖 Project Overview

push_swap is a sorting algorithm project where you must sort a stack of integers using a limited set of operations and two stacks. The goal is to sort with the minimum number of operations possible.

## 🎯 Objectives

- Implement an efficient sorting algorithm with constraints
- Understand algorithm complexity
- Optimize for the minimum number of operations
- Master stack data structures
- Learn about algorithmic problem-solving

## 📚 The Rules

### Two Stacks
- **Stack A**: Contains the initial random list of integers (to be sorted)
- **Stack B**: Empty at the start (helper stack)
- **Goal**: Sort stack A in ascending order (smallest at top)

### Available Operations

| Operation | Description |
|-----------|-------------|
| `sa` | Swap the first 2 elements at the top of stack A |
| `sb` | Swap the first 2 elements at the top of stack B |
| `ss` | `sa` and `sb` at the same time |
| `pa` | Push the top element of stack B to stack A |
| `pb` | Push the top element of stack A to stack B |
| `ra` | Rotate stack A up (first element becomes last) |
| `rb` | Rotate stack B up |
| `rr` | `ra` and `rb` at the same time |
| `rra` | Reverse rotate stack A (last element becomes first) |
| `rrb` | Reverse rotate stack B |
| `rrr` | `rra` and `rrb` at the same time |

## 🛠️ Compilation

```bash
make        # Compile push_swap
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Recompile everything
```

## 📝 Usage Example

```bash
# Basic usage
./push_swap 2 1 3 6 5 8
# Output: sa, pb, pb, sa, pa, pa

# With negative numbers
./push_swap -5 2 -10 15 0
# Output: <operations to sort>

# Large set
./push_swap $(seq 1 100 | shuf)
# Output: <many operations to sort>

# Test with ARG (recommended way)
ARG="4 67 3 87 23"; ./push_swap $ARG
```

## 🎲 Checker Program (Bonus)

The checker program verifies if operations correctly sort the stack:

```bash
# Correct sorting
ARG="3 2 1"; ./push_swap $ARG | ./checker $ARG
OK

# Wrong sorting or invalid operations
echo -e "sa\npb\nwrong_op" | ./checker 3 2 1
Error

# Manual testing
./checker 3 2 1
sa
rra
pa
^D  # Ctrl+D to end input
KO  # Not sorted or Error
```

## 🧮 Algorithm Strategies

### For 3 Numbers
Simple case - maximum 2-3 operations needed.

### For 5 Numbers
- Push smallest numbers to stack B
- Sort remaining 3 in stack A
- Push back from B to A

### For 100 Numbers
Recommended: **Chunk/Segment method**
- Divide numbers into chunks
- Push chunks to stack B strategically
- Push back to A in sorted order
- Target: ~700 operations or less

### For 500 Numbers
Optimized chunk method
- Larger chunks
- Better pivot selection
- Smart rotation decisions
- Target: ~5500 operations or less

### Common Algorithms
1. **Quick Sort adaptation**: Use pivots and partitioning
2. **Chunk/Range method**: Split into ranges and process
3. **Radix Sort**: Sort by binary digits
4. **Insertion Sort**: For small sets

## 📊 Grading Scale

### For 3 numbers:
- ≤3 operations: 5/5 points

### For 5 numbers:
- ≤12 operations: 5/5 points

### For 100 numbers:
- <700 operations: 5/5 points
- <900 operations: 4/5 points
- <1100 operations: 3/5 points
- <1300 operations: 2/5 points
- <1500 operations: 1/5 points

### For 500 numbers:
- <5500 operations: 5/5 points
- <7000 operations: 4/5 points
- <8500 operations: 3/5 points
- <10000 operations: 2/5 points
- <11500 operations: 1/5 points

## 🧪 Testing

### Manual Testing
```bash
# Test 3 numbers
./push_swap 2 1 0

# Test 5 numbers
./push_swap 5 4 3 2 1

# Test 100 numbers
ARG=$(seq 1 100 | shuf); ./push_swap $ARG | wc -l

# Test with checker
ARG=$(seq 1 100 | shuf); ./push_swap $ARG | ./checker $ARG
```

### Automated Testing Script
```bash
#!/bin/bash
# Test multiple times and get average
count=0
sum=0
for i in {1..100}; do
    ARG=$(seq 1 100 | shuf)
    result=$(./push_swap $ARG | wc -l)
    sum=$((sum + result))
    count=$((count + 1))
done
average=$((sum / count))
echo "Average operations for 100 numbers: $average"
```

### Edge Cases
```bash
# Already sorted
./push_swap 1 2 3 4 5

# Reverse sorted
./push_swap 5 4 3 2 1

# Duplicate numbers (should show Error)
./push_swap 1 2 2 3

# Invalid arguments
./push_swap abc
./push_swap 1 2 3a
./push_swap 2147483648  # Out of int range

# Empty or single number
./push_swap
./push_swap 42
```

## 💡 Implementation Tips

### Data Structure
```c
typedef struct s_stack
{
    int *array;        // Array of integers
    int size;          // Current size
    int capacity;      // Maximum capacity
}   t_stack;
```

### Key Functions
```c
// Stack operations
void sa(t_stack *a);
void pb(t_stack *a, t_stack *b);
void ra(t_stack *a);
void rra(t_stack *a);

// Algorithm helpers
int find_min(t_stack *stack);
int find_max(t_stack *stack);
int is_sorted(t_stack *stack);
int get_position(t_stack *stack, int value);

// Parsing
int *parse_numbers(int argc, char **argv, int *size);
int has_duplicates(int *array, int size);
```

### Optimization Strategies
1. **Combine operations**: Use `ss`, `rr`, `rrr` when possible
2. **Minimize rotations**: Choose between `ra` and `rra` wisely
3. **Smart chunking**: Determine optimal chunk sizes
4. **Look ahead**: Plan multiple moves ahead
5. **Cost calculation**: Calculate cost of different approaches

## ✅ Key Learnings

- Algorithm design and optimization
- Complexity analysis (time and space)
- Stack data structure manipulation
- Problem-solving with constraints
- Cost-benefit analysis
- Greedy algorithms
- Dynamic programming concepts

## 🎓 Skills

`C` `Algorithms` `Data Structures` `Optimization` `Complexity Analysis` `Problem Solving`

## 📂 Project Files

- `push_swap.c` - Main program
- `operations.c` - Stack operations (sa, pb, etc.)
- `algorithm.c` - Sorting algorithm
- `parsing.c` - Input validation and parsing
- `utils.c` - Helper functions
- `push_swap.h` - Header file
- `checker.c` - Bonus: Checker program
- `Makefile` - Build configuration

## 🔍 Common Mistakes

- Not handling errors (duplicates, non-integers, out of range)
- Not optimizing for different input sizes
- Using the same algorithm for 3, 5, 100, and 500 numbers
- Not checking if stack is already sorted before starting
- Memory leaks
- Infinite loops with certain inputs

## 📚 Useful Resources

- Visualizer: https://github.com/o-reo/push_swap_visualizer
- Tester: https://github.com/lmalki-h/push_swap_tester
- Algorithm explanations: Study sorting algorithms (Quick Sort, Merge Sort, Radix Sort)

## 🏁 Success Criteria

- Correctly sorts any valid input
- Handles all errors appropriately
- Meets operation count requirements
- No memory leaks
- No segmentation faults
- Checker program works correctly (bonus)
- Code follows norminette standards

---

**Note**: This project teaches you that sometimes the best solution isn't the most elegant one—it's the one that works within the constraints!
