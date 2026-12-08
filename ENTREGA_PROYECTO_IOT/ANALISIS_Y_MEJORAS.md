# Auditoría Metodológica, Diagnóstico Técnico y Registro de Mejoras Cerradas

> **Proyecto:** Vigilancia Ambiental Forestal — **Grupo 03** (`grupo_03`)  
> **Estado:** Cerrado y verificado extremo a extremo frente a `Memoria_Enunciado_IoT.pdf` (`R1`–`R10`).

---

## 1. Matriz de Trazabilidad y Cumplimiento de Requisitos (`R1`–`R10`)

| Req. | Reto | Descripción Oficial (`Memoria PFA`, pág. 6) | Estado Inicial (Prototipos) | Implementación Final Verificada en `ENTREGA_PROYECTO_IOT` |
| :--- | :--- | :--- | :--- | :--- |
| **R1** | Reto 1 | Adquisición periódica I2C de `BME680` y `Sunlight Sensor v2.0` (`Si115X`). | Sin validación de bus I2C | Sondeo eléctrico previo de esclavos (`0x76`, `0x53` en `SDA=8, SCL=9`), comprobación de retorno y descarte de `NaN` / `0xFFFF`. |
| **R2** | Reto 1 | Interfaz local en LCD 16×2 usando retroiluminación RGB como indicador de estado. | Se bloqueaba al caer Wi-Fi/MQTT | Bucle 100 % no bloqueante (`millis()`): el LCD RGB (`0x3E`) opera de forma autónoma sin cobertura de red. |
| **R3** | Reto 1 | Registro local de diagnóstico por consola serie. | Cumplido básico | Trazas estructuradas a `115200 baudios` con prefijos `[I2C]`, `[WIFI]`, `[SNTP]`, `[MQTT]`, `[QUEUE]` y `[TELEMETRIA]`. |
| **R4** | Reto 2 | Conexión Wi-Fi y publicación periódica por MQTT. | Buffer 256 B, ID fijo y sin cola | `setBufferSize(512)`, `Client ID` único por MAC (`grupo_03-<MAC>`), `LWT` y cola circular *Store-and-Forward* (`MAX_QUEUE = 64`). |
| **R5** | Reto 2 | Mensajes JSON estandarizados (`device_id`, `timestamp` ISO 8601 y 7 floats) en `iot/grupo_03/pfa/telemetry`. | Cumplido | Contrato exacto de 9 campos con sincronización SNTP (`hora.roa.es`, `CET-1CEST`) y redondeo coherente a `0.1`. |
| **R6** | Reto 2 | Persistencia en `TimescaleDB` / PostgreSQL desde el flujo de ingestión. | `INSERT` de 9 cols y sin hipertabla | Esquema `public.telemetries` con `PRIMARY KEY ("id", "timestamp")`, `create_hypertable` activo e `INSERT` de 11 columnas (`state` y `reason`). |
| **R7** | Reto 3 | Dashboard en Grafana con estado actual e histórico de variables. | Cumplido | Dashboards Operativo (15 paneles) y Analítico (11 paneles: Índice de Angström, ratio `IR/lx`, `XY Chart`, `Geomap`, `State Timeline`, `LIMIT 60`). |
| **R8** | Reto 4 | Estimador basado en reglas en Total.js FLOW con $\ge 3$ estados cualitativos. | Umbrales desalineados con ESP32 | Alineación exacta al 100 % entre `nodo_vigilancia_forestal_final.ino`, `regla_evaluador_estados_flow.js` y paneles de Grafana. |
| **R9** | Reto 5 | Notificación automática por Telegram ante transición o alerta relevante. | Placeholder estático de `CHAT_ID` | Vinculación dinámica mediante `/start` en `global.telegramChatIdGrupo03` sobre `@IoT_26_grupo_03_bot` sin placeholders ni emojis. |
| **R10** | Reto 5 | Política justificable anti-saturación (cambio de estado, cooldown, histéresis). | Sin histéresis en frontera | Histéresis asimétrica con banda muerta ($\Delta T = 1.5\,^\circ\text{C}$, $\Delta H = 4.0\%$) en transiciones descendentes + `COOLDOWN_MS = 60000`. |

---

## 2. Resumen de Deudas Técnicas Resueltas

1. **D1 — Desacoplamiento de red no bloqueante (`millis()`):** Eliminados todos los bucles `while (!connected) delay(...)` en `loop()`. La cadencia de muestreo (`5 s`), reconexión Wi-Fi (`10 s`) y reconexión MQTT (`5 s`) son independientes.
2. **D2 — Dimensionamiento MQTT y colisión de sesiones:** Ampliado el buffer interno de `PubSubClient` a `512 B` y derivado el `Client ID` desde la dirección MAC tras inicializar `WIFI_STA`.
3. **D3 & D4 — Unificación de umbrales e histéresis con banda muerta:** Aplicados márgenes $\Delta T = 1.5\,^\circ\text{C}$ y $\Delta H = 4.0\%$ tanto en el riesgo combinado de incendio ($T \ge 32\,^\circ\text{C} \land H \le 30\%$) como en los límites individuales de temperatura y humedad, suprimiendo el rebote de alertas en frontera.
4. **D5 — Integridad eléctrica del bus I2C:** Incorporada comprobación de `ACK` I2C en `0x76` y `0x53`, validación de retorno en `BME680` y descarte de `NaN` o lecturas saturadas (`0xFFFF`).
5. **D6 — Tolerancia a cortes de red (*Store-and-Forward*):** Integrado anillo FIFO en SRAM de `64` tramas (`384 B` por trama, `24 KB` totales) con vaciado por lotes (`DRAIN_BATCH_MAX = 8`) al recuperar enlace MQTT.
6. **D7 — Higiene de credenciales y hoja de ruta TLS:** Credenciales segregadas en `secrets.example.h` (excluyendo `secrets.h` real), `chat_id` dinámico en memoria volátil y especificación de migración a `MQTTS` (`:8883` con `WiFiClientSecure` y certificado X.509).
7. **D8 — Viabilidad energética en monte (*Deep-Sleep*):** Documentado en el dosier y en el póster el modelo cuantitativo de operación ciclada cada `10 min` ($3\text{ s}$ activo a $355\text{ mA}$, $597\text{ s}$ en *Deep-Sleep* a $7\,\mu\text{A}$), elevando la autonomía con batería de $2500\text{ mAh}$ desde $17.2\text{ h}$ hasta **$58.5\text{ días}$** (y operación perpetua con panel solar de $6\text{ V} / 1\text{ W}$).
8. **D9 — Compatibilidad nativa con hipertablas TimescaleDB:** Clave primaria compuesta `PRIMARY KEY ("id", "timestamp")`, ejecución activa de `create_hypertable('public.telemetries', 'timestamp', if_not_exists => TRUE)` e inserción íntegra de las 11 columnas de datos.
