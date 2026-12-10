# Fase 02: Conectividad Wi-Fi, Reloj SNTP y Transporte MQTT

Pruebas progresivas de enlace Wi-Fi STA, sincronizacion horaria contra los servidores del Real Observatorio de la Armada (`hora.roa.es`, `minuto.roa.es`) con regla POSIX `CET-1CEST,M3.5.0,M10.5.0/3` y publicacion hacia `mqtt.iot.etsisi.upm.es:1883`.

Los archivos `02_mqtt_basico_test.ino` y `02_telemetria_mqtt_ntp.ino` emplean los marcadores `WIFI_SSID` y `WIFI_PASSWORD`, publicando el contrato JSON de 9 campos en `iot/grupo_03/pfa/telemetry` cada `2000 ms`.
