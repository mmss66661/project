#include <hxd.h>
#include <math.h>

void hxd()
   {float t =HAL_GetTick()*0.001;
   float duty = 0.5*sin(6.18*t)+0.5;
uint16_t arr = __HAL_TIM_GET_AUTORELOAD(&htim1);
uint16_t ccr = duty *(arr+1);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,ccr);
}
