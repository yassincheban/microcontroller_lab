/*
 * lcdDriver.c
 *
 *  Created on: 27.01.2023
 *      Author: tilok
 */

/**************************Intermediate driver layer**************************/
#include <stdlib.h>

#include "main.h"
#include "../Inc/lcdDriver.h"
#include "../Inc/lcdGui.h"

LCD_DIS sLCD_DIS;

extern COLOR fColor, bColor;
extern SPI_HandleTypeDef hspi1;

/*******************************************************************************
function: Hardware reset
*******************************************************************************/

static void LCD_Reset(void) {
	LCD_RST_1;
	HAL_Delay(20);
	LCD_RST_0;
    HAL_Delay(20);
    LCD_RST_1;
    HAL_Delay(20);  }


/*******************************************************************************
function: set back light
*******************************************************************************/

void LCD_SetBackLight(uint16_t value) {
	PWM_SetValue(value);  }


/*******************************************************************************
function: Write register address and data
*******************************************************************************/

void SPI_Receive (uint8_t *data, int size)
{
	/************** STEPS TO FOLLOW *****************
	1. Wait for the BSY bit to reset in Status Register
	2. Send some Dummy data before reading the DATA
	3. Wait for the RXNE bit to Set in the status Register
	4. Read data from Data Register
	************************************************/

	while (size)
	{
		while (((SPI1->SR)&(1<<7))) {};  // wait for BSY bit to Reset -> This will indicate that SPI is not busy in communication
		SPI1->DR = 0;  // send dummy data
		while (!((SPI1->SR) &(1<<0))){};  // Wait for RXNE to set -> This will indicate that the Rx buffer is not empty
	  *data++ = (SPI1->DR);
		size--;
	}
}

void LCD_WriteReg(uint8_t Reg) {
	LCD_DC_0;
	LCD_CS_0;
	__HAL_SPI_ENABLE(&hspi1);
	SPI1->CR2 |= (1 << 12);
	while((SPI1->SR & (1 << 1)) == 0);
	*((volatile uint8_t *)(&SPI1->DR)) = Reg;
	while((SPI1->SR & (1 << 7)) || ((SPI1->SR & (1 << 0)) == 0)); // (1 << 7) -> Wait for not busy, (1 << 0) -> Wait for the receiving area to be empty
	LCD_CS_1;  }


void LCD_WriteData(uint8_t Data) {
	LCD_DC_1;
	LCD_CS_0;
	__HAL_SPI_ENABLE(&hspi1);
	SPI1->CR2 |= (1 << 12);
	while((SPI1->SR & (1 << 1)) == 0);
	*((volatile uint8_t *)(&SPI1->DR)) = Data;
	while((SPI1->SR & (1 << 7)) || ((SPI1->SR & (1 << 0)) == 0)); // (1 << 7) -> Wait for not busy, (1 << 0) -> Wait for the receiving area to be empty
	LCD_CS_1;  }



void LCD_Write(uint8_t Data) {
	__HAL_SPI_ENABLE(&hspi1);
	SPI1->CR2 |= (1 << 12);
	while((SPI1->SR & (1 << 1)) == 0);
	*((volatile uint8_t *)(&SPI1->DR)) = Data;
	while((SPI1->SR & (1 << 7)) || ((SPI1->SR & (1 << 0)) == 0)); } // (1 << 7) -> Wait for not busy, (1 << 0) -> Wait for the receiving area to be empty


/*******************************************************************************
function: Write register data
*******************************************************************************/

void LCD_Write_16bData(uint16_t Data) {
    LCD_DC_1;
    LCD_CS_0;
    __HAL_SPI_ENABLE(&hspi1);
    SPI1->CR2 |= (1 << 12);
    while((SPI1->SR & (1 << 1)) == 0);
    *((volatile uint8_t *)(&SPI1->DR)) = (Data >> 8) & 0xff;
    while((SPI1->SR & (1 << 7)) || ((SPI1->SR & (1 << 0)) == 0) || ((SPI1->SR & (1 << 1)) == 0)); // Wait for the receiving area to be empty
    *((volatile uint8_t *)(&SPI1->DR)) = Data & 0xff;
	while((SPI1->SR & (1 << 7)) || ((SPI1->SR & (1 << 0)) == 0)) ;
	LCD_CS_1;  }


/*******************************************************************************
function: Write register data
*******************************************************************************/

static void LCD_Write_AllData(uint16_t Data, uint32_t DataLen) {
    uint32_t i;

    LCD_DC_1;
    LCD_CS_0;
    __HAL_SPI_ENABLE(&hspi1);
    SPI1->CR2 |= (1 << 12);
    for(i = 0; i < DataLen; i++) {
    	while((SPI1->SR & (1 << 1)) == 0);
    	*((volatile uint8_t *)(&SPI1->DR)) = (Data >> 8) & 0xff;
    	while((SPI1->SR & (1 << 7)) || ((SPI1->SR & (1 << 0)) == 0) || ((SPI1->SR & (1 << 1)) == 0)); // Wait for the receiving area to be empty
    	*((volatile uint8_t *)(&SPI1->DR)) = Data & 0xff;
		while((SPI1->SR & (1 << 7)) || ((SPI1->SR & (1 << 0)) == 0)) ;   }
	LCD_CS_1;  }


/*******************************************************************************
function: Common register initialization
*******************************************************************************/

static void LCD_InitReg(void)
{
	__HAL_SPI_ENABLE(&hspi1);

	LCD_WriteReg(0XF9);
    LCD_WriteData(0x00);
    LCD_WriteData(0x08);

    LCD_WriteReg(0xC0);
    LCD_WriteData(0x19);//VREG1OUT POSITIVE
    LCD_WriteData(0x1a);//VREG2OUT NEGATIVE

    LCD_WriteReg(0xC1);
    LCD_WriteData(0x45);//VGH,VGL    VGH>=14V.
    LCD_WriteData(0x00);

    LCD_WriteReg(0xC2);	//Normal mode, increase can change the display quality, while increasing power consumption
    LCD_WriteData(0x33);

    LCD_WriteReg(0XC5);
    LCD_WriteData(0x00);
    LCD_WriteData(0x28);//VCM_REG[7:0]. <=0X80.

    LCD_WriteReg(0xB1);//Sets the frame frequency of full color normal mode
    LCD_WriteData(0xA0);//0XB0 =70HZ, <=0XB0.0xA0=62HZ
    LCD_WriteData(0x11);

    LCD_WriteReg(0xB4);
    LCD_WriteData(0x02); //2 DOT FRAME MODE,F<=70HZ.

    LCD_WriteReg(0xB6);//
    LCD_WriteData(0x00);
    LCD_WriteData(0x42);//0 GS SS SM ISC[3:0];
    LCD_WriteData(0x3B);

    LCD_WriteReg(0xB7);
    LCD_WriteData(0x07);

    LCD_WriteReg(0xE0);
    LCD_WriteData(0x1F);
    LCD_WriteData(0x25);
    LCD_WriteData(0x22);
    LCD_WriteData(0x0B);
    LCD_WriteData(0x06);
    LCD_WriteData(0x0A);
    LCD_WriteData(0x4E);
    LCD_WriteData(0xC6);
    LCD_WriteData(0x39);
    LCD_WriteData(0x00);
    LCD_WriteData(0x00);
    LCD_WriteData(0x00);
    LCD_WriteData(0x00);
    LCD_WriteData(0x00);
    LCD_WriteData(0x00);

    LCD_WriteReg(0XE1);
    LCD_WriteData(0x1F);
    LCD_WriteData(0x3F);
    LCD_WriteData(0x3F);
    LCD_WriteData(0x0F);
    LCD_WriteData(0x1F);
    LCD_WriteData(0x0F);
    LCD_WriteData(0x46);
    LCD_WriteData(0x49);
    LCD_WriteData(0x31);
    LCD_WriteData(0x05);
    LCD_WriteData(0x09);
    LCD_WriteData(0x03);
    LCD_WriteData(0x1C);
    LCD_WriteData(0x1A);
    LCD_WriteData(0x00);

    LCD_WriteReg(0XF1);
    LCD_WriteData(0x36);
    LCD_WriteData(0x04);
    LCD_WriteData(0x00);
    LCD_WriteData(0x3C);
    LCD_WriteData(0x0F);
    LCD_WriteData(0x0F);
    LCD_WriteData(0xA4);
    LCD_WriteData(0x02);

    LCD_WriteReg(0XF2);
    LCD_WriteData(0x18);
    LCD_WriteData(0xA3);
    LCD_WriteData(0x12);
    LCD_WriteData(0x02);
    LCD_WriteData(0x32);
    LCD_WriteData(0x12);
    LCD_WriteData(0xFF);
    LCD_WriteData(0x32);
    LCD_WriteData(0x00);

    LCD_WriteReg(0XF4);
    LCD_WriteData(0x40);
    LCD_WriteData(0x00);
    LCD_WriteData(0x08);
    LCD_WriteData(0x91);
    LCD_WriteData(0x04);

    LCD_WriteReg(0XF8);
    LCD_WriteData(0x21);
    LCD_WriteData(0x04);

    LCD_WriteReg(0X3A);	//Set Interface Pixel Format
    LCD_WriteData(0x55);
}


/********************************************************************************
function:	Set the display scan and color transfer modes
parameter:
		Scan_dir   :   Scan direction
		Colorchose :   RGB or GBR color format
********************************************************************************/

void LCD_SetGramScanWay(LCD_SCAN_DIR Scan_dir)
{
    uint16_t MemoryAccessReg_Data = 0; //addr:0x36
    uint16_t DisFunReg_Data = 0; //addr:0xB6

    // Gets the scan direction of GRAM
    switch (Scan_dir) {
    case L2R_U2D:
        MemoryAccessReg_Data = 0x08;//0x08 | 0X8
        DisFunReg_Data = 0x22;
        break;
    case L2R_D2U:
        MemoryAccessReg_Data = 0x08;
        DisFunReg_Data = 0x62;
        break;
    case R2L_U2D: //0X4
        MemoryAccessReg_Data = 0x08;
        DisFunReg_Data = 0x02;
        break;
    case R2L_D2U: //0XC
        MemoryAccessReg_Data = 0x08;
        DisFunReg_Data = 0x42;
        break;
    case U2D_L2R: //0X2
        MemoryAccessReg_Data = 0x28;
        DisFunReg_Data = 0x22;
        break;
    case U2D_R2L: //0X6
        MemoryAccessReg_Data = 0x28;
        DisFunReg_Data = 0x02;
        break;
    case D2U_L2R: //0XA
        MemoryAccessReg_Data = 0x28;
        DisFunReg_Data = 0x62;
        break;
    case D2U_R2L: //0XE
        MemoryAccessReg_Data = 0x28;
        DisFunReg_Data = 0x42;
        break;
    }

    //Get the screen scan direction
    sLCD_DIS.LCD_Scan_Dir = Scan_dir;

    //Get GRAM and LCD width and height
    if(Scan_dir == L2R_U2D || Scan_dir == L2R_D2U || Scan_dir == R2L_U2D || Scan_dir == R2L_D2U) {
        sLCD_DIS.LCD_Dis_Column	= LCD_HEIGHT;
        sLCD_DIS.LCD_Dis_Page = LCD_WIDTH;
    } else {
        sLCD_DIS.LCD_Dis_Column	= LCD_WIDTH;
        sLCD_DIS.LCD_Dis_Page = LCD_HEIGHT ;
    }

// Set the read / write scan direction of the frame memory
   LCD_DC_0;
   LCD_CS_0;
   LCD_Write(0xB6);   // LCD_WriteReg(0xB6);
   LCD_CS_1;
   LCD_DC_1;
   LCD_CS_0;
   LCD_Write(0x00);   // LCD_WriteData(0X00);
   LCD_CS_1;
   LCD_CS_0;
   LCD_Write(DisFunReg_Data); // LCD_WriteData(DisFunReg_Data);
   LCD_CS_1;
   LCD_DC_0;
   LCD_CS_0;
   LCD_Write(0x36);  // LCD_WriteReg(0x36);
   LCD_CS_1;
   LCD_DC_1;
   LCD_CS_0;
   LCD_Write(MemoryAccessReg_Data);  // LCD_WriteData(MemoryAccessReg_Data);
   LCD_CS_1;
 }

/********************************************************************************
function:
	initialization
********************************************************************************/
void LCD_Init(LCD_SCAN_DIR LCD_ScanDir, uint16_t LCD_BLval)
{
    //Hardware reset
    LCD_Reset();

	if(LCD_BLval > 1000)
		LCD_BLval = 1000;
	LCD_SetBackLight(LCD_BLval);

    //Set the initialization register
    LCD_InitReg();

    //Set the display scan and color transfer modes
    LCD_SetGramScanWay( LCD_ScanDir);
    // HAL_Delay(200);  // tk

    //sleep out
    LCD_WriteReg(0x11);
    HAL_Delay(120);

    //Turn on the LCD display
    LCD_WriteReg(0x29);
}

/********************************************************************************
function:	Sets the start position and size of the display area
parameter:
	Xstart 	:   X direction Start coordinates
	Ystart  :   Y direction Start coordinates
	Xend    :   X direction end coordinates
	Yend    :   Y direction end coordinates
********************************************************************************/

void LCD_SetWindow(POINT Xstart, POINT Ystart,	POINT Xend, POINT Yend)
{
    //set the X coordinates
    LCD_WriteReg(0x2A);
    LCD_WriteData(Xstart >> 8);	 				//Set the horizontal starting point to the high octet
    LCD_WriteData(Xstart & 0xff);	 				//Set the horizontal starting point to the low octet
    LCD_WriteData((Xend - 1) >> 8);	//Set the horizontal end to the high octet
    LCD_WriteData((Xend - 1) & 0xff);	//Set the horizontal end to the low octet

    //set the Y coordinates
    LCD_WriteReg(0x2B);
    LCD_WriteData(Ystart >> 8);
    LCD_WriteData(Ystart & 0xff );
    LCD_WriteData((Yend - 1) >> 8);
    LCD_WriteData((Yend - 1) & 0xff);
    LCD_WriteReg(0x2C);
}

/********************************************************************************
function:	Set the display point (Xpoint, Ypoint)
parameter:
	xStart :   X direction Start coordinates
	xEnd   :   X direction end coordinates
********************************************************************************/
void LCD_SetCursor(POINT Xpoint, POINT Ypoint)
{
    LCD_SetWindow(Xpoint, Ypoint, Xpoint, Ypoint);
}

/********************************************************************************
function:	Set show color
parameter:
		Color  :   Set show color,16-bit depth
********************************************************************************/
//static void LCD_SetColor(LENGTH Dis_Width, LENGTH Dis_Height, COLOR Color ){
void LCD_SetColor(COLOR Color , POINT Xpoint, POINT Ypoint)
{
    LCD_Write_AllData(Color , (uint32_t)Xpoint * (uint32_t)Ypoint);
}

/********************************************************************************
function:	Point (Xpoint, Ypoint) Fill the color
parameter:
	Xpoint :   The x coordinate of the point
	Ypoint :   The y coordinate of the point
	Color  :   Set the color
********************************************************************************/
void LCD_SetPointlColor( POINT Xpoint, POINT Ypoint, COLOR Color)
{
    if ((Xpoint <= sLCD_DIS.LCD_Dis_Column) && (Ypoint <= sLCD_DIS.LCD_Dis_Page)) {
        LCD_SetCursor (Xpoint, Ypoint);
        LCD_SetColor(Color, 1, 1);
    }
}

/********************************************************************************
function:	Fill the area with the color
parameter:
	Xstart :   Start point x coordinate
	Ystart :   Start point y coordinate
	Xend   :   End point coordinates
	Yend   :   End point coordinates
	Color  :   Set the color
********************************************************************************/
void LCD_SetArealColor(POINT Xstart, POINT Ystart, POINT Xend, POINT Yend,	COLOR Color)
{
    if((Xend > Xstart) && (Yend > Ystart)) {
        LCD_SetWindow(Xstart , Ystart , Xend , Yend  );
        LCD_SetColor ( Color , Xend - Xstart, Yend - Ystart);
    }
}

/********************************************************************************
function:
			Clear screen
********************************************************************************/
void LCD_Clear(COLOR  Color)
{
    LCD_SetArealColor(0, 0, sLCD_DIS.LCD_Dis_Column , sLCD_DIS.LCD_Dis_Page , Color);
}


// rient == DISPLAY_LANDSCAPE
/* -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
/* -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
/* -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

void clearScreen() {

	LCD_SetWindow(0, 0, sLCD_DIS.LCD_Dis_Column-1, sLCD_DIS.LCD_Dis_Page-1);
	for (uint32_t i=0; i < (sLCD_DIS.LCD_Dis_Column * sLCD_DIS.LCD_Dis_Page); i++) LCD_Write_16bData(bColor);  }


// ----------------------------------------------------------------------------------

void fillScreen() {

	LCD_SetWindow(0, 0, sLCD_DIS.LCD_Dis_Column-1, sLCD_DIS.LCD_Dis_Page-1);
	for (uint32_t i=0; i < (sLCD_DIS.LCD_Dis_Column * sLCD_DIS.LCD_Dis_Page); i++) LCD_Write_16bData(fColor);  }


// ---------------------------------------------------------------------------------

void drawLine(int x1, int y1, int x2, int y2) {

	if ((x1 == x2) || (y1 == y2)) {
	   if (x1 == x2) {
		   if (y1 < y2) drawVLine(x1, y1, y2-y1);
	       else         drawVLine(x1, y2, y1-y2);  }
	   else {
		   if (x1 < x2) drawHLine(x1, y1, x2-x1);
		   else         drawHLine(x2, y1, x1-x2);  }  }
	else {
		int tmp, i;
		double delta, tx, ty;
		if (x2 < x1) {
			tmp = x1;
			x1 = x2;
			x2 = tmp;
			tmp = y1;
			y1 = y2;
			y2 = tmp;  }
		if (y2 < y1) {
			tmp = x1;
			x1 = x2;
			x2 = tmp;
			tmp = y1;
			y1 = y2;
			y2 = tmp;  }
		if (abs(x2 - x1) > abs(y2 - y1)) {
			delta = ((double)(y2 - y1) / (double)(x2 - x1));
			ty = (double)y1;
			if (x1 > x2) {
				for (i=x1; i >= x2; i--) {
					LCD_SetWindow(i, (int)(ty+0.5), i, (int)(ty+0.5));
					LCD_Write_16bData(fColor);
					ty = ty - delta;  }  }
			else {
				for (i=x1; i <= x2; i++) {
					LCD_SetWindow(i, (int)(ty+0.5), i, (int)(ty+0.5));
					LCD_Write_16bData(fColor);
					ty = ty + delta;  }  }  }
		else {
			delta = (float)(x2 - x1) / (float)(y2 - y1);
			tx= (float)x1;
			if (y1 > y2) {
				for (i=y2+1; i > y1; i--) {
					LCD_SetWindow((int)(tx+0.5), i, (int)(tx+0.5), i);
					LCD_Write_16bData(fColor);
					tx = tx + delta;  }  }
			else {
				for (i=y1; i < y2+1; i++) {
					LCD_SetWindow((int)(tx+0.5), i, (int)(tx+0.5), i);
					LCD_Write_16bData(fColor);
					tx = tx + delta;  }  }  }  }  }


// ----------------------------------------------------------------------------------

void drawRect(int x1, int y1, int x2, int y2) {
	int tmp;
	if (x1 > x2) {
		tmp = x1;
		x1 = x2;
		x2 = tmp;  }
	if (y1 > y2) {
		tmp = y1;
		y1 = y2;
		y2 = tmp;  }
	drawHLine(x1, y1, x2-x1+1);
	drawHLine(x1, y2, x2-x1+1);
	drawVLine(x1, y1+1, y2-y1-1);
	drawVLine(x2, y1+1, y2-y1-1);  }


// ----------------------------------------------------------------------------------

void drawRoundRect(int x1, int y1, int x2, int y2) {
	int tmp;
	if (x1 > x2) {
		tmp = x1;
		x1 = x2;
		x2 = tmp;  }
	if (y1 > y2) {
		tmp = y1;
		y1 = y2;
		y2 = tmp;  }
	if ((x2-x1)>4 && (y2-y1)>4) {
		drawPixel(x1+1,y1+1);
		drawPixel(x2-1,y1+1);
		drawPixel(x1+1,y2-1);
		drawPixel(x2-1,y2-1);
		drawHLine(x1+2, y1, x2-x1-3);
		drawHLine(x1+2, y2, x2-x1-3);
		drawVLine(x1, y1+2, y2-y1-3);
		drawVLine(x2, y1+2, y2-y1-3);  }  }

// ----------------------------------------------------------------------------------

void fillRect(int x1, int y1, int x2, int y2) {
	int tmp, i;
	if (x1 > x2) {
		tmp = x1;
		x1 = x2;
		x2 = tmp;  }
	if (y1 > y2) {
		tmp = y1;
		y1 = y2;
		y2 = tmp;  }
	if (sLCD_DIS.LCD_Scan_Dir == L2R_U2D || sLCD_DIS.LCD_Scan_Dir == L2R_D2U || sLCD_DIS.LCD_Scan_Dir == R2L_U2D || sLCD_DIS.LCD_Scan_Dir == R2L_D2U) {
		for (i=0; i < ((y2-y1)/2)+1; i++) {
			drawHLine(x1, y1+i, x2-x1+1);
			drawHLine(x1, y2-i, x2-x1+1);  }  }
	else {
		for (i=0; i < ((x2-x1)/2)+1; i++) {
			drawVLine(x1+i, y1, y2-y1+1);
			drawVLine(x2-i, y1, y2-y1+1);  }  }  }


// ----------------------------------------------------------------------------------

void fillRoundRect(int x1, int y1, int x2, int y2) {
	int tmp, i;
	if (x1 > x2) {
		tmp = x1;
		x1 = x2;
		x2 = tmp;  }
	if (y1 > y2) {
		tmp = y1;
		y1 = y2;
		y2 = tmp;  }
	if ((x2 - x1) > 4 && (y2 - y1) > 4) {
		for (i=0; i<((y2-y1)/2)+1; i++) {
			switch(i) {
			case 0:
				drawHLine(x1+2, y1+i, x2-x1-4);
				drawHLine(x1+2, y2-i, x2-x1-4);
				break;
			case 1:
				drawHLine(x1+1, y1+i, x2-x1-2);
				drawHLine(x1+1, y2-i, x2-x1-2);
				break;
			default:
				drawHLine(x1, y1+i, x2-x1+1);
				drawHLine(x1, y2-i, x2-x1+1);  }  }  }  }


// ----------------------------------------------------------------------------------

void drawCircle(int x, int y, int radius) {
	int f = 1 - radius;
	int ddF_x = 1;
	int ddF_y = -2 * radius;
	int x1 = 0;
	int y1 = radius;
	LCD_SetWindow(x, y + radius, x, y + radius);
	LCD_Write_16bData(fColor);
	LCD_SetWindow(x, y - radius, x, y - radius);
	LCD_Write_16bData(fColor);
	LCD_SetWindow(x + radius, y, x + radius, y);
	LCD_Write_16bData(fColor);
	LCD_SetWindow(x - radius, y, x - radius, y);
	LCD_Write_16bData(fColor);
    // -
	while(x1 < y1) {
		if (f >= 0) {
			y1--;
			ddF_y += 2;
			f += ddF_y;  }
		x1++;
		ddF_x += 2;
		f += ddF_x;
		LCD_SetWindow(x + x1, y + y1, x + x1, y + y1);
		LCD_Write_16bData(fColor);
		LCD_SetWindow(x - x1, y + y1, x - x1, y + y1);
		LCD_Write_16bData(fColor);
		LCD_SetWindow(x + x1, y - y1, x + x1, y - y1);
		LCD_Write_16bData(fColor);
		LCD_SetWindow(x - x1, y - y1, x - x1, y - y1);
		LCD_Write_16bData(fColor);
		LCD_SetWindow(x + y1, y + x1, x + y1, y + x1);
		LCD_Write_16bData(fColor);
		LCD_SetWindow(x - y1, y + x1, x - y1, y + x1);
		LCD_Write_16bData(fColor);
		LCD_SetWindow(x + y1, y - x1, x + y1, y - x1);
		LCD_Write_16bData(fColor);
		LCD_SetWindow(x - y1, y - x1, x - y1, y - x1);
		LCD_Write_16bData(fColor);  }  }


// ----------------------------------------------------------------------------------

void fillCircle(int x, int y, int radius) {
	int x1, y1;
	for (y1=-radius; y1 <= radius; y1++) {
		for (x1=-radius; x1 <= radius; x1++)
			if(x1*x1+y1*y1 <= radius*radius) {
				LCD_SetWindow(x+x1, y+y1, x+x1, y+y1);
				LCD_Write_16bData(fColor);  }  }  }


// ----------------------------------------------------------------------------------

void drawHLine(int x, int y, int l) {
	LCD_SetWindow(x, y, x+l, y);
	LCD_Write_AllData(fColor, l);  }


// ----------------------------------------------------------------------------------

void drawVLine(int x, int y, int l) {
	LCD_SetWindow(x, y, x+1, y+l);
	LCD_Write_AllData(fColor, l);  }


// ---------------------------------------------------------------------------------

void drawPixel(int x, int y) {
	LCD_SetWindow(x, y, x, y);
	LCD_Write_16bData(fColor);   }


// ----------------------------------------------------------------------------------









