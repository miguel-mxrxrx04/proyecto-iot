# Fase 01: Sensores en Bus I2C y Actuador Local (`ESP32-S3`)

Validacion en banco de los esclavos I2C sobre `SDA = GPIO 8` y `SCL = GPIO 9`: sensor ambiental `Grove BME680` (`0x76`), fotometro `Grove Sunlight Si115X` (`0x53`) y pantalla alfanumerica `Grove LCD RGB 16x2` (`0x3E` / `0x62`).

El programa `01_sensores_lcd_local.ino` ejecuta un ciclo no bloqueante cada `2000 ms` mediante `millis()` y evalua los mismos umbrales de alerta roja y amarilla que el firmware final conectado a red.
