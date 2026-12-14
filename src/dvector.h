#ifndef DVECTOR_H
#define DVECTOR_H

typedef struct {
    int sender;
    int originator;
    int d[10];
    int numNeighbors;
    int n[10];
} DVector;

DVector thisDVector();

void emitInDistance();

void updateInDistance();

void emitDvector(DVector d);

void updateGDist(int time);

void propagateDvector(int time);

void periodicGDistUpdate();


#endif