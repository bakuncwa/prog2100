// PROG2100 Assignment 4 - Zombies v4.0
// Human: prey subclass, move + recruit (non-diagonal)

#ifndef _HUMAN_H
#define _HUMAN_H

#include "Organism.h"

class Human : public Organism
{
private:
    int recruitCounter;     // steps survived since last recruit

    vector<Cell> emptyCells() const;    // empty N, S, E, W targets
    void move();
    void recruit();

public:
    Human( City *city, int x, int y );
    ~Human() override;

    void turn() override;
    char getType() const override;
    int getColor() const override;
};

#endif
