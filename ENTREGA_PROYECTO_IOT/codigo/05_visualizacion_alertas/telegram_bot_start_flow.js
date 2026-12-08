/*
 * Total.js FLOW - Registro dinamico de operador mediante /start (@IoT_26_grupo_03_bot)
 * Almacena el identificador de sesion en global.telegramChatIdGrupo03 sin valores fijos en codigo.
 */

const text = String(
    data.text ||
    (data.message && data.message.text) ||
    ''
).trim();

const chatId =
    data.chatid ||
    data.chat_id ||
    (data.chat && data.chat.id) ||
    (data.message && data.message.chat && data.message.chat.id);

if (text.startsWith('/start') && chatId) {
    global.telegramChatIdGrupo03 = chatId;
    send(1, {
        chatid: chatId,
        text: '[GRUPO 03] Bot de vigilancia ambiental forestal vinculado. Alertas activas en este chat.'
    });
}
