
#include <Arduino.h>
#include "gpio_driver.h"

// Smoke detection threshold
#define SMOKE_THRESHOLD 2000

void setup()
{
    Serial.begin(115200);

    // Initialize GPIO
    gpio_init();

    // Start in normal condition
    gpio_alarm_off();

    Serial.println("Smoke Detection System Started");
}

void loop()
{
    // Read smoke sensor
    int smokeValue = gpio_read_sensor();

    Serial.print("Smoke Sensor Value: ");
    Serial.println(smokeValue);

    // Check smoke level
    if (smokeValue > SMOKE_THRESHOLD)
    {
        Serial.println("WARNING! SMOKE DETECTED!");

        gpio_alarm_on();
    }
    else
    {
        Serial.println("Air is Normal");

        gpio_alarm_off();
    }

    delay(500);
}
