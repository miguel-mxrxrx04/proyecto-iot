# Figuras Vectoriales y Planos Tecnicos (`Grupo 03`)

Esquemas fuente TikZ compilados con `pdflatex` y planos tecnicos integrados en la memoria y el poster:

1. `fig_arquitectura_4capas`: Arquitectura de cuatro capas del sistema (`ESP32-S3 -> MQTT -> Total.js FLOW -> TimescaleDB / Grafana / Telegram`).
2. `esquema_conexionado_2d.png`: Disposicion fisica 2D en banco del nodo `ESP32-S3`, el concentrador pasivo Grove I2C, la pantalla `LCD 16x2` y los sensores `BME680` y `Si115X`.
3. `fig_conexionado_hardware`: Topologia electrica del bus I2C compartido (`GPIO 8 / 9`) y estados visuales del `LCD RGB 16x2`.
4. `fig_maquina_estados_histeresis`: Clasificacion de estados (`VERDE`, `AMARILLA`, `ROJA`), banda muerta de histeresis (`1,0 C` / `3,0 %`) y filtro de firma en `Total.js FLOW`.
5. `plano_cad_encapsulado.png`: Vistas ortogonales (planta, alzado y perfil en tronco) e isometrica CAD del encapsulado `IP65` con cubierta solar y cincha.
6. `fig_encapsulado_ip65`: Seccion transversal del encapsulado estanco `IP65` con chimenea pasiva inferior para `BME680` y ventana UV para `Si115X`.
7. `montaje_campo_ip65.png`: Recreacion conceptual de la fijacion por cincha no invasiva sobre tronco de pino con mirilla frontal de estado.
8. `fig_comparativa_energetica`: Comparativa de consumo y autonomia entre operacion continua en banco (`24,0 h`) y ciclo `Deep-Sleep` de `10 min` (`58,5 dias`) sobre bateria `Li-Ion 18650` (`2500 mAh`).
