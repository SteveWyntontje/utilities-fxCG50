#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "compat.hpp"
#include "selectorGUI.hpp"
#include "keyboardProvider.hpp"
#include "timeProvider.hpp"
#include "graphicsProvider.hpp"
#include "constantsProvider.hpp"

// clears from column 5 to the screen edge without wrapping around
static void clearRow(int y) {
  drawRectangle(72, y*24, DWIDTH-72, 24, COLOR_WHITE);
}

int doSelector(Selector* selector) {
  int key;
  int initialValue = selector->value; // so we can restore later

  if(selector->clearVRAM)
    dclear(C_WHITE);
  if(selector->title != NULL)
    drawScreenTitle(selector->title);
  if(selector->subtitle != NULL)
    mPrintXY(3, 2, selector->subtitle, TEXT_MODE_TRANSPARENT_BACKGROUND, TEXT_COLOR_BLACK);
  while(1)
  {
    clearRow(selector->type == SELECTORTYPE_LONGDATEFORMAT ? 3 : 4);
    if(selector->cycle == 1 || selector->value != selector->max)
      mPrintXY(5, (selector->type == SELECTORTYPE_LONGDATEFORMAT ? 3 : 4),
               "^", TEXT_MODE_TRANSPARENT_BACKGROUND, TEXT_COLOR_PURPLE); //arrow up
    clearRow(6);
    if(selector->cycle == 1 || selector->value != selector->min)
      mPrintXY(5, 6, "v", TEXT_MODE_TRANSPARENT_BACKGROUND, TEXT_COLOR_PURPLE); //arrow down
    clearRow(5);
    {
      char buffer1[50];
      switch(selector->type) {
        case SELECTORTYPE_MONTH:
          strcpy(buffer1, getMonthAsString(selector->value));
          break;
        case SELECTORTYPE_STARTUP_BRIGHTNESS:
          if(selector->value == 250) strcpy(buffer1, "Do not change");
          else sprintf(buffer1, "%d", selector->value);
          break;
        case SELECTORTYPE_BACKLIGHT_DURATION:
          sprintf(buffer1, "%d", selector->value/2);
          strcat(buffer1, " Minute");
          if(selector->value != 2 && selector->value != 3) strcat(buffer1, "s");
          if(selector->value % 2 != 0) strcat(buffer1, " 30 Sec.");
          break;
        case SELECTORTYPE_TIMEOUT_MINUTES:
          sprintf(buffer1, "%d", selector->value);
          strcat(buffer1, " Minute");
          if(selector->value != 1) strcat(buffer1, "s");
          break;
        case SELECTORTYPE_LONGDATEFORMAT:
          // no preview until drawLongDate is ported
          sprintf(buffer1, "Style %d", selector->value);
          break;
        default:
          sprintf(buffer1, "%d", selector->value);
          break;
      }
      mPrintXY(5, 5, buffer1, TEXT_MODE_TRANSPARENT_BACKGROUND, TEXT_COLOR_BLACK);
    }
    mGetKey(&key);
    switch(key) {
      case KEY_CTRL_DOWN:
        if (selector->value > selector->min) selector->value--;
        else if(selector->cycle) selector->value=selector->max;
        if(selector->type == SELECTORTYPE_INSTANT_RETURN) return SELECTOR_RETURN_INSTANT;
        break;
      case KEY_CTRL_UP:
        if (selector->max == -1 || selector->value < selector->max) selector->value++;
        else if(selector->cycle) selector->value=selector->min;
        if(selector->type == SELECTORTYPE_INSTANT_RETURN) return SELECTOR_RETURN_INSTANT;
        break;
      case KEY_CTRL_EXE:
        return SELECTOR_RETURN_SELECTION;
        break;
      case KEY_CTRL_EXIT:
        selector->value = initialValue;
        return SELECTOR_RETURN_EXIT;
    }
  }
  return SELECTOR_RETURN_EXIT;
}
