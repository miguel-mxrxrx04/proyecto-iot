# Catálogo de Figuras para la Memoria del Proyecto IoT (Grupo 03)

> **Aviso importante tras la minería del chat:** La exportación de WhatsApp (`IoT/chat.txt` y `IoT/chat.md`) se realizó **sin archivos multimedia** (todos los adjuntos aparecen como `<imagen omitida>`, `<video omitido>` o `<documento omitido>`). Por ello, no existían archivos `.jpg`/`.png` locales que copiar automáticamente.

Para compilar la memoria técnica en LaTeX con evidencias completas de los **Retos 1 a 5**, exporta las imágenes del chat de WhatsApp (o toma capturas limpias) y guárdalas en esta misma carpeta (`ENTREGA_PROYECTO_IOT/figuras/`) respetando exactamente los siguientes nombres de archivo:

| Nombre de archivo esperado | Reto / Requisito | Contenido recomendado | Fecha de referencia en el chat |
| :--- | :--- | :--- | :--- |
| `boceto_conceptual_nodo.png` | Reto 1 (Entregable 1) | Boceto inicial de disposición física del nodo forestal (sensores, LCD y carcasa). | `15/10/2026` |
| `montaje_protoboard.jpg` | Reto 1 (`R1`, `R2`) | Foto nítida del montaje real: `ESP32-S3-DevKitC-1` + `Grove BME680` + `Grove Sunlight v2.0` + `Grove LCD RGB 16x2` sobre bus I2C (`GPIO8/9`). | `01/10/2026` – `15/10/2026` |
| `lcd_estados_colores.jpg` | Reto 1 (`R2`) | Collage o foto de la pantalla LCD RGB mostrando estado **Normal (Verde)**, **Aviso (Amarillo)** y **Extremo (Rojo)**. | `15/10/2026` |
| `consola_serie_telemetria.png` | Reto 1 y 2 (`R3`, `R5`) | Captura del Monitor Serie (`115200 baudios`) mostrando conexión Wi-Fi, sincronización NTP (`hora.roa.es`) y JSON publicado. | `29/10/2026` |
| `broker_mqtt_mensajes.png` | Reto 2 (`R4`, `R5`) | Captura del cliente MQTT Web (`wss://mqtt.iot.etsisi.upm.es:443`) suscrito a `iot/grupo_03/pfa/telemetry`. | `29/10/2026` – `05/11/2026` |
| `flujo_totaljs_flow.png` | Reto 2 y 4 (`R6`, `R8`) | Captura completa del lienzo de **Total.js FLOW** (`[IoT] GM 03`) mostrando `MQTT Subscriber`, nodo `Code`, `SQL query`, `MQTT Publisher` y `Telegram Send/Receive`. | `26/11/2026` – `03/12/2026` |
| `tabla_timescaledb_dbgate.png` | Reto 2 (`R6`) | Captura de **DbGate** mostrando el esquema de `public.telemetries` y registros reales insertados (`Open data`). | `26/11/2026` |
| `dashboard_grafana.png` | Reto 3 (`R7`) | Captura completa del dashboard **Vigilancia Ambiental Forestal - Grupo 03** en Grafana (`grafana.iot.etsisi.upm.es`) con series históricas, geomap, índice Angström e historial de estados. | `03/12/2026` |
| `bot_telegram_alertas.png` | Reto 5 (`R9`, `R10`) | Captura del chat con `@IoT_26_grupo_03_bot` mostrando el comando `/start` y la recepción de alertas `PRECAUCION` / `ALERTA` con control anti-spam. | `03/12/2026` – `04/12/2026` |
