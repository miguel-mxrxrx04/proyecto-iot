# Fase 06: Firmware Final Integrado (`ESP32-S3-DevKitC-1`)

Codigo fuente definitivo `nodo_vigilancia_forestal_final.ino` con inclusion `#include "secrets.h"` para aislar credenciales fuera del repositorio. Para compilar en local, copiar `secrets.example.h` como `secrets.h` y completar `SECRET_WIFI_SSID` y `SECRET_WIFI_PASSWORD` (junto con `SECRET_TELEGRAM_BOT_TOKEN` para servicios asociados).

Compilacion verificada sobre `ESP32S3 Dev Module` (`USB CDC On Boot: Enabled`, monitor serie a `115200 bps`) con las bibliotecas `PubSubClient`, `ArduinoJson`, `Grove - LCD RGB Backlight`, `Seeed_BME680` y `Grove - Sunlight Sensor`.
