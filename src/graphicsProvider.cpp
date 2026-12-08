#include "compat.hpp"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "graphicsProvider.hpp"
#include "settingsProvider.hpp"
#include "stringsProvider.hpp"

color_t* VRAM_base; // set to gint_vram after every dupdate()

void drawRectangle(int x, int y, int width, int height, unsigned short color) {
  color_t* s = VRAM_base;
	s+=(y*DWIDTH)+x;
	while(height--){
		for(int w=width;w--;)
			*s++=color;
		s+=DWIDTH-width;
	}
}

// Algorithm found on:
// http://members.chello.at/easyfilter/bresenham.html
void drawLine(int x0, int y0, int x1, int y1, int color) {
   int dx =  __builtin_abs(x1-x0), sx = x0<x1 ? 1 : -1;
   int dy = -__builtin_abs(y1-y0), sy = y0<y1 ? 1 : -1;
   int err = dx+dy;                                           /* error value e_xy */
                                                    
   for (;;) {                                                 /* loop */
      plot(x0,y0,color);                              
      int e2 = 2*err;                                   
      if (e2 >= dy) {                                         /* e_xy+e_x > 0 */
         if (x0 == x1) break;                       
         err += dy; x0 += sx;                       
      }                                             
      if (e2 <= dx) {                                         /* e_xy+e_y < 0 */
         if (y0 == y1) break;
         err += dx; y0 += sy;
      }
   }
}

// Wikipedia/Bresenham 
void drawFilledCircle(int centerx, int centery, int radius, color_t color) { 
  int f = 1 - radius;
  int ddF_x = 1;
  int ddF_y = -2 * radius;
  int x = 0;
  int y = radius;
  
  drawLine(centerx, centery + radius, centerx, centery - radius, color);
  drawLine(centerx + radius, centery, centerx - radius, centery, color);
  
  while(x < y) {
    if(f >= 0) {
      y--;
      ddF_y += 2;
      f += ddF_y;
    }
    x++;
    ddF_x += 2;
    f += ddF_x;
    drawLine(centerx + x, centery + y, centerx - x, centery + y, color);
    drawLine(centerx + x, centery - y, centerx - x, centery - y, color);
    drawLine(centerx + y, centery + x, centerx - y, centery + x, color);
    drawLine(centerx + y, centery - x, centerx - y, centery - x, color);
  } 
}

void drawCircularCountdownIndicator(int centerx, int centery, int radius, color_t colorfg,
                                    color_t colorbg, int inner, int swap) {
  drawFilledCircle(centerx, centery, radius, colorfg);
  drawFilledCircle(centerx, centery, radius-2, swap ? colorfg : colorbg);
  drawFilledCircle(centerx, centery, inner, swap ? colorbg : colorfg);
}

//ReplaceColor By Kerm:
void replaceColorInArea(int x, int y, int width, int height, color_t color_old, color_t color_new) { 
  color_t* VRAM = VRAM_base; 
  VRAM += (y*DWIDTH)+x; 
  for(int j=0; j<height; VRAM += (DWIDTH-width), j++) { 
    for(int i=0; i<width; VRAM++, i++) { 
       if (*VRAM == color_old) *VRAM = color_new; 
    } 
  } 
}

void invertArea(short x, short y, short width, short height) {
  color_t* VRAM = VRAM_base; 
  VRAM += (y*DWIDTH)+x; 
  for(int j=0; j<height; VRAM += (DWIDTH-width), j++) { 
    for(int i=0; i<width; VRAM++, i++) { 
       *VRAM ^= 0xFFFF;
    } 
  } 
}

void darkenStatusbar() {
  replaceColorInArea(0, 0, LCD_WIDTH_PX, 24, COLOR_BLACK, COLOR_GRAY);
  replaceColorInArea(0, 0, LCD_WIDTH_PX, 24, COLOR_WHITE, COLOR_BLACK);
  replaceColorInArea(0, 0, LCD_WIDTH_PX, 24, COLOR_BLUE, COLOR_ORANGE);
}
void darkenFkeys(int numkeys) {
  replaceColorInArea(0, LCD_HEIGHT_PX-24, LCD_WIDTH_PX-64*(6-numkeys), 24, COLOR_BLACK, COLOR_GRAY);
  replaceColorInArea(0, LCD_HEIGHT_PX-24, LCD_WIDTH_PX-64*(6-numkeys), 24,
                     COLOR_WHITE, COLOR_BLACK);
}
void drawArrowDown(int bottomX, int bottomY, int color) {
  drawLine(bottomX-7,bottomY-7,bottomX,bottomY,color);
  drawLine(bottomX-8,bottomY-7,bottomX,bottomY+1,color); //double thickness of line
  drawLine(bottomX+1,bottomY,bottomX+8,bottomY-7,color);
  drawLine(bottomX+1,bottomY+1,bottomX+9,bottomY-7,color); //double thickness of line
}
void drawFkeyPopup(int Fkey, const char* title) {
 /* draws a big popup pointing to a Fkey (index zero based, F1 = 0, F6 = 5) with the selected color
  * scheme. PrintXY text inside the popup starts at X=2 and Y=2
  */
  int fgcolor = COLOR_BLACK;
  int bgcolor = COLOR_WHITE;
  if (getSetting(SETTING_THEME)) {
    fgcolor = COLOR_WHITE;
    bgcolor = COLOR_BLACK;
  }
#define FKEY_C1X 18
#define FKEY_C1Y 24*2
#define FKEY_C2X 18*20
#define FKEY_C2Y 24*2
#define FKEY_C3X 18*20
#define FKEY_C3Y 24*8-12
  drawRectangle(FKEY_C1X-2, FKEY_C1Y-2, FKEY_C3X-FKEY_C1X+4, FKEY_C3Y-FKEY_C1X-25, fgcolor);
  drawRectangle(FKEY_C1X, FKEY_C1Y, FKEY_C3X-FKEY_C1X, FKEY_C3Y-FKEY_C1X-29, bgcolor);

  drawLine(FKEY_C1X, FKEY_C1Y+23, FKEY_C2X-1, FKEY_C2Y+23, COLOR_GRAY);
  drawRectangle(FKEY_C1X, FKEY_C1Y, FKEY_C2X-FKEY_C1X, 23, COLOR_LIGHTGRAY);

  drawArrowDown(31+Fkey*64, 190, fgcolor);
  drawLine(23+Fkey*64, 181, 40+Fkey*64, 181, bgcolor);
  drawLine(24+Fkey*64, 182, 39+Fkey*64, 182, bgcolor);

  int textX = FKEY_C3X-111-4;
  int textY = FKEY_C3Y-14-20;
  dtext(textX, textY, fgcolor, "...or press: [EXIT]");

  mPrintXY(2, 2, title, TEXT_MODE_TRANSPARENT_BACKGROUND, TEXT_COLOR_BLUE);
}
void CopySpriteMasked(const unsigned short* data, int x, int y, int width, int height, 
                      unsigned short maskcolor) {
  color_t* VRAM = VRAM_base; 
  VRAM += (DWIDTH*y + x); 
  while(height--) {
    int i=width;
    while(i--){
      if(*data!=maskcolor) {
        *(VRAM++) = *(data++);
      } else {
        ++VRAM;
        ++data;
      }
    }
    VRAM += (DWIDTH-width);
  }
}

void CopySpriteNbitMasked(const unsigned char* data, int x, int y, int width, int height,
                          const color_t* palette, color_t maskColor, unsigned int bitwidth) {
  color_t* VRAM = VRAM_base;
  VRAM += (DWIDTH*y + x);
  int offset = 0;
  unsigned char buf = 0;
  for(int j=y; j<y+height; j++) {
    int availbits = 0;
    for(int i=x; i<x+width;  i++) {
      if (!availbits) {
        buf = data[offset++];
        availbits = 8;
      }
      color_t thisthis = ((color_t)buf>>(8-bitwidth));
      color_t color = palette[(color_t)thisthis];
      if(color != maskColor) *VRAM = color;
      VRAM++;
      buf<<=bitwidth;
      availbits-=bitwidth;
    }
    VRAM += (DWIDTH-width);
  }
}

// the following function will draw a variation of the Segvault logo,
// starting at screen coordinates x,y
// w: 101
// h: 44
static const unsigned char logoLines[]={
  // S, E, G:
  0, 10, 10, 0,
  1, 11, 10, 20,
  0, 30, 9, 21,
  14, 10, 24, 0,
  15, 11, 24, 20,
  14, 11, 14, 20,
  15, 21, 24, 30,
  28, 10, 38, 0,
  28, 11, 28, 20,
  29, 21, 38, 30,
  38, 29, 38, 20,
  37, 19, 34, 16,
  // V:
  42, 0, 47, 30,
  52, 0, 47, 30,
  // A, U, L, T:
  52, 30, 57, 0,
  62, 30, 57, 0,
  66, 0, 66, 20,
  67, 21, 76, 30,
  76, 29, 76, 0,
  80, 0, 80, 30,
  81, 29, 90, 20,
  94, 0, 94, 30,
  89, 10, 99, 0
};

void drawSegvaultLogo(int x, int y) {
  int i;
  for(i = 0; i < 12*4; i += 4) {
    drawLine(x+logoLines[i], y+logoLines[i+1], x+logoLines[i+2], y+logoLines[i+3], COLOR_BLACK);
    drawLine(x+logoLines[i]+1, y+logoLines[i+1], x+logoLines[i+2]+1, y+logoLines[i+3], COLOR_BLACK);
  }
  for(; i < 14*4; i += 4) {
    drawLine(x+logoLines[i], y+logoLines[i+1], x+logoLines[i+2], y+logoLines[i+3], 0x02BF);
    drawLine(x+logoLines[i]+1, y+logoLines[i+1], x+logoLines[i+2]+1, y+logoLines[i+3], 0x02BF);
  }
  for(; i < 23*4; i += 4) {
    drawLine(x+logoLines[i], y+logoLines[i+1], x+logoLines[i+2], y+logoLines[i+3], 0x04BF);
    drawLine(x+logoLines[i]+1, y+logoLines[i+1], x+logoLines[i+2]+1, y+logoLines[i+3], 0x04BF);
  }
  int mx = x+16, my=y+35;
  dtext(mx, my, COLOR_BLACK, "BROAD LEAPS");
}

static const color_t fullColorsForText[] =
{COLOR_BLACK, COLOR_BLUE, COLOR_LIMEGREEN, COLOR_CYAN, COLOR_RED,
  COLOR_MAGENTA, COLOR_YELLOW, COLOR_WHITE};
int textColorToFullColor(int textcolor) {
  return fullColorsForText[textcolor % (sizeof(fullColorsForText)/sizeof(color_t))];
}

void progressMessage(const char* message, int cur, int total) {
  drawRectangle(42, 72, 300, 72, COLOR_LIGHTGRAY);
  dtext(52, 84, COLOR_BLACK, (message && message[0]) ? message : "Please wait");
  if(total > 0) drawRectangle(52, 112, 280*cur/total, 16, COLOR_BLUE);
  dupdate();
  VRAM_base = gint_vram;
}
void closeProgressMessage() {
  // caller must redraw the screen
}

void printCentered(char* text, int y, int FGC, int BGC) {
  dtext_opt(LCD_WIDTH_PX/2, y, FGC, BGC, DTEXT_CENTER, DTEXT_TOP, text, -1);
}

void clearLine(int x, int y, color_t color) {
  // clear text line. x and y are text cursor coordinates
  // this is meant to achieve the same effect as using PrintXY with a line full of spaces
  // (except it doesn't waste bytes with strings made of the space character).
  int width=LCD_WIDTH_PX;
  if(x>1) width = 24*(21-x);
  drawRectangle((x-1)*18, y*24, width, 24, color);
}

void mPrintXY(int x, int y,const char*msg, int mode, int color) {
  int fg = textColorToFullColor(color);
  int bg = (mode & TEXT_MODE_TRANSPARENT_BACKGROUND) ? C_NONE : COLOR_WHITE;
  if(mode & TEXT_MODE_INVERT) { bg = fg; fg = COLOR_WHITE; }
  // 18x24 text cells below the 24px status area
  dtext_opt((x-1)*18+6, y*24+7, fg, bg, DTEXT_LEFT, DTEXT_TOP, msg, -1);
}

void multiPrintXY(int x, int y, const char* msg, int mode, int color) {
  char token[50];
  while(*msg) {
    msg = toksplit((char*)msg, '\n', token, 50);
    mPrintXY(x, y++, token, mode, color);
  }
}

void multiPrintMini(int x, int y, const char* msg, int fgcolor) {
  char token[100];
  while(*msg) {
    msg = toksplit((char*)msg, '\n', token, 100);
    dtext(x, y+24, fgcolor, token);
    x=0; y += 17;
  }
}

static int numberOfMsgBoxPushed = 0;
/* progressMessage and closeProgressMessage do not count towards this number, even though they push
 * and pop MsgBoxes. This is because in all code paths so far, mGetKey can't be used to "restart"
 * the add-in while a progressbar is shown
 */
void mMsgBoxPush(int lines) {
  int h = lines*24 + 12;
  drawRectangle(18, 108-h/2, 348, h, COLOR_BLACK);
  drawRectangle(20, 110-h/2, 344, h-4, COLOR_WHITE);
  numberOfMsgBoxPushed++;
}

void mMsgBoxPop() {
  // does not restore the background: redraw in the caller
  numberOfMsgBoxPushed--;
}

// useful when "restarting" the add-in
void popAllMsgBoxes() {
  while(0<numberOfMsgBoxPushed) {
    mMsgBoxPop();
  }
}
int getMsgBoxCount() {
  return numberOfMsgBoxPushed;
}

void drawScreenTitle(const char* title, const char* subtitle) {
  if(title != NULL) mPrintXY(1, 1, title, TEXT_MODE_TRANSPARENT_BACKGROUND, TEXT_COLOR_BLUE);
  if(subtitle != NULL) mPrintXY(1, 2, subtitle, TEXT_MODE_TRANSPARENT_BACKGROUND, TEXT_COLOR_BLACK);
}

void drawFkeyLabels(int f1, int f2, int f3, int f4, int f5, int f6) {
  int f[] = {f1, f2, f3, f4, f5, f6};
  for(int i = 0; i < 6; i++) {
    if(f[i] < 0) continue;
    // placeholder: shows the old OS icon number, replace with your own labels
    drawRectangle(i*64+1, LCD_HEIGHT_PX-22, 62, 22, COLOR_BLACK);
    dprint(i*64+4, LCD_HEIGHT_PX-16, COLOR_WHITE, "%04X", f[i]);
  }
}

int drawRGB24toRGB565(int r, int g, int b) {  
  return ((r / 8) << 11) | ((g / 4) << 5) | (b / 8);  
}

#define PISQUARED 9.869604401089358618834
double sine(double x) { 
  while (x > M_PI) x-=(2.f*M_PI); 
  while (x < -M_PI) x+=(2.f*M_PI); 
  const double B = 4/M_PI; 
  const double C = -4/(PISQUARED); 

  double y = B * x + C * x * fabs(x); 

  //  const float Q = 0.7775; 
  const double P = 0.224008178776; 

  y = P * (y * fabs(y) - y) + y;   // Q * y + P * y * __builtin_abs(y) 
  
  return y; 
} 

int ipow(int base, int exp) {
  int result = 1;
  while (exp) {
    if (exp & 1) result *= base;
    exp >>= 1;
    base *= base;
  }
  return result;
}