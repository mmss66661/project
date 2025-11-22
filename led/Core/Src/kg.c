#include <kg.h>

void kg()
{
    if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_13)==GPIO_PIN_RESET)
		{HAL_GPIO_WritePin(led_GPIO_Port,led_Pin,GPIO_PIN_RESET);
		}
		else
			{HAL_GPIO_WritePin(led_GPIO_Port,led_Pin,GPIO_PIN_SET);
			}
}
