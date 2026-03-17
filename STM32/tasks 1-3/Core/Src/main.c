/* USER CODE BEGIN Header */

/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include<stdio.h>
#include<string.h>
#include<ctype.h>

#include "../../Lcd/Inc/lcdDriver.h"
#include "../../Lcd/Inc/lcdGui.h"
#include "../../Fonts/Inc/fonts.h"
#include "../../Lcd/Inc/lcdTouch.h"

extern LCD_DIS sLCD_DIS;

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

// - encoder
#define MAX_ENC_V 60

#define E_REC_X   260
#define E_REC_Y   180
#define E_REC_W_X  22
#define E_REC_H_Y 122
 // - Analog-Digital-Wandler
#define AD_LINE_X  50
#define AD_LINE_Y 385
#define AD_LINE_W 224

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

DAC_HandleTypeDef hdac1;

FDCAN_HandleTypeDef hfdcan1;

I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef hlpuart1;
UART_HandleTypeDef huart1;

SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi2;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim5;
TIM_HandleTypeDef htim16;

/* USER CODE BEGIN PV */

uint32_t  Spi1BaudRatePrescalerDefault,
		 	 encoderA, encoderB, lastEncoderB, lastEncoderA, encChEqual,
			 buzzertimer, waittimer;

int16_t 	 systemFlagTimer, systemFlagTimerValue,
			 encoderValue,lastEncoderValue ;

uint16_t  adcValue;

int8_t    systemFlagMs;

COLOR 	 fColor, bColor;


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_LPUART1_UART_Init(void);
static void MX_SPI1_Init(void);
static void MX_TIM16_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_FDCAN1_Init(void);
static void MX_ADC1_Init(void);
static void MX_I2C1_Init(void);
static void MX_SPI2_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM5_Init(void);
static void MX_TIM3_Init(void);
static void MX_DAC1_Init(void);
/* USER CODE BEGIN PFP */

uint8_t GetKey(void);
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc);
void buzzerMs(uint16_t timeMs);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
	int16_t xTp, yTp;
	char msg[100];

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_LPUART1_UART_Init();
  MX_SPI1_Init();
  MX_TIM16_Init();
  MX_USART1_UART_Init();
  MX_FDCAN1_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_SPI2_Init();
  MX_TIM1_Init();
  MX_TIM5_Init();
  MX_TIM3_Init();
  MX_DAC1_Init();
  /* USER CODE BEGIN 2 */

  HAL_TIM_Base_Start_IT(&htim16);
  // - TFT-Display Konfiguration
  LCD_SCAN_DIR Lcd_ScanDir = SCAN_DIR_DFT; // => D2U_L2R
  LCD_Init(Lcd_ScanDir, 0);
  LCD_Clear(bColor);
  LCD_SetBackLight(1000);
  setFont(4);   // setzt die Schriftart (SmallFont(0), Sinclair_M(1), BigFont(2), OCR_A_Extended_M(3),
					//    DotMatrix_M(4), Segment18_XXL(5), SevenSegNumFontPlus(10), SevenSeg_XXXL_Num(11))
  touchpadInit(Lcd_ScanDir);
  // - Initialisierung der Timer-Variablen
  systemFlagTimerValue = 1200; // 1200-> 120ms
  systemFlagTimer = systemFlagTimerValue;
  systemFlagMs = 0;
  buzzertimer = 0;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

   // - A1 Deklaration & Initialisierung der Variablen (Tastatur-Treiber)
   uint8_t key = 0, keyCounter = 0;
   char keyStr[11] = "          " ;
   // - A2 Deklaration & Initialisierung der Encoder-Variablen (Drehimpulsgeber)
   // ....
	encoderValue = 0;
	lastEncoderA = 1 ;
	char encStr[100] ;
	// ....
	// - A3 Deklaration & Initialisierung der Variablen (Analog-Digital-Wandler)
	// ....

	// - Titel
	setFont(2);
	fColor = WHITE;
	printxyStr(40, 15, "Mikrocontroller");
	drawHLine(40-2, 35, 240);
	// - A1 Programmcode für die statische Grafik (Tastatur-Treiber)
	fColor = CYAN;
	printxyStr(15, 85, "Key:");
	// - A2 Programmcode der statischen Grafik (Drehimpulsgeber)
	fColor = WHITE;
	drawRect(E_REC_X,E_REC_Y,E_REC_X+E_REC_W_X,E_REC_Y+E_REC_H_Y);
	drawLine(E_REC_X,E_REC_Y+E_REC_H_Y/2,E_REC_X+E_REC_W_X,E_REC_Y+E_REC_H_Y/2);
	lastEncoderValue = 0 ;
	// - A3 Programmcode der statischen Grafik (Analog-Digital-Wandler)
	fColor = WHITE;

	// Horizontale Grundlinie
	drawHLine(AD_LINE_X, AD_LINE_Y, AD_LINE_W);

	// Feste Vertikalmarken bei 0.00 V und 3.30 V
	drawVLine(AD_LINE_X-1, AD_LINE_Y - 15, 30);
	drawVLine(AD_LINE_X + AD_LINE_W, AD_LINE_Y - 15, 30);

	// Beschriftung
	printxyStr(AD_LINE_X - 30, AD_LINE_Y + 25, "0.00V");
	printxyStr(AD_LINE_X + AD_LINE_W -30,  AD_LINE_Y + 25, "3.30V");

	// ....
	// --- Dauerschleife
	while (1)  {
		if (systemFlagMs) {   // --- alle 120ms wird die Variable "systemFlagMs" auf eins gesetzt (per Timer-Interrupt)
			systemFlagMs = 0;
			// --- touch pad
			getTouchpad(&xTp, &yTp);
			sprintf(msg, "%3d, %3d  ", xTp,yTp);
			fColor = GREEN;
			printxyStr( 20, 460, msg);
			// - A1 Programmcode der dynamischen Textausgabe
			if ((key = GetKey()) != 0) {
				if (keyCounter >= 10) { keyCounter = 0; strcpy(keyStr, "          "); }
				keyStr[keyCounter++] = key;
				fColor = CYAN;
				printxyStr(15+4*16,85, keyStr);  }
			// - A2 Programmcode für die dynamischen Encoderwert (Balkengrafik, Testausgabe)
			//Testausgabe
			fColor = WHITE ;

			sprintf(encStr , "Wert:%+03d",encoderValue);
			printxyStr(E_REC_X-160,E_REC_Y+E_REC_H_Y/2 - 8,encStr);

			//Balkengrafik
			if(lastEncoderValue >= 0 && encoderValue > 0){
				if(lastEncoderValue > encoderValue){
					fColor = BLACK;
					fillRect(E_REC_X+1,E_REC_Y+1,E_REC_X+E_REC_W_X-1,E_REC_Y+(60-encoderValue));
				}
				else{
					fColor = GREEN;
					fillRect(E_REC_X+1,E_REC_Y+E_REC_H_Y/2-1,E_REC_X+E_REC_W_X-1,E_REC_Y+E_REC_H_Y/2-encoderValue);
				}
			}
			else if(lastEncoderValue <= 0 && encoderValue < 0){
					if(lastEncoderValue < encoderValue){
						fColor = BLACK;
						fillRect(E_REC_X+1,E_REC_Y+E_REC_H_Y-1,E_REC_X+E_REC_W_X-1,E_REC_Y+E_REC_H_Y+(-60-encoderValue));
					}
					else{
						fColor = RED;
						fillRect(E_REC_X+1,E_REC_Y+E_REC_H_Y/2+1,E_REC_X+E_REC_W_X-1,E_REC_Y+E_REC_H_Y/2-encoderValue);
					}
			}
			else if(lastEncoderValue < 0 && encoderValue > 0){
							fColor = BLACK;
							fillRect(E_REC_X+1,E_REC_Y+E_REC_H_Y/2+1,E_REC_X+E_REC_W_X-1,E_REC_Y+E_REC_H_Y-1);
						}
						else if(lastEncoderValue > 0 && encoderValue < 0){
							fColor = BLACK;
							fillRect(E_REC_X+1,E_REC_Y+1,E_REC_X+E_REC_W_X-1,E_REC_Y+E_REC_H_Y/2-1);
						}
						else if (encoderValue == 0){
							fColor = BLACK;
							fillRect(E_REC_X+1,E_REC_Y+1,E_REC_X+E_REC_W_X-1,E_REC_Y+E_REC_H_Y/2-1);
							fillRect(E_REC_X+1,E_REC_Y+E_REC_H_Y/2+1,E_REC_X+E_REC_W_X-1,E_REC_Y+E_REC_H_Y-1);
						}

			lastEncoderValue = encoderValue;

			// ....
			// - A3 Programmcode der dynamische Grafik (Analog-Digital-Wandler)
			static int lastBarX = -1;                          // X-Pos des letzten Balkens (zum Löschen)
			// 12-bit ADC (0..4095) linear auf die Linie (AD_LINE_W) abbilden
			int x = AD_LINE_X + ((uint32_t)adcValue * AD_LINE_W) / 4096U;
			// Alten Balken löschen (ohne die Grundlinie zu zerstören)
			if (lastBarX >= AD_LINE_X && lastBarX <= AD_LINE_X + AD_LINE_W) {
				fColor = BLACK;
				drawVLine(lastBarX, AD_LINE_Y -25, 50);
			}
			// Neuen Balken zeichnen
			fColor = YELLOW;
			drawVLine(x, AD_LINE_Y - 25, 50);
			fColor = WHITE;
			drawVLine(lastBarX, AD_LINE_Y, 1);

			// Spannung als Text mit zwei Nachkommastellen (ohne float-printf):
			// Rechne in 0.01 V (centivolt): 0..330
			uint16_t cV = ( (uint32_t)adcValue * 330 + 2047 ) / 4095;
			char adcStr[16];
			sprintf(adcStr, "%1u.%02u V", cV/100, cV%100);
			// Zahl an fester Stelle über der Linie ausgeben (vorher Bereich löschen)
			fColor = CYAN;
			printxyStr(AD_LINE_X + AD_LINE_W/2 - 36, AD_LINE_Y - 38, adcStr);
			lastBarX = x;


			// ....
		}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	 }

  /* USER CODE END 3 */
	}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV4;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_MultiModeTypeDef multimode = {0};
  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.GainCompensation = 0;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.OversamplingMode = DISABLE;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the ADC multi-mode
  */
  multimode.Mode = ADC_MODE_INDEPENDENT;
  if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_9;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_2CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief DAC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_DAC1_Init(void)
{

  /* USER CODE BEGIN DAC1_Init 0 */

  /* USER CODE END DAC1_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC1_Init 1 */

  /* USER CODE END DAC1_Init 1 */

  /** DAC Initialization
  */
  hdac1.Instance = DAC1;
  if (HAL_DAC_Init(&hdac1) != HAL_OK)
  {
    Error_Handler();
  }

  /** DAC channel OUT1 config
  */
  sConfig.DAC_HighFrequency = DAC_HIGH_FREQUENCY_INTERFACE_MODE_AUTOMATIC;
  sConfig.DAC_DMADoubleDataMode = DISABLE;
  sConfig.DAC_SignedFormat = DISABLE;
  sConfig.DAC_SampleAndHold = DAC_SAMPLEANDHOLD_DISABLE;
  sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
  sConfig.DAC_Trigger2 = DAC_TRIGGER_NONE;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  sConfig.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_EXTERNAL;
  sConfig.DAC_UserTrimming = DAC_TRIMMING_FACTORY;
  if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC1_Init 2 */

  /* USER CODE END DAC1_Init 2 */

}

/**
  * @brief FDCAN1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_FDCAN1_Init(void)
{

  /* USER CODE BEGIN FDCAN1_Init 0 */

  /* USER CODE END FDCAN1_Init 0 */

  /* USER CODE BEGIN FDCAN1_Init 1 */

  /* USER CODE END FDCAN1_Init 1 */
  hfdcan1.Instance = FDCAN1;
  hfdcan1.Init.ClockDivider = FDCAN_CLOCK_DIV1;
  hfdcan1.Init.FrameFormat = FDCAN_FRAME_CLASSIC;
  hfdcan1.Init.Mode = FDCAN_MODE_NORMAL;
  hfdcan1.Init.AutoRetransmission = DISABLE;
  hfdcan1.Init.TransmitPause = DISABLE;
  hfdcan1.Init.ProtocolException = DISABLE;
  hfdcan1.Init.NominalPrescaler = 16;
  hfdcan1.Init.NominalSyncJumpWidth = 1;
  hfdcan1.Init.NominalTimeSeg1 = 2;
  hfdcan1.Init.NominalTimeSeg2 = 2;
  hfdcan1.Init.DataPrescaler = 1;
  hfdcan1.Init.DataSyncJumpWidth = 1;
  hfdcan1.Init.DataTimeSeg1 = 1;
  hfdcan1.Init.DataTimeSeg2 = 1;
  hfdcan1.Init.StdFiltersNbr = 0;
  hfdcan1.Init.ExtFiltersNbr = 0;
  hfdcan1.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
  if (HAL_FDCAN_Init(&hfdcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN FDCAN1_Init 2 */

  /* USER CODE END FDCAN1_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x30A0A7FB;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief LPUART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_LPUART1_UART_Init(void)
{

  /* USER CODE BEGIN LPUART1_Init 0 */

  /* USER CODE END LPUART1_Init 0 */

  /* USER CODE BEGIN LPUART1_Init 1 */

  /* USER CODE END LPUART1_Init 1 */
  hlpuart1.Instance = LPUART1;
  hlpuart1.Init.BaudRate = 115200;
  hlpuart1.Init.WordLength = UART_WORDLENGTH_8B;
  hlpuart1.Init.StopBits = UART_STOPBITS_1;
  hlpuart1.Init.Parity = UART_PARITY_NONE;
  hlpuart1.Init.Mode = UART_MODE_TX_RX;
  hlpuart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  hlpuart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&hlpuart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&hlpuart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN LPUART1_Init 2 */

  /* USER CODE END LPUART1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */
  Spi1BaudRatePrescalerDefault =  hspi1.Init.BaudRatePrescaler;
  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi2.Init.NSS = SPI_NSS_HARD_OUTPUT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 7;
  hspi2.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi2.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 0;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 720-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

/**
  * @brief TIM5 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM5_Init(void)
{

  /* USER CODE BEGIN TIM5_Init 0 */

  /* USER CODE END TIM5_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM5_Init 1 */

  /* USER CODE END TIM5_Init 1 */
  htim5.Instance = TIM5;
  htim5.Init.Prescaler = 0;
  htim5.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim5.Init.Period = 4.294967295E9;
  htim5.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim5.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim5) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim5, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim5, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM5_Init 2 */

  /* USER CODE END TIM5_Init 2 */

}

/**
  * @brief TIM16 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM16_Init(void)
{

  /* USER CODE BEGIN TIM16_Init 0 */

  /* USER CODE END TIM16_Init 0 */

  /* USER CODE BEGIN TIM16_Init 1 */

  /* USER CODE END TIM16_Init 1 */
  htim16.Instance = TIM16;
  htim16.Init.Prescaler = 0;
  htim16.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim16.Init.Period = 16990;
  htim16.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim16.Init.RepetitionCounter = 0;
  htim16.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim16) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM16_Init 2 */

  /* USER CODE END TIM16_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, RGB_RED_TIM1_CH1_PC0_Pin|RGB_GREEN_TIM1_CH2_PC1_Pin|RGB_BLUE_TIM1_CH3_PC2_Pin|KEY_X1_PC10_Pin
                          |KEY_X2_PC11_Pin|KEY_X3_PC12_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(BUZZER_TIM5_CH1_PB2_GPIO_Port, BUZZER_TIM5_CH1_PB2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, TFT_LCD_DC_Pin|TFT_LCD_RST_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, TFT_SC_CS_Pin|TFT_TP_CS_Pin|TFT_LCD_CS_Pin|KEY_X4_PB9_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : TAST_PC13_Pin KEY_Y1_PC6_Pin KEY_Y2_PC8_Pin KEY_Y3_PC9_Pin */
  GPIO_InitStruct.Pin = TAST_PC13_Pin|KEY_Y1_PC6_Pin|KEY_Y2_PC8_Pin|KEY_Y3_PC9_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : RESET_N_Pin */
  GPIO_InitStruct.Pin = RESET_N_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(RESET_N_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : RGB_RED_TIM1_CH1_PC0_Pin RGB_GREEN_TIM1_CH2_PC1_Pin RGB_BLUE_TIM1_CH3_PC2_Pin */
  GPIO_InitStruct.Pin = RGB_RED_TIM1_CH1_PC0_Pin|RGB_GREEN_TIM1_CH2_PC1_Pin|RGB_BLUE_TIM1_CH3_PC2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : ENC_A_TIM2_CH1_PA0_Pin ENC_B_TIM2_CH2_PA1_Pin */
  GPIO_InitStruct.Pin = ENC_A_TIM2_CH1_PA0_Pin|ENC_B_TIM2_CH2_PA1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BUZZER_TIM5_CH1_PB2_Pin */
  GPIO_InitStruct.Pin = BUZZER_TIM5_CH1_PB2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(BUZZER_TIM5_CH1_PB2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : TFT_TP_BUSY_Pin TFT_TP_IRQ_Pin BOOT0_LOW_Pin */
  GPIO_InitStruct.Pin = TFT_TP_BUSY_Pin|TFT_TP_IRQ_Pin|BOOT0_LOW_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : TFT_LCD_DC_Pin */
  GPIO_InitStruct.Pin = TFT_LCD_DC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(TFT_LCD_DC_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : TFT_LCD_RST_Pin */
  GPIO_InitStruct.Pin = TFT_LCD_RST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(TFT_LCD_RST_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : KEY_Y4_PA4_Pin */
  GPIO_InitStruct.Pin = KEY_Y4_PA10_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(KEY_Y4_PA10_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : KEY_X1_PC10_Pin KEY_X2_PC11_Pin KEY_X3_PC12_Pin */
  GPIO_InitStruct.Pin = KEY_X1_PC10_Pin|KEY_X2_PC11_Pin|KEY_X3_PC12_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : ENC_T_PD2_Pin */
  GPIO_InitStruct.Pin = ENC_T_PD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(ENC_T_PD2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : TFT_SC_CS_Pin TFT_TP_CS_Pin */
  GPIO_InitStruct.Pin = TFT_SC_CS_Pin|TFT_TP_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : TFT_LCD_CS_Pin */
  GPIO_InitStruct.Pin = TFT_LCD_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(TFT_LCD_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : KEY_X4_PB9_Pin */
  GPIO_InitStruct.Pin = KEY_X4_PB9_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(KEY_X4_PB9_GPIO_Port, &GPIO_InitStruct);

  /**/
  __HAL_SYSCFG_FASTMODEPLUS_ENABLE(SYSCFG_FASTMODEPLUS_PB6);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void PWM_SetValue(uint16_t value) {
	HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);
   TIM_OC_InitTypeDef sConfigOC;
   sConfigOC.OCMode = TIM_OCMODE_PWM1;
   sConfigOC.Pulse = value;
   sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
   sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
   HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_2);
   HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);  }


// -----------------------------------

// Callback: timer has reset
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
	if (htim == &htim16) {   // => every 100us
		if (systemFlagTimer) {
			if (--systemFlagTimer == 0) {
				systemFlagMs = 1;
				systemFlagTimer = systemFlagTimerValue;  }  }
		// -
		if (waittimer) waittimer--;
		// -
		if (buzzertimer) {
			buzzertimer--;
			HAL_GPIO_TogglePin(BUZZER_TIM5_CH1_PB2_GPIO_Port, BUZZER_TIM5_CH1_PB2_Pin);
		}
		// - Programmcode für die Erfassung der Daten des Drehimpulsgebers (Aufgabe 2, encoder)
		// Zeile 214 für Display Ausgabe
		encoderA = ENC_A_TIM2_CH1_PA0_GPIO_Port -> IDR & ENC_A_TIM2_CH1_PA0_Pin;
		encoderB = ENC_B_TIM2_CH2_PA1_GPIO_Port -> IDR & ENC_B_TIM2_CH2_PA1_Pin ;
		encChEqual = ENC_T_PD2_GPIO_Port -> IDR & ENC_T_PD2_Pin ;
		if(!encoderA  && lastEncoderA ) {
			if(encoderB && encoderValue < MAX_ENC_V){
				encoderValue++;
			}
			else if(!encoderB &&encoderValue > -1*MAX_ENC_V){
				encoderValue--;
			}
		}
		if(!(encChEqual)){
			encoderValue = 0;
		}
		lastEncoderA = encoderA;




		// - Programmcode für die Analog-Digital-Wandlung (Aufgabe 3, adc)
		HAL_ADC_Start_IT(&hadc1);
	}
}


// -----------------------------------
// --- A3 Programmcode für die Auswertung des AD-Wandlers

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {

	if(hadc ->Instance == ADC1) {
		adcValue =HAL_ADC_GetValue(hadc);
	}
	                                                    }

// -----------------------------------

void buzzerMs(uint16_t timeMs) {
	buzzertimer = timeMs * 10;  }


// -----------------------------------
// --- A1 Programmcode für das Auslesen der Matrix-Tastatur

uint8_t GetKey(void) {
   // ---------- sehr kompakte Tabellen ----------
   static const typeof(GPIO_TypeDef *) colPort[4] = {
       KEY_X1_PC10_GPIO_Port, KEY_X2_PC11_GPIO_Port,
       KEY_X3_PC12_GPIO_Port, KEY_X4_PB9_GPIO_Port
   };
   static const uint16_t colPin[4] = {
       KEY_X1_PC10_Pin, KEY_X2_PC11_Pin, KEY_X3_PC12_Pin, KEY_X4_PB9_Pin
   };
   static const typeof(GPIO_TypeDef *) rowPort[4] = {
       KEY_Y1_PC6_GPIO_Port, KEY_Y2_PC8_GPIO_Port,
       KEY_Y3_PC9_GPIO_Port, KEY_Y4_PA10_GPIO_Port
   };
   static const uint16_t rowPin[4] = {
       KEY_Y1_PC6_Pin, KEY_Y2_PC8_Pin, KEY_Y3_PC9_Pin, KEY_Y4_PA10_Pin
   };
	static uint8_t oldKey = 0;//the previous pushed key
	uint8_t key = 0; // the key pushed the moment
	static uint8_t toggle = 0; //toggle the modus
	static uint8_t Puffer = 0; // ein schon gedruckt (in 50ms) ?

//ASCII Feld Zeichen
	static const uint8_t keyChar[2][4][4] = {
			{{'D','C','B','A'},{'#','9','6','3'},{'0','8','5','2'},{'*','7','4','1'}}
			,
			{{'d','c','b','a'},{'-','9','6','3'},{'0','8','5','2'},{'+','7','4','1'}}
	};
//Set All the X pins
	GPIOC->BSRR |= (KEY_X1_PC10_Pin | KEY_X2_PC11_Pin | KEY_X3_PC12_Pin);
	GPIOB->BSRR |= KEY_X4_PB9_Pin;
	//Spalten nacheinander Low setzen , und such nach Y , wann gibt zuruck , sonst weitere ,bis eine oder keine gefunden

   // ---------- Scan: alle Spalten HIGH ----------
   for (int i = 0; i < 4; ++i) colPort[i]->BSRR = colPin[i];

   int8_t row = -1, col = -1;

   // ---------- Spalten nacheinander LOW, Rows lesen ----------
   for (int c = 0; c < 4; ++c) {
       colPort[c]->BRR = colPin[c];            // diese Spalte LOW

       // kleines, nicht-blockierendes Settle (ein paar NOPs)
       for (volatile int d = 0; d < 50; ++d) __NOP();//besser als HAL_Delay(1)

       for (int r = 0; r < 4; ++r) {
           if ((rowPort[r]->IDR & rowPin[r]) == 0) { // Y LOW?
               row = r;
               col = c;
               break;
           }
       }

       colPort[c]->BSRR = colPin[c];           // Spalte wieder HIGH
       if (row != -1) break;                // Taste gefunden → raus
   }

	if (row == -1) {
		Puffer = 0;
		return 0;
	}

	key = keyChar[toggle][col][row];
	if(oldKey == key && Puffer == 1) {
		return 0;
	}
	if(key=='A' || key == 'a'){
		if(Puffer) return 0;
		toggle ^= 1; //XOR  if 1->0 if 0->1
		RGB_RED_TIM1_CH1_PC0_GPIO_Port -> ODR ^= RGB_RED_TIM1_CH1_PC0_Pin;

	}
	buzzerMs(50);
	Puffer = 1;
	oldKey = key;
	return (key);
}


// -----------------------------------

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
