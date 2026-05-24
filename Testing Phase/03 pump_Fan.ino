#define RELAY_FAN  25  // change to your actual GPIO for fan relay
#define RELAY_PUMP 26  // change to your actual GPIO for pump relay

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_FAN, OUTPUT);
  pinMode(RELAY_PUMP, OUTPUT);

  // Both OFF at start
  digitalWrite(RELAY_FAN, HIGH);
  digitalWrite(RELAY_PUMP, HIGH);

  Serial.println("Waiting 20 seconds before starting...");
  delay(20000);

  // PUMP ON after 10 sec from here
  Serial.println("Waiting 10 more seconds for pump...");
  delay(10000);

  Serial.println("PUMP ON");
  digitalWrite(RELAY_PUMP, LOW);
  delay(10000);  // pump on for 10 sec

  Serial.println("PUMP OFF → FAN ON");
  digitalWrite(RELAY_PUMP, HIGH);  // pump off
  digitalWrite(RELAY_FAN, LOW);    // fan on immediately
  delay(15000);  // fan on for 15 sec

  Serial.println("FAN OFF");
  digitalWrite(RELAY_FAN, HIGH);  // fan off

  Serial.println("Sequence complete!");
}

void loop() {
  // nothing - runs only once
}