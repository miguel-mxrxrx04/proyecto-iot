# Fase 05: Visualización en Grafana y Bot de Alertas en Telegram (Retos 3 y 5 — Requisitos R7, R9, R10)

## Recursos del Grupo 03
- **Grafana:** `https://grafana.iot.etsisi.upm.es` (zona horaria `Europe/Madrid`, límite `LIMIT 60` conforme a `H5`, pág. 8).
- **Bot de Telegram:** `@IoT_26_grupo_03_bot` (`https://t.me/IoT_26_grupo_03_bot`, siguiendo el patrón oficial `iot_AA_grupo_NN_bot` de `H06`).

## Archivos incluidos
- `dashboard_grafana_operativo.json`: Dashboard de 15 paneles centrado en operación en vivo (estado actual, gauges, series históricas ordenadas cronológicamente, geomap y tabla de últimas 15 lecturas — extraído de `MSG #168`, 03/12/2026).
- `dashboard_grafana_analitico.json`: Dashboard analítico definitivo de 11 paneles con **Índice de Riesgo de Incendio de Angström**, ratio IR/Luz Visible, correlación Temperatura-Humedad (XY Chart) e **Historial de Estados Cualitativos** (`state-timeline`) — extraído de `MSG #169`, 03/12/2026.
- `consultas_grafana.sql`: Recopilación limpia y documentada de todas las consultas SQL usadas en los paneles.
- `telegram_bot_start_flow.js`: Lógica del nodo `Code` conectado a `Telegram: Receive` para capturar dinámicamente el `chat_id` al recibir `/start` (`MSG #179`, 03/12/2026).
