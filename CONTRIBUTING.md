# Contributing to MultiSonic

Thank you for your interest in contributing to MultiSonic! This document provides guidelines and information for contributors.

## Table of Contents
1. [Code of Conduct](#code-of-conduct)
2. [Getting Started](#getting-started)
3. [Development Setup](#development-setup)
4. [Contributing Guidelines](#contributing-guidelines)
5. [Pull Request Process](#pull-request-process)
6. [Coding Standards](#coding-standards)
7. [Testing](#testing)
8. [Documentation](#documentation)

## Code of Conduct

This project and everyone participating in it is governed by our Code of Conduct. By participating, you are expected to uphold this code.

### Our Pledge
- Use welcoming and inclusive language
- Be respectful of differing viewpoints and experiences
- Gracefully accept constructive criticism
- Focus on what is best for the community
- Show empathy towards other community members

## Getting Started

### Ways to Contribute
- **Bug Reports**: Report issues you encounter
- **Feature Requests**: Suggest new features or improvements
- **Code Contributions**: Submit bug fixes or new features
- **Documentation**: Improve or add documentation
- **Examples**: Create new example sketches
- **Testing**: Test on different hardware platforms

### Before You Start
1. Check existing [issues](https://github.com/giladnahor/multi-sonic/issues) and [pull requests](https://github.com/giladnahor/multi-sonic/pulls)
2. For major changes, open an issue first to discuss the approach
3. Fork the repository and create a feature branch

## Development Setup

### Prerequisites
- Arduino IDE 1.8.x or 2.x
- Git
- Hardware for testing (Arduino + HC-SR04 sensors)

### Setup Steps
```bash
# Fork the repository on GitHub, then clone your fork
git clone https://github.com/YOUR_USERNAME/multi-sonic.git
cd multi-sonic

# Add upstream remote
git remote add upstream https://github.com/giladnahor/multi-sonic.git

# Create a development branch
git checkout -b feature/your-feature-name
```

### Project Structure
```
MultiSonic/
├── src/                    # Library source code
│   ├── MultiSonic.h       # Main header file
│   ├── MultiSonic.cpp     # Implementation
│   └── MultiSonicConfig.h # Configuration constants
├── examples/              # Example sketches
│   ├── BasicUsage/
│   ├── AdvancedFeatures/
│   ├── RobotNavigation/
│   └── DataLogging/
├── docs/                  # Documentation
│   ├── TechnicalGuide.md
│   ├── API_Reference.md
│   └── Troubleshooting.md
├── tests/                 # Test files
├── extras/               # Additional resources
├── library.properties    # Arduino library metadata
├── keywords.txt          # IDE syntax highlighting
└── README.md
```

## Contributing Guidelines

### Bug Reports
When reporting bugs, please include:

```markdown
**Bug Description**
A clear description of what the bug is.

**Hardware Setup**
- Arduino board: (e.g., Uno, Mega, ESP32)
- Number of sensors: 
- Wiring configuration:
- Power supply:

**Software Environment**
- Arduino IDE version:
- MultiSonic version:
- Operating system:

**Steps to Reproduce**
1. Step one
2. Step two
3. Step three

**Expected Behavior**
What you expected to happen.

**Actual Behavior**
What actually happened.

**Code Sample**
```cpp
// Minimal code that reproduces the issue
```

**Serial Output**
```
// Any error messages or unexpected output
```

**Additional Context**
Any other context about the problem.
```

### Feature Requests
For feature requests, please include:
- **Problem Statement**: What problem does this solve?
- **Proposed Solution**: How should it work?
- **Alternatives**: Other approaches considered
- **Use Cases**: Real-world scenarios where this would be useful
- **Implementation Ideas**: Technical approach (if you have ideas)

### Code Contributions

#### Types of Contributions Welcome
- **Bug fixes**: Fix reported issues
- **Performance improvements**: Optimize speed or memory usage
- **New features**: Add functionality (discuss first for major features)
- **Platform support**: Add support for new Arduino-compatible boards
- **Code cleanup**: Improve code quality and maintainability

#### Before Writing Code
1. **Check existing issues** to avoid duplicate work
2. **Open an issue** for major features to discuss approach
3. **Review coding standards** below
4. **Consider backward compatibility**

## Pull Request Process

### Before Submitting
- [ ] Code follows project coding standards
- [ ] All tests pass (if applicable)
- [ ] Documentation updated for new features
- [ ] Example sketches work correctly
- [ ] No breaking changes (or clearly documented)
- [ ] Commit messages are clear and descriptive

### Submission Steps
1. **Update your branch** with latest upstream changes:
   ```bash
   git fetch upstream
   git rebase upstream/main
   ```

2. **Test thoroughly** on actual hardware

3. **Create pull request** with:
   - Clear title describing the change
   - Detailed description of what changed and why
   - Reference any related issues
   - Screenshots or output examples if applicable

4. **Respond to feedback** promptly and make requested changes

### Pull Request Template
```markdown
## Description
Brief description of changes made.

## Type of Change
- [ ] Bug fix (non-breaking change that fixes an issue)
- [ ] New feature (non-breaking change that adds functionality)
- [ ] Breaking change (fix or feature that would cause existing functionality to not work as expected)
- [ ] Documentation update

## Testing
- [ ] Tested on Arduino Uno
- [ ] Tested on Arduino Mega
- [ ] Tested on ESP32 (if applicable)
- [ ] All examples compile and run correctly
- [ ] No regression in existing functionality

## Hardware Tested
- Board(s): 
- Sensor count:
- Special configurations:

## Checklist
- [ ] My code follows the project's coding standards
- [ ] I have performed a self-review of my code
- [ ] I have commented my code, particularly in hard-to-understand areas
- [ ] I have made corresponding changes to the documentation
- [ ] My changes generate no new warnings
- [ ] Any dependent changes have been merged and published
```

## Coding Standards

### C++ Style Guidelines

#### Naming Conventions
```cpp
// Classes: PascalCase
class MultiSonic

// Functions and methods: camelCase
void readSensors()
void enableFiltering()

// Variables: camelCase
float temperatureC
uint8_t sensorCount

// Constants: UPPER_SNAKE_CASE
#define MAX_SENSORS 8
const uint32_t DEFAULT_TIMEOUT_US = 30000;

// Private members: camelCase with trailing underscore (optional)
float temperature_;
uint8_t sensorCount_;
```

#### Code Formatting
```cpp
// Indentation: 2 spaces (no tabs)
if (condition) {
  doSomething();
  if (nestedCondition) {
    doNestedThing();
  }
}

// Line length: 80 characters maximum
// Break long lines appropriately
MultiSonicError result = multiSonic.readSensorsFiltered(
    filteredDistances, 
    NUM_SENSORS
);

// Braces: Opening brace on same line
void function() {
  // code here
}

// Spacing around operators
int result = a + b * c;
if (x == y) {
  // code
}
```

#### Documentation
```cpp
/**
 * @brief Brief description of function
 * @param paramName Description of parameter
 * @return Description of return value
 * 
 * Detailed description if needed.
 * 
 * Example:
 * @code
 * MultiSonic sensor(7, 3);
 * sensor.begin(echoPins, 3);
 * @endcode
 */
MultiSonicError begin(const uint8_t* sensorPins, uint8_t count);
```

#### Error Handling
```cpp
// Always check return values
MultiSonicError result = operation();
if (result != MULTISONIC_SUCCESS) {
    // Handle error appropriately
    return result;
}

// Use meaningful error codes
enum MultiSonicError {
    MULTISONIC_SUCCESS = 0,
    MULTISONIC_TIMEOUT = 1,
    MULTISONIC_INVALID_SENSOR = 2,
    // ... etc
};
```

#### Memory Management
```cpp
// Always check allocations
sensors = new SensorConfig[maxSensors];
if (!sensors) {
    lastError = MULTISONIC_MEMORY_ERROR;
    return;
}

// Clean up in destructor
~MultiSonic() {
    if (sensors) {
        delete[] sensors;
        sensors = nullptr;
    }
}
```

### Arduino-Specific Guidelines

#### Pin Handling
```cpp
// Use uint8_t for pin numbers
uint8_t triggerPin;
uint8_t echoPins[MAX_SENSORS];

// Validate pin numbers
if (pin > NUM_DIGITAL_PINS) {
    return MULTISONIC_INVALID_SENSOR;
}
```

#### Timing
```cpp
// Use micros() for precise timing
uint32_t startTime = micros();
// ... operation ...
uint32_t duration = micros() - startTime;

// Handle timer overflow
if (endTime < startTime) {
    // Timer wrapped around
    duration = (UINT32_MAX - startTime) + endTime;
}
```

#### Memory Constraints
```cpp
// Minimize SRAM usage
// Use PROGMEM for constant strings
const char errorStrings[] PROGMEM = "Success\0Timeout\0Invalid\0";

// Avoid large stack allocations
// Use dynamic allocation or class members for large arrays
```

## Testing

### Hardware Testing Requirements
All code changes must be tested on actual hardware:

#### Minimum Testing
- [ ] Arduino Uno with 3 HC-SR04 sensors
- [ ] Basic functionality verification
- [ ] All example sketches compile and run

#### Comprehensive Testing (for major changes)
- [ ] Arduino Uno, Nano, Pro Mini
- [ ] Arduino Mega 2560
- [ ] ESP32 (if timing-sensitive changes)
- [ ] 2, 3, 4, and 6 sensor configurations
- [ ] Various distances (2cm to 400cm)
- [ ] Error conditions (timeout, invalid sensors)

### Test Scenarios
```cpp
// Basic functionality test
void testBasicFunctionality() {
    MultiSonic sensor(7, 3);
    uint8_t pins[] = {8, 6, 4};
    
    assert(sensor.begin(pins, 3) == MULTISONIC_SUCCESS);
    
    float distances[3];
    MultiSonicError result = sensor.readSensors(distances, 3);
    
    // Verify reasonable results
    assert(result == MULTISONIC_SUCCESS || result == MULTISONIC_TIMEOUT);
    for (int i = 0; i < 3; i++) {
        if (distances[i] != INVALID_DISTANCE) {
            assert(distances[i] >= 2.0 && distances[i] <= 400.0);
        }
    }
}
```

### Performance Testing
```cpp
// Measure timing performance
void testPerformance() {
    unsigned long start = micros();
    sensor.readSensors(distances, 3);
    unsigned long duration = micros() - start;
    
    // Should complete within reasonable time
    assert(duration < 70000); // 70ms maximum
}
```

## Documentation

### Documentation Requirements
- **API changes**: Update API_Reference.md
- **New features**: Add to TechnicalGuide.md
- **Examples**: Include working example code
- **Troubleshooting**: Add common issues and solutions

### Documentation Style
- Use clear, concise language
- Include code examples for complex features
- Provide both basic and advanced usage examples
- Keep formatting consistent with existing docs

### Example Documentation
```markdown
### newFunction()

```cpp
MultiSonicError newFunction(uint8_t parameter)
```

Brief description of what the function does.

**Parameters:**
- `parameter` - Description of the parameter

**Returns:** `MultiSonicError` status code

**Example:**
```cpp
MultiSonic sensor(7, 3);
MultiSonicError result = sensor.newFunction(42);
if (result == MULTISONIC_SUCCESS) {
    Serial.println("Success!");
}
```

**Notes:**
- Important usage notes
- Limitations or constraints
- Related functions
```

## Release Process

### Version Numbering
We use [Semantic Versioning](https://semver.org/):
- **MAJOR**: Breaking changes
- **MINOR**: New features (backward compatible)
- **PATCH**: Bug fixes (backward compatible)

### Release Checklist
- [ ] All tests pass
- [ ] Documentation updated
- [ ] Version numbers updated (library.properties, source files)
- [ ] CHANGELOG.md updated
- [ ] Examples tested
- [ ] Release notes prepared

## Getting Help

### Communication Channels
- **GitHub Issues**: Bug reports and feature requests
- **GitHub Discussions**: General questions and community discussion
- **Pull Request Comments**: Code-specific discussions

### Response Times
- We aim to respond to issues within 48 hours
- Pull requests are typically reviewed within a week
- Complex features may take longer to review

### Mentorship
New contributors are welcome! If you're new to:
- **Arduino development**: Check our examples and documentation
- **Open source**: We're happy to guide you through the process
- **C++ programming**: Start with small bug fixes or documentation

## Recognition

Contributors are recognized in:
- README.md contributors section
- Release notes for significant contributions
- GitHub contributors page

Thank you for contributing to MultiSonic! Your efforts help make ultrasonic sensing more accessible and efficient for the Arduino community.