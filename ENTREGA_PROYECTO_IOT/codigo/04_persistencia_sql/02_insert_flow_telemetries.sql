-- Sentencia parametrizada de 11 columnas para el componente SQL query de Total.js FLOW
-- Conectada al Output 1 de regla_evaluador_estados_flow.js

INSERT INTO public.telemetries (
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
