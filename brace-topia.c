// file: brace-topia.c
//
// implementation of brace-topia.h file
//
// @author: Ryan Kong (rsk7620@rit.edu)

#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>
#include "brace-topia.h"
#include "display.h"

city_t * city_init(int dimensions, float strength) {
    city_t * c = NULL;
    c = malloc(sizeof(city_t));
    c->dim = dimensions;
    c->sop = strength;
    c->grid = (char **)malloc(dimensions * sizeof(char *));
    for (int i = 0; i < dimensions; i++){
        c->grid[i] = (char *)malloc(dimensions * sizeof(char));
    }
    return c;
}

//calculates happiness of a cell in grid
float calculate_happiness(city_t * cp, int row, int col) {
    int b = col + 1;
    int t = col - 1;
    int r = row + 1;
    int l = row - 1;
    int numneighbors = 0;
    int nummatches = 0;
    char subject = cp->grid[row][col];

    //check top row
    if (t != -1) {
        if (cp->grid[row][t] != '.') {
            nummatches += (subject == cp->grid[row][t]);
            numneighbors++;
        }
    }
    //check bottom row
    if (b != cp->dim) {
        if (cp->grid[row][b] != '.') {
            nummatches += (subject == cp->grid[row][b]);
            numneighbors++;
        }
    }
    //check left
    if (l != -1) {
        if (cp->grid[l][col] != '.') {
            nummatches += (subject == cp->grid[l][col]);
            numneighbors++;
        }
    }
    //check right
    if (r != cp->dim) {
        if (cp->grid[r][col] != '.') {
            nummatches += (subject == cp->grid[r][col]);
            numneighbors++;
        }
    }
    //top-left
    if (t != -1 && l != -1) {
        if (cp->grid[l][t] != '.') {
            nummatches += (subject == cp->grid[l][t]);
            numneighbors++;
        }
    }
    //top-right
    if (t != -1 && r != cp->dim) {
        if (cp->grid[r][t] != '.') {
            nummatches += (subject == cp->grid[r][t]);
            numneighbors++;
        }
    }
    //bottom-left
    if (b != cp->dim && l != -1) {
        if (cp->grid[l][b] != ',') {
            nummatches += (subject == cp->grid[l][b]);
            numneighbors++;
        }
    }
    if (numneighbors == 0) {
        return 1.0;
    }
    return nummatches / numneighbors;
}
float total_happiness(city_t * cp) {
    float total_h = 0;
    int total_c = 0;
    for (int row = 0; row < cp->dim; row++) {
        for (int col = 0; col < cp->dim; col++) {
            if (cp->grid[row][col] != EMPTY) {
                total_h += calculate_happiness(cp, row, col);
                total_c++;
            }
        }
    }
    return total_h/total_c;

}
int city_rules(city_t * cp){
    int movecount = 0;
    char newcity[cp->dim][cp->dim];
    for (int row = 0; row < cp->dim; row++) {
        for (int col = 0; col < cp->dim; col++) {
            char test = cp->grid[row][col];
            if (test != EMPTY) {
                //checks if happiness req is met
                if (calculate_happiness(cp, row, col) < cp->sop) {
                    //my movement method
                    for (int newr = 0; newr < cp->dim; newr++) {
                        for (int newc = 0; newc < cp->dim; newc++) {
                            if (cp->grid[newr][newc] == EMPTY) {
                                newcity[newr][newc] = test;
                                movecount++;
                            }
                        }
                    }
                } else {
                    newcity[row][col] = test;
                }
            }
        }
    }
    for (int row = 0; row < cp->dim; row++) {
        for (int col = 0; col < cp->dim; col++) {
            if (newcity[row][col] == ENDLINE || newcity[row][col] == NEWLINE) {
                cp->grid[row][col] = newcity[row][col];
            } else {
                cp->grid[row][col] = EMPTY;
            }
        }
    }
    return movecount;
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
    int test;
    int dim = DEFAULT_DIM;
    int delay = DEFAULT_DELAY;
    float strength = DEFAULT_STR;
    float pvacancies = DEFAULT_VAC;
    float pendline = DEFAULT_ENDL;
    int cycles = -1;
    //parsing through arguments
    while ( (opt = getopt( argc, argv, "ht:c:d:s:v:e:") ) != -1 ) {
        switch (opt) {
            case '?':
                if (strchr("htcdsve", optopt) != NULL) {
                    fprintf(stderr, "brace-topia: option requires an argument -- '%c'\n", optopt);
                } else {
                    fprintf(stderr, "brace-topia: invalid option -- '%c'\n", optopt);
                }
                exit(EXIT_FAILURE);
             case 'h':
                fprintf(stderr, H_USAGE);
                return 0;
             case 't':
                test = strtol(optarg, NULL, 10);
                if (test <= 0) {
                    break;
                }
                delay = test;
                break;
             case 'c':
                test = strtol(optarg, NULL, 10);
                if (test < 0) {
                    fprintf(stderr, "count (%d) must be a non-negative integer\n", test);
                    fprintf(stderr, E_USAGE);
                    exit(EXIT_FAILURE + 1);
                }
                cycles = test;
                break;
             case 'd':
                test = strtol(optarg, NULL, 10);
                if ((test >= 0 && test < 5) || test > 39) {
                    fprintf(stderr, "dimension (%d) must be a value in [5 ... 39]\n", test);
                    fprintf(stderr, E_USAGE);
                    exit(EXIT_FAILURE + 1);
                } else if (test < 0) {
                    fprintf(stderr, "dimension (%d) must be a non-negative integer\n", test);
                    fprintf(stderr, E_USAGE);
                    exit(EXIT_FAILURE + 1);
                }
                dim = test;
                break;
             case 's':
                test = strtol(optarg, NULL, 10);
                if (test == 0 || test > 99) {
                    fprintf(stderr, "preference strength (%d) must be a value in [1...99]\n", test);
                    fprintf(stderr, E_USAGE);
                    exit(EXIT_FAILURE + 1);
                } else if (test < 0) {
                    fprintf(stderr, "preference strength (%d) must be a non-negative integer\n", test);
                    fprintf(stderr, E_USAGE);
                    exit(EXIT_FAILURE + 1);
                }
                strength = test / 100;
                break;
             case 'v':
                test = strtol(optarg, NULL, 10);
                if (test == 0 || test > 99) {
                    fprintf(stderr, "vacancy (%d) must be a value in [1...99]", test);
                    fprintf(stderr, E_USAGE);
                    exit(EXIT_FAILURE + 1);
                } else if (test < 0) {
                    fprintf(stderr, "vacancy (%d) must be a non-negative integer", test);
                    fprintf(stderr, E_USAGE);
                    exit(EXIT_FAILURE + 1);
                }
                pvacancies = test / 100;
                break;
             case 'e':
                test = strtol(optarg, NULL, 10);
                if (test == 0 || test > 99) {
                    fprintf(stderr, "endline proportion (%d) must be a value in [1...99]", test);
                    fprintf(stderr, E_USAGE);
                    exit(EXIT_FAILURE + 1);
                } else if (test < 0) {
                    fprintf(stderr, "endline proportion (%d) must be a non-negative integer", test);
                    fprintf(stderr, E_USAGE);
                    exit(EXIT_FAILURE + 1);
                }
                pendline = test / 100;
                break;
        }
    }
    city_t * c = city_init(dim, strength);
    c->sop = strength;
    int numvac = 0;
    int numendl = 0;
    int maxvac = (dim * dim) * pvacancies;
    int maxendl = (dim * dim - maxvac) * pendline;
    int randrow;
    int randcol;
    while (numvac < maxvac) {
        randrow = rand() % dim;
        randcol = rand() % dim;
        if (c->grid[randrow][randcol] != EMPTY) {
            c->grid[randrow][randcol] = EMPTY;
            numvac++; 
        }
    }
    while (numendl < maxendl) {
        randrow = rand() % dim;
        randcol = rand() % dim;
        if (c->grid[randrow][randcol] != EMPTY && c->grid[randrow][randcol] != ENDLINE) {
            c->grid[randrow][randcol] = ENDLINE;
            numendl++;
        }
    }
    for (int row = 0; row < dim; row++) {
        for (int col = 0; col < dim; col++) {
            if (c->grid[row][col] != EMPTY && c->grid[row][col] != ENDLINE) {
                c->grid[row][col] = NEWLINE;
            }
        }
    }
    city_print(c);
    printf(STAT_MSG, 0, 0, total_happiness(c), c->dim, strength * 100, pvacancies * 100, pendline * 100);
    free(c);
     
}
