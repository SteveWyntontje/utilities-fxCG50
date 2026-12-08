#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <alloca.h>

#include "constantsProvider.hpp"
#include "timeProvider.hpp"
#include "settingsProvider.hpp"
#include "chronoProvider.hpp"

#define CHRONO_PATH "/utilchr.dat"

void saveChronoArray(chronometer* chronoarray, int count) {
  // count is the amount of chrono in array
  int allClear = 1;
  for(int cur = 0; cur < count; cur++) {
    if(chronoarray[cur].state != CHRONO_STATE_CLEARED) allClear=0;
  }
  unlink(CHRONO_PATH); // may not exist yet
  if(allClear) return; // nothing worth saving
  int fd = open(CHRONO_PATH, O_WRONLY | O_CREAT, 0644);
  if(fd < 0) return;
  write(fd, chronoarray, count*sizeof(chronometer));
  close(fd);
}

void loadChronoArray(chronometer* chronoarray, int count) {
  // count is the amount of chrono to load to array
  int expected = count*(int)sizeof(chronometer);
  int size = -1;
  int fd = open(CHRONO_PATH, O_RDONLY);
  if(fd >= 0) {
    size = read(fd, chronoarray, expected);
    close(fd);
  }
  if(size != expected) {
    // missing or incompatible: other code expects a clean array
    for(int cur=0; cur < count; cur++) clearChrono(&chronoarray[cur]);
  }
}

void setChrono(chronometer* tchrono, long long int duration, long long int type) {
  //timer starts when it is set
  if(tchrono->state == CHRONO_STATE_CLEARED) {
    tchrono->starttime = currentUEBT();
    tchrono->laststop = 0;
    tchrono->duration = (type == CHRONO_TYPE_UP ? 0 : duration);
    tchrono->state = CHRONO_STATE_RUNNING;
    tchrono->type = type;
  }
}

void stopChrono(chronometer* tchrono) {
  if(tchrono->state == CHRONO_STATE_RUNNING) {
    tchrono->laststop = currentUEBT();
    tchrono->state = CHRONO_STATE_STOPPED;
  }
}

void startChrono(chronometer* tchrono) {
  if(tchrono->state == CHRONO_STATE_STOPPED) {
    if(tchrono->type == CHRONO_TYPE_UP)
      tchrono->starttime = tchrono->starttime+currentUEBT()-tchrono->laststop;
    else
      tchrono->duration = tchrono->duration+currentUEBT()-tchrono->laststop;
    tchrono->state = CHRONO_STATE_RUNNING;
  }
}
void clearChrono(chronometer* tchrono) {
  tchrono->state = CHRONO_STATE_CLEARED;
}

chronometer* chrono;
chronometer* getChronoArrayPtr() {
  return chrono;
}

void setChronoArrayPtr(chronometer* achrono) {
  chrono = achrono;
}