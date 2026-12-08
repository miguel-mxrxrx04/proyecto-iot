# Fase 06: Firmware Final Integrado (`ESP32-S3-DevKitC-1-N32R16V`)

## Parámetros de compilación en Arduino IDE
- **Placa:** `ESP32S3 Dev Module Octal (WROOM2)`
- **USB CDC On Boot:** `Enabled`
- **Flash Size:** `32MB (256Mb)` | **PSRAM:** `OPI PSRAM`
- **Velocidad Monitor Serie:** `115200 baudios`

## Bibliotecas requeridas
1. `PubSubClient` (Nick O'Leary)
2. `ArduinoJson` (v7.x, Benoît Blanchon)
3. `Grove - LCD RGB Backlight` (`rgb_lcd.h`)
4. `Seeed_BME680` (`seeed_bme680.h`)
5. `Grove - Sunlight Sensor` (`Si115X.h`)

## Configuración de credenciales
1. Copiar `secrets.example.h` como `secrets.h` en este mismo directorio.
2. Configurar `SECRET_WIFI_SSID` y `SECRET_WIFI_PASSWORD` con los parámetros de la red local.
3. No incluir `secrets.h` en entregas ni repositorios compartidos.
