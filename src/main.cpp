#include <Arduino.h>

namespace {
constexpr uint32_t kBlinkIntervalMs = 500;
constexpr uint8_t kLedPin = LED_BUILTIN;  // placeholder; board HAL comes later
}  // namespace

void setup() {
    Serial.begin(115200);
    pinMode(kLedPin, OUTPUT);
    Serial.println("esp-multitool: hello");
}

void loop() {
    static bool on = false;
    on = !on;
    digitalWrite(kLedPin, on);
    delay(kBlinkIntervalMs);
}
