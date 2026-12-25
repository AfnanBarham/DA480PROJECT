#define IR_LEFT A0
#define IR_RIGHT A1

#define TRIG 12
#define ECHO 13

#define ENA 5
#define IN1 9
#define IN2 8

#define ENB 6
#define IN3 10
#define IN4 11

#define LEFT_SPEED 165
#define RIGHT_SPEED 165
#define TURN_SPEED 150

#define WHITE_VALUE HIGH

#define STOP_DISTANCE 20
#define RESUME_DISTANCE 25

#define START_DELAY 2000UL
#define GO_TIME 10000UL
#define WAIT_TIME 5000UL
#define TURN180_TIME 900UL
#define RETURN_TIME 10000UL

#define SENSOR_INTERVAL 65UL

bool obstacleDetected = false;

unsigned long lastSensorRead = 0;

void setup() {

  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  digitalWrite(TRIG, LOW);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  delay(START_DELAY);

  for (int stage = 0; stage < 3; stage++) {

    unsigned long targetTime;

    if (stage == 0) {
      targetTime = GO_TIME;
    }
    else if (stage == 1) {
      targetTime = TURN180_TIME;
    }
    else {
      targetTime = RETURN_TIME;
    }

    unsigned long movingTime = 0;
    unsigned long previousTime = millis();

    bool moving = false;

    while (movingTime < targetTime) {

      if (millis() - lastSensorRead >= SENSOR_INTERVAL) {

        lastSensorRead = millis();

        digitalWrite(TRIG, LOW);
        delayMicroseconds(2);

        digitalWrite(TRIG, HIGH);
        delayMicroseconds(10);

        digitalWrite(TRIG, LOW);

        unsigned long duration = pulseIn(ECHO, HIGH, 25000UL);

        if (duration > 0) {

          float distance = duration * 0.0343 / 2.0;

          if (distance <= STOP_DISTANCE) {
            obstacleDetected = true;
          }
          else if (distance >= RESUME_DISTANCE) {
            obstacleDetected = false;
          }
        }
      }

      unsigned long currentTime = millis();

      if (moving) {
        movingTime += currentTime - previousTime;
      }

      previousTime = currentTime;

      if (movingTime >= targetTime) {
        break;
      }

      if (obstacleDetected) {

        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);

        analogWrite(ENA, 0);
        analogWrite(ENB, 0);

        moving = false;
      }

      else {

        moving = true;

        if (stage == 1) {

          digitalWrite(IN1, HIGH);
          digitalWrite(IN2, LOW);

          digitalWrite(IN3, LOW);
          digitalWrite(IN4, HIGH);

          analogWrite(ENA, TURN_SPEED);
          analogWrite(ENB, TURN_SPEED);
        }

        else {

          bool leftWhite = digitalRead(IR_LEFT) == WHITE_VALUE;
          bool rightWhite = digitalRead(IR_RIGHT) == WHITE_VALUE;

          if (leftWhite && !rightWhite) {

            digitalWrite(IN1, LOW);
            digitalWrite(IN2, LOW);

            digitalWrite(IN3, HIGH);
            digitalWrite(IN4, LOW);

            analogWrite(ENA, 0);
            analogWrite(ENB, RIGHT_SPEED);
          }

          else if (!leftWhite && rightWhite) {

            digitalWrite(IN1, HIGH);
            digitalWrite(IN2, LOW);

            digitalWrite(IN3, LOW);
            digitalWrite(IN4, LOW);

            analogWrite(ENA, LEFT_SPEED);
            analogWrite(ENB, 0);
          }

          else {

            digitalWrite(IN1, HIGH);
            digitalWrite(IN2, LOW);

            digitalWrite(IN3, HIGH);
            digitalWrite(IN4, LOW);

            analogWrite(ENA, LEFT_SPEED);
            analogWrite(ENB, RIGHT_SPEED);
          }
        }
      }
    }

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    analogWrite(ENA, 0);
    analogWrite(ENB, 0);

    if (stage == 0) {
      delay(WAIT_TIME);
    }

    else if (stage == 1) {
      delay(300);
    }
  }
}

void loop() {

}