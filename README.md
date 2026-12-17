# Antena GPS NMEA 2000

Projeto de protótipo para receber NMEA0183 de um receptor GPS e transmitir
posição e navegação como PGNs NMEA 2000 pela rede CAN.

## Versão principal: ESP32

A implementação para ESP32-WROOM-32 + transceptor SN65HVD230 está na pasta
[`Antena_GPS_ESP32_NMEA2000`](Antena_GPS_ESP32_NMEA2000/README.md). Ela inclui o
sketch, pinagem, configuração e dependências necessárias.

## Sketch de referência: Nano + MCP2515

`ARDUINO_NANO_LOTE_3_NMEA2000.ino` é a implementação anterior baseada em Nano e
MCP2515/TJA1050. Ela foi mantida como referência de hardware e de evolução do
projeto; para a nova montagem, use a versão ESP32 descrita acima.

## Observação

Este repositório contém firmware de protótipo. A instalação numa rede de
embarcação requer validar alimentação, proteção/isolamento da interface CAN e
os requisitos aplicáveis de certificação NMEA 2000.
