#pragma once

#include <Adafruit_NeoPixel.h>
#include "nu_range.h"
#include "nu_color.h"
#include "nu_timer.h"

#define HOUSE_COLOR CRGB(255, 145, 25)

#define PARTY_TIME   8000  // 10s of house party time
#define PARTY_RATE    200  // how frequently to change lights during the party
#define PARTY_PROB         80  // probability of starting a party
#define PARTY_MIN_COOL   1000  // min house party cooldown (before considering a new party)
#define PARTY_MAX_COOL  30000  // max house party cooldown (before considering a new party)
#define MAX_PARTIES         5  // max

#define POLICE_RATE 100

#define NUM_PARTY_COLORS 10
static uint32_t PartyColors[NUM_PARTY_COLORS] =
    {
        COLOR_RED,
        COLOR_GREEN,
        COLOR_BLUE,
        COLOR_AQUA,
        COLOR_YELLOW,
        COLOR_ORANGE,
        COLOR_GREEN_DARK,
        COLOR_GREEN_SPRING,
        COLOR_BLUE_ROYAL,
        COLOR_PINK_HOT};

static uint32_t PoliceColors[2] =
    {
        COLOR_RED,
        COLOR_BLUE};

static int32_t num_parties = 0;

class House : public NuRange
{
public:
    House(int _start = 0, int _count = 0, uint32_t _color = HOUSE_COLOR)
        : NuRange(_start, _count), m_color(_color), m_partyMode(false), m_arrested(true)
        , m_debugMode(false)
    {
        set_party_mode(false);
    }

    void set_debug_mode(bool debugMode)
    {
        m_debugMode = debugMode;
        m_partyDelay.SetDebug(debugMode);
    }
    void set_party_mode(bool partyMode)
    {
        if (partyMode)
        {
            m_partyTimer.Reset(random(PARTY_TIME>>1, PARTY_TIME));
            if (!m_partyMode)
            {
                num_parties++;
            }
        }
        else
        {
            m_partyTimer.Reset(random(PARTY_MIN_COOL, PARTY_MAX_COOL));
            if (m_partyMode)
            {
                num_parties--;
            }
        }
        
        m_partyMode = partyMode;
        m_arrested = !partyMode;		
    }

    void update(Adafruit_NeoPixel* leds)
    {
        
        if (m_policeMode)
        {
            police(leds);
            return;
        }
        
        if (m_partyMode || !m_arrested)
        {
            house_party(leds);
            return;
    {

        if (m_policeMode)
        {
            police(leds);
            return;
        }
		
		if (m_partyMode || !m_arrested)
		{
			house_party(leds);
			return;
		}
	
        if (m_debugMode)
        {
            if (m_partyDelay.IsExpired())
            {
                m_debugColor += 1; //(m_debugColor + 1) % NUM_PARTY_COLORS;
                m_color = PartyColors[m_debugColor % NUM_PARTY_COLORS];
                m_partyDelay.Reset(1000);
                Serial.print("Debug house: ");
                Serial.println(m_debugColor);
        }
		
        // default - just light the houses
        house_lights(leds);
    }

        if (!m_partyMode)
        {
            // default - just light the houses
            house_lights(leds);

            if (m_partyTimer.IsExpired())
            {
                // roll the dice to see if we should start a party
                auto doParty = (num_parties < MAX_PARTIES) && (random(100) < PARTY_PROB);
                set_party_mode(doParty);
            }
            return;
        }


    void setPolice(bool police)
    {
        m_lastPolice = 0;
        m_policeMode = police;
    }

private:
    void house_lights(Adafruit_NeoPixel *leds)
    {
        for (int jj = 0; jj < m_count; jj++)
        {
            leds->setPixelColor(m_start + jj, m_color);
        }
    }

    void house_party(Adafruit_NeoPixel *leds)
    {
        if (m_partyDelay.IsExpired())
        {
            m_partyDelay.Reset(PARTY_RATE);

            for (int jj = 0; jj < m_count; jj++)
            {
                auto c = PartyColors[random(NUM_PARTY_COLORS)];
                leds->setPixelColor(m_start + jj, c);
            }
        }
    }

    void police(Adafruit_NeoPixel *leds)
    {
        auto c = PoliceColors[(m_lastPolice) % 2];

        if (m_partyDelay.IsExpired())
        {
            c = PoliceColors[(++m_lastPolice) % 2];
            m_partyDelay.Reset(POLICE_RATE);
        }

        for (int jj = 0; jj < m_count; jj++)
        {
            leds->setPixelColor(m_start + jj, c);
        }
    }

    uint32_t m_last_color;
    uint32_t m_color;
	int m_lastPolice;
	
    bool     m_debugMode;
    bool m_partyMode;
    bool m_arrested;
    bool m_policeMode;
    NuTimer m_partyTimer;
    NuTimer m_partyDelay; // delay between
};
