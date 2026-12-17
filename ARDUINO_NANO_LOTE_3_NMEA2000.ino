/*
  Conversor NMEA0183 -> NMEA2000 (rede CAN)
  Base: ARDUINO_NANO_LOTE_3.ino (leitura GPS via SoftwareSerial)
  Hardware: Arduino Nano + módulo CAN MCP2515/TJA1050 (cristal 8MHz confirmado)

  IMPORTANTE - troca de biblioteca:
  O sketch original usava a lib "NMEA0183.h" da hwhardsoft/Zihatec (classe NMEA0183,
  métodos update()/getSentence()/getFields()), que só VALIDA o checksum da sentença,
  sem decodificar os campos (lat/lon/SOG/COG). Para montar os PGNs do NMEA2000
  precisamos dos valores decodificados, então aqui trocamos para a lib NMEA0183
  do ttlappalainen (classe tNMEA0183 + NMEA0183Messages.h), que já tem funções
  prontas de parse (NMEA0183ParseRMC_nc, NMEA0183ParseGGA_nc) e integra direto
  com a lib NMEA2000 do mesmo autor. Não há conflito de nomes entre as duas libs.

  Bibliotecas necessárias (Arduino IDE > Sketch > Incluir biblioteca > Add .ZIP):
    - NMEA0183   (github.com/ttlappalainen/NMEA0183)
    - NMEA2000   (github.com/ttlappalainen/NMEA2000)
    - NMEA2000_mcp (github.com/ttlappalainen/NMEA2000_mcp)
    - mcp_can    (github.com/ttlappalainen/CAN_BUS_Shield  <- fork do autor, não o Seeed original)

  ATENÇÃO - RAM do Nano (ATmega328P, 2KB):
  A documentação oficial da lib NMEA2000 avisa que, mesmo com buffers reduzidos,
  a biblioteca sozinha consome quase toda a RAM disponível num chip de 2KB.
  Este sketch já reduz os buffers (linhas SetN2kCANMsgBufSize/SetN2kCANSendFrameBufSize)
  pra sobrar espaço pro seu código. Se notar travamentos, instabilidade ou reset,
  isso é sinal de estouro de RAM - nesse caso migrar pra um Arduino Mega ou ESP32
  resolve com folga.

  Pinagem SPI do módulo MCP2515 no Nano (padrão, ajuste se for diferente):
    VCC  -> 5V
    GND  -> GND
    CS   -> D10
    SO   -> D12 (MISO)
    SI   -> D11 (MOSI)
    SCK  -> D13
    INT  -> D2

  O GPS (SoftwareSerial) foi realocado para D4/D5, já que D2/D3 agora são
  usados pelo INT do CAN e (D3 fica livre, mas D2 é obrigatório pro INT).
*/

#include <SPI.h>
#include <SoftwareSerial.h>

// ---- Configuração do driver CAN (MCP2515 + TJA1050, cristal 8MHz) ----
#define N2k_SPI_CS_PIN   10   // Chip Select do módulo CAN
#define N2k_CAN_INT_PIN  2    // Pino de interrupção do módulo CAN
#define USE_MCP_CAN_CLOCK_SET 8   // Cristal do módulo = 8MHz (confirmado)
#define USE_N2K_CAN 1             // Força uso do driver mcp_can
#define GPS_BAUD 4800             // Baud rate da base gps_nmea0183.ino

#include <N2kMsg.h>
#include <NMEA2000.h>
#include <N2kMessages.h>
#include <NMEA2000_CAN.h>   // escolhe automaticamente o driver certo (mcp_can, no caso)

#include <NMEA0183.h>
#include <NMEA0183Msg.h>
#include <NMEA0183Messages.h>

// ---- Porta serial do GPS (realocada de D2/D3 para D4/D5) ----
SoftwareSerial gps(4, 5); // RX, TX

tNMEA0183 NMEA0183_GPS;

// Guarda o último fix válido pra enviar os PGNs
struct {
  bool hasFix = false;
  double latitude = 0, longitude = 0;
  double cog = 0, sog = 0;
  double gpsTime = 0;
  unsigned long daysSince1970 = 0;
} lastFix;

unsigned char sid = 0;

void HandleNMEA0183Msg(const tNMEA0183Msg &NMEA0183Msg) {
  tN2kMsg N2kMsg;

  if (NMEA0183Msg.IsMessageCode("RMC")) {
    double variation;
    char status = 'V';
    if (NMEA0183ParseRMC_nc(NMEA0183Msg, lastFix.gpsTime, status, lastFix.latitude, lastFix.longitude,
                             lastFix.cog, lastFix.sog, lastFix.daysSince1970, variation)) {
      lastFix.hasFix = (status == 'A');
      if (!lastFix.hasFix) return;

      // PGN 129025 - Position, Rapid Update
      SetN2kLatLonRapid(N2kMsg, lastFix.latitude, lastFix.longitude);
      NMEA2000.SendMsg(N2kMsg);

      // PGN 129026 - COG & SOG, Rapid Update
      SetN2kCOGSOGRapid(N2kMsg, sid, N2khr_true, lastFix.cog, lastFix.sog);
      NMEA2000.SendMsg(N2kMsg);

      sid++;
    }
    return;
  }

  if (NMEA0183Msg.IsMessageCode("GGA")) {
    double gpsTime, latitude, longitude, hdop, altitude, geoidalSeparation, dgpsAge;
    int quality, satCount, dgpsRefStation;

    if (NMEA0183ParseGGA_nc(NMEA0183Msg, gpsTime, latitude, longitude, quality, satCount,
                             hdop, altitude, geoidalSeparation, dgpsAge, dgpsRefStation) &&
        lastFix.hasFix && lastFix.daysSince1970 > 0 && quality > 0) {

      // O indicador de qualidade 2 no GGA significa fix diferencial (DGPS).
      tN2kGNSSmethod method = (quality == 2) ? N2kGNSSm_DGNSS : N2kGNSSm_GNSSfix;

      // PGN 129029 - GNSS Position Data (fix completo: altitude, satélites, HDOP)
      SetN2kGNSS(N2kMsg, sid, (uint16_t)lastFix.daysSince1970, gpsTime, latitude, longitude, altitude,
                 N2kGNSSt_GPS, method,
                 satCount, hdop);
      NMEA2000.SendMsg(N2kMsg);

      sid++;
    }
  }
}

void setup() {
  Serial.begin(115200);
  gps.begin(GPS_BAUD);

  // ---- Identificação do dispositivo NMEA2000 ----
  NMEA2000.SetProductInformation(
    "00000001",              // número de série
    100,                     // código do produto
    "GPS NMEA0183->N2k",     // nome do modelo
    "1.0.0 (2026-07-24)",    // versão do software
    "1.0.0"                  // versão do modelo
  );

  NMEA2000.SetDeviceInformation(
    1,     // número único do dispositivo
    145,   // função do dispositivo = GPS (ver tabela NMEA de function codes)
    60,    // classe do dispositivo = Navigation
    2046   // código de fabricante livre
  );

  // Reduz buffers para caber na RAM do Nano (2KB)
  NMEA2000.SetN2kCANMsgBufSize(2);
  NMEA2000.SetN2kCANSendFrameBufSize(15);

  NMEA2000.SetMode(tNMEA2000::N2km_NodeOnly, 25);
  NMEA2000.Open();

  NMEA0183_GPS.SetMessageStream(&gps);
  NMEA0183_GPS.SetMsgHandler(HandleNMEA0183Msg);
  NMEA0183_GPS.Open();

  Serial.println("NMEA0183 -> NMEA2000 ativo");
}

void loop() {
  NMEA2000.ParseMessages();
  NMEA0183_GPS.ParseMessages();
}
