#ifndef LIFE_H
#define LIFE_H

#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct s_game
{
    int i;
    int j;
    int width;
    int height;
    int iteration;
    int draw;
    char alive;
    char dead;
    char **board;
}t_game;

void init_var(t_game *game, char **av);
void fill_board(t_game *game);
void free_board(t_game *game);
void print_board(t_game *game);
void play(t_game *game);
int count_n(t_game *game, int i, int j);

#endif