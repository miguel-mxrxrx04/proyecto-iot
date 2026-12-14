# Auditoría Metodológica, Diagnóstico Técnico y Registro de Mejoras Cerradas

> **Proyecto:** Vigilancia Ambiental Forestal — **Grupo 03** (`grupo_03`)  
> **Estado:** Cerrado y verificado extremo a extremo frente a `Memoria_Enunciado_IoT.pdf` (`R1`–`R10`).

---

## 1. Matriz de Trazabilidad y Cumplimiento de Requisitos (`R1`–`R10`)

| Req. | Reto | Descripción Oficial (`Memoria PFA`, pág. 6) | Estado Inicial (Prototipos) | Implementación Final Verificada en `ENTREGA_PROYECTO_IOT` |
| :--- | :--- | :--- | :--- | :--- |
| **R1** | Reto 1 | Adquisición periódica I2C de `BME680` y `Sunlight Sensor v2.0` (`Si115X`). | Lectura básica | Bus I2C en `SDA=8, SCL=9`; lectura cada `2000 ms` de `0x76` ($T$, $H$, $P/100$) y `0x53` (`ReadVisible`, `ReadIR`). |
| **R2** | Reto 1 | Interfaz local en LCD 16×2 usando retroiluminación RGB como indicador de estado. | Parpadeo por `clear()` | Bucle no bloqueante (`millis()`): LCD RGB (`0x3E/0x62`) formateado a 16 columnas con `snprintf` sobre buffers estáticos. |
| **R3** | Reto 1 | Registro local de diagnóstico por consola serie. | Cumplido básico | Salida `USB CDC` a `115200 baudios` con IP, sincronización NTP, payload JSON publicado y recepción en `.../test`. |
| **R4** | Reto 2 | Conexión Wi-Fi y publicación periódica por MQTT. | Bloqueo por `delay()` | Reconexión supervisada en `loop()`, `mqttClient.loop()` continuo, `Client ID = "grupo_03"` y suscripción bidireccional a `.../test`. |
| **R5** | Reto 2 | Mensajes JSON estandarizados (`device_id`, `timestamp` ISO 8601 y 7 floats) en `iot/grupo_03/pfa/telemetry`. | Cumplido | Contrato exacto de 9 campos con sincronización SNTP (`hora.roa.es`, `CET-1CEST`) y redondeo a `0.1`. |
| **R6** | Reto 2 | Persistencia en `TimescaleDB` / PostgreSQL desde el flujo de ingestión. | Sin particionado | Hipertabla `public.telemetries` (`iot_gm03`) con `PRIMARY KEY ("id", "timestamp")`, `create_hypertable` e `INSERT` de los 9 campos. |
| **R7** | Reto 3 | Dashboard en Grafana con estado actual e histórico de variables. | Consultas sin filtro | Cuadro analítico de 15 paneles (`Grafana v13.2.1`) con `COALESCE(state, CASE ...)`, `device_id = 'grupo_03'` y macros `$__timeFrom()/$__timeTo()`. |
| **R8** | Reto 4 | Estimador basado en reglas en Total.js FLOW con $\ge 3$ estados cualitativos. | Umbrales desalineados | Alineación al 100 % (`VERDE`, `AMARILLA`, `ROJA`) entre `nodo_vigilancia_forestal.ino`, `regla_evaluador_estados_flow.js` y Grafana. |
| **R9** | Reto 5 | Notificación automática por Telegram ante transición o alerta relevante. | Solo push básico | Notificación push automática con detalle de variables y comando interactivo `/history` (`SELECT ... LIMIT 1`, `< 450 ms`). |
| **R10** | Reto 5 | Política justificable anti-saturación (cambio de estado, cooldown, histéresis). | Sin histéresis | Banda muerta en servidor ($\Delta T = 1.0\,^\circ\text{C}$, $\Delta H = 3.0\%$) unida a deduplicación por firma compuesta `nivel|clavesAlerta`. |

---

## 2. Resumen de Deudas Técnicas Resueltas

1. **M1 — Temporización no bloqueante (`millis()`) y MQTT bidireccional:** Sustituido `delay(2000)` en `loop()` por `millis()` (`REFRESH_PERIOD = 2000 ms`) manteniendo `mqttClient.loop()` activo y recepción instantánea en `iot/grupo_03/pfa/test`.
2. **M2 — Sincronización SNTP oficial (`hora.roa.es`):** Configuración POSIX `CET-1CEST,M3.5.0,M10.5.0/3` y formateo ISO 8601 (`+01/+02`) en `getIsoTime()` compatible con `TIMESTAMPTZ` de `TimescaleDB`.
3. **M3 — Fallback `COALESCE` y 15 paneles en Grafana:** Desacoplado el `INSERT` de los 9 campos JSON respecto a la clasificación visual mediante `COALESCE(state, CASE ...)`, filtro `device_id = 'grupo_03'` y macros `$__timeFrom()::timestamptz` / `$__timeTo()::timestamptz`.
4. **M4 — Formateo LCD de ancho fijo (`snprintf`):** Uso de buffers estáticos `char[17]` a 16 columnas sin `lcd.clear()` por ciclo, eliminando parpadeo visual y fragmentación de `heap`.
5. **M5 — Aislamiento en `secrets.h` y filtro por histéresis + firma:** Credenciales segregadas mediante `#include "secrets.h"` (`secrets.example.h`) y supresión de rebotes en Flow con banda muerta ($\Delta T = 1.0\,^\circ\text{C}$, $\Delta H = 3.0\%$) y firma `nivel|clavesAlerta`.
6. **M6 — Viabilidad en campo (Encapsulado IP65 y *Deep-Sleep*):** Diseño con chimenea pasiva aislada para el `BME680`, ventana UV para el `Si115X` y modelo energético sobre celda `18650` (`2500 mAh`) que pasa de `24,0 h` en banco (`104 mA`) a **`58,5 días`** en *Deep-Sleep* cada `10 min` (`1,782 mA`).
