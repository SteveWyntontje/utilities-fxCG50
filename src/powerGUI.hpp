#ifndef __POWERGUI_H
#define __POWERGUI_H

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

void setPoweroffTimeout();
void setBacklightTimeout();
void setBacklightLevel();
void powerInformation();
int getPLLinfo(unsigned int PLL, char** freqstr, char** statusstr, int* color);

#endif