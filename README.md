# Proyecto IoT — Sistema de Vigilancia Ambiental Forestal (Grupo 03)

Repositorio del Proyecto Fin de Asignatura de **Internet of Things (Curso 2026/2027)** — ETSISI, Universidad Politécnica de Madrid.

## Entregables Oficiales de Moodle (`grupo_03`)

Disponibles tanto en la raíz del repositorio como en `ENTREGA_PROYECTO_IOT/`:
- **`IoT_Dosier_PFA_G03.pdf`**: Dosier técnico compilado desde LaTeX fundamentado en el temario oficial (`T2.1`, `T02.2`, `T03`, `H03`–`H06`, `T5`), con matriz `R1`–`R10`, cuatro figuras vectoriales, estudio de seguridad y autonomía energética (*Deep-Sleep*) y anexo completo de código fuente verificado.
- **`IoT_Poster_PFA_G03.png`**: Póster técnico-académico en formato ISO A1 vertical exportado a 300 DPI (`7016 x 9934 px`).
- **`IoT_Imagen_PFA_G03.png`**: Esquema vectorial de arquitectura física y lógica de cuatro capas exportado a 300 DPI (`3972 x 1896 px`).

## Estructura del Repositorio

- **`ENTREGA_PROYECTO_IOT/`**: Paquete final auditado y verificado.
  - `codigo/01_sensores_actuadores_local/`: Validación autónoma del bus I2C (`SDA=GPIO 8`, `SCL=GPIO 9`) y pantalla LCD RGB 16x2.
  - `codigo/02_conectividad_mqtt/`: Prototipos de conectividad Wi-Fi STA, sincronización SNTP (`hora.roa.es`) y mensajería MQTT/JSON.
  - `codigo/03_motor_reglas_servicios/`: Evaluador `regla_evaluador_estados_flow.js` en Total.js FLOW con histéresis ($\Delta T = 1.5\,^\circ\text{C}$, $\Delta H = 4.0\%$) y `COOLDOWN_MS = 60000`.
  - `codigo/04_persistencia_sql/`: DDL de hipertabla `public.telemetries` en PostgreSQL/TimescaleDB (`PRIMARY KEY ("id", "timestamp")` + `create_hypertable`) e inserción de 11 columnas.
  - `codigo/05_visualizacion_alertas/`: Dashboards Operativo (15 paneles) y Analítico (11 paneles, Índice de Angström) en Grafana (`LIMIT 60`) y registro dinámico `/start` para `@IoT_26_grupo_03_bot`.
  - `codigo/06_firmware_final_integrado/`: Firmware definitivo `nodo_vigilancia_forestal_final.ino` (100 % no bloqueante, validación I2C, `setBufferSize(512)`, `Client ID` por MAC, `LWT`, cola circular *Store-and-Forward* `MAX_QUEUE = 64` con salvaguarda SNTP) y plantilla `secrets.example.h`.
  - `figuras/`: Cuatro esquemas modulares en TikZ/PGFPlots (`.tex`, `.pdf` vectorial y `.png` a 300 DPI): arquitectura de 4 capas, conexionado físico I2C + LCD RGB, máquina de estados con histéresis y comparativa energética.
  - `latex/`: Fuentes LaTeX principales del dosier, póster A1 e imagen de arquitectura.
  - `GUION_PRESENTACION_G03.md`: Escaleta cronometrada (8–10 min) para defensa oral y vídeo demostración (`IoT_Video_PFA_G03`), decisiones técnicas y banco Q&A del tribunal.
  - `ANALISIS_Y_MEJORAS.md`: Informe de auditoría técnica y registro de mejoras cerradas.
  - `CHECKLIST_ENTREGA.md`: Lista de verificación previa a la entrega y protocolo de pruebas de humo.
- **`Memoria_Enunciado_IoT.pdf`**: Especificación oficial y criterios de evaluación de la asignatura.
