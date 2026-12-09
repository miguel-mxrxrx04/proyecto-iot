# Fase 04: Persistencia Temporal en PostgreSQL / TimescaleDB (Reto 2 — Requisito R6)

## Modelo de almacenamiento
- **Servidor:** PostgreSQL con extensión TimescaleDB (`iot.etsisi.upm.es:5433`, esquema `public`).
- **Hipertabla `public.telemetries`:** Clave primaria compuesta `PRIMARY KEY ("id", "timestamp")` requerida para el particionado temporal en *chunks* mediante `create_hypertable('public.telemetries', 'timestamp', if_not_exists => TRUE)`.
- **Correspondencia de nombres:** La propiedad JSON `atmosphericPressure` (`camelCase`) se almacena en la columna SQL `atmospheric_pressure` (`snake_case`), acompañada de las columnas `state` y `reason` generadas en Total.js FLOW (11 columnas de datos insertadas).

## Archivos incluidos
- `01_schema_telemetries.sql`: Definición DDL de la tabla, conversión a hipertabla e índice compuesto `("device_id", "timestamp" DESC)`.
- `02_insert_flow_telemetries.sql`: Sentencia `INSERT` parametrizada de 11 columnas para el nodo `SQL query` de Total.js FLOW.
- `03_consultas_verificacion.sql`: Consultas de comprobación operativa en DbGate.
