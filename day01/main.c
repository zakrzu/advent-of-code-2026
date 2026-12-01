#include <stdio.h>
#include <string.h>

#define MAX_LIST_SIZE 2048

typedef struct {
    int id;
    int count;
} inv_t;

int main(int argc, char** argv)
{
    int buff;
    int listsize = 0;
    char lowest = 0;
    inv_t list[MAX_LIST_SIZE] = { 0 };

    // argument parsing
    for (int i = 0; i < argc; i++)
    {
        if (strcmp(argv[i], "--lowest") == 0)
            lowest = 1;
    }

    // loading file content to list
    while (scanf("%d", &buff) != EOF)
    {
        int i;
        for (i = 0; i < listsize; i++)
        {
            if (list[i].id == buff)
            {
                list[i].count++;
                break;
            }
        }

        if (i == listsize && (listsize + 1) < MAX_LIST_SIZE)
        {
            list[i].id = buff;
            list[i].count++;
            listsize++;
        }

        if ((listsize + 1) >= MAX_LIST_SIZE)
        {
            perror("File is bigger than allocated list\n");
            return 1;
        }
    }

    // simple sorting
    // high->low by default
    for (int i = 0; i < listsize; i++)
    {
        for (int j = 0; j < listsize; j++)
        {
            int a = list[i].count;
            int b = list[j].count;

            if (lowest)
            {
                int tmp = a;
                a = b;
                b = tmp;
            }

            if (a > b)
            {
                inv_t tmp = list[i];
                list[i] = list[j];
                list[j] = tmp;
            }
        }
    }

    printf("%d\n", (list[0].id * list[1].id * list[2].id));
    return 0;
}

