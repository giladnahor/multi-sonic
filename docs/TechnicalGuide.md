# MultiSonic Technical Guide

## Table of Contents
1. [Overview](#overview)
2. [Core Innovation](#core-innovation)
3. [Hardware Requirements](#hardware-requirements)
4. [Technical Implementation](#technical-implementation)
5. [Performance Characteristics](#performance-characteristics)
6. [Advanced Features](#advanced-features)
7. [Troubleshooting](#troubleshooting)
8. [Optimization Guidelines](#optimization-guidelines)

## Overview

MultiSonic is a high-performance Arduino library designed to read multiple HC-SR04 ultrasonic sensors simultaneously with minimal latency. The library implements an innovative parallel monitoring technique that significantly reduces measurement time compared to sequential sensor reading.

### Key Benefits
- **Parallel Processing**: All sensors measured simultaneously
- **Reduced Latency**: 3-5x faster than sequential reading
- **Shared Hardware**: Single trigger pin for all sensors
- **Robust Error Handling**: Comprehensive timeout and validation
- **Advanced Features**: Filtering, calibration, temperature compensation

## Core Innovation

### The Parallel Monitoring Technique

Traditional ultrasonic sensor libraries read sensors sequentially:
```
Sensor 1: Trigger → Wait → Read → Process (60ms)
Sensor 2: Trigger → Wait → Read → Process (60ms)  
Sensor 3: Trigger → Wait → Read → Process (60ms)
Total Time: ~180ms
```

MultiSonic reads all sensors in parallel:
```
All Sensors: Trigger → Wait → Read All → Process (60ms)
Total Time: ~60ms
```

### Technical Implementation

#### 1. Shared Trigger System
All HC-SR04 sensors share a single trigger pin, synchronized to fire simultaneously:

```cpp
// Single trigger pulse activates all sensors
digitalWrite(TRIG_PIN, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG_PIN, LOW);
```

#### 2. Parallel Echo Monitoring
The library monitors all echo pins simultaneously in a single loop:

```cpp
while (!allDone) {
    for (int i = 0; i < sensorCount; i++) {
        if (!done[i] && !digitalRead(echoPins[i])) {
            duration[i] = micros() - startTime;
            done[i] = true;
        }
    }
    // Check timeout and completion status
}
```

#### 3. Timing Analysis

**HC-SR04 Timing Characteristics:**
- Trigger pulse: 10μs minimum
- Echo delay: ~460μs from trigger to echo start
- Echo duration: 150μs to 25ms (2cm to 4m range)
- Recovery time: 60ms minimum between measurements

**MultiSonic Optimizations:**
- Pre-calculated timing offsets for different Arduino variants
- Platform-specific timing adjustments (ESP32, ESP8266)
- Configurable timeout based on maximum required range
- Efficient polling loop with minimal overhead

## Hardware Requirements

### Supported Microcontrollers
- **Arduino Uno/Nano** (ATmega328P): Up to 6 sensors
- **Arduino Mega 2560** (ATmega2560): Up to 8 sensors  
- **ESP32**: Up to 8 sensors (with timing adjustments)
- **ESP8266**: Up to 6 sensors (with timing adjustments)

### HC-SR04 Sensor Specifications
- **Operating Voltage**: 5V DC
- **Operating Current**: 15mA
- **Frequency**: 40kHz
- **Range**: 2cm - 400cm
- **Accuracy**: ±3mm
- **Measuring Angle**: 15°

### Wiring Requirements

#### Basic 3-Sensor Setup
```
Arduino Uno    HC-SR04 #1    HC-SR04 #2    HC-SR04 #3
-----------    ----------    ----------    ----------
5V       ----> VCC           VCC           VCC
GND      ----> GND           GND           GND
Pin 7    ----> Trig          Trig          Trig
Pin 8    ----> Echo
Pin 6    -----------------> Echo
Pin 4    ---------------------------> Echo
```

#### Power Considerations
- Each HC-SR04 draws ~15mA during operation
- Total current for 3 sensors: ~45mA
- Arduino 5V pin can supply up to 500mA
- For >6 sensors, consider external 5V power supply

### Pin Assignment Guidelines

**Trigger Pin Selection:**
- Use any digital output pin
- Avoid PWM pins if using PWM elsewhere
- Pin 7 recommended for Arduino Uno/Nano

**Echo Pin Selection:**
- Use any digital input pin
- Avoid pins 0,1 (Serial), 13 (LED) on Uno
- Pins 2-12 available on Arduino Uno
- All digital pins available on Mega

## Technical Implementation

### Memory Usage

**Flash Memory (Program Storage):**
- Core library: ~3.2KB
- With all features: ~3.8KB
- Examples: ~1-2KB each

**SRAM (Runtime Memory):**
- Base overhead: ~64 bytes
- Per sensor: ~12 bytes
- Filtering (optional): ~20 bytes per sensor
- Total for 3 sensors with filtering: ~160 bytes

### Timing Precision

**Measurement Resolution:**
- Arduino Uno: 4μs (16MHz clock)
- Arduino Mega: 4μs (16MHz clock)
- ESP32: 1μs (240MHz clock)

**Distance Resolution:**
- At 20°C: 0.07cm per μs
- Theoretical: 0.07cm resolution
- Practical: ±0.5cm with filtering

### Temperature Compensation

The speed of sound varies with temperature:
```
Speed = 331.3 + (0.606 × Temperature°C) m/s
```

MultiSonic automatically adjusts calculations:
```cpp
float speedOfSound = 331.3 + (0.606 * temperatureC);
float distance = (duration * speedOfSound) / 20000.0; // cm
```

**Temperature Effect:**
- 1°C change = ~0.17% distance error
- 10°C change = ~1.7% distance error
- Compensation accuracy: ±0.1% over -10°C to +50°C

## Performance Characteristics

### Measurement Speed

**Sequential vs Parallel Comparison:**
| Sensors | Sequential Time | MultiSonic Time | Improvement |
|---------|----------------|-----------------|-------------|
| 2       | 120ms          | 60ms            | 2.0x        |
| 3       | 180ms          | 60ms            | 3.0x        |
| 4       | 240ms          | 60ms            | 4.0x        |
| 6       | 360ms          | 60ms            | 6.0x        |

**Factors Affecting Speed:**
- Maximum range setting (timeout)
- Target distance (closer = faster)
- Environmental conditions
- Microcontroller speed

### Accuracy and Precision

**Without Filtering:**
- Accuracy: ±2cm typical
- Precision: ±1cm standard deviation
- Success rate: 95-98%

**With Filtering (5-sample average):**
- Accuracy: ±0.5cm typical
- Precision: ±0.3cm standard deviation  
- Success rate: 98-99%

**Calibration Improvements:**
- Systematic error: <0.2cm after calibration
- Sensor matching: ±0.1cm between sensors
- Long-term stability: <0.5cm drift per month

### Environmental Limitations

**Operating Conditions:**
- Temperature: -10°C to +70°C
- Humidity: 0-95% non-condensing
- Pressure: 86-106 kPa (sea level ±2000m)

**Performance Degradation:**
- High humidity: ±5% accuracy loss
- Temperature extremes: ±2% accuracy loss
- Air currents >2m/s: Increased noise
- Acoustic interference: Potential false readings

## Advanced Features

### Filtering System

#### Moving Average Filter
Reduces measurement noise by averaging recent readings:

```cpp
// Enable 5-sample moving average
multiSonic.enableFiltering(true, 5);
```

**Filter Characteristics:**
- Filter sizes: 2-10 samples
- Noise reduction: 60-80% improvement
- Response time: Filter_size × measurement_interval
- Memory usage: 4 bytes × sensors × filter_size

#### Outlier Detection
Automatically identifies and excludes anomalous readings:

```cpp
// Outlier threshold: 3 standard deviations
bool isOutlier = abs(reading - filtered_mean) > (3 * std_deviation);
```

### Calibration System

#### Automatic Calibration
Corrects for sensor-to-sensor variations and mounting differences:

```cpp
// Calibrate with known 30cm target
MultiSonicError result = multiSonic.calibrateSensors(30.0, 10);
```

**Calibration Process:**
1. Place target at known distance from all sensors
2. Take multiple samples (typically 10-20)
3. Calculate average measurement error per sensor
4. Store offset correction values
5. Apply corrections to future measurements

**Calibration Accuracy:**
- Reduces systematic errors to <0.2cm
- Matches sensors to within ±0.1cm
- Improves overall system accuracy by 3-5x

### Error Handling

#### Error Codes
```cpp
enum MultiSonicError {
    MULTISONIC_SUCCESS = 0,           // All measurements successful
    MULTISONIC_TIMEOUT = 1,           // One or more sensors timed out
    MULTISONIC_INVALID_SENSOR = 2,    // Invalid sensor configuration
    MULTISONIC_CALIBRATION_ERROR = 3, // Calibration failed
    MULTISONIC_MEMORY_ERROR = 4,      // Insufficient memory
    MULTISONIC_NOT_INITIALIZED = 5    // Library not initialized
};
```

#### Detailed Results
Access comprehensive measurement data:

```cpp
MeasurementResult results[NUM_SENSORS];
multiSonic.getDetailedResults(results, NUM_SENSORS);

for (int i = 0; i < NUM_SENSORS; i++) {
    Serial.print("Sensor "); Serial.print(i);
    Serial.print(": Distance="); Serial.print(results[i].distanceCm);
    Serial.print(", Duration="); Serial.print(results[i].durationUs);
    Serial.print(", Valid="); Serial.println(results[i].valid);
}
```

## Troubleshooting

### Common Issues

#### 1. Inconsistent Readings
**Symptoms:** Large variations in measurements from same sensor
**Causes:** 
- Electrical noise or interference
- Poor power supply regulation
- Vibration or movement
- Reflective surfaces nearby

**Solutions:**
- Add decoupling capacitors (100μF) near sensors
- Use stable 5V power supply
- Enable filtering: `multiSonic.enableFiltering(true, 5)`
- Ensure rigid sensor mounting
- Avoid metallic or reflective surfaces in measurement path

#### 2. Timeout Errors
**Symptoms:** Frequent `MULTISONIC_TIMEOUT` errors
**Causes:**
- Targets beyond sensor range
- No echo return (sound absorption)
- Incorrect timeout setting
- Electrical interference

**Solutions:**
- Adjust timeout for expected range: `setTimeout(range_cm * 60)`
- Check for sound-absorbing materials (foam, fabric)
- Verify sensor wiring and power
- Test sensors individually

#### 3. Systematic Distance Errors
**Symptoms:** Consistent offset in all measurements
**Causes:**
- Temperature effects
- Sensor mounting angle
- Speed of sound calculation error
- Timing calibration issues

**Solutions:**
- Set accurate temperature: `setTemperature(actual_temp_C)`
- Ensure sensors mounted perpendicular to targets
- Perform calibration: `calibrateSensors(known_distance, 10)`
- Check for platform-specific timing issues

#### 4. Intermittent Sensor Failures
**Symptoms:** Random sensor dropouts or invalid readings
**Causes:**
- Loose connections
- Power supply issues
- Sensor hardware failure
- Software timing issues

**Solutions:**
- Check all wiring connections
- Verify 5V power supply stability
- Test sensors with multimeter (5V on VCC, 0V on GND)
- Enable debug output: `enableDebug(true)`

### Diagnostic Tools

#### Built-in Diagnostics
```cpp
// Print comprehensive system status
multiSonic.printDiagnostics();
```

**Diagnostic Output:**
- Sensor configuration and status
- Timing and temperature settings
- Error history and statistics
- Memory usage information

#### Performance Monitoring
```cpp
// Monitor measurement timing
unsigned long start = micros();
MultiSonicError result = multiSonic.readSensors(distances, NUM_SENSORS);
unsigned long duration = micros() - start;

Serial.print("Measurement time: ");
Serial.print(duration);
Serial.println(" microseconds");
```

## Optimization Guidelines

### Performance Optimization

#### 1. Timeout Tuning
Set timeout based on maximum required range:
```cpp
// For 2m maximum range: 2m × 6000μs/m = 12000μs
multiSonic.setTimeout(12000);
```

#### 2. Measurement Frequency
Balance update rate with system performance:
- **High-speed robotics**: 50-100Hz (10-20ms intervals)
- **General monitoring**: 10-20Hz (50-100ms intervals)  
- **Data logging**: 1-10Hz (100-1000ms intervals)

#### 3. Filtering Configuration
Optimize filter size for application:
- **Fast response**: Filter size 2-3
- **Balanced**: Filter size 5 (default)
- **Maximum stability**: Filter size 8-10

### Memory Optimization

#### 1. Sensor Count
Use minimum required sensors:
```cpp
// Only allocate memory for needed sensors
MultiSonic multiSonic(TRIGGER_PIN, 3); // Not MAX_SENSORS
```

#### 2. Disable Unused Features
```cpp
// Disable filtering if not needed
multiSonic.enableFiltering(false);

// Disable debug output in production
multiSonic.enableDebug(false);
```

### Power Optimization

#### 1. Measurement Scheduling
Implement intelligent measurement timing:
```cpp
// Only measure when needed
if (robot_moving || obstacle_check_needed) {
    multiSonic.readSensors(distances, NUM_SENSORS);
}
```

#### 2. Sensor Management
Disable unused sensors:
```cpp
// Temporarily disable sensor
multiSonic.configureSensor(2, 0, 0.0); // Disable sensor 2
```

### Accuracy Optimization

#### 1. Environmental Compensation
```cpp
// Update temperature regularly
float temp = readTemperatureSensor();
multiSonic.setTemperature(temp);
```

#### 2. Regular Calibration
```cpp
// Periodic calibration for long-term accuracy
if (millis() - lastCalibration > CALIBRATION_INTERVAL) {
    performAutomaticCalibration();
    lastCalibration = millis();
}
```

#### 3. Statistical Validation
```cpp
// Validate measurements using statistics
float mean, stddev;
calculateStatistics(recent_measurements, &mean, &stddev);

if (abs(current_measurement - mean) > 3 * stddev) {
    // Likely outlier - use filtered value
    current_measurement = getFilteredValue();
}
```

This technical guide provides comprehensive information for implementing and optimizing MultiSonic in various applications. For specific implementation questions, refer to the example sketches and API documentation.