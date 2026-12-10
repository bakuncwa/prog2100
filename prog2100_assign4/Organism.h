// PROG2100 Assignment 4 - Zombies v4.0
// Organism: abstract base class, pure virtual turn()

#ifndef _Organism_H
#define _Organism_H

#include <iostream>
#include <vector>

using namespace std;

class City;

// grid coordinate
struct Cell
{
    int x;
    int y;
};

class Organism
{
protected:
    int x;
    int y;
    int size;       // grid bound
    bool moved;     // once-per-turn flag
    City *city;

    vector<Cell> adjacent( bool diagonal ) const;   // in-bound neighbours
    void moveTo( int newX, int newY );
    static Cell pickRandom( vector<Cell> &targets ); // shuffle, take front

public:
    Organism();
    Organism( City *city, int size );
    Organism( City *city, int x, int y );
    virtual ~Organism();

    virtual void turn() = 0;            // late-bound per subclass
    virtual char getType() const = 0;   // ASCII type id
    virtual int getColor() const = 0;   // console color

    bool hasMoved() const;
    void setMoved( bool value );
    void setPosition( int newX, int newY );

    friend ostream& operator<<( ostream &output, Organism *organism );
};

#endif
