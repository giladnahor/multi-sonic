/**
 * @file RobotNavigation.ino
 * @brief Practical robotics example using MultiSonic for obstacle avoidance
 * @author Gilad Nahor
 * 
 * This example demonstrates:
 * - Real-time obstacle detection for robot navigation
 * - Multi-directional sensing (front, left, right)
 * - Obstacle avoidance decision making
 * - Performance optimization for robotics applications
 * 
 * Robot Sensor Layout:
 *        [Front Sensor]
 *             |
 *   [Left] --Robot-- [Right]
 * 
 * Hardware Setup:
 * - Front sensor: Echo pin 8
 * - Left sensor:  Echo pin 6  
 * - Right sensor: Echo pin 4
 * - All Trig pins connected to pin 7
 */

#include <MultiSonic.h>

// Pin definitions
const uint8_t TRIGGER_PIN = 7;
const uint8_t ECHO_PINS[] = {8, 6, 4};  // Front, Left, Right
const uint8_t NUM_SENSORS = 3;

// Sensor indices for clarity
const uint8_t FRONT_SENSOR = 0;
const uint8_t LEFT_SENSOR = 1;
const uint8_t RIGHT_SENSOR = 2;

// Navigation parameters
const float OBSTACLE_THRESHOLD = 20.0;    // Stop if obstacle within 20cm
const float TURN_THRESHOLD = 30.0;        // Consider turning if obstacle within 30cm
const float CLEAR_DISTANCE = 50.0;        // Distance considered "clear" for navigation

// Create MultiSonic instance
MultiSonic multiSonic(TRIGGER_PIN, NUM_SENSORS);

// Navigation state
enum NavigationState {
  MOVING_FORWARD,
  OBSTACLE_DETECTED,
  TURNING_LEFT,
  TURNING_RIGHT,
  STOPPED
};

NavigationState currentState = MOVING_FORWARD;
float distances[NUM_SENSORS];
unsigned long lastStateChange = 0;
unsigned long lastMeasurement = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("MultiSonic Robot Navigation Example");
  Serial.println("==================================");
  
  // Initialize sensors with optimized settings for robotics
  MultiSonicError result = multiSonic.begin(ECHO_PINS, NUM_SENSORS);
  if (result != MULTISONIC_SUCCESS) {
    Serial.println("Sensor initialization failed!");
    while (1);
  }
  
  // Configure for robotics use
  setupRoboticsConfiguration();
  
  Serial.println("Robot navigation system ready!");
  Serial.println("Navigation states: FORWARD, OBSTACLE, TURN_LEFT, TURN_RIGHT, STOPPED");
  Serial.println();
  
  // Initialize timing
  lastMeasurement = millis();
  lastStateChange = millis();
}

void setupRoboticsConfiguration() {
  // Fast timeout for responsive navigation (1.5m max range)
  multiSonic.setTimeout(9000);  // 1.5m * 6000 μs/m = 9000 μs
  
  // Enable filtering for stable readings
  multiSonic.enableFiltering(true, 3);  // Small filter for responsiveness
  
  // Set room temperature (adjust as needed)
  multiSonic.setTemperature(20.0);
  
  // Optional: Enable debug for development
  // multiSonic.enableDebug(true);
}

void loop() {
  // Take measurements at 50Hz (20ms intervals) for responsive navigation
  if (millis() - lastMeasurement >= 20) {
    lastMeasurement = millis();
    
    // Read sensors with filtering
    MultiSonicError result = multiSonic.readSensorsFiltered(distances, NUM_SENSORS);
    
    // Process navigation based on sensor data
    processNavigation(result);
    
    // Display current status
    displayNavigationStatus();
  }
  
  // Execute current navigation command
  executeNavigation();
}

void processNavigation(MultiSonicError sensorResult) {
  // Get current distances (use large value for invalid readings)
  float frontDist = (distances[FRONT_SENSOR] != INVALID_DISTANCE) ? distances[FRONT_SENSOR] : 999.0;
  float leftDist = (distances[LEFT_SENSOR] != INVALID_DISTANCE) ? distances[LEFT_SENSOR] : 999.0;
  float rightDist = (distances[RIGHT_SENSOR] != INVALID_DISTANCE) ? distances[RIGHT_SENSOR] : 999.0;
  
  NavigationState newState = currentState;
  
  // Navigation decision logic
  if (frontDist < OBSTACLE_THRESHOLD) {
    // Immediate obstacle - stop and decide turn direction
    newState = OBSTACLE_DETECTED;
  }
  else if (frontDist < TURN_THRESHOLD) {
    // Obstacle ahead - choose turn direction based on side clearance
    if (leftDist > rightDist) {
      newState = TURNING_LEFT;
    } else {
      newState = TURNING_RIGHT;
    }
  }
  else if (currentState == TURNING_LEFT || currentState == TURNING_RIGHT) {
    // Continue turning until front is clear and we've turned enough
    if (frontDist > CLEAR_DISTANCE && (millis() - lastStateChange) > 1000) {
      newState = MOVING_FORWARD;
    }
  }
  else if (currentState == OBSTACLE_DETECTED) {
    // Decide turn direction when stopped
    if (leftDist > rightDist && leftDist > TURN_THRESHOLD) {
      newState = TURNING_LEFT;
    } else if (rightDist > TURN_THRESHOLD) {
      newState = TURNING_RIGHT;
    }
    // Otherwise stay stopped
  }
  else {
    // Default to moving forward if path is clear
    newState = MOVING_FORWARD;
  }
  
  // Handle sensor failures
  if (sensorResult != MULTISONIC_SUCCESS) {
    // If sensors fail, stop for safety
    if (frontDist == 999.0) {  // Front sensor failed
      newState = STOPPED;
    }
  }
  
  // Update state if changed
  if (newState != currentState) {
    currentState = newState;
    lastStateChange = millis();
  }
}

void executeNavigation() {
  // This function would control actual motors in a real robot
  // Here we just simulate the commands
  
  switch (currentState) {
    case MOVING_FORWARD:
      // setMotors(FORWARD, MEDIUM_SPEED);
      break;
      
    case OBSTACLE_DETECTED:
      // setMotors(STOP, 0);
      break;
      
    case TURNING_LEFT:
      // setMotors(TURN_LEFT, SLOW_SPEED);
      break;
      
    case TURNING_RIGHT:
      // setMotors(TURN_RIGHT, SLOW_SPEED);
      break;
      
    case STOPPED:
      // setMotors(STOP, 0);
      break;
  }
}

void displayNavigationStatus() {
  // Display compact status line
  Serial.print("F:");
  Serial.print((distances[FRONT_SENSOR] != INVALID_DISTANCE) ? distances[FRONT_SENSOR] : -1, 0);
  Serial.print(" L:");
  Serial.print((distances[LEFT_SENSOR] != INVALID_DISTANCE) ? distances[LEFT_SENSOR] : -1, 0);
  Serial.print(" R:");
  Serial.print((distances[RIGHT_SENSOR] != INVALID_DISTANCE) ? distances[RIGHT_SENSOR] : -1, 0);
  Serial.print(" | State:");
  
  switch (currentState) {
    case MOVING_FORWARD:
      Serial.print("FORWARD   ");
      break;
    case OBSTACLE_DETECTED:
      Serial.print("OBSTACLE  ");
      break;
    case TURNING_LEFT:
      Serial.print("TURN_LEFT ");
      break;
    case TURNING_RIGHT:
      Serial.print("TURN_RIGHT");
      break;
    case STOPPED:
      Serial.print("STOPPED   ");
      break;
  }
  
  // Add visual obstacle warning
  float frontDist = (distances[FRONT_SENSOR] != INVALID_DISTANCE) ? distances[FRONT_SENSOR] : 999.0;
  if (frontDist < OBSTACLE_THRESHOLD) {
    Serial.print(" ⚠️ ");
  } else if (frontDist < TURN_THRESHOLD) {
    Serial.print(" ⚡ ");
  } else {
    Serial.print(" ✓ ");
  }
  
  Serial.println();
}

/**
 * Motor Control Functions (to be implemented based on your robot hardware)
 * 
 * Example implementations for common motor drivers:
 */

/*
// Example for L298N motor driver
const int MOTOR_LEFT_A = 9;
const int MOTOR_LEFT_B = 10;
const int MOTOR_RIGHT_A = 11;
const int MOTOR_RIGHT_B = 12;

enum MotorCommand {
  STOP,
  FORWARD,
  BACKWARD,
  TURN_LEFT,
  TURN_RIGHT
};

void setMotors(MotorCommand command, int speed) {
  switch (command) {
    case FORWARD:
      analogWrite(MOTOR_LEFT_A, speed);
      analogWrite(MOTOR_LEFT_B, 0);
      analogWrite(MOTOR_RIGHT_A, speed);
      analogWrite(MOTOR_RIGHT_B, 0);
      break;
      
    case TURN_LEFT:
      analogWrite(MOTOR_LEFT_A, 0);
      analogWrite(MOTOR_LEFT_B, speed);
      analogWrite(MOTOR_RIGHT_A, speed);
      analogWrite(MOTOR_RIGHT_B, 0);
      break;
      
    case TURN_RIGHT:
      analogWrite(MOTOR_LEFT_A, speed);
      analogWrite(MOTOR_LEFT_B, 0);
      analogWrite(MOTOR_RIGHT_A, 0);
      analogWrite(MOTOR_RIGHT_B, speed);
      break;
      
    case STOP:
    default:
      analogWrite(MOTOR_LEFT_A, 0);
      analogWrite(MOTOR_LEFT_B, 0);
      analogWrite(MOTOR_RIGHT_A, 0);
      analogWrite(MOTOR_RIGHT_B, 0);
      break;
  }
}
*/

/**
 * Expected Output:
 * 
 * MultiSonic Robot Navigation Example
 * ==================================
 * Robot navigation system ready!
 * 
 * F:45 L:32 R:28 | State:FORWARD    ✓
 * F:42 L:30 R:25 | State:FORWARD    ✓
 * F:25 L:28 R:22 | State:TURN_LEFT  ⚡
 * F:22 L:25 R:20 | State:TURN_LEFT  ⚡
 * F:15 L:22 R:18 | State:OBSTACLE   ⚠️
 * F:18 L:35 R:15 | State:TURN_LEFT  ⚠️
 * F:25 L:40 R:20 | State:TURN_LEFT  ⚡
 * F:55 L:45 R:35 | State:FORWARD    ✓
 * 
 * Key Features for Robotics:
 * - 50Hz update rate for responsive navigation
 * - Intelligent obstacle avoidance logic
 * - Robust error handling for sensor failures
 * - Optimized timeout for indoor navigation
 * - Clear state machine for predictable behavior
 * - Visual status indicators for debugging
 */