# ESP32 - Escáner BLE con clasificación de tipo de dispositivo

Este proyecto implementa en el ESP32 un escáner de dispositivos BLE cercanos,
clasificando el tipo de equipo electrónico (smartphone, audífonos, smartwatch, etc.)
a partir del nombre de los dispositivos detectados.

## Hardware

- Placa ESP32 DevKit.
- Cable USB de programación.
- (Opcional) Celular Android con app de terminal Bluetooth (p.ej. *Serial Bluetooth Terminal*).

## Funcionamiento

1. El ESP32 inicia un escaneo BLE de 5 segundos.
2. Para cada dispositivo encontrado:
   - Obtiene nombre, dirección MAC y RSSI.
   - Estima el tipo de dispositivo según palabras clave en el nombre.
   - Imprime la información por el Monitor Serial.
   - Envía la misma información por Bluetooth clásico (SPP) al celular.

## Uso

1. Cargar `src/main.ino` al ESP32 con Arduino IDE.
2. Abrir el Monitor Serial a 115200 baudios.
3. Emparejar el celular con `ESP32_Scanner`.
4. Abrir una app de terminal Bluetooth y conectarse al dispositivo.
5. Observar la lista de dispositivos y su tipo estimado.

## Conversación complementaria

Ver detalles de diseño y explicación en la conversación con la IA:
[Conversación complementaria](PON_AQUI_EL_ENLACE_QUE_GENERES_EN_CHATGPT)

## Capturas de funcionamiento

Ver la carpeta `img/` con ejemplos de:
- Monitor Serial mostrando dispositivos detectados.
- Pantalla de la app de terminal Bluetooth en el celular.
- Fotografía del montaje del ESP32 funcionando.
