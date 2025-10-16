# MultiSonic API Reference

## Table of Contents
1. [Class Overview](#class-overview)
2. [Constructor](#constructor)
3. [Initialization Methods](#initialization-methods)
4. [Measurement Methods](#measurement-methods)
5. [Configuration Methods](#configuration-methods)
6. [Advanced Features](#advanced-features)
7. [Diagnostic Methods](#diagnostic-methods)
8. [Data Structures](#data-structures)
9. [Constants and Enums](#constants-and-enums)
10. [Usage Examples](#usage-examples)

## Class Overview

```cpp
class MultiSonic
```

The main class for managing multiple HC-SR04 ultrasonic sensors with parallel measurement capability.

### Key Features
- Simultaneous measurement of multiple sensors
- Advanced filtering and calibration
- Temperature compensation
- Comprehensive error handling
- Debug and diagnostic tools

## Constructor

### MultiSonic()

```cpp
MultiSonic(uint8_t trigPin, uint8_t maxSensors = MAX_SENSORS)
```

Creates a new MultiSonic instance.

**Parameters:**
- `trigPin` - Digital pin number for trigger signal (shared by all sensors)
- `maxSensors` - Maximum number of sensors to support (default: MAX_SENSORS = 8)

**Example:**
```cpp
MultiSonic multiSonic(7, 3); // Trigger on pin 7, max 3 sensors
```

**Notes:**
- Constructor allocates memory for sensor configurations
- Check `getLastError()` after construction for memory allocation errors
- Destructor automatically cleans up allocated memory

## Initialization Methods

### begin()

```cpp
MultiSonicError begin(const uint8_t* sensorPins, uint8_t count)
```

Initializes the library and configures sensors.

**Parameters:**
- `sensorPins` - Array of echo pin numbers
- `count` - Number of sensors to configure

**Returns:** `MultiSonicError` status code

**Example:**
```cpp
const uint8_t ECHO_PINS[] = {8, 6, 4};
MultiSonicError result = multiSonic.begin(ECHO_PINS, 3);
if (result != MULTISONIC_SUCCESS) {
    Serial.println("Initialization failed!");
}
```

### configureSensor()

```cpp
MultiSonicError configureSensor(uint8_t index, uint8_t echoPin, float offsetCm = 0.0)
```

Configures or reconfigures a single sensor.

**Parameters:**
- `index` - Sensor index (0-based)
- `echoPin` - Digital pin for echo signal
- `offsetCm` - Calibration offset in centimeters (default: 0.0)

**Returns:** `MultiSonicError` status code

**Example:**
```cpp
// Configure sensor 0 on pin 8 with 1.5cm offset
multiSonic.configureSensor(0, 8, 1.5);
```

## Measurement Methods

### readSensors()

```cpp
MultiSonicError readSensors(float* distances, uint8_t count)
```

Reads all configured sensors simultaneously.

**Parameters:**
- `distances` - Array to store distance measurements in centimeters
- `count` - Size of distances array (must be ≥ sensor count)

**Returns:** `MultiSonicError` status code
- `MULTISONIC_SUCCESS` - All sensors read successfully
- `MULTISONIC_TIMEOUT` - One or more sensors timed out

**Example:**
```cpp
float distances[3];
MultiSonicError result = multiSonic.readSensors(distances, 3);

for (int i = 0; i < 3; i++) {
    if (distances[i] != INVALID_DISTANCE) {
        Serial.print("Sensor "); Serial.print(i);
        Serial.print(": "); Serial.println(distances[i]);
    }
}
```

### readSensorsFiltered()

```cpp
MultiSonicError readSensorsFiltered(float* distances, uint8_t count)
```

Reads sensors with filtering applied (if enabled).

**Parameters:**
- `distances` - Array to store filtered distance measurements
- `count` - Size of distances array

**Returns:** `MultiSonicError` status code

**Example:**
```cpp
float filteredDistances[3];
MultiSonicError result = multiSonic.readSensorsFiltered(filteredDistances, 3);
```

**Notes:**
- If filtering is disabled, behaves identically to `readSensors()`
- Applies moving average and outlier detection
- Provides more stable readings at cost of slight response delay

### getDetailedResults()

```cpp
MultiSonicError getDetailedResults(MeasurementResult* results, uint8_t count)
```

Retrieves comprehensive measurement data for all sensors.

**Parameters:**
- `results` - Array of `MeasurementResult` structures
- `count` - Size of results array

**Returns:** `MultiSonicError` status code

**Example:**
```cpp
MeasurementResult results[3];
multiSonic.getDetailedResults(results, 3);

for (int i = 0; i < 3; i++) {
    Serial.print("Sensor "); Serial.print(i);
    Serial.print(": Distance="); Serial.print(results[i].distanceCm);
    Serial.print(", Duration="); Serial.print(results[i].durationUs);
    Serial.print(", Valid="); Serial.println(results[i].valid);
}
```

## Configuration Methods

### setTimeout()

```cpp
void setTimeout(uint32_t timeoutUs)
```

Sets the measurement timeout in microseconds.

**Parameters:**
- `timeoutUs` - Timeout value in microseconds (1000-60000)

**Example:**
```cpp
// Set timeout for 3-meter range: 3m × 6000μs/m = 18000μs
multiSonic.setTimeout(18000);
```

**Timeout Calculation:**
```
Timeout (μs) = Maximum_Distance (m) × 6000
```

### setTemperature()

```cpp
void setTemperature(float tempC)
```

Sets current temperature for speed of sound compensation.

**Parameters:**
- `tempC` - Temperature in Celsius

**Example:**
```cpp
multiSonic.setTemperature(22.5); // 22.5°C room temperature
```

**Notes:**
- Automatically adjusts speed of sound calculation
- Improves accuracy by ~0.17% per degree Celsius
- Default temperature: 20°C

### getTimeout()

```cpp
uint32_t getTimeout() const
```

Gets current timeout setting.

**Returns:** Current timeout in microseconds

### getTemperature()

```cpp
float getTemperature() const
```

Gets current temperature setting.

**Returns:** Current temperature in Celsius

## Advanced Features

### enableFiltering()

```cpp
MultiSonicError enableFiltering(bool enable, uint8_t filterSize = DEFAULT_FILTER_SIZE)
```

Enables or disables measurement filtering.

**Parameters:**
- `enable` - True to enable filtering, false to disable
- `filterSize` - Size of moving average filter (2-10, default: 5)

**Returns:** `MultiSonicError` status code

**Example:**
```cpp
// Enable 7-sample moving average filter
MultiSonicError result = multiSonic.enableFiltering(true, 7);
```

**Filter Characteristics:**
- **Size 2-3:** Fast response, minimal smoothing
- **Size 5:** Balanced performance (default)
- **Size 8-10:** Maximum smoothing, slower response

### calibrateSensors()

```cpp
MultiSonicError calibrateSensors(float knownDistanceCm, uint8_t samples = 10)
```

Calibrates all sensors using a known distance target.

**Parameters:**
- `knownDistanceCm` - Actual distance to calibration target
- `samples` - Number of measurements to average (default: 10)

**Returns:** `MultiSonicError` status code

**Example:**
```cpp
// Calibrate with 30cm target, using 15 samples
MultiSonicError result = multiSonic.calibrateSensors(30.0, 15);
if (result == MULTISONIC_SUCCESS) {
    Serial.println("Calibration successful!");
} else {
    Serial.println("Calibration failed!");
}
```

**Calibration Process:**
1. Place target at exact known distance from all sensors
2. Library takes multiple measurements
3. Calculates average error for each sensor
4. Stores correction offsets
5. Applies offsets to future measurements

## Diagnostic Methods

### enableDebug()

```cpp
void enableDebug(bool enable)
```

Enables or disables debug output to Serial.

**Parameters:**
- `enable` - True to enable debug output, false to disable

**Example:**
```cpp
multiSonic.enableDebug(true); // Enable debug output
```

### printDiagnostics()

```cpp
void printDiagnostics() const
```

Prints comprehensive diagnostic information to Serial.

**Example:**
```cpp
multiSonic.printDiagnostics();
```

**Sample Output:**
```
=== MultiSonic Diagnostics ===
Sensor Count: 3
Trigger Pin: 7
Timeout: 18000 μs
Temperature: 22.0°C
Sound Speed: 343.7 m/s
Filtering: Enabled
Filter Size: 5
Sensor Configuration:
  Sensor 0: Pin 8, Offset 0.50 cm, Enabled
  Sensor 1: Pin 6, Offset -0.20 cm, Enabled
  Sensor 2: Pin 4, Offset 0.10 cm, Enabled
Last Error: Success
=============================
```

### getLastError()

```cpp
uint8_t getLastError() const
```

Gets the last error code.

**Returns:** Last `MultiSonicError` code

### getErrorString()

```cpp
const char* getErrorString(uint8_t errorCode) const
```

Converts error code to human-readable string.

**Parameters:**
- `errorCode` - Error code to convert

**Returns:** Pointer to error description string

**Example:**
```cpp
uint8_t error = multiSonic.getLastError();
Serial.print("Last error: ");
Serial.println(multiSonic.getErrorString(error));
```

### getSensorCount()

```cpp
uint8_t getSensorCount() const
```

Gets the number of configured sensors.

**Returns:** Number of active sensors

### isValidSensor()

```cpp
bool isValidSensor(uint8_t index) const
```

Checks if a sensor index is valid and enabled.

**Parameters:**
- `index` - Sensor index to check

**Returns:** True if sensor is valid and enabled

## Data Structures

### SensorConfig

```cpp
struct SensorConfig {
    uint8_t echoPin;        // Digital pin for echo signal
    float offsetCm;         // Calibration offset in centimeters
    bool enabled;           // Whether sensor is active
};
```

### MeasurementResult

```cpp
struct MeasurementResult {
    float distanceCm;       // Measured distance in centimeters
    uint32_t durationUs;    // Raw echo duration in microseconds
    bool valid;             // Whether measurement is valid
    uint8_t errorCode;      // Specific error code if invalid
};
```

## Constants and Enums

### Error Codes

```cpp
enum MultiSonicError {
    MULTISONIC_SUCCESS = 0,           // Operation successful
    MULTISONIC_TIMEOUT = 1,           // Measurement timeout
    MULTISONIC_INVALID_SENSOR = 2,    // Invalid sensor configuration
    MULTISONIC_CALIBRATION_ERROR = 3, // Calibration failed
    MULTISONIC_MEMORY_ERROR = 4,      // Memory allocation failed
    MULTISONIC_NOT_INITIALIZED = 5    // Library not initialized
};
```

### Configuration Constants

```cpp
#define MAX_SENSORS 8                    // Maximum supported sensors
#define DEFAULT_TIMEOUT_US 30000         // Default timeout (5m range)
#define MIN_DISTANCE_CM 2                // Minimum measurable distance
#define MAX_DISTANCE_CM 400              // Maximum measurable distance
#define INVALID_DISTANCE -1.0            // Invalid measurement value
#define DEFAULT_FILTER_SIZE 5            // Default filter size
```

## Usage Examples

### Basic Setup

```cpp
#include <MultiSonic.h>

const uint8_t TRIGGER_PIN = 7;
const uint8_t ECHO_PINS[] = {8, 6, 4};
const uint8_t NUM_SENSORS = 3;

MultiSonic multiSonic(TRIGGER_PIN, NUM_SENSORS);
float distances[NUM_SENSORS];

void setup() {
    Serial.begin(9600);
    
    MultiSonicError result = multiSonic.begin(ECHO_PINS, NUM_SENSORS);
    if (result != MULTISONIC_SUCCESS) {
        Serial.println("Initialization failed!");
        while (1);
    }
}

void loop() {
    MultiSonicError result = multiSonic.readSensors(distances, NUM_SENSORS);
    
    for (int i = 0; i < NUM_SENSORS; i++) {
        Serial.print("S"); Serial.print(i); Serial.print(": ");
        Serial.println(distances[i]);
    }
    
    delay(100);
}
```

### Advanced Configuration

```cpp
void setupAdvanced() {
    // Enable filtering
    multiSonic.enableFiltering(true, 5);
    
    // Set temperature compensation
    multiSonic.setTemperature(22.0);
    
    // Optimize timeout for 2m range
    multiSonic.setTimeout(12000);
    
    // Enable debug output
    multiSonic.enableDebug(true);
    
    // Perform calibration
    Serial.println("Place 30cm target and press key...");
    while (!Serial.available()) delay(100);
    
    MultiSonicError result = multiSonic.calibrateSensors(30.0, 10);
    if (result == MULTISONIC_SUCCESS) {
        Serial.println("Calibration complete!");
    }
}
```

### Error Handling

```cpp
void robustMeasurement() {
    float distances[NUM_SENSORS];
    MeasurementResult results[NUM_SENSORS];
    
    MultiSonicError result = multiSonic.readSensors(distances, NUM_SENSORS);
    multiSonic.getDetailedResults(results, NUM_SENSORS);
    
    switch (result) {
        case MULTISONIC_SUCCESS:
            // All sensors successful
            processValidData(distances);
            break;
            
        case MULTISONIC_TIMEOUT:
            // Some sensors timed out
            for (int i = 0; i < NUM_SENSORS; i++) {
                if (results[i].valid) {
                    // Use valid measurements
                    processPartialData(i, distances[i]);
                } else {
                    // Handle failed sensor
                    handleSensorFailure(i);
                }
            }
            break;
            
        default:
            // System error
            Serial.print("System error: ");
            Serial.println(multiSonic.getErrorString(result));
            break;
    }
}
```

This API reference provides complete documentation for all MultiSonic library functions and features. For practical implementation examples, see the included example sketches.