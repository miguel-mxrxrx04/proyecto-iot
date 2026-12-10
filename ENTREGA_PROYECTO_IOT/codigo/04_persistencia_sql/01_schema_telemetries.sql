-- Esquema de persistencia temporal en PostgreSQL / TimescaleDB (Grupo 03)
-- Base de datos iot_gm03 en tsDB-asig-dsi:5432.
-- La clave primaria compuesta incluye timestamp para el particionado en chunks.

CREATE TABLE IF NOT EXISTS "public"."telemetries" (
  "id"                   SERIAL,
  "timestamp"            TIMESTAMPTZ NOT NULL
                           DEFAULT (CURRENT_TIMESTAMP AT TIME ZONE 'Europe/Madrid'),
  "device_id"            TEXT NULL,
  "latitude"             DOUBLE PRECISION NULL,
  "longitude"            DOUBLE PRECISION NULL,
  "temperature"          DOUBLE PRECISION NULL,
  "humidity"             DOUBLE PRECISION NULL,
  "atmospheric_pressure" DOUBLE PRECISION NULL,
  "illuminance"          DOUBLE PRECISION NULL,
  "ir"                   DOUBLE PRECISION NULL,
  "state"                TEXT NULL,
  "reason"               TEXT NULL,
  CONSTRAINT "PK_telemetries" PRIMARY KEY ("id", "timestamp")
);

SELECT create_hypertable('public.telemetries', 'timestamp', if_not_exists => TRUE);

CREATE INDEX IF NOT EXISTS idx_telemetries_device_time
  ON "public"."telemetries" ("device_id", "timestamp" DESC);
