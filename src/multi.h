#ifndef MULTI_H
#define MULTI_H

void updateMembership(int time);
void propagateMessages();
void propagateJoin();

void emitJoin(int receiver, int sender);
void emitMessage(int root, char message[255]);

#endif