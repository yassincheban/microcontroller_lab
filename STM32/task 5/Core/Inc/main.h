/* USER CODE BEGIN Header */

/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

void PWM_SetValue(uint16_t value);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TAST_PC13_Pin GPIO_PIN_13
#define TAST_PC13_GPIO_Port GPIOC
#define RESET_N_Pin GPIO_PIN_10
#define RESET_N_GPIO_Port GPIOG
#define RGB_RED_TIM1_CH1_PC0_Pin GPIO_PIN_0
#define RGB_RED_TIM1_CH1_PC0_GPIO_Port GPIOC
#define RGB_GREEN_TIM1_CH2_PC1_Pin GPIO_PIN_1
#define RGB_GREEN_TIM1_CH2_PC1_GPIO_Port GPIOC
#define RGB_BLUE_TIM1_CH3_PC2_Pin GPIO_PIN_2
#define RGB_BLUE_TIM1_CH3_PC2_GPIO_Port GPIOC
#define POTI_ADC1_IN9_PC3_Pin GPIO_PIN_3
#define POTI_ADC1_IN9_PC3_GPIO_Port GPIOC
#define ENC_A_TIM2_CH1_PA0_Pin GPIO_PIN_0
#define ENC_A_TIM2_CH1_PA0_GPIO_Port GPIOA
#define ENC_B_TIM2_CH2_PA1_Pin GPIO_PIN_1
#define ENC_B_TIM2_CH2_PA1_GPIO_Port GPIOA
#define LPUART1_TX_Pin GPIO_PIN_2
#define LPUART1_TX_GPIO_Port GPIOA
#define LPUART1_RX_Pin GPIO_PIN_3
#define LPUART1_RX_GPIO_Port GPIOA
#define DAC1_PA4_Pin GPIO_PIN_4
#define DAC1_PA4_GPIO_Port GPIOA
#define TFT_SPI1_SCK_Pin GPIO_PIN_5
#define TFT_SPI1_SCK_GPIO_Port GPIOA
#define TFT_SPI1_MISO_Pin GPIO_PIN_6
#define TFT_SPI1_MISO_GPIO_Port GPIOA
#define TFT_SPI1_MOSI_Pin GPIO_PIN_7
#define TFT_SPI1_MOSI_GPIO_Port GPIOA
#define BT_USART1_TX_PC4_Pin GPIO_PIN_4
#define BT_USART1_TX_PC4_GPIO_Port GPIOC
#define BT_USART1_RX_PC5_Pin GPIO_PIN_5
#define BT_USART1_RX_PC5_GPIO_Port GPIOC
#define TIM1_CH2N_PB0_Pin GPIO_PIN_0
#define TIM1_CH2N_PB0_GPIO_Port GPIOB
#define TIM2_CH3N_PB1_Pin GPIO_PIN_1
#define TIM2_CH3N_PB1_GPIO_Port GPIOB
#define BUZZER_TIM5_CH1_PB2_Pin GPIO_PIN_2
#define BUZZER_TIM5_CH1_PB2_GPIO_Port GPIOB
#define TFT_TP_BUSY_Pin GPIO_PIN_10
#define TFT_TP_BUSY_GPIO_Port GPIOB
#define WEATHER_D_CS_Pin GPIO_PIN_11
#define WEATHER_D_CS_GPIO_Port GPIOB
#define SPI2_SCK_PB13_Pin GPIO_PIN_13
#define SPI2_SCK_PB13_GPIO_Port GPIOB
#define SPI2_MISO_PB14_Pin GPIO_PIN_14
#define SPI2_MISO_PB14_GPIO_Port GPIOB
#define SPI2_MOSI_PB15_Pin GPIO_PIN_15
#define SPI2_MOSI_PB15_GPIO_Port GPIOB
#define KEY_Y1_PC6_Pin GPIO_PIN_6
#define KEY_Y1_PC6_GPIO_Port GPIOC
#define TFT_LCD_BL_Pin GPIO_PIN_7
#define TFT_LCD_BL_GPIO_Port GPIOC
#define KEY_Y2_PC8_Pin GPIO_PIN_8
#define KEY_Y2_PC8_GPIO_Port GPIOC
#define KEY_Y3_PC9_Pin GPIO_PIN_9
#define KEY_Y3_PC9_GPIO_Port GPIOC
#define TFT_LCD_DC_Pin GPIO_PIN_8
#define TFT_LCD_DC_GPIO_Port GPIOA
#define TFT_LCD_RST_Pin GPIO_PIN_9
#define TFT_LCD_RST_GPIO_Port GPIOA
#define KEY_Y4_PA4_Pin GPIO_PIN_10
#define KEY_Y4_PA4_GPIO_Port GPIOA
#define FDCAN1_RX_PA11_Pin GPIO_PIN_11
#define FDCAN1_RX_PA11_GPIO_Port GPIOA
#define FDCAN1_TX_PA12_Pin GPIO_PIN_12
#define FDCAN1_TX_PA12_GPIO_Port GPIOA
#define T_SWDIO_Pin GPIO_PIN_13
#define T_SWDIO_GPIO_Port GPIOA
#define T_SWCLK_Pin GPIO_PIN_14
#define T_SWCLK_GPIO_Port GPIOA
#define I2C1_SCL_PA15_Pin GPIO_PIN_15
#define I2C1_SCL_PA15_GPIO_Port GPIOA
#define KEY_X1_PC10_Pin GPIO_PIN_10
#define KEY_X1_PC10_GPIO_Port GPIOC
#define KEY_X2_PC11_Pin GPIO_PIN_11
#define KEY_X2_PC11_GPIO_Port GPIOC
#define KEY_X3_PC12_Pin GPIO_PIN_12
#define KEY_X3_PC12_GPIO_Port GPIOC
#define ENC_T_PD2_Pin GPIO_PIN_2
#define ENC_T_PD2_GPIO_Port GPIOD
#define TFT_TP_IRQ_Pin GPIO_PIN_3
#define TFT_TP_IRQ_GPIO_Port GPIOB
#define TFT_SC_CS_Pin GPIO_PIN_4
#define TFT_SC_CS_GPIO_Port GPIOB
#define TFT_TP_CS_Pin GPIO_PIN_5
#define TFT_TP_CS_GPIO_Port GPIOB
#define TFT_LCD_CS_Pin GPIO_PIN_6
#define TFT_LCD_CS_GPIO_Port GPIOB
#define I2C1_SDA_PB7_Pin GPIO_PIN_7
#define I2C1_SDA_PB7_GPIO_Port GPIOB
#define BOOT0_LOW_Pin GPIO_PIN_8
#define BOOT0_LOW_GPIO_Port GPIOB
#define KEY_X4_PB9_Pin GPIO_PIN_9
#define KEY_X4_PB9_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#define true 1
#define false 0

// weather data
#define WEATHER_CS_0 WEATHER_D_CS_GPIO_Port->BRR  |= WEATHER_D_CS_Pin
#define WEATHER_CS_1 WEATHER_D_CS_GPIO_Port->BSRR |= WEATHER_D_CS_Pin

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
