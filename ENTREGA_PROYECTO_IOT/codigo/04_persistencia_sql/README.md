# Fase 04: Persistencia Temporal en `TimescaleDB` (`PostgreSQL`)

Definicion de la hipertabla `public.telemetries` sobre la base de datos `iot_gm03` (`tsDB-asig-dsi:5432`) con clave primaria compuesta `PRIMARY KEY ("id", "timestamp")` para habilitar el particionado automatico por intervalos de tiempo.

El archivo `02_insert_flow_telemetries.sql` recoge la sentencia parametrizada ejecutada desde `Total.js FLOW` para persistir los 9 campos recibidos por MQTT (`atmosphericPressure` se mapea a `atmospheric_pressure`), mientras que `01_schema_telemetries.sql` y `03_consultas_verificacion.sql` documentan el esquema DDL y las consultas de auditoria.
