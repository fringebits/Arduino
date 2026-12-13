#include "neo_house.h"

#define DATA_PIN      7  	// this is the data pin connected to the LED strip.  If using WS2801 you also need a clock pin
#define NUM_LIGHTS  250	// change this for the number of LEDs in the strip

// Create an instance of the Adafruit_NeoPixel class called "leds".
// RGB color order, 800 KHz
Adafruit_NeoPixel all_leds = Adafruit_NeoPixel( NUM_LIGHTS, DATA_PIN, NEO_RGB + NEO_KHZ800 );

#define NUM_HOUSES  26
#define FIRST_HOUSE 0
#define COUNT_HOUSE NUM_HOUSES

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

void update_houses(Adafruit_NeoPixel* leds, House* houses, int count)
{
    leds->clear();
    int last_house = min(count, FIRST_HOUSE + COUNT_HOUSE);

    for(int ii=FIRST_HOUSE; ii < last_house; ii++)
    {
        houses[ii].update(leds);
    }

    leds->show();
}

void update_leds(Adafruit_NeoPixel* leds)
{
    leds->clear();
    static int index = 0;

    index = (index + 1) % NUM_LIGHTS;

#define HOUSE_COLOR CRGB(255, 145, 25)

    leds->setPixelColor(index, HOUSE_COLOR);
    
    leds->show();

    delay(100);
}

void setup_houses(Adafruit_NeoPixel* leds, House* houses, int count)
{
    leds->begin();
    update_houses(leds, houses, count);
}

void setup()
{
    Serial.begin(9600); // 57600);  // print for debug
    Serial.println("setup()");
    setup_houses(&all_leds, all_houses, NUM_HOUSES);
    all_houses[0].set_debug_mode(true);
}

void loop()
{
    update_houses(&all_leds, all_houses, NUM_HOUSES);
}
