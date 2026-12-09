#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <alloca.h>
extern "C" {
#include <setjmp.h>
}

#include <gint/keyboard.h>
#include <gint/gint.h>
#include <gint/kmalloc.h>
#include "compat.hpp"
#include "keyboardProvider.hpp" 
#include "settingsGUI.hpp" 
#include "debugGUI.hpp"
#include "chronoProvider.hpp"
#include "chronoGUI.hpp"
#include "graphicsProvider.hpp"
#include "settingsProvider.hpp"

extern jmp_buf utilities_return;
extern color_t* VRAM_base;
static int mGetKeyMode = MGETKEY_MODE_NORMAL;

void flushSettings();

static int toCasioKey(key_event_t p) {
  switch(p.key) {
    case KEY_F1: return KEY_CTRL_F1;
    case KEY_F2: return KEY_CTRL_F2;
    case KEY_F3: return KEY_CTRL_F3;
    case KEY_F4: return KEY_CTRL_F4;
    case KEY_F5: return KEY_CTRL_F5;
    case KEY_F6: return KEY_CTRL_F6;
    case KEY_LEFT: return KEY_CTRL_LEFT;
    case KEY_RIGHT: return KEY_CTRL_RIGHT;
    case KEY_EXE: return KEY_CTRL_EXE;
    case KEY_DEL: return KEY_CTRL_DEL;
    case KEY_OPTN: return KEY_CTRL_OPTN;
    case KEY_SHIFT: return KEY_CTRL_SHIFT;
    case KEY_FD: return KEY_CTRL_FD;
    case KEY_UP: return p.shift ? KEY_CTRL_PAGEUP : KEY_CTRL_UP;
    case KEY_DOWN: return p.shift ? KEY_CTRL_PAGEDOWN : KEY_CTRL_DOWN;
    case KEY_EXIT: return p.shift ? KEY_CTRL_QUIT : KEY_CTRL_EXIT;
    case KEY_MENU: return p.shift ? KEY_CTRL_SETUP : KEY_CTRL_MENU;
    case KEY_VARS: return p.shift ? KEY_CTRL_PRGM : 0;
    case KEY_ACON: return KEY_CTRL_AC;
    case KEY_XOT: return p.alpha ? KEY_CHAR_A : KEY_CTRL_XTT;
    case KEY_0: return p.alpha ? KEY_CHAR_Z : KEY_CHAR_0;
    case KEY_5: return p.shift ? KEY_CTRL_FORMAT : KEY_CHAR_5;
    case KEY_7: return p.shift ? KEY_CTRL_CAPTURE : KEY_CHAR_7;
    case KEY_8: return p.shift ? KEY_CTRL_CLIP : KEY_CHAR_8;
    case KEY_9: return p.shift ? KEY_CTRL_PASTE : KEY_CHAR_9;
    case KEY_1: return KEY_CHAR_1;
    case KEY_2: return KEY_CHAR_2;
    case KEY_3: return KEY_CHAR_3;
    case KEY_4: return KEY_CHAR_4;
    case KEY_6: return KEY_CHAR_6;
    case KEY_COMMA: return KEY_CHAR_COMMA;
    case KEY_DIV: return KEY_CHAR_DIV;
    case KEY_DOT: return KEY_CHAR_DP;
    case KEY_LEFTP: return KEY_CHAR_LPAR;
    case KEY_SUB: return KEY_CHAR_MINUS;
    case KEY_MUL: return KEY_CHAR_MULT;
    case KEY_ADD: return KEY_CHAR_PLUS;
    case KEY_POWER: return KEY_CHAR_POW;
    case KEY_RIGHTP: return KEY_CHAR_RPAR;
    case KEY_COS: return KEY_CHAR_COS;
    case KEY_FRAC: return KEY_CHAR_FRAC;
    case KEY_LN: return KEY_CHAR_LN;
    case KEY_LOG: return KEY_CHAR_LOG;
    case KEY_NEG: return KEY_CHAR_PMINUS;
    case KEY_SIN: return KEY_CHAR_SIN;
    case KEY_SQUARE: return KEY_CHAR_SQUARE;
    case KEY_ARROW: return KEY_CHAR_STORE;
    case KEY_TAN: return KEY_CHAR_TAN;
  }
  return 0;
}

static key_event_t lastEvent;
key_event_t getLastKeyEvent() { return lastEvent; }

// Replaces GetKey: shows the screen, then waits for a key
static int waitKey() {
  color_t* drawn = gint_vram;
  dupdate();
  // keep the picture if gint switched buffers, since screens redraw partially
  if(gint_vram != drawn) memcpy(gint_vram, drawn, DWIDTH*DHEIGHT*2);
  VRAM_base = gint_vram;

  key_event_t ev = getkey_opt(GETKEY_MOD_SHIFT | GETKEY_MOD_ALPHA | GETKEY_BACKLIGHT |
                              GETKEY_REP_ARROWS | GETKEY_POWEROFF, NULL);
  lastEvent = ev;
  if(ev.key == KEY_MENU && !ev.shift) {
    gint_osmenu();
    return 0;
  }
  return toCasioKey(ev);
}

void saveVRAMandCallSettings() {
  void* backup = kmalloc(DWIDTH*DHEIGHT*2, NULL);
  if(backup) memcpy(backup, gint_vram, DWIDTH*DHEIGHT*2);
  settingsMenu();
  if(backup) {
    memcpy(gint_vram, backup, DWIDTH*DHEIGHT*2);
    kfree(backup);
  }
}

void mGetKey(int* key, int darkenStatus) {
  //managed GetKey. allows for entering the settings menu from most points in the add-in.
  while (1) {
    if(getSetting(SETTING_DISPLAY_STATUSBAR) && darkenStatus) darkenStatusbar();
    checkChronoComplete(getChronoArrayPtr());
    *key = waitKey();
    if (*key == KEY_CTRL_SETUP &&
        mGetKeyMode != MGETKEY_MODE_RESTRICT_SETTINGS &&
        mGetKeyMode != MGETKEY_MODE_RESTRICT_SETTINGS_RESTART) {
      saveVRAMandCallSettings();
      *key = 0;
    } else if (*key == KEY_CTRL_QUIT &&
               mGetKeyMode != MGETKEY_MODE_RESTRICT_RESTART &&
               mGetKeyMode != MGETKEY_MODE_RESTRICT_SETTINGS_RESTART) {
      flushSettings();
      stopAndUninstallStubTimer();
      popAllMsgBoxes();
      mGetKeyMode = MGETKEY_MODE_NORMAL;
      longjmp(utilities_return, 1);
    }
    return;
  }
}

void setmGetKeyMode(int mode) {
  mGetKeyMode = mode;
}

// The old OS hack has no use under gint
unsigned int SetGetkeyToMainFunctionReturnFlag(unsigned int enabled) {
  (void)enabled;
  return 0;
}
