// PROG2100 Assignment 4 - Zombies v4.0
// Zombie: predator subclass, move/eat + breed + starve (diagonal)

#ifndef _ZOMBIE_H
#define _ZOMBIE_H

#include "Organism.h"

class Zombie : public Organism
{
private:
    int breedCounter;       // steps since last conversion
    int starveCounter;      // steps since last meal

    vector<Cell> humanCells() const;    // reachable humans, 8 directions
    vector<Cell> emptyCells() const;    // empty street cells, 8 directions
    void moveEat();
    void breed();
    void starve();

public:
    Zombie( City *city, int x, int y );
    ~Zombie() override;

    void turn() override;
    char getType() const override;
    int getColor() const override;
};

#endif
