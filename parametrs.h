#ifndef __PARAMETRS_H__
#define __PARAMETRS_H__

//Все цвета
#define COLOR_CELL_EVEN    RGB(0xb8,0x86,0xb)
#define COLOR_CELL_NOTEVEN RGB(0xff,0xd7,0)
#define COLOR_FRAME_TABLE  RGB(0,0,0xff)
#define COLOR_STEP_TEXT    RGB(0xff,0,0)
#define COLOR_TRAECTORY    RGB(0,0,0)

//Максимальный размер доски
#define MAX_BOARD_CELS 400
#define MIN_BOARD_CELS 1


///////Интерфейс
#include <commctrl.h>
#pragma comment(lib,"Comctl32.lib");
#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
////////////////


#endif