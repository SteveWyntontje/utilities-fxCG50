#ifndef __CHRONOGUI_H
#define __CHRONOGUI_H

#include "compat.hpp"
#include "compat.hpp"
#include "compat.hpp"
#include "compat.hpp"
#include "compat.hpp"
#include "compat.hpp"
#include "compat.hpp"
#include "compat.hpp"
#include "compat.hpp"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "chronoProvider.hpp"
#include "menuGUI.hpp"

void formatChronoString(chronometer* tchrono, int num, char* string, int isChronoView);
void stopAndUninstallStubTimer();
void chronoScreen();
void startSelectedChronos(Menu* menu, chronometer* tchrono, int count);
void stopSelectedChronos(Menu* menu, chronometer* tchrono, int count);
void clearSelectedChronos(Menu* menu, chronometer* tchrono, int count);
void setChronoScreen(Menu* menu, chronometer* tchrono, int menuSelOnly);
void setPresetChrono(Menu* menu, chronometer* tchrono);
int getLastCompleteChrono();
void checkChronoComplete(chronometer* chronoarray);
void viewChrono(Menu* menu, chronometer* chrnarr);

#endif
