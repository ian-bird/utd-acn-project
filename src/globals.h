#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdlib.h>

extern int g_node_id;
extern int g_duration;
extern int g_sender_p;
extern int g_receiver_p;
extern int g_receiving_from;
extern char g_sender_message[255];

extern int g_hello_table_length;

typedef struct {
    int id;
    int age;
} HelloEntry;

extern HelloEntry *g_hello_table;

extern int g_dist[10][10];

extern int g_dist_ages[10];

extern int g_trees[10];

extern int g_tree_ages[10];

#endif