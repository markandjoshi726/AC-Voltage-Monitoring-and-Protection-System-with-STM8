/* Desktop regression checks. Never dereference physical device addresses. */
#include <assert.h>
#include <stdio.h>
#include "config.h"

static GPIO_TypeDef port_a;
#undef GPIOA
#define GPIOA (&port_a)
#define main stm8_firmware_main
#include "main.c"
#undef main

int main(void) {
    const uint8_t mask = RELAY1_PIN | RELAY2_PIN;
    unsigned int raw;
    uint16_t last = 0;
    for (raw = 0; raw <= 1023; ++raw) {
        uint16_t v = adc_to_vrms((uint16_t)raw);
        assert(v >= last);
        last = v;
        port_a.ODR = mask | PIN3;
        control_relays(v);
        assert((port_a.ODR & mask) ==
               (v < 240 ? RELAY2_PIN : v <= 245 ? RELAY1_PIN : 0));
        assert(port_a.ODR & PIN3);
    }
    assert(adc_to_vrms(0) == 0);
    assert(adc_to_vrms(1023) == 337);
    control_relays(239); assert((port_a.ODR & mask) == RELAY2_PIN);
    control_relays(240); assert((port_a.ODR & mask) == RELAY1_PIN);
    control_relays(245); assert((port_a.ODR & mask) == RELAY1_PIN);
    control_relays(246); assert((port_a.ODR & mask) == 0);
    puts("PASS: 1024 ADC inputs and four relay boundaries");
    return 0;
}
