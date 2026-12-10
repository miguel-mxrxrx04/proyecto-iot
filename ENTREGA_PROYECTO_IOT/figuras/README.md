# Figuras Vectoriales TikZ (`Grupo 03`)

Esquemas fuente compilados con `pdflatex` y exportados a `300 DPI` mediante `pdftoppm`:

1. `fig_arquitectura_4capas`: Arquitectura de cuatro capas del sistema (`ESP32-S3 -> MQTT -> Total.js FLOW -> TimescaleDB / Grafana / Telegram`).
2. `fig_encapsulado_ip65`: Seccion transversal del encapsulado estanco `IP65` con chimenea pasiva para `BME680`, ventana UV superior para `Si115X` y anclaje por cincha al tronco.
3. `fig_conexionado_hardware`: Topologia electrica del bus I2C compartido (`GPIO 8 / 9`) y estados visuales del `LCD RGB 16x2`.
4. `fig_maquina_estados_histeresis`: Clasificacion de estados (`VERDE`, `AMARILLA`, `ROJA`), banda muerta de histeresis (`1,0 C` / `3,0 %`) y filtro de firma en `Total.js FLOW`.
5. `fig_comparativa_energetica`: Comparativa de consumo y autonomia entre operacion continua en banco (`~24 h`) y ciclo `Deep-Sleep` de `10 min` (`58,5 dias`) sobre bateria `Li-Ion 18650` (`2500 mAh`).
