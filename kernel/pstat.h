#ifndef _PSTAT_H_
#define _PSTAT_H_

#include "param.h"

struct pstat {
  int inuse[NPROC];     // Whether this slot of the process table is in use (1 or 0)
  int tickets[NPROC];   // Number of tickets each process has
  int pid[NPROC];       // PID of each process
  int ticks[NPROC];     // Number of ticks each process has accumulated
};

#endif // _PSTAT_H_
