-- ============================================================================
-- Fase 04 (Reto 2): Esquema de Persistencia en PostgreSQL / TimescaleDB
-- Extraído del chat del Grupo 03 (26/11/2026, MSG #146)
-- ============================================================================

CREATE TABLE IF NOT EXISTS "public"."telemetries" (
  "id"                   SERIAL,
  "timestamp"            TIMESTAMPTZ NOT NULL DEFAULT (CURRENT_TIMESTAMP AT TIME ZONE 'Europe/Madrid'),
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

-- Índice temporal por dispositivo para acelerar consultas de Grafana
CREATE INDEX IF NOT EXISTS idx_telemetries_device_time
  ON "public"."telemetries" ("device_id", "timestamp" DESC);

-- Activación de Hipertabla TimescaleDB (ejecutar si la extensión está habilitada):
-- SELECT create_hypertable('public.telemetries', 'timestamp', if_not_exists => TRUE);
