# Checklist de Reproducibilidad — U1A6

## Orden de ejecución

### Paso 1 — Hardware
- [ ] Conectar ESP32 al PC por USB
- [ ] Verificar que sensor IR izquierdo está conectado a GPIO32
- [ ] Verificar que sensor IR derecho está conectado a GPIO35
- [ ] Confirmar LED de power del ESP32 encendido

### Paso 2 — Cargar firmware
- [ ] Abrir carpeta `code/` en VS Code con PlatformIO
- [ ] Seleccionar puerto COM correcto en platformio.ini
- [ ] Clic en "Upload" (flecha →) en PlatformIO
- [ ] Abrir Serial Monitor a 115200 baud
- [ ] **Verificar:** debe mostrar líneas como `{"t":1234,"s1":412,"s2":3801}` cada 200ms

### Paso 3 — Iniciar Node-RED
```bash
node-red
```
- [ ] Abrir http://localhost:1880
- [ ] Menú → Import → pegar contenido de `code/flow_dashboard.json`
- [ ] Configurar nodo Serial: seleccionar puerto COM correcto, 115200 baud
- [ ] Hacer clic en **Deploy**
- [ ] Abrir http://localhost:1880/ui
- [ ] **Verificar:** gráfica de línea actualiza cada 200ms con valores de ambos sensores

### Paso 4 — Calibrar sensores
- [ ] Colocar sensores sobre superficie **blanca** → presionar "Capturar BLANCO"
- [ ] Colocar sensores sobre superficie **negra** → presionar "Capturar NEGRO"
- [ ] Presionar "Calcular Umbral"
- [ ] **Verificar:** dashboard muestra min_line ~400, max_floor ~3800, thr ~2100
- [ ] Verificar que `data/processed/calibration_params.json` se actualizó

### Paso 5 — Verificar registro CSV
- [ ] Dejar el sistema corriendo mínimo 60 segundos
- [ ] Revisar `data/raw/U1A6_sample.csv`
- [ ] **Verificar:** archivo tiene ≥300 filas y columnas t_ms, s1, s2

## Verificaciones rápidas
1. **Serial OK:** Monitor serial muestra JSON `{"t":...,"s1":...,"s2":...}` cada 200ms
2. **Dashboard OK:** Gráfica en /ui se mueve al acercar/alejar sensores de una superficie
3. **Calibración OK:** `calibration_params.json` contiene min_line, max_floor y thr para cada canal

## Parámetros clave
| Parámetro | Valor esperado |
|---|---|
| Frecuencia de muestreo | 5 Hz (cada 200ms) |
| Baud rate | 115200 |
| Muestras mínimas | 300 |
| Rango ADC | 0–4095 |
| Valor típico superficie blanca | ~3800 |
| Valor típico superficie negra | ~400 |
| Umbral calculado | ~2100 |