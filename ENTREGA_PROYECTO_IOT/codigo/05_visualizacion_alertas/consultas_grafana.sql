-- Consultas SQL de los paneles operativo y analitico de Grafana (Grupo 03)
-- Todas las consultas aplican filtro temporal de Grafana y cota maxima LIMIT 60.

-- Panel Stat: estado cualitativo actual del nodo
SELECT COALESCE(state, 'SIN ESTADO') AS "Estado"
FROM public.telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 1;

-- Panel Time Series: evolucion cronologica de temperatura y humedad
SELECT * FROM (
    SELECT timestamp AS "time",
           temperature AS "Temperatura",
           humidity AS "Humedad"
    FROM public.telemetries
    WHERE $__timeFilter(timestamp)
    ORDER BY timestamp DESC
    LIMIT 60
) sub
ORDER BY "time" ASC;

-- Panel Gauge / Time Series: Indice de Riesgo de Incendio de Angstrom
-- Valores inferiores a 2.0 indican condiciones extremas de ignicion.
SELECT timestamp,
       ROUND(((humidity / 20.0) + ((27.0 - temperature) / 10.0))::numeric, 2) AS indice_angstrom
FROM public.telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 60;

-- Panel Geomap: posicionamiento y telemetria instantanea del puesto
SELECT timestamp,
       device_id,
       latitude,
       longitude,
       temperature,
       humidity,
       COALESCE(state, 'SIN ESTADO') AS state
FROM public.telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 1;

-- Panel Time Series: radiacion visible, infrarroja y ratio IR/iluminancia
SELECT timestamp,
       illuminance,
       ir,
       ROUND((ir / NULLIF(illuminance, 0))::numeric, 2) AS ratio_ir_luz
FROM public.telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 60;

-- Panel Time Series: evolucion barometrica en hPa
SELECT * FROM (
    SELECT timestamp AS "time",
           atmospheric_pressure AS "Presion"
    FROM public.telemetries
    WHERE $__timeFilter(timestamp)
    ORDER BY timestamp DESC
    LIMIT 60
) sub
ORDER BY "time" ASC;

-- Panel XY Chart: dispersion termohigrometrica
SELECT temperature, humidity
FROM public.telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 60;

-- Panel State Timeline: historial de transiciones cualitativas
SELECT timestamp, state
FROM public.telemetries
WHERE $__timeFilter(timestamp)
  AND state IS NOT NULL
ORDER BY timestamp DESC
LIMIT 60;
