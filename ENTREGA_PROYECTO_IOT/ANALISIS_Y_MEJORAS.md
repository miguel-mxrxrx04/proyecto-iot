# Auditoría Metodológica, Diagnóstico Técnico y Plan de Mejoras

> **Proyecto:** Vigilancia Ambiental Forestal — **Grupo 03** (`grupo_03`)  
> **Fuentes auditadas:** Código y configuraciones extraídas de `IoT/chat.txt` (01/10/2026 – 04/12/2026), contrastadas frente al enunciado oficial (`Memoria_Proyecto_IoT_26_27_1.pdf.pdf`) y la base teórica de la asignatura (`T2.1`, `T02.2`, `T03`, `H03`–`H06`, `T5`).

---

## 1. Matriz de Trazabilidad y Cumplimiento de Requisitos (`R1`–`R10`)

| Req. | Reto | Descripción Oficial (`Memoria PFA`, pág. 6) | Evidencia en el Desarrollo del Grupo (Chat) | Estado Original | Mejora Aplicada en `ENTREGA_PROYECTO_IOT` |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **R1** | Reto 1 | Adquisición periódica I2C de `BME680` y `Sunlight Sensor v2.0` (`Si115X`). | `MSG #69`, `#72`, `#99` (`Wire.begin(8, 9)`, `seeed_bme680.h` en `0x76`, `Si115X.h` en `0x53`). | **Cumplido** *(sin control de fallos I2C)* | Añadida validación de retorno I2C y descarte de `NaN` en Fase 06. |
| **R2** | Reto 1 | Interfaz local en LCD 16×2 usando retroiluminación RGB como indicador de estado. | `MSG #72`, `#99` (Verde = Normal, Amarillo = Aviso, Rojo = Extremo con `snprintf`). | **Cumplido parcialmente** *(se bloquea si cae Wi-Fi/MQTT)* | Desacoplada la reconexión de red para que el LCD opere siempre 100% offline. |
| **R3** | Reto 1 | Registro local de diagnóstico por consola serie. | `MSG #72`, `#99`, `#100` (`Serial.begin(115200)` con impresión del JSON y estado de red). | **Cumplido** | Estandarizados prefijos de log (`[I2C]`, `[WIFI]`, `[MQTT]`, `[TELEMETRIA]`). |
| **R4** | Reto 2 | Conexión Wi-Fi y publicación periódica por MQTT. | `MSG #91`, `#99` (`WiFi.h`, `PubSubClient.h` hacia `mqtt.iot.etsisi.upm.es:1883`). | **Cumplido con deuda técnica** *(buffer 256 B y reconexión bloqueante)* | Ampliado `setBufferSize(512)`, `Client ID` único por MAC y `LWT`. |
| **R5** | Reto 2 | Mensajes JSON estandarizados (`device_id`, `timestamp` ISO 8601 y 7 floats) en `iot/<grupo>/pfa/telemetry`. | `MSG #88`, `#99` (9 campos exactos con SNTP `hora.roa.es` y `atmosphericPressure` en *camelCase*). | **Cumplido** | Verificado contrato exacto y comprobación de retorno `bool` de `publish()`. |
| **R6** | Reto 2 | Persistencia en `TimescaleDB` / PostgreSQL desde el flujo de ingestión. | `MSG #146` (`CREATE TABLE public.telemetries`) y `MSG #141` (`INSERT` en Flow). | **Cumplido parcialmente** *(`INSERT` sin `state`/`reason` y tabla sin `create_hypertable`)* | Unificado `INSERT` con las 11 columnas y añadido DDL preparado para hipertabla. |
| **R7** | Reto 3 | Dashboard en Grafana con estado actual e histórico de variables. | `MSG #168` (15 paneles operativos) y `MSG #169` (11 paneles analíticos con índice Angström, Geomap, XY y State Timeline, `LIMIT 60`). | **Cumplido (Sobresaliente)** | Exportados ambos JSON válidos y recopiladas las consultas SQL limpias. |
| **R8** | Reto 4 | Estimador basado en reglas en Total.js FLOW con $\ge 3$ estados cualitativos. | `MSG #176` (`NORMAL`, `PRECAUCION`, `ALERTA` con reglas simples + riesgo combinado `T>=32 && H<=30`). | **Cumplido** *(umbrales desalineados con el ESP32)* | Alineados umbrales entre ESP32 (Fase 06) y Flow (Fase 03). |
| **R9** | Reto 5 | Notificación automática por Telegram ante transición o alerta relevante. | `MSG #175`, `#176`, `#179` (Bot `@IoT_26_grupo_03_bot`, comando `/start` y envío formateado). | **Cumplido** *(`CHAT_ID` hardcodeado como placeholder en `#176`)* | Enlazado `global.telegramChatIdGrupo03` capturado por `/start` con el emisor. |
| **R10** | Reto 5 | Política justificable anti-saturación (cambio de estado, cooldown, histéresis). | `MSG #176` (cambio de estado + `COOLDOWN_MS = 60000`). | **Cumplido parcialmente** *(vulnerable a rebote en frontera sin histéresis)* | Documentado parche de histéresis con banda muerta en la Sección 3.3. |

---

## 2. Diagnóstico Técnico: Fallos Reales, Cuellos de Botella y Deuda Técnica

El análisis forense del código real compartido en `IoT/chat.txt` revela **9 vulnerabilidades o deudas técnicas concretas** que conviene documentar con transparencia en la memoria del proyecto (la rúbrica de `Memoria PFA`, pág. 10, evalúa explícitamente la *"capacidad para justificar decisiones de diseño y reconocer limitaciones"*):

### D1. Reconexión bloqueante y pérdida de monitorización local (`MSG #99`, líneas 1121 y 1165)
- **Problema:** `reconnectMqtt()` ejecuta un bucle infinito `while (!mqttClient.connected()) { ... delay(2000); }` sin comprobar siquiera `WiFi.status()`. Si se cae el router Wi-Fi o el broker `mqtt.iot.etsisi.upm.es`, el `ESP32-S3` queda atrapado indefinidamente en `reconnectMqtt()`: **deja de leer los sensores y la pantalla LCD RGB queda congelada** con una lectura obsoleta, incumpliendo el requisito **R2** (*informar localmente de forma autónoma*).
- **Base teórica (`T02.2` / `T03`):** En sistemas embebidos en tiempo real, las tareas críticas locales (sensado e interfaz) deben desacoplarse de la disponibilidad de la red mediante temporizadores no bloqueantes (`millis()`).

### D2. Límite oculto de `256 Bytes` en `PubSubClient` y `Client ID` estático (`MSG #99`)
- **Problema:** `PubSubClient` fija `MQTT_MAX_PACKET_SIZE = 256` por defecto. El JSON de 9 campos del proyecto ocupa entre **220 y 250 Bytes**; al sumar los 26 Bytes del topic `iot/grupo_03/pfa/telemetry` y la cabecera MQTT, **el paquete rebasa 256 Bytes** en cuanto las lecturas tienen varios dígitos, provocando fallos silenciosos (`publish()` retorna `false` sin error de compilación). Además, usar `GROUP_NAME` (`"grupo_03"`) como `Client ID` fijo causa desconexiones mutuas (*flapping*) si un compañero prueba otro nodo o simulador a la vez.

### D3. Incoherencia de umbrales entre el nodo Edge (ESP32) y el servidor (Total.js FLOW)
- **Problema:** Comparando `MSG #99` (ESP32) y `MSG #176` (Flow):
  - **Presión extrema:** `< 950 / > 1050 hPa` en ESP32 vs `< 500 / > 1500 hPa` en Flow.
  - **Radiación IR extrema:** `> 1800` en ESP32 vs `> 12500` en Flow.
  - **Gas VOC:** El ESP32 evalúa `gas < 50000` para poner el LCD en rojo, pero **no incluye `gas` en el JSON enviado a MQTT**, por lo que Flow y Grafana nunca se enteran de una alarma de gas VOC.

### D4. Tormenta de alertas por ausencia de histéresis en `MSG #176`
- **Problema:** La condición de disparo en Flow es `if (esAmarilloORojo && (haCambiado || pasoCooldown))`. Si la temperatura oscila por ruido térmico alrededor del umbral de $30.0\,^\circ\text{C}$ (p. ej. $29.9 \to 30.1 \to 29.9 \to 30.1\,^\circ\text{C}$ cada 2 s), `haCambiado` vale `true` en cada transición `NORMAL` $\to$ `PRECAUCION`, **anulando por completo el efecto de `COOLDOWN_MS = 60000`** y bombardeando al operador por Telegram.

### D5. Ausencia de validación de bus I2C (`MSG #99`)
- **Problema:** Se llama a `bme680.read_sensor_data()` sin verificar su código de retorno ni comprobar `isnan(...)`. Si un cable Grove se desconecta en campo, las variables pueden quedar en `0.0` (`temp < 5.0`, `pres < 950.0`), disparando falsas alarmas críticas de helada y baja presión.

### D6. Pérdida de histórico ante microcortes de conectividad (`H04`, pág. 4)
- **Problema:** Si se pierde cobertura durante 15 minutos en un entorno forestal, todas las lecturas generadas en ese lapso se descartan al no existir una cola temporal (*Store-and-Forward* en RAM/PSRAM o `SQLite`/LittleFS en borde).

### D7. Exposición de credenciales y transporte MQTT sin cifrado (`T5`)
- **Problema:** El código del chat contenía credenciales Wi-Fi reales hardcodeadas (`"SBC"` / `"SBCwifi$"`) y transmite telemetría en texto plano sobre TCP puerto `1883` sin autenticación de cliente ni TLS (`8883`), exponiendo el nodo a suplantación de identidad (*spoofing*) e inyección de falsas alarmas de incendio.

### D8. Consumo energético inviable con batería en entorno forestal (`T02.2` + `T5`)
- **Problema:** Enviar cada `2 s` (`REFRESH_PERIOD = 2000`) manteniendo la radio Wi-Fi encendida permanentemente ($\approx 110\text{--}355\,\text{mA}$) agota una batería Li-Ion de $2500\,\text{mAh}$ en **menos de 24 horas**.

### D9. Desajuste parcial en persistencia PostgreSQL/TimescaleDB (`MSG #141` y `#146`)
- **Problema:** El `INSERT` de `MSG #141` solo inserta 9 columnas (omitiendo `state` y `reason` que sí existen en el `CREATE TABLE` de `MSG #146` y que Grafana consulta en el panel `Historial de Estados Cualitativos`). Además, `CREATE TABLE` usa `PRIMARY KEY ("id")` sin incluir `"timestamp"`, lo que impide convertir la tabla en una *hypertable* nativa de TimescaleDB (`create_hypertable`).

---

## 3. Plan de Mejoras Priorizado (Impacto vs. Esfuerzo)

| Prioridad | Mejora Propuesta | Impacto | Esfuerzo | Métrica Esperada de Mejora |
| :--- | :--- | :---: | :---: | :--- |
| **P0 (Crítica)** | **M1.** Máquina de estados y reconexión Wi-Fi/MQTT no bloqueante + `setBufferSize(512)` | Muy Alto | Bajo | **100% disponibilidad local** del LCD offline; **0% paquetes JSON truncados**. |
| **P0 (Crítica)** | **M2.** Histéresis con banda muerta en Total.js Flow + unificación de umbrales | Muy Alto | Bajo | Reducción **>90% de falsas alertas** por rebote en frontera de umbral. |
| **P1 (Alta)** | **M3.** Buffer circular offline (*Store-and-Forward* en RAM/PSRAM) | Alto | Medio | **0% pérdida de telemetría** en cortes de red de hasta 30–60 minutos. |
| **P1 (Alta)** | **M4.** Seguridad: aislamiento de credenciales (`secrets.h`) y MQTT sobre TLS (`8883`) | Alto | Medio | Eliminación de credenciales en código y **cifrado extremo a extremo** (confidencialidad + integridad). |
| **P2 (Estratégica)** | **M5.** Ciclo de *Deep-Sleep* ($7\,\mu\text{A}$) + *Energy Harvesting* solar (`T02.2` / `T5`) | Muy Alto | Medio | Aumento de autonomía de **<1 día a >58 días** con batería de $2500\,\text{mAh}$ (envío cada 10 min). |

### 3.1 Parche M1: Máquina de Estados y Reconexión No Bloqueante (ya integrada en Fase 06)
*Justificación (`T02.2` / `T03`):* Separar la cadencia de sensado (`TELEMETRY_PERIOD_MS`) de los reintentos de Wi-Fi (`WIFI_RETRY_MS`) y MQTT (`MQTT_RETRY_MS`) usando `millis()` garantiza que el LCD y las alertas locales nunca queden congeladas ante cortes de red. *(Ver implementación completa en `codigo/06_firmware_final_integrado/nodo_vigilancia_forestal_final.ino`)*.

### 3.2 Parche M2: Histéresis con Banda Muerta en Total.js FLOW (`R10`)
*Justificación (`H06` + Teoría de Control):* Para salir de `ALERTA` o `PRECAUCION` hacia un nivel inferior, la magnitud debe retroceder un margen de histéresis ($\Delta T = 1.5\,^\circ\text{C}$, $\Delta H = 4\%$), evitando el *flapping* en frontera:

```javascript
// Añadir dentro del evaluador de Total.js FLOW (regla_evaluador_estados_flow.js)
const prev = (global.alertaGrupo03 && global.alertaGrupo03.ultimoEstado) || 'NORMAL';
const HYST_T = 1.5; // Banda muerta de temperatura (°C)
const HYST_H = 4.0; // Banda muerta de humedad (%)

// Umbrales efectivos con histéresis: cuesta más BAJAR de estado que SUBIR
const tAlerta = (prev === 'ALERTA') ? (32.0 - HYST_T) : 32.0;
const hAlerta = (prev === 'ALERTA') ? (30.0 + HYST_H) : 30.0;
const tPrec   = (prev !== 'NORMAL') ? (28.0 - HYST_T) : 28.0;
const hPrec   = (prev !== 'NORMAL') ? (40.0 + HYST_H) : 40.0;

if (temp >= tAlerta && hum <= hAlerta) {
    state = 'ALERTA';
} else if (temp >= tPrec && hum <= hPrec) {
    state = 'PRECAUCION';
} else {
    state = 'NORMAL';
}
```

### 3.3 Parche M3: Buffer Circular Offline (*Store-and-Forward*) en C++
*Justificación (`H04`, pág. 4):* Ante pérdidas temporales de Wi-Fi/MQTT, el ESP32-S3 (que dispone de **16 MB de PSRAM**) puede encolar tramas en un buffer circular y drenarlas en orden al reconectar:

```cpp
struct RegistroOffline {
  char payload[320];
};

constexpr size_t MAX_QUEUE = 64; // ~20 KB en RAM (ampliable en PSRAM)
RegistroOffline colaOffline[MAX_QUEUE];
size_t qHead = 0, qTail = 0, qCount = 0;

void encolarOffline(const char* jsonStr) {
  strncpy(colaOffline[qTail].payload, jsonStr, sizeof(colaOffline[qTail].payload) - 1);
  colaOffline[qTail].payload[sizeof(colaOffline[qTail].payload) - 1] = '\0';
  qTail = (qTail + 1) % MAX_QUEUE;
  if (qCount < MAX_QUEUE) qCount++;
  else qHead = (qHead + 1) % MAX_QUEUE; // Sobrescribe el más antiguo si se llena
}

void drenarColaOffline(PubSubClient& client, const char* topic) {
  while (qCount > 0 && client.connected()) {
    if (client.publish(topic, colaOffline[qHead].payload)) {
      qHead = (qHead + 1) % MAX_QUEUE;
      qCount--;
      client.loop();
    } else {
      break;
    }
  }
}
```

### 3.4 Parche M4: Seguridad de Transporte MQTT sobre TLS (`8883`)
*Justificación (`T5` — Integridad y Confidencialidad):* Sustituir `WiFiClient` por `WiFiClientSecure` con el certificado raíz de la CA del servidor:

```cpp
#include <WiFiClientSecure.h>

extern const char* ROOT_CA_PEM; // Certificado X.509 de la CA del broker
WiFiClientSecure secureClient;
PubSubClient mqttClient(secureClient);

void initMqttSeguro() {
  secureClient.setCACert(ROOT_CA_PEM);
  mqttClient.setServer(MQTT_HOST, 8883); // Puerto MQTTS cifrado con TLS
  mqttClient.setBufferSize(512);
}
```

### 3.5 Parche M5: Gestión Energética con *Deep-Sleep* para Despliegue Forestal Real
*Justificación (`T02.2`, pág. 2 y `T5`):* El `ESP32-S3` consume hasta $355\,\text{mA}$ en transmisión Wi-Fi activa, pero solo **$7\,\mu\text{A}$ ($0.007\,\text{mA}$)** en *Deep-Sleep*. Si el nodo despierta cada $10\,\text{min}$ ($600\,\text{s}$), mide y transmite en $3\,\text{s}$ y duerme $597\,\text{s}$:

$$
I_{\text{media}} = \frac{355\,\text{mA} \cdot 3\,\text{s} + 0.007\,\text{mA} \cdot 597\,\text{s}}{600\,\text{s}} \approx 1.782\,\text{mA}
$$

$$
t_{\text{autonomía}} = \frac{2500\,\text{mAh}}{1.782\,\text{mA}} \approx 1403\,\text{h} \approx \mathbf{58.5\,\text{días}}
$$

*(Frente a menos de **24 horas** con `Wi-Fi` permanente y envío cada `2 s`).*

```cpp
#include "esp_sleep.h"

RTC_DATA_ATTR uint32_t ciclosDespertar = 0; // Persiste en memoria RTC durante Deep-Sleep
constexpr uint64_t SLEEP_US = 10ULL * 60ULL * 1000000ULL; // 10 minutos en microsegundos

void dormirHastaSiguienteCiclo() {
  ciclosDespertar++;
  mqttClient.disconnect();
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  esp_sleep_enable_timer_wakeup(SLEEP_US);
  esp_deep_sleep_start(); // Al despertar reinicia desde setup()
}
```
