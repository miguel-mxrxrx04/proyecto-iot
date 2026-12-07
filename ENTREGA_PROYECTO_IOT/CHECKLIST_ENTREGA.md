# Checklist de Verificación Previa a la Entrega — Proyecto IoT (Grupo 03)

> **Referencia de evaluación:** `Memoria_Proyecto_IoT_26_27_1.pdf.pdf` (Diapositivas 6, 7, 9 y 10 — Dossier final mínimo y criterios de evaluación).

---

## 1. Estructura de Carpetas y Empaquetado
- [ ] Verificar que la carpeta `ENTREGA_PROYECTO_IOT/` contiene únicamente archivos limpios del proyecto (sin temporales `.DS_Store`, `build/`, ni `00_GUIA_EXAMEN_IOT/`).
- [ ] Comprobar las 6 subcarpetas de código ordenadas por fases (`01_sensores_actuadores_local` a `06_firmware_final_integrado`).
- [ ] Añadir las fotos reales del montaje y capturas de pantalla en `ENTREGA_PROYECTO_IOT/figuras/` siguiendo la guía de `figuras/README.md` (el export de WhatsApp venía con `<imagen omitida>`).
- [ ] Adjuntar el export completo del flujo de **Total.js FLOW** (`[IoT] GM 03.json`) dentro de `codigo/03_motor_reglas_servicios/` (en el chat apareció como `<documento omitido>`).
- [ ] Incluir la **Memoria final en PDF** (compilada desde LaTeX en la siguiente fase) en la raíz de `ENTREGA_PROYECTO_IOT/`.

---

## 2. Seguridad y Anonimización de Credenciales
- [ ] Confirmar que **ningún archivo `.ino`, `.js`, `.sql` o `.json`** contiene la contraseña real de la red Wi-Fi del laboratorio (sustituida por `TU_WIFI_SSID` / `TU_WIFI_PASSWORD` y aislada en `secrets.h.example`).
- [ ] Confirmar que **no aparece ningún Token real de Telegram** (`@BotFather`) ni `Chat ID` privado en `regla_evaluador_estados_flow.js` ni en capturas sin difuminar.
- [ ] Confirmar que la cadena de conexión `postgresql://iot_gm03:PASS@iot.etsisi.upm.es:5433/iot_gm03` tiene la contraseña oculta en la memoria y capturas de **Total.js FLOW** / **DbGate**.

---

## 3. Pruebas de Humo End-to-End (Evidencias Reproducibles)

### A. Placa y Bus I2C (`ESP32-S3-DevKitC-1-N32R16V`)
- [ ] Compilar `codigo/06_firmware_final_integrado/nodo_vigilancia_forestal_final.ino` en Arduino IDE con:
  - Placa: `ESP32S3 Dev Module Octal (WROOM2)`
  - **`USB CDC On Boot: "Enabled"`**
  - `Flash Size: "32MB (256Mb)"` y `PSRAM: "OPI PSRAM"`
- [ ] Comprobar que el Monitor Serie a **`115200 baudios`** imprime `[I2C] BME680=OK | Sunlight=OK`, IP Wi-Fi, timestamp ISO 8601 real (`2026-...+01`) y el JSON completo.
- [ ] Desconectar el Wi-Fi / router temporalmente y verificar que la pantalla **Grove LCD RGB 16×2 sigue refrescando lecturas y cambiando de color** sin congelarse (**R2**).
- [ ] Forzar una condición de alerta (calentar suavemente el `BME680` o cubrir/iluminar el `Sunlight Sensor`) y comprobar el cambio de color **Verde $\to$ Amarillo $\to$ Rojo**.

### B. Broker MQTT y Contrato JSON (`R4`, `R5`)
- [ ] Conectar el cliente MQTT Web (`wss://mqtt.iot.etsisi.upm.es:443`) y suscribirse a `iot/grupo_03/pfa/#`.
- [ ] Verificar que los mensajes llegan en `iot/grupo_03/pfa/telemetry` con los **9 campos obligatorios** y tipos exactos (`device_id`, `timestamp` ISO 8601, `latitude`, `longitude`, `temperature`, `humidity`, `atmosphericPressure`, `illuminance`, `ir`).
- [ ] Confirmar que ante una transición de estado se publica un evento derivado en `iot/grupo_03/pfa/event`.

### C. Total.js FLOW y Persistencia TimescaleDB (`R6`, `R8`)
- [ ] Verificar en **Total.js FLOW** que el flujo `[IoT] GM 03` está **activo (no pausado)** durante la demo y **pausarlo al terminar la sesión** (`H03`, pág. 3).
- [ ] Comprobar en **DbGate** (`Open data` sobre `public.telemetries`) que se insertan nuevas filas con `timestamp`, todas las variables físicas, `state` y `reason` sin valores `NULL` inesperados.

### D. Visualización en Grafana (`R7`)
- [ ] Importar `dashboard_grafana_analitico.json` (o verificar el dashboard activo en `grafana.iot.etsisi.upm.es`) con zona horaria `Europe/Madrid`.
- [ ] Confirmar que **todas las consultas SQL** respetan el filtro temporal (`$__timeFilter(timestamp)`), ordenan por `timestamp` y limitan a **`LIMIT 60`** (`H5`, pág. 8).
- [ ] Comprobar que el panel `Geomap` posiciona correctamente el nodo (`40.416775, -3.703790`), que el `Gauge` de Angström calcula valores coherentes y que el `State Timeline` refleja las transiciones de estado.

### E. Bot de Telegram y Control Anti-Saturación (`R9`, `R10`)
- [ ] Enviar `/start` a `@IoT_26_grupo_03_bot` y comprobar que responde confirmando la activación y guarda el `chat_id`.
- [ ] Provocar una transición `NORMAL` $\to$ `PRECAUCION` / `ALERTA` y verificar la llegada de **un único aviso inmediato** en Telegram.
- [ ] Mantener la condición anómala durante >10 segundos y verificar que **NO se envían avisos repetidos** hasta cumplirse `COOLDOWN_MS` (60 s) o cambiar de estado.

---

## 4. Verificación frente a la Rúbrica del Dossier Final (`Memoria PFA`, pág. 10)
- [ ] **Concepto:** Nombre del sistema, descripción y boceto inicial/final.
- [ ] **Hardware:** Esquema de interconexión I2C (`GPIO8/9`), direcciones (`0x76`, `0x53`, `0x3E`), magnitudes, unidades, rangos, tiempo de estabilización del `BME680` y librerías usadas.
- [ ] **Firmware:** Código fuente limpio y documentado (`06_firmware_final_integrado/`).
- [ ] **Mensajería:** Estructura de tópicos `iot/grupo_03/pfa/{telemetry,test,event}` y ejemplo real de JSON.
- [ ] **Datos:** Modelo de `public.telemetries` en PostgreSQL/TimescaleDB y correspondencia con el JSON.
- [ ] **Dashboard:** Capturas y explicación de cada visualización en Grafana (incluyendo el índice Angström).
- [ ] **Procesamiento:** Estados (`NORMAL`, `PRECAUCION`, `ALERTA`), umbrales, pseudocódigo/diagrama de decisión y ejemplos entrada/salida.
- [ ] **Alertas:** Formato del mensaje de Telegram y justificación técnica de la política anti-saturación (`COOLDOWN_MS` + cambio de estado + propuesta de histéresis).
- [ ] **Limitaciones y Mejoras:** Inclusión de la auditoría de `ANALISIS_Y_MEJORAS.md` (autonomía energética con *Deep-Sleep*, buffer offline, TLS `8883` y unificación de umbrales).
