/*
 * Total.js FLOW - Evaluador de estados ambientales y politica anti-saturacion (Grupo 03)
 *
 * Entradas: MQTT Subscriber suscrito a iot/grupo_03/pfa/telemetry
 * Salidas (Number of outputs = 3):
 *   1 -> SQL query (INSERT de 11 columnas en public.telemetries)
 *   2 -> MQTT Publisher (eventos de transicion en iot/grupo_03/pfa/event)
 *   3 -> Telegram: Send (notificacion al operador registrado mediante /start)
 */

const COOLDOWN_MS = 60000;
const HYST_T      = 1.5;
const HYST_H      = 4.0;

let msg = data.message;
if (typeof msg === 'string') {
    try {
        msg = JSON.parse(msg);
    } catch (e) {
        return;
    }
}
if (!msg || typeof msg !== 'object') return;

const lat  = Number(msg.latitude);
const lon  = Number(msg.longitude);
const temp = Number(msg.temperature);
const hum  = Number(msg.humidity);
const pres = Number(msg.atmosphericPressure);
const vis  = Number(msg.illuminance);
const ir   = Number(msg.ir);

if (!msg.device_id || !msg.timestamp ||
    [lat, lon, temp, hum, pres, vis, ir].some(v => Number.isNaN(v))) {
    return;
}

if (!global.alertaGrupo03) {
    global.alertaGrupo03 = {
        ultimoEstado: 'NORMAL',
        ultimoAvisoMs: 0
    };
}

const estadoAnterior = global.alertaGrupo03.ultimoEstado;
const enAlerta       = (estadoAnterior === 'ALERTA');
const enAvisoOAlerta = (estadoAnterior !== 'NORMAL');

// Banda muerta en transiciones descendentes identica a nodo_vigilancia_forestal_final.ino
const tCombAlerta = enAlerta ? (32.0 - HYST_T) : 32.0;
const hCombAlerta = enAlerta ? (30.0 + HYST_H) : 30.0;
const tMaxAlerta  = enAlerta ? (38.0 - HYST_T) : 38.0;
const tMinAlerta  = enAlerta ? (5.0  + HYST_T) : 5.0;
const hMaxAlerta  = enAlerta ? (85.0 - HYST_H) : 85.0;
const hMinAlerta  = enAlerta ? (15.0 + HYST_H) : 15.0;

let state = 'NORMAL';
const motivos = [];

if (temp >= tCombAlerta && hum <= hCombAlerta) {
    motivos.push('Riesgo extremo de incendio (T=' + temp + ' C, H=' + hum + ' %)');
}
if (temp > tMaxAlerta || temp < tMinAlerta) {
    motivos.push('Temperatura critica: ' + temp + ' C');
}
if (hum > hMaxAlerta || hum < hMinAlerta) {
    motivos.push('Humedad critica: ' + hum + ' %');
}
if (pres > 1500.0 || pres < 500.0) {
    motivos.push('Presion critica: ' + pres + ' hPa');
}
if (vis > 2000) {
    motivos.push('Iluminancia critica: ' + vis + ' lx');
}
if (ir > 12500) {
    motivos.push('Radiacion IR critica: ' + ir);
}

if (motivos.length > 0) {
    state = 'ALERTA';
} else {
    const tCombPrec = enAvisoOAlerta ? (28.0 - HYST_T) : 28.0;
    const hCombPrec = enAvisoOAlerta ? (40.0 + HYST_H) : 40.0;
    const tMaxPrec  = enAvisoOAlerta ? (30.0 - HYST_T) : 30.0;
    const tMinPrec  = enAvisoOAlerta ? (10.0 + HYST_T) : 10.0;
    const hMaxPrec  = enAvisoOAlerta ? (70.0 - HYST_H) : 70.0;
    const hMinPrec  = enAvisoOAlerta ? (25.0 + HYST_H) : 25.0;

    if (temp >= tCombPrec && hum <= hCombPrec) {
        motivos.push('Ambiente calido y seco (T=' + temp + ' C, H=' + hum + ' %)');
    }
    if (temp > tMaxPrec || temp < tMinPrec) {
        motivos.push('Aviso de temperatura: ' + temp + ' C');
    }
    if (hum > hMaxPrec || hum < hMinPrec) {
        motivos.push('Aviso de humedad: ' + hum + ' %');
    }
    if (pres > 1200.0 || pres < 700.0) {
        motivos.push('Aviso de presion: ' + pres + ' hPa');
    }
    if (vis > 1000) {
        motivos.push('Iluminancia elevada: ' + vis + ' lx');
    }
    if (ir > 900) {
        motivos.push('Radiacion IR elevada: ' + ir);
    }

    if (motivos.length > 0) {
        state = 'PRECAUCION';
    }
}

const reason = motivos.length > 0 ? motivos.join(' | ') : 'Condiciones ambientales estables';

send(1, {
    timestamp:           msg.timestamp,
    device_id:           msg.device_id,
    latitude:            lat,
    longitude:           lon,
    temperature:         temp,
    humidity:            hum,
    atmosphericPressure: pres,
    illuminance:         vis,
    ir:                  ir,
    state:               state,
    reason:              reason
});

const ahora      = Date.now();
const haCambiado = (state !== estadoAnterior);

if (haCambiado) {
    send(2, {
        topic: 'iot/grupo_03/pfa/event',
        message: {
            device_id:      msg.device_id,
            timestamp:      msg.timestamp,
            previous_state: estadoAnterior,
            state:          state,
            reason:         reason
        }
    });
}

const requiereAviso = (state === 'PRECAUCION' || state === 'ALERTA');
const pasoCooldown  = (ahora - global.alertaGrupo03.ultimoAvisoMs) >= COOLDOWN_MS;
const chatId        = global.telegramChatIdGrupo03;

if (requiereAviso && (haCambiado || pasoCooldown) && chatId) {
    const cabecera = (state === 'ALERTA')
        ? '[ALERTA - NIVEL ROJO]'
        : '[PRECAUCION - NIVEL AMARILLO]';

    const texto =
        cabecera + '\n' +
        'Nodo: ' + msg.device_id + '\n' +
        'Motivo: ' + reason + '\n' +
        'Temp: ' + temp.toFixed(1) + ' C | Hum: ' + hum.toFixed(1) + ' %\n' +
        'Presion: ' + pres.toFixed(1) + ' hPa | Luz: ' + vis + ' lx | IR: ' + ir + '\n' +
        'Marca temporal: ' + msg.timestamp;

    send(3, {
        chatid: chatId,
        text: texto
    });

    global.alertaGrupo03.ultimoAvisoMs = ahora;
}

global.alertaGrupo03.ultimoEstado = state;
