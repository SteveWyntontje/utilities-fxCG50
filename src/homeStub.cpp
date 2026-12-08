// Temporary: lets the add-in link and run before the GUI files are ported.
// Remove each stub when you add the real file that defines it.
#include <gint/display.h>
#include <gint/keyboard.h>
#include <gint/gdb.h>
#include "timeProvider.hpp"
#include "homeGUI.hpp"
#include "menuGUI.hpp"
#include "chronoProvider.hpp"

// Temporary stubs needed by keyboardProvider.cpp
void settingsMenu() {}
void checkChronoComplete(chronometer* c) { (void)c; }
void stopAndUninstallStubTimer() {}

static void testMenu() {
  MenuItem items[3];
  items[0].text = (char*)"First";
  items[1].text = (char*)"Checkbox";
  items[1].type = MENUITEM_CHECKBOX;
  items[2].text = (char*)"Third";
  Menu menu;
  menu.items = items;
  menu.numitems = 3;
  menu.nodatamsg = NULL;
  menu.title = (char*)"Test menu";
  dclear(C_WHITE);
  while(doMenu(&menu) == MENU_RETURN_SELECTION) {
    if(menu.selection == 2) items[1].value = !items[1].value;
  }
}

void homeScreen(int isLocked) {
  (void)isLocked;
  gdb_start_on_exception();
  const char* status = "F1: start GDB  MENU: leave";
  while(1) {
    char time[24] = "";
    char date[24] = "";
    currentTimeToString(time);
    currentDateToString(date);

    dclear(C_WHITE);
    dtext(20, 40, C_BLACK, "Utilities (gint port)");
    dtext(20, 70, C_BLACK, date);
    dtext(20, 90, C_BLACK, time);
    dtext(20, 130, C_BLACK, status);
    dtext(20, 150, C_BLACK, "EXE: refresh  F2: test menu");
    dupdate();

    key_event_t ev = getkey();
    if(ev.key == KEY_F2) testMenu();
    if(ev.key == KEY_F1) {
      status = (gdb_start() < 0) ? "GDB: USB setup failed" : "GDB started";
    }
  }
}

void masterControl() {}
void firstRunWizard() {}
void RTCunadjustedWizard(int a, int b) { (void)a; (void)b; }
int isBuildExpired() { return 0; }
void buildExpiredScreen() {}
