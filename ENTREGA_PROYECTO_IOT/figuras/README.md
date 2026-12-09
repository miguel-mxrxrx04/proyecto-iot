# Figuras Técnicas Vectoriales y Rasterizadas (300 DPI) — Grupo 03

Directorio de esquemas técnicos modulares diseñados en `LaTeX / TikZ / PGFPlots` para el sistema de vigilancia ambiental forestal (`grupo_03`). Cada figura dispone de su código fuente `.tex`, versión vectorial `.pdf` (integrada en el dosier y en el póster) y exportación `.png` a 300 DPI:

| Archivo Fuente | Salidas Generadas | Contenido Técnico |
| :--- | :--- | :--- |
| `fig_arquitectura_4capas.tex` | `fig_arquitectura_4capas.{pdf,png}` y `../IoT_Imagen_PFA_G03.png` | Arquitectura completa extremo a extremo dividida en las 4 capas del sistema (`ESP32-S3` I2C $\rightarrow$ `MQTT/SNTP` $\rightarrow$ `Total.js FLOW + TimescaleDB` $\rightarrow$ `Grafana + Telegram`). |
| `fig_conexionado_hardware.tex` | `fig_conexionado_hardware.{pdf,png}` | Esquema eléctrico del bus I2C compartido (`3.3V`, `GND`, `SDA=GPIO8`, `SCL=GPIO9`, resistencias *pull-up*), direcciones `0x76`, `0x53`, `0x3E/0x62` y estados cromáticos del LCD RGB 16x2. |
| `fig_maquina_estados_histeresis.tex` | `fig_maquina_estados_histeresis.{pdf,png}` | Autómata finito `NORMAL` / `PRECAUCION` / `ALERTA` con umbrales de subida, bandas muertas de retorno ($\Delta T = 1.5\,^\circ\text{C}$, $\Delta H = 4.0\%$) y árbol de decisión anti-saturación (`COOLDOWN_MS = 60000`). |
| `fig_comparativa_energetica.tex` | `fig_comparativa_energetica.{pdf,png}` | Comparativa cuantitativa en `pgfplots` de consumo medio (escala logarítmica) y autonomía con batería Li-Ion de `2500 mAh` entre modo continuo de laboratorio (`< 24 h`) y *Deep-Sleep* de campo (`58.5 días` a `10 min`). |
