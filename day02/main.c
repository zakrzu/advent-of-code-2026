#include <stdio.h>
#include <string.h>

int main()
{
    char map[] = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
    int mapsize = strlen(map);
    int pos = 1;
    int stepcounter = 0;

    printf("map size %d\n", mapsize);
    
    char point;
    while ((point = getchar()) != EOF)
    {
        if (point == '\n')
            continue;

        while (1)
        {
            stepcounter++;
            if (pos >= mapsize)
                pos = 0;
            if (map[pos++] == point)
                break;
        }
    }

    printf("%d\n", stepcounter);

    return 0;
}
