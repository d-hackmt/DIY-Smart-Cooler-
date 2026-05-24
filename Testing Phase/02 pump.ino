#define RELAY_PUMP 26  // change this to whichever GPIO you connected IN1 to

void setup() {
  Serial.begin(115200);
  
  pinMode(RELAY_PUMP, OUTPUT);
  digitalWrite(RELAY_PUMP, HIGH);  // start OFF (active low)
  
  Serial.println("Starting pump test...");
  Serial.println("Waiting 10 seconds...");
  delay(10000);  // wait 10 sec first
}

void loop() {
  Serial.println("PUMP ON");
  digitalWrite(RELAY_PUMP, LOW);   // ON
  delay(10000);                     // wait 10 sec
  
  Serial.println("PUMP OFF");
  digitalWrite(RELAY_PUMP, HIGH);  // OFF
  delay(10000);                     // wait 10 sec
}