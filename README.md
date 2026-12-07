# Proyecto IoT — Sistema de Monitorización Ambiental y Alertas en Tiempo Real

Repositorio oficial del proyecto de la asignatura **Internet of Things (Curso 2026/2027)**.

## Estructura del Repositorio

- **`ENTREGA_PROYECTO_IOT/`**: Entregable final estructurado y auditado.
  - `codigo/`: Firmware C++ para ESP32-S3 (`01` a `06`), flujos de reglas (`Total.js FLOW`), esquema SQL (`PostgreSQL` + `TimescaleDB`) y configuración de visualización/alertas (`Grafana` y `Telegram Bot`).
  - `figuras/`: Capturas del montaje hardware, protoboard, dashboards y pruebas de funcionamiento.
  - `ANALISIS_Y_MEJORAS.md`: Auditoría metodológica, diagnóstico técnico y parches implementados (histéresis, máquina de estados no bloqueante y buffer offline).
  - `CHECKLIST_ENTREGA.md`: Lista de verificación previa a la entrega.
  - `Memoria_Ficha_Tecnica_IoT.tex`: Memoria técnica y memoria de desarrollo en LaTeX.
- **`chat_y_material_grupo/`**: Historial exportado del grupo de trabajo y archivos de respaldo previos.
- **`Memoria_Enunciado_IoT.pdf`**: Especificaciones y rúbrica oficial de la práctica.

## Arquitectura General

`ESP32-S3 (BME680 + Si115X + LCD RGB)` $\rightarrow$ `Wi-Fi / MQTT` $\rightarrow$ `Total.js FLOW (Reglas + Remember)` $\rightarrow$ `PostgreSQL + TimescaleDB` / `Grafana` / `Telegram Bot`
