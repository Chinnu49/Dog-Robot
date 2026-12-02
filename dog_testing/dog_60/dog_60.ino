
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

int HIP_FORWARD = 78;
int HIP_BACKWARD = 102;

int KNEE_UP = 84;
int KNEE_DOWN = 96;

// ==========================================
// WALKING DIRECTION
// ==========================================

// 1 = FORWARD
// 2 = BACKWARD

int WALK_DIRECTION = 1;

// ==========================================
// ROBOT MODE SELECTION
// ==========================================

// 1 = STAND
// 2 = SIT
// 3 = WALK FORWARD
// 4 = WALK BACKWARD

int ROBOT_MODE = 1;

// ==========================================
// SIT ANGLES
// ==========================================

// Calibrate these angles carefully for your robot.

int SIT_FL_HIP = 130;
int SIT_FL_KNEE = 20;

int SIT_FR_HIP = 50;
int SIT_FR_KNEE = 150;

int SIT_BL_HIP = 130;
int SIT_BL_KNEE = 20;

int SIT_BR_HIP = 50;
int SIT_BR_KNEE = 150;

// ==========================================
// SERVO BALANCING CONFIGURATION
// ==========================================

int FL_HIP_BALANCE = 0;
int FR_HIP_BALANCE = 0;
int BL_HIP_BALANCE = 0;
int BR_HIP_BALANCE = 0;

int FL_KNEE_BALANCE = 0;
int FR_KNEE_BALANCE = 0;
int BL_KNEE_BALANCE = 0;
int BR_KNEE_BALANCE = 0;

int PHASE1_FL = 0;
int PHASE1_FR = 0;
int PHASE1_BL = 0;
int PHASE1_BR = 0;

int PHASE2_FL = 0;
int PHASE2_FR = 0;
int PHASE2_BL = 0;
int PHASE2_BR = 0;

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
    SIT_FL_HIP, SIT_FL_KNEE,
    SIT_FR_HIP, SIT_FR_KNEE,
    SIT_BL_HIP, SIT_BL_KNEE,
    SIT_BR_HIP, SIT_BR_KNEE
  );
}

// ==========================================
// SET FUNCTION
// ==========================================

void Set() {

  Stand();
}

// ==========================================
// SERVO BALANCING FUNCTION
// ==========================================

void balancedMove(
  int fl_h, int fl_k,
  int fr_h, int fr_k,
  int bl_h, int bl_k,
  int br_h, int br_k,
  int phase
) {

  fl_h += FL_HIP_BALANCE;
  fl_k += FL_KNEE_BALANCE;

  fr_h += FR_HIP_BALANCE;
  fr_k += FR_KNEE_BALANCE;

  bl_h += BL_HIP_BALANCE;
  bl_k += BL_KNEE_BALANCE;

  br_h += BR_HIP_BALANCE;
  br_k += BR_KNEE_BALANCE;

  if (phase == 1) {

    fl_h += PHASE1_FL;
    fr_h += PHASE1_FR;
    bl_h += PHASE1_BL;
    br_h += PHASE1_BR;
  }

  else if (phase == 2) {

    fl_h += PHASE2_FL;
    fr_h += PHASE2_FR;
    bl_h += PHASE2_BL;
    br_h += PHASE2_BR;
  }

  moveAll(
    fl_h, fl_k,
    fr_h, fr_k,
    bl_h, bl_k,
    br_h, br_k
  );
}

// ==========================================
// FORWARD WALK - PHASE 1
// ==========================================

void forwardPhase1() {

  balancedMove(
    HIP_FORWARD, KNEE_UP,
    HIP_FORWARD, KNEE_UP,
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN,
    1
  );

  delay(WALK_SPEED);
}

// ==========================================
// FORWARD WALK - PHASE 2
// ==========================================

void forwardPhase2() {

  balancedMove(
    HIP_BACKWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_DOWN,
    HIP_FORWARD, KNEE_UP,
    HIP_FORWARD, KNEE_UP,
    2
  );

  delay(WALK_SPEED);
}

// ==========================================
// BACKWARD WALK - PHASE 1
// ==========================================

void backwardPhase1() {

  balancedMove(
    HIP_BACKWARD, KNEE_UP,
    HIP_BACKWARD, KNEE_UP,
    HIP_FORWARD, KNEE_DOWN,
    HIP_FORWARD, KNEE_DOWN,
    1
  );

  delay(WALK_SPEED);
}

// ==========================================
// BACKWARD WALK - PHASE 2
// ==========================================

void backwardPhase2() {

  balancedMove(
    HIP_FORWARD, KNEE_DOWN,
    HIP_FORWARD, KNEE_DOWN,
    HIP_BACKWARD, KNEE_UP,
    HIP_BACKWARD, KNEE_UP,
    2
  );

  delay(WALK_SPEED);
}

// ==========================================
// FORWARD WALK FUNCTION
// ==========================================

void WalkForward() {

  for (int i = 0; i < 5; i++) {

    forwardPhase1();
    forwardPhase2();
  }
}

// ==========================================
// BACKWARD WALK FUNCTION
// ==========================================

void WalkBackward() {

  for (int i = 0; i < 5; i++) {

    backwardPhase1();
    backwardPhase2();
  }
}

// ==========================================
// MAIN WALK FUNCTION
// ==========================================

void Walk() {

  if (WALK_DIRECTION == 1) {
    WalkForward();
  }

  else if (WALK_DIRECTION == 2) {
    WalkBackward();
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

  // STEP 1: STAND
  Stand();
  delay(2000);

  // STEP 2: SIT
  Sit();
  delay(2000);

  // STEP 3: STAND AGAIN
  Stand();
  delay(2000);

  // STEP 4: WALK FORWARD
  WALK_DIRECTION = 1;
  Walk();
  delay(2000);

  // STEP 5: STAND
  Stand();
  delay(2000);

  // STEP 6: WALK BACKWARD
  WALK_DIRECTION = 2;
  Walk();
  delay(2000);

  // STEP 7: STAND
  Stand();
  delay(3000);
}
