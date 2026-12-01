#define ACS_PIN 34
#define ZMPT_PIN 35

const int SAMPLES = 2000;

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);

  delay(1000);

  Serial.println("================================");
  Serial.println("ESP32 SENSOR BASELINE TEST");
  Serial.println("No AC load should be connected");
  Serial.println("================================");
}

void loop() {

  long acsSum = 0;
  long zmptSum = 0;

  int acsMin = 4095;
  int acsMax = 0;

  int zmptMin = 4095;
  int zmptMax = 0;

  for (int i = 0; i < SAMPLES; i++) {

    int acsRaw = analogRead(ACS_PIN);
    int zmptRaw = analogRead(ZMPT_PIN);

    acsSum += acsRaw;
    zmptSum += zmptRaw;

    if (acsRaw < acsMin) acsMin = acsRaw;
    if (acsRaw > acsMax) acsMax = acsRaw;

    if (zmptRaw < zmptMin) zmptMin = zmptRaw;
    if (zmptRaw > zmptMax) zmptMax = zmptRaw;

    delayMicroseconds(100);
  }

  float acsAverage = (float)acsSum / SAMPLES;
  float zmptAverage = (float)zmptSum / SAMPLES;

  Serial.println();
  Serial.println("--------------------------------");

  Serial.print("ACS712 Average ADC: ");
  Serial.println(acsAverage, 2);

  Serial.print("ACS712 Min ADC: ");
  Serial.println(acsMin);

  Serial.print("ACS712 Max ADC: ");
  Serial.println(acsMax);

  Serial.println();

  Serial.print("ZMPT101B Average ADC: ");
  Serial.println(zmptAverage, 2);

  Serial.print("ZMPT101B Min ADC: ");
  Serial.println(zmptMin);

  Serial.print("ZMPT101B Max ADC: ");
  Serial.println(zmptMax);

  delay(1000);
}