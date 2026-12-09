# Guion de Presentación, Vídeo Demostración y Defensa Oral — Grupo 03 (`grupo_03`)

Documento operativo para estructurar la defensa presencial (8–10 minutos) y la grabación de la evidencia audiovisual (`IoT_Video_PFA_G03`), manteniendo trazabilidad directa con el código desplegado y el dosier técnico (`IoT_Dosier_PFA_G03.pdf`).

---

## 1. Preparación Previa (5 Minutos Antes de Grabar o Exponer)

1. **Hardware e interfaz serie:** Conectar el `ESP32-S3-DevKitC-1-N32R16V` con los tres periféricos Grove en el bus I2C (`SDA = GPIO 8`, `SCL = GPIO 9`: `BME680` en `0x76`, `Si115X` en `0x53`, `LCD RGB 16x2` en `0x3E/0x62`). Abrir Monitor Serie a `115200 baudios` (`USB CDC On Boot: Enabled`).
2. **Total.js FLOW:** Verificar que el flujo `[IoT] GM 03` está **activo (no pausado)** y con las tres salidas del nodo `Code` conectadas (`SQL query`, `MQTT Publisher` y `Telegram: Send`).
3. **Telegram:** Enviar `/start` desde el móvil u ordenador de demostración a `@IoT_26_grupo_03_bot` y comprobar el mensaje de confirmación `[GRUPO 03] Bot de vigilancia ambiental vinculado. Alertas activas.`
4. **DbGate y Grafana:** Dejar abierta una pestaña con `public.telemetries` en DbGate y otra con los cuadros de mando Operativo y Analítico en `grafana.iot.etsisi.upm.es` (rango `Last 15 minutes`, refresco `5s`, zona `Europe/Madrid`).
5. **Cierre responsable tras la sesión:** Al concluir la defensa o grabación, **pausar el flujo** en Total.js FLOW conforme a las normas de uso del servidor compartido (`H03`).

---

## 2. Escaleta Cronometrada de Exposición y Demostración (9 Minutos)

| Tramo | Bloque | Qué Mostrar en Pantalla / Cámara | Qué Explicar con Precisión Técnica |
| :--- | :--- | :--- | :--- |
| **00:00 – 01:00** | **1. Contexto y arquitectura** | Esquema `IoT_Imagen_PFA_G03.png` (`fig_arquitectura_4capas`). | Motivación del sistema (severidad de campañas 2022–2026 e inspiración en el índice IPIF de AEMET) y recorrido de la información por las 4 capas desacopladas del nodo `grupo_03`. |
| **01:00 – 02:45** | **2. Nodo Edge e interfaz local (`R1`–`R3`)** | Cámara apuntando a la placa + LCD RGB en verde y ventana del Monitor Serie a `115200 bps`. | Bus I2C compartido sobre `GPIO 8/9` (`0x76`, `0x53`, `0x3E`). Mostrar traza `[I2C] SDA=8 SCL=9 | 0x76=OK | 0x53=OK` y hora ISO 8601 sincronizada por SNTP (`hora.roa.es`). Desconectar un cable Grove un instante o cortar el punto Wi-Fi para enseñar que el LCD no se congela (`millis()` no bloqueante) y detecta fallos físicos del bus. |
| **02:45 – 04:30** | **3. Transporte MQTT, Flow y SQL (`R4`–`R6`, `R8`)** | Cliente Web MQTT (`WSS :443`) o nodo `Print` en Flow + tabla `public.telemetries` en DbGate. | Mostrar llegada del JSON de 9 campos a `iot/grupo_03/pfa/telemetry` (`setBufferSize(512)` y `Client ID` único por MAC). Enseñar en DbGate las filas recién insertadas con las **11 columnas de datos** (`atmospheric_pressure`, `state` y `reason` incluidos) sobre hipertabla con `PRIMARY KEY ("id", "timestamp")`. |
| **04:30 – 06:15** | **4. Analítica en Grafana (`R7`)** | Dashboard Operativo (15 paneles) y Dashboard Analítico (11 paneles). | Destacar coherencia cromática de los `Gauge`, el mapa `Geomap` (`40.416775, -3.703790`), el **Índice de Riesgo de Angström** ($I < 2.0$ = peligro extremo), el ratio `IR/lx`, la correlación `XY Chart` y el `State Timeline`, todo acotado con `$__timeFilter(timestamp)` y `LIMIT 60` reordenado en ascendente. |
| **06:15 – 07:45** | **5. Transición en vivo y Telegram (`R9`, `R10`)** | Forzar umbral en el sensor (aire cálido sobre `BME680` o foco sobre `Si115X`) mostrando a la vez LCD RGB, Telegram y `State Timeline`. | Verificar cambio simultáneo del LCD a ámbar/rojo, publicación de evento en `iot/grupo_03/pfa/event` y llegada de **un único aviso** en `@IoT_26_grupo_03_bot`. Subrayar que si la lectura oscila en la frontera no se genera tormenta de mensajes gracias a la banda muerta ($\Delta T = 1.5\,^\circ\text{C}$, $\Delta H = 4.0\%$) más `COOLDOWN_MS = 60000`. |
| **07:45 – 09:00** | **6. Despliegue en monte: seguridad y energía (`T5`)** | Gráfica `fig_comparativa_energetica.png` o bloque 5 del póster `IoT_Poster_PFA_G03.png`. | Diferenciar prototipo de laboratorio y paso a producción: migración de `TCP 1883` a `MQTTS :8883` con certificado X.509 (`WiFiClientSecure`), y salto de autonomía con batería de `2500 mAh` desde `< 24 h` en modo continuo (`110–145 mA`) hasta **`58,5 días`** con *Deep-Sleep* (`7 µA` cada `10 min`, `1,782 mA` medios). |

---

## 3. Argumentario de Decisiones Críticas de Diseño

1. **Elección de I2C frente a SPI o UART (`T2.1`):** Permite gobernar dos sensores y un actuador alfanumérico/RGB consumiendo solo dos pines (`GPIO 8` y `GPIO 9`) mediante direccionamiento de 7 bits sin colisiones (`0x76`, `0x53`, `0x3E/0x62`) y con confirmación eléctrica `ACK` en cada byte, frente a las $3 + N = 6$ líneas que exigiría SPI.
2. **Planificación cooperativa no bloqueante (`T03`):** Sustituir `while (!connected) delay(2000)` por tres temporizadores independientes con `millis()` garantiza que una caída de red jamás detenga el muestreo local ni congele la pantalla LCD RGB (**R2**).
3. **Ampliación `setBufferSize(512)` e identidad por MAC (`H03`):** `PubSubClient` limita el paquete por defecto a `256 B`; nuestro JSON de 9 campos ($\approx 235\text{ B}$) más los `26 B` del tópico rebasa ese límite y haría que `publish()` devolviera `false` sin error de compilación. Derivar el `Client ID` desde `WiFi.macAddress()` evita expulsiones mutuas en el broker.
4. **Cola circular *Store-and-Forward* con validación de reloj SNTP (`T03`, `H04`):** El anillo en SRAM (`MAX_QUEUE = 64`, `24 KB`) retiene muestras en orden FIFO durante microcortes Wi-Fi, pero solo encola tramas para `TimescaleDB` cuando el reloj NTP ya es válido (`año >= 2026`), evitando insertar marcas `1970-01-01` tras un arranque sin cobertura.
5. **Simetría matemática Edge/Backend e histéresis asimétrica (`H06`):** Redondear a `0.1` antes de evaluar y compartir idénticos umbrales con banda muerta ($\Delta T = 1.5\,^\circ\text{C}$, $\Delta H = 4.0\%$) asegura que el color del LCD local coincida siempre con el estado persistido en SQL y notificado en Telegram.
6. **Clave compuesta en TimescaleDB (`H04`):** `PRIMARY KEY ("id", "timestamp")` es un requisito estructural de `create_hypertable` para garantizar unicidad entre *chunks* temporales.

---

## 4. Banco de Preguntas Difíciles del Tribunal (Q&A Preparado)

### P1. ¿Qué ocurre exactamente en vuestro nodo si se apaga el router Wi-Fi o se cae el broker MQTT a mitad de la demostración?
- **Respuesta:** El nodo sigue midiendo cada `5 s` y actualizando el texto y el color RGB del LCD sin ningún retardo porque la reconexión Wi-Fi (`cada 10 s`) y MQTT (`cada 5 s`) están desacopladas con `millis()` sin usar `delay()`. Paralelamente, si el broker dejó de recibir *keep-alive*, publica automáticamente nuestro mensaje *Last Will* (`"state":"OFFLINE"`) en `iot/grupo_03/pfa/event`. Mientras dura el corte, el `ESP32-S3` guarda hasta `64` tramas con su hora real en la cola circular de RAM y, al volver la red, las drena en lotes de `8` por ciclo respetando orden cronológico FIFO.

### P2. Si ya tenéis un `COOLDOWN_MS` de 60 segundos, ¿por qué habéis añadido también histéresis? ¿No bastaba con el cooldown?
- **Respuesta:** No basta cuando la variable oscila alrededor de la frontera. La condición de envío envía alerta ante **cambio de estado o fin de cooldown** (`haCambiado || pasoCooldown`) para no retrasar 60 segundos una emergencia nueva. Sin histéresis, si la temperatura fluctúa por ruido térmico `29,9 -> 30,1 -> 29,9 -> 30,1 °C` cada `5 s`, el sistema alterna `NORMAL <-> PRECAUCION` en cada muestra; `haCambiado` vale `true` siempre y puentea el cooldown. Con la banda muerta de `1,5 °C`, una vez entra en `PRECAUCION` a `30,0 °C` no vuelve a `NORMAL` hasta bajar de `28,5 °C`, anulando el rebote.

### P3. ¿Qué pasa si en el monte se afloja o se desconecta el cable Grove de uno de los sensores?
- **Respuesta:** Si no se valida el bus, al soltarse el sensor solar `Si115X` la línea `SDA` queda a nivel alto por las resistencias *pull-up* y las lecturas de 16 bits devuelven `0xFFFF` (`65535`), lo que dispararía una falsa `ALERTA` crítica de radiación infrarroja y visible; y un fallo del `BME680` podría entregar `0.0` o `NaN` (falsa alerta de helada). Nuestro firmware comprueba primero el `ACK` eléctrico con `Wire.endTransmission() == 0` en `0x76` y `0x53`, verifica el código de retorno de `read_sensor_data()` y filtra `NaN` y `0xFFFF`. Si falla, pone el LCD en azul (`ERROR SENSOR I2C`) y bloquea la publicación de datos corruptos.

### P4. ¿Por qué habéis definido `PRIMARY KEY ("id", "timestamp")` en SQL en lugar de `PRIMARY KEY ("id")`? ¿Y cómo evitaríais filas duplicadas si se reenvía un paquete?
- **Respuesta:** En `TimescaleDB`, una hipertabla divide los datos físicamente en particiones temporales llamadas *chunks*. El motor no permite índices únicos globales que no contengan la clave de particionado porque tendría que bloquear y recorrer todos los *chunks* históricos en cada `INSERT`; incluir `"timestamp"` en la clave primaria permite validar unicidad localmente dentro del *chunk* activo. Para garantizar idempotencia estricta ante reintentos `QoS 1`, en producción se añade un índice `UNIQUE ("device_id", "timestamp")` y cláusula `ON CONFLICT DO NOTHING`.

### P5. Estáis enviando por el puerto `1883` sin cifrar. ¿Qué riesgo real tiene eso en vigilancia de incendios y cómo se corrige sin cambiar de microcontrolador?
- **Respuesta:** Sobre `TCP 1883` en texto plano cualquiera con acceso a la red podría capturar tráfico o inyectar un JSON falso en `iot/grupo_03/pfa/telemetry` con `T = 42 °C` y `H = 15 %`, provocando una falsa alarma operativa. El propio `ESP32-S3` incorpora aceleración criptográfica hardware para AES y SHA/RSA, por lo que en producción basta cambiar `WiFiClient` por `WiFiClientSecure` contra el puerto `8883` (`MQTTS` sobre `TLS 1.3`), fijar el certificado X.509 de la CA del broker con `setCACert()`, autenticar cada nodo con credenciales propias o `mTLS` y aplicar listas `ACL` en el broker para que cada dispositivo solo publique en su tópico.

### P6. Con envío cada 5 segundos y Wi-Fi activo, ¿cuánto duraría este nodo con una batería en el monte y cómo justificáis los 58,5 días?
- **Respuesta:** En el modo continuo de laboratorio el conjunto consume entre `110 mA` (sin retroiluminación LCD) y `145 mA` (con LCD activo), con picos de `355 mA` al transmitir por Wi-Fi; una batería Li-Ion de `2500 mAh` dura entre `17,2` y `22,7 horas`. En el monte la temperatura no cambia bruscamente cada 5 segundos: pasando a ciclos de `10 minutos` (`600 s`) donde el `ESP32-S3` despierta `3 s` a `355 mA`, mide, publica y duerme `597 s` en *Deep-Sleep* a `7 µA` (`0,007 mA`) con el LCD apagado, la corriente media cae a `(355*3 + 0,007*597) / 600 = 1,782 mA`. Dividiendo `2500 mAh / 1,782 mA` obtenemos `1403 horas` (`58,5 días`), y como solo gasta `42,8 mAh/día`, un pequeño panel solar de `6 V / 1 W` recarga el consumo diario en menos de `25 minutos` de sol.
