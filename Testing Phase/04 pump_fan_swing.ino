#define RELAY_PUMP  26  // update with your actual GPIO
#define RELAY_FAN   25  // update with your actual GPIO
#define RELAY_SWING 27  // update with your actual GPIO

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);
  pinMode(RELAY_SWING, OUTPUT);

  // All OFF at start
  digitalWrite(RELAY_PUMP, HIGH);
  digitalWrite(RELAY_FAN, HIGH);
  digitalWrite(RELAY_SWING, HIGH);

  // Wait 20 seconds
  Serial.println("Waiting 20 seconds...");
  delay(20000);

  // Pump ON for 10 seconds
  Serial.println("PUMP ON");
  digitalWrite(RELAY_PUMP, LOW);
  delay(10000);
  Serial.println("PUMP OFF");
  digitalWrite(RELAY_PUMP, HIGH);

  // Fan ON for 20 seconds
  Serial.println("FAN ON");
  digitalWrite(RELAY_FAN, LOW);
  delay(20000);

  // Now fan already on, add swing for 30 more seconds
  Serial.println("SWING ON (fan still running)");
  digitalWrite(RELAY_SWING, LOW);
  delay(30000);

  // Everything OFF
  Serial.println("FAN OFF + SWING OFF");
  digitalWrite(RELAY_FAN, HIGH);
  digitalWrite(RELAY_SWING, HIGH);

  Serial.println("Sequence complete!");
}

void loop() {
  // nothing - runs only once
}