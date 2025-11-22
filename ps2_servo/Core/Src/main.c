/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "PS2.h"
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

/* USER CODE BEGIN PV */

uint8_t KeyNum;
uint8_t PS2_Mode,Last_PS2_Mode;
int speed =1000;
int Key1=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
/* USER CODE BEGIN PFP */
// 函数声明
void HandleButtonPress(uint8_t key);
uint16_t MapAnalogToPWM(uint8_t analog_value);
void PrintDebugInfo(void);  // 如果使用的话
/* USER CODE END PFP */
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void) {
	/* USER CODE BEGIN 1 */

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
	MX_TIM3_Init();
	MX_USART1_UART_Init();
	/* USER CODE BEGIN 2 */
	PS2_SetInit();
	HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_1);
	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1)

	{
		KeyNum = ps2_key_serch();
		PS2_Mode = ps2_mode_get();

		if (PS2_Mode != Last_PS2_Mode)
		{

		}

		if (PS2_Mode == PSB_REDLIGHT_MODE)
		{
			unsigned char ps2_lx,ps2_ly,ps2_rx,ps2_ry;

			ps2_lx = ps2_get_anolog_data(PSS_LX);
			ps2_ly = ps2_get_anolog_data(PSS_LY);

			if ( ps2_ly == 0x00)
			{
				// Car_Forward(speed);
			}
			else if (ps2_ly == 0xff)
			{
				// Car_Backward(speed);
			}
			else if (ps2_lx == 0x00)
			{
				// Car_TurnLeft(speed);
			}
			else if (ps2_lx == 0xff)
			{
				// Car_TurnRight(speed);
			}
			else
			{
				if (ps2_get_key_state(PSB_L1))
				{
					// Car_TurnLeft(speed);
					HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
				}
				else if (ps2_get_key_state(PSB_L2))
				{
					// Car_TurnRight(speed);
					HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
				}
				else
				{
					// Car_Stop();
				}
			}

			//机械臂控制
			ps2_rx = ps2_get_anolog_data(PSS_RX);
			if (ps2_rx == 0xFF)
			{
				// RobotArm_RaiseHand(UNIT_PWM);
			}
			else if (ps2_rx == 0x00)
			{
				// RobotArm_DropHand(UNIT_PWM);
			}

			ps2_ry = ps2_get_anolog_data(PSS_RY);
			if (ps2_ry == 0x00)
			{
				// RobotArm_StrechHand(UNIT_PWM);
			}
			else if (ps2_ry == 0xFF)
			{
				// RobotArm_ShinkHand(UNIT_PWM);
			}

			if (ps2_get_key_state(PSB_R1))
			{
				// RobotArm_ShakeHand(UNIT_PWM);
			}
			else if (ps2_get_key_state(PSB_R2))
			{
				// RobotArm_LetHand (UNIT_PWM);
			}
		}
		else if (PS2_Mode == PSB_GREENLIGHT_MODE)
		{
			if (KeyNum)
			{
				if (ps2_get_key_state(PSB_PAD_UP))
				{
					// Car_Forward(speed);
				}
				else if (ps2_get_key_state(PSB_PAD_DOWN))
				{
					// Car_Backward(speed);
				}
				else if (ps2_get_key_state(PSB_PAD_LEFT))
				{
					// Car_TurnLeft(speed);
				}
				else if (ps2_get_key_state(PSB_PAD_RIGHT))
				{
					// Car_TurnRight(speed);
				}
				else if (ps2_get_key_state(PSB_L1))
				{
					// Car_TurnLeft(speed);
				}
				else if (ps2_get_key_state(PSB_L2))
				{
					// Car_TurnRight(speed);
				}
				else
				{
					// Car_Stop();
				}

				//机械臂控制
				if (ps2_get_key_state(PSB_RED))
				{
					// Car_TurnRight(speed);
				}
				else if (ps2_get_key_state(PSB_PINK))
				{
					// Car_TurnLeft(speed);
				}
				else if (ps2_get_key_state(PSB_GREEN))
				{
					speed = speed +8;
				}
				else if (ps2_get_key_state(PSB_BLUE))
				{
					speed = speed -8;
				}
				else if (ps2_get_key_state(PSB_R1))
				{
					// up_up(1000);
				}
				else if (ps2_get_key_state(PSB_R2))
				{
					// down(1000);
				}
				else
				{

				}
			}
			else
			{
				// Car_Stop();
			}
		}
		else
		{
			// Car_Stop();
		}
		Last_PS2_Mode = PS2_Mode;
		HAL_Delay(20);
		if(speed<=0){speed=0;}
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
/* USER CODE BEGIN 4 */

// 定义PWM控制参数
#define PWM_MIN   50
#define PWM_MAX   250
#define PWM_MID   150
#define DEADZONE_LOW  100
#define DEADZONE_HIGH 156

// 改进的摇杆映射函数
uint16_t MapAnalogToPWM(uint8_t analog_value)
{
  // 死区处理 - 摇杆在中心位置时停止电机
  if(analog_value >= DEADZONE_LOW && analog_value <= DEADZONE_HIGH) {
    return PWM_MID;
  }

  uint16_t mapped_value;
  if(analog_value < DEADZONE_LOW) {
    // 左边范围：0-99 映射到 50-149
    mapped_value = PWM_MIN + ((analog_value * (PWM_MID - PWM_MIN)) / DEADZONE_LOW);
  } else {
    // 右边范围：157-255 映射到 151-250
    mapped_value = PWM_MID + 1 + (((analog_value - DEADZONE_HIGH) * (PWM_MAX - PWM_MID - 1)) / (255 - DEADZONE_HIGH));
  }

  // 限制范围
  if(mapped_value < PWM_MIN) mapped_value = PWM_MIN;
  if(mapped_value > PWM_MAX) mapped_value = PWM_MAX;

  return mapped_value;
}

// 按键处理函数
void HandleButtonPress(uint8_t key)
{
  if(key == 0) return;

  switch(key) {
    case 1:  // SELECT
      // 特殊功能
      break;
    case 4:  // START
      // 停止电机
      __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, PWM_MID);
      break;
    case 13: // △ (GREEN)
      // 最大速度
      __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, PWM_MAX);
      break;
    case 14: // ○ (RED)
      // 最小速度
      __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, PWM_MIN);
      break;
    default:
      break;
  }
}

// 调试信息输出函数（取消注释printf时使用）
void PrintDebugInfo(void)
{
  printf("LX:%3d LY:%3d RX:%3d RY:%3d Key:%2d PWM:%3d\r\n",
         ps2_get_anolog_data(PSS_LX), ps2_get_anolog_data(PSS_LY),
         ps2_get_anolog_data(PSS_RX), ps2_get_anolog_data(PSS_RY),
         Key1, __HAL_TIM_GET_COMPARE(&htim3, TIM_CHANNEL_1));
}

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
