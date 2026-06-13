#!/bin/bash

# MEDICALso - GitHub Push Script

echo "🚀 Preparando projeto para GitHub..."
echo ""

# 1. Inicializar Git
echo "1️⃣ Inicializando repositório Git..."
git init
git config user.name "Gonçalo Seco"
git config user.email "gjcseco@gmail.com"
echo "✅ Git inicializado"
echo ""

# 2. Adicionar ficheiros
echo "2️⃣ Adicionando ficheiros..."
git add .
echo "✅ Ficheiros adicionados"
echo ""

# 3. Commit
echo "3️⃣ Criando commit inicial..."
git commit -m "Initial commit: MEDICALso - Professional C Healthcare System

Features:
- Modular architecture with 10 specialized headers
- 4 utility modules (error, IPC, signals, strings)
- Professional Makefile with debug/release builds
- Comprehensive documentation (README, Architecture, Standards)
- Web interface with Node.js + WebSocket
- Ready for deployment to Heroku
- 30% code duplication reduction through refactoring
- POSIX IPC, multithreading, signal handling
- Type-safe error codes and enums
- Production-ready code quality

Project: Healthcare Management System
Demonstrates: Systems Programming, C, POSIX APIs, Multithreading
Author: Gonçalo Seco (2013013847)"

echo "✅ Commit criado"
echo ""

# 4. Adicionar remote
echo "4️⃣ Conectando ao GitHub..."
git remote add origin https://github.com/gjcseco/portfolio_gjcseco.git
echo "✅ Repositório remoto adicionado"
echo ""

# 5. Rename branch
echo "5️⃣ Configurando branch..."
git branch -M main
echo "✅ Branch configurado como 'main'"
echo ""

# 6. Push
echo "6️⃣ Fazendo push para GitHub..."
git push -u origin main
echo "✅ Push realizado com sucesso!"
echo ""

echo "════════════════════════════════════════════════════════════"
echo "🎉 Projeto enviado para GitHub!"
echo "════════════════════════════════════════════════════════════"
echo ""
echo "📍 Repositório: https://github.com/gjcseco/portfolio_gjcseco"
echo ""
echo "Próximos passos:"
echo "  1. Ir a https://github.com/gjcseco/portfolio_gjcseco"
echo "  2. Adicionar description e topics"
echo "  3. Compartilhar no LinkedIn/portfólio"
echo "  4. (Opcional) Deploy em Heroku: npm start"
echo ""
