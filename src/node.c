#include "hello.h"
#include "dvector.h"
#include "globals.h"
#include "multi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define impl(A, B) A##B
#define concat(A, B) impl(A, B)
#define gs(Sym) concat(Sym, __LINE__)
/* this creates a loop that runs once every second up to the specified duration*/
#define timed_loop(duration)                    \
    for (int gs(i) = 0, gs(limit) = (duration); \
         gs(i) < gs(limit);                     \
         sleep(1), gs(i)++)

/* establishes evaluation context for the node.
   sets globals that the rest of the code can refer to
   without needing arguments passed explicitly. */
void withContext(int argc, char *argv[])
{

    // for easier manipulation:
    char args[255] = {'\0'};
    for (int i = 1; i < argc; i++)
        sprintf(args, "%s %s", args, argv[i]);

    switch (argc)
    {
    case 1:
        break;
    case 3:
        sscanf(args, "%d %d", &g_node_id, &g_duration);
        break;
    case 5:
        if (strcmp(argv[2], "sender") == 0)
        {
            strcpy(g_sender_message, argv[3]);
            sscanf(argv[1], "%d", &g_node_id);
            sscanf(argv[4], "%d", &g_duration);
            g_sender_p = 1;
        }

        if (sscanf(args, "%d receiver %d %d", &g_node_id, &g_receiving_from, &g_duration) == 3)
            g_receiver_p = 1;

        if (g_sender_p || g_receiver_p)
            break;
    default:
        printf("unexpected input:%s\n\nexiting...", args);
        exit(1);
    }

    // this prevents cycling messages
    g_dist[g_node_id][g_node_id] = 0;
}

int main(int argc, char *argv[])
{
    sleep(1);
    withContext(argc, argv);

    int loopCounter = 0;
    timed_loop(g_duration)
    {
        updateHelloTable(loopCounter);
        updateInDistance();
        propagateDvector(loopCounter);
        updateGDist(loopCounter);

        updateMembership(loopCounter);
        propagateJoin();
        propagateMessages();

        if(loopCounter % 5 == 0) {
            emitHello();
            emitInDistance();
            emitDvector(thisDVector());
            
            if(g_receiver_p)
                emitJoin(g_node_id, g_receiving_from);
            
            periodicGDistUpdate();
        }
            
            
        if(loopCounter % 10 == 0) {
            if(g_sender_p)
                emitMessage(g_node_id, g_sender_message);
        }

        loopCounter++;
    }
}