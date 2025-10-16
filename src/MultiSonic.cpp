/**
 * @file MultiSonic.cpp
 * @brief Implementation of MultiSonic library for parallel ultrasonic sensor reading
 * @author Gilad Nahor
 * @version 1.0.0
 */

#include "MultiSonic.h"

MultiSonic::MultiSonic(uint8_t trigPin, uint8_t maxSensors) 
    : sensors(nullptr)
    , results(nullptr)
    , sensorCount(0)
    , triggerPin(trigPin)
    , timeoutUs(DEFAULT_TIMEOUT_US)
    , temperatureC(DEFAULT_TEMPERATURE)
    , debugEnabled(false)
    , lastError(MULTISONIC_SUCCESS)
    , filterBuffer(nullptr)
    , filterIndex(0)
    , filterSize(DEFAULT_FILTER_SIZE)
    , filteringEnabled(ENABLE_FILTERING_BY_DEFAULT)
{
    // Allocate memory for sensor configurations
    if (maxSensors > 0 && maxSensors <= MAX_SENSORS) {
        sensors = new SensorConfig[maxSensors];
        results = new MeasurementResult[maxSensors];
        
        if (!sensors || !results) {
            lastError = MULTISONIC_MEMORY_ERROR;
            return;
        }
        
        // Initialize sensor configurations
        for (uint8_t i = 0; i < maxSensors; i++) {
            sensors[i] = SensorConfig();
            results[i] = MeasurementResult();
        }
    } else {
        lastError = MULTISONIC_INVALID_SENSOR;
    }
}

MultiSonic::~MultiSonic() {
    // Clean up allocated memory
    if (sensors) {
        delete[] sensors;
        sensors = nullptr;
    }
    
    if (results) {
        delete[] results;
        results = nullptr;
    }
    
    // Clean up filter buffers
    if (filterBuffer) {
        for (uint8_t i = 0; i < sensorCount; i++) {
            if (filterBuffer[i]) {
                delete[] filterBuffer[i];
            }
        }
        delete[] filterBuffer;
        filterBuffer = nullptr;
    }
}

MultiSonicError MultiSonic::begin(const uint8_t* sensorPins, uint8_t count) {
    if (!sensors || !results) {
        lastError = MULTISONIC_NOT_INITIALIZED;
        return static_cast<MultiSonicError>(lastError);
    }
    
    if (!IS_VALID_SENSOR_COUNT(count) || !sensorPins) {
        lastError = MULTISONIC_INVALID_SENSOR;
        return static_cast<MultiSonicError>(lastError);
    }
    
    sensorCount = count;
    
    // Configure trigger pin
    pinMode(triggerPin, OUTPUT);
    digitalWrite(triggerPin, LOW);
    
    // Configure sensor pins
    for (uint8_t i = 0; i < sensorCount; i++) {
        sensors[i].echoPin = sensorPins[i];
        sensors[i].enabled = true;
        sensors[i].offsetCm = 0.0;
        pinMode(sensors[i].echoPin, INPUT);
    }
    
    // Initialize filtering if enabled
    if (filteringEnabled) {
        enableFiltering(true, filterSize);
    }
    
    if (debugEnabled) {
        Serial.print(F("MultiSonic initialized with "));
        Serial.print(sensorCount);
        Serial.println(F(" sensors"));
    }
    
    lastError = MULTISONIC_SUCCESS;
    return MULTISONIC_SUCCESS;
}

MultiSonicError MultiSonic::configureSensor(uint8_t index, uint8_t echoPin, float offsetCm) {
    if (!isValidSensor(index)) {
        lastError = MULTISONIC_INVALID_SENSOR;
        return static_cast<MultiSonicError>(lastError);
    }
    
    sensors[index].echoPin = echoPin;
    sensors[index].offsetCm = offsetCm;
    sensors[index].enabled = true;
    pinMode(echoPin, INPUT);
    
    lastError = MULTISONIC_SUCCESS;
    return MULTISONIC_SUCCESS;
}

MultiSonicError MultiSonic::readSensors(float* distances, uint8_t count) {
    if (!sensors || !results || count < sensorCount) {
        lastError = MULTISONIC_INVALID_SENSOR;
        return static_cast<MultiSonicError>(lastError);
    }
    
    // Wait for any previous measurement to complete
    if (!waitForEchoEnd()) {
        if (debugEnabled) {
            Serial.println(F("Warning: Previous measurement still active"));
        }
    }
    
    // Arrays to track measurement state
    bool measurementDone[MAX_SENSORS];
    uint32_t echoStartTime[MAX_SENSORS];
    uint32_t echoDuration[MAX_SENSORS];
    
    // Initialize tracking arrays
    for (uint8_t i = 0; i < sensorCount; i++) {
        measurementDone[i] = false;
        echoStartTime[i] = 0;
        echoDuration[i] = 0;
        results[i].valid = false;
        results[i].errorCode = 0;
    }
    
    // Send trigger pulse
    digitalWrite(triggerPin, LOW);
    delayMicroseconds(TRIGGER_DELAY_US);
    digitalWrite(triggerPin, HIGH);
    delayMicroseconds(TRIGGER_PULSE_WIDTH_US);
    digitalWrite(triggerPin, LOW);
    
    uint32_t measurementStartTime = micros();
    delayMicroseconds(ECHO_START_DELAY_US + PLATFORM_TIMING_ADJUSTMENT);
    
    bool allDone = false;
    uint8_t successCount = 0;
    
    // Monitor all echo pins in parallel
    while (!allDone) {
        uint32_t currentTime = micros();
        
        // Check each sensor
        for (uint8_t i = 0; i < sensorCount; i++) {
            if (!sensors[i].enabled || measurementDone[i]) {
                continue;
            }
            
            bool echoState = digitalRead(sensors[i].echoPin);
            
            // Echo pin went LOW - measurement complete
            if (!echoState && echoStartTime[i] > 0) {
                echoDuration[i] = currentTime - echoStartTime[i];
                measurementDone[i] = true;
                results[i].durationUs = echoDuration[i];
                results[i].valid = true;
                successCount++;
                
                if (debugEnabled) {
                    Serial.print(F("Sensor "));
                    Serial.print(i);
                    Serial.print(F(" duration: "));
                    Serial.println(echoDuration[i]);
                }
            }
            // Echo pin is HIGH and we haven't started timing yet
            else if (echoState && echoStartTime[i] == 0) {
                echoStartTime[i] = currentTime;
            }
        }
        
        // Check if all measurements are done
        allDone = true;
        for (uint8_t i = 0; i < sensorCount; i++) {
            if (sensors[i].enabled && !measurementDone[i]) {
                allDone = false;
                break;
            }
        }
        
        // Check for timeout
        if ((currentTime - measurementStartTime) > timeoutUs) {
            if (debugEnabled) {
                Serial.println(F("Measurement timeout"));
            }
            break;
        }
    }
    
    // Convert durations to distances
    for (uint8_t i = 0; i < sensorCount; i++) {
        if (results[i].valid) {
            float distance = convertDurationToDistance(results[i].durationUs);
            distance += sensors[i].offsetCm; // Apply calibration offset
            
            // Validate distance range
            if (IS_VALID_DISTANCE(distance)) {
                results[i].distanceCm = distance;
                distances[i] = distance;
                
                // Update filter if enabled
                if (filteringEnabled) {
                    updateFilter(i, distance);
                }
            } else {
                results[i].valid = false;
                results[i].errorCode = MULTISONIC_INVALID_SENSOR;
                distances[i] = INVALID_DISTANCE;
            }
        } else {
            distances[i] = INVALID_DISTANCE;
            results[i].errorCode = MULTISONIC_TIMEOUT;
        }
    }
    
    // Determine return code
    if (successCount == 0) {
        lastError = MULTISONIC_TIMEOUT;
        return MULTISONIC_TIMEOUT;
    } else if (successCount < sensorCount) {
        lastError = MULTISONIC_TIMEOUT;
        return MULTISONIC_TIMEOUT;
    } else {
        lastError = MULTISONIC_SUCCESS;
        return MULTISONIC_SUCCESS;
    }
}

MultiSonicError MultiSonic::readSensorsFiltered(float* distances, uint8_t count) {
    if (!filteringEnabled) {
        return readSensors(distances, count);
    }
    
    // Take raw measurement
    MultiSonicError result = readSensors(distances, count);
    
    // Apply filtering to valid measurements
    for (uint8_t i = 0; i < sensorCount && i < count; i++) {
        if (results[i].valid) {
            float filteredDistance = getFilteredDistance(i);
            
            // Check for outliers
            if (!isOutlier(distances[i], i)) {
                distances[i] = filteredDistance;
            }
            // If it's an outlier, keep the raw measurement but flag it
            else if (debugEnabled) {
                Serial.print(F("Outlier detected on sensor "));
                Serial.print(i);
                Serial.print(F(": "));
                Serial.println(distances[i]);
            }
        }
    }
    
    return result;
}

MultiSonicError MultiSonic::getDetailedResults(MeasurementResult* resultArray, uint8_t count) {
    if (!resultArray || count < sensorCount) {
        lastError = MULTISONIC_INVALID_SENSOR;
        return static_cast<MultiSonicError>(lastError);
    }
    
    for (uint8_t i = 0; i < sensorCount; i++) {
        resultArray[i] = results[i];
    }
    
    return MULTISONIC_SUCCESS;
}

void MultiSonic::setTimeout(uint32_t timeoutUs) {
    if (IS_VALID_TIMEOUT(timeoutUs)) {
        this->timeoutUs = timeoutUs;
        
        if (debugEnabled) {
            Serial.print(F("Timeout set to "));
            Serial.print(timeoutUs);
            Serial.println(F(" microseconds"));
        }
    }
}

void MultiSonic::setTemperature(float tempC) {
    temperatureC = tempC;
    
    if (debugEnabled) {
        Serial.print(F("Temperature set to "));
        Serial.print(tempC);
        Serial.print(F("°C, sound speed: "));
        Serial.print(calculateSpeedOfSound());
        Serial.println(F(" m/s"));
    }
}

MultiSonicError MultiSonic::enableFiltering(bool enable, uint8_t size) {
    if (enable && !IS_VALID_FILTER_SIZE(size)) {
        lastError = MULTISONIC_INVALID_SENSOR;
        return static_cast<MultiSonicError>(lastError);
    }
    
    filteringEnabled = enable;
    
    if (enable) {
        // Clean up existing buffers
        if (filterBuffer) {
            for (uint8_t i = 0; i < sensorCount; i++) {
                if (filterBuffer[i]) {
                    delete[] filterBuffer[i];
                }
            }
            delete[] filterBuffer;
        }
        
        // Allocate new filter buffers
        filterSize = size;
        filterBuffer = new float*[sensorCount];
        
        if (!filterBuffer) {
            lastError = MULTISONIC_MEMORY_ERROR;
            return static_cast<MultiSonicError>(lastError);
        }
        
        for (uint8_t i = 0; i < sensorCount; i++) {
            filterBuffer[i] = new float[filterSize];
            if (!filterBuffer[i]) {
                lastError = MULTISONIC_MEMORY_ERROR;
                return static_cast<MultiSonicError>(lastError);
            }
            
            // Initialize buffer with invalid values
            for (uint8_t j = 0; j < filterSize; j++) {
                filterBuffer[i][j] = INVALID_DISTANCE;
            }
        }
        
        filterIndex = 0;
        
        if (debugEnabled) {
            Serial.print(F("Filtering enabled with size "));
            Serial.println(filterSize);
        }
    } else {
        if (debugEnabled) {
            Serial.println(F("Filtering disabled"));
        }
    }
    
    lastError = MULTISONIC_SUCCESS;
    return MULTISONIC_SUCCESS;
}

MultiSonicError MultiSonic::calibrateSensors(float knownDistanceCm, uint8_t samples) {
    if (!IS_VALID_DISTANCE(knownDistanceCm) || samples == 0) {
        lastError = MULTISONIC_INVALID_SENSOR;
        return static_cast<MultiSonicError>(lastError);
    }
    
    if (debugEnabled) {
        Serial.print(F("Calibrating sensors with known distance: "));
        Serial.print(knownDistanceCm);
        Serial.println(F(" cm"));
    }
    
    float sampleSum[MAX_SENSORS] = {0};
    uint8_t validSamples[MAX_SENSORS] = {0};
    float tempDistances[MAX_SENSORS];
    
    // Take multiple samples
    for (uint8_t sample = 0; sample < samples; sample++) {
        if (readSensors(tempDistances, sensorCount) == MULTISONIC_SUCCESS) {
            for (uint8_t i = 0; i < sensorCount; i++) {
                if (tempDistances[i] != INVALID_DISTANCE) {
                    sampleSum[i] += tempDistances[i];
                    validSamples[i]++;
                }
            }
        }
        delay(100); // Wait between samples
    }
    
    // Calculate offsets
    bool calibrationSuccess = true;
    for (uint8_t i = 0; i < sensorCount; i++) {
        if (validSamples[i] > 0) {
            float averageMeasurement = sampleSum[i] / validSamples[i];
            sensors[i].offsetCm = knownDistanceCm - averageMeasurement;
            
            if (debugEnabled) {
                Serial.print(F("Sensor "));
                Serial.print(i);
                Serial.print(F(" offset: "));
                Serial.print(sensors[i].offsetCm);
                Serial.println(F(" cm"));
            }
            
            // Check if calibration is reasonable
            if (abs(sensors[i].offsetCm) > knownDistanceCm * 0.2) { // 20% tolerance
                calibrationSuccess = false;
                if (debugEnabled) {
                    Serial.print(F("Warning: Large offset for sensor "));
                    Serial.println(i);
                }
            }
        } else {
            calibrationSuccess = false;
            if (debugEnabled) {
                Serial.print(F("Error: No valid samples for sensor "));
                Serial.println(i);
            }
        }
    }
    
    if (calibrationSuccess) {
        lastError = MULTISONIC_SUCCESS;
        return MULTISONIC_SUCCESS;
    } else {
        lastError = MULTISONIC_CALIBRATION_ERROR;
        return static_cast<MultiSonicError>(lastError);
    }
}

void MultiSonic::enableDebug(bool enable) {
    debugEnabled = enable;
    if (enable && !Serial) {
        Serial.begin(DEBUG_BAUD_RATE);
    }
}

void MultiSonic::printDiagnostics() const {
    if (!Serial) {
        return;
    }
    
    Serial.println(F("=== MultiSonic Diagnostics ==="));
    Serial.print(F("Sensor Count: "));
    Serial.println(sensorCount);
    Serial.print(F("Trigger Pin: "));
    Serial.println(triggerPin);
    Serial.print(F("Timeout: "));
    Serial.print(timeoutUs);
    Serial.println(F(" μs"));
    Serial.print(F("Temperature: "));
    Serial.print(temperatureC);
    Serial.println(F("°C"));
    Serial.print(F("Sound Speed: "));
    Serial.print(calculateSpeedOfSound());
    Serial.println(F(" m/s"));
    Serial.print(F("Filtering: "));
    Serial.println(filteringEnabled ? F("Enabled") : F("Disabled"));
    
    if (filteringEnabled) {
        Serial.print(F("Filter Size: "));
        Serial.println(filterSize);
    }
    
    Serial.println(F("Sensor Configuration:"));
    for (uint8_t i = 0; i < sensorCount; i++) {
        Serial.print(F("  Sensor "));
        Serial.print(i);
        Serial.print(F(": Pin "));
        Serial.print(sensors[i].echoPin);
        Serial.print(F(", Offset "));
        Serial.print(sensors[i].offsetCm);
        Serial.print(F(" cm, "));
        Serial.println(sensors[i].enabled ? F("Enabled") : F("Disabled"));
    }
    
    Serial.print(F("Last Error: "));
    Serial.println(getErrorString(lastError));
    Serial.println(F("============================="));
}

uint8_t MultiSonic::getLastError() const {
    return lastError;
}

const char* MultiSonic::getErrorString(uint8_t errorCode) const {
    switch (errorCode) {
        case MULTISONIC_SUCCESS:
            return "Success";
        case MULTISONIC_TIMEOUT:
            return "Timeout";
        case MULTISONIC_INVALID_SENSOR:
            return "Invalid sensor";
        case MULTISONIC_CALIBRATION_ERROR:
            return "Calibration error";
        case MULTISONIC_MEMORY_ERROR:
            return "Memory error";
        case MULTISONIC_NOT_INITIALIZED:
            return "Not initialized";
        default:
            return "Unknown error";
    }
}

uint8_t MultiSonic::getSensorCount() const {
    return sensorCount;
}

bool MultiSonic::isValidSensor(uint8_t index) const {
    return (index < sensorCount && sensors && sensors[index].enabled);
}

uint32_t MultiSonic::getTimeout() const {
    return timeoutUs;
}

float MultiSonic::getTemperature() const {
    return temperatureC;
}

// Private helper methods

float MultiSonic::calculateSpeedOfSound() const {
    return CELSIUS_TO_SOUND_SPEED(temperatureC);
}

float MultiSonic::convertDurationToDistance(uint32_t durationUs) const {
    // Convert duration to distance using temperature-compensated sound speed
    float speedOfSound = calculateSpeedOfSound();
    float distanceM = (durationUs * 1e-6 * speedOfSound) / 2.0; // Divide by 2 for round trip
    return distanceM * 100.0; // Convert to centimeters
}

bool MultiSonic::waitForEchoEnd() {
    uint32_t startTime = micros();
    bool allLow = false;
    
    while (!allLow && (micros() - startTime) < 10000) { // 10ms timeout
        allLow = true;
        for (uint8_t i = 0; i < sensorCount; i++) {
            if (sensors[i].enabled && digitalRead(sensors[i].echoPin)) {
                allLow = false;
                break;
            }
        }
        delayMicroseconds(10);
    }
    
    return allLow;
}

void MultiSonic::updateFilter(uint8_t sensorIndex, float distance) {
    if (!filteringEnabled || !filterBuffer || sensorIndex >= sensorCount) {
        return;
    }
    
    filterBuffer[sensorIndex][filterIndex] = distance;
}

float MultiSonic::getFilteredDistance(uint8_t sensorIndex) const {
    if (!filteringEnabled || !filterBuffer || sensorIndex >= sensorCount) {
        return INVALID_DISTANCE;
    }
    
    float sum = 0.0;
    uint8_t validCount = 0;
    
    for (uint8_t i = 0; i < filterSize; i++) {
        if (filterBuffer[sensorIndex][i] != INVALID_DISTANCE) {
            sum += filterBuffer[sensorIndex][i];
            validCount++;
        }
    }
    
    return (validCount > 0) ? (sum / validCount) : INVALID_DISTANCE;
}

bool MultiSonic::isOutlier(float distance, uint8_t sensorIndex) const {
    if (!filteringEnabled || !filterBuffer || sensorIndex >= sensorCount) {
        return false;
    }
    
    float filteredDistance = getFilteredDistance(sensorIndex);
    
    if (filteredDistance == INVALID_DISTANCE) {
        return false; // Can't determine if it's an outlier
    }
    
    float difference = abs(distance - filteredDistance);
    float threshold = filteredDistance * 0.1; // 10% threshold
    
    return difference > threshold;
}