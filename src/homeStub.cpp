// Temporary: lets the add-in link and run before the GUI files are ported.
// Remove each stub when you add the real file that defines it.
#include <gint/display.h>
#include <gint/keyboard.h>
#include <gint/gdb.h>
#include "timeProvider.hpp"
#include "homeGUI.hpp"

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
    dtext(20, 150, C_BLACK, "EXE: refresh clock");
    dupdate();

    key_event_t ev = getkey();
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
