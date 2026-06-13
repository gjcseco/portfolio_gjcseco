# Como Colocar MEDICALso no GitHub

## 📋 Pré-requisitos

1. **Conta GitHub** - Criar em [github.com](https://github.com)
2. **Git instalado** - Download em [git-scm.com](https://git-scm.com)
3. **Verificar instalação:**
   ```bash
   git --version
   ```

---

## 🚀 PASSO A PASSO (10 minutos)

### **PASSO 1: Criar repositório no GitHub**

1. Ir a [github.com/new](https://github.com/new)
2. **Repository name:** `medicalso` (ou outro nome)
3. **Description:** "Professional C Healthcare System with Web Interface"
4. **Public** ✅ (para ficar acessível)
5. **NÃO** selecionar "Add README" (vamos usar o nosso)
6. **NÃO** selecionar "Add .gitignore" (vamos usar o nosso)
7. **Create repository**

Resultado: Algo como `https://github.com/seu-username/medicalso`

---

### **PASSO 2: Configurar Git Localmente**

```bash
# Entrar no diretório do projeto
cd ~/so_2122_tp_meta2_GoncaloSeco_2013013847

# Configurar nome e email (primeira vez)
git config --global user.name "Seu Nome"
git config --global user.email "seu-email@gmail.com"

# Verificar
git config --global user.name
git config --global user.email
```

---

### **PASSO 3: Inicializar Git no Projeto**

```bash
# Inicializar repositório
git init

# Ver estado
git status
```

Deverá ver:
```
On branch master

No commits yet

Untracked files:
  (use "git add <file>..." to include in what will be committed)
        README.md
        Makefile
        ...
```

---

### **PASSO 4: Adicionar Ficheiros**

```bash
# Adicionar TODOS os ficheiros
git add .

# Ver o que vai ser adicionado
git status
```

Deverá mostrar ficheiros em verde.

---

### **PASSO 5: Criar Primeiro Commit**

```bash
# Commit com mensagem
git commit -m "Initial commit: MEDICALso professional C systems project

- Modular architecture with 10 specialized headers
- Utility modules for error handling, IPC, signals, strings
- Professional Makefile with debug/release builds
- Comprehensive documentation (README, Architecture, Standards)
- Web interface with Node.js backend
- Ready for deployment"
```

**Resultado:** 
```
[master (root-commit) abc1234] Initial commit: MEDICALso...
 50 files changed, 5000 insertions(+)
```

---

### **PASSO 6: Conectar ao GitHub**

```bash
# Adicionar repositório remoto
git remote add origin https://github.com/seu-username/medicalso.git

# Verificar
git remote -v
```

Deverá mostrar:
```
origin  https://github.com/seu-username/medicalso.git (fetch)
origin  https://github.com/seu-username/medicalso.git (push)
```

---

### **PASSO 7: Fazer Push (Enviar para GitHub)**

```bash
# Enviar branch master
git branch -M main
git push -u origin main
```

Se pedir password:
- **Username:** seu username do GitHub
- **Password:** Token (não password!)
  - Gerar em [github.com/settings/tokens](https://github.com/settings/tokens)
  - Dar permissions: `repo`, `read:repo_hook`

---

### **PASSO 8: Verificar no GitHub**

Ir a `https://github.com/seu-username/medicalso`

Deverá ver:
- ✅ Todos os ficheiros
- ✅ README.md renderizado
- ✅ Contador de commits
- ✅ Histórico

---

## 📝 Versão SIMPLIFICADA (3 linhas)

```bash
cd ~/so_2122_tp_meta2_GoncaloSeco_2013013847

git init && git add . && git commit -m "Initial commit: MEDICALso professional project"

git remote add origin https://github.com/seu-username/medicalso.git
git branch -M main
git push -u origin main
```

---

## 🔑 Usar SSH (Recomendado - Sem Password)

### Gerar SSH Key
```bash
ssh-keygen -t ed25519 -C "seu-email@gmail.com"
# Press Enter 3 vezes
```

### Adicionar ao GitHub
```bash
# Copiar key
cat ~/.ssh/id_ed25519.pub
```

1. Ir a [github.com/settings/keys](https://github.com/settings/keys)
2. **New SSH key**
3. Colar a key
4. **Add SSH key**

### Usar SSH no repositório
```bash
git remote set-url origin git@github.com:seu-username/medicalso.git
```

Depois disso, `git push` não pede password!

---

## 📊 Após Push - Melhorar Repositório

### Adicionar Badge ao README

```markdown
# MEDICALso

[![GitHub stars](https://img.shields.io/github/stars/seu-username/medicalso)](https://github.com/seu-username/medicalso/stargazers)
[![GitHub license](https://img.shields.io/github/license/seu-username/medicalso)](https://github.com/seu-username/medicalso/blob/main/LICENSE)
[![GitHub issues](https://img.shields.io/github/issues/seu-username/medicalso)](https://github.com/seu-username/medicalso/issues)
```

### Adicionar GitHub Actions (CI/CD)

Criar `.github/workflows/build.yml`:

```yaml
name: Build and Test

on: [push, pull_request]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3
      - name: Install dependencies
        run: sudo apt-get install build-essential
      - name: Build
        run: make
      - name: Clean
        run: make clean
```

---

## 🔄 Fluxo de Trabalho Depois

### Fazer alterações
```bash
# Editar ficheiros...
git status
```

### Commit
```bash
git add .
git commit -m "Descrição da mudança"
```

### Push
```bash
git push origin main
```

---

## 📌 Boas Práticas para Commits

### ✅ BOM
```
git commit -m "Add error handling module"

git commit -m "Refactor: consolidate IPC operations

- Remove 6 duplicate functions
- Create ipc_utils.c wrapper
- Add type-safe read/write functions"
```

### ❌ RUIM
```
git commit -m "fix stuff"
git commit -m "updates"
git commit -m "asdasd"
```

---

## 🎯 Estrutura Ideal no GitHub

```
medicalso/
├── README.md              ← Mostra primeiro
├── QUICK_START.md         ← Setup rápido
├── ARCHITECTURE.md        ← Design técnico
├── CODING_STANDARDS.md    ← Convenções
├── REFACTORING_SUMMARY.md ← O que melhorou
├── WEB_DEPLOY.md          ← Como fazer deploy
├── Makefile
├── package.json
├── server.js
├── include/
│   ├── *.h
├── src/
│   ├── *.c
├── public/
│   └── index.html
├── .gitignore
└── LICENSE (MIT, Apache, etc.)
```

---

## 📄 Adicionar License

Criar `LICENSE`:
```
MIT License

Copyright (c) 2026 Gonçalo Seco

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction...
```

Ou usar GitHub:
1. Criar ficheiro `LICENSE`
2. GitHub oferece templates

---

## 🔗 URLs Finais

- **Repositório:** `https://github.com/seu-username/medicalso`
- **Clonar:** `git clone https://github.com/seu-username/medicalso.git`
- **Website:** `https://seu-username.github.io/medicalso` (optional)

---

## 🚀 Próximos Passos

1. ✅ Push para GitHub
2. ✅ Compartilhar link
3. ✅ Adicionar ao portfólio
4. ✅ Mencionar em CV/LinkedIn
5. ✅ Deploy web (Heroku)

---

## 💡 Dicas

- **Star próprio repo:** Para aparecer em GitHub profile
- **README bonito:** Usa emojis e formatting
- **Tags/Releases:** Marcar versões importantes
- **Branches:** Para features diferentes
- **Pull Requests:** Se trabalhar com outros

---

## ⚠️ Troubleshooting

### "fatal: not a git repository"
```bash
git init
```

### "Authentication failed"
```bash
# Usar SSH em vez de HTTPS
git remote set-url origin git@github.com:seu-username/medicalso.git
```

### "nothing to commit"
```bash
git add .
git status  # Verificar
```

### "rejected (fetch first)"
```bash
git pull origin main
git push origin main
```

---

**Pronto!** Projeto está no GitHub! 🎉

Agora podes:
- ✅ Compartilhar com amigos/professores
- ✅ Fazer deploy automático
- ✅ Colaborar com outros
- ✅ Mostrar em portfólio/LinkedIn
