#ifndef __IMAGEGUI_H
#define __IMAGEGUI_H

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
#include "tjpgd.h"

typedef display_graph TDispGraph;
typedef struct {
  int fp;        /* File pointer for input function */
  INT xoff;    /* Image cursor */
  INT yoff;    /* Image cursor */
  TDispGraph Graph;
} IODEV;
void viewImage(char* filename);
UINT in_func (JDEC* jd, BYTE* buff, UINT nbyte);
UINT out_func (JDEC* jd, void* bitmap, JRECT* rect);

#endif