/**
 * @file BasicUsage.ino
 * @brief Basic example demonstrating MultiSonic library usage with 3 HC-SR04 sensors
 * @author Gilad Nahor
 * 
 * This example shows how to:
 * - Initialize the MultiSonic library
 * - Configure multiple sensors
 * - Read distance measurements simultaneously
 * - Handle measurement errors
 * 
 * Hardware Setup:
 * - Connect all HC-SR04 VCC pins to 5V
 * - Connect all HC-SR04 GND pins to GND
 * - Connect all HC-SR04 Trig pins to Arduino pin 7
 * - Connect HC-SR04 Echo pins to Arduino pins 8, 6, and 4
 * 
 * Wiring Diagram:
 * 
 *   Arduino Uno    HC-SR04 Sensor 1    HC-SR04 Sensor 2    HC-SR04 Sensor 3
 *   -----------    ----------------    ----------------    ----------------
 *   5V       ----> VCC               VCC               VCC
 *   GND      ----> GND               GND               GND
 *   Pin 7    ----> Trig              Trig              Trig
 *   Pin 8    ----> Echo              
 *   Pin 6    --------------------> Echo              
 *   Pin 4    --------------------------------> Echo
 */

#include <MultiSonic.h>

// Pin definitions
const uint8_t TRIGGER_PIN = 7;
const uint8_t ECHO_PINS[] = {8, 6, 4};  // Echo pins for sensors 0, 1, 2
const uint8_t NUM_SENSORS = 3;

// Create MultiSonic instance
MultiSonic multiSonic(TRIGGER_PIN, NUM_SENSORS);

// Array to store distance measurements
float distances[NUM_SENSORS];

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  Serial.println("MultiSonic Basic Usage Example");
  Serial.println("==============================");
  
  // Enable debug output (optional)
  multiSonic.enableDebug(true);
  
  // Initialize the sensors
  MultiSonicError result = multiSonic.begin(ECHO_PINS, NUM_SENSORS);
  
  if (result != MULTISONIC_SUCCESS) {
    Serial.print("Failed to initialize MultiSonic: ");
    Serial.println(multiSonic.getErrorString(result));
    while (1); // Stop execution on initialization failure
  }
  
  Serial.println("MultiSonic initialized successfully!");
  Serial.println("Starting distance measurements...");
  Serial.println();
}

void loop() {
  // Read all sensors simultaneously
  MultiSonicError result = multiSonic.readSensors(distances, NUM_SENSORS);
  
  // Display results
  Serial.print("Distances (cm): ");
  
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    Serial.print("S");
    Serial.print(i);
    Serial.print(":");
    
    if (distances[i] != INVALID_DISTANCE) {
      Serial.print(distances[i], 1);  // 1 decimal place
    } else {
      Serial.print("ERR");
    }
    
    if (i < NUM_SENSORS - 1) {
      Serial.print(" | ");
    }
  }
  
  // Display overall measurement status
  Serial.print(" [");
  if (result == MULTISONIC_SUCCESS) {
    Serial.print("OK");
  } else {
    Serial.print("ERR:");
    Serial.print(multiSonic.getErrorString(result));
  }
  Serial.println("]");
  
  // Wait before next measurement
  delay(100);
}

/**
 * Expected Output:
 * 
 * MultiSonic Basic Usage Example
 * ==============================
 * MultiSonic initialized successfully!
 * Starting distance measurements...
 * 
 * Distances (cm): S0:25.3 | S1:15.7 | S2:42.1 [OK]
 * Distances (cm): S0:25.1 | S1:15.9 | S2:42.3 [OK]
 * Distances (cm): S0:ERR | S1:16.1 | S2:41.8 [ERR:Timeout]
 * Distances (cm): S0:24.9 | S1:15.8 | S2:42.0 [OK]
 * 
 * Notes:
 * - Each sensor reading is labeled (S0, S1, S2)
 * - Invalid readings show as "ERR"
 * - Overall status shows "OK" for successful readings or error type
 * - Measurements update every 100ms
 */