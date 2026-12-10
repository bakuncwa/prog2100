// PROG2100 Assignment 4 - Zombies v4.0
// Simulation constants

#ifndef _GAMESPECS_H
#define _GAMESPECS_H

const int GRIDSIZE = 20;            // square grid size
const int HUMAN_STARTCOUNT = 100;   // initial humans
const int ZOMBIE_STARTCOUNT = 5;    // initial zombies
const int HUMAN_BREED = 3;          // steps until human recruits
const int ZOMBIE_BREED = 8;         // steps until zombie converts
const int ZOMBIE_STARVE = 3;        // steps without eating until zombie reverts
const char HUMAN_CH = 111;          // 'o' human
const char SPACE_CH = 45;           // '-' empty cell
const char ZOMBIE_CH = 90;          // 'Z' zombie
const char BUILDING_CH = 35;        // '#' empty building cell
const int INTERVAL = 300;           // ms pause between steps
const int ITERATIONS = 1000;        // max steps

// Buildings: human-only safe cells, one per quadrant
const bool BUILDINGS_ON = true;
const int BUILDING_SIZE = 3;        // building side length

// Starve-to-human: coded, off while buildings in use
const bool ZOMBIE_STARVE_ON = !BUILDINGS_ON;

//Colors
//0  = black                //9  = bright blue
//1  = blue                 //10 = bright green
//2  = green                //11 = bright turquoise
//3  = turquoise            //12 = bright red
//4  = red                  //13 = bright pink
//5  = pink                 //14 = bright yellow
//6  = yellow               //15 = bright white
//7  = white regular        //16+ = background (bg * 16 + fg)
//8  = white pale

const int HUMAN_COLOR = 3;          // turquoise
const int ZOMBIE_COLOR = 14;        // bright yellow
const int DASH_COLOR = 8;           // pale white
const int TEXT_COLOR = 7;           // default console text
const int BUILDING_BG = 8;          // grey background for building cells

#endif
