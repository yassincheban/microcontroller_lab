
#ifndef INC_LCDDRIVER_H_
#define INC_LCDDRIVER_H_

#include "main.h"

#define	COLOR				uint16_t		//The variable type of the color (unsigned short)
#define	POINT				uint16_t		//The type of coordinate (unsigned short)
#define	LENGTH			uint16_t		//The type of coordinate (unsigned short)

/********************************************************************************
function:
		Define the full screen height length of the display
********************************************************************************/
#define LCD_X_MAXPIXEL  480  //LCD width maximum memory
#define LCD_Y_MAXPIXEL  320 //LCD height maximum memory
#define LCD_X	 0
#define LCD_Y	 0

#define LCD_WIDTH  (LCD_X_MAXPIXEL - 2 * LCD_X)  //LCD width
#define LCD_HEIGHT  LCD_Y_MAXPIXEL //LCD height

/********************************************************************************
function:
			scanning method
********************************************************************************/
typedef enum {
    L2R_U2D  = 0,	//The display interface is displayed , left to right, up to down
    L2R_D2U  ,
    R2L_U2D  ,
    R2L_D2U  ,

    U2D_L2R  ,
    U2D_R2L  ,
    D2U_L2R  ,
    D2U_R2L  ,
} LCD_SCAN_DIR;

#define SCAN_DIR_DFT L2R_U2D  //Default scan direction = L2R_U2D=l/u (320*480), U2D_R2L=l/u (480*320)

/********************************************************************************
function:
	Defines the total number of rows in the display area
********************************************************************************/
typedef struct {
    LENGTH LCD_Dis_Column;	//COLUMN
    LENGTH LCD_Dis_Page;	//PAGE
    LCD_SCAN_DIR LCD_Scan_Dir;
    POINT LCD_X_Adjust;		//LCD x actual display position calibration
    POINT LCD_Y_Adjust;		//LCD y actual display position calibration
} LCD_DIS;



//LCD
#define LCD_CS_0		TFT_LCD_CS_GPIO_Port->BRR  |= TFT_LCD_CS_Pin
#define LCD_CS_1		TFT_LCD_CS_GPIO_Port->BSRR |= TFT_LCD_CS_Pin;

#define LCD_RST_0		TFT_LCD_RST_GPIO_Port->BRR  |= TFT_LCD_RST_Pin
#define LCD_RST_1		TFT_LCD_RST_GPIO_Port->BSRR |= TFT_LCD_RST_Pin

#define LCD_DC_0		TFT_LCD_DC_GPIO_Port->BRR  |= TFT_LCD_DC_Pin
#define LCD_DC_1		TFT_LCD_DC_GPIO_Port->BSRR |= TFT_LCD_DC_Pin

#define TP_CS_1      TFT_TP_CS_GPIO_Port->BSRR |= TFT_TP_CS_Pin
#define TP_CS_0      TFT_TP_CS_GPIO_Port->BRR  |= TFT_TP_CS_Pin

#define GET_TP_IRQ   TFT_TP_IRQ_GPIO_Port->IDR & TFT_TP_IRQ_Pin


/********************************************************************************
function:
			Macro definition variable name
********************************************************************************/
void LCD_Init(LCD_SCAN_DIR LCD_ScanDir, uint16_t LCD_BLval);
void LCD_SetBackLight(uint16_t value);
void LCD_SetGramScanWay(LCD_SCAN_DIR Scan_dir);

void LCD_WriteReg(uint8_t Reg);
void LCD_WriteData(uint8_t Data);
void LCD_Write_16bData(uint16_t Data);

//LCD set cursor + windows + color
void LCD_SetCursor(POINT Xpoint, POINT Ypoint);
void LCD_SetColor(POINT Xpoint, POINT Ypoint, COLOR Color);
void LCD_SetWindow(POINT Xstart, POINT Ystart, POINT Xend, POINT Yend);
void LCD_Clear(COLOR  Color);
void LCD_Display(void);
void LCD_ClearWindow(POINT Xstart, POINT Ystart, POINT Xend, POINT Yend, COLOR Color);
void LCD_DisWindow(POINT Xstart, POINT Ystart, POINT Xend, POINT Yend);


void LCD_SetWindow(POINT Xstart, POINT Ystart, POINT Xend, POINT Yend);
void LCD_SetCursor(POINT Xpoint, POINT Ypoint);
void LCD_SetColor(COLOR Color ,POINT Xpoint, POINT Ypoint);
void LCD_SetPointlColor(POINT Xpoint, POINT Ypoint, COLOR Color);
void LCD_SetArealColor(POINT Xstart, POINT Ystart, POINT Xend, POINT Yend,COLOR  Color);
void LCD_Clear(COLOR  Color);


void clearScreen();
void fillScreen();
void drawLine(int x1, int y1, int x2, int y2);
void drawRect(int x1, int y1, int x2, int y2);
void drawRoundRect(int x1, int y1, int x2, int y2);
void fillRect(int x1, int y1, int x2, int y2);
void fillRoundRect(int x1, int y1, int x2, int y2);
void drawCircle(int x, int y, int radius);
void fillCircle(int x, int y, int radius);
void drawHLine(int x, int y, int l);
void drawVLine(int x, int y, int l);
void drawPixel(int x, int y);


#endif /* INC_LCDDRIVER_H_ */
