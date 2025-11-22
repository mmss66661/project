#include <main.h>
#include "dj.h"
#include "tim.h"
#include "gpio.h"

void dj()
{__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,50);
	HAL_Delay(1000);
  __HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,250);
		HAL_Delay(1000);
  __HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,100);
  
	HAL_Delay(1000);
}
