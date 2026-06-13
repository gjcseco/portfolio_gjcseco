# Project Structure

Professional organization of the MEDICALso healthcare system.

## Directory Layout

```
MEDICALso/
│
├── 📄 README.md                    # Main project documentation
├── 📄 QUICK_START.md               # 5-minute setup guide
├── 📄 ARCHITECTURE.md              # Technical architecture
├── 📄 CODING_STANDARDS.md          # Development guidelines
├── 📄 REFACTORING_SUMMARY.md       # Improvements made
├── 📄 PROJECT_STRUCTURE.md         # This file
│
├── 📄 Makefile                     # Build system
├── 📄 .gitignore                   # Git ignore rules
│
├── 📁 include/                     # Public headers (modular)
│   ├── common.h                    # Shared includes & constants
│   ├── data_types.h                # Data structure definitions
│   ├── ipc.h                       # IPC constants
│   ├── error.h                     # Error handling
│   ├── signals.h                   # Signal handling
│   ├── string_utils.h              # String utilities
│   ├── ipc_utils.h                 # IPC wrappers
│   ├── balcao.h                    # Server interface
│   ├── cliente.h                   # Client interface
│   └── medico.h                    # Doctor interface
│
├── 📁 src/                         # Source files
│   ├── balcao.c                    # Healthcare server
│   ├── cliente.c                   # Patient client
│   ├── medico.c                    # Doctor module
│   ├── classificador.c             # Symptom classifier
│   │
│   ├── error.c                     # Error handling (NEW)
│   ├── ipc_utils.c                 # IPC utilities (NEW)
│   ├── signals.c                   # Signal handling (NEW)
│   └── string_utils.c              # String utilities (NEW)
│
├── 📁 bin/                         # Compiled binaries (created on build)
│   ├── balcao                      # Server executable
│   ├── cliente                     # Client executable
│   ├── medico                      # Doctor executable
│   └── classificador               # Classifier executable
│
├── 📁 build/                       # Build artifacts (old, can be removed)
│
└── 📁 nbproject/                   # NetBeans project (legacy)
```

## File Descriptions

### Documentation Files

| File | Size | Purpose |
|------|------|---------|
| `README.md` | 180 lines | Project overview, architecture diagrams, usage |
| `QUICK_START.md` | 130 lines | Step-by-step setup and first run |
| `ARCHITECTURE.md` | 400 lines | Technical design, IPC mechanisms, algorithms |
| `CODING_STANDARDS.md` | 300 lines | Development conventions and best practices |
| `REFACTORING_SUMMARY.md` | 200 lines | What was refactored and why |
| `PROJECT_STRUCTURE.md` | This file | Directory organization |

### Header Files

#### Core Architecture
- **common.h** - Shared includes, enums, constants for all modules
- **data_types.h** - Struct definitions (Doctor, Client, Consultation, etc.)

#### System Abstraction
- **ipc.h** - FIFO path constants and permissions
- **error.h** - Error codes and error reporting
- **signals.h** - Signal handling interface

#### Utility Libraries
- **string_utils.h** - String manipulation functions
- **ipc_utils.h** - Type-safe IPC wrapper functions

#### Component Interfaces
- **balcao.h** - Server (healthcare center) interface
- **cliente.h** - Patient client interface
- **medico.h** - Doctor module interface

### Source Files

#### Main Applications (Original Code)
- **balcao.c** (1600 lines) - Central server managing everything
- **cliente.c** (400 lines) - Patient application
- **medico.c** (500 lines) - Doctor application
- **classificador.c** (100 lines) - Symptom classification subprocess

#### Utility Modules (New Modular Code)
- **error.c** (30 lines) - Centralized error handling
- **ipc_utils.c** (130 lines) - FIFO operation abstractions
- **signals.c** (40 lines) - Signal handling utilities
- **string_utils.c** (70 lines) - String manipulation utilities

### Build Files
- **Makefile** - Compilation rules and targets
- **.gitignore** - Version control exclusions

## Module Dependencies

```
balcao.c
  ├─ common.h (constants, includes)
  ├─ error.c (error reporting)
  ├─ ipc_utils.c (FIFO operations)
  ├─ signals.c (signal handling)
  └─ string_utils.c (string operations)

cliente.c
  ├─ common.h
  ├─ error.c
  ├─ ipc_utils.c
  ├─ signals.c
  └─ string_utils.c

medico.c
  ├─ common.h
  ├─ error.c
  ├─ ipc_utils.c
  ├─ signals.c
  └─ string_utils.c

classificador.c
  └─ (Standard library only)
```

## Build Artifacts

After running `make`:

```
bin/
├── balcao              # ~45 KB (release)
├── cliente             # ~35 KB (release)
├── medico              # ~40 KB (release)
└── classificador       # ~15 KB (release)
```

Temporary files (automatically cleaned):
```
src/*.o                 # Object files
fifoBalcao*             # FIFO pipes
con*                    # Consultation pipes
cli*                    # Client pipes
med*                    # Doctor pipes
```

## Header Hierarchy

```
common.h (shared core)
    ├── data_types.h (structures)
    │   └── error.h (error codes)
    │
    ├── ipc.h (constants)
    │
    ├── signals.h (signal interface)
    │
    ├── string_utils.h (utilities)
    │
    └── ipc_utils.h (IPC abstractions)
        └── All other headers as needed
```

## Code Metrics

### By File
| File | Lines | Type | Role |
|------|-------|------|------|
| balcao.c | 1,600 | Server | Main application |
| cliente.c | 400 | Client | Application |
| medico.c | 500 | Client | Application |
| classificador.c | 100 | Utility | Subprocess |
| **Application Total** | **2,600** | | User-facing |
| | | | |
| error.c | 30 | Utility | Framework |
| ipc_utils.c | 130 | Utility | Framework |
| signals.c | 40 | Utility | Framework |
| string_utils.c | 70 | Utility | Framework |
| **Utility Total** | **270** | | Infrastructure |
| | | | |
| **Total** | **2,870** | | All source |

### By Category
```
Applications:    2,600 lines (91%)
Utilities:         270 lines (9%)
Headers:           500 lines (documentation)
Documentation:   1,300 lines (guides + standards)
```

## Compilation Flow

```
make debug
    ├─ clean (remove old artifacts)
    ├─ mkdir bin/ (ensure output dir)
    │
    ├─ src/error.c → src/error.o
    ├─ src/ipc_utils.c → src/ipc_utils.o
    ├─ src/signals.c → src/signals.o
    ├─ src/string_utils.c → src/string_utils.o
    │
    ├─ src/balcao.c + *.o → bin/balcao
    ├─ src/cliente.c + *.o → bin/cliente
    ├─ src/medico.c + *.o → bin/medico
    └─ src/classificador.c → bin/classificador
```

## Runtime Structure

```
Runtime State:
    bin/
    ├── balcao (running, PID 1234)
    │   ├── [Thread 1: Client handler]
    │   ├── [Thread 2: Doctor handler]
    │   ├── [Thread 3: Message handler]
    │   ├── [Thread 4: Doctor monitor]
    │   └── [Thread 5: Queue display]
    │       └── fork → bin/classificador (PID 1235)
    │
    ├── cliente (running, PID 1240)
    │   └── [Main: User interaction]
    │
    └── medico (running, PID 1241)
        └── [Main: User interaction]

Communication:
    FIFOs:
    ├── fifoBalcaoCli
    ├── fifoBalcaoMed
    ├── fifoBalcaoSMS
    ├── cli1240 (server ↔ client)
    ├── med1241 (server ↔ doctor)
    └── con1241 (consultation info)

    Anonymous pipes:
    ├── [0] → balcao ↔ classificador
    └── [1] → classificador ↔ balcao
```

## Starting Configuration

Before first run, verify:

```
├── Makefile exists
├── include/ has 10 headers
├── src/ has 8 source files
├── README.md exists
├── QUICK_START.md exists
└── Environment variables set:
    MAXCLIENTES=10
    MAXMEDICOS=10
```

## Development Workflow

```
1. Edit source in src/
2. Edit headers in include/
3. Run: make debug
4. Test: bin/balcao & bin/cliente
5. Debug: bin/balcao-debug
6. Clean: make clean
7. Commit: git add / git commit
```

## Cleanup

```bash
make clean           # Removes: *.o, binaries, FIFOs
make distclean       # Also removes: bin/ directory
make help            # Shows all available targets
```

## Integration Points

```
User
  ↓
[bin/cliente] ←FIFO→ [bin/balcao]
[bin/medico]  ←FIFO→ [bin/balcao]
                        ↓
                    [bin/classificador]
                   (symptom analysis)
```

## Scalability Considerations

Current limits (can be configured):
- Max clients: 10 (via MAXCLIENTES env var)
- Max doctors: 10 (via MAXMEDICOS env var)
- Max specialties: 5 (hardcoded, easily expandable)
- Thread pool: 3 threads + 2 monitor threads
- FIFO buffer: System dependent

## Performance Notes

- **Synchronization**: All shared data protected by mutexes
- **Blocking I/O**: FIFOs block naturally, simplifying state management
- **Memory**: All structures allocated once at startup
- **CPU**: Minimal overhead from thread switches (modern OS)

## Future Structure

When adding features:

```
include/
├── logging.h         # (TODO) Logging subsystem
├── config.h          # (TODO) Configuration parser
└── database.h        # (TODO) Persistence layer

src/
├── logging.c         # (TODO)
├── config.c          # (TODO)
└── database.c        # (TODO)

tests/
├── test_ipc.c        # (TODO) Unit tests
├── test_signals.c    # (TODO)
└── test_strings.c    # (TODO)
```

---

**This structure promotes:**
✅ Clear separation of concerns
✅ Easy navigation and understanding
✅ Simple compilation and testing
✅ Professional organization
✅ Scalability for future features

*Project organized for clarity, maintainability, and professional presentation.*
