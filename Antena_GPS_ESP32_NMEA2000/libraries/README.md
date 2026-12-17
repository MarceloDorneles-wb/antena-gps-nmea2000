# Dependências Arduino

Instale estas bibliotecas pelo Library Manager ou pelo ZIP oficial do repositório:

1. **NMEA2000** — https://github.com/ttlappalainen/NMEA2000
2. **NMEA2000_esp32** — https://github.com/ttlappalainen/NMEA2000_esp32
3. **NMEA0183** — https://github.com/ttlappalainen/NMEA0183

`NMEA2000_CAN.h` seleciona o driver ESP32 quando o alvo é um ESP32 suportado.
Não instale o driver MCP2515 para este hardware: o projeto usa o controlador CAN
integrado do ESP32 e um transceptor SN65HVD230.

Também instale o pacote de placas **esp32 by Espressif Systems** no Arduino IDE.
As bibliotecas e o core de placa são dependências externas e não foram copiados
para esta pasta.
