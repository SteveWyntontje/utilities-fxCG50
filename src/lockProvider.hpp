#ifndef __LOCKPROVIDER_H
#define __LOCKPROVIDER_H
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

#define RETURN_PASSWORD_MATCH 0
#define RETURN_PASSWORD_NOHASH 1
#define RETURN_PASSWORD_MISMATCH 2


void hashPassword(unsigned char* password, unsigned char* hash);
int comparePasswordHash(unsigned char* inputPassword);
int savePassword(unsigned char* password);
int isPasswordSet(void);

#endif 
