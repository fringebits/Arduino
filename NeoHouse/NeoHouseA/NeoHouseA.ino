#include <EEPROM.h>

#include "neo_hoa.h"

#define DATA_PIN      7  	// this is the data pin connected to the LED strip.  If using WS2801 you also need a clock pin
#define NUM_LIGHTS  250	// change this for the number of LEDs in the strip

// Create an instance of the Adafruit_NeoPixel class called "leds".
// RGB color order, 800 KHz
Adafruit_NeoPixel all_leds = Adafruit_NeoPixel( NUM_LIGHTS, DATA_PIN, NEO_RGB + NEO_KHZ800 );

#define NUM_HOUSES  26

House all_houses[NUM_HOUSES] = {
    House(  9, 2), 
    House( 15, 2),
    House( 21, 2),

    House( 36, 2),   
    House( 43, 2),
    House( 50, 2),

    House( 62, 2),
    House( 70, 2),  
    House( 77, 2),
    House( 82, 2), // lighthoues

    ///

    House( 94, 2), // winery
    House(102, 2), // toystore
    House(110, 2),

    House(124, 2),
    House(130, 2),
    House(137, 2),
    
    ///

    House(151, 2),
    House(155, 2),
    House(161, 2), // gift shop
    House(167, 2),

    House(180, 2),
    House(186, 3),
    House(191, 2),
    House(198, 2),

    House(211, 3),
    House(222, 3),
};

HOA hoa = HOA(all_houses, NUM_HOUSES);

void update_hoa(Adafruit_NeoPixel* leds) {
    leds->clear();

    hoa.update(leds);

    leds->show();
}

void setup_houses(Adafruit_NeoPixel* leds)
{
    leds->begin();
    update_hoa(leds);
}

void seed_random() {
    uint32_t seed;
    // value saved by previous start
    EEPROM.get(0, seed);

    for (int i = 0; i < 16; i++) {
        seed = seed * 31 + analogRead(A0);
    }

    randomSeed(seed);
    // set new random for next time
    EEPROM.put(0, (uint32_t)random());
}

void setup()
{
    // print for debug
    // Serial.begin(57600);  

    // randomizes seed by a read of voltage
    seed_random();

    setup_houses(&all_leds);
}

void loop()
{
    update_hoa(&all_leds);
}