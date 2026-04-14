#define H_ONOFF_PIN        4   
#define H_IN1_PIN         18   
#define H_IN2_PIN         19   
#define BUTTON_ONOFF_PIN  32   
#define BUTTON_DIRECTION_PIN 26

#define PWM_CHANNEL    0
#define PWM_FREQ       5000   // 5 kHz
#define PWM_RESOLUTION 8      // 8 bits → 0-255
#define MOTOR_SPEED    200    // Speed (0-255)

#define DEBOUNCE_MS 150

bool motorRunning  = false;
bool dirForward    = true;

unsigned long lastOnOffTime  = 0;
unsigned long lastDirTime    = 0;

bool lastOnOffState  = HIGH;
bool lastDirState    = HIGH;

// ---------------------------------------------------------------
void setMotor(bool running, bool forward) {
  if (!running) {
    ledcWrite(H_ONOFF_PIN, 0);
    digitalWrite(H_IN1_PIN, LOW);
    digitalWrite(H_IN2_PIN, LOW);
  } else if (forward) {
    digitalWrite(H_IN1_PIN, HIGH);
    digitalWrite(H_IN2_PIN, LOW);
    ledcWrite(H_ONOFF_PIN, MOTOR_SPEED);
  } else {
    digitalWrite(H_IN1_PIN, LOW);
    digitalWrite(H_IN2_PIN, HIGH);
    ledcWrite(H_ONOFF_PIN, MOTOR_SPEED);
  }
}

// ---------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(H_IN1_PIN, OUTPUT);
  pinMode(H_IN2_PIN, OUTPUT);

  ledcAttach(H_ONOFF_PIN, PWM_FREQ, PWM_RESOLUTION);

  pinMode(BUTTON_ONOFF_PIN,      INPUT_PULLUP);
  pinMode(BUTTON_DIRECTION_PIN,  INPUT_PULLUP);

  setMotor(false, dirForward);

  Serial.println("=== DC motor ready ===");
  Serial.println("BTN 32 : ON/OFF");
  Serial.println("BTN 26 : change direction");
}

// ---------------------------------------------------------------
void loop() {
  unsigned long now = millis();

  bool onOffRead = digitalRead(BUTTON_ONOFF_PIN);

  if (lastOnOffState == HIGH && onOffRead == LOW) {
    if (now - lastOnOffTime > DEBOUNCE_MS) {
      lastOnOffTime = now;
      motorRunning = !motorRunning;
      setMotor(motorRunning, dirForward);

      Serial.print("Moteur : ");
      Serial.println(motorRunning ? "MARCHE" : "ARRÊT");
    }
  }
  lastOnOffState = onOffRead;

  bool dirRead = digitalRead(BUTTON_DIRECTION_PIN);

  if (lastDirState == HIGH && dirRead == LOW) {
    if (now - lastDirTime > DEBOUNCE_MS) {
      lastDirTime = now;
      dirForward = !dirForward;

      setMotor(false, dirForward);
      delay(100);
      setMotor(motorRunning, dirForward);

      Serial.print("Sens : ");
      Serial.println(dirForward ? "AVANT" : "ARRIÈRE");
    }
  }
  lastDirState = dirRead;
}