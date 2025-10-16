# MultiSonic Troubleshooting Guide

## Table of Contents
1. [Common Issues](#common-issues)
2. [Installation Problems](#installation-problems)
3. [Hardware Issues](#hardware-issues)
4. [Software Issues](#software-issues)
5. [Performance Problems](#performance-problems)
6. [Diagnostic Tools](#diagnostic-tools)
7. [FAQ](#faq)

## Common Issues

### 1. Inconsistent or Noisy Readings

**Symptoms:**
- Large variations in measurements from the same sensor
- Readings jumping between values
- Unrealistic distance changes

**Possible Causes:**
- Electrical noise or interference
- Poor power supply regulation
- Vibration or sensor movement
- Reflective surfaces in measurement path
- Temperature fluctuations

**Solutions:**
```cpp
// Enable filtering to reduce noise
multiSonic.enableFiltering(true, 5);

// Use filtered readings
multiSonic.readSensorsFiltered(distances, NUM_SENSORS);
```

**Hardware Solutions:**
- Add 100μF capacitor between VCC and GND near each sensor
- Use stable 5V power supply (not USB power for >3 sensors)
- Secure sensors to prevent vibration
- Avoid metallic or highly reflective surfaces in sensor path
- Shield sensor cables from motor wires and switching circuits

### 2. Frequent Timeout Errors

**Symptoms:**
- `MULTISONIC_TIMEOUT` errors
- Sensors returning `INVALID_DISTANCE` (-1.0)
- Inconsistent sensor failures

**Possible Causes:**
- Targets beyond sensor range
- Sound-absorbing materials (foam, fabric, carpet)
- Incorrect timeout setting
- Sensor hardware failure
- Electrical interference

**Diagnostic Steps:**
```cpp
// Check individual sensor status
MeasurementResult results[NUM_SENSORS];
multiSonic.getDetailedResults(results, NUM_SENSORS);

for (int i = 0; i < NUM_SENSORS; i++) {
    if (!results[i].valid) {
        Serial.print("Sensor "); Serial.print(i);
        Serial.print(" failed: ");
        Serial.println(multiSonic.getErrorString(results[i].errorCode));
    }
}
```

**Solutions:**
- Adjust timeout for expected range: `setTimeout(max_range_cm * 60)`
- Test with hard, flat targets (cardboard, wood)
- Check sensor wiring and connections
- Test sensors individually with basic Arduino sketch
- Increase timeout temporarily to isolate issue

### 3. Systematic Distance Errors

**Symptoms:**
- All measurements consistently offset by same amount
- Readings proportionally incorrect (e.g., 10% too high)
- Temperature-dependent errors

**Possible Causes:**
- Incorrect temperature setting
- Sensor mounting angle
- Speed of sound calculation error
- Systematic timing errors

**Solutions:**
```cpp
// Set accurate temperature
float actualTemp = 22.5; // Measure with thermometer
multiSonic.setTemperature(actualTemp);

// Perform calibration
multiSonic.calibrateSensors(30.0, 10); // 30cm known target
```

**Verification:**
- Measure actual room temperature with thermometer
- Ensure sensors mounted perpendicular to target
- Use ruler to verify calibration target distance
- Check for platform-specific timing issues

### 4. Intermittent Sensor Failures

**Symptoms:**
- Random sensor dropouts
- Sensors working sometimes, failing other times
- Different sensors failing on different runs

**Diagnostic Steps:**
```cpp
// Enable debug output
multiSonic.enableDebug(true);

// Monitor sensor performance
unsigned long successCount[NUM_SENSORS] = {0};
unsigned long totalCount = 0;

void loop() {
    multiSonic.readSensors(distances, NUM_SENSORS);
    totalCount++;
    
    for (int i = 0; i < NUM_SENSORS; i++) {
        if (distances[i] != INVALID_DISTANCE) {
            successCount[i]++;
        }
    }
    
    // Print success rates every 100 measurements
    if (totalCount % 100 == 0) {
        for (int i = 0; i < NUM_SENSORS; i++) {
            Serial.print("Sensor "); Serial.print(i);
            Serial.print(" success rate: ");
            Serial.print((float)successCount[i] / totalCount * 100.0);
            Serial.println("%");
        }
    }
}
```

**Common Causes:**
- Loose wiring connections
- Intermittent power supply issues
- Sensor hardware degradation
- Software timing race conditions

## Installation Problems

### Arduino IDE Library Manager Issues

**Problem:** Library not found in Library Manager
**Solution:**
1. Update Arduino IDE to latest version
2. Refresh library list: Tools → Manage Libraries → Refresh
3. Search for "MultiSonic" (exact spelling)
4. If still not found, use manual installation

**Problem:** Compilation errors after installation
**Solution:**
```cpp
// Ensure correct include
#include <MultiSonic.h>  // Correct
#include "MultiSonic.h"  // May cause issues in some setups
```

### Manual Installation Issues

**Problem:** Library not recognized after manual installation
**Solution:**
1. Verify library location:
   - Windows: `Documents\Arduino\libraries\MultiSonic\`
   - macOS: `~/Documents/Arduino/libraries/MultiSonic/`
   - Linux: `~/Arduino/libraries/MultiSonic/`

2. Check folder structure:
```
MultiSonic/
├── src/
│   ├── MultiSonic.h
│   ├── MultiSonic.cpp
│   └── MultiSonicConfig.h
├── examples/
├── library.properties
└── keywords.txt
```

3. Restart Arduino IDE completely

### Platform-Specific Issues

**ESP32/ESP8266:**
```cpp
// May need timing adjustments
#ifdef ESP32
    // ESP32 runs faster, may need delays
    delayMicroseconds(1);
#endif
```

**Arduino Mega:**
- Ensure sufficient power for multiple sensors
- Some pins may have different characteristics

## Hardware Issues

### Power Supply Problems

**Symptoms:**
- Sensors work individually but fail together
- Inconsistent readings under load
- System resets during measurement

**Solutions:**
- Use external 5V power supply for >3 sensors
- Add bulk capacitance (1000μF) to power supply
- Check voltage at sensor VCC pins (should be 4.5-5.5V)
- Separate power and signal grounds if needed

### Wiring Issues

**Common Mistakes:**
```cpp
// Wrong pin assignments
const uint8_t ECHO_PINS[] = {8, 6, 4};
multiSonic.begin(ECHO_PINS, 3);

// Check actual wiring matches code
```

**Verification Checklist:**
- [ ] All VCC pins connected to 5V
- [ ] All GND pins connected to ground
- [ ] All Trig pins connected to same Arduino pin
- [ ] Each Echo pin connected to unique Arduino pin
- [ ] No loose connections
- [ ] Proper wire gauge for distance (22-26 AWG recommended)

### Sensor Hardware Issues

**Testing Individual Sensors:**
```cpp
// Basic HC-SR04 test sketch
void testSingleSensor(int trigPin, int echoPin) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    
    long duration = pulseIn(echoPin, HIGH, 30000);
    if (duration > 0) {
        float distance = duration * 0.017;
        Serial.print("Distance: "); Serial.println(distance);
    } else {
        Serial.println("Sensor timeout");
    }
}
```

## Software Issues

### Memory Problems

**Symptoms:**
- System crashes or resets
- Erratic behavior
- `MULTISONIC_MEMORY_ERROR`

**Solutions:**
```cpp
// Check available memory
void printFreeMemory() {
    extern int __heap_start, *__brkval;
    int v;
    Serial.print("Free memory: ");
    Serial.println((int) &v - (__brkval == 0 ? (int) &__heap_start : (int) __brkval));
}

// Reduce memory usage
MultiSonic multiSonic(7, 3); // Only allocate for needed sensors
multiSonic.enableFiltering(false); // Disable if not needed
```

### Timing Issues

**Symptoms:**
- Inconsistent measurements on different Arduino boards
- Platform-specific errors

**Platform Adjustments:**
```cpp
// Check MultiSonicConfig.h for platform-specific settings
#ifdef ESP32
    #define PLATFORM_TIMING_ADJUSTMENT -5
#elif defined(ESP8266)
    #define PLATFORM_TIMING_ADJUSTMENT -3
#else
    #define PLATFORM_TIMING_ADJUSTMENT 0
#endif
```

## Performance Problems

### Slow Measurement Speed

**Expected Performance:**
- 3 sensors: ~60ms per measurement cycle
- 6 sensors: ~60ms per measurement cycle
- Update rate: Up to 50Hz possible

**Optimization:**
```cpp
// Optimize timeout for your range
float maxRange = 2.0; // meters
multiSonic.setTimeout(maxRange * 6000); // 12000μs for 2m

// Reduce filter size for faster response
multiSonic.enableFiltering(true, 3); // Smaller filter

// Disable debug output in production
multiSonic.enableDebug(false);
```

### Poor Accuracy

**Target Accuracy:**
- Without filtering: ±2cm typical
- With filtering: ±0.5cm typical
- After calibration: ±0.2cm typical

**Improvement Steps:**
1. Enable filtering: `enableFiltering(true, 5)`
2. Set accurate temperature: `setTemperature(actual_temp)`
3. Calibrate sensors: `calibrateSensors(known_distance, 10)`
4. Ensure stable mounting and environment

## Diagnostic Tools

### Built-in Diagnostics

```cpp
void runDiagnostics() {
    // Print system information
    multiSonic.printDiagnostics();
    
    // Test measurement timing
    unsigned long start = micros();
    MultiSonicError result = multiSonic.readSensors(distances, NUM_SENSORS);
    unsigned long duration = micros() - start;
    
    Serial.print("Measurement time: "); Serial.print(duration); Serial.println("μs");
    Serial.print("Result: "); Serial.println(multiSonic.getErrorString(result));
}
```

### Performance Monitoring

```cpp
void monitorPerformance() {
    static unsigned long measurements = 0;
    static unsigned long errors = 0;
    static unsigned long startTime = millis();
    
    MultiSonicError result = multiSonic.readSensors(distances, NUM_SENSORS);
    measurements++;
    
    if (result != MULTISONIC_SUCCESS) {
        errors++;
    }
    
    // Report every 1000 measurements
    if (measurements % 1000 == 0) {
        float successRate = (float)(measurements - errors) / measurements * 100.0;
        float measurementRate = (float)measurements / (millis() - startTime) * 1000.0;
        
        Serial.print("Success rate: "); Serial.print(successRate); Serial.println("%");
        Serial.print("Measurement rate: "); Serial.print(measurementRate); Serial.println(" Hz");
    }
}
```

## FAQ

### Q: Can I use different HC-SR04 sensor models?
**A:** Yes, MultiSonic works with all standard HC-SR04 compatible sensors (JSN-SR04T, US-015, etc.). Timing characteristics are standardized.

### Q: What's the maximum number of sensors supported?
**A:** Hardware limit is 8 sensors. Practical limit depends on available pins:
- Arduino Uno: 6 sensors (limited by pins)
- Arduino Mega: 8 sensors
- ESP32: 8 sensors

### Q: Can I use 3.3V microcontrollers?
**A:** HC-SR04 requires 5V operation. Use level shifters or 3.3V compatible sensors (JSN-SR04T-3.3V) with ESP32/ESP8266.

### Q: How accurate is the temperature compensation?
**A:** Temperature compensation improves accuracy by ~0.17% per degree Celsius. For ±5°C temperature variation, accuracy improves by ~0.85%.

### Q: Can I mix different sensor ranges or types?
**A:** Yes, but all sensors share the same timeout setting. Set timeout for the longest range sensor needed.

### Q: What causes "ghost" readings or false echoes?
**A:** Common causes:
- Multiple reflections from corners
- Interference between sensors (rare with proper spacing)
- Electrical noise from motors or switching circuits
- Ultrasonic interference from other devices

### Q: How do I choose the right filter size?
**A:** Filter size recommendations:
- Size 2-3: Fast response, minimal smoothing (robotics)
- Size 5: Balanced performance (default, most applications)
- Size 8-10: Maximum smoothing (stationary monitoring)

### Q: Can MultiSonic work with interrupts?
**A:** MultiSonic uses polling, not interrupts. This provides more predictable timing and avoids interrupt conflicts. The polling loop is highly optimized.

### Q: How do I handle sensor failures gracefully?
**A:** Use detailed results to identify failed sensors:
```cpp
MeasurementResult results[NUM_SENSORS];
multiSonic.getDetailedResults(results, NUM_SENSORS);

// Continue operation with working sensors
for (int i = 0; i < NUM_SENSORS; i++) {
    if (results[i].valid) {
        // Use this sensor's data
        processValidReading(i, distances[i]);
    } else {
        // Handle failed sensor
        useBackupStrategy(i);
    }
}
```

For additional support, please visit our [GitHub Issues](https://github.com/giladnahor/multi-sonic/issues) page.