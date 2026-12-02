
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

// Lower value = Faster
// Higher value = Slower

int GLOBAL_SPEED = 70;

// Delay between walking phases
int WALK_DELAY = 200;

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
// CURRENT SERVO ANGLES
// ==========================================

int currentAngle[NUM_SERVOS] = {
  90, 90, 90, 90, 90, 90, 90, 90
};

// ==========================================
// WALKING INITIAL HIP POSITIONS
// ==========================================

int FL_HIP_INITIAL = 100;  // Channel 0
int FR_HIP_INITIAL = 80;   // Channel 2
int BL_HIP_INITIAL = 100;  // Channel 4
int BR_HIP_INITIAL = 80;   // Channel 6

// ==========================================
// HIP MOVEMENT ANGLES
// ==========================================

// Front Left Hip - Channel 0
int FL_HIP_FORWARD  = 91;
int FL_HIP_BACKWARD = 109;

// Front Right Hip - Channel 2
// Right-side adjustment: +3 degrees
int FR_HIP_FORWARD  = 95;
int FR_HIP_BACKWARD = 71;

// Back Left Hip - Channel 4
int BL_HIP_FORWARD  = 91;
int BL_HIP_BACKWARD = 109;

// Back Right Hip - Channel 6
// Right-side adjustment: +3 degrees
int BR_HIP_FORWARD  = 95;
int BR_HIP_BACKWARD = 71;

// ==========================================
// KNEE INITIAL POSITION
// ==========================================

int KNEE_INITIAL = 90;

// ==========================================
// LEFT-SIDE KNEE ANGLES
// Channels 1 and 5
// ==========================================

int LEFT_KNEE_UP   = 75;
int LEFT_KNEE_DOWN = 105;

// ==========================================
// RIGHT-SIDE KNEE ANGLES
// Channels 3 and 7
// Right-side adjustment: +3 degrees
// ==========================================

int RIGHT_KNEE_UP   = 98;
int RIGHT_KNEE_DOWN = 82;

// ==========================================
// ANGLE TO PCA9685 PULSE
// ==========================================

int angleToPulse(int angle) {

  angle = constrain(angle, 0, 180);

  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

// ==========================================
// MOVE ALL 8 SERVOS SYNCHRONOUSLY
// ==========================================

void moveAll(
  int flHip, int flKnee,
  int frHip, int frKnee,
  int blHip, int blKnee,
  int brHip, int brKnee
) {

  int target[NUM_SERVOS] = {
    flHip, flKnee,
    frHip, frKnee,
    blHip, blKnee,
    brHip, brKnee
  };

  int maxDifference = 0;

  // Find maximum angle difference
  for (int i = 0; i < NUM_SERVOS; i++) {

    target[i] = constrain(target[i], 0, 180);

    int difference = abs(target[i] - currentAngle[i]);

    if (difference > maxDifference) {
      maxDifference = difference;
    }
  }

  // Avoid division by zero
  if (maxDifference == 0) {
    return;
  }

  // Synchronized movement of all 8 channels
  for (int step = 1; step <= maxDifference; step++) {

    for (int i = 0; i < NUM_SERVOS; i++) {

      int difference = target[i] - currentAngle[i];

      int angle = currentAngle[i] +
                  (difference * step) / maxDifference;

      pwm.setPWM(i, 0, angleToPulse(angle));
    }

    // GLOBAL SPEED CONTROL
    delay(GLOBAL_SPEED);
  }

  // Update current angles
  for (int i = 0; i < NUM_SERVOS; i++) {
    currentAngle[i] = target[i];
  }
}

// ==========================================
// SET POSITION
// All 8 channels = 90 degrees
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
// SIT POSITION
// ==========================================

void Sit() {

  moveAll(
    130, 20,    // FL
    50, 150,    // FR
    130, 20,    // BL
    50, 150     // BR
  );
}

// ==========================================
// STAND POSITION
// All 8 channels = 90 degrees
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
// WALKING INITIAL POSITION
// ==========================================

void WalkingInitialPosition() {

  moveAll(
    FL_HIP_INITIAL, KNEE_INITIAL,
    FR_HIP_INITIAL, KNEE_INITIAL,
    BL_HIP_INITIAL, KNEE_INITIAL,
    BR_HIP_INITIAL, KNEE_INITIAL
  );
}

// ==========================================
// WALKING PHASE 1
// Diagonal pair: FL + BR
// ==========================================

void WalkPhase1() {

  moveAll(
    FL_HIP_FORWARD,  LEFT_KNEE_UP,     // FL
    FR_HIP_BACKWARD, RIGHT_KNEE_DOWN,  // FR
    BL_HIP_BACKWARD, LEFT_KNEE_DOWN,   // BL
    BR_HIP_FORWARD,  RIGHT_KNEE_UP     // BR
  );

  delay(WALK_DELAY);
}

// ==========================================
// WALKING PHASE 2
// Diagonal pair: FR + BL
// ==========================================

void WalkPhase2() {

  moveAll(
    FL_HIP_BACKWARD, LEFT_KNEE_DOWN,   // FL
    FR_HIP_FORWARD,  RIGHT_KNEE_UP,    // FR
    BL_HIP_FORWARD,  LEFT_KNEE_UP,     // BL
    BR_HIP_BACKWARD, RIGHT_KNEE_DOWN   // BR
  );

  delay(WALK_DELAY);
}

// ==========================================
// WALKING FUNCTION
// ==========================================

void Walk() {

  WalkPhase1();

  WalkPhase2();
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

  // STEP 1: SET POSITION
  Set();

  delay(1000);

  // STEP 2: SIT POSITION
  Sit();

  delay(2000);

  // STEP 3: STAND POSITION
  Stand();

  delay(2000);

  // STEP 4: WALKING INITIAL POSITION
  WalkingInitialPosition();

  delay(1000);
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  // Repeat walking continuously
  Walk();
}
