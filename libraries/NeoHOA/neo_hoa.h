#pragma once

#include "neo_house.h"

// #define HOUSE_COLOR CRGB(255, 145, 25)

#define PARTY_TIME 8000  // 10s of house party time
#define PARTY_RATE 200   // how frequently to change lights during the party
#define PARTY_PROB 100   // probability of starting a party
#define PARTY_COOL 10000 // 30s of house party cooldown (before considering a new party)

#define POLICE_COOL 200  // 200ms before the police move to the next house
#define ARREST_TIME 2000 // 2s of arrest time
#define POLICE_HOUSE 22

class HOA
{
public:
        HOA(House* houses, int count)
        : m_houses(houses), m_count(count),
        m_partyTime(false), m_partyHouse(0),
        m_policeHouse(POLICE_HOUSE), m_partyDirection(1)
    {
    }


    void update(Adafruit_NeoPixel *leds)
    {
        if (m_partyTime)
        {
            if (m_policeHouse == m_partyHouse) // check if police reached the house
            {
                if (m_policeTimer.IsExpired())
                {

                    m_partyTime = false;
                    m_houses[m_partyHouse].setPolice(false);
                    m_houses[m_partyHouse].setParty(false);
                    m_houses[POLICE_HOUSE].setPolice(false);
                    m_partyTimer.Reset(random(PARTY_COOL));
                }
            }
            else if (m_policeTimer.IsExpired()) // move the police towards the party house
            {
                if (m_policeHouse != POLICE_HOUSE)
                {
                    m_houses[m_policeHouse].setPolice(false);
                }
                m_policeHouse += m_partyDirection;
                m_houses[m_policeHouse].setPolice(true);

                if (m_policeHouse == m_partyHouse)
                {
                    m_policeTimer.Reset(ARREST_TIME);
                }
                else
                {
                    m_policeTimer.Reset(POLICE_COOL);
                }
            }
        }
        else if (m_partyTimer.IsExpired())
        {
            auto partyTime = random(100) < PARTY_PROB;
            if (partyTime)
            {
                m_partyTimer.Reset(random(PARTY_TIME >> 1, PARTY_TIME));
                m_partyTime = true;

                int partyHouse = POLICE_HOUSE;
                while (partyHouse == POLICE_HOUSE)
                {
                    partyHouse = random(m_count);
                }

                m_partyHouse = partyHouse;
                m_houses[partyHouse].setParty(true);
                m_houses[POLICE_HOUSE].setPolice(true);

                m_policeHouse = POLICE_HOUSE;
                m_policeTimer.Reset(POLICE_COOL);
                m_partyDirection = POLICE_HOUSE < partyHouse ? 1 : -1;
            }
            else
            {
                m_partyTimer.Reset(random(PARTY_COOL));
            }
        }

        for (int i = 0; i < m_count; i++)
        {
            m_houses[i].update(leds);
        }
    }

private:
    House* m_houses;
    int m_count;
    bool m_partyTime;
    NuTimer m_partyTimer;
    int m_partyHouse;

    NuTimer m_policeTimer;
    int m_policeHouse;
    int m_partyDirection;
};