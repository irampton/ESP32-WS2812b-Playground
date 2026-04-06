#include <Arduino.h>
#include "led_strip.h"
#include "configure_led.h"

#define NUM_LEDS 64
#define DATA_PIN 1

static led_strip::led_strip_handle_t strip;
static uint16_t current_index = 0;

static void hsv_to_rgb(uint8_t hue, uint8_t sat, uint8_t val, uint8_t *r, uint8_t *g, uint8_t *b) {
    if (sat == 0) {
        *r = val;
        *g = val;
        *b = val;
        return;
    }

    uint8_t region = hue / 43;
    uint8_t remainder = (hue - (region * 43)) * 6;

    uint8_t p = (uint8_t)((val * (255 - sat)) >> 8);
    uint8_t q = (uint8_t)((val * (255 - ((sat * remainder) >> 8))) >> 8);
    uint8_t t = (uint8_t)((val * (255 - ((sat * (255 - remainder)) >> 8))) >> 8);

    switch (region) {
        case 0:
            *r = val; *g = t; *b = p;
            break;
        case 1:
            *r = q; *g = val; *b = p;
            break;
        case 2:
            *r = p; *g = val; *b = t;
            break;
        case 3:
            *r = p; *g = q; *b = val;
            break;
        case 4:
            *r = t; *g = p; *b = val;
            break;
        default:
            *r = val; *g = p; *b = q;
            break;
    }
}

static void draw_rainbow(uint8_t hue_offset) {
    for (uint16_t i = 0; i < NUM_LEDS; i++) {
        uint8_t hue = (uint8_t)(hue_offset + (i * 256 / NUM_LEDS));
        uint8_t r, g, b;
        hsv_to_rgb(hue, 255, 255, &r, &g, &b);
        led_strip::led_strip_set_pixel(strip, i, r, g, b);
    }
    led_strip::led_strip_refresh(strip);
}

void setup() {
    strip = led_strip::configure_led(
        DATA_PIN,
        NUM_LEDS,
        led_strip::LED_MODEL_WS2812,
        led_strip::LED_PIXEL_FORMAT_GRB
    );
}

void loop() {
    draw_rainbow((uint8_t)current_index);
    current_index = (current_index + 1) % 256;
    vTaskDelay(pdMS_TO_TICKS(10));
    //delay(500);
}
