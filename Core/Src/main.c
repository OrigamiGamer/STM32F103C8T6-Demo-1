/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "gpio.h"
#include "i2c.h"
#include "stm32f1xx_hal_uart.h"
#include "usart.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "oled.h"
#include "reg_table.h"

#include <stdint.h>
#include <string.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

// func ptr needs to match parameter and return type.
typedef void (*TaskTypeDef)();

enum STATE_KEY {
    STATE_UP = FALSE,
    STATE_DOWN = TRUE
};

enum INDEX_KEY {
    INDEX_KEY1 = INDEX_BEGIN,
    INDEX_KEY2
};

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

uint16_t g_key_states = 0x0000U; // contains 16 states at most
uint8_t g_uart_data[4];          // the ending left for "\0"
const uint8_t g_uart_data_recv_size = 3;

uint32_t g_current_time = 0;
uint32_t g_delta_time = 0;

TaskTypeDef g_task_queue[64] = {};
uint32_t g_task_queue_back = 0;
const uint32_t g_task_queue_size = sizeof(g_task_queue) / sizeof(TaskTypeDef);

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

void task_queue_push(TaskTypeDef task_ptr);

void handle_task();

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void task_queue_push(TaskTypeDef task_ptr) {
    if (g_task_queue_back < g_task_queue_size - 1) {
        g_task_queue[g_task_queue_back] = task_ptr;
        g_task_queue_back++;
    }
}

// handle all tasks at once
void handle_task() {
    for (uint32_t i = 0; i < g_task_queue_size; i++) {
        if (g_task_queue[i] == 0)
            break;
        g_task_queue[i]();
        g_task_queue[i] = NULL;
    }
    g_task_queue_back = 0;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == &huart1) {
        // char *data = strcat("RT", (char *)uart_receivedData);
        // HAL_UART_Transmit_IT(huart, (uint8_t *)data, strlen(data));
        // HAL_UART_Transmit_IT(huart, uart_data, 2);

        g_uart_data[3] = '\0';
        char *data = (char *)g_uart_data;
        if (strcmp(data, "LW1") == 0) {
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);

        } else if (strcmp(data, "LW0") == 0) {
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

        } else if (strcmp(data, "SP0") == 0) {
            task_queue_push(&OLED_SetDisplay_OFF);

        } else if (strcmp(data, "SP1") == 0) {
            task_queue_push(&OLED_SetDisplay_ON);

        } else if (strcmp(data, "SR0") == 0) {
            OLED_SetColorMode(OLED_COLOR_MODE_NORMAL);

        } else if (strcmp(data, "SR1") == 0) {
            OLED_SetColorMode(OLED_COLOR_MODE_INVERSE);
        }
        // TODO:
        // I2C数据发送时刻取决于UART，与 main loop 中的发送时序不一致。
        // FIX: 改用消息队列。此处记录消息，main loop 处理消息。
        // NOW_FIX:
        // 基于函数指针的任务队列，问题极大：不兼容不同类型和数量的参数以及不同返回值类型

        HAL_UART_Receive_DMA(huart, g_uart_data, g_uart_data_recv_size);
    }
}

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MCU
     * Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the
     * Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_USART1_UART_Init();
    MX_I2C1_Init();
    /* USER CODE BEGIN 2 */

    OLED_Init();

    HAL_UART_Receive_DMA(&huart1, g_uart_data, g_uart_data_recv_size);

    cpp_main();

    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    g_current_time = HAL_GetTick();
    uint32_t last_time = g_current_time;
    while (1) {
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15) == GPIO_PIN_SET) {
            HAL_Delay(10);
            if (REG_TABLE_READ_BOOL(g_key_states, INDEX_KEY1) == STATE_UP) {
                REG_TABLE_SET_BOOL(g_key_states, INDEX_KEY1, STATE_DOWN);
                // KEY DOWN
            }
        } else if (REG_TABLE_READ_BOOL(g_key_states, INDEX_KEY1) ==
                   STATE_DOWN) {
            HAL_Delay(10);
            REG_TABLE_SET_BOOL(g_key_states, INDEX_KEY1, STATE_UP);
            // KEY UP
            HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
        }

        handle_task();

        OLED_NewFrame();
        OLED_TestFrame();
        OLED_ShowFrame();

        g_current_time = HAL_GetTick();
        g_delta_time = g_current_time - last_time;
        last_time = g_current_time;
    }

    /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure.
     */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) {
        Error_Handler();
    }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state
     */
    __disable_irq();
    while (1) {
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
void assert_failed(uint8_t *file, uint32_t line) {
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line
           number, ex: printf("Wrong parameters value: file %s on line %d\r\n",
       file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
