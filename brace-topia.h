// file: brace-topia.h
// 
// Implementation of project 1 instructions revolving
//
// @author: Ryan Kong (rsk7620@rit.edu)

#ifndef _BRACETOPIA_H
#define _BRACETOPIA_H

#define DEFAULT_DELAY 900000 //< Default delay in microseconds
#define DEFAULT_DIM 15 //< Default grid dimensions
#define DEFAULT_STR 50 //< Default strength of preference
#define DEFAULT_VAC 20 //< Default proportion of vacancies
#define DEFAULT_ENDL 60 //< Default proportion of endline preferences
#define NEWLINE 'n' //< character to represent newline preference
#define ENDLINE 'e' //< character to represent endline preference
#define EMPTY '.' //< character to represent vacant cell

typedef struct grid {
    char **grid;
    int dim;
} grid_t

///initialize the grid struct
///@param dimensions the dimensions of the grid
///@return the pointer to the grid made 
grid_t * grid_init(int dimensions);

///print the grid
///@param gp pointer to the grid to be printed
///@return none
void grid_display(grid_t * gp);

///free the grid
///@param gp pointer to the grid to be freed
///@return none
void grid_free(grid_t * gp); 
