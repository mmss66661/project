#include <led.h>

void led()
{
    HAL_GPIO_WritePin(led_GPIO_Port,led_Pin,0);
	  HAL_Delay(1000);
    HAL_GPIO_WritePin(led_GPIO_Port,led_Pin,1);
	  HAL_Delay(1000);
}
