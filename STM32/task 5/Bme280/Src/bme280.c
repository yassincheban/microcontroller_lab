/*
 * bme280.c
 *
 *  Created on: May 2, 2023
 *      Author: tilok
 */

#include "stm32g4xx_hal.h"
#include "../Inc/bme280.h"

// ----------

BME280Data bme280;

extern I2C_HandleTypeDef hi2c1;

// ----------

int8_t getBme280CalibData(void) {
	HAL_StatusTypeDef ret;
	uint8_t buf[30], error=0;

	ret = HAL_I2C_Mem_Read(&hi2c1, bme280.chipAddr, 0xd0, 1, buf, 1, 1000);
	if (ret != HAL_OK) error = 1;
		else {
			bme280.chip_id = buf[0];
			ret = HAL_I2C_Mem_Read(&hi2c1, bme280.chipAddr, 0x88, 1, buf, 6, 1000);
			if (ret != HAL_OK) error = 2;
				else {
					bme280.calibData.dig_T1 =  (int16_t)(buf[0] + (buf[1] << 8));
					bme280.calibData.dig_T2 =  (int16_t)(buf[2] + (buf[3] << 8));
					bme280.calibData.dig_T3 = (uint16_t)(buf[4] + (buf[5] << 8));
					ret = HAL_I2C_Mem_Read(&hi2c1, bme280.chipAddr, 0x8E, 1, buf, 18, 1000);
					if (ret != HAL_OK) error = 3;
						else {
							bme280.calibData.dig_P1 = (uint16_t)(buf[0]  + (buf[1]  << 8));
							bme280.calibData.dig_P2 =  (int16_t)(buf[2]  + (buf[3]  << 8));
							bme280.calibData.dig_P3 =  (int16_t)(buf[4]  + (buf[5]  << 8));
							bme280.calibData.dig_P4 =  (int16_t)(buf[6]  + (buf[7]  << 8));
							bme280.calibData.dig_P5 =  (int16_t)(buf[8]  + (buf[9]  << 8));
							bme280.calibData.dig_P6 =  (int16_t)(buf[10] + (buf[11] << 8));
							bme280.calibData.dig_P7 =  (int16_t)(buf[12] + (buf[13] << 8));
							bme280.calibData.dig_P8 =  (int16_t)(buf[14] + (buf[15] << 8));
							bme280.calibData.dig_P9 =  (int16_t)(buf[16] + (buf[17] << 8));
							ret = HAL_I2C_Mem_Read(&hi2c1, bme280.chipAddr, 0xa1, 1, buf, 1, 1000);
							if (ret != HAL_OK) error = 4;
								else {
									bme280.calibData.dig_H1 = (uint8_t)buf[0];
									ret = HAL_I2C_Mem_Read(&hi2c1, bme280.chipAddr, 0xe1, 1, buf, 8, 1000);
									if (ret != HAL_OK) error = 5;
									else {
										bme280.calibData.dig_H2 = (int16_t)(buf[0]  + (buf[1]  << 8));
										bme280.calibData.dig_H3 = (uint8_t)buf[2];
										bme280.calibData.dig_H4 = (int16_t)(((buf[3] << 4) & 0xff0) + (buf[4] & 0x0f));
										bme280.calibData.dig_H5 = (int16_t)(((buf[5] >> 4) & 0x0f) + ((buf[6] << 4) & 0xff0));
										bme280.calibData.dig_H6 =  (int8_t)buf[7];   }  }  }  }  }
	return (error);  }


// - Configuration of the BEM280-Sensor --------------------------
int8_t bme280Init(void) {
	HAL_StatusTypeDef ret;
	uint8_t buf[30], error=0;

	buf[0]= 0x02;

	ret = HAL_I2C_Mem_Write(&hi2c1, bme280.chipAddr, 0xF2, 1, buf , 1, 1000);   // 1 * oversampling (Humidity)
	if (ret != HAL_OK) error = 6;
	else {
		buf[0]= 0b01010111; // pressure and temperature => temperature: 2*oversampling, pressure: 16*oversampling, mode: normal
		ret = HAL_I2C_Mem_Write(&hi2c1, bme280.chipAddr, 0xF4, 1, buf , 1, 1000);
		if (ret != HAL_OK) error = 7;
		else {
			buf[0]= 0b00010000; // controls inactive duration: Tstandby=0.5ms,filter coefficient: 16, not use SPI
			ret = HAL_I2C_Mem_Write(&hi2c1, bme280.chipAddr, 0xF5, 1, buf , 1, 1000);
				 if (ret != HAL_OK) error = 8;  }  }
	return (error);  }


// - Read raw sensor data --------------------------
int8_t getBme280RawempPressHumiData(void) {
	HAL_StatusTypeDef ret;
	uint8_t buf[30], error=0;

	ret = HAL_I2C_Mem_Read(&hi2c1, bme280.chipAddr, 0xF7, 1, buf, 8, 1000);  // timeout=1000ms, HAL S.559
	if (ret == HAL_OK) {
		bme280.pressRawD = (buf[0] << 12) | (buf[1] << 4) | (buf[2] >> 4);
		bme280.tempRawD  = (buf[3] << 12) | (buf[4] << 4) | (buf[5] >> 4);
		bme280.humiRawD  = (buf[6] << 8) | buf[7];
	}
	else error = 9;
	return (error);  }


// - Calculation of sensor data (bme280.temperature, bme280.pressure, bme280.humidity) ----------
int8_t getBme280TempPressHumiData(void) {
	uint8_t error=0;

	if (getBme280RawempPressHumiData() == 0) {
		int32_t varT1, varT2;
		bme280.temperature = 0.0;
		if (bme280.tempRawD != 0x800000) { // value in case temp measurement was disabled
		   varT1 = (int32_t)((bme280.tempRawD / 8) - ((int32_t)bme280.calibData.dig_T1 * 2));
		   varT1 = (varT1 * ((int32_t)bme280.calibData.dig_T2)) / 2048;
		   varT2 = (int32_t)((bme280.tempRawD / 16) - ((int32_t)bme280.calibData.dig_T1));
		   varT2 = (((varT2 * varT2) / 4096) * ((int32_t)bme280.calibData.dig_T3)) / 16384;
		   bme280.calibData.t_fine = varT1 + varT2;
		   bme280.temperature = (float)(bme280.calibData.t_fine * 5 + 128) / (float)(256 * 100);  }
		else error = 11;
		// -
	   int64_t varP1, varP2, varP3, varP4;
	   bme280.pressure = 0.0;
	   varP1 = ((int64_t)bme280.calibData.t_fine) - 128000;
	   varP2 = varP1 * varP1 * (int64_t)bme280.calibData.dig_P6;
	   varP2 = varP2 + ((varP1 * (int64_t)bme280.calibData.dig_P5) * 131072);
	   varP2 = varP2 + (((int64_t)bme280.calibData.dig_P4) * 34359738368);
	   varP1 = ((varP1 * varP1 * (int64_t)bme280.calibData.dig_P3) / 256) + ((varP1 * ((int64_t)bme280.calibData.dig_P2) * 4096));
	   varP3 = ((int64_t)1) * 140737488355328;
	   varP1 = (varP3 + varP1) * ((int64_t)bme280.calibData.dig_P1) / 8589934592;
	   if (varP1 != 0) {
	   	varP4 = 1048576 - (int64_t)bme280.pressRawD;
	   	varP4 = (((varP4 * 2147483648) - varP2) * 3125) / varP1;
	   	varP1 = (((int64_t)bme280.calibData.dig_P9) * (varP4 / 8192) * (varP4 / 8192)) / 33554432;
		   varP2 = (((int64_t)bme280.calibData.dig_P8) * varP4) / 524288;
		   bme280.pressure = (((varP4 + varP1 + varP2) / 256) + (((int64_t)bme280.calibData.dig_P7) * 16)) / (float)(256 * 100);  }
	   else error = 12;
	   // -
	   int32_t varH1, varH2, varH3, varH4, varH5;
		bme280.humidity = 0.0;
		if (bme280.humiRawD != 0x8000) { // value in case humidity measurement was disabled
			varH1 = bme280.calibData.t_fine - (int32_t)76800;
			varH2 = (int32_t)(bme280.humiRawD * 16384);
			varH3 = (int32_t)((int32_t)bme280.calibData.dig_H4 * 1048576);
			varH4 = (int32_t)bme280.calibData.dig_H5 * varH1;
			varH5 = (varH2 - varH3 - varH4 + (int32_t)16384) / 32768;
			varH2 = (varH1 * (int32_t)bme280.calibData.dig_H6) / 1024;
			varH3 = (varH1 * (int32_t)bme280.calibData.dig_H3) / 2048;
			varH4 = ((varH2 * (varH3 + (int32_t)32768)) / 1024) + (int32_t)2097152;
			varH2 = ((varH4 * (int32_t)bme280.calibData.dig_H2) + 8192) / 16384;
			varH3 = varH5 * varH2;
			varH4 = ((varH3 / 32768) * (varH3 / 32768)) / 128;
			varH5 = varH3 - ((varH4 * (int32_t)bme280.calibData.dig_H1) / 16);
			varH5 = varH5 < 0 ? 0 : varH5;
			varH5 = varH5 > 419430400 ? 419430400 : varH5;
			bme280.humidity = (float)varH5 / (float)(4096 * 1024);  }
		else error = 13;  }
	else error = 10;
	return (error);  }



