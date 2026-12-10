-- Sentencia parametrizada del componente SQL query (imwxc2p42) en Total.js FLOW
-- Inserta los 9 campos del payload MQTT deserializado en la hipertabla telemetries.

INSERT INTO telemetries (
    timestamp, device_id, latitude, longitude,
    temperature, humidity, atmospheric_pressure,
    illuminance, ir
) VALUES (
    {data.timestamp}, {data.device_id}, {data.latitude}, {data.longitude},
    {data.temperature}, {data.humidity}, {data.atmosphericPressure},
    {data.illuminance}, {data.ir}
);
