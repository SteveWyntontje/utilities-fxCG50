#ifndef __KEYBOARDPROVIDER_H
#define __KEYBOARDPROVIDER_H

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


#define MGETKEY_MODE_NORMAL 0
#define MGETKEY_MODE_RESTRICT_SETTINGS 1
#define MGETKEY_MODE_RESTRICT_RESTART 2 // when set, user can't jump to home with Shift+Exit
#define MGETKEY_MODE_RESTRICT_SETTINGS_RESTART 3 // same as above but user can't open settings either.
void saveVRAMandCallSettings();
void mGetKey(int* key, int darkenStatus=0);
void setmGetKeyMode(int mode);
unsigned int SetGetkeyToMainFunctionReturnFlag(unsigned int enabled);

#endif