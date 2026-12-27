/* Desktop regression checks. Never dereference physical device addresses. */
#include <assert.h>
#include <stdio.h>
#include "config.h"

static GPIO_TypeDef port_a, port_b, port_c, port_d;
#undef GPIOB
#undef GPIOC
#undef GPIOD
#define GPIOB (&port_b)
#define GPIOC (&port_c)
#define GPIOD (&port_d)
#undef GPIOA
#define GPIOA (&port_a)
#define main stm8_firmware_main
#include "main.c"
#undef main

int main(void) {
    const uint8_t mask = RELAY1_PIN | RELAY2_PIN;
    unsigned int raw;
    uint16_t last = 0;
    gpio_init();
    assert(!(port_c.DDR & PIN4));
    assert(port_d.DDR & PIN3);
    for (raw = 0; raw < 256; ++raw) {
        set_segments((uint8_t)raw);
        unsigned observed = ((port_c.ODR >> 7) & 1u)
            | ((port_c.ODR >> 5) & 2u) | ((port_c.ODR >> 3) & 4u)
            | (port_c.ODR & 8u) | (port_b.ODR & 48u)
            | ((port_d.ODR & PIN3) << 3) | ((port_a.ODR & PIN3) << 4);
        assert(observed == (255u ^ raw));
    }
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
    puts("PASS: 256 segment patterns, 1024 ADC inputs and four relay boundaries");
    return 0;
}
