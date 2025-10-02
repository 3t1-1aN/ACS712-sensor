const int sensorPin = A0;
float sensitivity = 0.185; // 185mV per Amp for ACS712-5A
float Vref; // To be calibrated dynamically

void setup() {
  Serial.begin(9600);

  // Take multiple readings at startup (when no current flows)
  long sum = 0;
  for (int i = 0; i < 1000; i++) {
    sum += analogRead(sensorPin);
    delay(1);
  }
  Vref = (sum / 1000.0) * (5.0 / 1023.0); // average no-load voltage
  Serial.print("Calibrated zero offset (Vref) = ");
  Serial.println(Vref);
}

void loop() {
  int sensorValue = analogRead(sensorPin);
  float voltage = sensorValue * (5.0 / 1023.0);
  float current = (voltage - Vref) / sensitivity;

  Serial.print("Current: ");
  Serial.print(current, 3); // print with 3 decimal places
  Serial.println(" A");
  delay(500);
}
