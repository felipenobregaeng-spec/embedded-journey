#include <Arduino.h>
#include <stdint.h>

#define SET_BIT(reg, n)    ((reg) |=  (1U << (n)))
#define CLEAR_BIT(reg, n)  ((reg) &= ~(1U << (n)))
#define TOGGLE_BIT(reg, n) ((reg) ^= (1U << (n)))
#define CHECK_BIT(reg, n)  (((reg) >> (n)) & 1U)

static const uint8_t LED_PINS[4] = {18, 19, 21, 22};

static void leds_write(uint8_t value)
{
    for (uint8_t i = 0; i < 4; i++) {
        digitalWrite(LED_PINS[i], CHECK_BIT(value, i) ? HIGH : LOW);
    }
}

void setup()
{
    Serial.begin(115200);
    for (uint8_t i = 0; i < 4; i++) {
        pinMode(LED_PINS[i], OUTPUT);
    }
}

void loop()
{
    static uint8_t counter = 0;

    leds_write(counter);
    Serial.printf("dec=%u hex=0x%02X\n", counter, counter);

    counter = (counter + 1) & 0x0F;
    delay(500);
}