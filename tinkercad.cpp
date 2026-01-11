C++
#include <Servo.h>

// --- Pin Definitions ---

// Ultrasonic Sensor (HC-SR04)
const int TRIG_PIN = 9;  // Trigger pin connected to Arduino D9
const int ECHO_PIN = 10; // Echo pin connected to Arduino D10

// Servo Motor
const int SERVO_PIN = 3; // Servo signal pin connected to Arduino D3

// Motors (Connected via L293D Driver)
// Left Motor
const int MOTOR_LEFT_A = 4; // L293D Input 1
const int MOTOR_LEFT_B = 5; // L293D Input 2

// Right Motor
const int MOTOR_RIGHT_A = 6; // L293D Input 3
const int MOTOR_RIGHT_B = 7; // L293D Input 4

// --- Variables ---
Servo headServo;       // Servo object to control the sensor
long duration;         // Variable for the duration of sound wave travel
int distance;          // Variable for the distance measurement
const int OBSTACLE_LIMIT = 40; // Obstacle detection threshold in cm

void setup() {
  Serial.begin(9600); // Initialize Serial Monitor for debugging

  // Motor Pins Setup (Set as Outputs)
  pinMode(MOTOR_LEFT_A, OUTPUT);
  pinMode(MOTOR_LEFT_B, OUTPUT);
  pinMode(MOTOR_RIGHT_A, OUTPUT);
  pinMode(MOTOR_RIGHT_B, OUTPUT);

  // Ultrasonic Sensor Pins Setup
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Servo Initialization
  headServo.attach(SERVO_PIN);
  headServo.write(90); // Set servo to center position (look forward)
  
  delay(1000); // Wait 1 second before starting
}

void loop() {
  // 1. Measure distance
  distance = getDistance();
  Serial.print("Distance: ");
  Serial.println(distance);

  // 2. Obstacle Avoidance Logic
  if (distance < OBSTACLE_LIMIT) {
    // If an obstacle is detected within the limit
    stopMotors();
    delay(500);
    
    // Move backward to create space
    moveBackward();
    delay(500);
    stopMotors();

    // Scan surroundings
    int leftDist = scanLeft();
    int rightDist = scanRight();
    
    // Reset servo to center
    headServo.write(90); 
    delay(500);

    // Decision: Turn towards the direction with more space
    if (leftDist > rightDist) {
      Serial.println("Turning Left");
      turnLeft();
    } else {
      Serial.println("Turning Right");
      turnRight();
    }
    
    delay(600); // Duration of the turn
    stopMotors();
    
  } else {
    // If path is clear, keep moving forward
    moveForward();
  }
  
  delay(100); // Short delay for loop stability
}

// --- Helper Functions ---

// Function to measure distance using HC-SR04
int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  duration = pulseIn(ECHO_PIN, HIGH);
  
  // Calculate distance in cm (Speed of sound is approx 340 m/s)
  return duration * 0.034 / 2;
}

// Move Forward
void moveForward() {
  // Left Motor Forward
  digitalWrite(MOTOR_LEFT_A, HIGH);
  digitalWrite(MOTOR_LEFT_B, LOW);
  // Right Motor Forward
  digitalWrite(MOTOR_RIGHT_A, HIGH);
  digitalWrite(MOTOR_RIGHT_B, LOW);
}

// Move Backward
void moveBackward() {
  // Left Motor Backward
  digitalWrite(MOTOR_LEFT_A, LOW);
  digitalWrite(MOTOR_LEFT_B, HIGH);
  // Right Motor Backward
  digitalWrite(MOTOR_RIGHT_A, LOW);
  digitalWrite(MOTOR_RIGHT_B, HIGH);
}

// Turn Left (Tank Turn - Wheels spin in opposite directions)
void turnLeft() {
  digitalWrite(MOTOR_LEFT_A, LOW);  // Left Motor Backward
  digitalWrite(MOTOR_LEFT_B, HIGH);
  digitalWrite(MOTOR_RIGHT_A, HIGH); // Right Motor Forward
  digitalWrite(MOTOR_RIGHT_B, LOW);
}

// Turn Right (Tank Turn)
void turnRight() {
  digitalWrite(MOTOR_LEFT_A, HIGH); // Left Motor Forward
  digitalWrite(MOTOR_LEFT_B, LOW);
  digitalWrite(MOTOR_RIGHT_A, LOW);  // Right Motor Backward
  digitalWrite(MOTOR_RIGHT_B, HIGH);
}

// Stop all motors
void stopMotors() {
  digitalWrite(MOTOR_LEFT_A, LOW);
  digitalWrite(MOTOR_LEFT_B, LOW);
  digitalWrite(MOTOR_RIGHT_A, LOW);
  digitalWrite(MOTOR_RIGHT_B, LOW);
}

// Scan Left with Servo
int scanLeft() {
  headServo.write(170); // Rotate servo to left
  delay(500);           // Wait for servo to reach position
  int d = getDistance();
  return d;
}

// Scan Right with Servo
int scanRight() {
  headServo.write(10);  // Rotate servo to right
  delay(500);
  int d = getDistance();
  return d;
}
