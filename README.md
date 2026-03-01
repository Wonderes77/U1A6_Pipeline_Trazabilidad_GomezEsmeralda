# U1A6 — Pipeline Trazabilidad | Gómez Esmeralda

## Descripción
Pipeline de telemetría para seguidor de línea con ESP32 + 2 sensores IR analógicos.
Flujo: Sensor IR → ESP32 (PlatformIO) → USB/Serial → Node-RED (dashboard).

## Requisitos
- ESP32 con 2 sensores IR
- Visual Studio Code + extensión PlatformIO
- Node-RED (`npm install -g node-red`)
- Módulos Node-RED: `node-red-dashboard`, `node-red-node-serialport`

## Cómo ejecutar

### 1. Cargar código al ESP32
- Abrir carpeta `code/` en VS Code con PlatformIO
- Conectar ESP32 por USB
- Clic en "Upload" en PlatformIO (flecha →)
- Verificar en Serial Monitor que envía datos cada 100ms

### 2. Lanzar Node-RED
```bash
node-red
```
- Abrir http://localhost:1880
- Importar `code/flow_dashboard.json`
- Configurar nodo Serial: puerto COM correcto, 115200 baud
- Hacer Deploy
- Ver dashboard en http://localhost:1880/ui

### 3. Calibrar sensores
- Colocar sensor sobre superficie blanca → presionar "Capturar BLANCO"
- Colocar sensor sobre superficie negra → presionar "Capturar NEGRO"
- Presionar "Calcular Umbral"

## Resultado esperado
- Gráfica de línea actualiza cada 100ms (10 Hz)
- Se muestran min/max/umbral por sensor en dashboard
- CSV con 300+ muestras en `data/raw/`

## Estructura del repositorio
```
/code/           → código PlatformIO ESP32 + flow Node-RED
/data/raw/       → muestras crudas CSV
/data/processed/ → parámetros de calibración JSON
/docs/           → capturas de pantalla
README.md
CHANGELOG.md
bitacora.md
metadata_pipeline.md
repro_checklist.md
```