-- Consultas SQL del cuadro de mando de Grafana v13.2.1 (Grupo 03)
-- Sincronizadas con los 15 paneles de Grafana.json sobre la tabla telemetries.
-- Coherentes con los umbrales del firmware final (ESP32-S3 / grupo_03).

-- 1. Panel 1 (Stat): Estado actual del puesto (grupo_03)
SELECT COALESCE(state,
  CASE
    WHEN temperature > 38 OR temperature < 5
      OR humidity > 85 OR humidity < 15
      OR atmospheric_pressure > 1500 OR atmospheric_pressure < 500
      OR illuminance > 2000 OR ir > 12500 THEN 'ALERTA'
    WHEN temperature > 30 OR temperature < 10
      OR humidity > 70 OR humidity < 25
      OR atmospheric_pressure > 1200 OR atmospheric_pressure < 700
      OR illuminance > 1000 OR ir > 900 THEN 'PRECAUCION'
    ELSE 'NORMAL'
  END
) AS "Estado"
FROM telemetries
WHERE device_id = 'grupo_03'
ORDER BY timestamp DESC
LIMIT 1;

-- 2. Paneles 2 y 3 (Gauge): Temperatura actual y Humedad relativa
SELECT timestamp AS "time", temperature AS "Temperatura"
FROM telemetries
WHERE device_id = 'grupo_03'
ORDER BY timestamp DESC
LIMIT 1;

SELECT timestamp AS "time", humidity AS "Humedad"
FROM telemetries
WHERE device_id = 'grupo_03'
ORDER BY timestamp DESC
LIMIT 1;

-- 3. Paneles 4, 5 y 6 (Stat con area sparkline de las ultimas 100 muestras)
SELECT * FROM (
  SELECT timestamp AS "time", atmospheric_pressure AS "Presion"
  FROM telemetries
  WHERE device_id = 'grupo_03'
  ORDER BY timestamp DESC
  LIMIT 100
) sub ORDER BY "time" ASC;

SELECT * FROM (
  SELECT timestamp AS "time", illuminance AS "Luz"
  FROM telemetries
  WHERE device_id = 'grupo_03'
  ORDER BY timestamp DESC
  LIMIT 100
) sub ORDER BY "time" ASC;

SELECT * FROM (
  SELECT timestamp AS "time", ir AS "IR"
  FROM telemetries
  WHERE device_id = 'grupo_03'
  ORDER BY timestamp DESC
  LIMIT 100
) sub ORDER BY "time" ASC;

-- 4. Panel 12 (Stat): Recuento total de lecturas almacenadas
SELECT COUNT(*) AS "Lecturas"
FROM telemetries
WHERE device_id = 'grupo_03';

-- 5. Panel 13 (State Timeline): Historico continuo de estado del puesto
SELECT timestamp AS "time",
  COALESCE(state,
    CASE
      WHEN temperature > 38 OR temperature < 5
        OR humidity > 85 OR humidity < 15
        OR atmospheric_pressure > 1500 OR atmospheric_pressure < 500
        OR illuminance > 2000 OR ir > 12500 THEN 'ALERTA'
      WHEN temperature > 30 OR temperature < 10
        OR humidity > 70 OR humidity < 25
        OR atmospheric_pressure > 1200 OR atmospheric_pressure < 700
        OR illuminance > 1000 OR ir > 900 THEN 'PRECAUCION'
      ELSE 'NORMAL'
    END
  ) AS "Estado"
FROM telemetries
WHERE device_id = 'grupo_03'
  AND timestamp BETWEEN $__timeFrom()::timestamptz AND $__timeTo()::timestamptz
ORDER BY timestamp ASC;

-- 6. Paneles 7, 8, 11, 14 y 15 (Time Series con bandas de umbral)
SELECT timestamp AS "time", temperature AS "Temperatura"
FROM telemetries
WHERE device_id = 'grupo_03'
  AND timestamp BETWEEN $__timeFrom()::timestamptz AND $__timeTo()::timestamptz
ORDER BY timestamp ASC;

SELECT timestamp AS "time", humidity AS "Humedad"
FROM telemetries
WHERE device_id = 'grupo_03'
  AND timestamp BETWEEN $__timeFrom()::timestamptz AND $__timeTo()::timestamptz
ORDER BY timestamp ASC;

SELECT timestamp AS "time", atmospheric_pressure AS "Presion"
FROM telemetries
WHERE device_id = 'grupo_03'
  AND timestamp BETWEEN $__timeFrom()::timestamptz AND $__timeTo()::timestamptz
ORDER BY timestamp ASC;

SELECT timestamp AS "time", illuminance AS "Luz Visible"
FROM telemetries
WHERE device_id = 'grupo_03'
  AND timestamp BETWEEN $__timeFrom()::timestamptz AND $__timeTo()::timestamptz
ORDER BY timestamp ASC;

SELECT timestamp AS "time", ir AS "Infrarrojo (IR)"
FROM telemetries
WHERE device_id = 'grupo_03'
  AND timestamp BETWEEN $__timeFrom()::timestamptz AND $__timeTo()::timestamptz
ORDER BY timestamp ASC;

-- 7. Panel 9 (Time Series doble eje): Correlacion Temperatura vs. Humedad
SELECT timestamp AS "time",
       temperature AS "Temperatura",
       humidity AS "Humedad"
FROM telemetries
WHERE device_id = 'grupo_03'
  AND timestamp BETWEEN $__timeFrom()::timestamptz AND $__timeTo()::timestamptz
ORDER BY timestamp ASC;

-- 8. Panel 16 (Table): Auditoria de las ultimas 25 lecturas recibidas
SELECT timestamp AS "Fecha y Hora",
       device_id AS "Nodo",
       COALESCE(state,
         CASE
           WHEN temperature > 38 OR temperature < 5
             OR humidity > 85 OR humidity < 15
             OR atmospheric_pressure > 1500 OR atmospheric_pressure < 500
             OR illuminance > 2000 OR ir > 12500 THEN 'ALERTA'
           WHEN temperature > 30 OR temperature < 10
             OR humidity > 70 OR humidity < 25
             OR atmospheric_pressure > 1200 OR atmospheric_pressure < 700
             OR illuminance > 1000 OR ir > 900 THEN 'PRECAUCION'
           ELSE 'NORMAL'
         END
       ) AS "Estado",
       temperature AS "Temperatura",
       humidity AS "Humedad",
       atmospheric_pressure AS "Presion",
       illuminance AS "Luz",
       ir AS "IR",
       COALESCE(reason, 'Calculado por umbrales') AS "Motivo"
FROM telemetries
WHERE device_id = 'grupo_03'
ORDER BY timestamp DESC
LIMIT 25;