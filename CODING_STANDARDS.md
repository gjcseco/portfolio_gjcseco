# MEDICALso Coding Standards

This document defines the coding standards and conventions used in the MEDICALso project to maintain consistency and professional quality.

## 1. Naming Conventions

### Variables
- **Local variables**: `snake_case`
  ```c
  int total_doctors;
  char *client_name;
  pthread_mutex_t mutex_balcao;
  ```

- **Global variables**: `snake_case` with clear purpose
  ```c
  int max_clients = 0;
  Doctor *doctors = NULL;
  int total_consultations = 0;
  ```

- **Constants**: `UPPER_CASE` or define in appropriate header
  ```c
  #define MAX_NAME_LEN 50
  #define NUM_THREADS  3
  ```

### Functions
- **Public functions**: `snake_case`, descriptive
  ```c
  int allocate_doctors(void);
  void display_waiting_list(void);
  int fifo_write_message(int fd, const Message *msg);
  ```

- **Static functions**: `snake_case` with `_` prefix (optional)
  ```c
  static int _validate_specialty(const char *specialty);
  static void _cleanup_resources(void);
  ```

### Types
- **Struct names**: `PascalCase`
  ```c
  typedef struct {
      int id;
      char name[MAX_NAME_LEN];
  } Doctor;
  
  typedef struct {
      int code;
      char message[256];
  } Error;
  ```

- **Enum names**: `PascalCase` with `_` separator
  ```c
  typedef enum {
      DOCTOR_IDLE = 0,
      DOCTOR_CONSULTING = 1
  } DoctorStatus;
  ```

- **Pointer types**: Use explicit pointers, not `pType` notation
  ```c
  // Don't:
  pmedico pm;
  
  // Do:
  Doctor *doctor;
  ```

## 2. Code Organization

### File Structure
```c
// Include guards
#ifndef MODULE_H
#define MODULE_H

// System includes
#include <stdio.h>
#include <stdlib.h>

// Project includes
#include "common.h"
#include "error.h"

// Constants
#define BUFFER_SIZE 256

// Type definitions
typedef struct { ... } MyType;
typedef enum { ... } MyEnum;

// Function declarations
int my_function(int arg);

#endif /* MODULE_H */
```

### Include Order
1. System headers (`<stdio.h>`, `<stdlib.h>`, etc.)
2. POSIX headers (`<unistd.h>`, `<sys/types.h>`, etc.)
3. Project headers (`"common.h"`, `"error.h"`, etc.)

## 3. Formatting

### Indentation
- **4 spaces per indentation level** (not tabs)
- No mixed tabs and spaces

```c
void function(void) {
    if (condition) {
        do_something();
        do_another_thing();
    }
}
```

### Line Length
- Aim for **80-100 characters** maximum
- Break long lines logically:

```c
// Good
int result = perform_complex_operation(arg1, arg2,
                                       arg3, arg4);

// Good
if (condition1 && condition2 &&
    condition3 && condition4) {
    // ...
}
```

### Braces
- Opening brace on same line (K&R style)
- Closing brace on separate line

```c
if (condition) {
    statement;
} else {
    other_statement;
}
```

### Spacing
- Space after keywords: `if`, `for`, `while`
  ```c
  if (condition) { ... }  // Good
  if(condition) { ... }   // Bad
  ```

- Space around operators:
  ```c
  int x = a + b * c;  // Good
  int x = a+b*c;      // Bad
  ```

- No space before function call:
  ```c
  result = function(arg);  // Good
  result = function (arg); // Bad
  ```

## 4. Comments

### When to Comment
- **Why, not what**: Code should be self-explanatory
  ```c
  // Good: Explains reasoning
  if (remaining_time < TIMEOUT_THRESHOLD) {
      // Prevent timeout during peak hours
      extend_timeout(additional_time);
  }
  
  // Bad: Restates code
  // Increment counter
  counter++;
  ```

- **Complex algorithms**: Explain non-obvious logic
  ```c
  // Use binary search for O(log n) lookup
  mid = (low + high) / 2;
  ```

- **Workarounds**: Document temporary fixes
  ```c
  // FIXME: This works around a race condition in older kernels
  // Remove when minimum kernel version >= 5.10
  if (kernel_version < 5.10) {
      // ...
  }
  ```

### Comment Style
- Single-line: `//`
- Multi-line: `/* ... */` for blocks

```c
// Single-line comment for single statements

/* Multi-line comment
   for longer explanations
   across several lines */
```

- **No** multi-paragraph docstrings
  ```c
  // Bad: Too verbose for in-code comments
  /* This function allocates memory for the doctor array.
     It checks if the system has been initialized first.
     If allocation fails, it calls error handler.
     Returns SUCCESS or ERR_MALLOC. */
  
  // Good: Function declaration has this in header
  int allocate_doctors(void);
  ```

## 5. Function Design

### Function Signatures
```c
// Good: Clear intent, obvious return meaning
int allocate_memory(size_t size);
void cleanup_resources(void);
ErrorCode validate_input(const char *input);

// Bad: Ambiguous return values, poor naming
int do_stuff(int x);
int process(void *p);
```

### Return Values
- **Success-oriented**: Return 0 or SUCCESS on success
  ```c
  int allocate_doctors(void) {
      // ...
      return SUCCESS;  // or 0
  }
  ```

- **Use error codes for failures**:
  ```c
  if (doctors == NULL) {
      return ERR_MALLOC;
  }
  ```

### Parameter Order
1. Output parameters first (if any)
2. Input parameters
3. Callbacks/function pointers last

```c
int read_file(FILE *output, const char *filename);
void process_list(Item *result, const Item *source, int count);
```

## 6. Error Handling

### Always Check Return Values
```c
// Good
int fd = fifo_open_read(path);
if (fd < 0) {
    print_error("FIFO", "Failed to open");
    return ERR_FIFO_OPEN;
}

// Bad: Ignoring return value
fifo_open_read(path);
fifo_read_message(fd, &msg);
```

### Use Error Codes
```c
typedef enum {
    SUCCESS = 0,
    ERR_FIFO_OPEN = 1,
    ERR_WRITE = 2,
    ERR_MALLOC = 3,
} ErrorCode;

// Usage:
if (allocate_memory() != SUCCESS) {
    // handle error
}
```

### Resource Cleanup
```c
// Good: Cleanup on error
int fd = open(path, O_RDONLY);
if (fd < 0) {
    print_error("File", "Cannot open");
    return -1;
}

ssize_t n = read(fd, buffer, size);
close(fd);  // Always cleanup
return (n > 0) ? n : -1;
```

## 7. Memory Management

### Dynamic Allocation
```c
// Good: Check return value
Doctor *doctors = malloc(count * sizeof(Doctor));
if (doctors == NULL) {
    print_error("Memory", "Allocation failed");
    return ERR_MALLOC;
}

// Use after allocation
// ...

// Good: Cleanup
free(doctors);
doctors = NULL;  // Prevent use-after-free
```

### Struct Initialization
```c
// Good: Explicit initialization
Doctor doc = {
    .id = 1,
    .status = DOCTOR_IDLE
};
strncpy(doc.name, name, MAX_NAME_LEN - 1);
doc.name[MAX_NAME_LEN - 1] = '\0';
```

## 8. String Handling

### Use `strncpy` not `strcpy`
```c
// Bad: Buffer overflow risk
strcpy(buffer, source);

// Good: Bounded copy
strncpy(buffer, source, MAX_LEN - 1);
buffer[MAX_LEN - 1] = '\0';
```

### Use `snprintf` not `sprintf`
```c
// Bad: Potential overflow
sprintf(path, FIFO_FMT, pid);

// Good: Bounded formatting
snprintf(path, MAX_FIFO_LEN, FIFO_CLIENT_FMT, pid);
```

## 9. Constants and Macros

### Define in Headers
```c
// include/data_types.h
#define MAX_NAME_LEN 50
#define MAX_PID_LEN  10

// Not scattered in implementation files
```

### Use Enums for Related Constants
```c
// Good: Type-safe, readable
typedef enum {
    PRIORITY_EMERGENCY = 1,
    PRIORITY_URGENT = 2,
    PRIORITY_NORMAL = 3
} Priority;

// Bad: Magic numbers
if (priority == 1) { ... }
```

## 10. Compilation Flags

### Always compile with warnings
```bash
gcc -Wall -Wextra -std=c99 -pedantic ...
```

### Compiler flags used:
```makefile
CFLAGS = -Wall -Wextra -std=c99 -I./include
CFLAGS_DEBUG = $(CFLAGS) -g -O0 -DDEBUG
CFLAGS_RELEASE = $(CFLAGS) -O2 -DNDEBUG
```

## 11. Testing and Validation

### Input Validation
```c
// Good: Validate all inputs
int process_data(const char *input, size_t len) {
    if (input == NULL || len == 0) {
        print_error("Input", "Invalid parameters");
        return ERR_INVALID_ARG;
    }
    // ...
}
```

### Bounds Checking
```c
// Good: Check array bounds
if (index >= total_doctors || index < 0) {
    return ERR_INVALID_ARG;
}
doctor = &doctors[index];
```

## 12. Static Assertions

Use for compile-time checks:
```c
// Ensure struct sizes are reasonable
_Static_assert(sizeof(Doctor) < 256, 
               "Doctor struct too large");
```

## 13. Thread Safety

### Mutex Usage
```c
// Good: Always lock/unlock in pairs
pthread_mutex_lock(&mutex);
// Critical section
critical_operation();
pthread_mutex_unlock(&mutex);

// Better: Consider error cases
if (pthread_mutex_lock(&mutex) != 0) {
    print_error("Mutex", "Lock failed");
    return ERR_THREAD;
}
critical_operation();
pthread_mutex_unlock(&mutex);
```

### Avoid Global State
```c
// Bad: Global mutable state without sync
int global_counter = 0;

// Good: Protected by mutex
int protected_counter = 0;
pthread_mutex_t counter_mutex;

void increment_counter(void) {
    pthread_mutex_lock(&counter_mutex);
    protected_counter++;
    pthread_mutex_unlock(&counter_mutex);
}
```

## 14. Version Control

### Commit Messages
```
[FEATURE] Add new IPC module

Consolidate FIFO operations into ipc_utils.c for better
code reuse and error handling. All write operations now
return standardized error codes.

Fixes: duplication of open/write/close pattern
Closes: issue #23
```

### Avoid Committing
- Build artifacts (bin/, *.o)
- FIFO pipes
- IDE configuration
- Debug output
- Temporary files

Use `.gitignore` for these.

## 15. Code Review Checklist

Before committing, verify:

- [ ] Code follows naming conventions
- [ ] No magic numbers (use constants)
- [ ] All errors are checked
- [ ] Resources are properly cleaned up
- [ ] No buffer overflows (use strncpy, snprintf)
- [ ] Memory is freed when allocated
- [ ] Mutexes are always locked/unlocked in pairs
- [ ] Comments explain "why", not "what"
- [ ] Functions are focused and reasonably sized
- [ ] Code compiles with `-Wall -Wextra`

## Example: Good Code

```c
/* File: src/ipc_utils.c
   Purpose: IPC utility functions for FIFO operations
*/

#include "../include/ipc_utils.h"
#include "../include/error.h"
#include <fcntl.h>
#include <unistd.h>

int fifo_write_message(int fd, const Message *msg)
{
    if (fd < 0 || msg == NULL) {
        return ERR_INVALID_ARG;
    }

    ssize_t n = write(fd, msg, sizeof(Message));
    if (n != sizeof(Message)) {
        if (n == -1) {
            print_error("FIFO Write", ERROR_FIFO_WRITE);
        }
        return ERR_WRITE;
    }

    return SUCCESS;
}

void fifo_close(int fd)
{
    if (fd >= 0) {
        close(fd);
    }
}
```

## References

- POSIX C Programming
- Linux System Programming (Michael Kerrisk)
- Code Complete (Steve McConnell)
- The C Programming Language (Kernighan & Ritchie)

---

*Last Updated: 2026-06-13*
*Applies to: MEDICALso v2.0+*
