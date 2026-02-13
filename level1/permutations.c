#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int ft_strlen(char *s)
{
    int i = 0;
    while(s[i])
        i++;
    return i;
}

void swap(char *a, char *b)
{
    char tmp = *a;
    *a = *b;
    *b = tmp;
}

void sort(char *s, int len)
{
    int i = 0;
    int j;
    while (i < len - 1)
    {
        j = i + 1;
        while (j < len)
        {
            if (s[j] < s[i])
                swap(&s[j], &s[i]);
            j++;
        }
        i++;
    }
}

int permute(char *s, int len)
{
    int i = len - 2;
    int j = len - 1;
    while (i >= 0 && s[i] >= s[i+1])
        i--;
    if (i < 0)
        return (0);
    while (s[j] <= s[i])
        j--;
    swap(&s[j], &s[i]);
    while (i+1 < len - 1)
    {
        swap(s + i + 1, s + len - 1);
        i++;
        len--;
    }
    return (1);
}

int main(int ac, char **av)
{
    if (ac != 2)
        return 1;
    char *s = av[1];
    int len = ft_strlen(s);
    sort(s, len);
    puts(s);
    while (permute(s, len))
        puts(s);
    return (0);
}