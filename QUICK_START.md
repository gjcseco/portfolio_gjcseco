# Quick Start Guide

Get MEDICALso running in 5 minutes.

## Prerequisites

```bash
# Linux/macOS
gcc --version        # Should be 9.0+
make --version       # Should be 4.0+
```

## Build

```bash
# Build release version
make

# Or build with debug symbols
make debug
```

Binaries will be in `bin/`:
- `bin/balcao` - Hospital server
- `bin/cliente` - Patient client
- `bin/medico` - Doctor module

## Setup

```bash
# Set environment variables
export MAXCLIENTES=10
export MAXMEDICOS=10
```

## Run (Terminal 1 - Server)

```bash
./bin/balcao
```

You should see:
```
MAXCLIENTES[10] MAXMEDICOS[10]
```

Server will show:
```
[<pid>] Introduza um comando:
> utentes [lista os utentes]
> especialistas [lista especialistas]
> delut X [Eliminar utente]
> delesp X [Eliminar medico]
> freq X [Altera frequencia de envio de info]
> encerra [para desligar o sistema]
```

## Run (Terminal 2+ - Doctors)

```bash
./bin/medico "Dr. Silva" neurologia
./bin/medico "Dr. Santos" oftalmologia
./bin/medico "Dr. Costa" geral
```

Valid specialties:
- `oftalmologia`
- `neurologia`
- `estomatologia`
- `ortopedia`
- `geral`

## Run (Terminal 3+ - Patients)

```bash
./bin/cliente "João Silva"
./bin/cliente "Maria Santos"
```

When prompted, enter symptoms like:
```
headache and fever
```

The classifier will assign a specialty and priority.

## Server Commands

While running, you can manage the system:

```bash
# List patients
utentes

# List doctors
especialistas

# Remove patient by name
delut João Silva

# Remove doctor by name
delesp "Dr. Silva"

# Change queue display frequency (seconds, min 5)
freq 10

# Shutdown system gracefully
encerra
```

## Cleanup

```bash
# Remove binaries and pipes
make clean

# Remove everything including bin/ directory
make distclean
```

## Example Scenario

```bash
# Terminal 1: Start server
./bin/balcao

# Terminal 2: Add doctors
./bin/medico "Dr. Alice" oftalmologia
./bin/medico "Dr. Bob" neurologia

# Terminal 3: Add first patient
./bin/cliente "Patient One"
# When prompted: "eye pain"
# Classifier assigns to oftalmologia

# Terminal 4: Add second patient
./bin/cliente "Patient Two"
# When prompted: "dizziness"
# Classifier assigns to neurologia

# Back in Terminal 1 (server):
utentes  # See both patients and their status
especialistas  # See both doctors

# Patients can type 'sair' to leave queue
# Doctors can type 'sair' to leave or 'adeus' to end consultation
```

## Common Issues

### "Fifo already exists" error
Old pipes are still present. Clean them:
```bash
make clean
```

### "MAXCLIENTES not set" error
Set environment variables:
```bash
export MAXCLIENTES=10
export MAXMEDICOS=10
```

### "O cliente ... terá de aguardar"
Server isn't running. Start it first:
```bash
./bin/balcao
```

### Can't connect to server
Check if server is accepting connections:
```bash
# In server terminal, should show prompt
[12345] Introduza um comando:
```

## Documentation

For more details:
- `README.md` - Project overview
- `ARCHITECTURE.md` - Technical architecture
- `CODING_STANDARDS.md` - Development guidelines

## Troubleshooting

### Build fails
```bash
# Clean and rebuild
make distclean
make debug
```

### Port/FIFO conflicts
FIFOs use the filesystem, not ports. Old pipes may persist:
```bash
rm -f fifoBalcao* con* cli* med*
```

### Memory issues
Check system has sufficient memory:
```bash
free -m
```

## Next Steps

1. **Explore code**: Check `src/` and `include/`
2. **Read architecture**: See `ARCHITECTURE.md`
3. **Modify and extend**: Use `CODING_STANDARDS.md` as guide
4. **Run tests**: Create your own test scenarios

## Support

For issues or questions:
1. Check `README.md` for overview
2. Review `ARCHITECTURE.md` for design
3. See `CODING_STANDARDS.md` for conventions

---

**Happy Healthcare Management!** 🏥

*MEDICALso - A Professional C Systems Project*
