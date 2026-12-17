/*
  Antena GPS NMEA 2000
  Hardware alvo: ESP32-WROOM-32 / DOIT DevKit V1 + GPS UART + SN65HVD230

  O GPS continua entrando por NMEA0183 serial. O ESP32 converte os dados para
  PGNs NMEA 2000 e transmite pelo controlador TWAI integrado e pelo transceptor.

  GPS TX -> ESP32 GPIO17 (RX da UART2)
  GPS RX <- ESP32 GPIO5  (TX da UART2; opcional, se o GPS aceitar configuração)
  GPS GND -> ESP32 GND

  SN65HVD230:
  ESP32 GPIO16 (TWAI TX) -> TXD/CTX
  ESP32 GPIO4  (TWAI RX) <- RXD/CRX
  ESP32 3V3 -> VCC; ESP32 GND -> GND
  CANH -> NMEA 2000 NET-H; CANL -> NMEA 2000 NET-L

  Use o baud rate real do receptor GPS em GPS_BAUD. A base original usava 4800.
*/

#include <Arduino.h>

// GPIOs CAN padrão da biblioteca NMEA2000_esp32; podem ser alterados.
#define ESP32_CAN_TX_PIN GPIO_NUM_16
#define ESP32_CAN_RX_PIN GPIO_NUM_4

#include <N2kMsg.h>
#include <NMEA2000.h>
#include <N2kMessages.h>
#include <NMEA2000_CAN.h>

#include <NMEA0183.h>
#include <NMEA0183Msg.h>
#include <NMEA0183Messages.h>

#define GPS_BAUD 4800
#define GPS_RX_PIN 17
#define GPS_TX_PIN 5

HardwareSerial GPSSerial(2);
tNMEA0183 GPSNMEA;

struct GPSFix {
  bool valid = false;
  double latitude = 0.0;
  double longitude = 0.0;
  double cog = 0.0;             // radians, conforme parser NMEA0183
  double sog = 0.0;             // m/s, conforme parser NMEA0183
  double secondsSinceMidnight = 0.0;
  unsigned long daysSince1970 = 0;
} fix;

uint8_t sid = 0;

void HandleNMEA0183Message(const tNMEA0183Msg &message) {
  tN2kMsg n2kMessage;

  if (message.IsMessageCode("RMC")) {
    double variation = 0.0;
    char status = 'V';

    if (!NMEA0183ParseRMC_nc(message, fix.secondsSinceMidnight, status,
                              fix.latitude, fix.longitude, fix.cog, fix.sog,
                              fix.daysSince1970, variation)) {
      return;
    }

    fix.valid = (status == 'A');
    if (!fix.valid) return;

    SetN2kLatLonRapid(n2kMessage, fix.latitude, fix.longitude);
    NMEA2000.SendMsg(n2kMessage);

    SetN2kCOGSOGRapid(n2kMessage, sid, N2khr_true, fix.cog, fix.sog);
    NMEA2000.SendMsg(n2kMessage);
    ++sid;
    return;
  }

  if (message.IsMessageCode("GGA")) {
    double gpsTime = 0.0;
    double latitude = 0.0;
    double longitude = 0.0;
    double hdop = 0.0;
    double altitude = 0.0;
    double geoidalSeparation = 0.0;
    double dgpsAge = 0.0;
    int quality = 0;
    int satelliteCount = 0;
    int dgpsReferenceStation = 0;

    const bool parsed = NMEA0183ParseGGA_nc(
      message, gpsTime, latitude, longitude, quality, satelliteCount,
      hdop, altitude, geoidalSeparation, dgpsAge, dgpsReferenceStation);

    // RMC fornece data e status; GGA fornece altitude, satélites e HDOP.
    if (!parsed || !fix.valid || fix.daysSince1970 == 0 || quality <= 0) return;

    const tN2kGNSSmethod method =
      (quality == 2) ? N2kGNSSm_DGNSS : N2kGNSSm_GNSSfix;

    SetN2kGNSS(n2kMessage, sid, (uint16_t)fix.daysSince1970, gpsTime,
               latitude, longitude, altitude, N2kGNSSt_GPS, method,
               (uint8_t)satelliteCount, hdop);
    NMEA2000.SendMsg(n2kMessage);
    ++sid;
  }
}

void setup() {
  Serial.begin(115200);

  // Configure antes de Open() para reservar buffers menores e previsíveis.
  NMEA2000.SetN2kCANMsgBufSize(8);
  NMEA2000.SetN2kCANSendFrameBufSize(16);

  NMEA2000.SetProductInformation(
    "00000001",             // serial local do protótipo
    100,                     // código temporário de produto
    "Antena GPS NMEA2000",  // nome/modelo mostrado na rede
    "0.1.0",                // versão do firmware
    "Protótipo 1.0"
  );

  // Valores para protótipo. Para produto comercial, use códigos atribuídos.
  NMEA2000.SetDeviceInformation(
    1,     // instância do dispositivo
    145,   // função GPS
    60,    // classe de navegação
    2046   // placeholder de fabricante; substituir antes de comercializar
  );

  NMEA2000.SetMode(tNMEA2000::N2km_NodeOnly, 25);
  NMEA2000.Open();

  GPSSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  GPSNMEA.SetMessageStream(&GPSSerial);
  GPSNMEA.SetMsgHandler(HandleNMEA0183Message);
  GPSNMEA.Open();

  Serial.println("Antena GPS NMEA 2000 iniciada");
}

void loop() {
  NMEA2000.ParseMessages();
  GPSNMEA.ParseMessages();
}
