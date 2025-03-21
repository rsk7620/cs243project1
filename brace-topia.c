// file: brace-topia.c
//
// implementation of brace-topia.h file
//
// @author: Ryan Kong (rsk7620@rit.edu)

#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>
#include <unistd.h>
#include "brace-topia.h"
#include "display.h"
//initializes a city and allocates using malloc()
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
        nummatches += (subject == cp->grid[row][t]);
        numneighbors += (cp->grid[row][t] != EMPTY);        
    }
    //check bottom row
    if (b != cp->dim) {
        nummatches += (subject == cp->grid[row][b]);
        numneighbors += (cp->grid[row][t] != EMPTY);
    }
    //check left
    if (l != -1) {
        nummatches += (subject == cp->grid[l][col]);
        numneighbors += (cp->grid[l][col] != EMPTY);;
    }
    //check right
    if (r != cp->dim) {
        nummatches += (subject == cp->grid[r][col]);
        numneighbors += (cp->grid[r][col] != EMPTY);
    }
    //top-left
    if (t != -1 && l != -1) {
        nummatches += (subject == cp->grid[l][t]);
        numneighbors += (cp->grid[l][t] != EMPTY);
    }
    //top-right
    if (t != -1 && r != cp->dim) {
        nummatches += (subject == cp->grid[r][t]);
        numneighbors += (cp->grid[r][t] != EMPTY);
    }
    //bottom-left
    if (b != cp->dim && l != -1) {
        nummatches += (subject == cp->grid[l][b]);
        numneighbors += (cp->grid[l][b] != EMPTY);
    }
    //bottom-right
    if (b != cp->dim && r != cp->dim) {
        nummatches += (subject == cp->grid[r][b]);
        numneighbors += (cp->grid[r][b] != EMPTY);
    }
    if (numneighbors == 0) {
        return 1.0;
    }
    return (float)nummatches / numneighbors;
}
//calculates total happiness across city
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
//checks and appropiately moves cells in the grid
int city_rules(city_t *cp) {
    int movecount = 0;
    char newcity[cp->dim][cp->dim];

    // Initialize newcity with the current state
    for (int row = 0; row < cp->dim; row++) {
        for (int col = 0; col < cp->dim; col++) {
            newcity[row][col] = cp->grid[row][col];
        }
    }

    // Iterate through the grid, moving unhappy agents
    for (int row = 0; row < cp->dim; row++) {
        for (int col = 0; col < cp->dim; col++) {
            char test = cp->grid[row][col];
            if (test != EMPTY) {
                if (calculate_happiness(cp, row, col) < cp->sop) {
                    // Find a vacant spot to move the agent to
                    for (int newr = 0; newr < cp->dim; newr++) {
                        for (int newc = 0; newc < cp->dim; newc++) {
                            if (newcity[newr][newc] == EMPTY && cp->grid[newr][newc] == EMPTY) {
                                newcity[newr][newc] = test;
                                newcity[row][col] = EMPTY;
                                movecount++;
                                goto moved_label; // Move only once per cell
                            }
                        }
                    }
                    moved_label:;
                }
            }
        }
    }

    // Update the grid with the new positions
    for (int row = 0; row < cp->dim; row++) {
        for (int col = 0; col < cp->dim; col++) {
            cp->grid[row][col] = newcity[row][col];
        }
    }

    return movecount;
}
//prints the city using the standard printf
void city_print(city_t * cp) {
    for (int row = 0; row < cp->dim; row++) {
        for (int col = 0; col < cp->dim; col++) {
            printf("%c", cp->grid[row][col]);
        }
        printf("\n");
    }
}
//uses cursor control to display the grid
void city_display(city_t * cp) {
    clear();
    usleep(1);
    for (int row = 0; row < cp->dim; row++) {
        for (int col = 0; col < cp->dim; col++) {
            set_cur_pos(row, col);
            put(cp->grid[row][col]);
        }
    }
    set_cur_pos(cp->dim, 0);
}
//frees a city
void city_free(city_t * cp) {
    for (int i = 0; i < cp->dim; i++) {
        free(cp->grid[i]);
    }
    free(cp->grid);
    free(cp);

}
//main function for handling args, and running the infinite or finite loop sequences. Also gives the grid random initial values.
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
                exit(EXIT_SUCCESS);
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
                strength = (float)test / 100;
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
                pvacancies = (float)test / 100;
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
                pendline = (float)test / 100;
                break;
        }
    }
    city_t * c = city_init(dim, strength);
    c->sop = strength;
    int maxvac = (dim * dim) * pvacancies;
    int maxendl = (dim * dim - maxvac) * pendline;
    int randrow;
    int randcol;
    int numvac = 0;
    int numend = 0;
    //randomly assign vacant locations
    while (numvac < maxvac) {
        randrow = rand() % dim;
        randcol = rand() % dim;
        if (c->grid[randrow][randcol] != EMPTY) {
            c->grid[randrow][randcol] = EMPTY;
            numvac++;
        }
    }
    //randomly assign endline locations
    while (numend < maxendl) {
        randrow = rand() % dim;
        randcol = rand() % dim;
        if (c->grid[randrow][randcol] != EMPTY && c->grid[randrow][randcol] != ENDLINE) {
            c->grid[randrow][randcol] = ENDLINE;
            numend++;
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
    int moves;
    if (cycles != -1) {
        for (int i = 1; i <= cycles; i++) {
            moves = city_rules(c);
            city_print(c);
            printf(STAT_MSG, i, moves, total_happiness(c), c->dim, strength * 100, pvacancies * 100, pendline * 100);
        }
    } else {
        int count = 0;
        while (1) {
            count += 1;
            moves = city_rules(c);
            city_display(c);
            printf(STAT_MSG, count, moves, total_happiness(c), c->dim, strength * 100, pvacancies * 100, pendline * 100);
            usleep(delay);
        }    
    }
    free(c);
    exit(EXIT_SUCCESS);
}
