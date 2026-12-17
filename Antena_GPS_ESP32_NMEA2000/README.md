# Antena GPS NMEA 2000 (ESP32)

Protótipo que recebe sentenças NMEA0183 do receptor GPS pela UART e as publica
como PGNs padrão NMEA 2000 através do controlador TWAI integrado no ESP32 e de
um transceptor CAN SN65HVD230.

## Hardware

- ESP32-WROOM-32 / DOIT DevKit V1 (módulo clássico, não S2/S3/C3)
- Receptor GPS com saída UART NMEA0183
- Transceptor CAN SN65HVD230 alimentado em 3,3 V
- Para ligação a uma rede de barco: interface NMEA 2000 protegida e isolada é
  recomendada; este módulo simples é para protótipo/bancada.

## Ligações

| Origem | Destino |
|---|---|
| GPS TX | ESP32 GPIO17 (RX UART2) |
| GPS RX (opcional) | ESP32 GPIO5 (TX UART2) |
| GPS GND | ESP32 GND |
| ESP32 GPIO16 (TWAI TX) | SN65HVD230 TXD/CTX |
| ESP32 GPIO4 (TWAI RX) | SN65HVD230 RXD/CRX |
| ESP32 3V3 | SN65HVD230 VCC |
| ESP32 GND | SN65HVD230 GND |
| SN65HVD230 CANH | NMEA 2000 NET-H (branco, tipicamente) |
| SN65HVD230 CANL | NMEA 2000 NET-L (azul, tipicamente) |

O GPS continua conectado por serial; o CAN substitui apenas a saída serial como
meio de distribuição dos dados para os instrumentos NMEA 2000.

Não conecte NET-S (+12 V, normalmente vermelho) à placa ESP32 nem ao transceptor.
Confirme a pinagem do cabo por documentação/medição antes de energizar. Para um
protótipo sem isolamento, a referência elétrica e a proteção precisam ser
avaliadas antes de conectar à rede da embarcação. Não acrescente um terceiro
terminador de 120 ohms ao backbone.

## PGNs transmitidos

- 129025 — posição, atualização rápida
- 129026 — COG/SOG, atualização rápida
- 129029 — posição GNSS, data/hora, altitude, satélites e HDOP

Os dados 129025/129026 saem de RMC válido (status `A`). O PGN 129029 só sai
quando RMC e GGA indicam fix e a data foi recebida.

## Bibliotecas e instalação

As dependências NMEA2000, NMEA2000_esp32 e NMEA0183 estão incluídas na pasta
[`libraries`](../libraries/README.md), junto com instruções para disponibilizá-las
ao Arduino IDE. Também instale o pacote **esp32 by Espressif Systems** pelo Board
Manager. Abra `Antena_GPS_ESP32_NMEA2000.ino`, selecione uma placa ESP32 WROOM
compatível e ajuste `GPS_BAUD` se o receptor usar outra velocidade.

O sketch foi preparado para protótipo. Os códigos de fabricante/produto são
placeholders; não anuncie o dispositivo como certificado NMEA 2000 sem cumprir
os requisitos da NMEA.
