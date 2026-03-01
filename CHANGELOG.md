# CHANGELOG

## [v0.2] — Dashboard y calibración (U1A5)
- Configurado Node-RED con nodo serialport para recibir datos del ESP32
- Agregada gráfica de línea (chart) para visualizar sensores IR en tiempo real
- Implementados botones de calibración: Capturar BLANCO, Capturar NEGRO y Calcular Umbral
- Guardados parámetros de calibración en data/processed/calibration_params.json
- Captura del dashboard agregada a /docs/
- Corregido manejo de tramas vacías en nodo function de Node-RED

## [v0.1] — Telemetría funcionando (U1A4)
- Proyecto ESP32 creado en PlatformIO (VS Code)
- Código envía lecturas de 2 sensores IR por USB/Serial a 10 Hz (cada 100ms)
- Formato de mensaje definido: t_ms,s1,s2
- Comunicación serial estable verificada a 115200 baud
- Generado sample CSV con 300+ muestras en data/raw/
- Estructura inicial del repositorio creada