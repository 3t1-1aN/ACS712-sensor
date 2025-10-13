// ACS723LLC-05AB current sensor with Arduino
const int sensorPin = A0;
const float VREF = 5.00;       // Arduino reference voltage
const int ADC_RES = 1023;      // 10 bit ADC resolution
const float SENS = 0.400;      // ACS723LLC-05AB sensitivity (V/A)
const int N = 100;             // samples per reading


float voltageOffset = 0.0;


void setup() {
  Serial.begin(115200);


  // auto calibrate zero current offset (take 2000 samples)
  long s = 0;
  for (int i = 0; i < 2000; i++) {
    s += analogRead(sensorPin);
    delay(1);
  }
  float avg = s / 2000.0;
  // the formula to update the voltageOffset
  voltageOffset = (avg * VREF) / ADC_RES;
  Serial.print("Calibrated offset = ");
  Serial.print(voltageOffset, 4);
  Serial.println(" V");
}
void loop() {
  long sum = 0;
  for (int i = 0; i < N; i++) {
    sum += analogRead(sensorPin);
  }


  float rawAvg = sum / (float)N;
  float Vout = (rawAvg * VREF) / ADC_RES;
  float Vdiff = Vout - voltageOffset;
  float I = Vdiff / SENS; // current in amps


  Serial.print("ADC: ");
  Serial.print(rawAvg, 1);
  Serial.print("  Vout: ");
  Serial.print(Vout, 4);
  Serial.print("  I: ");
  Serial.print(I, 3);
  Serial.println(" A");


  delay(200);
}
