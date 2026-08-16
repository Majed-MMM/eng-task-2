/*
  =====================================================================
  Simulation Task - Part 1 + Part 2
  4 DC Motors (2x L293D on breadboard) + Servo + Ultrasonic Obstacle Avoidance
  =====================================================================
  LEFT chip
    Left-front motor : IN1 -> D7,  IN2 -> D6
    Left-back motor  : IN1 -> D8,  IN2 -> D9

  RIGHT chip
    Right-front motor: IN1 -> D10, IN2 -> D11
    Right-back motor : IN1 -> D12, IN2 -> D13

  Enable pins on both chips are tied directly to the +5V rail on the
  breadboard, so no Arduino pins are needed for them.

  Servo       -> D4
  Ultrasonic  -> Trig D2, Echo D3
  =====================================================================
*/

#include <Servo.h>

// ---------------- Motor control pins ----------------
const int LF_IN1 = 7,  LF_IN2 = 6;   // left-front
const int LB_IN1 = 8,  LB_IN2 = 9;   // left-back
const int RF_IN1 = 10, RF_IN2 = 11;  // right-front
const int RB_IN1 = 12, RB_IN2 = 13;  // right-back

// ---------------- Servo + Ultrasonic ----------------
Servo scanServo;
const int SERVO_PIN = 4;
const int TRIG_PIN  = 2;
const int ECHO_PIN  = 3;
const int STOP_DISTANCE_CM = 10;

bool obstacleMode = false;

// ---------------------------------------------------------------------
void setup() {
  Serial.begin(9600);

  int pins[] = {LF_IN1, LF_IN2, LB_IN1, LB_IN2, RF_IN1, RF_IN2, RB_IN1, RB_IN2};
  for (int i = 0; i < 8; i++) pinMode(pins[i], OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  scanServo.attach(SERVO_PIN);
  scanServo.write(90);

  // ---------- Part 1 sequence ----------
  Serial.println("Forward for 30s");
  moveForward();
  delay(30000);

  Serial.println("Backward for 60s");
  moveBackward();
  delay(60000);

  Serial.println("Alternating Right/Left for 60s");
  alternateTurns(60000);

  stopMotors();
  Serial.println("Part 1 complete. Switching to obstacle-avoidance mode.");
  obstacleMode = true;
}

// ---------------------------------------------------------------------
void loop() {
  if (!obstacleMode) return;

  long distance = getDistanceCM();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= STOP_DISTANCE_CM) {
    stopMotors();
    Serial.println("Obstacle detected! Stopping and scanning...");

    int bestAngle = scanForClearPath();

    if (bestAngle < 90) {
      turnLeft();
    } else {
      turnRight();
    }
    delay(800);
    stopMotors();
    moveForward();
  }

  delay(200);
}

// ============================ Motor Helpers ============================
void setMotor(int in1, int in2, bool forward) {
  digitalWrite(in1, forward ? HIGH : LOW);
  digitalWrite(in2, forward ? LOW : HIGH);
}

void moveForward() {
  setMotor(LF_IN1, LF_IN2, true);
  setMotor(LB_IN1, LB_IN2, true);
  setMotor(RF_IN1, RF_IN2, true);
  setMotor(RB_IN1, RB_IN2, true);
}

void moveBackward() {
  setMotor(LF_IN1, LF_IN2, false);
  setMotor(LB_IN1, LB_IN2, false);
  setMotor(RF_IN1, RF_IN2, false);
  setMotor(RB_IN1, RB_IN2, false);
}

void turnRight() {
  setMotor(LF_IN1, LF_IN2, true);
  setMotor(LB_IN1, LB_IN2, true);
  setMotor(RF_IN1, RF_IN2, false);
  setMotor(RB_IN1, RB_IN2, false);
}

void turnLeft() {
  setMotor(LF_IN1, LF_IN2, false);
  setMotor(LB_IN1, LB_IN2, false);
  setMotor(RF_IN1, RF_IN2, true);
  setMotor(RB_IN1, RB_IN2, true);
}

void stopMotors() {
  int pins[] = {LF_IN1, LF_IN2, LB_IN1, LB_IN2, RF_IN1, RF_IN2, RB_IN1, RB_IN2};
  for (int i = 0; i < 8; i++) digitalWrite(pins[i], LOW);
}

void alternateTurns(unsigned long totalDurationMs) {
  unsigned long start = millis();
  const unsigned long stepMs = 5000;

  while (millis() - start < totalDurationMs) {
    turnRight();
    delay(stepMs);
    turnLeft();
    delay(stepMs);
  }
  stopMotors();
}

// ============================ Sensor / Servo Helpers ============================
long getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;

  return duration * 0.034 / 2;
}

int scanForClearPath() {
  int bestAngle = 90;
  long bestDistance = -1;

  for (int angle = 30; angle <= 150; angle += 30) {
    scanServo.write(angle);
    delay(300);
    long d = getDistanceCM();
    if (d > bestDistance) {
      bestDistance = d;
      bestAngle = angle;
    }
  }

  scanServo.write(90);
  delay(200);
  return bestAngle;
}
