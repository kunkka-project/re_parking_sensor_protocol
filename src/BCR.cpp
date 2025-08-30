#include "BCR.hpp"

void BCR::bcr_controller::init(int pin)
{
    data_pin = pin;

    pinMode(data_pin, INPUT);

    for(size_t i = 0; i < SENSOR_COUNT; i++)
    {
        sensors[i].address = i;
        sensors[i].connected = false;
        sensors[i].error = false;
        sensors[i].radar = 0;
        sensors[i].last_update = millis();
    }
}

int BCR::bcr_controller::read()
{
    auto pulse_width = 0UL;

    // Wait for init sequence
    for(;;)
    {
        auto init = pulseIn(data_pin, HIGH, INIT_TIMEOUT_MICROS);

        if(init == 0)
        {
            // No init sequence
            return -1;
        }

        if(init < INIT_MIN_MICROS)
        {
            // Omit short pulses that do not look like init sequence
            continue;
        }

        pulse_width = init / INIT_BITS;
        break;
    }

    auto read_bits = 0UL;
    auto read_nulls = 0UL;

    for(size_t i = 0; i < TRANSMISSION_LIMIT; i++)
        data_train[i] = 0;
    
    // Read transmission
    for(;;)
    {
        auto bit = digitalRead(data_pin);

        data_train[read_bits] = bit;

        if(!bit)
        {
            read_nulls++;

            if(read_nulls >= TRANSMISSION_STOP_BITS)
            {
                // Stop reached
                break;
            }
        } else {
            read_nulls = 0;
        }

        read_bits++;

        if(read_bits >= TRANSMISSION_LIMIT)
        {
            // Limit reached
            break;
        }

        delayMicroseconds(pulse_width);
    }

    // Get transmission variables
    const auto address = (int)data_train[18] + ((int)data_train[21] << 1);
    const bool connection = !data_train[43];
    const bool radar_bits[] = {
        data_train[26],
        data_train[29],
        data_train[31],
        data_train[33]
    };

    // Parse variables
    uint8_t radar = 0;
    bool error = false;

    if(radar_bits[0])
        radar = 3;
    else if(radar_bits[1])
        radar = 2;
    else if(radar_bits[2])
        radar = 1;
    else if(radar_bits[3])
        radar = 0;
    else
        error = true;

    // Store state
    for(size_t i = 0; i < SENSOR_COUNT; i++)
    {
        if(sensors[i].address == address)
        {
            sensors[i].connected = connection;
            sensors[i].error = error;
            sensors[i].radar = radar;
            sensors[i].last_update = millis();

            return i;
        }
    }

    return 0;
}