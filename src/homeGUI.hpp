#ifndef __HOMEGUI_H
#define __HOMEGUI_H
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

void homeScreen(int isLocked = 0);
void powerMenu(int* pane_keycache);
void lightMenu(int* pane_keycache);
void timeMenu(int* pane_keycache);
void memsysMenu(int* pane_keycache);
void toolsMenu(int* pane_keycache);
void handleHomePane(int key, int* pane_keycache);
void paneHandleBasicKeys(int retkey, int* pane_keycache);
void eventsPane(int retkey, int* pane_keycache);
void memoryUsagePane(int retkey, int* pane_keycache);

#endif