#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_BMP280.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 4

Adafruit_ADS1115 ads;
Adafruit_BMP280 bmp;
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// kalibrasyon degerleri (gecici)
float sifirOffset_mV = 0.0;
const float SENSITIVITY_mV_kPa = 1.25;
const float KPA_TO_CM_H2O = 10.197;
bool bmpAktif = false;

void setup() {
  Serial.begin(115200);
  delay(500);
  Wire.begin(21, 22);

  if (!ads.begin()) {
    Serial.println("HATA: ADS1115 bulunamadi!");
    while (1);
  }
  ads.setGain(GAIN_SIXTEEN); // 16x kazanc, 0.0078125 mV/bit

  if (bmp.begin(0x76) || bmp.begin(0x77)) {
    bmpAktif = true;
  }

  sensors.begin();

  Serial.println("SISTEM HAZIR (A1-A3 Diferansiyel)");
  Serial.println("Sifirlamak icin '0' gonder");
}

void loop() {
  if (Serial.available() > 0) {
    char komut = Serial.read();
    if (komut == '0') {
      int16_t ham = ads.readADC_Differential_1_3();
      sifirOffset_mV = ham * 0.0078125;
      Serial.println("SIFIR KALIBRASYONU YAPILDI");
      Serial.print("Offset: "); Serial.print(sifirOffset_mV, 3); Serial.println(" mV");
    }
  }

  // basinc okuma (A1-A3 diferansiyel)
  int16_t adc = ads.readADC_Differential_1_3();
  float fark_mV = (adc * 0.0078125) - sifirOffset_mV;
  float kPa = fark_mV / SENSITIVITY_mV_kPa;
  float hf_cm = kPa * KPA_TO_CM_H2O;

  // sicaklik okuma
  sensors.requestTemperatures();
  float sicaklikC = sensors.getTempCByIndex(0);
  if (sicaklikC == DEVICE_DISCONNECTED_C || sicaklikC < -50)
    sicaklikC = 25.0;

  // TDS okuma (A0)
  ads.setGain(GAIN_ONE);
  int16_t adc0 = ads.readADC_SingleEnded(0);
  ads.setGain(GAIN_SIXTEEN);
  float voltaj = adc0 * 0.000125;
  if (voltaj < 0) voltaj = 0;
  float kompVoltaj = voltaj / (1.0 + 0.02 * (sicaklikC - 25.0));
  float tds_ppm = (133.42 * pow(kompVoltaj, 3) - 255.86 * pow(kompVoltaj, 2) + 857.39 * kompVoltaj) * 0.5;
  if (tds_ppm < 0) tds_ppm = 0;

  // atmosfer basinci
  float atm_hPa = bmpAktif ? (bmp.readPressure() / 100.0F) : 0.0;

  Serial.print("Fark: "); Serial.print(fark_mV, 3);
  Serial.print(" mV | kPa: "); Serial.print(kPa, 2);
  Serial.print(" | hf: "); Serial.print(hf_cm, 2);
  Serial.print(" cmH2O | T: "); Serial.print(sicaklikC, 1);
  Serial.print(" C | TDS: "); Serial.print(tds_ppm, 1);
  Serial.print(" ppm | Atm: "); Serial.print(atm_hPa, 1);
  Serial.println(" hPa");

  delay(500);
}
