-- Consultas de verificacion y mantenimiento en PostgreSQL / TimescaleDB (Grupo 03)

-- 1. Consulta ejecutada por el comando /history del bot de Telegram en Total.js FLOW
SELECT timestamp, device_id, temperature, humidity,
       atmospheric_pressure, illuminance, ir,
       COALESCE(state, 'NORMAL') AS state,
       COALESCE(reason, 'Condiciones ambientales estables') AS reason
FROM telemetries
WHERE device_id = 'grupo_03'
ORDER BY timestamp DESC
LIMIT 1;

-- 2. Auditoria de las 25 ultimas lecturas con clasificacion dinamica de estado
SELECT timestamp, device_id,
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
       ) AS estado_calculado,
       temperature, humidity, atmospheric_pressure, illuminance, ir
FROM telemetries
WHERE device_id = 'grupo_03'
ORDER BY timestamp DESC
LIMIT 25;

-- 3. Reinicio controlado de tabla desde trigger manual en Total.js FLOW
-- TRUNCATE TABLE telemetries RESTART IDENTITY;
