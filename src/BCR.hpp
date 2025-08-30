#include <Arduino.h>

namespace BCR
{
    constexpr uint8_t INIT_BITS = 8;
    constexpr uint32_t INIT_MIN_MICROS = 800;
    constexpr uint32_t INIT_TIMEOUT_MICROS = 100U * 1000U; 

    constexpr uint8_t TRANSMISSION_LIMIT = 48;
    constexpr uint8_t TRANSMISSION_STOP_BITS = 20;

    constexpr uint8_t SENSOR_COUNT = 4;

    struct bcr_sensor
    {
        uint8_t address;

        bool connected;
        bool error;
        uint8_t radar;
        unsigned long last_update;
    };

    struct bcr_controller
    {
        bcr_sensor sensors[SENSOR_COUNT];

        int data_pin;
        bool data_train[TRANSMISSION_LIMIT];

        void init(int pin);
        int read();
    };

} // namespace BCR
