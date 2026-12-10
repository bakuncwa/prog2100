// PROG2100 Assignment 4 - Zombies v4.0
// City: grid of Organism pointers, buildings, step passes, printing

#ifndef _CITY_H
#define _CITY_H

#include <iostream>
#include <random>
#include "GameSpecs.h"

using namespace std;

class Organism;

class City
{
protected:
    Organism *grid[GRIDSIZE][GRIDSIZE];
    bool building[GRIDSIZE][GRIDSIZE];   // human-only safe cells
    int generation;

    void placeBuildings();
    void populate();

public:
    City();
    virtual ~City();
    City( const City & ) = delete;              // owns organisms, no copy
    City &operator=( const City & ) = delete;

    Organism *getOrganism( int x, int y );
    void setOrganism( Organism *organism, int x, int y );
    void replace( Organism *organism, int x, int y );   // delete old occupant
    bool isEmpty( int x, int y ) const;
    bool isBuilding( int x, int y ) const;
    int getGeneration() const;

    void step();                // pass 1: all organism actions
    void reset();               // pass 2: clear moved flags
    int countType( char type ); // pass 3: population count
    friend ostream& operator<<( ostream &output, City &city );  // pass 4: display

    void col( int c );          // console color

    static mt19937 &rng();  // shared seeded engine
};

#endif
