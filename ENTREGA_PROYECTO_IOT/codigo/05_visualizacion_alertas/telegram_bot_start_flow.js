/*
 * Total.js FLOW - Registro dinamico de operador con /start (@IoT_26_grupo_03_bot)
 * Almacena chat_id en global.telegramChatIdGrupo03 sin credenciales fijas en codigo.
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
        text: '[GRUPO 03] Bot de vigilancia ambiental vinculado. Alertas activas.'
    });
}
