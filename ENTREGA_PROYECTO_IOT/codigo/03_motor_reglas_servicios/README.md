# Fase 03: Procesamiento en Flujo y Motor de Reglas (`Total.js FLOW`)

Implementacion del flujo `[IoT] GM 03` suscrito a `iot/grupo_03/pfa/telemetry` (`clientid = grupo_03_flow`). Un primer nodo `Code` deserializa la carga JSON y bifurca el mensaje hacia la escritura en `TimescaleDB` y hacia el evaluador de alertas.

El archivo `regla_evaluador_estados_flow.js` reproduce los umbrales del firmware con banda muerta de histeresis en servidor (`HYST_T = 1.0 C`, `HYST_H = 3.0 %`) y deduplicacion por firma compuesta (`nivel|causas`) antes de notificar por Telegram (`TELEGRAM_BOT_TOKEN`). Se adjunta ademas la exportacion limpia del flujo en `flujo_totaljs_gm03.json` y el nodo auxiliar `componente_print_flow.json`.
