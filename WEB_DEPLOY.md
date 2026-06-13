# MEDICALso Web - Deploy Rápido

Projeto já está pronto para rodar na web! Segue os passos:

## 🚀 Setup Local (5 minutos)

### 1. Compilar o projeto C
```bash
cd ~/so_2122_tp_meta2_GoncaloSeco_2013013847
make
```

### 2. Instalar dependências Node.js
```bash
npm install
```

### 3. Rodar o servidor
```bash
npm start
```

### 4. Abrir no browser
```
http://localhost:3000
```

**Pronto!** Interface web está funcionando.

---

## 🌐 Deploy no Heroku (Hosting Gratuito)

### Prerequisitos
- Conta no [Heroku](https://www.heroku.com)
- Heroku CLI instalado

### Passos

```bash
# 1. Login
heroku login

# 2. Criar app
heroku create medicalso-seu-nome

# 3. Deploy
git init
git add .
git commit -m "MEDICALso Web"
git push heroku main

# 4. Abrir
heroku open
```

**URL pública:** `https://medicalso-seu-nome.herokuapp.com`

---

## 🐳 Deploy com Docker

### Criar Dockerfile

```dockerfile
FROM node:18

RUN apt-get update && apt-get install -y build-essential gcc make

WORKDIR /app

COPY . .

RUN npm install
RUN make

EXPOSE 3000

CMD ["npm", "start"]
```

### Build e Run

```bash
# Build
docker build -t medicalso-web .

# Run
docker run -p 3000:3000 medicalso-web
```

---

## ☁️ Deploy no AWS/DigitalOcean

### 1. Criar VPS
- AWS EC2 (free tier)
- DigitalOcean Droplet ($5/month)

### 2. SSH into server
```bash
ssh root@your-server-ip
```

### 3. Setup
```bash
# Install Node.js
curl -fsSL https://deb.nodesource.com/setup_18.x | sudo -E bash -
sudo apt-get install -y nodejs build-essential

# Clone project
git clone <seu-repo> medicalso
cd medicalso

# Install deps
npm install
make

# Run with PM2 (keeps app running)
sudo npm install -g pm2
pm2 start server.js --name medicalso
pm2 startup
pm2 save
```

### 4. Nginx Reverse Proxy
```bash
sudo apt-get install nginx

# Edit /etc/nginx/sites-available/default
server {
    listen 80;
    server_name your-domain.com;

    location / {
        proxy_pass http://localhost:3000;
        proxy_http_version 1.1;
        proxy_set_header Upgrade $http_upgrade;
        proxy_set_header Connection "upgrade";
        proxy_set_header Host $host;
    }
}

# Restart
sudo systemctl restart nginx
```

---

## 📋 Arquivos Criados

```
projeto/
├── server.js              ✅ Backend Node.js
├── package.json          ✅ Dependências npm
├── public/
│   └── index.html        ✅ Interface web
├── Makefile              ✅ Build do C
├── bin/                  ✅ Binários compilados
│   ├── balcao
│   ├── cliente
│   └── medico
└── WEB_DEPLOY.md        ✅ Este guia
```

---

## 📊 Como Funciona

```
Browser (localhost:3000)
    ↓
[index.html] - Interface web
    ↓
[server.js] - Node.js backend
    ↓
[./bin/balcao] - Programa C correndo
    ↓
Output em tempo real via WebSocket
```

---

## 🎮 Usando a Interface

1. **Configurar**: Max Pacientes e Médicos
2. **Iniciar**: Clicar "Iniciar Servidor"
3. **Usar**: Quick Actions ou digitar comandos
4. **Ver Output**: Em tempo real no terminal

---

## 🔒 Variáveis de Ambiente

```bash
export MAXCLIENTES=10
export MAXMEDICOS=10
export PORT=3000
```

---

## 🚨 Troubleshooting

### "Port 3000 already in use"
```bash
# Kill processo
lsof -ti:3000 | xargs kill -9

# Ou usar porta diferente
PORT=8080 npm start
```

### "npm: command not found"
```bash
curl -fsSL https://deb.nodesource.com/setup_18.x | sudo -E bash -
sudo apt-get install -y nodejs
```

### "make: command not found"
```bash
sudo apt-get install build-essential
```

---

## 📱 Acesso Remoto

Depois de deployar, acessa de:
- Desktop: `https://seu-domain.com`
- Mobile: `https://seu-domain.com`
- Anywhere: Qualquer browser com internet

---

## 🎓 Função do Código

### server.js
- Express server em Node.js
- WebSocket para output em tempo real
- API endpoints para controlar o programa C

### public/index.html
- Interface web bonita
- WebSocket listener
- Buttons para comandos rápidos

### Comunicação C → Web
```
1. User clica botão
2. browser → server.js (API POST)
3. server.js → ./bin/balcao (stdin)
4. balcao stdout → server.js
5. server.js → browser (WebSocket)
6. HTML atualiza output
```

---

## 💡 Ideias de Expansão

- ✅ Dashboard com gráficos de fila
- ✅ Histórico de consultações
- ✅ Relatórios em PDF
- ✅ Multi-idioma (PT/EN)
- ✅ Dark mode
- ✅ API REST para mobile apps
- ✅ Notificações em tempo real
- ✅ Database para persistência

---

## 📞 Support

- Local: `npm start` → `localhost:3000`
- Remote: Deploy em Heroku/AWS
- Debug: Checar browser console (F12)

---

**Pronto para web!** 🎉

Deploy agora e mostra aos teus amigos!
