#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

int board[32] = {0};
int size = 0;

void print(void)
{
    for (int i = 0; i <= size; i++)
        fprintf(stdout, "%d%s", board[i], (i == size) ? "\n" : " ");
}

int is_safe(int col, int row)
{
    int diag = 1;
    col--;
    while (col >= 0)
    {
        if (row == board[col] || row == board[col] - diag || row == board[col] + diag)
            return (0);
        col--;
        diag++;
    }
    return (1);
}

void solve(int col)
{
    int row = 0;
    if (col > size)
    {
        print();
        return ;
    }
    while (row <= size)
    {
        if (is_safe(col, row))
        {
            board[col] = row;
            solve(col + 1);
        }
        row++;
    }
}

int main(int ac, char *av[])
{
    int start = 0;
    if (ac == 2)
    {
        size = atoi(av[1]) - 1 ;
        solve(start);
    }
    return (1);
}