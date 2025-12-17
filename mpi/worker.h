#ifndef WORKER_H
#define WORKER_H

#define MASTER 0

#define CALC_FITNESS_SEND_TAG 1
#define CALC_FITNESS_RECV_TAG 2
#define TOURNAMENT_SELECTION_TAG 3

extern bool isMain;
extern int numTasks;

void workerLoop();

#endif