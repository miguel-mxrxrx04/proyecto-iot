# Fase 06: Firmware Final Integrado (Listo para Entrega)

## Requisitos de compilación en Arduino IDE (`ESP32-S3-DevKitC-1-N32R16V`)
- **Placa:** `ESP32S3 Dev Module Octal (WROOM2)`
- **USB CDC On Boot:** `Enabled` (imprescindible para ver el Monitor Serie por el puerto USB nativo)
- **Flash Size:** `32MB (256Mb)` | **PSRAM:** `OPI PSRAM`
- **Velocidad Monitor Serie:** `115200 baudios`

## Librerías necesarias (Gestor de Bibliotecas)
1. `PubSubClient` (Nick O'Leary)
2. `ArduinoJson` (v7.x, Benoît Blanchon)
3. `Grove - LCD RGB Backlight` (`rgb_lcd.h`)
4. `Seeed Arduino BME68x` / `Seeed_BME680` (`seeed_bme680.h`)
5. `Grove - Sunlight Sensor` (`Si115X.h`)

## Configuración de credenciales
1. Copia `secrets.h.example` como `secrets.h` en esta misma carpeta.
2. Rellena `WIFI_SSID` y `WIFI_PASSWORD` con los datos de tu laboratorio.
3. **No incluyas `secrets.h` real en repositorios públicos ni en el ZIP final de entrega.**
