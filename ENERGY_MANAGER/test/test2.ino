#define ACS_PIN 34
#define ZMPT_PIN 35

const int SAMPLES = 2000;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  delay(1000);

  Serial.println("================================");
  Serial.println("AC SENSOR RMS TEST");
  Serial.println("NO MAINS CONNECTED");
  Serial.println("================================");
}

void loop() {

  double acsSum = 0;
  double zmptSum = 0;

  // First find the DC midpoint of each sensor
  for (int i = 0; i < SAMPLES; i++) {
    acsSum += analogRead(ACS_PIN);
    zmptSum += analogRead(ZMPT_PIN);
    delayMicroseconds(100);
  }

  double acsOffset = acsSum / SAMPLES;
  double zmptOffset = zmptSum / SAMPLES;

  // Now calculate AC variation around that midpoint
  double acsSquareSum = 0;
  double zmptSquareSum = 0;

  int acsMin = 4095;
  int acsMax = 0;

  int zmptMin = 4095;
  int zmptMax = 0;

  for (int i = 0; i < SAMPLES; i++) {

    int acsRaw = analogRead(ACS_PIN);
    int zmptRaw = analogRead(ZMPT_PIN);

    double acsAC = acsRaw - acsOffset;
    double zmptAC = zmptRaw - zmptOffset;

    acsSquareSum += acsAC * acsAC;
    zmptSquareSum += zmptAC * zmptAC;

    if (acsRaw < acsMin) acsMin = acsRaw;
    if (acsRaw > acsMax) acsMax = acsRaw;

    if (zmptRaw < zmptMin) zmptMin = zmptRaw;
    if (zmptRaw > zmptMax) zmptMax = zmptRaw;

    delayMicroseconds(100);
  }

  double acsRMS =
      sqrt(acsSquareSum / SAMPLES);

  double zmptRMS =
      sqrt(zmptSquareSum / SAMPLES);

  Serial.println();
  Serial.println("--------------------------------");

  Serial.print("ACS712 Offset ADC: ");
  Serial.println(acsOffset, 2);

  Serial.print("ACS712 RMS Noise ADC: ");
  Serial.println(acsRMS, 2);

  Serial.print("ACS712 Range: ");
  Serial.print(acsMin);
  Serial.print(" - ");
  Serial.println(acsMax);

  Serial.println();

  Serial.print("ZMPT101B Offset ADC: ");
  Serial.println(zmptOffset, 2);

  Serial.print("ZMPT101B RMS Noise ADC: ");
  Serial.println(zmptRMS, 2);

  Serial.print("ZMPT101B Range: ");
  Serial.print(zmptMin);
  Serial.print(" - ");
  Serial.println(zmptMax);

  delay(1000);
}