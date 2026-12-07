/**
 * Total.js FLOW — Componente Code (Evaluador de Estados y Control Anti-Spam)
 * Proyecto: Vigilancia Ambiental Forestal — Grupo 03
 * Extraído del chat del grupo (03/12/2026, MSG #176) con Chat ID anonimizado.
 *
 * Configuración del componente en Total.js FLOW:
 *   - Entrada: data (salida del nodo MQTT Subscriber en iot/grupo_03/pfa/telemetry)
 *   - Number of outputs: 3
 *       * Output 1 -> SQL query (INSERT en PostgreSQL / TimescaleDB)
 *       * Output 2 -> MQTT Publisher (topic: iot/grupo_03/pfa/event)
 *       * Output 3 -> Telegram: Send (alerta proactiva al operador)
 *
 * Nota de compatibilidad Total.js FLOW:
 *   Según la versión del componente Code, la emisión usa `send(1, obj)`
 *   o `$.send('output_1', obj)`. Ajustar si el editor indica `$.send`.
 */

// === CONFIGURACIÓN ===
const COOLDOWN_MS = 60 * 1000; // Tiempo mínimo entre recordatorios (60 s; subir a 300000 para 5 min)
const CHAT_ID = global.telegramChatIdGrupo03 || 'PON_AQUI_TU_CHAT_ID';

// 1. Leer el JSON recibido desde MQTT Subscriber
let msg = data.message;
if (typeof msg === 'string') {
    try {
        msg = JSON.parse(msg);
    } catch (e) {
        return;
    }
}
if (!msg) return;

const temp = Number(msg.temperature);
const hum  = Number(msg.humidity);
const pres = Number(msg.atmosphericPressure);
const vis  = Number(msg.illuminance);
const ir   = Number(msg.ir);

// Validación básica contra valores corruptos / NaN
if ([temp, hum, pres, vis, ir].some(v => Number.isNaN(v))) {
    return;
}

// 2. Evaluar umbrales (3 estados cualitativos: NORMAL / PRECAUCION / ALERTA)
let state = 'NORMAL';
let color = 'VERDE';
const motivos = [];

// Nivel ROJO (ALERTA)
if (temp >= 32 && hum <= 30)   motivos.push('Riesgo extremo de incendio (T>=32C y H<=30%)');
if (temp > 38 || temp < 5)     motivos.push('Temperatura extrema: ' + temp + ' C');
if (hum > 85 || hum < 15)      motivos.push('Humedad extrema: ' + hum + ' %');
if (pres > 1500 || pres < 500) motivos.push('Presion extrema: ' + pres + ' hPa');
if (vis > 2000)                motivos.push('Luz visible extrema: ' + vis + ' lx');
if (ir > 12500)                motivos.push('Radiacion IR extrema: ' + ir);

if (motivos.length > 0) {
    state = 'ALERTA';
    color = 'ROJO';
} else {
    // Nivel AMARILLO (PRECAUCION)
    if (temp >= 28 && hum <= 40)   motivos.push('Ambiente calido y seco (T>=28C y H<=40%)');
    if (temp > 30 || temp < 10)    motivos.push('Aviso de temperatura: ' + temp + ' C');
    if (hum > 70 || hum < 25)      motivos.push('Aviso de humedad: ' + hum + ' %');
    if (pres > 1200 || pres < 700) motivos.push('Aviso de presion: ' + pres + ' hPa');
    if (vis > 1000)                motivos.push('Luz visible elevada: ' + vis + ' lx');
    if (ir > 900)                  motivos.push('Radiacion IR elevada: ' + ir);

    if (motivos.length > 0) {
        state = 'PRECAUCION';
        color = 'AMARILLO';
    }
}

const reason = motivos.length > 0 ? motivos.join(' | ') : 'Condiciones ambientales estables';

// 3. Output 1 -> Guardar siempre en PostgreSQL / TimescaleDB
const registro = Object.assign({}, msg, { state: state, reason: reason, color: color });
send(1, registro);

// 4. Memoria de estado entre mensajes (anti-saturación, R10)
if (!global.alertaGrupo03) {
    global.alertaGrupo03 = {
        ultimoEstado: 'NORMAL',
        ultimoAvisoMs: 0
    };
}

const ahora = Date.now();
const estadoAnterior = global.alertaGrupo03.ultimoEstado;
const haCambiado = (state !== estadoAnterior);

// 5. Output 2 -> Publicar evento derivado en MQTT solo si cambia el estado
if (haCambiado) {
    send(2, {
        topic: 'iot/grupo_03/pfa/event',
        message: {
            device_id: msg.device_id,
            timestamp: msg.timestamp,
            previous_state: estadoAnterior,
            state: state,
            reason: reason
        }
    });
}

// 6. Output 3 -> Enviar aviso por Telegram si está en PRECAUCION o ALERTA
const esAmarilloORojo = (state === 'PRECAUCION' || state === 'ALERTA');
const pasoCooldown = (ahora - global.alertaGrupo03.ultimoAvisoMs) >= COOLDOWN_MS;

if (esAmarilloORojo && (haCambiado || pasoCooldown)) {
    const icono = (state === 'ALERTA') ? '🔴 ALERTA (ROJO)' : '🟡 PRECAUCION (AMARILLO)';
    const texto =
        icono + '\n' +
        'Nodo: ' + msg.device_id + '\n' +
        'Motivo: ' + reason + '\n' +
        'Temp: ' + temp + ' C | Hum: ' + hum + ' %\n' +
        'Presion: ' + pres + ' hPa | Luz: ' + vis + ' lx | IR: ' + ir + '\n' +
        'Hora: ' + msg.timestamp;

    send(3, {
        chatid: CHAT_ID,
        text: texto
    });

    global.alertaGrupo03.ultimoAvisoMs = ahora;
}

// Actualizar estado guardado
global.alertaGrupo03.ultimoEstado = state;
