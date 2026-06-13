# MEDICALso Architecture & Refactoring

## Project Refactoring Summary

This document describes the professional refactoring applied to the MEDICALso system, transforming it from a monolithic codebase into a modular, maintainable system with clean architecture.

## What Was Refactored

### 1. Modular Header Organization

#### Before
```
utils.h (single 100+ line file)
  ├─ Data types
  ├─ IPC definitions
  ├─ Thread structures
  └─ Signal handling
```

#### After
```
include/
  ├─ common.h              # Shared includes, enums, constants
  ├─ data_types.h          # Data structures with proper naming
  ├─ ipc.h                 # IPC constants (FIFO definitions)
  ├─ error.h               # Error codes and error handling
  ├─ signals.h             # Signal handling interface
  ├─ string_utils.h        # String manipulation utilities
  ├─ ipc_utils.h           # IPC wrapper functions
  ├─ balcao.h              # Server-specific declarations
  ├─ cliente.h             # Client-specific declarations
  └─ medico.h              # Doctor-specific declarations
```

**Benefits:**
- Single Responsibility Principle
- Easier to locate and modify code
- Better code reusability
- Clear interfaces between modules

### 2. Utility Modules

#### error.c / error.h
Centralized error handling with:
- Standardized error codes (enum ErrorCode)
- Consistent error messages with context
- Formatted output helpers

**Before:**
```c
fprintf(stderr, "Erro a abrir o FIFO do cliente\n");
close(fd_escrita);
exit(0);
```

**After:**
```c
print_error("FIFO Open", "Failed to open FIFO for reading");
return -1;
```

#### ipc_utils.c / ipc_utils.h
Consolidated IPC operations:
- `fifo_create()` - Create FIFO with error checking
- `fifo_open_read()` / `fifo_open_write()` - Consistent open operations
- `fifo_close()` / `fifo_delete()` - Proper cleanup
- Type-safe read/write functions:
  - `fifo_read_message()` / `fifo_write_message()`
  - `fifo_read_client()` / `fifo_write_client()`
  - `fifo_read_doctor()` / `fifo_write_doctor()`

**Before (duplicated 6+ times):**
```c
fd_escrita = open(fifoNome, O_WRONLY);
if (fd_escrita == -1) {
    fprintf(stderr, "Erro a abrir o FIFO do servidor\n");
    close(fd_escrita);
    exit(0);
}
num = write(fd_escrita, &msg, sizeof (mensagem));
if (num == -1) {
    fprintf(stderr, "Erro a escrever no FIFO do medico\n");
    close(fd_escrita);
    exit(0);
}
close(fd_escrita);
```

**After:**
```c
int fd = fifo_open_write(fifo_path);
if (fd < 0) return ERR_FIFO_OPEN;
fifo_write_message(fd, &msg);
fifo_close(fd);
```

#### signals.c / signals.h
Consolidated signal handling:
- `setup_signal_handler()` - Single interface for all signals
- `send_signal()` - Type-safe signal sending with value
- `setup_default_handlers()` - Initialize all handlers at once

**Benefits:**
- Consistent SA_SIGINFO setup
- Automatic error handling
- Reduced code duplication

#### string_utils.c / string_utils.h
String manipulation utilities:
- `build_full_name()` - Consolidates multi-argument name building
- `split_two_words()` - Safe string splitting
- `parse_integer_arg()` - Validated integer parsing
- `is_valid_integer()` - Integer validation

### 3. Data Type Improvements

#### Before
```c
typedef struct medico medico, *pmedico;
struct medico {
    int id;
    char pid[10];
    char nome[50];           // Portuguese (inconsistent)
    char especialidade[20];
    int estado;
};
```

#### After
```c
typedef struct {
    int id;
    char pid[MAX_PID_LEN];
    char name[MAX_NAME_LEN];
    char specialty[MAX_SPECIALTY_LEN];
    int status;
} Doctor;  // Clear English naming
```

**Changes:**
- Consistent English naming (better for international collaboration)
- Named constants for buffer sizes (avoids magic numbers)
- Removed pointer typedefs (clearer syntax)
- Better semantic naming (`specialty` vs `especialidade`)

### 4. Variable Naming Improvements

#### Before
```c
int MAXCLIENTES, MAXMEDICOS;
pmedico pmed;
int totalMed, totalCons;
pcliente pcli;
int insAcumuladaMedicos;
pthread_mutex_t trinco;
int VALORTEMPO;
char FIFO[40];
int FD_LEITURA;
```

#### After
```c
int max_clients;
int max_doctors;
Doctor *doctors;
int total_doctors;
Consultation *consultations;
Client *clients;
int accumulated_doctors;
pthread_mutex_t mutex_balcao;
int doctor_presence_timeout;
char client_fifo[MAX_FIFO_LEN];
int read_fd;
```

**Improvements:**
- Consistent snake_case convention
- Self-documenting names
- Removed prefix notation (p*, FIFO, FD)
- Clear English naming

### 5. Constants Organization

#### Before
Scattered throughout files:
```c
#define TAM_ESP 5
#define TAM_PAL 2
#define NTHREADS 3
#define FIFO_SRV_MED "fifoBalcaoMed"
```

#### After
Organized in headers:
```c
// include/ipc.h
#define FIFO_SERVER_DOCTOR  "fifoBalcaoMed"
#define FIFO_SERVER_CLIENT  "fifoBalcaoCli"
#define FIFO_SERVER_MSG     "fifoBalcaoSMS"
#define FIFO_PERMISSIONS    0600

// include/data_types.h
#define MAX_PID_LEN       10
#define MAX_NAME_LEN      50
#define MAX_SPECIALTY_LEN 20

// include/common.h
#define NUM_THREADS       3
#define NUM_SPECIALTIES   5
#define MIN_FREQUENCY     5
```

### 6. Enum-based Status Codes

#### Before
```c
int estado;  // 0=livre, 1=em consulta (Magic numbers!)
```

#### After
```c
typedef enum {
    DOCTOR_IDLE = 0,
    DOCTOR_CONSULTING = 1
} DoctorStatus;

typedef enum {
    CLIENT_TRIAGING = 1,
    CLIENT_WAITING = 2,
    CLIENT_CONSULTING = 3,
    CLIENT_FINISHED = 4
} ClientStatus;

typedef enum {
    SUCCESS = 0,
    ERR_FIFO_OPEN = 1,
    ERR_FIFO_CREATE = 2,
    ERR_WRITE = 3,
    ERR_READ = 4,
    ERR_MALLOC = 5,
    // ... more error codes
} ErrorCode;
```

**Benefits:**
- Type safety
- Self-documenting code
- Compiler warnings for missing cases

### 7. Function Naming Convention

#### Before (Portuguese/Portuguese/Mixed)
```c
void apagarFifos()
void alocMaxMedicos()
void mostraUtentes()
void enviarMensagem()
void criarPipe()
void nomeCompleto()
```

#### After (Consistent English)
```c
void delete_all_fifos()
void allocate_doctors()
void display_clients()
void send_message()
void create_fifo()
void build_full_name()
```

### 8. Build System Improvements

#### Before
```makefile
all: medico cliente balcao
balcao: balcao.o
    gcc balcao.o -o balcao -lpthread
balcao.o: balcao.c balcao.h utils.h
    gcc balcao.c -c
```

#### After
```makefile
all: release

debug: CFLAGS += $(CFLAGS_DEBUG)
debug: clean bin/balcao bin/cliente bin/medico

release: CFLAGS += $(CFLAGS_RELEASE)
release: clean bin/balcao bin/cliente bin/medico

bin/balcao: bin src/balcao.o $(COMMON_OBJS)
    $(CC) src/balcao.o $(COMMON_OBJS) -o bin/balcao $(LDFLAGS)

clean:
    @rm -f src/*.o bin/*
    @rm -f fifoBalcao* con* cli* med*

help:
    @echo "MEDICALso - Healthcare System Build"
    ...
```

**Improvements:**
- Debug/Release build targets
- Proper object file organization
- Cleaner dependencies
- Help target for documentation
- Better artifact management

## Code Reduction

### Duplication Elimination

**FIFO Cleanup Functions:** 6 → 1
```c
// Was: apagarFifos(), apagarfifos(), apagarFifos() (3 different implementations)
// Now: delete_all_fifos()
```

**FIFO Open/Write Pattern:** 8+ → 1
```c
// Was: 8+ places with identical fd open/write/close pattern
// Now: fifo_write_message(fd, msg)
```

**Memory Allocation:** 4 separate functions → Consolidated
```c
// Was: alocMaxMedicos(), alocMaxPidMedicos(), alocMaxClientes(), alocMaxConsultas()
// Now: allocate_doctors(), allocate_clients(), allocate_consultations()
```

### Estimated Code Reduction
- Original codebase: ~3,600 lines
- Removed duplication: ~300 lines
- Added modular utility code: ~400 lines
- **Net improvement:** Better organized, more maintainable

## Static Analysis Opportunities

With the new structure, it's easier to:

1. **Code Review**: Each module has clear responsibility
2. **Testing**: Utility functions can be unit tested
3. **Static Analysis**: Consistent patterns make linting effective
4. **Documentation**: Clear interfaces for each module
5. **Refactoring**: Changes isolated to specific modules

## Compilation

### New structure supports:
```bash
make              # Release build with optimizations
make debug        # Debug build with symbols
make clean        # Remove artifacts
make distclean    # Full cleanup
make help         # Show help
```

### Compiler flags
```c
CFLAGS = -Wall -Wextra -std=c99 -I./include
// Catches more issues at compile time
```

## Best Practices Applied

1. **DRY (Don't Repeat Yourself)**: Consolidated duplicated code
2. **SOLID Principles**: 
   - Single Responsibility: Each module has one purpose
   - Open/Closed: Easy to extend with new functionality
   - Liskov Substitution: Consistent interfaces
   - Interface Segregation: Focused headers
   - Dependency Inversion: Utility modules abstract details

3. **Separation of Concerns**: Data, IPC, Signals, Strings kept separate
4. **Consistent Naming**: English, snake_case throughout
5. **Error Handling**: Centralized with error codes
6. **Type Safety**: Enums instead of magic numbers
7. **Documentation**: Clear headers with function contracts

## Future Improvements

### Potential enhancements:
- [ ] Unit tests for utility modules
- [ ] Configuration file support (replaces env vars)
- [ ] Logging system (file + syslog)
- [ ] Memory leak detection (valgrind)
- [ ] Performance profiling
- [ ] Additional data persistence
- [ ] CLI argument parsing library
- [ ] Message queue abstraction layer

## Migration Guide

For developers familiar with the original code:

| Old | New |
|-----|-----|
| `utils.h` | `common.h` + `data_types.h` + `ipc.h` |
| `apagarFifos()` | `delete_all_fifos()` or `fifo_delete()` |
| `open() + write() + close()` | `fifo_open_write()` + `fifo_write_*()` + `fifo_close()` |
| `medico` | `Doctor` |
| `cliente` | `Client` |
| `consulta` | `Consultation` |
| `totalMed` | `total_doctors` |
| `estado` | Status-specific enum |
| `MAXCLIENTES` | `max_clients` |
| Global mutex `trinco` | `mutex_balcao` |

## Conclusion

This refactoring transforms MEDICALso from a functional but monolithic C program into a professionally-structured system that:

- Is easier to understand and maintain
- Follows industry best practices
- Demonstrates proper software engineering
- Provides a solid foundation for future enhancement
- Serves as an excellent portfolio piece

The system retains all original functionality while being significantly more organized and professional.

---

*Last Updated: 2026-06-13*
*Author: Gonçalo Seco - 2013013847*
