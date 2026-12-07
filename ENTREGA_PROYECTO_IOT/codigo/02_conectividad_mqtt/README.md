# Fase 02: Conectividad Wi-Fi, Sincronización SNTP y Mensajería MQTT/JSON (Reto 2 — Requisitos R4, R5)

## Configuración de red y broker del laboratorio (UPM ETSISI)
- **Broker MQTT (desde ESP32-S3):** `mqtt.iot.etsisi.upm.es`, puerto `1883` (TCP).
- **Cliente Web de depuración:** `wss://mqtt.iot.etsisi.upm.es:443`.
- **Servidores SNTP oficiales:** `hora.roa.es` y `minuto.roa.es` con zona horaria `CET-1CEST,M3.5.0,M10.5.0/3`.
- **Tópicos estandarizados del Grupo 03:**
  - Telemetría: `iot/grupo_03/pfa/telemetry`
  - Pruebas (suscripción): `iot/grupo_03/pfa/test`
  - Eventos derivados: `iot/grupo_03/pfa/event`

## Archivos incluidos (con credenciales Wi-Fi anonimizadas)
- `02_mqtt_basico_test.ino`: Prueba de humo mínima de conectividad Wi-Fi + `PubSubClient` + `ArduinoJson` (extraído de `MSG #92`, 22/10/2026).
- `02_telemetria_mqtt_ntp.ino`: Integración de lectura I2C, sincronización horaria SNTP en formato ISO 8601 (`YYYY-MM-DD HH:MM:SS+01`) y publicación JSON periódica con `millis()` (extraído de `MSG #99`/`#100`, 29/10/2026).
