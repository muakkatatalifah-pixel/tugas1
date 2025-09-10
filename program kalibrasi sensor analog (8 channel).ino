// Pin sensor
const int sensorPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
int sensorValues[8];

int minSensorValue[8];
int maxSensorValue[8];
int threshold[8];

void setup() {
  Serial.begin(9600);
  // Set pin sensor sebagai input
  for (int i = 0; i < 8; i++) {
    pinMode(sensorPins[i], INPUT);
  }
}

void kalibrasi_sensor()
{
// Fungsi kalibrasi otomatis
  Serial.println("Kalibrasi sensor dimulai...");
  for (int i = 0; i < 8; i++) {
    minSensorValue[i] = 1023;  // Nilai tertinggi untuk analog input
    maxSensorValue[i] = 0;     // Nilai terendah untuk analog input
  }
  // Ambil 100 pembacaan sensor selama kalibrasi
  for (int j = 0; j < 1000; j++) {
    for (int i = 0; i < 8; i++) {
      int sensorValue = analogRead(sensorPins[i]);
      if (sensorValue < minSensorValue[i]) {
        minSensorValue[i] = sensorValue;
      }
      if (sensorValue > maxSensorValue[i]) {
        maxSensorValue[i] = sensorValue;
      }
    }
    delay(10);  // Beri waktu stabilisasi pembacaan sensor
  }

// Hitung threshold sebagai rata-rata antara nilai min dan max
  for (int i = 0; i < 8; i++) {
    threshold[i] = (minSensorValue[i] + maxSensorValue[i]) / 2;
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(" - Min: ");
    Serial.print(minSensorValue[i]);
    Serial.print(", Max: ");
    Serial.print(maxSensorValue[i]);
    Serial.print(", Threshold: ");
    Serial.println(threshold[i]);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  kalibrasi_sensor();
}