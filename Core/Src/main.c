/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>

#include "traffic_light.h"
#include "scheduler.h"
#include "traffic_fsm.h"
#include "button.h"
#include "mode_manager.h"
#include "tuning.h"
#include "lcd.h"
#include "dht20.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim2;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */
static void UART_Print(char *message);
static void DHT20_Update(void);
void I2C_Scan(void);
void Button_TestTask(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

static DHT20_Data_t g_dht_data = {0.0f, 0.0f};
static uint8_t g_dht_ok = 0;

static char prev_line1[17] = "";
static char prev_line2[17] = "";

static char Light_ToChar(TrafficLight_State_t state)
{
    switch (state)
    {
        case LIGHT_RED:    return 'R';
        case LIGHT_YELLOW: return 'Y';
        case LIGHT_GREEN:  return 'G';
        default:           return '-';
    }
}

/* Task đọc DHT20 chạy ngầm mỗi 2 giây */
static void DHT20_ReadTask(void)
{
    if (DHT20_Read(&g_dht_data) == HAL_OK)
    {
        g_dht_ok = 1;
    }
    else
    {
        g_dht_ok = 0;
    }
}

/* Task cập nhật LCD mỗi 200 ms, chỉ ghi I2C khi nội dung đổi */
static void LCD_UpdateTask(void)
{
    char tmp1[17];
    char tmp2[17];
    char line1[17];
    char line2[17];

    switch (ModeManager_GetMode())
    {
    	case MODE_AUTOMATIC:
            {
                if (ModeManager_IsSensorDisplay())
                {
                    snprintf(tmp1, sizeof(tmp1), "MODE: AUTO [DHT]");

                    if (g_dht_ok)
                    {
                        int temp10   = (int)(g_dht_data.temperature * 10.0f);
                        int humi10   = (int)(g_dht_data.humidity * 10.0f);
                        int temp_abs = (temp10 < 0) ? -temp10 : temp10;

                        snprintf(tmp2, sizeof(tmp2), "T:%s%d.%dC H:%d.%d%%",
                                 (temp10 < 0) ? "-" : "",
                                 temp_abs / 10, temp_abs % 10,
                                 humi10 / 10, humi10 % 10);
                    }
                    else
                    {
                        snprintf(tmp2, sizeof(tmp2), "DHT20 READ ERROR");
                    }
                }
                else
                {
                    char c1 = Light_ToChar(TrafficFSM_GetLightState(TL1));
                    char c2 = Light_ToChar(TrafficFSM_GetLightState(TL2));
                    uint16_t t1 = TrafficFSM_GetRemainingSec(TL1);
                    uint16_t t2 = TrafficFSM_GetRemainingSec(TL2);

                    snprintf(tmp1, sizeof(tmp1), "MODE: AUTO");
                    snprintf(tmp2, sizeof(tmp2), "F1:%c%02u   F2:%c%02u", c1, t1, c2, t2);
                }
                break;
            }

        case MODE_MANUAL:
        {
            char c1 = Light_ToChar(TrafficFSM_GetLightState(TL1));
            char c2 = Light_ToChar(TrafficFSM_GetLightState(TL2));

            snprintf(tmp1, sizeof(tmp1), "MANUAL F1:%c F2:%c", c1, c2);

            if (g_dht_ok)
            {
                int temp10   = (int)(g_dht_data.temperature * 10.0f);
                int humi10   = (int)(g_dht_data.humidity * 10.0f);
                int temp_abs = (temp10 < 0) ? -temp10 : temp10;

                snprintf(tmp2, sizeof(tmp2), "T:%s%d.%dC H:%d.%d%%",
                         (temp10 < 0) ? "-" : "",
                         temp_abs / 10, temp_abs % 10,
                         humi10 / 10, humi10 % 10);
            }
            else
            {
                snprintf(tmp2, sizeof(tmp2), "DHT20 READ ERROR");
            }
            break;
        }

        case MODE_TUNING:
        {
            const char *param_str = "RED";
            switch (Tuning_GetParameter())
            {
                case TUNING_RED:    param_str = "RED"; break;
                case TUNING_YELLOW: param_str = "YEL"; break;
                case TUNING_GREEN:  param_str = "GRN"; break;
                default:            param_str = "END"; break;
            }

            snprintf(tmp1, sizeof(tmp1), "TUNING [%s]%s",
                     param_str,
                     Tuning_IsCommitted() ? " OK" : "");

            snprintf(tmp2, sizeof(tmp2), "R:%02u  Y:%02u  G:%02u",
                     Tuning_GetRed(),
                     Tuning_GetYellow(),
                     Tuning_GetGreen());
            break;
        }

        default:
            snprintf(tmp1, sizeof(tmp1), "MODE: ERROR");
            snprintf(tmp2, sizeof(tmp2), "Check FSM");
            break;
    }

    snprintf(line1, sizeof(line1), "%-16s", tmp1);
    snprintf(line2, sizeof(line2), "%-16s", tmp2);

    if (strcmp(line1, prev_line1) != 0)
    {
        lcd_goto_XY(0, 0);
        lcd_send_string(line1);
        strcpy(prev_line1, line1);
    }

    if (strcmp(line2, prev_line2) != 0)
    {
        lcd_goto_XY(1, 0);
        lcd_send_string(line2);
        strcpy(prev_line2, line2);
    }
}

static void UART_Print(char *message)
{
    HAL_UART_Transmit(&huart2,
                      (uint8_t *)message,
                      strlen(message),
                      HAL_MAX_DELAY);
}

void I2C_Scan(void)
{
    char msg[40];

    UART_Print("Scanning I2C...\r\n");

    for (uint8_t addr = 1; addr < 127; addr++)
    {
        if (HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(addr << 1), 2, 100) == HAL_OK)
        {
            snprintf(msg, sizeof(msg), "Found: 0x%02X\r\n", addr);
            UART_Print(msg);
        }
    }

    UART_Print("Scan completed\r\n");
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/
    HAL_Init();

    /* Configure the system clock */
    SystemClock_Config();

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_USART2_UART_Init();
    MX_I2C1_Init();
    MX_TIM2_Init();

    /* USER CODE BEGIN 2 */
    UART_Print("\r\n===== TRAFFIC LIGHT SYSTEM =====\r\n");

    /* Scan I2C bus to verify LCD & DHT20 addresses */
    I2C_Scan();

    /* Initialize LCD */
    lcd_init();
    lcd_clear();

    lcd_goto_XY(0, 0);
    lcd_send_string("LCD TEST OK     ");

    lcd_goto_XY(1, 0);
    lcd_send_string("I2C WORKING     ");

    /* Initialize DHT20 */
    if (DHT20_Init() == HAL_OK)
    {
        UART_Print("DHT20 INIT OK\r\n");
    }
    else
    {
        UART_Print("DHT20 INIT ERROR\r\n");
    }

    /* Initialize Application Modules */
    SCH_Init();

    TrafficFSM_Init();
    Button_Init();
    ModeManager_Init();

    /* Register Scheduler Tasks (TIM2 tick = 10ms) */
    SCH_Add_Task(TrafficFSM_Update, 1, 1);
    SCH_Add_Task(Button_Scan, 1, 1);
    SCH_Add_Task(ModeManager_Update, 1, 1);
    SCH_Add_Task(Tuning_Update, 1, 1);

    /* DHT20 update every 2 seconds (200 * 10ms) */
    SCH_Add_Task(DHT20_ReadTask, 10, 200);
    SCH_Add_Task(LCD_UpdateTask, 20, 20);

    UART_Print("SCHEDULER TASKS REGISTERED\r\n");
    UART_Print("SYSTEM STARTED\r\n");

    /* Start TIM2 interrupt */
    HAL_TIM_Base_Start_IT(&htim2);
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
        SCH_Dispatch_Tasks();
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

    /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
    */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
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
    hi2c1.Init.ClockSpeed = 100000;
    hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
    hi2c1.Init.OwnAddress1 = 0;
    hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c1.Init.OwnAddress2 = 0;
    hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    if (HAL_I2C_Init(&hi2c1) != HAL_OK)
    {
        Error_Handler();
    }
    /* USER CODE BEGIN I2C1_Init 2 */

    /* USER CODE END I2C1_Init 2 */
}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{
    /* USER CODE BEGIN TIM2_Init 0 */

    /* USER CODE END TIM2_Init 0 */

    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};

    /* USER CODE BEGIN TIM2_Init 1 */

    /* USER CODE END TIM2_Init 1 */
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 6399;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 99;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
    {
        Error_Handler();
    }
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }
    /* USER CODE BEGIN TIM2_Init 2 */

    /* USER CODE END TIM2_Init 2 */
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{
    /* USER CODE BEGIN USART2_Init 0 */

    /* USER CODE END USART2_Init 0 */

    /* USER CODE BEGIN USART2_Init 1 */

    /* USER CODE END USART2_Init 1 */
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&huart2) != HAL_OK)
    {
        Error_Handler();
    }
    /* USER CODE BEGIN USART2_Init 2 */

    /* USER CODE END USART2_Init 2 */
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* GPIO Ports Clock Enable */
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, GPIO_PIN_RESET);

    /* Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(GPIOB, TL2_B_Pin | TL1_A_Pin | TL2_A_Pin | TL1_B_Pin, GPIO_PIN_RESET);

    /* Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, GPIO_PIN_RESET);

    /* Configure GPIO pin : B1_Pin */
    GPIO_InitStruct.Pin = B1_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

    /* Configure GPIO pin : LED_1_Pin */
    GPIO_InitStruct.Pin = LED_1_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_1_GPIO_Port, &GPIO_InitStruct);

    /* Configure GPIO pins : TL2_B_Pin TL1_A_Pin TL2_A_Pin TL1_B_Pin */
    GPIO_InitStruct.Pin = TL2_B_Pin | TL1_A_Pin | TL2_A_Pin | TL1_B_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* Configure GPIO pin : BTN_2_Pin */
    GPIO_InitStruct.Pin = BTN_2_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(BTN_2_GPIO_Port, &GPIO_InitStruct);

    /* Configure GPIO pin : LED_2_Pin */
    GPIO_InitStruct.Pin = LED_2_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_2_GPIO_Port, &GPIO_InitStruct);

    /* Configure GPIO pins : BTN_0_Pin BTN_1_Pin */
    GPIO_InitStruct.Pin = BTN_0_Pin | BTN_1_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* Configure GPIO pin : BTN_3_Pin */
    GPIO_InitStruct.Pin = BTN_3_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(BTN_3_GPIO_Port, &GPIO_InitStruct);

    /* EXTI interrupt init */
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2)
    {
        SCH_Update();
    }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
