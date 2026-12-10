// PROG2100 Assignment 4 - Zombies v4.0
// Driver: timed loop, 4 passes per step (turn, reset, count/ELE, display)

#include "City.h"

#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <thread>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

// wipe console once
static void clearScreen()
{
#ifdef _WIN32
    system( "cls" );
#else
    cout << "\033[2J\033[H";
#endif
}

// redraw in place, no flicker
static void cursorHome()
{
#ifdef _WIN32
    cout.flush();
    SetConsoleCursorPosition( GetStdHandle( STD_OUTPUT_HANDLE ), { 0, 0 } );
#else
    cout << "\033[H";
#endif
}

// iteration counter + colored population counts
static void printStatus( City &city, int humans, int zombies )
{
    city.col( TEXT_COLOR );
    cout << "Iteration: " << setw( 4 ) << city.getGeneration() << " / " << ITERATIONS << "   ";
    city.col( HUMAN_COLOR );
    cout << "Humans (" << HUMAN_CH << "): " << setw( 3 ) << humans << "   ";
    city.col( ZOMBIE_COLOR );
    cout << "Zombies (" << ZOMBIE_CH << "): " << setw( 3 ) << zombies << '\n';
    if ( BUILDINGS_ON )
    {
        city.col( TEXT_COLOR + BUILDING_BG * 16 );
        cout << BUILDING_CH;
        city.col( TEXT_COLOR );
        cout << " = building (humans only)\n";
    }
    city.col( TEXT_COLOR );
}

int main()
{
    City city;
    int humans = city.countType( HUMAN_CH );
    int zombies = city.countType( ZOMBIE_CH );

    clearScreen();
    cout << city;                                   // generation 0
    printStatus( city, humans, zombies );

    while ( humans > 0 && zombies > 0 && city.getGeneration() < ITERATIONS )
    {
        this_thread::sleep_for( chrono::milliseconds( INTERVAL ) );   // timed step

        city.step();                                // 1: turn
        city.reset();                               // 2: reset moved
        humans = city.countType( HUMAN_CH );        // 3: count / ELE check
        zombies = city.countType( ZOMBIE_CH );

        cursorHome();
        cout << city;                               // 4: display
        printStatus( city, humans, zombies );
    }

    // extinction event or max iterations
    cout << '\n';
    if ( humans == 0 && zombies == 0 ) cout << "EXTINCTION EVENT: no organisms remain";
    else if ( humans == 0 ) cout << "EXTINCTION EVENT: no humans remain";
    else if ( zombies == 0 ) cout << "EXTINCTION EVENT: no zombies remain";
    else cout << "Simulation complete: " << ITERATIONS << " iterations, no extinction";
    cout << " (iteration " << city.getGeneration() << ")\n";

    cout << "Press Enter to exit...";
    cin.get();
    return 0;
}
