#include "compat.hpp"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <alloca.h>
#include <setjmp.h>

#include "settingsProvider.hpp"
#include "hardwareProvider.hpp"
#include "keyboardProvider.hpp"
#include "constantsProvider.hpp"
#include "versionProvider.hpp"
#include "timeGUI.hpp"
#include "menuGUI.hpp"
#include "homeGUI.hpp"
#include "chronoProvider.hpp"
#include "firstRunGUI.hpp"
#include "aboutGUI.hpp"
#include "graphicsProvider.hpp"
#include "timeProvider.hpp"
#include "debugGUI.hpp"
jmp_buf utilities_return;
extern color_t* VRAM_base;
int main()
{
  // Add-in entry point
  
  // returning here just restarts the main flow
  setjmp(utilities_return);
  VRAM_base = gint_vram;
  //Load settings
  loadSettings();
  
  // Adjust UI and HW values according to settings
  // Set brightness if setting is set
  setBrightnessToStartupSetting();
  
  if(!getSetting(SETTING_ACTIVATION_STATUS)) {
    firstRunWizard();
    RTCunadjustedWizard(0);
  } else {
    RTCunadjustedWizard(1);
    if(isBuildExpired()) buildExpiredScreen();
  }
  // load chronos
  chronometer* chrono;
  chrono = (chronometer*)alloca(NUMBER_OF_CHRONO*sizeof(chronometer));
  loadChronoArray(chrono, NUMBER_OF_CHRONO);
  
  setChronoArrayPtr(chrono); //needed by the checkChronoComplete function

#ifdef LOG_BATTERY_VOLTAGE
  // log battery voltage on every start-up
  char smemfile[50];
  strcpy(smemfile, SMEM_PREFIX"battlog.txt");
  unsigned short pFile[sizeof(smemfile)*2]; // Make buffer
  Bfile_StrToName_ncpy(pFile, (unsigned char*)smemfile, strlen(smemfile)+1); 
  int hFile = Bfile_OpenFile_OS(pFile, READWRITE, 0); // Get handle
  int size = 1, justcreated=0;
  if(hFile < 0) // Check if it opened
  {
    justcreated=1;
    //error, file doesn't exist. create it
    int BCEres = Bfile_CreateEntry_OS(pFile, CREATEMODE_FILE, &size);
    if(BCEres < 0) // Did it create?
    {
      return 2; //error: file doesn't exist and yet can't be created.
    }
    hFile = Bfile_OpenFile_OS(pFile, READWRITE, 0); // Get handle
    // Check if it opened now that we created it:
    if(hFile < 0) return 3;
  }
  //file exists (even if it didn't exist before) and is open. write new contents
  char newentry[50];
  itoa(currentUEBT()/1000, (unsigned char*)newentry);
  strcat(newentry, (char*)",");
  unsigned char voltbuffer[20] = "";
  itoa(GetMainBatteryVoltage(1), voltbuffer);
  strcat(newentry, (char*)voltbuffer);
  strcat(newentry, (char*)"\r\n");

  int oldsize = Bfile_GetFileSize_OS(hFile);
  if(!justcreated) Bfile_SeekFile_OS(hFile, oldsize); //move cursor to end
  Bfile_WriteFile_OS(hFile, newentry, strlen(newentry));
  Bfile_CloseFile_OS(hFile);
#endif
  
  while(1) {
    homeScreen();
    masterControl(); //only accessible when homeScreen returns, and it shouldn't return unless we want to access masterControl.
  }
}

