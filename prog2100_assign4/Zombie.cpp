// PROG2100 Assignment 4 - Zombies v4.0
// Zombie: move/eat, breed (convert human), starve (revert to human)

#include "Zombie.h"
#include "Human.h"
#include "City.h"

Zombie::Zombie( City *city, int x, int y ) : Organism( city, x, y ), breedCounter( 0 ), starveCounter( 0 )
{
}

Zombie::~Zombie()
{
}

// humans outside buildings, incl. diagonal
vector<Cell> Zombie::humanCells() const
{
    vector<Cell> targets;
    for ( const Cell &cell : adjacent( true ) )
    {
        Organism *other = city->getOrganism( cell.x, cell.y );
        if ( other && other->getType() == HUMAN_CH && !city->isBuilding( cell.x, cell.y ) )
        {
            targets.push_back( cell );
        }
    }
    return targets;
}

// empty street cells, incl. diagonal; buildings blocked
vector<Cell> Zombie::emptyCells() const
{
    vector<Cell> targets;
    for ( const Cell &cell : adjacent( true ) )
    {
        if ( city->isEmpty( cell.x, cell.y ) && !city->isBuilding( cell.x, cell.y ) )
        {
            targets.push_back( cell );
        }
    }
    return targets;
}

// MOVE/EAT: random human first, else random empty cell
void Zombie::moveEat()
{
    vector<Cell> targets = humanCells();
    if ( !targets.empty() )
    {
        Cell target = pickRandom( targets );
        delete city->getOrganism( target.x, target.y );     // eat
        moveTo( target.x, target.y );
        starveCounter = 0;
        return;
    }

    starveCounter++;
    targets = emptyCells();
    if ( !targets.empty() )
    {
        Cell target = pickRandom( targets );
        moveTo( target.x, target.y );
    }
}

// BREED: convert random adjacent human; counter kept until success
void Zombie::breed()
{
    if ( ++breedCounter < ZOMBIE_BREED ) return;

    vector<Cell> targets = humanCells();
    if ( !targets.empty() )
    {
        Cell target = pickRandom( targets );
        Zombie *convert = new Zombie( city, target.x, target.y );
        convert->setMoved( true );   // no action until next step
        city->replace( convert, target.x, target.y );
        breedCounter = 0;
    }
}

// STARVE: revert to human; deletes this, call last
void Zombie::starve()
{
    Human *human = new Human( city, x, y );
    human->setMoved( true );
    city->replace( human, x, y );
}

// one call: move/eat, breed, starve
void Zombie::turn()
{
    moved = true;
    moveEat();
    breed();
    if ( ZOMBIE_STARVE_ON && starveCounter >= ZOMBIE_STARVE )
    {
        starve();   // self deleted, no member access after
    }
}

char Zombie::getType() const
{
    return ZOMBIE_CH;
}

int Zombie::getColor() const
{
    return ZOMBIE_COLOR;
}
