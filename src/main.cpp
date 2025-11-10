#include <BluetoothSerial.h>
#include "DHT.h"
#include <ArduinoJson.h>
#define DHTPIN 4
#define DHTTYPE DHT22

BluetoothSerial BT;
DHT dht(DHTPIN, DHTTYPE);

uint8_t endSlave[] = {0x14, 0x33, 0x5C, 0x52, 0x08, 0x76};

bool primeiraLeitura = true;
float ultimaHumidade;
float ultimaTemp;

unsigned long ultimaLeituraMillis = 0;
const unsigned long intervaloLeitura = 500; 

void setup() {
  Serial.begin(9600);
  Serial.println(F("Iniciando DHT22 e Bluetooth..."));
  dht.begin();

  if (BT.begin("EspSamuelEvan", true)) {
    Serial.println("Bluetooth iniciado (MASTER)");
  } else {
    Serial.println("Erro ao iniciar Bluetooth");
    while (true);
  }

  Serial.print("Tentando conectar ao slave: ");
 // Serial.println("14:33:5C:51:F7:3A");

  if (BT.connect(endSlave)) {
    Serial.println("Conectado com sucesso ao slave!");
  } else {
    Serial.println("Falha na conexão — verifique se o slave está ligado e emparelhado.");
  }
}

void loop() {
  unsigned long agora = millis();
  if (agora - ultimaLeituraMillis >= intervaloLeitura) {
    ultimaLeituraMillis = agora;

    float umidade = dht.readHumidity();
    float temperaturaC = dht.readTemperature();
    float fahrenheit = dht.readTemperature(true);

    if (isnan(umidade) || isnan(temperaturaC) || isnan(fahrenheit)) {
      Serial.println(F("Falha ao ler o sensor DHT!"));
      return;
    }

    Serial.print(F("Umidade: "));
    Serial.print(umidade);
    Serial.print(F("% Temperatura: "));
    Serial.print(temperaturaC);
    Serial.print(F("°C "));
    Serial.print(fahrenheit);
    Serial.println(F("°F"));

    if (primeiraLeitura || umidade != ultimaHumidade || temperaturaC != ultimaTemp) {
    JsonDocument doc;
      doc["umidade"] = umidade;
      doc["temperaturaC"] =  temperaturaC;
      doc["fahrenheit"] = fahrenheit;
    String JsonString;

    serializeJson(doc, JsonString);

      BT.println(JsonString);
      ultimaHumidade = umidade;
      ultimaTemp = temperaturaC;
      primeiraLeitura = false;
    }
  }
}