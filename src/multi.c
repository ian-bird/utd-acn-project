#include "globals.h"
#include <stdio.h>

void updateMembership(int time)
{
    for (int i = 0; i < 10; i++)
    {
        if (g_tree_ages[i] + 30 < time)
            g_trees[i] = 0;
    }
}

void emitMessage(int root, char message[255])
{
    FILE *f;
    {
        char fname[255];
        sprintf(fname, "channels/output_%d", g_node_id);
        f = fopen(fname, "a");
    }

    fprintf(f, "data %d %d %s\n", g_node_id, root, message);
    fclose(f);
}

// get the parent of this node towards some sender.
int parent(int sender)
{
    int p = -1;
    for (int i = 0; i < g_hello_table_length; i++)
    {
        int neighborId = g_hello_table[i].id;
        if(g_dist[sender][neighborId] == -1)
            continue;

        if (p == -1)
            p = neighborId;

        if (g_dist[sender][neighborId] < g_dist[sender][p])
            p = neighborId;
    }

    return p;
}

void propagateMessages()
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
        int sender, root;
        char message[255];
        int result;

        result = fscanf(f, "data %d %d %254[^\n]", &sender, &root, message);

        if (result == 3)
        {
            if(g_trees[root] && parent(root) == sender) {
                emitMessage(root, message);
            }
        }
        else if (result == EOF)
            break;
        else
        {
            int c;
            while ((c = fgetc(f)) != '\n' && c != EOF)
                ;
        }
    }

    // close the file
    offset = ftell(f);
    fclose(f);
}

int cleanupFlag = 0;

void internalJoin(int receiver, int parent, int sender) {
    cleanupFlag = 0;

    FILE *f;
    {
        char fname[255];
        sprintf(fname, "channels/output_%d", g_node_id);
        f = fopen(fname, "a");
    }

    int nextHop = -1;
    for(int i = 0; i < 10; i++) {
        // the first thing equal to our path - 1, that we can reach in 1 hop, is our next hop.
        if((g_dist[i][parent] == (g_dist[g_node_id][parent] - 1)) && g_dist[g_node_id][i] == 1) {
            nextHop = i;
            break;
        }
    }

    if(nextHop == -1) {
        cleanupFlag = 1;
        return;
    }

    fprintf(f, "join %d %d %d %d\n", receiver, sender, parent, nextHop);
    fclose(f);
}

// simple wrapper. sends a join message with the specified parent.
// other nodes will route appropriately.
void emitJoin(int receiver, int sender)
{
    int p = parent(receiver);
    if (p == -1)
        return;

    internalJoin(receiver, p, sender);
}



void propagateJoin(int time)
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
        int source, parent, receiver, nextHop;
        int result;

        result = fscanf(f, "join %d %d %d %d", &receiver, &source, &parent, &nextHop);

        if (result == 4)
        {
            // if we're the source and the parent, there's nothing more to do.
            if (g_node_id == source && g_node_id == parent)
                continue;

            // if we're the parent we need to log responsiblity for fwding this message.
            // and pass this to our parent.
            if (g_node_id == parent)
            {
                if(g_trees[source] == 0 || g_tree_ages[source] + 5 < time) {
                    emitJoin(g_node_id, source);

                    g_tree_ages[source] = time;
                    g_trees[source] = 1;

                    if(cleanupFlag)
                        goto cleanup;
                }

                continue;
            }

            if(g_node_id == nextHop) {
                internalJoin(receiver, parent, source);
                if(cleanupFlag)
                    goto cleanup;
                continue;
            }
        }
        else if (result == EOF)
            break;
        else
        {
            int c;
            while ((c = fgetc(f)) != '\n' && c != EOF)
                ;
        }
    }

    // close the file
    offset = ftell(f);
cleanup:
    fclose(f);
}