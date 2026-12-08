#ifndef __LOCKGUI_H
#define __LOCKGUI_H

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
#include <setjmp.h>
int passwordInput(int x, int y, unsigned char* buffer);
int setPassword();
int unlockCalc();
int lockCalc();
void lockApp();
extern jmp_buf utilities_return;
void openRunMat();
void returnToUtilitiesHandler();
#endif