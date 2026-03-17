/*
 * lcdTouch.c
 *
 *  Created on: 29.01.2023
 *      Author: tilok
 */

#include <stdlib.h>
#include <math.h>

#include "main.h"
#include "../Inc/lcdTouch.h"
#include "../Inc/lcdGui.h"
#include "../../Fonts/Inc/fonts.h"



extern LCD_DIS sLCD_DIS;
extern SPI_HandleTypeDef hspi1;


static TP_DEV sTP_DEV;

/*******************************************************************************
function:
		Read the ADC of the channel
parameter:
	Channel_Cmd :	0x90: Read channel Y +, select the ADC resolution is 12 bits, set to differential mode
					   0xd0: Read channel x +, select the ADC resolution is 12 bits, set to differential mode
*******************************************************************************/
static uint16_t TP_Read_ADC(uint8_t CMD)
{
    uint16_t Data = 0;
    uint8_t d;

   //A cycle of at least 400ns.
	hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;  // tk SPI_BAUDRATEPRESCALER_64;
	HAL_SPI_Init(&hspi1);

	TP_CS_0;

	HAL_SPI_Transmit(&hspi1, (uint8_t *)&CMD, 1, 100);  // SPI4W_Write_Byte(CMD);
	HAL_Delay(1);

	HAL_SPI_Receive(&hspi1, (uint8_t *)&d, 1, 100);
	Data = d << 8;	//7bit
	HAL_SPI_Receive(&hspi1, (uint8_t *)&d, 1, 100);
	Data |= d;
	Data >>= 3; //5bit

	TP_CS_1;

	hspi1.Init.BaudRatePrescaler = Spi1BaudRatePrescalerDefault;
	HAL_SPI_Init(&hspi1);

	return Data;
}

/*******************************************************************************
function:
		Read the 5th channel value and exclude the maximum and minimum returns the average
parameter:
	Channel_Cmd :	0x90 :Read channel Y +
					0xd0 :Read channel x +
*******************************************************************************/
#define READ_TIMES  5	//Number of readings
#define LOST_NUM    1	//Discard value
static uint16_t TP_Read_ADC_Average(uint8_t Channel_Cmd)
{
    uint8_t i, j;
    uint16_t Read_Buff[READ_TIMES];
    uint16_t Read_Sum = 0, Read_Temp = 0;

    //Read and save multiple samples
    for(i = 0; i < READ_TIMES; i++){
		Read_Buff[i] = TP_Read_ADC(Channel_Cmd);
		HAL_Delay(1);  // tk Driver_Delay_us(200);
	}

    //Sort from small to large
    for (i = 0; i < READ_TIMES  -  1; i ++) {
        for (j = i + 1; j < READ_TIMES; j ++) {
            if (Read_Buff[i] > Read_Buff[j]) {
                Read_Temp = Read_Buff[i];
                Read_Buff[i] = Read_Buff[j];
                Read_Buff[j] = Read_Temp;
            }
        }
    }

    //Exclude the largest and the smallest
    for (i = LOST_NUM; i < READ_TIMES - LOST_NUM; i ++)
        Read_Sum += Read_Buff[i];

    //Averaging
    Read_Temp = Read_Sum / (READ_TIMES - 2 * LOST_NUM);

    return Read_Temp;
}

/*******************************************************************************
function:
		Read X channel and Y channel AD value
parameter:
	Channel_Cmd :	0x90 :Read channel Y +
					0xd0 :Read channel x +
*******************************************************************************/
static void TP_Read_ADC_XY(uint16_t *pXCh_Adc, uint16_t  *pYCh_Adc )
{
    *pXCh_Adc = TP_Read_ADC_Average(0xD0);
    *pYCh_Adc = TP_Read_ADC_Average(0x90);
}


/*******************************************************************************
function:
		Touch pad initialization
*******************************************************************************/

void touchpadInit( LCD_SCAN_DIR Lcd_ScanDir )
{
    TP_CS_1;

    sTP_DEV.TP_Scan_Dir = Lcd_ScanDir;

    TP_Read_ADC_XY(&sTP_DEV.Xpoint, &sTP_DEV.Ypoint);
}

/*******************************************************************************
function:
		Touch position x, y
*******************************************************************************/

void getTouchpad(int16_t *tpX, int16_t *tpY) {
	uint16_t x,y;
	int16_t h;
	x = TP_Read_ADC_Average(0xD0);
	y = TP_Read_ADC_Average(0x90);
	if (x < 250 || y < 220) { *tpX = -1, *tpY = -1; }
	else {
		(*tpX = 319 - (uint16_t)((float)(x-250) / 11.4750)) > 319 ? *tpX = 319 : 0;
		(*tpY = 479 - (uint16_t)((float)(y-220) /  7.7125)) > 479 ? *tpY = 479 : 0;
		if (sTP_DEV.TP_Scan_Dir == U2D_R2L) {  h=*tpX;  *tpX=*tpY;  *tpY=319-h;  }  }  }



