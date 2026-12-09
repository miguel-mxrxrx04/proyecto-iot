# Fase 01: Sensado Local e Interfaz LCD RGB (Reto 1 — Requisitos R1, R2, R3)

## Configuración hardware sobre bus I2C
- **Controlador:** `ESP32-S3-DevKitC-1-N32R16V` (`SDA = GPIO 8`, `SCL = GPIO 9`, `3.3 V`).
- **Periféricos:** `Grove BME680` (`0x76`), `Grove Sunlight Sensor v2.0 Si115X` (`0x53`) y `Grove LCD RGB Backlight 16x2` (`0x3E` texto / `0x62` RGB).
- **Lógica local:** Clasificación en tres niveles (`NORMAL` verde, `PRECAUCION` amarillo, `ALERTA` rojo) alineada con los umbrales del sistema completo y registro por puerto serie a `115200 baudios`.

## Archivo incluido
- `01_sensores_lcd_local.ino`: Firmware autónomo sin conectividad de red para verificación funcional en banco del hardware del Reto 1.
