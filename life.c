#include "life.h"

void init_var(t_game *game, char **av)
{
    game->i = 0;
    game->j = 0;
    game->width = atoi(av[1]);
    game->height = atoi(av[2]);
    game->iteration = atoi(av[3]);
    game->draw = 0;
    game->alive = '0';
    game->dead = ' ';
    game->board = malloc((game->height) * sizeof(char *));
    int i = 0;
    while(i < game->height)
    {
        game->board[i] = malloc((game->width) * sizeof(char));
        int j = 0;
        while(j < game->width)
        {
            game->board[i][j] = game->dead;
            j++;
        }
        i++;
    }
}

void fill_board(t_game *game)
{
    char c;

    while(read(0, &c, 1) == 1)
    {
        if(c == 'w'&& game->i > 0)
            game->i--;
        else if(c == 'a' && game->j > 0)
            game->j--;
        else if(c == 's' && game->i < game->height - 1)
            game->i++;
        else if(c == 'd' && game->j < game->width - 1)
            game->j++;
        else if(c == 'x')
            game->draw = !(game->draw);

        if (game->draw)
            game->board[game->i][game->j] = game->alive;
    }
}

void free_board(t_game *game)
{
    int i = 0;
    while(i < game->height)
    {
        free(game->board[i]);
        i++;
    }
    free(game->board);
}

void print_board(t_game *game)
{
    int i = 0;
    while(i < game->height)
    {
        int j = 0;
        while(j < game->width)
        {
            putchar(game->board[i][j]);
            j++;
        }
        putchar('\n');
        i++;
    }
}

void play(t_game *game)
{
    char **temp;
    int i = 0;
    int n;

    temp = malloc(game->height * sizeof(char *));
    while(i < game->height)
    {
        temp[i] = malloc(game->width * sizeof(char));
        int j = 0;
        while(j < game->width)
        {
            n = count_n(game, i, j);
            if (game->board[i][j] == game->alive)
            {
                if (n == 2 || n == 3)
                    temp[i][j] = game->alive;
                else
                    temp[i][j] = game->dead;
            }
            else
            {
                if(n == 3)
                    temp[i][j] = game->alive;
                else
                    temp[i][j] = game->dead;
            }
            j++;
        }
        i++;
    }
    free_board(game);
    game->board = temp;
}

int count_n(t_game *game, int i, int j)
{
    int di = -1;
    int dj;
    int count = 0;
    while (di <= 1)
    {
        dj = -1;
        while (dj <= 1)
        {
            if (!(di == 0 && dj == 0))
            {
                int ni = i + di;
                int nj = j + dj;
                if (ni >= 0 && ni < game->height && nj >= 0 && nj < game->width)
                {
                    if (game->board[ni][nj] == game->alive)
                        count++;
                }
            }
            dj++;
        }
        di++;
    }
    return count;
}

int main(int ac, char **av)
{
    t_game game;
    if (ac != 4)
        return 1;
    init_var(&game, av);
    fill_board(&game);

    int i = 0;
    while (i < game.iteration)
    {
        play(&game);
        i++;
    }
    print_board(&game);
    free_board(&game);

    return 0;
}