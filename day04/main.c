#include <stdio.h>

int getLine(char *buff, int buffmax)
{
    int i = 0;
    char c = 0;
    while ((c = getchar()) != EOF || i >= buffmax)
    {
        if (c == '\n')
            break;
        buff[i++] = c;
    }
    if (c == EOF)
        return EOF;
    buff[i] = '\0';
    return i;
}

int countChar(const char *buff, int buffsize, char c)
{
    int counter = 0;
    for (int i = 0; i < buffsize; i++)
    {
        if (buff[i] == c)
            counter++;
    }
    return counter;
}

void findMRS(const char *buff, int buffsize, char *newbuff, int newbuffsize)
{
    char matcha[128] = { 0 };
    char matchb[128] = { 0 };
    int matchalen = 0;

    while (strcmp(matchb, buff) != 0)
    {
        if (matchalen > buffsize)
        {
            matchalen = 0;
            break;
        }
        matcha[matchalen] = buff[matchalen];
        matchalen++;
        for (int i = 0; i < buffsize; i++)
        {
            matchb[i] = matcha[i % matchalen];
        }
    }
    for (int i = 0; i < matchalen; i++)
    {
        newbuff[i] = matcha[i];
    }
    newbuff[matchalen] = '\0';
}

char getInstr(int i)
{
    char list[] = {'r', 'o', 'y', 'g', 'b', 'v'};
    return list[i % 6];
}

void bruteForce(const char *buff, int buffsize, char *newbuff, int newbuffsize)
{
    char tmp[128] = { 0 };
    strcpy(tmp, buff);
    int a[16] = { 0 };
    int questionmarks = countChar(buff, buffsize, '?');
    int maxtries = 7;
    for (int i = 0; i < questionmarks - 1; i++)
        maxtries *= 7;
    char lowest[128] = { 0 };
    // printf("Q: %d M: %d\n", questionmarks, maxtries);
    // printf("start %s\n", tmp);

    for (int i = 0; i < maxtries; i++)
    {
        int b = 0;
        for (int j = 0; j < buffsize; j++)
        {
            if (buff[j] == '?')
            {
                int num = a[b++];
                char c = getInstr(num);
                tmp[j] = c;
            }
        }
        char check[128] = { 0 };
        findMRS(tmp, buffsize, check, 128);
        //printf("S %s %s %d\n", tmp, check, strlen(check));
        if (strlen(check) > 0)
        {
            if (strlen(check) < strlen(lowest))
                strcpy(lowest, check);
            if (strlen(lowest) == 0)
                strcpy(lowest, check);
        }
        a[0]++;
        for (int j = 0; j < 16; j++)
        {
            if (a[j] > 6)
            {
                a[j] = 0;
                a[j + 1]++;
            }
        }
    }
    //printf("LOWEST FOR %s IS %s WITH %d\n", buff, lowest, strlen(lowest));
    for (int i = 0; i < strlen(lowest); i++)
    {
        newbuff[i] = lowest[i];
    }
}

int main()
{
    char line[128] = { 0 };
    int linesize = 0;
    int count = 0;
    while ((linesize = getLine(line, 128)) != EOF)
    {
        int m = 0;
        int questionmarks = countChar(line, linesize, '?');
        char tmp[128] = { 0 };
        if (questionmarks == linesize)
            m = 1;
        else if (questionmarks == linesize - 1)
            m = 1;
        else if (questionmarks == 0)
        {
            findMRS(line, linesize, tmp, 128);
            m = strlen(tmp);
            //printf("%s %s %d\n", line, tmp, m);
        }
        else
        {
            bruteForce(line, linesize, tmp, 128);
            m = strlen(tmp);
        }
        count += m;
    }
    printf("FINAL %d\n", count);
    return 0;
}
