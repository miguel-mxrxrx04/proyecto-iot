# Fase 02: Conectividad Wi-Fi, Sincronización SNTP y Mensajería MQTT (Reto 2 — Requisitos R4, R5)

## Parámetros de infraestructura (ETSISI-UPM)
- **Broker MQTT:** `mqtt.iot.etsisi.upm.es`, puerto `1883` (TCP) / `443` (WebSockets de depuración).
- **Sincronización horaria SNTP:** `hora.roa.es` y `minuto.roa.es` con regla horaria POSIX `CET-1CEST,M3.5.0,M10.5.0/3`.
- **Árbol de tópicos del Grupo 03:**
  - Telemetría periódica: `iot/grupo_03/pfa/telemetry`
  - Pruebas bidireccionales: `iot/grupo_03/pfa/test`
  - Eventos derivados y LWT: `iot/grupo_03/pfa/event`

## Archivos incluidos
- `02_mqtt_basico_test.ino`: Verificación unitaria de asociación Wi-Fi STA, `PubSubClient` (`setBufferSize(512)`) y serialización `ArduinoJson`.
- `02_telemetria_mqtt_ntp.ino`: Prototipo intermedio de publicación periódica JSON con los 9 campos obligatorios y marca temporal ISO 8601. Para despliegue sin bloqueos de red ni pérdida en microcortes, véase `../06_firmware_final_integrado/`.
