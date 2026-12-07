-- ============================================================================
-- Fase 05 (Reto 3): Consultas SQL de los Paneles de Grafana (Grupo 03)
-- Nota: Cumplen la normativa de H5 (orden temporal, rango del datapicker y LIMIT <= 60)
-- ============================================================================

-- 1. Estado actual del puesto de observación (Panel Stat)
SELECT COALESCE(state, 'SIN ESTADO') AS "Estado"
FROM telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 1;

-- 2. Histórico de Temperatura y Humedad (últimos 60 registros en orden ascendente)
SELECT * FROM (
    SELECT timestamp AS "time",
           temperature AS "Temperatura",
           humidity AS "Humedad"
    FROM telemetries
    WHERE $__timeFilter(timestamp)
    ORDER BY timestamp DESC
    LIMIT 60
) sub
ORDER BY "time" ASC;

-- 3. Índice de Riesgo de Incendio de Angström (Panel Gauge analítico)
--    I = (Humedad / 20) + ((27 - Temperatura) / 10)
--    (Valores < 2.0 indican riesgo muy alto/extremo de ignición)
SELECT timestamp,
       ROUND(((humidity / 20.0) + ((27.0 - temperature) / 10.0))::numeric, 2) AS indice_angstrom
FROM telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 60;

-- 4. Ubicación y estado térmico del nodo forestal (Panel Geomap)
SELECT timestamp,
       device_id,
       latitude,
       longitude,
       temperature,
       humidity,
       COALESCE(state, 'SIN ESTADO') AS state
FROM telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 1;

-- 5. Radiación Solar: Luz Visible vs. IR y Ratio de Anomalía Térmica
SELECT timestamp,
       illuminance,
       ir,
       ROUND((ir / NULLIF(illuminance, 0))::numeric, 2) AS ratio_ir_luz
FROM telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 60;

-- 6. Evolución de la Presión Atmosférica (últimos 60 registros)
SELECT * FROM (
    SELECT timestamp AS "time",
           atmospheric_pressure AS "Presión"
    FROM telemetries
    WHERE $__timeFilter(timestamp)
    ORDER BY timestamp DESC
    LIMIT 60
) sub
ORDER BY "time" ASC;

-- 7. Correlación Temperatura vs. Humedad (Panel XY Chart)
SELECT temperature, humidity
FROM telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 60;

-- 8. Historial de Estados Cualitativos — Reto 4 (Panel State Timeline)
SELECT timestamp, state
FROM telemetries
WHERE $__timeFilter(timestamp)
  AND state IS NOT NULL
ORDER BY timestamp DESC
LIMIT 60;
