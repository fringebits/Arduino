#pragma once

#include "neo_house.h"

// #define HOUSE_COLOR CRGB(255, 145, 25)

#define PARTY_TIME 8000  // 8s of house party time
#define PARTY_PROB 80   // probability of starting a party
#define PARTY_COOL 10000 // 10s of house party cooldown (before considering a new party)

#define POLICE_COOL 200  // 200ms before the police move to the next house
#define ARREST_TIME 2000 // 2s of arrest time
#define POLICE_HOUSE 22

/*
TODO
 - Party house can have a chance of going dark before the police get there
 - Multiple parties police can go to
 - Change speed of police officer
 - Block parties
*/

class HOA
{
public:
    HOA(House* houses, int count)
    : m_houses(houses), m_count(count),
    m_isParty(false), m_partyHouse(0),
    m_policeHouse(POLICE_HOUSE), m_partyDirection(1) {}

    void update(Adafruit_NeoPixel *leds)
    {
        if (m_isParty)
        {
            if (m_policeHouse == m_partyHouse) // check if police reached the house
            {
                if (m_policeTimer.IsExpired())
                {
                    this->stop_chase();
                }
            }
            else if (m_policeTimer.IsExpired()) // move the police towards the party house
            {
                if (m_policeHouse != POLICE_HOUSE)
                {
                    m_houses[m_policeHouse].set_police(false);
                }
                m_policeHouse += m_partyDirection;
                m_houses[m_policeHouse].set_police(true);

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
                // find available party house
                int partyHouse = POLICE_HOUSE;
                while (partyHouse == POLICE_HOUSE)
                {
                    partyHouse = random(m_count);
                }

                this->start_chase(partyHouse);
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
    bool m_isParty;
    NuTimer m_partyTimer;
    int m_partyHouse;

    NuTimer m_policeTimer;
    int m_policeHouse;
    int m_partyDirection;

    void start_chase(int partyHouse) {
        m_partyTimer.Reset(random(PARTY_TIME >> 1, PARTY_TIME));
        m_isParty = true;
        m_partyHouse = partyHouse;

        m_houses[partyHouse].set_party(true);
        m_policeHouse = POLICE_HOUSE;
        m_houses[POLICE_HOUSE].set_police(true);
        m_policeTimer.Reset(POLICE_COOL);
        m_partyDirection = POLICE_HOUSE < partyHouse ? 1 : -1;
    }

    void stop_chase() {
        m_partyTimer.Reset(random(PARTY_COOL));
        m_isParty = false;

        m_houses[m_partyHouse].set_police(false);
        m_houses[m_partyHouse].set_party(false);
        m_houses[POLICE_HOUSE].set_police(false);
    }
};