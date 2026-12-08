-- Esquema de persistencia temporal en PostgreSQL / TimescaleDB (Grupo 03)
-- La clave primaria compuesta incluye la columna de particionado temporal para create_hypertable.

CREATE EXTENSION IF NOT EXISTS timescaledb;

CREATE TABLE IF NOT EXISTS "public"."telemetries" (
  "id"                   SERIAL,
  "timestamp"            TIMESTAMPTZ NOT NULL DEFAULT (CURRENT_TIMESTAMP AT TIME ZONE 'Europe/Madrid'),
  "device_id"            TEXT NOT NULL,
  "latitude"             DOUBLE PRECISION NOT NULL,
  "longitude"            DOUBLE PRECISION NOT NULL,
  "temperature"          DOUBLE PRECISION NOT NULL,
  "humidity"             DOUBLE PRECISION NOT NULL,
  "atmospheric_pressure" DOUBLE PRECISION NOT NULL,
  "illuminance"          DOUBLE PRECISION NOT NULL,
  "ir"                   DOUBLE PRECISION NOT NULL,
  "state"                TEXT NOT NULL,
  "reason"               TEXT NOT NULL,
  CONSTRAINT "PK_telemetries" PRIMARY KEY ("id", "timestamp")
);

SELECT create_hypertable('public.telemetries', 'timestamp', if_not_exists => TRUE);

CREATE INDEX IF NOT EXISTS idx_telemetries_device_time
  ON "public"."telemetries" ("device_id", "timestamp" DESC);
