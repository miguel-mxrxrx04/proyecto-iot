/*
 * Total.js FLOW ([IoT] GM 03) - Consulta bajo demanda (/history) en Telegram
 *
 * Conecta Telegram Receiver (/history y /start) con SQL query (LIMIT 1) y
 * formatea la respuesta hacia Telegram Sender usando el chatid activo.
 */

// 1. Almacena el contexto del mensaje entrante desde Telegram Receiver
if (data && !Array.isArray(data) && data.chatid) {
    global.telegram_msg = Object.assign({}, data);
    global.telegram_msg.token = 'TELEGRAM_BOT_TOKEN';
    return;
}

// 2. Al recibir la fila de SQL query, compone la respuesta y la envia a Sender
if (Array.isArray(data)) {
    var telegram = global.telegram_msg
        ? Object.assign({}, global.telegram_msg)
        : { token: 'TELEGRAM_BOT_TOKEN', chatid: 'TELEGRAM_CHAT_ID', type: 'private' };

    var row = data[0];

    if (!row) {
        telegram.text = 'No hay lecturas disponibles en la base de datos.';
        send(1, telegram);
        return;
    }

    telegram.text =
        'Ultima lectura (' + row.device_id + ')\n' +
        'Fecha: ' + new Date(row.timestamp).toLocaleString('es-ES') + '\n' +
        'Temperatura: ' + row.temperature + ' C\n' +
        'Humedad: ' + row.humidity + ' %\n' +
        'Presion: ' + row.atmospheric_pressure + ' hPa\n' +
        'Iluminacion: ' + row.illuminance + ' lx\n' +
        'IR: ' + row.ir + '\n' +
        'Estado: ' + row.state + ' (' + row.reason + ')';

    send(1, telegram);
}
