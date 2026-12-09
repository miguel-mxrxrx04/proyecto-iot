# Checklist de Verificación de Entrega — Proyecto IoT (Grupo 03)

> **Referencia oficial:** `Memoria_Enunciado_IoT.pdf` (Requisitos `R1`–`R10` y Dossier final mínimo, págs. 6–10).

---

## 1. Entregables Oficiales y Documentación de Defensa (`grupo_03`)
- [x] `IoT_Dosier_PFA_G03.pdf` — Compilado en doble pasada desde `latex/IoT_Dosier_PFA_G03.tex` sin errores ni desbordamientos tipográficos.
- [x] `IoT_Poster_PFA_G03.png` — Póster técnico A1 vertical exportado a 300 DPI (`7016 x 9934 px`) desde `latex/IoT_Poster_PFA_G03.tex`.
- [x] `IoT_Imagen_PFA_G03.png` — Esquema vectorial de 4 capas exportado a 300 DPI (`3972 x 1896 px`) desde `figuras/fig_arquitectura_4capas.tex`.
- [x] `figuras/fig_*.{tex,pdf,png}` — Cuatro esquemas modulares vectoriales y PNG a 300 DPI (arquitectura 4 capas, conexionado I2C/LCD, autómata con histéresis y comparativa energética).
- [x] `GUION_PRESENTACION_G03.md` — Guion cronometrado de 8–10 minutos para defensa oral, vídeo demostración y preguntas del tribunal.

---

## 2. Seguridad, Limpieza y Consistencia Técnica
- [x] Ningún archivo `.ino`, `.js`, `.sql`, `.json` o `.tex` contiene credenciales reales Wi-Fi, tokens de Telegram ni identificadores fijos de chat (`secrets.example.h` y registro dinámico `/start`).
- [x] Cero emojis, placeholders residuales o comentarios superfluos en código fuente y documentación.
- [x] Consistencia al 100 % en pines I2C (`SDA=8, SCL=9`), direcciones (`0x76` BME680, `0x53` Si115X, `0x3E` LCD RGB), tópico `iot/grupo_03/pfa/telemetry`, contrato JSON de 9 campos, tabla de umbrales con histéresis ($\Delta T = 1.5\,^\circ\text{C}$, $\Delta H = 4.0\%$, `COOLDOWN_MS = 60000`), esquema SQL de 11 columnas (`PRIMARY KEY ("id", "timestamp")` + `create_hypertable`) y consultas de Grafana (`LIMIT 60`).

---

## 3. Protocolo de Verificación Funcional en Laboratorio (Pruebas de Humo)

1. **Nodo Edge (`ESP32-S3-DevKitC-1-N32R16V`):**
   - Copiar `codigo/06_firmware_final_integrado/secrets.example.h` a `secrets.h` con el SSID/clave de laboratorio y compilar con `USB CDC On Boot: Enabled`, `Flash: 32MB`, `PSRAM: OPI PSRAM`.
   - Verificar en Monitor Serie (`115200 baudios`) la traza `[I2C] SDA=8 SCL=9 | BME680(0x76)=OK | Si115X(0x53)=OK` y marca ISO 8601 sincronizada contra `hora.roa.es`.
   - Cortar temporalmente el punto de acceso Wi-Fi y confirmar que la pantalla LCD RGB sigue refrescando lecturas y encolando tramas (`[OFFLINE] Sin sesion MQTT; trama encolada`), drenándolas en orden FIFO al reconectar (`[QUEUE] Reenviadas ...`).
2. **Total.js FLOW y TimescaleDB:**
   - Activar el flujo `[IoT] GM 03` durante la demostración y verificar en DbGate inserciones completas de las 11 columnas de datos sobre `public.telemetries`.
   - Pausar el flujo al finalizar la sesión de laboratorio.
3. **Grafana y Bot de Telegram (`@IoT_26_grupo_03_bot`):**
   - Enviar `/start` al bot para registrar el `chat_id` de la sesión y provocar una transición `NORMAL` $\to$ `PRECAUCION` / `ALERTA`, comprobando la recepción de un único aviso sin rebotes en frontera y la actualización simultánea del panel `State Timeline` e Índice de Angström en Grafana.
