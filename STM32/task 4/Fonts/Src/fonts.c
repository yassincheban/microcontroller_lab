/*
 * fonts.c
 *
 *  Created on: 09.02.2023
 *      Author: tilok
 */


/**************************Intermediate driver layer**************************/

#include "main.h"
#include "../Inc/fonts.h"
#include "../Inc/defaultFonts.h"
#include "../../Lcd/Inc/lcdDriver.h"
#include "../../Lcd/Inc/lcdGui.h"

CURRENT_FONT cfont;

extern LCD_DIS sLCD_DIS;
extern COLOR fColor, bColor;

// --------------------------------------------------------------------------------------------------------------------

void setFont(uint8_t font) {

   if      (font == 0)  cfont.font = SmallFont;
	else if (font == 1)  cfont.font = Sinclair_M;
	else if (font == 2)  cfont.font = BigFont;
	else if (font == 3)  cfont.font = OCR_A_Extended_M;
	else if (font == 4)  cfont.font = DotMatrix_M;
	else if (font == 5)  cfont.font = Segment18_XXL;
	else if (font == 10) cfont.font = SevenSegNumFontPlus;
	else if (font == 11) cfont.font = SevenSeg_XXXL_Num;
	else                 cfont.font = Sinclair_M;
	cfont.x_size =   * cfont.font;
	cfont.y_size =   *(cfont.font+1);
	cfont.offset =   *(cfont.font+2);
	cfont.numchars = *(cfont.font+3);
	cfont.c_space =  *(cfont.font+4);  }


// --------------------------------------------------------------------------------------------------------------------

void printxyChar(uint16_t x, uint16_t y, char c) {
  uint16_t xPos, hPos, yPos, vPos, cIndex, xByte, xBytes, vOffset, xMax, yMax, xColor;
  uint8_t fontLine, byte, i;

  xBytes = cfont.x_size / 8;
  if (c >= cfont.offset && (c - cfont.offset) < cfont.numchars)  cIndex = (((uint16_t)c - (uint16_t)cfont.offset) * (uint16_t)cfont.y_size * xBytes) + 5;
  else                                                           cIndex = 5;
  xMax = sLCD_DIS.LCD_Dis_Column;
  yMax = sLCD_DIS.LCD_Dis_Page;
  for (vPos=0; vPos < cfont.y_size; vPos++) {
	 vOffset = vPos * xBytes;
	 yPos = y + vPos;
	 for (hPos=x, xByte=0; xByte < xBytes; xByte++) {
	   	fontLine = *(cfont.font + cIndex + xByte + vOffset);
	   	for (i=0, byte=0x80; i < 8; i++, byte >>= 1) {
	   	   xPos = hPos + i;
	   	   if (xPos < xMax && yPos < yMax) {
	   		LCD_SetWindow(xPos, yPos, xPos, yPos);
	   		if (fontLine & byte) xColor = fColor;
		    else                 xColor = bColor;
	   		LCD_Write_16bData(xColor);  }  }
	   	hPos += i;  }  }  }


// --------------------------------------------------------------------------------------------------------------------

void printxyStr(uint16_t x, uint16_t y, char *str) {
	uint16_t i;

	for(i=0; str[i] != '\0'; i++) printxyChar(x+(cfont.x_size+cfont.c_space)*i, y, str[i]);  }


// --------------------------------------------------------------------------------------------------------------------

