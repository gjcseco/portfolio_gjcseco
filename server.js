const { spawn } = require('child_process');
const express = require('express');
const http = require('http');
const WebSocket = require('ws');
const path = require('path');

const app = express();
const server = http.createServer(app);
const wss = new WebSocket.Server({ server });

let balcao_process = null;
let output_buffer = '';

// Middleware
app.use(express.json());
app.use(express.static(path.join(__dirname, 'public')));

// ============================================================================
// API Endpoints
// ============================================================================

// Iniciar servidor
app.post('/api/start-server', (req, res) => {
    if (balcao_process) {
        return res.json({ error: 'Servidor já está correndo' });
    }

    try {
        process.env.MAXCLIENTES = req.body.maxClientes || 10;
        process.env.MAXMEDICOS = req.body.maxDoctors || 10;

        balcao_process = spawn('./bin/balcao', {
            cwd: __dirname,
            stdio: ['pipe', 'pipe', 'pipe']
        });

        output_buffer = '';

        // Handle stdout
        balcao_process.stdout.on('data', (data) => {
            const text = data.toString();
            output_buffer += text;
            broadcast({
                type: 'output',
                data: text,
                timestamp: new Date().toISOString()
            });
        });

        // Handle stderr
        balcao_process.stderr.on('data', (data) => {
            broadcast({
                type: 'error',
                data: data.toString()
            });
        });

        // Handle exit
        balcao_process.on('close', (code) => {
            balcao_process = null;
            broadcast({
                type: 'status',
                status: 'stopped',
                code: code
            });
        });

        broadcast({
            type: 'status',
            status: 'started'
        });

        res.json({ success: true, message: 'Servidor iniciado com sucesso' });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
});

// Executar comando
app.post('/api/command', (req, res) => {
    const { command } = req.body;

    if (!balcao_process) {
        return res.json({ error: 'Servidor não está correndo' });
    }

    try {
        balcao_process.stdin.write(command + '\n');
        res.json({ success: true });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
});

// Parar servidor
app.post('/api/stop-server', (req, res) => {
    if (balcao_process) {
        balcao_process.kill('SIGINT');
        balcao_process = null;
        res.json({ success: true });
    } else {
        res.json({ error: 'Servidor não está correndo' });
    }
});

// Status
app.get('/api/status', (req, res) => {
    res.json({
        running: balcao_process !== null,
        bufferSize: output_buffer.length
    });
});

// Clear buffer
app.post('/api/clear', (req, res) => {
    output_buffer = '';
    res.json({ success: true });
});

// ============================================================================
// WebSocket
// ============================================================================

wss.on('connection', (ws) => {
    ws.send(JSON.stringify({
        type: 'connected',
        buffer: output_buffer
    }));
});

function broadcast(message) {
    wss.clients.forEach(client => {
        if (client.readyState === WebSocket.OPEN) {
            client.send(JSON.stringify(message));
        }
    });
}

// ============================================================================
// Start Server
// ============================================================================

const PORT = process.env.PORT || 3000;

server.listen(PORT, () => {
    console.log(`🚀 MEDICALso Web Server running on http://localhost:${PORT}`);
    console.log(`📝 Built with Express + WebSocket`);
    console.log(`🏥 Healthcare System Interface Ready`);
});

// Graceful shutdown
process.on('SIGINT', () => {
    if (balcao_process) {
        balcao_process.kill();
    }
    server.close(() => {
        console.log('Server closed');
        process.exit(0);
    });
});
