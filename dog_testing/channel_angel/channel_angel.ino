
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// PCA9685 configuration
#define SERVOMIN 120
#define SERVOMAX 550
#define SERVO_FREQ 50
#define NUM_SERVOS 8

// Current servo angles
int currentAngle[NUM_SERVOS] = {
  90, 90, 90, 90, 90, 90, 90, 90
};

// Convert angle to PWM pulse
int angleToPulse(int angle) {

  angle = constrain(angle, 0, 180);

  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

// Move selected servo
void setServoAngle(int channel, int angle) {

  if (channel < 0 || channel >= NUM_SERVOS) {
    Serial.println("ERROR: Channel must be 0 to 7");
    return;
  }

  if (angle < 0 || angle > 180) {
    Serial.println("ERROR: Angle must be 0 to 180");
    return;
  }

  pwm.setPWM(channel, 0, angleToPulse(angle));

  currentAngle[channel] = angle;

  Serial.print("Channel ");
  Serial.print(channel);
  Serial.print(" moved to ");
  Serial.print(angle);
  Serial.println(" degrees");
}

// Move all servos to the same angle
void setAllServos(int angle) {

  if (angle < 0 || angle > 180) {
    Serial.println("ERROR: Angle must be 0 to 180");
    return;
  }

  for (int i = 0; i < NUM_SERVOS; i++) {
    pwm.setPWM(i, 0, angleToPulse(angle));
    currentAngle[i] = angle;
  }

  Serial.print("All servos moved to ");
  Serial.print(angle);
  Serial.println(" degrees");
}

// Display channel information
void showChannels() {

  Serial.println();
  Serial.println("===== SERVO CHANNEL MAPPING =====");
  Serial.println("Channel 0 = Front Left Hip");
  Serial.println("Channel 1 = Front Left Knee");
  Serial.println("Channel 2 = Front Right Hip");
  Serial.println("Channel 3 = Front Right Knee");
  Serial.println("Channel 4 = Back Left Hip");
  Serial.println("Channel 5 = Back Left Knee");
  Serial.println("Channel 6 = Back Right Hip");
  Serial.println("Channel 7 = Back Right Knee");
  Serial.println("=================================");
}

// Process Serial Monitor commands
void processCommand(String command) {

  command.trim();

  if (command.equalsIgnoreCase("help")) {

    Serial.println();
    Serial.println("Enter: channel angle");
    Serial.println("Example: 0 90");
    Serial.println("Enter: all angle");
    Serial.println("Example: all 90");
    Serial.println("Enter: show");
    Serial.println("Enter: help");
    Serial.println();

    return;
  }

  if (command.equalsIgnoreCase("show")) {
    showChannels();
    return;
  }

  // ALL command
  if (command.startsWith("all ") || command.startsWith("ALL ")) {

    int angle = command.substring(4).toInt();

    setAllServos(angle);
    return;
  }

  // Individual channel command
  int separator = command.indexOf(' ');

  if (separator == -1) {
    Serial.println("Invalid command. Example: 0 90");
    return;
  }

  int channel = command.substring(0, separator).toInt();
  int angle = command.substring(separator + 1).toInt();

  setServoAngle(channel, angle);
}

// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  Wire.begin();

  pwm.begin();

  pwm.setOscillatorFrequency(27000000);

  pwm.setPWMFreq(SERVO_FREQ);

  delay(500);

  // Initialize all servos to 90 degrees
  setAllServos(90);

  Serial.println();
  Serial.println("GOODBOY SERVO MANUAL CONTROL");
  Serial.println("Enter channel and angle.");
  Serial.println("Example: 0 90");
  Serial.println("Type help for commands.");

}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  if (Serial.available()) {

    String command = Serial.readStringUntil('\n');

    processCommand(command);

  }
}
