#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "compat.hpp"
#include "selectorGUI.hpp"
#include "inputGUI.hpp"
#include "timeGUI.hpp"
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
    if(selector->type == SELECTORTYPE_LONGDATEFORMAT) {
      drawRectangle(0, 4*24, DWIDTH, 24, COLOR_WHITE);
      drawLongDate(4*24+4, selector->value, COLOR_BLACK, COLOR_WHITE);
    } else {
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
      case KEY_CHAR_0: case KEY_CHAR_1: case KEY_CHAR_2: case KEY_CHAR_3: case KEY_CHAR_4:
      case KEY_CHAR_5: case KEY_CHAR_6: case KEY_CHAR_7: case KEY_CHAR_8: case KEY_CHAR_9:
        if(selector->type != SELECTORTYPE_BACKLIGHT_DURATION &&
           selector->type != SELECTORTYPE_LONGDATEFORMAT) {
          int ndigits = 9;
          if(selector->max && selector->max != -1) {
            int v = selector->max;
            for(ndigits = 0; v != 0; ndigits++) v /= 10;
          }
          char nvals[25] = "";
          textInput input;
          input.type = INPUTTYPE_NUMERIC;
          input.charlimit = ndigits;
          input.width = ndigits + 1;
          input.x = 5;
          input.y = 5;
          input.key = key;
          input.buffer = nvals;
          clearRow(5);
          if(selector->type == SELECTORTYPE_TIMEOUT_MINUTES)
            mPrintXY(9, 5, "Minutes", TEXT_MODE_TRANSPARENT_BACKGROUND, TEXT_COLOR_BLACK);
          int res = doTextInput(&input);
          if(res == INPUT_RETURN_CONFIRM && strlen(nvals)) {
            int nval = 0;
            for(const char* p = nvals; *p; p++) nval = nval*10 + (*p - '0');
            if(nval >= selector->min && (selector->max == -1 || nval <= selector->max)) {
              selector->value = nval;
              if(selector->type == SELECTORTYPE_INSTANT_RETURN) return SELECTOR_RETURN_INSTANT;
            }
          }
        }
        break;
    }
  }
  return SELECTOR_RETURN_EXIT;
}
