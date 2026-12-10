# Fase 05: Cuadro de Mando en `Grafana` y Consulta Interactiva en `Telegram`

Configuracion del panel analitico de 15 visualizaciones en Grafana v13.2.1 (`dashboard_grafana_analitico.json`, sincronizado con `Grafana.json`) con zona horaria `Europe/Madrid`, refresco cada `5 s` y ventana por defecto de `6 h`.

El archivo `consultas_grafana.sql` agrupa las sentencias SQL de estado actual, indicadores `Gauge`, minigraficos de las ultimas 100 muestras, `State Timeline`, series historicas con bandas de umbral, correlacion termohigrometrica de doble eje y tabla de auditoria de 25 registros. El script `telegram_bot_start_flow.js` implementa la respuesta bajo demanda al comando `/history` usando el marcador `TELEGRAM_BOT_TOKEN`.
