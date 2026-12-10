# Fase 06: Firmware Final Integrado (`ESP32-S3-DevKitC-1`)

Codigo fuente de referencia `nodo_vigilancia_forestal_final.ino` sincronizado con la version operativa de banco (`codigo_nuestro.ino`) y limpio de credenciales reales mediante los marcadores `WIFI_SSID` y `WIFI_PASSWORD` (documentados junto a `TELEGRAM_BOT_TOKEN` en `secrets.example.h`).

Compilacion verificada sobre `ESP32S3 Dev Module` (`USB CDC On Boot: Enabled`, monitor serie a `115200 bps`) con las bibliotecas `PubSubClient`, `ArduinoJson`, `Grove - LCD RGB Backlight`, `Seeed_BME680` y `Grove - Sunlight Sensor`.
