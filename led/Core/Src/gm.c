#include <gm.h>
#include "adc.h"
#include "gpio.h"
void gm()
{
	HAL_ADC_Start(&hadc1);
HAL_ADC_PollForConversion(&hadc1,HAL_MAX_DELAY);
uint32_t dr = HAL_ADC_GetValue(&hadc1);
float volage = dr*(3.3f-0.0f)/4095.0f;
	if(volage>1.5f)
{HAL_GPIO_WritePin(a1_GPIO_Port,a1_Pin,1);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,0);
}
else{HAL_GPIO_WritePin(a1_GPIO_Port,a1_Pin,0);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,1);
}
}
