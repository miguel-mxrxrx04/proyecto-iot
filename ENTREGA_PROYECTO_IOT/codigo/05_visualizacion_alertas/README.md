# Fase 05: Visualización en Grafana y Bot de Telegram (Retos 3 y 5 — Requisitos R7, R9, R10)

## Servicios configurados (`grupo_03`)
- **Grafana (`grafana.iot.etsisi.upm.es`):** Zona horaria `Europe/Madrid`, filtro `$__timeFilter(timestamp)` y límite `LIMIT 60` en series temporales.
- **Bot de Telegram (`@IoT_26_grupo_03_bot`):** Vinculación dinámica del identificador de chat mediante comando `/start` sin almacenar credenciales ni identificadores privados en el código fuente.

## Archivos incluidos
- `dashboard_grafana_operativo.json`: Cuadro de mando operativo de 15 paneles (estado actual, indicadores `Gauge`, series históricas ordenadas cronológicamente, `Geomap` y tabla de las 15 últimas muestras).
- `dashboard_grafana_analitico.json`: Cuadro de mando analítico de 11 paneles con Índice de Riesgo de Incendio de Angström, ratio `IR/lx`, diagrama de dispersión `XY Chart`, `Geomap` y `State Timeline`.
- `consultas_grafana.sql`: Consultas SQL optimizadas empleadas en ambos cuadros de mando.
- `telegram_bot_start_flow.js`: Nodo `Code` asociado a `Telegram: Receive` para registrar `global.telegramChatIdGrupo03`.
