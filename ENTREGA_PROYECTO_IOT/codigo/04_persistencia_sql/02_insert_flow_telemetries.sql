-- ============================================================================
-- Fase 04: Sentencias INSERT para el componente "SQL query" de Total.js FLOW
-- ============================================================================

-- 1) Versión inicial (Reto 2 — MSG #141, 26/11/2026, sin columnas de estado):
/*
INSERT INTO telemetries (
    timestamp, device_id, latitude, longitude,
    temperature, humidity, atmospheric_pressure,
    illuminance, ir
) VALUES (
    {data.timestamp}, {data.device_id}, {data.latitude}, {data.longitude},
    {data.temperature}, {data.humidity}, {data.atmosphericPressure},
    {data.illuminance}, {data.ir}
);
*/

-- 2) Versión completa (Reto 2 + Reto 4 — conectada al Output 1 de regla_evaluador_estados_flow.js):
INSERT INTO telemetries (
    timestamp,
    device_id,
    latitude,
    longitude,
    temperature,
    humidity,
    atmospheric_pressure,
    illuminance,
    ir,
    state,
    reason
) VALUES (
    {data.timestamp},
    {data.device_id},
    {data.latitude},
    {data.longitude},
    {data.temperature},
    {data.humidity},
    {data.atmosphericPressure},
    {data.illuminance},
    {data.ir},
    {data.state},
    {data.reason}
);
