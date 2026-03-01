# Bitácora de Ingeniería — U1A6
## Pipeline ESP32 + Sensores IR → USB/Serial → Node-RED

---

### Entrada 1
**Fecha/Hora:** 2026-02-25 20:30
**Actividad:** Configuración del proyecto ESP32 en PlatformIO (VS Code) y prueba de lectura analógica de 2 sensores IR en pines GPIO32 y GPIO35.
**Decisión técnica:** Se eligió PlatformIO sobre Arduino IDE por integración directa con VS Code y manejo de dependencias más ordenado. Se asignó GPIO32 al sensor izquierdo y GPIO35 al derecho por disponibilidad de pines ADC en el ESP32.
**Resultado/Evidencia:** Monitor serial muestra valores entre 0–4095 (ADC 12 bits). Ambos sensores responden correctamente a superficie blanca y negra.
**Siguiente acción:** Definir formato de payload y frecuencia de muestreo.

---

### Entrada 2
**Fecha/Hora:** 2026-02-25 21:00
**Actividad:** Definición del formato de mensaje JSON y frecuencia de muestreo.
**Decisión técnica:** Se eligió formato JSON `{"t":123456,"s1":1500,"s2":3800}` por ser fácil de parsear en Node-RED con nodo json. Se eligió 5 Hz (cada 200ms) por cumplir el requisito mínimo de ≥2 Hz y evitar saturación del puerto serial.
**Resultado/Evidencia:** Node-RED recibe y parsea tramas correctamente. Se verificó en debug que el payload llega completo cada 200ms.
**Siguiente acción:** Construir dashboard en Node-RED con gráfica de línea para ambos canales.

---

### Entrada 3
**Fecha/Hora:** 2026-02-25 21:30
**Actividad:** Construcción del dashboard Node-RED con gráfica de línea en tiempo real.
**Decisión técnica:** Se usó nodo chart (gráfica de línea) en lugar de gauge porque permite ver tendencia temporal, útil para detectar transiciones blanco/negro del seguidor de línea.
**Resultado/Evidencia:** Dashboard actualiza gráfica cada 200ms. Ambos canales visibles con colores distintos en http://localhost:1880/ui.
**Siguiente acción:** Agregar botones de calibración BLANCO/NEGRO y cálculo de umbral.

---

### Entrada 4
**Fecha/Hora:** 2026-02-25 22:00
**Actividad:** Implementación de botones de calibración en Node-RED (Capturar BLANCO, Capturar NEGRO, Calcular Umbral).
**Decisión técnica:** El umbral se calculó como punto medio: thr = (min_line + max_floor) / 2. Este método es reproducible y no requiere ajuste subjetivo. Los parámetros se guardan en calibration_params.json.
**Resultado/Evidencia:** Botones funcionan correctamente. Superficie blanca registra max_floor ~3800, superficie negra registra min_line ~400. Umbral calculado: ~2100.
**Siguiente acción:** Verificar exportación de parámetros y agregar indicador LINEA/NO LINEA.

---

### Entrada 5 — INCIDENTE
**Fecha/Hora:** 2026-02-25 22:30
**Actividad:** Prueba de estabilidad continua durante 10 minutos.
**Decisión técnica:** Se detectó que el nodo serial de Node-RED perdía conexión al reiniciar el ESP32. Se solucionó activando la opción "reconnect on error" en la configuración del nodo serialport.
**Resultado/Evidencia:** Tras el ajuste, el sistema se reconecta automáticamente en menos de 3 segundos tras cualquier reinicio del ESP32.
**Siguiente acción:** Generar CSV final con 300+ muestras y verificar columnas.

---

### Entrada 6 — INCIDENTE
**Fecha/Hora:** 2026-02-25 23:00
**Actividad:** Generación del CSV de registro con 300+ muestras y validación del pipeline completo.
**Decisión técnica:** Se detectó que algunos valores llegaban como undefined cuando el nodo function no manejaba líneas vacías del serial. Se agregó validación para descartar tramas vacías antes de parsear el JSON.
**Resultado/Evidencia:** CSV generado con 312 filas válidas, sin valores nulos. Pipeline validado de extremo a extremo.
**Siguiente acción:** Etiquetar versión v0.2 y redactar reporte final U1A6.