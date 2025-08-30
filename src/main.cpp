#include "BCR.hpp"

BCR::bcr_controller bcr;

void setup()
{
    // Set up data pin
    bcr.init(6);
    
    Serial.begin(115200);
    Serial.print("# Boot complete\n");
}

void loop()
{
    // Read next transmission
    auto id = bcr.read();

    // If transmission did not occur in a predefined time
    if(id == -1)
    {
        Serial.print("# Init sequence has not been detected!\n");
        Serial.print("ERR NOINIT\n");
        delay(1);
        return;
    }

    // Send raw transmission frame
    Serial.print("READ ");

    for(size_t i = 0; i < BCR::TRANSMISSION_LIMIT; i++)
    {
        Serial.write(bcr.data_train[i] ? '1' : '0');
    }

    Serial.write('\n');

    // Send updated sensor state
    // Format: SENSOR <address> <connected 0|1> <error 0|1> <radar 0-3>
    Serial.print("SENSOR ");
    Serial.print(bcr.sensors[id].address);
    Serial.write(' ');
    Serial.write(bcr.sensors[id].connected ? '1' : '0');
    Serial.write(' ');
    Serial.write(bcr.sensors[id].error ? '1' : '0');
    Serial.write(' ');
    Serial.print(bcr.sensors[id].radar);
    Serial.write('\n');
}