// PROG2100 Assignment 4 - Zombies v4.0
// City: setup, turn/reset/count passes, colored output

#include "City.h"
#include "Organism.h"
#include "Human.h"
#include "Zombie.h"

#include <algorithm>
#include <chrono>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

City::City() : generation( 0 )
{
    for ( int x = 0; x < GRIDSIZE; x++ )
    {
        for ( int y = 0; y < GRIDSIZE; y++ )
        {
            grid[x][y] = nullptr;
            building[x][y] = false;
        }
    }
    placeBuildings();
    populate();
}

// free all organisms
City::~City()
{
    for ( int x = 0; x < GRIDSIZE; x++ )
    {
        for ( int y = 0; y < GRIDSIZE; y++ )
        {
            delete grid[x][y];
        }
    }
}

// clock-seeded engine (shuffle demo)
mt19937 &City::rng()
{
    static mt19937 engine( (unsigned) chrono::system_clock::now().time_since_epoch().count() );
    return engine;
}

// one building centred per quadrant
void City::placeBuildings()
{
    if ( !BUILDINGS_ON ) return;

    int half = GRIDSIZE / 2;
    int offset = ( half - BUILDING_SIZE ) / 2;
    for ( int qx = 0; qx < 2; qx++ )
    {
        for ( int qy = 0; qy < 2; qy++ )
        {
            for ( int i = 0; i < BUILDING_SIZE; i++ )
            {
                for ( int j = 0; j < BUILDING_SIZE; j++ )
                {
                    building[qx * half + offset + i][qy * half + offset + j] = true;
                }
            }
        }
    }
}

// zombies spread across quadrants (anti-bias), humans random
void City::populate()
{
    int half = GRIDSIZE / 2;
    vector<int> quadrants = { 0, 1, 2, 3 };
    shuffle( quadrants.begin(), quadrants.end(), rng() );   // random quadrant for extras

    for ( int i = 0; i < ZOMBIE_STARTCOUNT; i++ )
    {
        int q = quadrants[i % 4];
        int startX = ( q / 2 ) * half;
        int startY = ( q % 2 ) * half;

        vector<Cell> open;
        for ( int x = startX; x < startX + half; x++ )
        {
            for ( int y = startY; y < startY + half; y++ )
            {
                if ( isEmpty( x, y ) && !isBuilding( x, y ) ) open.push_back( { x, y } );
            }
        }
        if ( open.empty() ) continue;
        shuffle( open.begin(), open.end(), rng() );
        setOrganism( new Zombie( this, open[0].x, open[0].y ), open[0].x, open[0].y );
    }

    vector<Cell> open;
    for ( int x = 0; x < GRIDSIZE; x++ )
    {
        for ( int y = 0; y < GRIDSIZE; y++ )
        {
            if ( isEmpty( x, y ) ) open.push_back( { x, y } );
        }
    }
    shuffle( open.begin(), open.end(), rng() );
    for ( int i = 0; i < HUMAN_STARTCOUNT && i < (int) open.size(); i++ )
    {
        setOrganism( new Human( this, open[i].x, open[i].y ), open[i].x, open[i].y );
    }
}

Organism *City::getOrganism( int x, int y )
{
    return grid[x][y];
}

// place pointer, sync position; no delete
void City::setOrganism( Organism *organism, int x, int y )
{
    grid[x][y] = organism;
    if ( organism ) organism->setPosition( x, y );
}

// swap occupant, delete old
void City::replace( Organism *organism, int x, int y )
{
    Organism *old = grid[x][y];
    setOrganism( organism, x, y );
    delete old;
}

bool City::isEmpty( int x, int y ) const
{
    return grid[x][y] == nullptr;
}

bool City::isBuilding( int x, int y ) const
{
    return building[x][y];
}

int City::getGeneration() const
{
    return generation;
}

// PASS 1: turn, shuffled cell order (no scan bias), late binding
void City::step()
{
    static vector<Cell> order;
    if ( order.empty() )
    {
        for ( int x = 0; x < GRIDSIZE; x++ )
        {
            for ( int y = 0; y < GRIDSIZE; y++ )
            {
                order.push_back( { x, y } );
            }
        }
    }
    shuffle( order.begin(), order.end(), rng() );

    for ( const Cell &cell : order )
    {
        Organism *organism = grid[cell.x][cell.y];
        if ( organism && !organism->hasMoved() )
        {
            organism->turn();   // polymorphic: Human::turn / Zombie::turn
        }
    }
    generation++;
}

// PASS 2: clear moved flags
void City::reset()
{
    for ( int x = 0; x < GRIDSIZE; x++ )
    {
        for ( int y = 0; y < GRIDSIZE; y++ )
        {
            if ( grid[x][y] ) grid[x][y]->setMoved( false );
        }
    }
}

// PASS 3: count by type char
int City::countType( char type )
{
    int count = 0;
    for ( int x = 0; x < GRIDSIZE; x++ )
    {
        for ( int y = 0; y < GRIDSIZE; y++ )
        {
            if ( grid[x][y] && grid[x][y]->getType() == type ) count++;
        }
    }
    return count;
}

// PASS 4: colored grid, x = row, y = column
ostream& operator<<( ostream &output, City &city )
{
    for ( int x = 0; x < GRIDSIZE; x++ )
    {
        for ( int y = 0; y < GRIDSIZE; y++ )
        {
            Organism *organism = city.grid[x][y];
            int background = city.building[x][y] ? BUILDING_BG * 16 : 0;

            if ( organism )
            {
                city.col( organism->getColor() + background );  // late-bound color
                output << organism;
            }
            else if ( city.building[x][y] )
            {
                city.col( TEXT_COLOR + background );
                output << BUILDING_CH;
            }
            else
            {
                city.col( DASH_COLOR );
                output << organism;     // dash
            }
            output << ' ';
        }
        city.col( TEXT_COLOR );
        output << '\n';
    }
    return output;
}

#ifndef _WIN32
// Windows color code -> ANSI index (red/blue bits swapped)
static int ansiIndex( int c )
{
    return ( ( c & 1 ) ? 4 : 0 ) | ( c & 2 ) | ( ( c & 4 ) ? 1 : 0 );
}
#endif

// color = background * 16 + foreground (color demo codes)
void City::col( int c )
{
#ifdef _WIN32
    cout.flush();
    SetConsoleTextAttribute( GetStdHandle( STD_OUTPUT_HANDLE ), (WORD) c );
#else
    int fg = c & 15;
    int bg = ( c >> 4 ) & 15;
    cout << "\033[0;" << ( ( fg & 8 ) ? 90 : 30 ) + ansiIndex( fg );
    if ( bg ) cout << ';' << ( ( bg & 8 ) ? 100 : 40 ) + ansiIndex( bg );
    cout << 'm';
#endif
}
