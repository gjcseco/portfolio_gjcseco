# Como Correr e Testar MEDICALso

## 1️⃣ COMPILAR O PROJETO

### Primeira vez (build completo)
```bash
cd ~/so_2122_tp_meta2_GoncaloSeco_2013013847

# Build release (otimizado)
make

# Ou build debug (com símbolos)
make debug
```

Resultado: Binários em `bin/`
```
bin/balcao
bin/cliente
bin/medico
bin/classificador
```

## 2️⃣ PREPARAR AMBIENTE

### Definir variáveis de ambiente
```bash
export MAXCLIENTES=10
export MAXMEDICOS=10
```

### Verificar (opcional)
```bash
echo $MAXCLIENTES
echo $MAXMEDICOS
```

## 3️⃣ EXECUTAR O SISTEMA

### Terminal 1: Iniciar Servidor
```bash
./bin/balcao
```

Deverá ver:
```
MAXCLIENTES[10] MAXMEDICOS[10]

[PID] Introduza um comando:
> utentes [lista os utentes]
> especialistas [lista especialistas]
...
```

### Terminal 2: Adicionar Médicos
```bash
# Neurologia
./bin/medico "Dr. Silva" neurologia

# Oftalmologia (em outro terminal)
./bin/medico "Dr. Santos" oftalmologia

# Geral
./bin/medico "Dr. Costa" geral
```

Deverá ver em cada:
```
[PID] Chegou o/a especialista Dr. Silva [neurologia].
```

### Terminal 3+: Adicionar Pacientes
```bash
./bin/cliente "João Silva"
./bin/cliente "Maria Santos"
```

Quando pedido, escrever sintomas:
```
Escreva os sintomas:
headache and fever
```

O sistema classifica automaticamente!

## 4️⃣ TESTES NO SERVIDOR

Enquanto o sistema corre, testar comandos:

### Ver Estado
```bash
# Ver pacientes
utentes

# Ver médicos
especialistas
```

### Mudar Frequência
```bash
# Mostrar fila a cada 10 segundos
freq 10
```

### Remover Utilizadores
```bash
# Remover paciente
delut João Silva

# Remover médico
delesp "Dr. Silva"
```

### Desligar
```bash
encerra
```

## 5️⃣ CENÁRIO DE TESTE COMPLETO

### Setup (5 terminais)

**Terminal 1 - Servidor:**
```bash
export MAXCLIENTES=10
export MAXMEDICOS=10
./bin/balcao
```

**Terminal 2 - Doctor 1:**
```bash
./bin/medico "Dr. Silva" neurologia
```

**Terminal 3 - Doctor 2:**
```bash
./bin/medico "Dr. Santos" oftalmologia
```

**Terminal 4 - Patient 1:**
```bash
./bin/cliente "João Silva"
# When prompted: "dizziness"
```

**Terminal 5 - Patient 2:**
```bash
./bin/cliente "Maria Santos"
# When prompted: "eye pain"
```

### Observar no Servidor
```bash
# Depois de adicionar pacientes
utentes

# Depois de adicionar médicos
especialistas

# Ver fila
freq 5
```

## 6️⃣ TESTES ESPECÍFICOS

### Teste 1: Triagem e Prioridade
```
1. Adicionar médicos de diferentes especialidades
2. Adicionar pacientes com sintomas
3. Observar se são classificados corretamente
4. Verificar se fila respeita prioridades
```

### Teste 2: Atribuição de Consulta
```
1. Paciente aguarda em fila
2. Médico disponível
3. Sistema atribui automaticamente
4. Paciente vê "entre no consultório"
```

### Teste 3: Fim de Consulta
```
1. Paciente em consulta
2. Digita "adeus" para terminar
3. Médico volta a "disponível"
4. Próximo paciente é atendido
```

### Teste 4: Remoção de Utilizadores
```bash
# No servidor:
delut João Silva      # Remove paciente
delesp "Dr. Silva"    # Remove médico
```

### Teste 5: Encerramento Gracioso
```bash
# No servidor:
encerra
```

Deverá parar tudo limpo.

## 7️⃣ VERIFICAR SAÍDA

### Se funciona bem, verá no servidor:
```
[MEDICALso] UTENTES [2 acumulados]
Total [2]
  [Em TRIAGEM]
   >[1] João Silva
  [A AGUARDAR consulta]
   'neurologia'
    >[1] João Silva em espera de 'neurologia' [prioridade 2]

[MEDICALso] ESPECIALISTAS [2 acumulados]
Total [2]
  [Em ESPERA]
   > [1] Dr. Silva 'med1234' neurologia
   > [2] Dr. Santos 'med1235' oftalmologia
```

## 8️⃣ CLEANUP

Depois de testar:
```bash
# Remove binários
make clean

# Remove tudo (incluindo bin/)
make distclean
```

## ⚠️ PROBLEMAS COMUNS

### "Fifo already exists"
```bash
# Fifo antigo ainda está lá
rm -f fifoBalcao* con* cli* med*
make clean
make
```

### "O cliente ... terá de aguardar"
Servidor não está correndo. Inicia primeiro:
```bash
./bin/balcao
```

### "Error compiling"
```bash
# Limpar e recompiled
make distclean
make debug
```

### Programa trava
```bash
# Matar todos os processos
pkill -f balcao
pkill -f cliente
pkill -f medico
```

## 💡 DICAS

- Use `&` para rodar em background: `./bin/balcao &`
- Use `jobs` para ver processos em background
- Use `fg` para trazer para foreground
- Use `Ctrl+C` para parar um processo
- Use `utentes` e `especialistas` frequentemente para ver estado

## 📊 O QUE OBSERVAR

✅ Pacientes registados corretamente
✅ Médicos reconhecidos por especialidade
✅ Sintomas classificados corretamente
✅ Fila respeita prioridades
✅ Consultas são atribuídas
✅ Sistema encerra graciosamente

---

**Pronto para testar!** 🚀
