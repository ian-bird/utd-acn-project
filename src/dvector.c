#include "globals.h"
#include "dvector.h"
#include "hello.h"
#include <string.h>
#include <stdio.h>

DVector thisDVector()
{
    DVector result = (DVector){
        .sender = g_node_id,
        .originator = g_node_id,
        .numNeighbors = g_hello_table_length};

    for (int i = 0; i < g_hello_table_length; i++)
        result.n[i] = g_hello_table[i].id;

    memcpy(result.d, g_dist[g_node_id], sizeof(int[10]));

    return result;
}

void emitDvector(DVector d)
{
    FILE *f;
    {
        char fname[255];
        sprintf(fname, "channels/output_%d", g_node_id);
        f = fopen(fname, "a");
    }

    char neighborStr[255] = {'\0'};

    for (int i = 0; i < d.numNeighbors; i++)
        sprintf(neighborStr, "%s %d", neighborStr, d.n[i]);

    fprintf(f, "dvector %d %d %d %d %d %d %d %d %d %d %d %d in-neighbors%s\n", g_node_id, d.originator, d.d[0], d.d[1], d.d[2], d.d[3], d.d[4], d.d[5], d.d[6], d.d[7], d.d[8], d.d[9], neighborStr);
    fclose(f);
}

void emitInDistance()
{
    FILE *f;
    {
        char fname[255];
        sprintf(fname, "channels/output_%d", g_node_id);
        f = fopen(fname, "a");
    }

    int arr[10];
    memcpy(arr, g_dist[g_node_id], sizeof(int[10]));
    fprintf(f, "indistance %d %d %d %d %d %d %d %d %d %d %d\n", g_node_id, arr[0], arr[1], arr[2], arr[3], arr[4], arr[5], arr[6], arr[7], arr[8], arr[9]);
    fclose(f);
}

#define MIN(a, b) (a) < (b) ? (a) : (b);

void periodicGDistUpdate()
{
    for(int i = 0; i < 10; i++) {
        if(i != g_node_id)
            g_dist[g_node_id][i] = -1;
    }
}

void updateGDist(int time)
{
    for (int source = 0; source < 10; source++)
    {
        if (source == g_node_id)
            continue;
        // its only useful if we know the distance to this node
        if (g_dist[g_node_id][source] == -1)
            continue;

        // if this node has expired
        if (g_dist_ages[source] + 30 < time) {
            for(int i = 0; i < 10; i++)
                g_dist[source][i] = -1;
            g_dist[g_node_id][source] = -1;
        }

        // now we see if there's a better route this way than via other vertices
        int newDists[10];
        for (int i = 0; i < 10; i++)
        {
            // the rule is:
            // if the other node has a distance of inf to the node, keep ours.
            // if our distance to a node is inf and there's isnt,
            // then set ours to dist them + their dist.
            //
            // otherwise, keep the min of our current best versus their distance.
            if (g_dist[source][i] == -1)
                newDists[i] = g_dist[g_node_id][i];
            else if (g_dist[g_node_id][i] == -1)
                newDists[i] = g_dist[g_node_id][source] + g_dist[source][i];
            else
                newDists[i] = MIN(g_dist[g_node_id][source] + g_dist[source][i], g_dist[g_node_id][i]);
        }
        memcpy(g_dist[g_node_id], newDists, sizeof(int[10]));
    }
}

void updateInDistance()
{
    static long offset = 0;

    // open the file
    FILE *f;
    {
        char fname[255];
        sprintf(fname, "channels/input_%d", g_node_id);
        f = fopen(fname, "r");
    }

    // skip past old stuff
    if (offset != 0)
        fseek(f, offset, SEEK_SET);

    while (1)
    {
        char *line = NULL;
        size_t _length;
        int nread;

        // get the next line
        nread = getline(&line, &_length, f);

        // if its eof, we're done
        if (nread == EOF)
        {
            if (line != NULL)
                free(line);
            break;
        }

        // try to read the indistance line
        int ds[10];
        int id;
        int numRead = sscanf(line, "indistance %d %d %d %d %d %d %d %d %d %d %d", &id, &ds[0], &ds[1], &ds[2], &ds[3], &ds[4], &ds[5], &ds[6], &ds[7], &ds[8], &ds[9]);
        free(line);

        // check it read ok
        if (numRead != 11)
            continue;

        if (id != g_node_id)
            memcpy(g_dist[id], ds, sizeof(int[10]));
    }

    // close the file
    offset = ftell(f);
    fclose(f);
}

int parseDvector(char *line, DVector *result)
{
    char neighborStr[255] = {'\0'};
    char _c;

    int numRead = sscanf(line, "dvector %d %d %d %d %d %d %d %d %d %d %d %d in-neighbors%254[^\n]%c", &result->sender, &result->originator, &result->d[0], &result->d[1], &result->d[2], &result->d[3], &result->d[4], &result->d[5], &result->d[6], &result->d[7], &result->d[8], &result->d[9], neighborStr, &_c);

    // if this isnt valid, just return 0
    if (numRead < 12)
        return 0;

    // otherwise we now need to parse the neighbor string
    int currentNeighbor = 0;
    int strStart = 0;

    // zero out. This is critical for memcompare to work.
    for (int i = 0; i < 10; i++)
        result->n[i] = 0;

    for (int strI = 0; strI < 255; strI++)
    {
        switch (neighborStr[strI])
        {
        case '\0':
            if (strStart != strI)
                sscanf(neighborStr + strStart, "%d", &result->n[currentNeighbor++]);
            result->numNeighbors = currentNeighbor;
            return 1;

        case ' ':
            if (strStart != strI)
                sscanf(neighborStr + strStart, "%d", &result->n[currentNeighbor++]);
            strStart = strI + 1;
        }
    }

    fprintf(stderr, "could not find end of neighbor string during parsing.");
    exit(1);
}

void propagateDvector(int time)
{
    static long offset = 0;

    // open the file
    FILE *f;
    {
        char fname[255];
        sprintf(fname, "channels/input_%d", g_node_id);
        f = fopen(fname, "r");
    }

    // skip past old stuff
    if (offset != 0)
        fseek(f, offset, SEEK_SET);

    while (1)
    {
        char *line = NULL;
        size_t _length;
        int nread;

        // get the next line
        nread = getline(&line, &_length, f);

        // if its eof, we're done
        if (nread == EOF)
        {
            if (line != NULL)
                free(line);
            break;
        }

        // otherwise, read the line and continue if we can parse as a dvector
        DVector d;
        int ok = parseDvector(line, &d);
        free(line);
        if (!ok)
        {
            continue;
        }

        // if we're in the neighbors list then we're 1 away.
        for (int i = 0; i < d.numNeighbors; i++)
        {
            if (d.n[i] == g_node_id)
            {
                g_dist[g_node_id][d.originator] = 1;
            }
        }

        if (d.originator != g_node_id) {
            g_dist_ages[d.originator] = time;
            memcpy(g_dist[d.originator], d.d, sizeof(int[10]));
        }

        // we can only forward if the sender is on the shortest path from the originator.
        // so we check all our in-neighbors to see if the origin has a shorter path to any.
        // ties are broken by id.
        int distFromOriginToSender = d.d[d.sender];
        if (distFromOriginToSender == -1)
            continue;

        if (d.originator == g_node_id)
            continue;

        int shortest = 1;
        for (int i = 0; i < g_hello_table_length; i++)
        {
            if (d.d[g_hello_table[i].id] == -1)
                continue;

            if (distFromOriginToSender < d.d[g_hello_table[i].id])
                continue;

            if (distFromOriginToSender == d.d[g_hello_table[i].id] && g_hello_table[i].id >= d.sender)
                continue;

            shortest = 0;
            break;
        }

        if (shortest)
            emitDvector(d);
    }

    // close the file
    offset = ftell(f);
    fclose(f);
}