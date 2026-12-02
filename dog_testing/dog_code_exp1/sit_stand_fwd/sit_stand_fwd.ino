
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// ==========================================
// PCA9685 CONFIGURATION
// ==========================================

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

#define SERVOMIN 120
#define SERVOMAX 550
#define SERVO_FREQ 50
#define NUM_SERVOS 8

// ==========================================
// GLOBAL SPEED CONTROL
// ==========================================

int SERVO_SPEED = 70;
int WALK_SPEED = 220;

// ==========================================
// SERVO CHANNEL MAPPING
// ==========================================

#define FL_HIP   0
#define FL_KNEE  1

#define FR_HIP   2
#define FR_KNEE  3

#define BL_HIP   4
#define BL_KNEE  5

#define BR_HIP   6
#define BR_KNEE  7

// ==========================================
// WALKING ANGLES
// ==========================================

int HIP_FORWARD = 81;
int HIP_BACKWARD = 99;

int KNEE_UP = 78;
int KNEE_DOWN = 102;

// ==========================================
// CURRENT SERVO POSITIONS
// ==========================================

int currentAngle[NUM_SERVOS] = {
  90, 90,
  90, 90,
  90, 90,
  90, 90
};

// ==========================================
// SERVO CONTROL
// ==========================================

int angleToPulse(int angle) {

  angle = constrain(angle, 0, 180);

  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

void servoWrite(int channel, int angle) {

  angle = constrain(angle, 0, 180);

  pwm.setPWM(channel, 0, angleToPulse(angle));

  currentAngle[channel] = angle;
}

// ==========================================
// SMOOTH SYNCHRONIZED MOVEMENT
// ==========================================

void moveAll(
  int fl_h, int fl_k,
  int fr_h, int fr_k,
  int bl_h, int bl_k,
  int br_h, int br_k
) {

  int targets[NUM_SERVOS] = {
    fl_h, fl_k,
    fr_h, fr_k,
    bl_h, bl_k,
    br_h, br_k
  };

  int start[NUM_SERVOS];
  int maxSteps = 0;

  for (int i = 0; i < NUM_SERVOS; i++) {

    start[i] = currentAngle[i];

    int difference = abs(targets[i] - start[i]);

    if (difference > maxSteps) {
      maxSteps = difference;
    }
  }

  if (maxSteps == 0) return;

  for (int step = 1; step <= maxSteps; step++) {

    for (int i = 0; i < NUM_SERVOS; i++) {

      int angle = start[i] +
        ((targets[i] - start[i]) * step) / maxSteps;

      if (angle != currentAngle[i]) {
        servoWrite(i, angle);
      }
    }

    delay(SERVO_SPEED);
  }
}

// ==========================================
// SET FUNCTION
// All servos move to center position
// ==========================================

void Set() {

  moveAll(
    90, 90,
    90, 90,
    90, 90,
    90, 90
  );
}

// ==========================================
// STAND FUNCTION
// ==========================================

void Stand() {

  moveAll(
    90, 90,
    90, 90,
    90, 90,
    90, 90
  );
}

// ==========================================
// SIT FUNCTION
// ==========================================

void Sit() {

  moveAll(
    130, 20,    // FL
    50, 150,     // FR
    130, 20,    // BL
    50, 150      // BR
  );
}

// ==========================================
// CASE 3 - BOUNDING GAIT
// ==========================================

// PHASE 1 - FRONT PAIR MOVES

void boundPhase1() {

  moveAll(
    HIP_FORWARD, KNEE_UP,
    HIP_FORWARD, KNEE_UP,
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN
  );

  delay(WALK_SPEED);
}

// PHASE 2 - REAR PAIR MOVES

void boundPhase2() {

  moveAll(
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN,
    HIP_FORWARD, KNEE_UP,
    HIP_FORWARD, KNEE_UP
  );

  delay(WALK_SPEED);
}

// ==========================================
// WALK FUNCTION
// ==========================================

void Walk() {

for(int i=0; i<=5; i++){
 boundPhase1();
  boundPhase2();
}
 
}

// ==========================================
// SETUP
// ==========================================

void setup() {

  Wire.begin();

  pwm.begin();

  pwm.setOscillatorFrequency(27000000);

  pwm.setPWMFreq(SERVO_FREQ);

  delay(500);

  Set();

  delay(1000);
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  // 1. CENTER POSITION
  //Set();
  //delay(5000);

  // 2. STAND
  Stand();
  delay(2000);

  // 3. SIT
  //Sit();
  //delay(2000);

  // 4. STAND AGAIN
  //Stand();
  //delay(2000);

  // 5. WALK - CASE 3
  //Walk();

}
