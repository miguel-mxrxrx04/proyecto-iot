# Guion de Presentación, Vídeo Demostración y Defensa Oral — Grupo 03 (`grupo_03`)

Documento operativo para estructurar la defensa presencial (8–10 minutos) y la grabación de la evidencia audiovisual (`IoT_Video_PFA_G03`), manteniendo trazabilidad directa con el código desplegado y el dosier técnico (`IoT_Dosier_PFA_G03.pdf`).

---

## 1. Preparación Previa (5 Minutos Antes de Grabar o Exponer)

1. **Hardware e interfaz serie:** Conectar el `ESP32-S3-DevKitC-1-N32R16V` con los tres periféricos Grove en el bus I2C (`SDA = GPIO 8`, `SCL = GPIO 9`: `BME680` en `0x76`, `Si115X` en `0x53`, `LCD RGB 16x2` en `0x3E/0x62`). Abrir Monitor Serie a `115200 baudios` (`USB CDC On Boot: Enabled`).
2. **Total.js FLOW:** Verificar que el flujo `[IoT] GM 03` está **activo (no pausado)** con la bifurcación hacia `SQL query` (9 campos) y hacia el nodo `Code` evaluador conectado a `Telegram Sender`.
3. **Telegram:** Comprobar respuesta bajo demanda enviando `/history` al bot del grupo.
4. **DbGate y Grafana:** Dejar abierta una pestaña con `public.telemetries` (`iot_gm03`) y otra con el cuadro analítico de 15 paneles en Grafana (`Europe/Madrid`, refresco `5s`).
5. **Cierre responsable tras la sesión:** Al concluir la defensa o grabación, **pausar el flujo** en Total.js FLOW conforme a las normas de uso del servidor compartido (`H03`).

---

## 2. Escaleta Cronometrada de Exposición y Demostración (9 Minutos)

| Tramo | Bloque | Qué Mostrar en Pantalla / Cámara | Qué Explicar con Precisión Técnica |
| :--- | :--- | :--- | :--- |
| **00:00 – 01:00** | **1. Contexto y arquitectura** | Esquema `IoT_Imagen_PFA_G03.png` (`fig_arquitectura_4capas`). | Motivación del sistema (severidad de campañas 2022–2026 e inspiración en el índice IPIF de AEMET) y recorrido de la información por las 4 capas desacopladas del nodo `grupo_03`. |
| **01:00 – 02:45** | **2. Nodo Edge e interfaz local (`R1`–`R3`)** | Cámara apuntando a la placa + LCD RGB en verde y ventana del Monitor Serie a `115200 bps`. | Bus I2C compartido sobre `GPIO 8/9` (`0x76`, `0x53`, `0x3E/0x62`), muestreo a `2000 ms` con `millis()`, formateo `snprintf` a 16 columnas sin parpadeo, hora ISO 8601 por SNTP (`hora.roa.es`) y credenciales aisladas en `secrets.h`. |
| **02:45 – 04:30** | **3. Transporte MQTT, Flow y SQL (`R4`–`R6`, `R8`)** | Nodo `Print` en Flow + hipertabla `public.telemetries` (`iot_gm03`) + prueba en `.../test`. | Mostrar llegada del JSON de 9 campos a `iot/grupo_03/pfa/telemetry`, recepción bidireccional en `.../test` y escritura de las 9 propiedades en hipertabla con `PRIMARY KEY ("id", "timestamp")`. |
| **04:30 – 06:15** | **4. Analítica en Grafana (`R7`)** | Cuadro de mando analítico de 15 paneles (`Grafana v13.2.1`). | Destacar reconstrucción de estado mediante `COALESCE(state, CASE ...)`, `Gauge`, minigráficos `LIMIT 100`, `State Timeline`, correlación doble eje $T/H$ y tabla `LIMIT 25` con filtro `device_id = 'grupo_03'` y macros `$__timeFrom()/$__timeTo()`. |
| **06:15 – 07:45** | **5. Transición en vivo y Telegram (`R9`, `R10`)** | Forzar umbral en `BME680` (`T > 30 / 38 °C`) o `Si115X` (`Vis > 1000 / 2000 lx`, `IR > 900 / 12500`). | Verificar cambio simultáneo del LCD a amarillo/rojo, llegada de un único aviso en Telegram gracias a banda muerta ($\Delta T = 1.0\,^\circ\text{C}$, $\Delta H = 3.0\%$) más firma `nivel|clavesAlerta`, y consulta `/history`. |
| **07:45 – 09:00** | **6. Despliegue en monte: IP65, seguridad y energía** | Esquema `fig_encapsulado_ip65` y póster A3 `IoT_Poster_PFA_G03.png`. | Paso de banco a campo: carcasa `ASA/ABS IP65` con chimenea pasiva inferior para el `BME680` y ventana UV para el `Si115X`, migración a `MQTTS :8883` (`TLS 1.3`) y salto de autonomía con celda `18650` (`2500 mAh`) de `24,0 h` en continuo (`104 mA`) a **`58,5 días`** en *Deep-Sleep* cada `10 min` (`1,782 mA`). |

---

## 3. Argumentario de Decisiones Críticas de Diseño

1. **Elección de I2C frente a SPI o UART (`T2.1`):** Permite gobernar dos sensores y un actuador alfanumérico/RGB consumiendo solo dos pines (`GPIO 8` y `GPIO 9`) mediante direccionamiento de 7 bits sin colisiones (`0x76`, `0x53`, `0x3E/0x62`) y con confirmación eléctrica `ACK` en cada byte, frente a las $3 + N = 6$ líneas que exigiría SPI.
2. **Planificación no bloqueante con `millis()` y MQTT bidireccional:** Sustituir `delay(2000)` en `loop()` por `millis()` (`REFRESH_PERIOD = 2000 ms`) permite mantener activa la sesión con `mqttClient.loop()` y atender sin latencia mensajes entrantes en `iot/grupo_03/pfa/test`.
3. **Sincronización SNTP oficial (`hora.roa.es`) y formato ISO 8601:** La regla POSIX `CET-1CEST,M3.5.0,M10.5.0/3` y el recorte de offset en `getIsoTime()` generan marcas `+01/+02` compatibles directamente con `TIMESTAMPTZ` en `TimescaleDB`.
4. **Formateo LCD de ancho fijo con `snprintf` y aislamiento en `secrets.h`:** Los vectores estáticos `char[17]` a 16 columnas evitan `lcd.clear()` por ciclo (cero parpadeo y cero fragmentación de `heap`), mientras `#include "secrets.h"` (`secrets.example.h`) impide exponer credenciales en el repositorio.
5. **Fallback `COALESCE` en Grafana e histéresis con firma en Flow:** `COALESCE(state, CASE ...)` desacopla el `INSERT` de 9 campos respecto a los 15 paneles analíticos (`device_id = 'grupo_03'`, `$__timeFrom()/$__timeTo()`), y la banda muerta ($\Delta T = 1.0\,^\circ\text{C}$, $\Delta H = 3.0\%$) unida a la firma `nivel|clavesAlerta` elimina tormentas de mensajes en Telegram.
6. **Clave compuesta en TimescaleDB:** `PRIMARY KEY ("id", "timestamp")` habilita `create_hypertable` para particionar por *chunks* temporales.

---

## 4. Banco de Preguntas del Tribunal (Q&A Preparado)

### P1. ¿Por qué habéis usado `millis()` y `snprintf` en lugar de `delay(2000)` y `lcd.clear()`?
- **Respuesta:** Un `delay(2000)` congela la pila de red e impide que `mqttClient.loop()` procese *keep-alives* o mensajes entrantes en `iot/grupo_03/pfa/test`. A su vez, rellenar `char[17]` a 16 columnas con `snprintf` sobrescribe la línea completa en `< 8 ms` sin el parpadeo óptico de `lcd.clear()` ni reservas dinámicas en memoria.

### P2. ¿Cómo evitáis que el ruido térmico alrededor de 30,0 °C o 38,0 °C sature Telegram con alertas repetidas?
- **Respuesta:** Combinamos en `Total.js FLOW` una banda muerta asimétrica ($\Delta T = 1.0\,^\circ\text{C}$, $\Delta H = 3.0\%$, de modo que tras entrar en `AMARILLA` a `30,0 °C` no retorna a `VERDE` hasta bajar de `29,0 °C`) con una firma textual `nivelActual + "|" + clavesAlerta`, enviando mensaje únicamente cuando cambia el nivel o el subconjunto de variables fuera de rango.

### P3. ¿Por qué habéis definido `PRIMARY KEY ("id", "timestamp")` en SQL y `COALESCE` en Grafana?
- **Respuesta:** `TimescaleDB` exige que toda clave primaria incluya la columna de particionado temporal (`timestamp`) para validar unicidad localmente por *chunk*. En lectura, `COALESCE(state, CASE ...)` evalúa los mismos 10 umbrales del firmware sobre las 9 columnas insertadas directamente desde MQTT, asegurando consistencia del 100 % en los 15 paneles y en el comando `/history`.

### P4. Estáis publicando por el puerto `1883` sin cifrar. ¿Cómo se protege en despliegue exterior?
- **Respuesta:** En red abierta se migra `WiFiClient` a `WiFiClientSecure` contra el puerto `8883` (`MQTTS` sobre `TLS 1.3`) aprovechando el acelerador criptográfico hardware del `ESP32-S3`, verificando el certificado X.509 de la CA del broker (`setCACert()`) y restringiendo por `ACL` la escritura al tópico del nodo.

### P5. Con muestreo cada 2 segundos y Wi-Fi activo, ¿cómo pasáis de laboratorio a autonomía real en monte?
- **Respuesta:** En banco continuo el nodo consume `104 mA` sin luz LCD (`24,0 h` con celda `Li-Ion 18650` de `2500 mAh`) y `145 mA` con LCD encendido (`17,2 h`). En monte, alojado en carcasa `ASA/ABS IP65` con chimenea pasiva aislada para el `BME680`, el `ESP32-S3` pasa a ciclos de `10 min` (`600 s`): `3 s` activos a pico RF (`355 mA`) y `597 s` en *Deep-Sleep* a `7 µA` (`0,007 mA`), bajando la corriente media a `1,782 mA` (`42,8 mAh/día`) y alcanzando **`58,5 días`** (extensibles indefinidamente con panel solar de `6 V / 1 W`).
