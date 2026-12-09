#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <gint/keyboard.h>

#include "compat.hpp"
#include "inputGUI.hpp"
#include "menuGUI.hpp"
#include "keyboardProvider.hpp"
#include "graphicsProvider.hpp"
#include "settingsProvider.hpp"

key_event_t getLastKeyEvent(); // from keyboardProvider.cpp

// The OS character picker is not available under gint
short selectCharacterAux() {
  return 0;
}

// Maps the last key press to a character, 0 if it does not type one.
static char charFromEvent(key_event_t ev, int lowercase, int type, int symbols) {
  char c = 0;
  if(ev.alpha) {
    switch(ev.key) {
      case KEY_XOT: c='A'; break;   case KEY_LOG: c='B'; break;
      case KEY_LN: c='C'; break;    case KEY_SIN: c='D'; break;
      case KEY_COS: c='E'; break;   case KEY_TAN: c='F'; break;
      case KEY_FRAC: c='G'; break;  case KEY_FD: c='H'; break;
      case KEY_LEFTP: c='I'; break; case KEY_RIGHTP: c='J'; break;
      case KEY_COMMA: c='K'; break; case KEY_ARROW: c='L'; break;
      case KEY_7: c='M'; break;     case KEY_8: c='N'; break;
      case KEY_9: c='O'; break;     case KEY_4: c='P'; break;
      case KEY_5: c='Q'; break;     case KEY_6: c='R'; break;
      case KEY_MUL: c='S'; break;   case KEY_DIV: c='T'; break;
      case KEY_1: c='U'; break;     case KEY_2: c='V'; break;
      case KEY_3: c='W'; break;     case KEY_ADD: c='X'; break;
      case KEY_SUB: c='Y'; break;   case KEY_0: c='Z'; break;
      case KEY_DOT: c=' '; break;   case KEY_EXP: c='"'; break;
    }
    if(c >= 'A' && c <= 'Z' && lowercase) c += 32;
  } else if(ev.shift) {
    switch(ev.key) {
      case KEY_DOT: c='='; break;
      case KEY_ADD: c='['; break;
      case KEY_SUB: c=']'; break;
    }
  } else {
    switch(ev.key) {
      case KEY_0: c='0'; break; case KEY_1: c='1'; break; case KEY_2: c='2'; break;
      case KEY_3: c='3'; break; case KEY_4: c='4'; break; case KEY_5: c='5'; break;
      case KEY_6: c='6'; break; case KEY_7: c='7'; break; case KEY_8: c='8'; break;
      case KEY_9: c='9'; break;
      case KEY_DOT: c='.'; break;
      case KEY_SUB: c='-'; break;  case KEY_ADD: c='+'; break;
      case KEY_MUL: c='*'; break;  case KEY_DIV: c='/'; break;
      case KEY_COMMA: c=','; break;
      case KEY_LEFTP: c='('; break; case KEY_RIGHTP: c=')'; break;
    }
  }
  if(type != INPUTTYPE_NORMAL) {
    if(c >= '0' && c <= '9') return c;
    if(c == '.' && type == INPUTTYPE_NUMERIC && !symbols) return c;
    return 0;
  }
  return c;
}

// Fixed-width cells keep the date and time separators lined up.
int doTextInput(textInput* input) {
  const int cell = 18;
  int visible = input->width - 1;   // last cell is reserved for the cursor
  int left = (input->x-1)*cell + 6;
  int boxWidth = input->width == 21 ? DWIDTH - left : input->width*cell;
  int top = input->y*24;
  int lowercase = 0;
  int len = strlen(input->buffer);
  if(input->cursor > len) input->cursor = len;

  // a key that started the input is handled like any other key
  int pending = input->key;
  while(1) {
    if(input->cursor < input->start) input->start = input->cursor;
    if(input->cursor >= input->start + visible) input->start = input->cursor - visible + 1;
    len = strlen(input->buffer);

    drawRectangle(left, top-1, boxWidth, 26, COLOR_WHITE);
    for(int i = 0; i < visible && input->start+i < len; i++) {
      char one[2] = {input->buffer[input->start+i], 0};
      int w = 0, h = 0;
      dsize(one, NULL, &w, &h);
      dtext(left + i*cell + (cell-w)/2, top+7, C_BLACK, one);
    }
    int cx = left + (input->cursor-input->start)*cell;
    drawRectangle(cx, top+2, 2, 20, COLOR_BLACK);
    drawLine(left, top-1, left+boxWidth-1, top-1, COLOR_GRAY);
    drawLine(left, top+23, left+boxWidth-1, top+23, COLOR_GRAY);
    if(input->width != 21) {
      drawLine(left, top-1, left, top+23, COLOR_GRAY);
      drawLine(left+boxWidth-1, top-1, left+boxWidth-1, top+23, COLOR_GRAY);
    }
    if(input->type == INPUTTYPE_DATE) {
      int f = getSetting(SETTING_DATEFORMAT);
      int a = (f == 2) ? 4 : 2, b = (f == 2) ? 6 : 4;
      drawLine(left+cell*a, top-1, left+cell*a, top+23, COLOR_GRAY);
      drawLine(left+cell*b, top-1, left+cell*b, top+23, COLOR_GRAY);
    } else if(input->type == INPUTTYPE_TIME) {
      drawLine(left+cell*2, top-1, left+cell*2, top+23, COLOR_GRAY);
      drawLine(left+cell*4, top-1, left+cell*4, top+23, COLOR_GRAY);
    } else if(input->type == INPUTTYPE_NORMAL) {
      drawRectangle(0, top+30, DWIDTH, 14, COLOR_WHITE);
      dtext(left, top+32, COLOR_GRAY, lowercase ? "F5: abc" : "F5: ABC");
    }

    int key = 0;
    if(pending) { key = pending; pending = 0; }
    else mGetKey(&key);
    input->key = key;
    key_event_t ev = getLastKeyEvent();

    if(key == KEY_CTRL_EXE || (key == KEY_CTRL_F6 && input->acceptF6)) {
      if(!input->forcetext || strlen(input->buffer) > 0) return INPUT_RETURN_CONFIRM;
      mMsgBoxPush(4);
      multiPrintXY(3, 2, "Field can't be\nleft blank.",
                   TEXT_MODE_TRANSPARENT_BACKGROUND, TEXT_COLOR_BLACK);
      closeMsgBox();
    } else if(key == KEY_CTRL_EXIT) {
      return INPUT_RETURN_EXIT;
    } else if(key == KEY_CTRL_F1 || key == KEY_CTRL_F2) {
      return INPUT_RETURN_KEYCODE;
    } else if(key == KEY_CTRL_F5 && input->type == INPUTTYPE_NORMAL) {
      lowercase = !lowercase;
    } else if(key == KEY_CTRL_LEFT) {
      if(input->cursor > 0) input->cursor--;
    } else if(key == KEY_CTRL_RIGHT) {
      if(input->cursor < len) input->cursor++;
    } else if(key == KEY_CTRL_DEL) {
      if(input->cursor > 0) {
        memmove(input->buffer + input->cursor - 1, input->buffer + input->cursor,
                len - input->cursor + 1);
        input->cursor--;
      }
    } else if(key == KEY_CTRL_AC) {
      input->buffer[0] = 0;
      input->cursor = 0;
      input->start = 0;
    } else if(key) {
      char c = charFromEvent(ev, lowercase, input->type, input->symbols);
      if(c && len < input->charlimit) {
        memmove(input->buffer + input->cursor + 1, input->buffer + input->cursor,
                len - input->cursor + 1);
        input->buffer[input->cursor++] = c;
      }
    }
  }
  return INPUT_RETURN_CONFIRM;
}
