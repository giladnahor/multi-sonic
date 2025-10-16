# HC-SR04 Ultrasonic Sensor Specifications

## Overview
The HC-SR04 is a popular ultrasonic distance sensor that provides 2cm to 400cm non-contact measurement with 3mm accuracy. It uses ultrasonic sonar to determine distance to an object.

## Technical Specifications

### Electrical Characteristics
| Parameter | Min | Typical | Max | Unit |
|-----------|-----|---------|-----|------|
| Operating Voltage | 4.5 | 5.0 | 5.5 | V |
| Operating Current | - | 15 | 20 | mA |
| Standby Current | - | 2 | 5 | mA |
| Logic Level | 3.3 | 5.0 | 5.0 | V |

### Performance Specifications
| Parameter | Value | Unit |
|-----------|-------|------|
| Measuring Range | 2 - 400 | cm |
| Resolution | 0.3 | cm |
| Accuracy | ±3 | mm |
| Measuring Angle | 15 | degrees |
| Ultrasonic Frequency | 40 | kHz |

### Timing Characteristics
| Parameter | Min | Typical | Max | Unit |
|-----------|-----|---------|-----|------|
| Trigger Input Pulse | 10 | - | - | μs |
| Echo Output Pulse | 150 | - | 25000 | μs |
| Measurement Cycle | 60 | - | - | ms |
| Trigger to Echo Delay | 460 | - | - | μs |

## Pin Configuration

```
    +-------+
    | HC-SR04|
    |        |
VCC |●      ●| GND
Trig|●      ●| Echo
    +-------+
```

### Pin Descriptions
- **VCC**: 5V power supply
- **GND**: Ground
- **Trig**: Trigger input (5V TTL pulse)
- **Echo**: Echo output (5V TTL pulse)

## Operating Principle

### Measurement Sequence
1. **Trigger**: Send 10μs HIGH pulse to Trig pin
2. **Ultrasonic Burst**: Sensor transmits 8 x 40kHz ultrasonic pulses
3. **Echo Wait**: Sensor waits for echo return
4. **Echo Pulse**: Echo pin goes HIGH when echo received
5. **Distance Calculation**: Pulse width proportional to distance

### Distance Formula
```
Distance (cm) = (Echo Pulse Width (μs) × Sound Speed (cm/μs)) / 2
Distance (cm) = Echo Pulse Width (μs) × 0.017
```

At 20°C, sound speed ≈ 343 m/s = 0.0343 cm/μs
Round trip factor: 0.0343 / 2 = 0.01715 ≈ 0.017

## Environmental Factors

### Temperature Effect
Sound speed varies with temperature:
```
Sound Speed (m/s) = 331.3 + (0.606 × Temperature°C)
```

| Temperature | Sound Speed | Distance Factor |
|-------------|-------------|-----------------|
| 0°C | 331.3 m/s | 0.0166 cm/μs |
| 20°C | 343.4 m/s | 0.0172 cm/μs |
| 40°C | 355.5 m/s | 0.0178 cm/μs |

### Humidity Effect
- Minimal effect on sound speed (< 0.1% variation)
- Can affect sensor sensitivity in extreme conditions

### Pressure Effect
- Negligible at normal atmospheric pressures
- Significant only at high altitudes (> 3000m)

## Physical Characteristics

### Dimensions
- Length: 45mm
- Width: 20mm  
- Height: 15mm
- Weight: ~8g

### Mounting
- M3 mounting holes (3mm diameter)
- Hole spacing: 24mm × 12mm
- Recommended mounting: Rigid, vibration-free

## Performance Limitations

### Target Material Effects
| Material | Reflection Quality | Notes |
|----------|-------------------|-------|
| Hard, flat surfaces | Excellent | Wood, metal, plastic |
| Soft materials | Poor | Foam, fabric, carpet |
| Angled surfaces | Variable | Depends on angle |
| Curved surfaces | Variable | May cause scattering |

### Environmental Limitations
- **Maximum Range**: Limited by ultrasonic attenuation
- **Minimum Range**: 2cm due to sensor recovery time
- **Beam Width**: 15° cone, objects outside cone not detected
- **Multiple Targets**: Returns closest target only

## Interference Considerations

### Acoustic Interference
- Other ultrasonic sensors operating simultaneously
- Ultrasonic cleaners, welders, or pest deterrents
- High-frequency motor noise

### Electrical Interference
- Switching power supplies
- Motor drives and PWM controllers
- Radio transmitters

### Mitigation Strategies
- Spatial separation of sensors (> 30cm)
- Time-division multiplexing for multiple sensors
- Proper grounding and power supply filtering
- Shielded cables for long runs

## MultiSonic Optimizations

### Shared Trigger Benefits
- Eliminates acoustic interference between sensors
- Reduces measurement time by 3-6x
- Simplifies wiring (single trigger pin)

### Parallel Echo Monitoring
- All sensors measured simultaneously
- Efficient polling loop minimizes timing overhead
- Configurable timeout prevents blocking

### Temperature Compensation
- Automatic sound speed adjustment
- Improved accuracy across temperature range
- Real-time compensation capability

## Recommended Usage Guidelines

### Power Supply
- Use stable 5V supply (±0.25V tolerance)
- Add 100μF capacitor near each sensor
- For >3 sensors, use external 5V supply

### Wiring
- Keep wires short (< 30cm recommended)
- Use twisted pair for long runs
- Separate power and signal wires
- Proper grounding essential

### Mounting
- Mount perpendicular to target surface
- Avoid vibration and movement
- Ensure clear acoustic path
- Consider beam width in placement

### Software
- Use appropriate timeout for range
- Implement filtering for noisy environments
- Handle timeout conditions gracefully
- Consider temperature compensation

## Troubleshooting Common Issues

### No Echo Response
- Check power supply voltage
- Verify wiring connections
- Ensure target within range and beam
- Check for acoustic obstructions

### Inconsistent Readings
- Add power supply filtering
- Check for vibration or movement
- Implement software filtering
- Verify stable mounting

### Short Range Only
- Check for acoustic interference
- Verify sensor not damaged
- Ensure proper trigger timing
- Check target reflectivity

### Electrical Noise
- Add decoupling capacitors
- Use shielded cables
- Separate from switching circuits
- Improve grounding

## Variants and Alternatives

### HC-SR04 Variants
- **JSN-SR04T**: Waterproof version with separate transducer
- **US-015**: Smaller form factor, same specifications
- **HC-SR04+**: Improved version with better accuracy

### 3.3V Compatible Sensors
- **JSN-SR04T-3.3V**: Direct 3.3V operation for ESP32/ESP8266
- **MaxBotix MB1000**: Higher accuracy, analog output
- **VL53L0X**: Laser-based ToF sensor (different technology)

## References and Resources

### Datasheets
- HC-SR04 Official Datasheet
- Application Notes for Ultrasonic Sensors
- Arduino Sensor Integration Guide

### Related Standards
- IEC 60947-5-2: Proximity sensors
- IEEE 802.11: Wireless interference considerations
- FCC Part 15: Unintentional radiator compliance

### MultiSonic Integration
For optimal performance with MultiSonic library:
1. Follow recommended wiring practices
2. Use appropriate timeout settings
3. Enable temperature compensation
4. Implement filtering for stable readings
5. Regular calibration for best accuracy

This specification document provides comprehensive information for integrating HC-SR04 sensors with the MultiSonic library for optimal performance and reliability.