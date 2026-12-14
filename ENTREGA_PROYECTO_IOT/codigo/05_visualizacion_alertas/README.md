# Fase 05: Cuadro de Mando en `Grafana` y Consulta Interactiva en `Telegram`

Configuracion del panel analitico de 15 visualizaciones en Grafana v13.2.1 (`dashboard_grafana_analitico.json`, sincronizado con `Grafana.json`) con zona horaria `Europe/Madrid`, refresco cada `5 s` y ventana por defecto de `6 h`.

El archivo `consultas_grafana.sql` filtra por `device_id = 'grupo_03'` y emplea macros temporales `$__timeFrom()::timestamptz` y `$__timeTo()::timestamptz` en las series historicas, agrupando estado actual, indicadores `Gauge`, minigraficos (`LIMIT 100`), `State Timeline`, correlacion termohigrometrica de doble eje y auditoria (`LIMIT 25`). El script `telegram_bot_start_flow.js` responde al comando `/history` usando el marcador `TELEGRAM_BOT_TOKEN`.
