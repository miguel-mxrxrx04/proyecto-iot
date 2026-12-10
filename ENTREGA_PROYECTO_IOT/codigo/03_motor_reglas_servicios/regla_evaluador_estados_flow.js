/*
 * Total.js FLOW ([IoT] GM 03) - Nodos Code de deserializacion y motor de reglas
 *
 * Nodo 1 (Deserializador de MQTT Subscriber en iot/grupo_03/pfa/telemetry):
 *   let msg = data.message;
 *   if (typeof msg === 'string') {
 *       try { msg = JSON.parse(msg); } catch (e) { return; }
 *   }
 *   send(1, msg); // Hacia SQL query (INSERT de 9 campos en telemetries)
 *   send(2, msg); // Hacia este nodo evaluador de estados y alertas
 *
 * Nodo 2 (Evaluador de estados con histeresis y deduplicacion por firma):
 */

var telegramMsg = {
    "token": "TELEGRAM_BOT_TOKEN",
    "chatid": "TELEGRAM_CHAT_ID",
    "type": "private"
};

var payload = (typeof value === 'string') ? JSON.parse(value) : value;

var temp = Number(payload.temperature);
var hum  = Number(payload.humidity);
var pres = Number(payload.atmosphericPressure);
var vis  = Number(payload.illuminance);
var ir   = Number(payload.ir);

if (!global.alertaG03) {
    global.alertaG03 = {
        nivelAnterior: 'VERDE',
        firmaAnterior: 'VERDE|'
    };
}

var prev = global.alertaG03.nivelAnterior;
var enAlerta       = (prev === 'ROJA');
var enAvisoOAlerta = (prev !== 'VERDE');

// Banda muerta en servidor para evitar rebotes en frontera
var HYST_T = 1.0;
var HYST_H = 3.0;

var tMaxRoja = enAlerta ? (38.0 - HYST_T) : 38.0;
var tMinRoja = enAlerta ? (5.0  + HYST_T) : 5.0;
var hMaxRoja = enAlerta ? (85.0 - HYST_H) : 85.0;
var hMinRoja = enAlerta ? (15.0 + HYST_H) : 15.0;

var tMaxAmar = enAvisoOAlerta ? (30.0 - HYST_T) : 30.0;
var tMinAmar = enAvisoOAlerta ? (10.0 + HYST_T) : 10.0;
var hMaxAmar = enAvisoOAlerta ? (70.0 - HYST_H) : 70.0;
var hMinAmar = enAvisoOAlerta ? (25.0 + HYST_H) : 25.0;

var rojas = [];
var amarillas = [];
var clavesAlerta = [];

// 1. Valores extremos (Rojo) - identicos al firmware ESP32-S3
if (temp > tMaxRoja || temp < tMinRoja) {
    rojas.push('Temperatura extrema: ' + temp.toFixed(1) + ' C (rango 5.0-38.0 C)');
    clavesAlerta.push('TEMP_ROJA');
}
if (hum > hMaxRoja || hum < hMinRoja) {
    rojas.push('Humedad extrema: ' + hum.toFixed(1) + ' % (rango 15.0-85.0 %)');
    clavesAlerta.push('HUM_ROJA');
}
if (pres > 1500.0 || pres < 500.0) {
    rojas.push('Presion extrema: ' + pres.toFixed(1) + ' hPa (rango 500.0-1500.0 hPa)');
    clavesAlerta.push('PRES_ROJA');
}
if (vis > 2000) {
    rojas.push('Luz visible extrema: ' + vis + ' lx (umbral > 2000 lx)');
    clavesAlerta.push('VIS_ROJA');
}
if (ir > 12500) {
    rojas.push('Radiacion IR extrema: ' + ir + ' (umbral > 12500)');
    clavesAlerta.push('IR_ROJA');
}

// 2. Valores intermedios (Amarillo) - solo si no hay alertas rojas
if (rojas.length === 0) {
    if (temp > tMaxAmar || temp < tMinAmar) {
        amarillas.push('Aviso de temperatura: ' + temp.toFixed(1) + ' C (rango 10.0-30.0 C)');
        clavesAlerta.push('TEMP_AMAR');
    }
    if (hum > hMaxAmar || hum < hMinAmar) {
        amarillas.push('Aviso de humedad: ' + hum.toFixed(1) + ' % (rango 25.0-70.0 %)');
        clavesAlerta.push('HUM_AMAR');
    }
    if (pres > 1200.0 || pres < 700.0) {
        amarillas.push('Aviso de presion: ' + pres.toFixed(1) + ' hPa (rango 700.0-1200.0 hPa)');
        clavesAlerta.push('PRES_AMAR');
    }
    if (vis > 1000) {
        amarillas.push('Aviso de luz visible: ' + vis + ' lx (umbral > 1000 lx)');
        clavesAlerta.push('VIS_AMAR');
    }
    if (ir > 900) {
        amarillas.push('Aviso de radiacion IR: ' + ir + ' (umbral > 900)');
        clavesAlerta.push('IR_AMAR');
    }
}

var nivelActual = 'VERDE';
if (rojas.length > 0) nivelActual = 'ROJA';
else if (amarillas.length > 0) nivelActual = 'AMARILLA';

var firmaActual = nivelActual + '|' + clavesAlerta.join(',');

// Envio unicamente cuando cambia el nivel o el conjunto de variables en alerta
if (firmaActual !== global.alertaG03.firmaAnterior) {
    global.alertaG03.nivelAnterior = nivelActual;
    global.alertaG03.firmaAnterior = firmaActual;

    var cabecera = '';
    if (nivelActual === 'ROJA') {
        cabecera = '[ALERTA ROJA - RIESGO CRITICO]';
    } else if (nivelActual === 'AMARILLA') {
        cabecera = '[ALERTA AMARILLA - VIGILANCIA ACTIVA]';
    } else {
        cabecera = '[ESTADO NORMAL - PARAMETROS RESTABLECIDOS]';
    }

    var bloques = [
        cabecera,
        'Nodo: ' + (payload.device_id || 'grupo_03') +
            ' (' + payload.latitude + ', ' + payload.longitude + ')',
        '----------------------------------------'
    ];

    if (rojas.length > 0) {
        bloques.push('Variables en Alerta Roja:');
        for (var i = 0; i < rojas.length; i++) {
            bloques.push('  * ' + rojas[i]);
        }
    } else if (amarillas.length > 0) {
        bloques.push('Variables en Alerta Amarilla:');
        for (var j = 0; j < amarillas.length; j++) {
            bloques.push('  * ' + amarillas[j]);
        }
    } else {
        bloques.push('Todas las variables han vuelto a rangos seguros.');
    }

    bloques.push('----------------------------------------');
    bloques.push('Lectura completa:');
    bloques.push('  Temp: ' + temp.toFixed(1) + ' C | Hum: ' + hum.toFixed(1) + ' %');
    bloques.push('  Pres: ' + pres.toFixed(1) + ' hPa | Luz: ' + vis + ' lx | IR: ' + ir);
    bloques.push('Fecha: ' + (payload.timestamp || ''));

    telegramMsg.text = bloques.join('\n');
    send(1, telegramMsg);
} else {
    global.alertaG03.nivelAnterior = nivelActual;
}
