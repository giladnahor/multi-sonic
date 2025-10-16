/**
 * @file DataLogging.ino
 * @brief Data logging example with CSV output and statistical analysis
 * @author Gilad Nahor
 * 
 * This example demonstrates:
 * - Structured data logging in CSV format
 * - Statistical analysis of sensor data
 * - Performance monitoring and benchmarking
 * - Data export for external analysis
 * 
 * Output formats:
 * - CSV data for spreadsheet analysis
 * - Statistical summaries
 * - Performance metrics
 * - Error rate analysis
 */

#include <MultiSonic.h>

// Pin definitions
const uint8_t TRIGGER_PIN = 7;
const uint8_t ECHO_PINS[] = {8, 6, 4};
const uint8_t NUM_SENSORS = 3;

// Data logging configuration
const uint16_t SAMPLES_PER_SESSION = 100;   // Number of samples to collect
const uint16_t SAMPLE_INTERVAL_MS = 50;     // Time between samples (20Hz)
const bool ENABLE_CSV_HEADER = true;        // Include CSV headers
const bool ENABLE_STATISTICS = true;        // Calculate and display statistics

// Create MultiSonic instance
MultiSonic multiSonic(TRIGGER_PIN, NUM_SENSORS);

// Data storage for analysis
struct SensorStats {
  float sum;
  float sumSquared;
  float minimum;
  float maximum;
  uint16_t validSamples;
  uint16_t errorCount;
};

SensorStats stats[NUM_SENSORS];
uint16_t currentSample = 0;
unsigned long sessionStartTime = 0;
unsigned long lastSampleTime = 0;

void setup() {
  Serial.begin(115200);  // Higher baud rate for data logging
  
  Serial.println("MultiSonic Data Logging Example");
  Serial.println("===============================");
  Serial.print("Collecting ");
  Serial.print(SAMPLES_PER_SESSION);
  Serial.print(" samples at ");
  Serial.print(1000 / SAMPLE_INTERVAL_MS);
  Serial.println(" Hz");
  Serial.println();
  
  // Initialize sensors
  MultiSonicError result = multiSonic.begin(ECHO_PINS, NUM_SENSORS);
  if (result != MULTISONIC_SUCCESS) {
    Serial.println("ERROR: Sensor initialization failed!");
    while (1);
  }
  
  // Configure for data logging
  setupDataLogging();
  
  // Initialize statistics
  initializeStats();
  
  // Print CSV header if enabled
  if (ENABLE_CSV_HEADER) {
    printCSVHeader();
  }
  
  // Start data collection
  sessionStartTime = millis();
  lastSampleTime = millis();
  
  Serial.println("Data collection started...");
  Serial.println();
}

void setupDataLogging() {
  // Optimize for consistent timing
  multiSonic.setTimeout(15000);  // 2.5m range for indoor use
  
  // Enable filtering for cleaner data
  multiSonic.enableFiltering(true, 5);
  
  // Set temperature (adjust for your environment)
  multiSonic.setTemperature(21.0);
  
  // Disable debug output during data collection
  multiSonic.enableDebug(false);
}

void initializeStats() {
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    stats[i].sum = 0.0;
    stats[i].sumSquared = 0.0;
    stats[i].minimum = 999.0;
    stats[i].maximum = 0.0;
    stats[i].validSamples = 0;
    stats[i].errorCount = 0;
  }
}

void loop() {
  // Check if it's time for next sample
  if (millis() - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    lastSampleTime = millis();
    
    // Take measurement
    collectDataSample();
    
    currentSample++;
    
    // Check if session is complete
    if (currentSample >= SAMPLES_PER_SESSION) {
      completeDataSession();
      
      // Wait for user input to start new session
      waitForNewSession();
    }
  }
}

void collectDataSample() {
  float distances[NUM_SENSORS];
  MeasurementResult detailedResults[NUM_SENSORS];
  
  // Record timing
  unsigned long measurementStart = micros();
  
  // Take measurements
  MultiSonicError result = multiSonic.readSensorsFiltered(distances, NUM_SENSORS);
  multiSonic.getDetailedResults(detailedResults, NUM_SENSORS);
  
  unsigned long measurementTime = micros() - measurementStart;
  
  // Print CSV data line
  printCSVDataLine(distances, detailedResults, result, measurementTime);
  
  // Update statistics
  updateStatistics(distances);
}

void printCSVHeader() {
  Serial.println("# MultiSonic Data Log");
  Serial.print("# Session started: ");
  Serial.println(millis());
  Serial.print("# Sample interval: ");
  Serial.print(SAMPLE_INTERVAL_MS);
  Serial.println(" ms");
  Serial.print("# Temperature: ");
  Serial.print(multiSonic.getTemperature());
  Serial.println(" °C");
  Serial.print("# Timeout: ");
  Serial.print(multiSonic.getTimeout());
  Serial.println(" μs");
  Serial.println("#");
  
  // CSV header
  Serial.print("Sample,Timestamp,");
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    Serial.print("S");
    Serial.print(i);
    Serial.print("_Distance,S");
    Serial.print(i);
    Serial.print("_Duration,S");
    Serial.print(i);
    Serial.print("_Valid");
    if (i < NUM_SENSORS - 1) Serial.print(",");
  }
  Serial.println(",MeasurementTime,OverallResult");
}

void printCSVDataLine(float* distances, MeasurementResult* results, 
                     MultiSonicError overallResult, unsigned long measurementTime) {
  // Sample number and timestamp
  Serial.print(currentSample);
  Serial.print(",");
  Serial.print(millis() - sessionStartTime);
  Serial.print(",");
  
  // Sensor data
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    // Distance
    if (distances[i] != INVALID_DISTANCE) {
      Serial.print(distances[i], 2);
    } else {
      Serial.print("NaN");
    }
    Serial.print(",");
    
    // Duration
    if (results[i].valid) {
      Serial.print(results[i].durationUs);
    } else {
      Serial.print("0");
    }
    Serial.print(",");
    
    // Valid flag
    Serial.print(results[i].valid ? "1" : "0");
    
    if (i < NUM_SENSORS - 1) Serial.print(",");
  }
  
  // Measurement timing and overall result
  Serial.print(",");
  Serial.print(measurementTime);
  Serial.print(",");
  Serial.println(overallResult);
}

void updateStatistics(float* distances) {
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    if (distances[i] != INVALID_DISTANCE) {
      // Valid measurement
      stats[i].sum += distances[i];
      stats[i].sumSquared += distances[i] * distances[i];
      stats[i].validSamples++;
      
      if (distances[i] < stats[i].minimum) {
        stats[i].minimum = distances[i];
      }
      if (distances[i] > stats[i].maximum) {
        stats[i].maximum = distances[i];
      }
    } else {
      // Error
      stats[i].errorCount++;
    }
  }
}

void completeDataSession() {
  unsigned long sessionDuration = millis() - sessionStartTime;
  
  Serial.println();
  Serial.println("=== DATA COLLECTION COMPLETE ===");
  Serial.print("Session duration: ");
  Serial.print(sessionDuration);
  Serial.println(" ms");
  Serial.print("Total samples: ");
  Serial.println(currentSample);
  Serial.print("Average sample rate: ");
  Serial.print((float)currentSample * 1000.0 / sessionDuration, 1);
  Serial.println(" Hz");
  Serial.println();
  
  if (ENABLE_STATISTICS) {
    printStatistics();
  }
}

void printStatistics() {
  Serial.println("=== STATISTICAL ANALYSIS ===");
  Serial.println();
  
  // Header
  Serial.println("Sensor | Samples | Errors | Success% | Mean   | StdDev | Min    | Max    | Range");
  Serial.println("-------|---------|--------|----------|--------|--------|--------|--------|--------");
  
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    Serial.print("  S");
    Serial.print(i);
    Serial.print("   |");
    
    // Sample counts
    uint16_t totalSamples = stats[i].validSamples + stats[i].errorCount;
    Serial.print("   ");
    if (totalSamples < 100) Serial.print(" ");
    if (totalSamples < 10) Serial.print(" ");
    Serial.print(totalSamples);
    Serial.print("   |");
    
    Serial.print("   ");
    if (stats[i].errorCount < 100) Serial.print(" ");
    if (stats[i].errorCount < 10) Serial.print(" ");
    Serial.print(stats[i].errorCount);
    Serial.print("   |");
    
    // Success rate
    float successRate = (totalSamples > 0) ? 
      (float)stats[i].validSamples * 100.0 / totalSamples : 0.0;
    Serial.print("   ");
    if (successRate < 100) Serial.print(" ");
    if (successRate < 10) Serial.print(" ");
    Serial.print(successRate, 1);
    Serial.print("%  |");
    
    if (stats[i].validSamples > 0) {
      // Calculate statistics
      float mean = stats[i].sum / stats[i].validSamples;
      float variance = (stats[i].sumSquared / stats[i].validSamples) - (mean * mean);
      float stdDev = sqrt(variance);
      float range = stats[i].maximum - stats[i].minimum;
      
      // Mean
      Serial.print(" ");
      if (mean < 100) Serial.print(" ");
      if (mean < 10) Serial.print(" ");
      Serial.print(mean, 1);
      Serial.print(" |");
      
      // Standard deviation
      Serial.print("  ");
      if (stdDev < 10) Serial.print(" ");
      Serial.print(stdDev, 2);
      Serial.print(" |");
      
      // Minimum
      Serial.print(" ");
      if (stats[i].minimum < 100) Serial.print(" ");
      if (stats[i].minimum < 10) Serial.print(" ");
      Serial.print(stats[i].minimum, 1);
      Serial.print(" |");
      
      // Maximum
      Serial.print(" ");
      if (stats[i].maximum < 100) Serial.print(" ");
      if (stats[i].maximum < 10) Serial.print(" ");
      Serial.print(stats[i].maximum, 1);
      Serial.print(" |");
      
      // Range
      Serial.print("  ");
      if (range < 100) Serial.print(" ");
      if (range < 10) Serial.print(" ");
      Serial.print(range, 1);
      
    } else {
      Serial.print("   N/A  |   N/A  |   N/A  |   N/A  |   N/A");
    }
    
    Serial.println();
  }
  
  Serial.println();
  
  // Performance summary
  printPerformanceSummary();
}

void printPerformanceSummary() {
  Serial.println("=== PERFORMANCE SUMMARY ===");
  
  // Overall success rate
  uint16_t totalValidSamples = 0;
  uint16_t totalErrors = 0;
  
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    totalValidSamples += stats[i].validSamples;
    totalErrors += stats[i].errorCount;
  }
  
  uint16_t totalMeasurements = totalValidSamples + totalErrors;
  float overallSuccessRate = (totalMeasurements > 0) ? 
    (float)totalValidSamples * 100.0 / totalMeasurements : 0.0;
  
  Serial.print("Overall success rate: ");
  Serial.print(overallSuccessRate, 1);
  Serial.println("%");
  
  Serial.print("Total measurements: ");
  Serial.println(totalMeasurements);
  
  Serial.print("Valid measurements: ");
  Serial.println(totalValidSamples);
  
  Serial.print("Failed measurements: ");
  Serial.println(totalErrors);
  
  // Recommendations
  Serial.println();
  Serial.println("=== RECOMMENDATIONS ===");
  
  if (overallSuccessRate > 95.0) {
    Serial.println("✓ Excellent performance - system operating optimally");
  } else if (overallSuccessRate > 90.0) {
    Serial.println("⚡ Good performance - minor optimization may help");
  } else if (overallSuccessRate > 80.0) {
    Serial.println("⚠️ Moderate performance - check sensor alignment and environment");
  } else {
    Serial.println("❌ Poor performance - check wiring, power, and sensor placement");
  }
  
  Serial.println();
}

void waitForNewSession() {
  Serial.println("Press any key to start new data collection session...");
  
  // Wait for user input
  while (!Serial.available()) {
    delay(100);
  }
  
  // Clear input buffer
  while (Serial.available()) {
    Serial.read();
  }
  
  // Reset for new session
  currentSample = 0;
  initializeStats();
  sessionStartTime = millis();
  lastSampleTime = millis();
  
  Serial.println();
  Serial.println("Starting new data collection session...");
  Serial.println();
  
  if (ENABLE_CSV_HEADER) {
    printCSVHeader();
  }
}

/**
 * Data Analysis Tips:
 * 
 * 1. CSV Output:
 *    - Copy CSV data to spreadsheet for detailed analysis
 *    - Create charts to visualize sensor performance over time
 *    - Identify patterns and anomalies in the data
 * 
 * 2. Statistical Metrics:
 *    - Mean: Average distance measurement
 *    - StdDev: Measurement consistency (lower is better)
 *    - Range: Variation in measurements
 *    - Success Rate: Reliability percentage
 * 
 * 3. Performance Optimization:
 *    - Success rates >95% indicate optimal performance
 *    - High standard deviation suggests environmental interference
 *    - Consistent errors may indicate hardware issues
 * 
 * 4. Environmental Factors:
 *    - Temperature affects sound speed (automatically compensated)
 *    - Air currents can affect measurement accuracy
 *    - Reflective surfaces may cause interference
 * 
 * Expected Output Format:
 * Sample,Timestamp,S0_Distance,S0_Duration,S0_Valid,S1_Distance,S1_Duration,S1_Valid,S2_Distance,S2_Duration,S2_Valid,MeasurementTime,OverallResult
 * 0,0,25.34,1472,1,18.67,1085,1,32.12,1866,1,1250,0
 * 1,50,25.31,1470,1,18.71,1088,1,32.08,1863,1,1245,0
 */