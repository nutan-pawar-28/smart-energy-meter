// Arduino Code

#define VOLTAGE_PIN A0
#define CURRENT_PIN A1

#define GREEN_LED 8
#define RED_LED 9
#define BUZZER 10



float voltageFactor = 110.0;   // adjust
float offset = 2.5;            // adjust after testing
float sensitivity = 0.185;     // ACS712 5A

float readAverage(int pin) {
  float sum = 0;
  for (int i = 0; i < 100; i++) {
    sum += analogRead(pin);
    delay(2);
  }
  return sum / 100.0;
}

void setup() {
  Serial.begin(9600);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
}

void loop() {

  // -------- Voltage --------
  float rawV = readAverage(VOLTAGE_PIN);
  float vout = rawV * (5.0 / 1023.0);
  float voltage = vout * voltageFactor;

  // -------- Current --------
  float rawC = readAverage(CURRENT_PIN);
  float vCurrent = rawC * (5.0 / 1023.0);
  float current = (vCurrent - offset) / sensitivity;

  if (abs(current) < 0.1) current = 0;

  // -------- Power --------
  float power = voltage * current;

  // -------- SEND TO ESP32 --------
  Serial.println(String(voltage) + "," + String(current) + "," + String(power));
  //Serial.print(",");
  //Serial.print(current);
  //Serial.print(",");
  //Serial.println(power);

  // -------- LED + BUZZER LOGIC --------

  if (voltage <= 500 && current <= 10) {    //
    // ✅ NORMAL CONDITION
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);
  } else {
    // ❌ ABNORMAL CONDITION
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }

  delay(500);
}
