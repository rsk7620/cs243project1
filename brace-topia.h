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
#define E_USAGE \
    "usage:\n"\
    "brace-topia [-h] [-t N] [-c N] [-d dim] [-s %%str] [-v %%vac] [-e %%end]"
    //< usage message when an argument error occurs
#define H_USAGE \
    "usage:\n"\
    "brace-topia [-h] [-t N] [-c N] [-d dim] [-s %%str] [-v %%vac] [-e %%end]\n"\
    "Option      Default   Example   Description\n"\
    "'-h'        NA        -h        print this usage message.\n"\
    "'-t N'      900000    -t 5000   microseconds cycle delay.\n"\
    "'-c N'      NA        -c4       count cycle maximum value.\n"\
    "'-d dim'    15        -d 7      width and height dimension.\n"\
    "'-s %%str'   50        -s 30     strength of preference.\n"\
    "'-v %%vac'   20        -v30      percent vacancies.\n"\
    "'-e %%endl'  60        -e75      percent Endline braces. Others want Newline.\n"
    //<usage message when -h is passed
typedef struct city {
    char **grid;
    int dim;
} city_t;

///initialize the city struct
///@param dimensions the dimensions of the grid
///@return the pointer to the grid made 
city_t * city_init(int dimensions);


///@param cp pointer to the city to be printed
///@return none
void city_print(city_t * cp);

///displays the city using cursor control
///@param cp the pointer of the city to be displayed
void city_cursor_display(city_t * cp);

///free the city
///@param cp pointer to the city to be freed
///@return none
void city_free(city_t * cp);

#endif
