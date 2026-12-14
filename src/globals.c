#include "globals.h"

int g_node_id = 0;
int g_duration = 10;
int g_sender_p = 0;
int g_receiver_p = 0;
int g_receiving_from = 0;
char g_sender_message[255] = "";

int g_hello_table_length = 0;

HelloEntry *g_hello_table = NULL;

int g_dist_ages[10];

int g_dist[10][10] = {{-1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                      {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                      {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                      {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                      {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                      {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                      {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                      {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                      {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
                      {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1}};

int g_trees[10] = {0};

int g_tree_ages[10];