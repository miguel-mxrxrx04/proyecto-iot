# Checklist de Verificación de Entrega — Proyecto IoT (Grupo 03)

> **Referencia oficial:** `Memoria_Enunciado_IoT.pdf` (Requisitos `R1`–`R10` y Dossier final mínimo, págs. 6–10).

---

## 1. Entregables Oficiales y Documentación de Defensa (`grupo_03`)
- [x] `IoT_Dosier_PFA_G03.pdf` — Compilado en doble pasada desde `latex/IoT_Dosier_PFA_G03.tex` sin errores ni desbordamientos tipográficos.
- [x] `IoT_Poster_PFA_G03.png` (y `.pdf`) — Póster técnico DIN A3 vertical (`297 × 420 mm`) exportado a 300 DPI (`3508 × 4961 px`) desde `latex/IoT_Poster_PFA_G03.tex`.
- [x] `IoT_Imagen_PFA_G03.png` — Esquema vectorial `16:9` de 4 capas y mejoras exportado a 300 DPI (`4535 × 2551 px`) desde `latex/IoT_Imagen_PFA_G03.tex`.
- [x] `figuras/fig_*.{tex,pdf,png}` — Cuatro esquemas modulares vectoriales y PNG a 300 DPI (arquitectura 4 capas, conexionado I2C/LCD, autómata con histéresis y comparativa energética).
- [x] `GUION_PRESENTACION_G03.md` — Guion cronometrado de 8–10 minutos para defensa oral, vídeo demostración y preguntas del tribunal.

---

## 2. Seguridad, Limpieza y Consistencia Técnica
- [x] Ningún archivo `.ino`, `.js`, `.sql`, `.json` o `.tex` contiene credenciales reales Wi-Fi, tokens de Telegram ni identificadores fijos de chat (`secrets.example.h` y registro dinámico `/start`).
- [x] Cero emojis, placeholders residuales o comentarios superfluos en código fuente y documentación.
- [x] Consistencia al 100 % en pines I2C (`SDA=8, SCL=9`), direcciones (`0x76` BME680, `0x53` Si115X, `0x3E/0x62` LCD RGB), período `2000 ms`, tópicos `iot/grupo_03/pfa/telemetry` y `.../test`, contrato JSON de 9 campos, umbrales exactos (`ROJA` y `AMARILLA`) con histéresis en servidor ($\Delta T = 1.0\,^\circ\text{C}$, $\Delta H = 3.0\%$), esquema SQL (`PRIMARY KEY ("id", "timestamp")` + `create_hypertable`, `INSERT` de 9 campos) y consultas de Grafana (`device_id = 'grupo_03'` y `$__timeFrom()::timestamptz` / `$__timeTo()::timestamptz`).

---

## 3. Protocolo de Verificación Funcional en Laboratorio (Pruebas de Humo)

1. **Nodo Edge (`ESP32-S3-DevKitC-1`):**
   - Copiar `codigo/06_firmware_final_integrado/secrets.example.h` a `secrets.h` con el SSID/clave de laboratorio y compilar con `USB CDC On Boot: Enabled`.
   - Verificar en Monitor Serie (`115200 baudios`) la sincronización SNTP (`hora.roa.es`) y el envío del JSON de 9 campos cada `2000 ms`.
2. **Total.js FLOW y TimescaleDB:**
   - Activar el flujo `[IoT] GM 03` y verificar la inserción de los 9 campos en `public.telemetries` (`iot_gm03`).
3. **Grafana y Bot de Telegram:**
   - Provocar una transición `VERDE` $\to$ `AMARILLA` / `ROJA` (o consultar `/history`), comprobando la recepción de un único aviso deduplicado por firma y la actualización del cuadro de mando de 15 paneles en Grafana.
