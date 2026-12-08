#ifndef __STRINGSPROVIDER_H
#define __STRINGSPROVIDER_H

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

int isMBfirst(char s);
const char *toksplit(const char *src, const char tokchar, char *token, int lgh);
int strEndsWith(const char *str, const char *suffix);
void* memmem(char* haystack, int hlen, const char* needle, int nlen, int matchCase=1);
int strncpy_retlen(char* dest, const char* src, int n);
char* strncpy_replace(char* dest, const char* src, int n, char a, char b);
void stringToMini(char* dest, const char* orig);
int base32_decode(const unsigned char *encoded, unsigned char *result, int size);
int base32_validate(const char* string);
void itoa_zeropad(int n, char* buffer, int digits);

#endif