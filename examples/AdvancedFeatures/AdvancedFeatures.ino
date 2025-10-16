/**
 * @file AdvancedFeatures.ino
 * @brief Advanced example demonstrating filtering, calibration, and temperature compensation
 * @author Gilad Nahor
 * 
 * This example shows how to:
 * - Use filtering to reduce measurement noise
 * - Calibrate sensors for improved accuracy
 * - Apply temperature compensation
 * - Access detailed measurement results
 * - Use diagnostic tools
 * 
 * Hardware Setup: Same as BasicUsage example
 */

#include <MultiSonic.h>

// Pin definitions
const uint8_t TRIGGER_PIN = 7;
const uint8_t ECHO_PINS[] = {8, 6, 4};
const uint8_t NUM_SENSORS = 3;

// Create MultiSonic instance
MultiSonic multiSonic(TRIGGER_PIN, NUM_SENSORS);

// Arrays for measurements
float distances[NUM_SENSORS];
float filteredDistances[NUM_SENSORS];
MeasurementResult detailedResults[NUM_SENSORS];

// Calibration and temperature settings
const float ROOM_TEMPERATURE = 22.0;  // Current room temperature in Celsius
const float CALIBRATION_DISTANCE = 30.0;  // Known distance for calibration (cm)

void setup() {
  Serial.begin(9600);
  Serial.println("MultiSonic Advanced Features Example");
  Serial.println("===================================");
  
  // Enable debug output
  multiSonic.enableDebug(true);
  
  // Initialize sensors
  MultiSonicError result = multiSonic.begin(ECHO_PINS, NUM_SENSORS);
  if (result != MULTISONIC_SUCCESS) {
    Serial.print("Initialization failed: ");
    Serial.println(multiSonic.getErrorString(result));
    while (1);
  }
  
  // Configure advanced features
  setupAdvancedFeatures();
  
  // Perform calibration
  performCalibration();
  
  Serial.println("Setup complete. Starting measurements...");
  Serial.println();
}

void setupAdvancedFeatures() {
  Serial.println("Configuring advanced features...");
  
  // Set temperature for accurate sound speed calculation
  multiSonic.setTemperature(ROOM_TEMPERATURE);
  
  // Enable filtering with 5-sample moving average
  MultiSonicError result = multiSonic.enableFiltering(true, 5);
  if (result != MULTISONIC_SUCCESS) {
    Serial.println("Warning: Could not enable filtering");
  }
  
  // Set custom timeout for 3-meter range
  multiSonic.setTimeout(18000);  // 3m * 6000 μs/m = 18000 μs
  
  // Print diagnostic information
  multiSonic.printDiagnostics();
}

void performCalibration() {
  Serial.println("Starting sensor calibration...");
  Serial.print("Place a target at exactly ");
  Serial.print(CALIBRATION_DISTANCE);
  Serial.println(" cm from all sensors.");
  Serial.println("Press any key to start calibration...");
  
  // Wait for user input
  while (!Serial.available()) {
    delay(100);
  }
  while (Serial.available()) {
    Serial.read(); // Clear buffer
  }
  
  Serial.println("Calibrating... (taking 10 samples)");
  
  MultiSonicError result = multiSonic.calibrateSensors(CALIBRATION_DISTANCE, 10);
  
  if (result == MULTISONIC_SUCCESS) {
    Serial.println("Calibration successful!");
  } else {
    Serial.print("Calibration failed: ");
    Serial.println(multiSonic.getErrorString(result));
    Serial.println("Continuing with default calibration...");
  }
  
  Serial.println();
}

void loop() {
  // Take raw measurements
  MultiSonicError rawResult = multiSonic.readSensors(distances, NUM_SENSORS);
  
  // Take filtered measurements
  MultiSonicError filteredResult = multiSonic.readSensorsFiltered(filteredDistances, NUM_SENSORS);
  
  // Get detailed results
  multiSonic.getDetailedResults(detailedResults, NUM_SENSORS);
  
  // Display comprehensive results
  displayResults(rawResult, filteredResult);
  
  delay(200);
}

void displayResults(MultiSonicError rawResult, MultiSonicError filteredResult) {
  Serial.println("=== Measurement Results ===");
  
  // Header
  Serial.println("Sensor | Raw (cm) | Filtered | Duration | Status");
  Serial.println("-------|----------|----------|----------|--------");
  
  // Results for each sensor
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    Serial.print("  S");
    Serial.print(i);
    Serial.print("   |");
    
    // Raw distance
    if (distances[i] != INVALID_DISTANCE) {
      Serial.print("   ");
      if (distances[i] < 100) Serial.print(" ");
      if (distances[i] < 10) Serial.print(" ");
      Serial.print(distances[i], 1);
    } else {
      Serial.print("   ERR ");
    }
    Serial.print("  |");
    
    // Filtered distance
    if (filteredDistances[i] != INVALID_DISTANCE) {
      Serial.print("   ");
      if (filteredDistances[i] < 100) Serial.print(" ");
      if (filteredDistances[i] < 10) Serial.print(" ");
      Serial.print(filteredDistances[i], 1);
    } else {
      Serial.print("   ERR ");
    }
    Serial.print("  |");
    
    // Duration
    if (detailedResults[i].valid) {
      Serial.print("   ");
      if (detailedResults[i].durationUs < 10000) Serial.print(" ");
      if (detailedResults[i].durationUs < 1000) Serial.print(" ");
      Serial.print(detailedResults[i].durationUs);
      Serial.print("μs");
    } else {
      Serial.print("    ---  ");
    }
    Serial.print(" |");
    
    // Status
    if (detailedResults[i].valid) {
      Serial.print("   OK");
    } else {
      Serial.print("  ");
      Serial.print(multiSonic.getErrorString(detailedResults[i].errorCode));
    }
    
    Serial.println();
  }
  
  // Overall status
  Serial.print("Overall: Raw=");
  Serial.print(multiSonic.getErrorString(rawResult));
  Serial.print(", Filtered=");
  Serial.println(multiSonic.getErrorString(filteredResult));
  
  // Temperature info
  Serial.print("Temperature: ");
  Serial.print(multiSonic.getTemperature());
  Serial.print("°C, Timeout: ");
  Serial.print(multiSonic.getTimeout());
  Serial.println("μs");
  
  Serial.println();
  delay(800); // Pause for readability
}

/**
 * Advanced Features Demonstrated:
 * 
 * 1. Temperature Compensation:
 *    - Automatically adjusts sound speed based on temperature
 *    - Improves accuracy across temperature variations
 * 
 * 2. Filtering:
 *    - 5-sample moving average reduces noise
 *    - Outlier detection prevents bad readings from affecting filter
 * 
 * 3. Calibration:
 *    - Corrects for sensor-to-sensor variations
 *    - Accounts for mounting position differences
 * 
 * 4. Detailed Results:
 *    - Access to raw timing data
 *    - Individual sensor error codes
 *    - Validation status for each measurement
 * 
 * 5. Diagnostics:
 *    - Complete system status
 *    - Configuration verification
 *    - Performance monitoring
 * 
 * Expected improvements with advanced features:
 * - Reduced measurement noise (±0.5cm vs ±2cm)
 * - Better accuracy across temperature range
 * - More reliable readings in challenging conditions
 * - Detailed troubleshooting information
 */