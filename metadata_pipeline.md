# Metadatos del Pipeline — U1A6

## Hardware
| Parámetro | Valor |
|---|---|
| Microcontrolador | ESP32 Dev Module |
| Sensores | 2x IR analógico (TCRT5000) |
| Tipo de señal | ADC 12 bits (0–4095) |
| Pines usados | GPIO32 (s1 izquierdo), GPIO35 (s2 derecho) |

## Adquisición
| Parámetro | Valor |
|---|---|
| Frecuencia de muestreo | 5 Hz (cada 200ms) |
| Baud rate | 115200 |
| Canal de telemetría | USB/Serial |

## Formato de mensaje (payload)
```
{"t":123456,"s1":1500,"s2":3800}
```
- `t`: milisegundos desde inicio del ESP32 (millis())
- `s1`: lectura ADC sensor IR izquierdo GPIO32 (0–4095)
- `s2`: lectura ADC sensor IR derecho GPIO35 (0–4095)

## Plataforma
| Componente | Versión |
|---|---|
| IDE | Visual Studio Code + PlatformIO |
| ESP32 board package | Arduino framework |
| SO | Windows 11 |

## Dashboard
| Componente | Detalle |
|---|---|
| Herramienta | Node-RED |
| Nodos usados | serial in, json, function, chart, button, text, inject |
| Módulo dashboard | node-red-dashboard |
| Módulo serial | node-red-node-serialport |
| URL dashboard | http://localhost:1880/ui |

## Calibración
| Parámetro | Descripción |
|---|---|
| min_line | Valor ADC sobre superficie negra (~400) |
| max_floor | Valor ADC sobre superficie blanca (~3800) |
| umbral (thr) | Punto medio: (min_line + max_floor) / 2 (~2100) |