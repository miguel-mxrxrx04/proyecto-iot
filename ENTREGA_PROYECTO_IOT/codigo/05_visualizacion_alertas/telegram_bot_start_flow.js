/**
 * Total.js FLOW — Receptor del comando /start en Bot de Telegram (@IoT_26_grupo_03_bot)
 * Extraído del chat del Grupo 03 (03/12/2026, MSG #179).
 *
 * Conectar a la salida de `Telegram: Receive` (puerto `/start` o `Message`).
 * Guarda el `chat_id` en memoria global para que el evaluador de alertas
 * pueda enviar notificaciones sin hardcodear el identificador manualmente.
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

// Solo continúa si el usuario escribe /start (o /start@IoT_26_grupo_03_bot en un grupo)
if (text.startsWith('/start')) {
    if (chatId) {
        global.telegramChatIdGrupo03 = chatId;
    }
    send(1, {
        chatid: chatId,
        text: '✅ Bot de Vigilancia Ambiental Forestal (Grupo 03) activado. Recibirás alertas en este chat.'
    });
}
