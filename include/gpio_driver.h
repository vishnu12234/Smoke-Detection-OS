
#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H

#include <Arduino.h>

// GPIO pin definitions
#define SMOKE_SENSOR 34
#define RED_LED 25
#define GREEN_LED 26
#define BUZZER 27

// Initialize GPIO pins
void gpio_init()
{
    pinMode(SMOKE_SENSOR, INPUT);
    pinMode(RED_LED, OUTPUT);
    pinMode(GREEN_LED, OUTPUT);
    pinMode(BUZZER, OUTPUT);
}

// Read smoke sensor
int gpio_read_sensor()
{
    return analogRead(SMOKE_SENSOR);
}

// Control alarm
void gpio_alarm_on()
{
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, HIGH);
}

// Normal condition
void gpio_alarm_off()
{
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);
}

#endif
