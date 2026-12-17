# Antena GPS NMEA 2000

Projeto de protótipo para receber NMEA0183 de um receptor GPS e transmitir
posição e navegação como PGNs NMEA 2000 pela rede CAN.

## Versão principal: ESP32

A implementação para ESP32-WROOM-32 + transceptor SN65HVD230 está na pasta
[`Antena_GPS_ESP32_NMEA2000`](Antena_GPS_ESP32_NMEA2000/README.md). Ela inclui o
sketch, pinagem, configuração e dependências necessárias.

## Guia rápido de teste

### Componentes

- ESP32-WROOM-32 / DOIT DevKit V1 clássico
- Receptor GPS com saída serial NMEA0183
- Transceptor SN65HVD230 de 3,3 V
- Cabo USB e, para observar o barramento, analisador CAN ou outro dispositivo NMEA 2000

### Ligações

| Sinal | Conexão |
|---|---|
| GPS TX | ESP32 GPIO17 (RX da UART2) |
| GPS RX (opcional) | ESP32 GPIO5 (TX da UART2) |
| GPS GND | ESP32 GND |
| ESP32 GPIO16 (CAN TX) | SN65HVD230 TXD/CTX |
| ESP32 GPIO4 (CAN RX) | SN65HVD230 RXD/CRX |
| ESP32 3V3 e GND | SN65HVD230 VCC e GND |
| SN65HVD230 CANH/CANL | CAN-H/CAN-L do barramento de teste |

Se a saída TX do GPS trabalhar em 5 V, adapte o nível lógico antes de ligar ao
GPIO17 do ESP32. Para o primeiro teste, use uma rede CAN de bancada terminada
corretamente; o SN65HVD230 simples não fornece isolamento para instalação a bordo.

### Preparar e gravar

1. No Arduino IDE, instale o pacote de placas **esp32 by Espressif Systems**.
2. As bibliotecas **NMEA2000**, **NMEA2000_esp32** e **NMEA0183** já estão
   incluídas na pasta [`libraries`](libraries/README.md). Siga o guia para
   disponibilizá-las ao Arduino IDE.
3. Abra `Antena_GPS_ESP32_NMEA2000/Antena_GPS_ESP32_NMEA2000.ino`.
4. Selecione **ESP32 Dev Module** (ou a DOIT DevKit V1 equivalente) e a porta USB.
5. Confirme `GPS_BAUD` no sketch. A configuração inicial é 4800 baud; altere se o
   receptor GPS usar outra velocidade.
6. Compile e grave o sketch. Aguarde o GPS obter fix válido.

### Confirmar os dados

Com o ESP32 ligado ao analisador CAN/receptor NMEA 2000, procure os PGNs:

- **129025** — posição
- **129026** — curso e velocidade
- **129029** — dados GNSS, incluindo altitude, satélites e HDOP

129025/129026 dependem de uma sentença RMC válida (`status A`). 129029 também
requer uma sentença GGA com fix e data RMC recebida. Se nada aparecer, confirme
baud/pinos UART, fix do GPS, 250 kbit/s no analisador e CAN-H/CAN-L.

**Segurança elétrica:** não ligue o fio NET-S (+12 V, geralmente vermelho) ao
ESP32 ou ao SN65HVD230. Não conecte este transceptor sem isolamento diretamente
à rede elétrica de uma embarcação; use uma interface protegida e isolada para
esse uso.

## Sketch de referência: Nano + MCP2515

`ARDUINO_NANO_LOTE_3_NMEA2000.ino` é a implementação anterior baseada em Nano e
MCP2515/TJA1050. Ela foi mantida como referência de hardware e de evolução do
projeto; para a nova montagem, use a versão ESP32 descrita acima.

## Observação

Este repositório contém firmware de protótipo. A instalação numa rede de
embarcação requer validar alimentação, proteção/isolamento da interface CAN e
os requisitos aplicáveis de certificação NMEA 2000.
