#include <Arduino.h>
#include <stdint.h>
#include "soc/gpio_struct.h"
#include "hal/gpio_ll.h"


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
    uint32_t current_out = GPIO.out; // Read all GPIO 0-31 output states at once
    uint8_t value = 0;

    // 1. Reconstruct the current 4-bit value from the GPIO pins
    for (uint8_t i = 0; i < 4; i++) {
        if (CHECK_BIT(current_out, LED_PINS[i])) {
            SET_BIT(value, i);
        }
    }

    // 2. Print the current hardware state
    Serial.printf("dec=%2u hex=0x%02X bin=%u%u%u%u\n",
                  value, value,
                  CHECK_BIT(value, 3), CHECK_BIT(value, 2),
                  CHECK_BIT(value, 1), CHECK_BIT(value, 0));

    // 3. Increment (0 -> 15 -> 0) and write back to registers
    value = (value + 1) & 0x0F;
    leds_write(value);

    delay(500);
}
