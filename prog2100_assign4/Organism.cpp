// PROG2100 Assignment 4 - Zombies v4.0
// Organism: shared position, neighbour lookup, random target pick

#include "Organism.h"
#include "City.h"

#include <algorithm>

Organism::Organism() : x( 0 ), y( 0 ), size( GRIDSIZE ), moved( false ), city( nullptr )
{
}

Organism::Organism( City *city, int size ) : x( 0 ), y( 0 ), size( size ), moved( false ), city( city )
{
}

Organism::Organism( City *city, int x, int y ) : x( x ), y( y ), size( GRIDSIZE ), moved( false ), city( city )
{
}

Organism::~Organism()
{
}

// N, S, E, W (+ diagonals if flagged), in bounds only
vector<Cell> Organism::adjacent( bool diagonal ) const
{
    vector<Cell> cells;
    for ( int dx = -1; dx <= 1; dx++ )
    {
        for ( int dy = -1; dy <= 1; dy++ )
        {
            if ( dx == 0 && dy == 0 ) continue;                 // self
            if ( !diagonal && dx != 0 && dy != 0 ) continue;    // no diagonals
            int nx = x + dx;
            int ny = y + dy;
            if ( nx >= 0 && nx < size && ny >= 0 && ny < size ) // enclosed grid
            {
                cells.push_back( { nx, ny } );
            }
        }
    }
    return cells;
}

// relocate pointer, clear old cell
void Organism::moveTo( int newX, int newY )
{
    city->setOrganism( nullptr, x, y );
    city->setOrganism( this, newX, newY );
}

// unbiased pick: shuffle valid targets
Cell Organism::pickRandom( vector<Cell> &targets )
{
    shuffle( targets.begin(), targets.end(), City::rng() );
    return targets.front();
}

bool Organism::hasMoved() const
{
    return moved;
}

void Organism::setMoved( bool value )
{
    moved = value;
}

void Organism::setPosition( int newX, int newY )
{
    x = newX;
    y = newY;
}

// type char, or dash if empty
ostream& operator<<( ostream &output, Organism *organism )
{
    output << ( organism ? organism->getType() : SPACE_CH );
    return output;
}
