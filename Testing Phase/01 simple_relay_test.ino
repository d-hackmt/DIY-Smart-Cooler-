#define RELAY_IN1 26
#define RELAY_IN2 25
#define RELAY_IN3 33
#define RELAY_IN4 27  

void setup() {
  Serial.begin(115200);
  
  pinMode(RELAY_IN1, OUTPUT);
  pinMode(RELAY_IN2, OUTPUT);
  pinMode(RELAY_IN3, OUTPUT);
  pinMode(RELAY_IN4, OUTPUT);

  // Start with all relays OFF
  // This relay module is ACTIVE LOW
  // meaning LOW = ON, HIGH = OFF
  digitalWrite(RELAY_IN1, HIGH);
  digitalWrite(RELAY_IN2, HIGH);
  digitalWrite(RELAY_IN3, HIGH);
  digitalWrite(RELAY_IN4, HIGH);

  Serial.println("Testing relays...");

  // Test Relay 1
  Serial.println("Relay 1 ON");
  digitalWrite(RELAY_IN1, LOW);
  delay(1000);
  digitalWrite(RELAY_IN1, HIGH);
  Serial.println("Relay 1 OFF");
  delay(500);

  // Test Relay 2
  Serial.println("Relay 2 ON");
  digitalWrite(RELAY_IN2, LOW);
  delay(1000);
  digitalWrite(RELAY_IN2, HIGH);
  Serial.println("Relay 2 OFF");
  delay(500);

  // Test Relay 3
  Serial.println("Relay 3 ON");
  digitalWrite(RELAY_IN3, LOW);
  delay(1000);
  digitalWrite(RELAY_IN3, HIGH);
  Serial.println("Relay 3 OFF");
  delay(500);

  // Test Relay 4
  Serial.println("Relay 4 ON");
  digitalWrite(RELAY_IN4, LOW);
  delay(1000);
  digitalWrite(RELAY_IN4, HIGH);
  Serial.println("Relay 4 OFF");
  delay(500);

  Serial.println("All relays tested!");
}

void loop() {
  // nothing here
}#define RELAY_IN1 26
#define RELAY_IN2 25
#define RELAY_IN3 33
#define RELAY_IN4 27  // ← change 32 to 27

void setup() {
  Serial.begin(115200);
  
  pinMode(RELAY_IN1, OUTPUT);
  pinMode(RELAY_IN2, OUTPUT);
  pinMode(RELAY_IN3, OUTPUT);
  pinMode(RELAY_IN4, OUTPUT);

  // Start with all relays OFF
  // This relay module is ACTIVE LOW
  // meaning LOW = ON, HIGH = OFF
  digitalWrite(RELAY_IN1, HIGH);
  digitalWrite(RELAY_IN2, HIGH);
  digitalWrite(RELAY_IN3, HIGH);
  digitalWrite(RELAY_IN4, HIGH);

  Serial.println("Testing relays...");

  // Test Relay 1
  Serial.println("Relay 1 ON");
  digitalWrite(RELAY_IN1, LOW);
  delay(1000);
  digitalWrite(RELAY_IN1, HIGH);
  Serial.println("Relay 1 OFF");
  delay(500);

  // Test Relay 2
  Serial.println("Relay 2 ON");
  digitalWrite(RELAY_IN2, LOW);
  delay(1000);
  digitalWrite(RELAY_IN2, HIGH);
  Serial.println("Relay 2 OFF");
  delay(500);

  // Test Relay 3
  Serial.println("Relay 3 ON");
  digitalWrite(RELAY_IN3, LOW);
  delay(1000);
  digitalWrite(RELAY_IN3, HIGH);
  Serial.println("Relay 3 OFF");
  delay(500);

  // Test Relay 4
  Serial.println("Relay 4 ON");
  digitalWrite(RELAY_IN4, LOW);
  delay(1000);
  digitalWrite(RELAY_IN4, HIGH);
  Serial.println("Relay 4 OFF");
  delay(500);

  Serial.println("All relays tested!");
}

void loop() {
  // nothing here
}