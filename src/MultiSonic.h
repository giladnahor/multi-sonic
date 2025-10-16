/**
 * @file MultiSonic.h
 * @brief High-performance library for reading multiple HC-SR04 ultrasonic sensors simultaneously
 * @author Gilad Nahor
 * @version 1.0.0
 * 
 * This library enables parallel monitoring of multiple HC-SR04 ultrasonic sensors
 * with minimal latency using a shared trigger system and parallel echo monitoring.
 * 
 * Key Features:
 * - Parallel sensor reading with shared trigger pin
 * - Configurable timeout and sensor count
 * - Temperature compensation for accuracy
 * - Advanced filtering and calibration
 * - Comprehensive error handling
 * - Debug and diagnostic tools
 */

#ifndef MULTISONIC_H
#define MULTISONIC_H

#include <Arduino.h>
#include "MultiSonicConfig.h"

/**
 * @brief Error codes returned by MultiSonic functions
 */
enum MultiSonicError {
    MULTISONIC_SUCCESS = 0,           ///< Operation completed successfully
    MULTISONIC_TIMEOUT = 1,           ///< One or more sensors timed out
    MULTISONIC_INVALID_SENSOR = 2,    ///< Invalid sensor index or configuration
    MULTISONIC_CALIBRATION_ERROR = 3, ///< Calibration failed
    MULTISONIC_MEMORY_ERROR = 4,      ///< Insufficient memory
    MULTISONIC_NOT_INITIALIZED = 5    ///< Library not properly initialized
};

/**
 * @brief Configuration structure for individual sensors
 */
struct SensorConfig {
    uint8_t echoPin;        ///< Digital pin connected to sensor echo
    float offsetCm;         ///< Calibration offset in centimeters
    bool enabled;           ///< Whether this sensor is active
    
    SensorConfig() : echoPin(0), offsetCm(0.0), enabled(false) {}
    SensorConfig(uint8_t pin) : echoPin(pin), offsetCm(0.0), enabled(true) {}
};

/**
 * @brief Result structure for sensor measurements
 */
struct MeasurementResult {
    float distanceCm;       ///< Measured distance in centimeters
    uint32_t durationUs;    ///< Raw echo duration in microseconds
    bool valid;             ///< Whether measurement is valid
    uint8_t errorCode;      ///< Specific error code if invalid
    
    MeasurementResult() : distanceCm(-1.0), durationUs(0), valid(false), errorCode(0) {}
};

/**
 * @brief Main MultiSonic class for managing multiple ultrasonic sensors
 */
class MultiSonic {
private:
    SensorConfig* sensors;          ///< Array of sensor configurations
    MeasurementResult* results;     ///< Array of measurement results
    uint8_t sensorCount;           ///< Number of configured sensors
    uint8_t triggerPin;            ///< Shared trigger pin
    uint32_t timeoutUs;            ///< Measurement timeout in microseconds
    float temperatureC;            ///< Current temperature for compensation
    bool debugEnabled;             ///< Debug output flag
    uint8_t lastError;             ///< Last error code
    
    // Filtering variables
    float** filterBuffer;          ///< Circular buffer for filtering
    uint8_t filterIndex;           ///< Current filter buffer index
    uint8_t filterSize;            ///< Size of filter buffer
    bool filteringEnabled;         ///< Whether filtering is active
    
    // Internal helper methods
    float calculateSpeedOfSound() const;
    float convertDurationToDistance(uint32_t durationUs) const;
    bool waitForEchoEnd();
    void updateFilter(uint8_t sensorIndex, float distance);
    float getFilteredDistance(uint8_t sensorIndex) const;
    bool isOutlier(float distance, uint8_t sensorIndex) const;
    
public:
    /**
     * @brief Constructor for MultiSonic
     * @param trigPin Digital pin for trigger signal (shared by all sensors)
     * @param maxSensors Maximum number of sensors to support
     */
    MultiSonic(uint8_t trigPin, uint8_t maxSensors = MAX_SENSORS);
    
    /**
     * @brief Destructor - cleans up allocated memory
     */
    ~MultiSonic();
    
    /**
     * @brief Initialize the library and configure sensors
     * @param sensorPins Array of echo pin numbers
     * @param count Number of sensors to configure
     * @return Error code (MULTISONIC_SUCCESS if successful)
     */
    MultiSonicError begin(const uint8_t* sensorPins, uint8_t count);
    
    /**
     * @brief Add or configure a single sensor
     * @param index Sensor index (0-based)
     * @param echoPin Digital pin for echo signal
     * @param offsetCm Calibration offset in centimeters
     * @return Error code (MULTISONIC_SUCCESS if successful)
     */
    MultiSonicError configureSensor(uint8_t index, uint8_t echoPin, float offsetCm = 0.0);
    
    /**
     * @brief Read all configured sensors simultaneously
     * @param distances Array to store distance measurements (in cm)
     * @param count Number of elements in distances array
     * @return Error code (MULTISONIC_SUCCESS if all sensors read successfully)
     */
    MultiSonicError readSensors(float* distances, uint8_t count);
    
    /**
     * @brief Read sensors with advanced filtering
     * @param distances Array to store filtered distance measurements
     * @param count Number of elements in distances array
     * @return Error code (MULTISONIC_SUCCESS if successful)
     */
    MultiSonicError readSensorsFiltered(float* distances, uint8_t count);
    
    /**
     * @brief Get detailed measurement results for all sensors
     * @param results Array to store detailed measurement results
     * @param count Number of elements in results array
     * @return Error code (MULTISONIC_SUCCESS if successful)
     */
    MultiSonicError getDetailedResults(MeasurementResult* results, uint8_t count);
    
    /**
     * @brief Set measurement timeout
     * @param timeoutUs Timeout in microseconds
     */
    void setTimeout(uint32_t timeoutUs);
    
    /**
     * @brief Set current temperature for speed of sound compensation
     * @param tempC Temperature in Celsius
     */
    void setTemperature(float tempC);
    
    /**
     * @brief Enable or disable filtering
     * @param enable True to enable filtering, false to disable
     * @param filterSize Size of moving average filter (2-10)
     * @return Error code (MULTISONIC_SUCCESS if successful)
     */
    MultiSonicError enableFiltering(bool enable, uint8_t filterSize = DEFAULT_FILTER_SIZE);
    
    /**
     * @brief Calibrate sensors by measuring known distances
     * @param knownDistanceCm Known distance to target in centimeters
     * @param samples Number of samples to take for calibration
     * @return Error code (MULTISONIC_SUCCESS if successful)
     */
    MultiSonicError calibrateSensors(float knownDistanceCm, uint8_t samples = 10);
    
    /**
     * @brief Enable or disable debug output
     * @param enable True to enable debug output to Serial
     */
    void enableDebug(bool enable);
    
    /**
     * @brief Print diagnostic information to Serial
     */
    void printDiagnostics() const;
    
    /**
     * @brief Get the last error code
     * @return Last error code
     */
    uint8_t getLastError() const;
    
    /**
     * @brief Get human-readable error string
     * @param errorCode Error code to convert
     * @return Pointer to error string
     */
    const char* getErrorString(uint8_t errorCode) const;
    
    /**
     * @brief Get number of configured sensors
     * @return Number of sensors
     */
    uint8_t getSensorCount() const;
    
    /**
     * @brief Check if a sensor index is valid
     * @param index Sensor index to check
     * @return True if valid, false otherwise
     */
    bool isValidSensor(uint8_t index) const;
    
    /**
     * @brief Get current timeout setting
     * @return Timeout in microseconds
     */
    uint32_t getTimeout() const;
    
    /**
     * @brief Get current temperature setting
     * @return Temperature in Celsius
     */
    float getTemperature() const;
};

#endif // MULTISONIC_H