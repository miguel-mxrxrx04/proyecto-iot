# Fase 03: Motor de Reglas y Servicios en Total.js FLOW (Retos 4 y 5 — Requisitos R8, R9, R10)

## Arquitectura del flujo en Total.js FLOW (`[IoT] GM 03`)
1. **`MQTT Client`** conectado a `iot.etsisi.upm.es:1883`.
2. **`MQTT Subscriber`** suscrito a `iot/grupo_03/pfa/telemetry`.
3. **`Code` (`regla_evaluador_estados_flow.js`)** con **3 salidas (`Number of outputs = 3`)**:
   - **Output 1 (`output_1`):** Objeto enriquecido con `state` y `reason` hacia **`SQL query`** (persistencia en `TimescaleDB`).
   - **Output 2 (`output_2`):** Solo cuando `state !== estadoAnterior`, publica evento derivado en `iot/grupo_03/pfa/event` vía **`MQTT Publisher`**.
   - **Output 3 (`output_3`):** Solo si el estado es `PRECAUCION` o `ALERTA` y se cumple cambio de estado o `COOLDOWN_MS` (60 s), envía alerta formateada al nodo **`Telegram: Send`**.
4. **Control de estado / anti-saturación (`R10`):** Implementado en el chat mediante estado en memoria (`global.alertaGrupo03`) y compatible con el componente nativo **`Remember`** de Total.js FLOW (`H03`, pág. 21).

## Archivos incluidos
- `regla_evaluador_estados_flow.js`: Código JavaScript definitivo del nodo `Code` (extraído de `MSG #176`, 03/12/2026).
- `componente_print_flow.json`: Exportación de componente `Print` de depuración (extraído de `MSG #178`).
