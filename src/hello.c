#include "globals.h"
#include "hello.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void emitHello()
{
    FILE *f;
    {
        char fname[255];
        sprintf(fname, "channels/output_%d", g_node_id);
        f = fopen(fname, "a");
    }

    fprintf(f, "hello %d\n", g_node_id);
    fclose(f);
}

void updateHelloTable(int time)
{
    static long offset = 0;

    // open the file
    FILE *f;
    {
        char fname[255];
        sprintf(fname, "channels/input_%d", g_node_id);
        f = fopen(fname, "r");
    }

    // skip past stuff we've already read
    if (offset != 0)
        fseek(f, offset, SEEK_SET);

    while (1)
    {
        // every time we get a "hello", reset age to 0 or add new entry with age 0.
        int neighbor;
        int result;

    next_read:
        result = fscanf(f, "hello %d", &neighbor);

        if (result == 1)
        {
            for (int i = 0; i < g_hello_table_length; i++)
            {
                if (g_hello_table[i].id == neighbor)
                {
                    g_hello_table[i].age = time;
                    goto next_read;
                }
            }

            g_hello_table = realloc(g_hello_table, sizeof(HelloEntry) * ++g_hello_table_length);
            g_hello_table[g_hello_table_length - 1] = (HelloEntry){
                .age = time,
                .id = neighbor};
        }
        else if (result == EOF)
            break;
        else {
            int c;
            while ((c = fgetc(f)) != '\n' && c != EOF);
        }
    }

    // create a new table. copy everything over from the current one that isnt too old.
    HelloEntry *newTable = malloc(sizeof(HelloEntry) * g_hello_table_length);
    int l = 0;
    for (int i = 0; i < g_hello_table_length; i++)
    {
        if (g_hello_table[i].age + 30 >= time)
        {
            newTable[l++] = (HelloEntry){
                .age = g_hello_table[i].age,
                .id = g_hello_table[i].id};
        } else {
            printf("node %d zeroing out %d\n", g_node_id, g_hello_table[i].id);
            for(int j = 0; j < 10; j++) {
                g_dist[g_hello_table[i].id][j] = -1;
                g_dist[j][g_hello_table[i].id] = -1;
            }
        }
    }

    // set it to the globals
    g_hello_table = newTable;
    g_hello_table_length = l;

    // close the file
    offset = ftell(f);
    fclose(f);
}