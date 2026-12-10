
#include <Servo.h>

// ==================================================
// PIN CONFIGURATION - CURRENT PROJECT PINS
// ==================================================

#define SERVO1_PIN D1
#define SERVO2_PIN D2

#define LOW_FLOAT  D5
#define HIGH_FLOAT D6

#define BUZZER     D7

#define LED_RED    D0
#define LED_GREEN  D3
#define LED_BLUE   D4

// ==================================================
// SERVO 1 - PUMP OFF
// Independent configuration
// ==================================================

Servo servo1;

const int SERVO1_NORMAL_ANGLE = 0;
const int SERVO1_PRESS_ANGLE  = 45;

int servo1CurrentAngle = SERVO1_NORMAL_ANGLE;

const int SERVO1_STEP_SIZE = 5;
const int SERVO1_STEP_DELAY = 5;

// ==================================================
// SERVO 2 - PUMP ON
// Independent configuration
// ==================================================

Servo servo2;

const int SERVO2_NORMAL_ANGLE = 70;
const int SERVO2_PRESS_ANGLE  = 5;

int servo2CurrentAngle = SERVO2_NORMAL_ANGLE;

const int SERVO2_STEP_SIZE = 10;
const int SERVO2_STEP_DELAY = 2;

// ==================================================
// RGB CONFIGURATION
// ==================================================

const bool RGB_COMMON_ANODE = false;

// ==================================================
// SYSTEM STATE
// ==================================================

// 0 = Normal / Ready
// 1 = OFF operation completed
// 2 = ON operation completed

int pumpState = 0;

// ==================================================
// SERVO 1 MOVEMENT - OFF SWITCH
// ==================================================

void moveServo1(int targetAngle) {

  int step = (servo1CurrentAngle < targetAngle)
             ? SERVO1_STEP_SIZE
             : -SERVO1_STEP_SIZE;

  while (servo1CurrentAngle != targetAngle) {

    if ((step > 0 &&
         servo1CurrentAngle + step > targetAngle) ||
        (step < 0 &&
         servo1CurrentAngle + step < targetAngle)) {

      servo1CurrentAngle = targetAngle;

    } else {

      servo1CurrentAngle += step;
    }

    servo1.write(servo1CurrentAngle);

    delay(SERVO1_STEP_DELAY);
  }

  delay(300);
}

// ==================================================
// SERVO 2 MOVEMENT - ON SWITCH
// ==================================================

void moveServo2(int targetAngle) {

  int step = (servo2CurrentAngle < targetAngle)
             ? SERVO2_STEP_SIZE
             : -SERVO2_STEP_SIZE;

  while (servo2CurrentAngle != targetAngle) {

    if ((step > 0 &&
         servo2CurrentAngle + step > targetAngle) ||
        (step < 0 &&
         servo2CurrentAngle + step < targetAngle)) {

      servo2CurrentAngle = targetAngle;

    } else {

      servo2CurrentAngle += step;
    }

    servo2.write(servo2CurrentAngle);

    delay(SERVO2_STEP_DELAY);
  }

  delay(300);
}

// ==================================================
// SERVO 1 - PRESS OFF AND RETURN
// ==================================================

void switchPumpOFF() {

  Serial.println("SERVO 1: PUMP OFF");

  // Attach Servo 1 only when required
  servo1.attach(SERVO1_PIN, 500, 2400);

  // Start from its normal position
  servo1.write(SERVO1_NORMAL_ANGLE);

  delay(200);

  // Press OFF switch
  Serial.println("SERVO 1: PRESSING OFF");

  moveServo1(SERVO1_PRESS_ANGLE);

  // Return immediately to normal position
  Serial.println("SERVO 1: RETURNING");

  moveServo1(SERVO1_NORMAL_ANGLE);

  // Stop sending control pulses
  servo1.detach();

  Serial.println("SERVO 1: NORMAL - DETACHED");
}

// ==================================================
// SERVO 2 - PRESS ON AND RETURN
// ==================================================

void switchPumpON() {

  Serial.println("SERVO 2: PUMP ON");

  // Attach Servo 2 only when required
  servo2.attach(SERVO2_PIN, 500, 2400);

  // Start from its normal position
  servo2.write(SERVO2_NORMAL_ANGLE);

  delay(200);

  // Press ON switch
  Serial.println("SERVO 2: PRESSING ON");

  moveServo2(SERVO2_PRESS_ANGLE);

  // Return immediately to normal position
  Serial.println("SERVO 2: RETURNING");

  moveServo2(SERVO2_NORMAL_ANGLE);

  // Stop sending control pulses
  servo2.detach();

  Serial.println("SERVO 2: NORMAL - DETACHED");
}

// ==================================================
// RGB LED CONTROL
// ==================================================

void setRGB(bool red, bool green, bool blue) {

  digitalWrite(
    LED_RED,
    RGB_COMMON_ANODE ? !red : red
  );

  digitalWrite(
    LED_GREEN,
    RGB_COMMON_ANODE ? !green : green
  );

  digitalWrite(
    LED_BLUE,
    RGB_COMMON_ANODE ? !blue : blue
  );
}

// ==================================================
// OVERFLOW BUZZER
// ==================================================

void overflowAlert() {

  tone(BUZZER, 2000);
  delay(200);

  noTone(BUZZER);
  delay(50);
}

// ==================================================
// LOW WATER BUZZER
// ==================================================

void lowAlert() {

  tone(BUZZER, 2000);
  delay(250);

  noTone(BUZZER);
  delay(120);

  tone(BUZZER, 2000);
  delay(250);

  noTone(BUZZER);
  delay(800);
}

// ==================================================
// SETUP
// ==================================================

void setup() {

  Serial.begin(115200);

  pinMode(LOW_FLOAT, INPUT_PULLUP);
  pinMode(HIGH_FLOAT, INPUT_PULLUP);

  pinMode(BUZZER, OUTPUT);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  noTone(BUZZER);

  setRGB(false, false, false);

  // Initialize Servo 1 at normal position
  servo1.attach(SERVO1_PIN, 500, 2400);
  servo1.write(SERVO1_NORMAL_ANGLE);

  // Initialize Servo 2 at normal position
  servo2.attach(SERVO2_PIN, 500, 2400);
  servo2.write(SERVO2_NORMAL_ANGLE);

  delay(2000);

  // Detach both servos during normal operation
  servo1.detach();
  servo2.detach();

  Serial.println("--------------------------------");
  Serial.println("WATER TANK ALERT SYSTEM STARTED");
  Serial.println("Servo 1: NORMAL - DETACHED");
  Serial.println("Servo 2: NORMAL - DETACHED");
  Serial.println("--------------------------------");
}

// ==================================================
// MAIN LOOP
// ==================================================

void loop() {

  int lowState = digitalRead(LOW_FLOAT);
  int highState = digitalRead(HIGH_FLOAT);

  // ================================================
  // HIGH FLOAT - OVERFLOW
  // ================================================

  if (highState == LOW && lowState == LOW) {

    Serial.println("OVERFLOW DETECTED");

    setRGB(false, true, false);

    // Press OFF only once per cycle
    if (pumpState != 1) {

      switchPumpOFF();

      pumpState = 1;
    }

    overflowAlert();
  }

  // ================================================
  // LOW FLOAT - LOW WATER
  // ================================================

  else if (lowState == HIGH && highState == HIGH) {

    Serial.println("LOW WATER DETECTED");

    setRGB(true, false, false);

    // Press ON only once per cycle
    if (pumpState != 2) {

      switchPumpON();

      pumpState = 2;
    }

    lowAlert();
  }

  // ================================================
  // NORMAL TANK
  // ================================================

  else {

    setRGB(false, false, true);

    noTone(BUZZER);

    // Both servos remain detached
    // No switch pressing in normal condition

    if (pumpState != 0) {

      Serial.println("NORMAL TANK - SYSTEM REARMED");

      pumpState = 0;
    }

    delay(50);
  }
}
