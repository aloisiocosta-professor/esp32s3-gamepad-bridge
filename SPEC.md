# Especificação J03 — candidato v0.1.0-dev

## Objetivo
Diagnosticar o joystick USB GIP (11C1:2001) ao atuar como USB Host no ESP32-S3. Este firmware não implementa Bluetooth.

| ID | Requisito | Evidência de aceitação |
|---|---|---|
| J03-01 | Compilar para ESP32-S3 usando ESP-IDF 5.5.2 e Xbox Host 1.6.1 | CI exit 0 |
| J03-02 | Gerar imagem completa com bootloader, tabela e aplicação | Manifesto de flash, verificação de offsets e SHA-256 |
| J03-03 | Inicializar UART0 a 115200 e USB Host | J03_READY no log físico sem joystick |
| J03-04 | Detectar controlador GIP | J03_CONNECTED protocol=GIP vid=11c1 pid=2001 target=1 |
| J03-05 | Registrar botões e seis eixos normalizados | Eventos J03_STATE durante operação manual |
| J03-06 | Detectar desconexão e reconexão | J03_DISCONNECTED seguido de J03_CONNECTED |
| J03-07 | Não acionar vibração deliberadamente | Revisão do código do aplicativo; verificar em hardware |

A fila de tamanho 1 mantém a leitura mais recente, podendo coalescer eventos. Não é um teste de latência ou perda de eventos.

## Pré-condições de hardware
COM/UART para monitoramento; porta USB nativa em modo Host, adaptador sem obstrução e alimentação VBUS de 5 V adequada e protegida. Não há autorização de conexão elétrica pelo firmware; validar a alimentação e a corrente disponível antes de conectar o joystick.
