# Bibliotecas incluídas

As três dependências do sketch ESP32 foram copiadas dos repositórios oficiais
de Timo Lappalainen. Os diretórios contêm o código-fonte, `library.properties`
e os arquivos de licença/atribuição publicados pelos autores.

| Biblioteca | Versão | Repositório oficial |
|---|---:|---|
| NMEA2000 | 4.25.1 | https://github.com/ttlappalainen/NMEA2000 |
| NMEA2000_esp32 | 1.0.3 | https://github.com/ttlappalainen/NMEA2000_esp32 |
| NMEA0183 | 1.10.1 | https://github.com/ttlappalainen/NMEA0183 |

As cópias estão fixadas nestes commits para que todos possam reproduzir o teste:

- NMEA2000: `eecaea54bbbac0641d88d565f31ac9b9675cb0dd`
- NMEA2000_esp32: `15cc30887f0e629fbee0821c5b1de03d130728ac`
- NMEA0183: `f53d33e22c4f5da6528355bb3c2ae26f2ee0204e`

## Usar no Arduino IDE

O IDE encontra bibliotecas instaladas na pasta `libraries` do Sketchbook. Para
usar as cópias deste projeto:

1. No Arduino IDE, abra **File > Preferences** e veja o caminho de **Sketchbook
   location**.
2. Copie as pastas `NMEA2000`, `NMEA2000_esp32` e `NMEA0183` deste diretório
   para `<Sketchbook location>\\libraries`. Preserve os nomes das pastas.
3. Reinicie o Arduino IDE e abra
   `Antena_GPS_ESP32_NMEA2000/Antena_GPS_ESP32_NMEA2000.ino`.

Também é possível definir a raiz deste projeto como **Sketchbook location**;
nesse caso, as bibliotecas desta pasta serão encontradas sem copiá-las.

O pacote de placa **esp32 by Espressif Systems** não é uma biblioteca e deve ser
instalado pelo Boards Manager.

## Licenças

Os três projetos upstream publicam licença MIT. Os textos de licença e autoria
foram mantidos nos `README` incluídos em cada pasta. Consulte esses arquivos
antes de redistribuir alterações nas bibliotecas.
