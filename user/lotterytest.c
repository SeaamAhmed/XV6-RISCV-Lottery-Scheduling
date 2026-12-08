#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/pstat.h"
#include "user/user.h"

void
spin(void)
{
  volatile uint64 i = 0;
  while(1) {
    i++;
  }
}

int
main(int argc, char *argv[])
{
  int tickets[3] = {10, 20, 30};
  int pids[3];

  printf("Starting Lottery Scheduling benchmark (10 vs 20 vs 30 tickets)...\n");

  for(int i = 0; i < 3; i++) {
    int pid = fork();
    if(pid < 0) {
      printf("fork failed\n");
      exit(1);
    }
    if(pid == 0) {
      // Child process: set tickets and run CPU-bound loop
      if(settickets(tickets[i]) < 0) {
        printf("settickets failed\n");
        exit(1);
      }
      spin();
      exit(0);
    }
    pids[i] = pid;
  }

  // Let children compete for CPU for 200 timer ticks
  pause(200);

  struct pstat ps;
  if(getpinfo(&ps) < 0) {
    printf("getpinfo failed\n");
    exit(1);
  }

  printf("\nPID\tTickets\tTicks\n");
  for(int i = 0; i < 3; i++) {
    for(int j = 0; j < NPROC; j++) {
      if(ps.inuse[j] && ps.pid[j] == pids[i]) {
        printf("%d\t%d\t%d\n", ps.pid[j], ps.tickets[j], ps.ticks[j]);
      }
    }
  }

  // Terminate child processes cleanly
  for(int i = 0; i < 3; i++) {
    kill(pids[i]);
    wait(0);
  }

  exit(0);
}
