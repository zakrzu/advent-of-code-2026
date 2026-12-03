#include <stdio.h>
#include <string.h>

char map[256][256] = { 0 };

char getField(int x, int y)
{
    if (x < 0 || x >= 256 || y < 0 || y >= 256)
        return '\0';
    return map[y][x];
}

int isSquare(int startx, int starty, int size)
{
    int points = 0;
    if (getField(startx, starty) == '#')
        points++;
    if (getField(startx + size, starty) == '#')
        points++;
    if (getField(startx, starty + size) == '#')
        points++;
    if (getField(startx + size, starty + size) == '#')
        points++;
    if (points == 4)
        return 1;
    return 0;
}

int main()
{

    char c;
    int posy = 0;
    int posx = 0;
    int squares = 0;

    while ((c = getchar()) != EOF)
    {
        if (c == '\n')
        {
            posy++;
            posx = 0;
            continue;
        }
        map[posy][posx++] = c;
    }

    posx = strlen(map[0]);
    
    for (int y = 0; y < posy; y++)
    {
        for (int x = 0; x < posx; x++)
        {
            if (getField(x, y) == '#')
            {
                // printf("# found at %d %d\n", x, y);
                for (int i = 1; i < posx - x; i++)
                {
                    if (getField(x + i, y) == '#')
                    {
                        // printf("Found another # at %d %d length %d\n", x + i, y, i);
                        // printf("is square %d\n", isSquare(x, y, i));
                        squares += isSquare(x, y, i);
                    }
                }
            }
        }
    }

    printf("%d\n", squares);

    return 0;
}

