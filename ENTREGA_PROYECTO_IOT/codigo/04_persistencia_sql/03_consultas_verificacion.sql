-- ============================================================================
-- Fase 04: Consultas de Verificación Operativa en DbGate
-- ============================================================================

-- 1. Comprobar las 20 últimas lecturas insertadas
SELECT id, timestamp, device_id, temperature, humidity,
       atmospheric_pressure, illuminance, ir, state, reason
FROM public.telemetries
ORDER BY timestamp DESC
LIMIT 20;

-- 2. Recuento de observaciones por estado cualitativo
SELECT COALESCE(state, 'SIN ESTADO') AS estado,
       COUNT(*) AS total_registros,
       MIN(timestamp) AS primera_lectura,
       MAX(timestamp) AS ultima_lectura
FROM public.telemetries
GROUP BY estado
ORDER BY total_registros DESC;

-- 3. Último valor registrado (compatible con TimescaleDB LAST)
SELECT device_id,
       LAST(temperature, timestamp) AS ultima_temp,
       LAST(humidity, timestamp)    AS ultima_hum,
       LAST(state, timestamp)       AS ultimo_estado
FROM public.telemetries
GROUP BY device_id;
