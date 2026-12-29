# ESP32-S3 Gamepad Bridge

Projeto experimental para receber comandos de um joystick USB GIP e retransmiti-los por Bluetooth Low Energy para computadores e Android.

Placa: ESP32-S3-N16R8 (16 MiB Flash, 8 MiB PSRAM). Primeiro objetivo: diagnóstico USB GIP pela UART, **sem vibração e sem BLE**. O firmware desta etapa não é ainda um gamepad sem fio.

- `main`: integração estável; nenhum merge automático.
- `develop`: integração de desenvolvimento.
- `feature/gip-host`: primeiro candidato de diagnóstico.

Evidência prévia: identificação USB GIP 11C1:2001 (interface FF:47:D0) no Windows; comunicação UART com a placa confirmada. A alimentação VBUS e a comunicação física do joystick com o ESP32 permanecem pendentes.

Não conecte fontes concorrentes, nem um periférico sem VBUS adequado. A gravação altera a Flash. Use o binário e o SHA-256 da execução de CI correspondente.
