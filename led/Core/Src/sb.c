#include <sb.h>

void sb()
{HAL_GPIO_WritePin(a1_GPIO_Port, a1_Pin, 1);  
    HAL_GPIO_WritePin(a2_GPIO_Port, a2_Pin, 0);  
    HAL_Delay(1000);
    
    HAL_GPIO_WritePin(a1_GPIO_Port, a1_Pin, 0);  
   HAL_GPIO_WritePin(a2_GPIO_Port, a2_Pin, 0);  
	HAL_Delay(1000);
}
