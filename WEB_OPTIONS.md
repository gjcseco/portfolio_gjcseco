# Como Colocar MEDICALso num Site

## Opções Disponíveis

### 1. **WebAssembly (WASM)** ⭐ RECOMENDADO
Compilar C diretamente para browser

**Pros:**
- Runs entirely in browser (sem servidor)
- Completo funcionamento local
- Rápido e responsivo
- Sem latência de rede

**Cons:**
- Requer compilador Emscripten
- Limitações de I/O (FIFOs não funcionam bem)
- Curva de aprendizado

**Ferramentas:**
- [Emscripten](https://emscripten.org/)
- [WASI](https://wasi.dev/)

---

### 2. **Backend Web + Frontend** ⭐ MAIS PRÁTICO
Node.js/Python server que executa o programa C

**Pros:**
- Fácil de implementar
- Funciona com código C existente
- Suporta IPC nativo
- Deploy simples

**Cons:**
- Requer servidor
- Custo de hosting

**Stack:**
- Backend: Node.js + express
- Frontend: React/Vue
- Comunicação: WebSocket/REST API

---

### 3. **Docker + Web Terminal**
Containerizar o projeto

**Pros:**
- Ambiente isolado e consistente
- Fácil deploy em qualquer servidor
- Escalável

**Cons:**
- Requer Docker
- Mais complexo de setup

---

### 4. **Vercel/Netlify + Backend Customizado**
Deploy serverless com backend próprio

**Pros:**
- Hosting gratuito/barato
- Sem manutenção de servidor

**Cons:**
- Limitações de runtime
- Pode não suportar multi-threading

---

## Implementações Práticas

### ✅ OPÇÃO 1: Servidor Node.js (MAIS RÁPIDO)

**Arquivo: server.js**
```javascript
const { spawn } = require('child_process');
const express = require('express');
const http = require('http');
const WebSocket = require('ws');

const app = express();
const server = http.createServer(app);
const wss = new WebSocket.Server({ server });

let balcao_process = null;

// Iniciar balcao
app.post('/api/start-server', (req, res) => {
    if (balcao_process) {
        return res.json({ error: 'Server already running' });
    }

    process.env.MAXCLIENTES = 10;
    process.env.MAXMEDICOS = 10;

    balcao_process = spawn('./bin/balcao');

    balcao_process.stdout.on('data', (data) => {
        // Enviar output ao cliente via WebSocket
        wss.clients.forEach(client => {
            if (client.readyState === WebSocket.OPEN) {
                client.send(JSON.stringify({
                    type: 'output',
                    data: data.toString()
                }));
            }
        });
    });

    balcao_process.on('close', () => {
        balcao_process = null;
    });

    res.json({ success: true });
});

// Executar comando
app.post('/api/command', express.json(), (req, res) => {
    const { command } = req.body;
    if (balcao_process) {
        balcao_process.stdin.write(command + '\n');
        res.json({ success: true });
    } else {
        res.json({ error: 'Server not running' });
    }
});

// Parar servidor
app.post('/api/stop-server', (req, res) => {
    if (balcao_process) {
        balcao_process.kill();
        balcao_process = null;
        res.json({ success: true });
    }
});

// WebSocket para output em tempo real
wss.on('connection', (ws) => {
    ws.send(JSON.stringify({ type: 'connected' }));
});

app.use(express.static('public'));

server.listen(3000, () => {
    console.log('Server running on http://localhost:3000');
});
```

**Arquivo: public/index.html**
```html
<!DOCTYPE html>
<html>
<head>
    <title>MEDICALso Web</title>
    <style>
        body { font-family: monospace; max-width: 1200px; margin: 0 auto; }
        .container { display: flex; gap: 20px; }
        .panel { flex: 1; border: 1px solid #ccc; padding: 10px; }
        #output { 
            background: #000; 
            color: #0f0; 
            padding: 10px; 
            height: 400px; 
            overflow-y: auto;
            font-size: 12px;
        }
        input { width: 100%; padding: 5px; margin: 5px 0; }
        button { 
            padding: 8px 15px; 
            margin: 5px 5px 5px 0;
            cursor: pointer;
        }
        button:hover { background: #ddd; }
    </style>
</head>
<body>
    <h1>MEDICALso - Healthcare System Web</h1>
    
    <div class="container">
        <div class="panel">
            <h2>Controles</h2>
            <button onclick="startServer()">▶ Iniciar Servidor</button>
            <button onclick="stopServer()">⏹ Parar Servidor</button>
            <hr>
            <input type="text" id="command" placeholder="Digite comando...">
            <button onclick="sendCommand()">Enviar</button>
            <hr>
            <h3>Quick Actions:</h3>
            <button onclick="quickCommand('utentes')">Ver Pacientes</button>
            <button onclick="quickCommand('especialistas')">Ver Médicos</button>
            <button onclick="quickCommand('freq 5')">Fila (5s)</button>
            <button onclick="quickCommand('encerra')">Encerrar</button>
        </div>
        
        <div class="panel">
            <h2>Output do Servidor</h2>
            <div id="output"></div>
        </div>
    </div>

    <script>
        const ws = new WebSocket('ws://localhost:3000');
        const output = document.getElementById('output');

        ws.onmessage = (event) => {
            const msg = JSON.parse(event.data);
            if (msg.type === 'output') {
                output.innerHTML += msg.data.replace(/\n/g, '<br>');
                output.scrollTop = output.scrollHeight;
            }
        };

        function startServer() {
            fetch('/api/start-server', { method: 'POST' })
                .then(r => r.json())
                .then(data => {
                    if (data.error) alert(data.error);
                    else addOutput('✅ Servidor iniciado\n');
                });
        }

        function stopServer() {
            fetch('/api/stop-server', { method: 'POST' })
                .then(r => r.json())
                .then(() => addOutput('⏹ Servidor parado\n'));
        }

        function sendCommand() {
            const cmd = document.getElementById('command').value;
            if (!cmd) return;
            
            fetch('/api/command', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ command: cmd })
            }).then(r => r.json());
            
            document.getElementById('command').value = '';
        }

        function quickCommand(cmd) {
            document.getElementById('command').value = cmd;
            sendCommand();
        }

        function addOutput(text) {
            output.innerHTML += text.replace(/\n/g, '<br>');
            output.scrollTop = output.scrollHeight;
        }

        // Suportar Enter
        document.getElementById('command').addEventListener('keypress', (e) => {
            if (e.key === 'Enter') sendCommand();
        });
    </script>
</body>
</html>
```

**Setup:**
```bash
npm init -y
npm install express ws
node server.js
# Abrir http://localhost:3000
```

---

### ✅ OPÇÃO 2: Docker (Fácil Deploy)

**Arquivo: Dockerfile**
```dockerfile
FROM ubuntu:20.04

RUN apt-get update && apt-get install -y \
    build-essential \
    gcc \
    make \
    nodejs \
    npm

WORKDIR /app

COPY . .

RUN make

# Instalar servidor web
RUN npm init -y && npm install express ws

COPY server.js .
COPY public public/

ENV MAXCLIENTES=10
ENV MAXMEDICOS=10

EXPOSE 3000

CMD ["node", "server.js"]
```

**Build e Run:**
```bash
docker build -t medicalso .
docker run -p 3000:3000 medicalso
```

---

### ✅ OPÇÃO 3: Deploy no Heroku

**Arquivo: Procfile**
```
web: node server.js
```

**Deploy:**
```bash
git init
git add .
git commit -m "MEDICALso Web"
heroku login
heroku create medicalso
git push heroku main
```

Aceder em: `https://medicalso.herokuapp.com`

---

### ✅ OPÇÃO 4: GitHub Pages + Backend Externo

Deploy frontend no GitHub Pages, backend em outro lugar

**Script de deploy:**
```bash
# Build frontend
npm run build

# Push para gh-pages
git subtree push --prefix dist origin gh-pages
```

---

## Comparação das Opções

| Opção | Setup | Hosting | Custo | Facilidade |
|-------|-------|---------|-------|-----------|
| Node.js | 10 min | VPS/Heroku | Grátis-$10 | ⭐⭐⭐⭐ |
| Docker | 15 min | Qualquer | Grátis-$50 | ⭐⭐⭐ |
| WebAssembly | 30 min | GitHub Pages | Grátis | ⭐⭐ |
| Heroku | 5 min | Heroku | Grátis | ⭐⭐⭐⭐⭐ |

---

## Recomendação: Node.js + Heroku

**Razões:**
1. Setup mais rápido (15-20 min)
2. Hosting gratuito (Heroku)
3. Suporta todas as funcionalidades
4. Fácil de manter e expandir
5. Funciona com código C existente

**Passos:**
1. Criar `server.js` com Express
2. Criar `public/index.html` com interface
3. Deploy para Heroku (3 comandos)
4. Pronto!

---

## Funcionalidades Web Extras

Depois podes adicionar:
- **Dashboard**: Gráfico de fila em tempo real
- **Histórico**: Guardar consultações completadas
- **Relatórios**: Estatísticas de atendimento
- **Multi-user**: Vários servidores simultâneos
- **API REST**: Para integração com outras apps

---

## Exemplo de Interface Web Moderna

```html
<div style="display: grid; grid-template-columns: 1fr 2fr 1fr;">
    <div><!-- Pacientes --></div>
    <div><!-- Terminal Output --></div>
    <div><!-- Médicos --></div>
</div>
```

---

**Qual preferes implementar?** 
1. Node.js + Heroku (mais rápido)
2. Docker (mais profissional)
3. WebAssembly (mais "cool")
