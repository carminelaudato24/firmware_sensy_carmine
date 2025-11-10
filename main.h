/**********************************
 * SENSY FIRMWARE - ESP32 S3
 * Environmental Monitoring Station
 * Author: Carmine Laudato
 **********************************/

#ifndef MAIN_H
#define MAIN_H

/**********************************
 *       SYSTEM LIBRARIES         *
 **********************************/
#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include <EEPROM.h>
#include <SoftwareSerial.h>
#include <time.h>
#include <TimeLib.h>
#include <vector>

/**********************************
 *       SENSOR LIBRARIES         *
 **********************************/
// Temperature & Humidity Sensors
#include "SHT21.h"
#include "SensirionI2CSen5x.h"
#include <SensirionI2cScd30.h>
#include <SensirionI2cScd4x.h>

// Gas Sensors
#include <Multichannel_Gas_GMXXX.h>
#include "DFRobot_OzoneSensor.h"
#include "DFRobot_MICS.h"

// Particulate Matter Sensors
#include "PMserial.h"
#include <sps30.h>

// Light Sensor
#include <BH1750.h>

// Environmental Sensors (Modbus)
#include <ModbusSensorLibrary.h>

// GPS
#include <SparkFun_u-blox_GNSS_Arduino_Library.h>

/**********************************
 *     NETWORK & COMM LIBRARIES   *
 **********************************/
#include "WiFi.h"
#include <WiFiClient.h>
#include <MQTT.h>
#include <ArduinoHttpClient.h>
#include "HTTPClient.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

// Web Server
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

// OTA Updates
#include <Update.h>

/**********************************
 *     STORAGE LIBRARIES          *
 **********************************/
#include "FS.h"
#include "SPIFFS.h"
#include "SD.h"
#include "SPI.h"

/**********************************
 *      DATA FORMAT LIBRARIES     *
 **********************************/
#include "ArduinoJson.h"

/**********************************
 *       SYSTEM CONFIGURATION     *
 **********************************/
// Communication Protocols
#define SP30_COMMS I2C_COMMS
#define MODBUSRTU_REDE
#define SCD30_I2C_ADDR_61 0x61

// Sensor Configuration
#define COLLECT_NUMBER 20
#define Ozone_IICAddress ADDRESS_3
#define CALIBRATION_TIME 1
#define MICS_I2C_ADDRESS MICS_ADDRESS_0

// Modbus Configuration
#define SLAVE_ID 1
#define REG_BASE 0
#define REG_COUNT 38

// Power Management
#define uS_TO_S_FACTOR 1000000ULL
#define TIME_TO_SLEEP 540

// Board-Specific Configuration
#if defined(SENSY_2021_V4_WHITE)
#define RESPONSE_TIMEOUT 5000
#endif

// String Conversion Macros
#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)

/**********************************
 *       DATA STRUCTURES          *
 **********************************/

// Anemometer Data Structure
struct dataset_t {
    uint16_t DeviceState;
    uint16_t WindDirection;
    float WindSpeed;
    float Temperature;
    float Humidity;
    float AirPressure;
    uint16_t CompassHeading;
    uint16_t PrecipitationType;
    float PrecipitationIntensity;
    float AccumulatedPrecepitation;
    uint16_t IntensityUnit;
    uint16_t GpsStatus;
    float GpsSpeed;
    uint16_t GpsHeading;
    float Longitude;
    float Latitude;
    float DiustConcentration;
    float Visibility;
    float Luminance;
    float AccumulatedSolarRadiation;
    float RadiationPower;
    uint16_t CompassCorrectedWindDirection;
    float Altitude;
};

/**********************************
 *       GLOBAL VARIABLES         *
 **********************************/

// System State Flags
extern bool arrived;
extern bool daresettare;
extern bool sd;
extern bool connected;
extern bool conf;
extern bool AP;
extern bool wifi;
extern bool accesspoint;

// Sensor Status Flags
extern bool sps, ozone, pmsa003, gas, sht, ane, low, lux, soil;
extern bool sen55, scd30, scd41, mics4514;

// Hardware Control Flags
extern bool relay1, relay2;

// Device Information
extern char myConcatenation[12];
extern String topic;
extern String nameBinESP;
extern String nameBinServer;
extern String topicListen;
extern String timezone_it;
extern const char *verionBoard;

// Counters and Control Variables
extern int dir;
extern int count;
extern int i2cControl;
extern int GasCicle;
extern int saveCounterSD;
extern int saveCounterSPIFFS;
extern int epochs;
extern int tmpRelay, tmpRelay1, tmpPausa, tmpTotale;
extern int resetCount;

// Timing Variables
extern unsigned long timeNow;
extern unsigned long timeLast;
extern unsigned long diffe;

// Button State (Volatile for ISR)
extern volatile int state;
extern volatile int state_short;
extern volatile int state_long;
extern volatile unsigned long current_high;
extern volatile unsigned long current_low;

/**********************************
 *    HARDWARE OBJECT INSTANCES   *
 **********************************/

// Web Server
extern AsyncWebServer server;

// FreeRTOS Task Handles
extern TaskHandle_t Task1;
extern TaskHandle_t Task2;

// Light Sensor
extern BH1750 lightMeter;

// Gas Sensors
extern DFRobot_MICS_I2C mics;
extern DFRobot_OzoneSensor Ozone;
extern GAS_GMXXX<TwoWire> sensore;

// Particulate Matter Sensor
extern SerialPM pms;

// Temperature & Humidity Sensors
extern SHT21 sht21;
extern SensirionI2CSen5x sen5x;
extern SensirionI2cScd30 scd3x;
extern SensirionI2cScd4x scd4x;

// Modbus Sensors (Anemometer, Soil)
extern ModbusSensorLibrary sensors;

// GPS
extern SFE_UBLOX_GNSS myGNSS;
extern int GPSBaud;
extern double latitude;
extern double longitude;
extern byte SIV;

// SPI and Network Clients
extern SPIClass spi;
extern WiFiClient clientWifi;
extern WiFiClient clientota;
extern MQTTClient clientMQTT;

// Pollutant Tracking
extern std::vector<String> Pollutants;
extern std::vector<String> PollutantsMissing;

/**********************************
 *        SENSOR DATA             *
 **********************************/

// Ozone Sensor Data
extern float O3;
extern float adc1_O3, adc2_O3;

// Multi-Gas Sensor Data (NO2, Ethanol, VOC, CO, NH3)
extern float no2, c2h5oh, voc, co, nh3;

// Gas Sensor Calibration Constants (from manufacturer PDF)
extern float GM102B_init, GM102B_dV, GM102B_ppm;  // NO2
extern float GM302B_init, GM302B_dV, GM302B_ppm;  // Ethanol
extern float GM502B_init, GM502B_dV, GM502B_ppm;  // VOC
extern float GM702B_init, GM702B_dV, GM702B_ppm;  // CO

// Particulate Matter Data (PM1.0, PM2.5, PM10)
extern float pmAe1_0, pmAe2_5, pmAe10_0;
extern float pmAe1_0Test, pmAe2_5Test, pmAe10_0Test;

// SEN55 Sensor Data
extern float sen55_temp, sen55_hum;
extern float no2_index, voc_index;

// SCD30 CO2 Sensor Data
extern float scd30_temp, scd30_hum, scd30_co2;

// SCD41 CO2 Sensor Data
extern float scd41_temp, scd41_hum;
extern uint16_t scd41_co2;

// Anemometer Data (Wind Speed & Direction)
extern short windDirection_ane;
extern float windSpeed_ane, temperature_ane, humidity_ane, pressure_ane;

// Soil Moisture Sensor Data
extern float soil_ph, soil_temperature, soil_humidity;
extern int soil_conductivity;
extern float soil_nitrogen, soil_phosphorus, soil_potassium;

/**********************************
 *      JSON DATA MANAGEMENT      *
 **********************************/
extern JsonDocument checkSensor;
extern JsonDocument doc;
extern JsonDocument info;
extern char stringCheckSensor[512];
extern char stringInfo[512];
extern char jsonOutput[512];
extern String jsonWifi;

/**********************************
 *    NETWORK CONFIGURATION       *
 **********************************/
// NTP Servers
extern const char *ntpServer;
extern const char *ntpServer2;

// Access Point Configuration
extern char ssidAP[18];
extern char psswdAP[10];
extern char psswdAPssid[10];

// WiFi Credentials from EEPROM
extern String eeprom_ssid;
extern String eeprom_psswd;
extern bool arrivedlow;

/**********************************
 *   MQTT & SERVER CONFIGURATION  *
 **********************************/
extern const char *mqtt_server;
extern int portaMQTT;
extern String host;
extern int port;
extern long contentLength;
extern bool isValidContentType;
extern bool GPSsensor;

/**********************************
 *   TABELLE CALIBRAZIONE GAS     *
 **********************************/
/**********************************
 *   GAS SENSOR CALIBRATION TABLES *
 **********************************/

// NO2 Sensor (GM102B) - Humidity/Temperature Compensation
extern const float gm102b_rh_offset[4][7] PROGMEM;
extern const float gm102b_u2gas[2][12] PROGMEM;

// Ethanol Sensor (GM302B) - Humidity/Temperature Compensation
extern const float gm302b_rh_offset[4][13] PROGMEM;
extern const float gm302b_u2gas[2][11] PROGMEM;

// VOC Sensor (GM502B) - Humidity/Temperature Compensation
extern const float gm502b_rh_offset[4][13] PROGMEM;
extern const float gm502b_u2gas[2][9] PROGMEM;

// CO Sensor (GM702B) - Humidity/Temperature Compensation
extern const float gm702b_rh_offset[4][7] PROGMEM;
extern const float gm702b_u2gas[2][9] PROGMEM;

/**********************************
 *   WIFI SNIFFER CONFIGURATION   *
 **********************************/

// Channel Hopping Configuration
extern const int HOP_INTERVAL_MS;
extern const int CHANNEL_MIN;
extern const int CHANNEL_MAX;
extern const unsigned long PRINT_INTERVAL_MS;

// Session and Filter Thresholds
extern const uint32_t INACTIVITY_TIMEOUT_MS;
extern const uint32_t ACTIVE_WINDOW_MS;
extern const uint32_t FIXED_THRESHOLD_MS;
extern const uint32_t DEVICE_FORGET_MS;

// Device Table Size Limit
#define MAX_DEVICES 512

// WiFi Sniffer Data Structures
struct DeviceInfo {
    uint8_t mac[6];
    int lastRssi;
    uint32_t lastSeen;           // Timestamp in millis
    uint32_t firstSeen;          // When device was first detected
    uint32_t count;              // Number of packets seen
    int firstChannel;            // Channel where first seen
    uint32_t sessionStart;       // Session start time (0 if not in session)
    uint32_t cumulativeSeenMs;   // Total accumulated time from closed sessions
};

typedef struct {
    uint8_t mac[6];
    int8_t rssi;
    uint8_t channel;
    uint8_t frame_type;
    uint8_t frame_subtype;
    uint32_t ts;
} SniffMsg;

// WiFi Sniffer Global State
extern DeviceInfo devices[MAX_DEVICES];
extern int devicesCount;
extern portMUX_TYPE devicesMux;
extern QueueHandle_t pktQueue;
extern volatile uint32_t droppedPackets;
// ===== CONFIGURAZIONE =====
const int HOP_INTERVAL_MS = 200;
const int CHANNEL_MIN = 1;
const int CHANNEL_MAX = 13;
const unsigned long PRINT_INTERVAL_MS = 30000;

const uint32_t INACTIVITY_TIMEOUT_MS = 60 * 1000UL;
const uint32_t ACTIVE_WINDOW_MS = 120 * 1000UL;
const uint32_t FIXED_THRESHOLD_MS = 10 * 60 * 1000UL;
const uint32_t DEVICE_FORGET_MS = 24UL * 60 * 60 * 1000UL;

DeviceInfo devices[MAX_DEVICES];
int devicesCount = 0;
portMUX_TYPE devicesMux = portMUX_INITIALIZER_UNLOCKED;

static QueueHandle_t _pktQueue = NULL;
QueueHandle_t pktQueue = NULL;
volatile uint32_t droppedPackets = 0;

// channel hop control
static TaskHandle_t channelHopHandle = NULL;
static volatile bool channelHopShouldStop = false;

typedef void (*mqtt_disconnect_cb_t)();
// WiFi Sniffer Additional Configuration
typedef void (*mqtt_disconnect_cb_t)();
typedef void (*mqtt_reconnect_cb_t)();

extern mqtt_disconnect_cb_t mqttDisconnectCb;
extern mqtt_reconnect_cb_t mqttReconnectCb;
extern const unsigned long SWEEP_DURATION_MS;
extern SemaphoreHandle_t sweepDoneSem;
extern volatile bool monitorDone;
extern int num_devices_sniffed;
extern int avg_time_per_device;

/**********************************
 *     FUNCTION DECLARATIONS      *
 **********************************/

// ===== Utility Functions =====
int dir_wind_fix(int dire);
float round_float(float value);

// ===== EEPROM Management =====
void write_inside_eeprom(bool val, int addr);
void read_topic_eeprom();
void read_version_eeprom();
void write_conf_eeprom(bool b);
bool read_conf_eeprom();
bool read_wifi_eeprom();
void write_string_eeprom(char *c, int offset);
void write_string_eeprom(String c, int offset);
void write_low_eeprom(bool val);
bool read_low_eeprom();
void check_vergin_eeprom();
void delete_info_sensy();
void delete_wifi_settings();

// ===== I2C and Hardware Initialization =====
void init_i2c();

// ===== Multi-Gas Sensors =====
bool init_multigas();
void read_multigas();
float correct_gas_value(float u, float temp, float humidity, float *u_corr, size_t size);
float return_ppm_gas_value(float u, float *u2gas, size_t size);
float get_no2_ppm(uint32_t raw, float temp, float humidity);
float get_c2h5oh_ppm(uint32_t raw, float temp, float humidity);
float get_voc_ppm(uint32_t raw, float temp, float humidity);
float get_co_ppm(uint32_t raw, float temp, float humidity);
bool init_mics();
float read_mics(uint8_t gasTypes, const char *gasNames);

// ===== Ozone Sensor =====
bool init_ozone();
int16_t read_ozone();

// ===== Particulate Matter Sensors =====
bool init_pmsA003();
void read_pmsA003();
bool init_sps30();
bool read_sps30(float *pm1, float *pm2, float *pm10);
void print_sps30_values(float pm1, float pm2, float pm10);
bool init_sen55();
bool read_sen55();

// ===== CO2 Sensors =====
bool init_scd30();
bool read_scd30();
bool init_scd4x();
bool read_scd4x();

// ===== Light Sensor =====
bool init_luxometer();
float read_luxometer();

// ===== Sensor Diagnostics =====
void check_sensors_diagnostics();
void send_sensors_diagnostics();
float calibrate(float raw, float init, float dV, float ppm);

// ===== GPS =====
bool init_gps();

// ===== RTC and Time Management =====
void init_rtc();
int get_epoch();
int get_epoch_storage();
unsigned long get_epoch_ntp_server();
void set_rtc(int timestamp);
void set_timezone(String timezone);

// ===== WiFi and Network =====
bool connect_wifi_network();
void init_wifi();
void create_access_point();
void disconnect_access_point();
void get_mac_address();
String get_id_square();

// ===== MQTT Communication =====
void init_mqtt();
void connect_mqtt_client();
void loop_mqtt();
bool send_data_mqtt();
void read_message_received_mqtt(String &topic, String &payload);
void delete_message_received_mqtt();
void check_reply_ID();

// ===== OTA Updates =====
String get_header_value(String header, String headerName);
void check_update_OTA();
void exec_update_OTA();

// ===== Storage (SPIFFS and SD Card) =====
void init_spiffs();
String read_file_storage(fs::FS &fs, const char *path);
bool write_file_storage(fs::FS &fs, const char *path, const char *message);
void delete_file_storage(fs::FS &fs, const char *path);
void write_file_data(char *jsonString);
bool init_sd_card();
void send_data_from_storage(fs::FS &fs);
int get_count_data_saved(fs::FS &fs);
File find_bin_file(fs::FS &fs, const char *path);
File find_first_bin_file(fs::FS &fs, const char *directory, String &foundFilePath);
void updateFromFile(File updateBin, const char *filePath);

// ===== Button Management =====
void read_reset_button();
void debounce_delay();
void handle_button_press();
void handle_button_release();
bool check_short_press();
bool check_long_press();
void press_short_time_button();
void press_long_time_button();
void check_pressing_button();

// ===== Environmental Sensors (Modbus) =====
void read_anemometer();
bool check_soil_moisture();
void read_soil_moisture();

// ===== Relay Control =====
bool init_relay(int relayPin);

// ===== FreeRTOS Tasks =====
void loop_monitoring(void *pvParameters);
void loop_sniffer(void *pvParameters);
void loop_0_core(void *pv);
void loop_1_core(void *pv);

// ===== Utility Functions =====
bool find_arduino_devices();
bool get_nearest_data(const String &params);
void parse_response(const String &payload);
void process_token(const String &token);
String vector_to_encoded_json_array(const std::vector<String> &vec);
String get_list_wifi();

// ===== WiFi Sniffer API =====

/**
 * WiFi packet sniffer callback (ISR)
 * Registers with esp_wifi_set_promiscuous_rx_cb
 */
void IRAM_ATTR wifi_sniffer_packet(void* buf, wifi_promiscuous_pkt_type_t type);

/**
 * Initialize sniffer internals (queue, consumer task, printer task)
 * Call once during setup()
 */
void snifferInit();

/**
 * Start sniffer in single-channel mode
 * Useful for monitoring current channel while STA is connected
 * Does not start channel hopping
 */
void startSnifferSingleChannel();

/**
 * Stop the sniffer (disables promiscuous mode and callback)
 */
void stopSniffer();

/**
 * Start channel hopping task
 * Call startSnifferSingleChannel() first to enable receiver
 */
void startChannelHopTask();

/**
 * Stop channel hopping task safely
 */
void stopChannelHopTask();

/**
 * Perform a full sweep with time-slicing
 * - Temporarily disconnects STA (calls mqttDisconnect callback if registered)
 * - Enables promiscuous mode + channel hopping for sweepMs duration
 * - Stops sniffer and restores STA using saved credentials
 * - Calls mqttReconnect callback at the end if registered
 * 
 * WARNING: This function performs WiFi operations (stop/init) and can block
 * Call from a separate task if you don't want to block the main loop
 */
void doFullSweepAndReconnect(unsigned long sweepMs);

/**
 * Convert MAC address to string format (XX:XX:XX:XX:XX:XX)
 */
String macToString(const uint8_t *mac);

/**
 * Find device index in the devices array
 * Thread-safe when called with devicesMux or using findDeviceIndexLocked internally
 */
int findDeviceIndex(const uint8_t *mac);

#endif // MAIN_H

