# MEDICALso - Healthcare Management System

A concurrent healthcare management system built in C, demonstrating advanced operating systems concepts including inter-process communication (IPC), multithreading, signal handling, and process synchronization.

## Overview

MEDICALso is a multi-process healthcare system that simulates a hospital/clinic where patients register, doctors register, and consultations are managed through a central server. The system handles concurrent patient arrivals, medical consultations, and symptom triage through a classifier subprocess.

## System Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                     MEDICALso System Architecture                │
└─────────────────────────────────────────────────────────────────┘

                          Balcão (Server)
                                │
                ┌───────────────┼───────────────┐
                │               │               │
          Thread Pool (3)   Signal Handler  Process Manager
                │               │               │
                │               │         Classificador
         ┌──────┴──────┐        │         (Child Process)
         │   │   │     │        │              │
      Client   Doctor  Message  PID Monitor    │
      Thread   Thread  Thread                  │
         │       │       │                     │
    ┌────┴──┐  ┌─┴────┐ ┌──────┴────────┐     │
    │       │  │      │ │               │     │
  FIFO    FIFO FIFO  FIFO Anonymous Pipe ←────┘
  CLI     MED  SMS


FIFO Communication Channels:
───────────────────────────
- fifoBalcaoCli  : Client → Server registration
- fifoBalcaoMed  : Doctor → Server registration  
- fifoBalcaoSMS  : Messages (symptoms, consultation end)
- cli{PID}       : Server ↔ Client communication
- med{PID}       : Server ↔ Doctor communication
- con{PID}       : Consultation coordination
```

## Key Components

### 1. Balcão (Server) - `src/balcao.c`
Central server managing:
- Client registration and queue management
- Doctor registration and availability
- Consultation assignment with priority queues
- Triage classification system
- Waiting list management
- Signal-based process monitoring

**Threads:**
- **Client Handler**: Accepts and validates client registrations
- **Doctor Handler**: Accepts and validates doctor registrations
- **Message Handler**: Processes symptoms, consultations, and completion notices
- **Monitor Thread**: Checks doctor presence via signals (SIGUSR2 heartbeat)
- **Display Thread**: Shows waiting lists at configurable intervals

### 2. Cliente (Patient) - `src/cliente.c`
Patient application providing:
- Registration with full name
- Symptom submission
- Real-time queue status updates
- Consultation notifications
- Priority-based service

### 3. Medico (Doctor) - `src/medico.c`
Doctor application providing:
- Specialty-based registration
- Periodic presence signals
- Consultation handling
- Real-time status updates
- Consultation completion/abandonment handling

### 4. Classificador (Classifier) - `src/classificador.c`
Subprocess that:
- Analyzes patient symptoms
- Assigns medical specialty
- Assigns priority (1=Emergency, 2=Urgent, 3=Normal)
- Communicates via anonymous pipes with server

## IPC Mechanisms

### Named Pipes (FIFOs)
- **Server FIFOs** (created by balcão):
  - `fifoBalcaoCli`: Clients register here
  - `fifoBalcaoMed`: Doctors register here
  - `fifoBalcaoSMS`: Message hub for triage results, consultation events

- **Client FIFOs** (created by each client):
  - `cli{PID}`: Bidirectional communication with server

- **Doctor FIFOs** (created by each doctor):
  - `med{PID}`: Doctor-server messages
  - `con{PID}`: Consultation details

### Anonymous Pipes
- **Parent-Child**: Server ↔ Classifier subprocess
  - Input: Patient symptoms
  - Output: Specialty + priority assignment

### Signals
- **SIGUSR2**: Doctor presence heartbeat
- **SIGUSR1**: Process termination/expulsion
- **SIGINT**: Graceful shutdown
- **SIGALRM**: Timeout monitoring

## Data Structures

```c
typedef struct {
    int id;
    char pid[10];
    char name[50];
    char specialty[20];
    int status;      // 0=idle, 1=consulting
} Doctor;

typedef struct {
    char pid[10];
    char name[50];
} Client;

typedef struct {
    int id;
    Client *client;
    Doctor *doctor;
    int status;      // 1=triaging, 2=waiting, 3=consulting, 4=finished
    char specialty[20];
    int priority;    // 1=emergency, 2=urgent, 3=normal
} Consultation;
```

## Building

### Prerequisites
- GCC compiler
- POSIX-compliant system (Linux, macOS)
- POSIX threads support

### Build Commands
```bash
make              # Build release version
make debug        # Build with debug symbols
make clean        # Remove binaries and pipes
make distclean    # Remove all generated files
make help         # Display help
```

### Binaries Location
- `bin/balcao` - Healthcare server
- `bin/cliente` - Patient client
- `bin/medico` - Doctor module
- `bin/classificador` - Symptom classifier

## Running

### 1. Set Environment Variables
```bash
export MAXCLIENTES=10     # Maximum concurrent patients
export MAXMEDICOS=10      # Maximum concurrent doctors
```

### 2. Start Server
```bash
./bin/balcao
```

Available commands in server:
- `utentes` - List all patients
- `especialistas` - List all doctors
- `delut <name>` - Remove patient
- `delesp <name>` - Remove doctor
- `freq <seconds>` - Change queue display frequency (min 5)
- `encerra` - Shutdown system

### 3. Register Doctors (in separate terminals)
```bash
./bin/medico "Dr. Silva" neurologia
./bin/medico "Dr. Santos" oftalmologia
```

Valid specialties: `oftalmologia`, `neurologia`, `estomatologia`, `ortopedia`, `geral`

### 4. Register Patients (in separate terminals)
```bash
./bin/cliente "João Silva"
./bin/cliente "Maria Santos"
```

Enter symptoms when prompted. Classifier will determine specialty and priority.

## Algorithm Details

### Consultation Assignment (Priority Scheduling)
```
For each priority level (1=Emergency, 2=Urgent, 3=Normal):
  For each waiting patient with that priority:
    Find available doctor with matching specialty
    If found:
      Assign doctor
      Notify patient and doctor
      Update wait list
    Else:
      Keep patient waiting
```

### Doctor Presence Monitoring
```
Every 25 seconds:
  For each registered doctor:
    Send signal request (SIGUSR2)
    Wait for acknowledgment
    
If no signal received:
  Remove doctor from system
  Notify waiting patients
  Update consultation queue
```

### Triage Process
```
1. Patient submits symptoms
2. Server sends symptoms to Classifier via pipe
3. Classifier outputs: "specialty priority"
4. Patient enters waiting queue with:
   - Assigned specialty
   - Assigned priority
   - Position in queue
```

## Synchronization

### Thread Safety
- **Mutex (trinco)**: Protects global data structures
  - Doctor list, Client list, Consultation queue
  - Accumulated counters
  
- **Critical Sections**:
  - Adding/removing clients
  - Adding/removing doctors
  - Assigning consultations
  - Updating consultation status

### Process Synchronization
- **Signals**: Asynchronous process notification
- **Pipes**: Ordered data transfer between processes
- **FIFOs**: Named communication channels with blocking semantics

## File Organization

```
.
├── bin/                    # Compiled binaries
├── build/                  # Build artifacts
├── include/                # Header files
│   ├── balcao.h
│   ├── cliente.h
│   ├── common.h
│   ├── data_types.h
│   ├── error.h
│   ├── ipc.h
│   ├── ipc_utils.h
│   ├── medico.h
│   ├── signals.h
│   └── string_utils.h
├── src/                    # Source files
│   ├── balcao.c
│   ├── classificador.c
│   ├── cliente.c
│   ├── error.c
│   ├── ipc_utils.c
│   ├── medico.c
│   ├── signals.c
│   └── string_utils.c
├── .gitignore
├── Makefile
└── README.md
```

## Learning Outcomes

This project demonstrates:

1. **Inter-Process Communication**
   - Named pipes (FIFOs)
   - Anonymous pipes
   - Message passing patterns

2. **Multithreading**
   - Thread creation and management
   - Mutex synchronization
   - Thread-safe data structures
   - Producer-consumer patterns

3. **Signal Handling**
   - SA_SIGINFO signal handlers
   - Signal queuing with values
   - Asynchronous event handling

4. **Process Management**
   - fork/exec subprocess creation
   - Process state monitoring
   - Parent-child communication
   - Graceful shutdown

5. **Queue Management**
   - Priority-based scheduling
   - FIFO ordering within priorities
   - Dynamic queue updates

6. **System Design**
   - Modular architecture
   - Error handling
   - Resource cleanup
   - Scalability considerations

## Error Handling

The system includes comprehensive error handling:
- File descriptor validation
- FIFO creation/access verification
- Memory allocation checks
- Signal delivery confirmation
- Process state validation
- Graceful degradation

## Future Enhancements

- [ ] Database persistence for patient records
- [ ] Web UI for status monitoring
- [ ] Logging to file with timestamps
- [ ] Configuration file support
- [ ] Session management
- [ ] Consultation history
- [ ] Performance metrics
- [ ] Load balancing across doctors

## Author

Gonçalo Seco - 2013013847

## License

Educational use only. Part of Operating Systems coursework (2021-2022).

---

*Built with modern C practices, clean architecture, and production-ready error handling.*
