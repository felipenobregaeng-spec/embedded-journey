#define TEST_PIN   18U
#define ITERATIONS 100000UL

void run_gpio_benchmark() {
    pinMode(TEST_PIN, OUTPUT);

    uint32_t t0 = micros();
    for (uint32_t i = 0; i < ITERATIONS; i++) {
        digitalWrite(TEST_PIN, HIGH);
        digitalWrite(TEST_PIN, LOW);
    }
    uint32_t t_digitalwrite = micros() - t0;

    t0 = micros();
    for (uint32_t i = 0; i < ITERATIONS; i++) {
        gpio_set(TEST_PIN);
        gpio_clear(TEST_PIN);
    }
    uint32_t t_register = micros() - t0;

    float speedup = (float)t_digitalwrite / (float)t_register;

    Serial.println("=== Benchmark: 100.000 cycles HIGH/LOW (GPIO 18) ===");
    Serial.printf("digitalWrite():      %lu us\n", t_digitalwrite);
    Serial.printf("Registers (W1T): %lu us\n", t_register);
    Serial.printf("Rate (Speedup): %.2fx faster\n", speedup);
}
