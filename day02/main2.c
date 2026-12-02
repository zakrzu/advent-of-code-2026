#include <stdio.h>
#include <string.h>

char map[] = "roygbv";
const int mapsize = 6;

int getSteps(int pos, char point)
{
    int steps = 0;
    while (1)
    {
        steps++;
        if (pos >= mapsize)
            pos = 0;
        if (map[pos++] == point)
            return steps;
    }
}

int charToInt(char c)
{
    for (int i = 0; i < mapsize; i++)
    {
        if (map[i] == c)
            return i;
    }
    return -1;
}

int main()
{
    int stats[6] = { 0 };
    int programsize = 0;

    char point;
    while ((point = getchar()) != EOF)
    {
        if (point == '\n')
            continue;
        stats[charToInt(point)]++;
        programsize++;
    }

    int pos = 1;
    for (int i = 0; i < programsize; i++)
    {
        int high = 0;
        int letter = 0;
        for (int j = 0; j < mapsize; j++)
        {
            if (stats[charToInt(map[j])] <= 0)
                continue;
            int steps = getSteps(pos % mapsize, map[j]);
            if (steps > high)
            {
                high = steps;
                letter = j;
            }
        }
        printf("%c", map[letter]);
        stats[charToInt(map[letter])]--;
        pos += high;
    }

    return 0;
}
