# Fase 03: Motor de Reglas en Total.js FLOW (Retos 4 y 5 — Requisitos R8, R9, R10)

## Topología del flujo `[IoT] GM 03`
1. **`MQTT Client` + `MQTT Subscriber`:** Suscripción activa a `iot/grupo_03/pfa/telemetry` en `mqtt.iot.etsisi.upm.es:1883`.
2. **Componente `Code` (`regla_evaluador_estados_flow.js`, 3 salidas):**
   - **Salida 1:** Objeto validado y enriquecido con `state` y `reason` hacia `SQL query` (inserción de 11 columnas en `TimescaleDB`).
   - **Salida 2:** Publicación en `iot/grupo_03/pfa/event` vía `MQTT Publisher` únicamente ante transiciones efectivas de estado.
   - **Salida 3:** Notificación hacia `Telegram: Send` para estados `PRECAUCION` o `ALERTA`, filtrada por histéresis descendente ($\Delta T = 1.5\,^\circ\text{C}$, $\Delta H = 4.0\%$), temporizador `COOLDOWN_MS = 60000` y sesión activa en `global.telegramChatIdGrupo03`.

## Archivos incluidos
- `regla_evaluador_estados_flow.js`: Implementación del evaluador cualitativo y filtro anti-saturación.
- `componente_print_flow.json`: Nodo auxiliar `Print` para inspección de cargas JSON en el lienzo de Total.js FLOW.
