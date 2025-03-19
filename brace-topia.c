// file: brace-topia.c
//
// implementation of brace-topia.h file
//
// @author: Ryan Kong (rsk7620@rit.edu)

#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include "brace-topia.h"

city_t * city_init(int dimensions) {
    city_t * c = NULL;
    c = malloc(sizeof(city_t));
    c->dim = dimensions;
    c->grid = (char **)malloc(dimensions * sizeof(char *));
    for (int i = 0; i < dimensions; i++){
        c->grid[i] = (char *)malloc(dimensions);
    }
    return c;
}

void city_print(city_t * cp) {
    for (int row = 0; row < cp->dim; row++) {
        for (int col = 0; col < cp->dim; col++) {
            printf("%c", cp->grid[row][col]);
        }
        printf("\n");
    }
}

void city_display(city_t * cp) {
}
int main(int argc, char * argv[]) {
    int opt;
    int tmp;
    int dimensions = DEFAULT_DIM;
    int delay = DEFAULT_DELAY;
    int strength = DEFAULT_STR;
    int pvacancies = DEFAULT_VAC;
    int pendline = DEFAULT_ENDL;
    int cycles = -1;
     while ( (opt = getopt( argc, argv, "ht:c:d:s:v:e:") ) != -1 ) {
         switch (opt) {
             case '?':
                fprintf(stderr, "brace-topia: option requires an argument -- '%c'", optopt);
                exit(EXIT_ERROR);
             case 'h':
                fprintf(stderr, H_USAGE);
                return 0;
             case 't':
                delay = tmp;
                break;
             case 'c':
                cycles = tmp;
                break;
             case 'd':
                dimensions = strtol(optarg, NULL, 10);
                break;
             case 's':
                strength = strtol(optarg, NULL, 10);
                break;
             case 'v':
                pvacancies = strtol(optarg, NULL, 10);
                break;
             case 'e':
                pendline = strtol(optarg, NULL, 10);
            default:
                fprintf(stderr, "brace-topia: invalid option -- '%c'\n", optopt);
                fprintf(stderr, E_USAGE);
                exit(EXIT_FAILURE);
         }
     }
     city_t * c = city_init(dimensions);
     
}
