
#ifndef INC_LCDTOUCH_H_
#define INC_LCDTOUCH_H_

#include "lcdDriver.h"
#include "lcdGui.h"


#define TP_PRESS_DOWN           0x80
#define TP_PRESSED              0x40

//Touch screen structure
typedef struct {
	POINT Xpoint0;
	POINT Ypoint0;
	POINT Xpoint;
	POINT Ypoint;
	uint8_t chStatus;
	uint8_t chType;
	int16_t iXoff;
	int16_t iYoff;
	float fXfac;
	float fYfac;
	//Select the coordinates of the XPT2046 touch
	//  screen relative to what scan direction
	LCD_SCAN_DIR TP_Scan_Dir;
}TP_DEV;

//Brush structure
typedef struct{
	POINT Xpoint;
	POINT Ypoint;
	COLOR Color;
	DOT_PIXEL DotPixel;
}TP_DRAW;

// ---

extern uint32_t Spi1BaudRatePrescalerDefault;

// ---

void Touchpad_Init( LCD_SCAN_DIR Lcd_ScanDir );

void getTouchpad(int16_t *tpX, int16_t *tpY);

#endif /* INC_LCDTOUCH_H_ */
