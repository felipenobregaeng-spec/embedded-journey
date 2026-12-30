#include <Arduino.h>
#include <stdint.h>
#include <assert.h>
#include <stdio.h>


#define SET_BIT(reg, n)    ((reg) |= (1U << (n)))
#define CLEAR_BIT(reg, n)  ((reg) &= ~(1U << (n)))
#define TOGGLE_BIT(reg, n) ((reg) ^= (1U << (n)))
#define CHECK_BIT(reg, n)  (((reg) >> (n)) & 1U)

static const uint8_t LED_PINS[4] = {18, 19, 21, 22};

typedef struct
{
  volatile uint32_t OUT;
  volatile uint32_t OUT_W1TS;
  volatile uint32_t OUT_W1TC;
  uint32_t          RESERVED[5];
  volatile uint32_t ENABLE_W1TS;
} gpio_out_regs;

#define GPIO_OUT ((gpio_out_regs *)0x3FF44004U)

//sets the bit masks
static uint32_t pins_mask(uint8_t value)
{
    uint32_t mask = 0;
    for (uint8_t i = 0; i < 4; i++) {
      if(CHECK_BIT(value,i))
      {
        mask = SET_BIT(mask, LED_PINS[i]);
      }

    }
    return mask;
}

static void gpio_set(uint8_t pin) 
{
    GPIO_OUT->OUT_W1TS = (1U << pin);
}

static void gpio_clear(uint8_t pin) 
{
    GPIO_OUT->OUT_W1TC = (1U << pin);
}

static void gpio_toggle(uint8_t pin) 
{
    /*checks current state of defined pin*/
    if (CHECK_BIT(GPIO_OUT->OUT, pin)) {
        gpio_clear(pin);
    } else {
        gpio_set(pin);
    }
}

static void leds_write_reg(uint8_t value)
{
    uint32_t on  = pins_mask(value);
    uint32_t all = pins_mask(0x0F);
    
    GPIO_OUT->OUT_W1TC = all & ~on; //turns off all leds that must stay off
    GPIO_OUT->OUT_W1TS = on;  //turns on leds that must light up
}

void setup() {
    Serial.begin(115200);
    for (uint8_t i = 0; i < 4; i++) {
        pinMode(LED_PINS[i], OUTPUT);
    }

    run_gpio_benchmark();
}

void loop() {
    static uint8_t loops = 0;
    while (loops <= 32) {
        static uint8_t counter = 0;
        leds_write_reg(counter);
        Serial.printf("dec=%u hex=0x%02X\n", counter, counter);
        counter = (counter + 1) & 0x0F;
        loops++;
        delay(500);
    }
}

