#define ACS_PIN 34

const int SAMPLES = 1000;

// Your measured zero-current baseline
const float ZERO_OFFSET_ADC = 3026.0;

// ACS712 5A sensitivity
// Approximately 185 mV per Amp
const float ACS_SENSITIVITY = 0.185;

// ESP32 ADC
const float ADC_REF = 3.3;
const float ADC_MAX = 4095.0;

void setup() {

  Serial.begin(115200);

  analogReadResolution(12);

  delay(1000);

  Serial.println("================================");
  Serial.println("ACS712 DC CURRENT TEST");
  Serial.println("================================");
}

void loop() {

  long sum = 0;

  int minimum = 4095;
  int maximum = 0;

  for (int i = 0; i < SAMPLES; i++) {

    int raw = analogRead(ACS_PIN);

    sum += raw;

    if (raw < minimum)
      minimum = raw;

    if (raw > maximum)
      maximum = raw;

    delayMicroseconds(100);
  }

  float averageADC = (float)sum / SAMPLES;

  // Difference from zero-current output
  float deltaADC = averageADC - ZERO_OFFSET_ADC;

  // Convert ADC counts to voltage
  float deltaVoltage =
      deltaADC * ADC_REF / ADC_MAX;

  // Convert sensor voltage to current
  float current =
      deltaVoltage / ACS_SENSITIVITY;

  Serial.println("--------------------------------");

  Serial.print("Average ADC: ");
  Serial.println(averageADC, 2);

  Serial.print("ADC Range: ");
  Serial.print(minimum);
  Serial.print(" - ");
  Serial.println(maximum);

  Serial.print("Delta ADC: ");
  Serial.println(deltaADC, 2);

  Serial.print("Current: ");
  Serial.print(current, 3);
  Serial.println(" A");

  Serial.print("Current: ");
  Serial.print(current * 1000.0, 1);
  Serial.println(" mA");

  delay(1000);
}