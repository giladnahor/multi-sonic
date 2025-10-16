/**
 * @file MultiSonicConfig.h
 * @brief Configuration constants and settings for MultiSonic library
 * @author Gilad Nahor
 * @version 1.0.0
 */

#ifndef MULTISONIC_CONFIG_H
#define MULTISONIC_CONFIG_H

// Hardware limits and defaults
#define MAX_SENSORS 8                    ///< Maximum number of sensors supported
#define MIN_SENSORS 1                    ///< Minimum number of sensors
#define DEFAULT_TIMEOUT_US 30000         ///< Default timeout in microseconds (5m range)
#define MAX_TIMEOUT_US 60000             ///< Maximum timeout in microseconds (10m range)
#define MIN_TIMEOUT_US 1000              ///< Minimum timeout in microseconds

// Physical constants and measurements
#define SOUND_SPEED_20C 343.0            ///< Speed of sound at 20°C in m/s
#define TEMP_COEFFICIENT 0.6             ///< Temperature coefficient for sound speed (m/s per °C)
#define DEFAULT_TEMPERATURE 20.0         ///< Default temperature in Celsius
#define TRIGGER_PULSE_WIDTH_US 10        ///< Trigger pulse width in microseconds
#define TRIGGER_DELAY_US 2               ///< Pre-trigger delay in microseconds
#define ECHO_START_DELAY_US 460          ///< Delay from trigger to echo start in microseconds

// Distance limits
#define MIN_DISTANCE_CM 2                ///< Minimum measurable distance in cm
#define MAX_DISTANCE_CM 400              ///< Maximum measurable distance in cm
#define INVALID_DISTANCE -1.0            ///< Value returned for invalid measurements

// Filtering and calibration
#define DEFAULT_FILTER_SIZE 5            ///< Default moving average filter size
#define MAX_FILTER_SIZE 10               ///< Maximum filter buffer size
#define MIN_FILTER_SIZE 2                ///< Minimum filter buffer size
#define OUTLIER_THRESHOLD 3.0            ///< Standard deviations for outlier detection
#define CALIBRATION_TOLERANCE_CM 1.0     ///< Acceptable calibration error in cm

// Timing and performance
#define MEASUREMENT_SETTLE_TIME_US 100   ///< Time to wait between measurements
#define ECHO_TIMEOUT_CHECK_INTERVAL 50   ///< How often to check for timeout (loop iterations)
#define MAX_CALIBRATION_ATTEMPTS 3       ///< Maximum calibration retry attempts

// Debug and diagnostics
#define DEBUG_BAUD_RATE 9600            ///< Serial baud rate for debug output
#define DIAGNOSTIC_PRECISION 2           ///< Decimal places for diagnostic output

// Memory optimization
#define ENABLE_FILTERING_BY_DEFAULT true ///< Whether to enable filtering by default
#define ENABLE_TEMPERATURE_COMPENSATION true ///< Whether to enable temperature compensation

// Platform-specific optimizations
#ifdef ARDUINO_AVR_UNO
    #define PLATFORM_TIMING_ADJUSTMENT 0    ///< Timing adjustment for Arduino Uno
#elif defined(ARDUINO_AVR_MEGA2560)
    #define PLATFORM_TIMING_ADJUSTMENT 0    ///< Timing adjustment for Arduino Mega
#elif defined(ESP32)
    #define PLATFORM_TIMING_ADJUSTMENT -5   ///< Timing adjustment for ESP32
#elif defined(ESP8266)
    #define PLATFORM_TIMING_ADJUSTMENT -3   ///< Timing adjustment for ESP8266
#else
    #define PLATFORM_TIMING_ADJUSTMENT 0    ///< Default timing adjustment
#endif

// Utility macros
#define MICROSECONDS_TO_CM(us) ((us) * 0.017)           ///< Convert microseconds to cm
#define CM_TO_MICROSECONDS(cm) ((cm) / 0.017)           ///< Convert cm to microseconds
#define CELSIUS_TO_SOUND_SPEED(temp) (SOUND_SPEED_20C + TEMP_COEFFICIENT * ((temp) - 20.0))

// Error checking macros
#define IS_VALID_SENSOR_COUNT(count) ((count) >= MIN_SENSORS && (count) <= MAX_SENSORS)
#define IS_VALID_TIMEOUT(timeout) ((timeout) >= MIN_TIMEOUT_US && (timeout) <= MAX_TIMEOUT_US)
#define IS_VALID_DISTANCE(dist) ((dist) >= MIN_DISTANCE_CM && (dist) <= MAX_DISTANCE_CM)
#define IS_VALID_FILTER_SIZE(size) ((size) >= MIN_FILTER_SIZE && (size) <= MAX_FILTER_SIZE)

#endif // MULTISONIC_CONFIG_H