// PROG2100 Assignment 4 - Zombies v4.0
// Human: random N/S/E/W move, recruit every HUMAN_BREED steps

#include "Human.h"
#include "City.h"

#include <algorithm>

Human::Human( City *city, int x, int y ) : Organism( city, x, y ), recruitCounter( 0 )
{
}

Human::~Human()
{
}

// empty, non-diagonal; buildings allowed
vector<Cell> Human::emptyCells() const
{
    vector<Cell> targets;
    for ( const Cell &cell : adjacent( false ) )
    {
        if ( city->isEmpty( cell.x, cell.y ) )
        {
            targets.push_back( cell );
        }
    }
    return targets;
}

// MOVE: random valid target, else stay; sheltered humans stay inside
void Human::move()
{
    vector<Cell> targets = emptyCells();
    if ( city->isBuilding( x, y ) )
    {
        targets.erase( remove_if( targets.begin(), targets.end(),
            [this]( const Cell &cell ) { return !city->isBuilding( cell.x, cell.y ); } ), targets.end() );
    }
    if ( !targets.empty() )
    {
        Cell target = pickRandom( targets );
        moveTo( target.x, target.y );
    }
}

// RECRUIT: new human in random empty neighbour; counter reset either way
void Human::recruit()
{
    if ( ++recruitCounter < HUMAN_BREED ) return;

    vector<Cell> targets = emptyCells();
    if ( !targets.empty() )
    {
        Cell target = pickRandom( targets );
        Human *recruit = new Human( city, target.x, target.y );
        recruit->setMoved( true );   // no action until next step
        city->setOrganism( recruit, target.x, target.y );
    }
    recruitCounter = 0;
}

// one call: move, recruit
void Human::turn()
{
    moved = true;
    move();
    recruit();
}

char Human::getType() const
{
    return HUMAN_CH;
}

int Human::getColor() const
{
    return HUMAN_COLOR;
}
