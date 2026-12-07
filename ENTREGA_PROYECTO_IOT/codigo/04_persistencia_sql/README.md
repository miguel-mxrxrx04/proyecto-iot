# Fase 04: Almacenamiento Persistente en PostgreSQL / TimescaleDB (Reto 2 — Requisito R6)

## Conexión y convenciones (`H04` + DbGate)
- **Motor:** PostgreSQL + extensión TimescaleDB (`iot.etsisi.upm.es:5433`, esquema `public`).
- **Tabla principal:** `public.telemetries` (nombre en plural `snake_case`, columnas en singular `snake_case`, fecha `TIMESTAMPTZ` ISO 8601 con zona `Europe/Madrid`).
- **Mapeo JSON $\to$ SQL:** El campo JSON `atmosphericPressure` (`camelCase`) se almacena en la columna `atmospheric_pressure` (`snake_case`).

## Archivos incluidos
- `01_schema_telemetries.sql`: DDL oficial usado por el grupo (`MSG #146`, 26/11/2026) + sentencia recomendada para activar particionado temporal como *hypertable* de TimescaleDB.
- `02_insert_flow_telemetries.sql`: Sentencia `INSERT` parametrizada para el componente `SQL query` de Total.js FLOW (versión inicial de `MSG #141` y versión completa con `state` y `reason`).
- `03_consultas_verificacion.sql`: Consultas de auditoría para comprobar inserciones, rangos y estados en **DbGate**.
