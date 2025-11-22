#include "PS2.h"
#include "usart.h"
#include "gpio.h"

/*********************************************************
File：PS2驱动程序
Author：pinggai    Version:1.0     Data:2015/05/16
Description: PS2驱动程序
**********************************************************/

//手柄接口初始化    输入  DI->PA0
//                   输出  DO->PA1    CS->PA2     CLK->PA3

u16 Handkey;// 按键值读取，零时存储。
u8 Comd[9]={0x01,0x42,0x00,0x00,0x00,0x00,0x00,0x00,0x00};	//开始命令。请求数据
u8 Data[9]={0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}; //数据存储数组
uint8_t key_search[12] = {0x00,0x00,0x00,0x00,
						  0x00,0x00,0x00,0x00,
						  0x00,0x00,0x00,0x00};
u8 ps2_mode;
void delay_us(uint32_t us)
{
    uint32_t delay = ((HAL_RCC_GetHCLKFreq() * us)/ 4000000 );
    while (delay--)
	{
		__NOP();
	}
}

unsigned int MASK[16][2]={
	{PSB_SELECT,0},
	{PSB_L3,0},
	{PSB_R3,0},
	{PSB_START,0},
	{PSB_PAD_UP,0},
	{PSB_PAD_RIGHT,0},
	{PSB_PAD_DOWN,0},
	{PSB_PAD_LEFT,0},
	{PSB_L2,0},
	{PSB_R2,0},
	{PSB_L1,0},
	{PSB_R1 ,0},
	{PSB_GREEN,0},
	{PSB_RED,0},
	{PSB_BLUE,0},
	{PSB_PINK,0}
};	//按键值与按键名


//向手柄发送命令

unsigned char PS2_Cmd(unsigned char CMD)
{
	unsigned char i,j=1;
	unsigned char res=0;
	for(i=0;i<=7;i++)     //逐位接收
	{
		if(CMD&0x01)
		{DO_H;}
		else
		{DO_L;}

		CMD=CMD>>1;

		delay_us(50);
		CLK_L;
		delay_us(50);

		if(DI)
		{
			res=res+j;
		}
		j=j<<1;

		CLK_H;
		delay_us(1);
	}

	return res;
}

//判断是否为红灯模式,0x41=模拟绿灯，0x73=模拟红灯
//返回值；0，红灯模式
//		  其他，其他模式

u8 PS2_RedLight(void)
{
	CS_L;
	PS2_Cmd(Comd[0]);  //开始命令
	PS2_Cmd(Comd[1]);  //请求数据
	CS_H;
	if( Data[1] == 0X73)   return 0 ;
	else return 1;

}
//读取手柄数据
void PS2_ReadData(void)
{
	unsigned char byte=0;
	CS_L
	delay_us(5);

	for(byte = 0; byte < 9; byte++)
	{
		if(byte < 2)
		{
			Data[byte] = PS2_Cmd(Comd[byte]);
		}
		else
		{
			Data[byte] = PS2_Cmd(0x00);
		}
	}
	CS_H
	delay_us(5);
}

//对读出来的PS2的数据进行处理,只处理按键部分
//只有一个按键按下时按下为0， 未按下为1
unsigned char ps2_key_serch()
{
	unsigned char index;
	unsigned char key_num = 0;
	//PS2_ClearData();
	PS2_ReadData();

	Handkey=(Data[4]<<8)|Data[3];     //这是16个按键  按下为0， 未按下为1
	for(index=4;index<16;index++)
	{
		if((Handkey&(1<<(MASK[index][0]-1)))==0)
		{
			MASK[index][1] = 1;
			key_num++;
		}
		else
		{
			MASK[index][1] = 0;
		}
	}
	return key_num;
}

unsigned char ps2_get_key_state(unsigned char key_id)
{
	if (key_id < PSB_SELECT)
		return 0;
	else
		return MASK[key_id - 1][1];
}

//得到一个摇杆的模拟量	 范围0~256
u8 ps2_get_anolog_data(u8 button)
{
	return Data[button];
}

//清除数据缓冲区
void PS2_ClearData()
{
	u8 a;
	for(a=0;a<9;a++)
		Data[a]=0x00;
}
/******************************************************
Function:    void PS2_Vibration(u8 motor1, u8 motor2)
Description: 手柄震动函数，
Calls:		 void PS2_Cmd(u8 CMD);
Input: motor1:右侧小震动电机 0x00关，其他开
	   motor2:左侧大震动电机 0x40~0xFF 电机开，值越大 震动越大
******************************************************/
void PS2_Vibration(u8 motor1, u8 motor2)
{
	CS_L;
	delay_us(50);
  PS2_Cmd(0x01);  //开始命令
	PS2_Cmd(0x42);  //请求数据
	PS2_Cmd(0X00);
	PS2_Cmd(motor1);
	PS2_Cmd(motor2);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	CS_H;
	delay_us(50);
}
//short poll
void PS2_ShortPoll(void)
{
	CS_L;
	delay_us(50);
	PS2_Cmd(0x01);
	PS2_Cmd(0x42);
	PS2_Cmd(0X00);
	PS2_Cmd(0x00);
	PS2_Cmd(0x00);
	CS_H;
	delay_us(50);
}
//进入配置
void PS2_EnterConfing(void)
{
    CS_L;
	delay_us(50);
	PS2_Cmd(0x01);
	PS2_Cmd(0x43);
	PS2_Cmd(0X00);
	PS2_Cmd(0x01);
	PS2_Cmd(0x00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	CS_H;
	delay_us(50);
}
//发送模式设置
void PS2_TurnOnAnalogMode(void)
{
	CS_L;
	delay_us(50);
	PS2_Cmd(0x01);
	PS2_Cmd(0x44);
	PS2_Cmd(0X00);
	PS2_Cmd(0x01); //analog=0x01;digital=0x00  软件设置发送模式
	PS2_Cmd(0xEE); //Ox03锁存设置，即不可通过按键“MODE”设置模式。
				         //0xEE不锁存软件设置，可通过按键“MODE”设置模式。
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	CS_H;
	delay_us(50);
}
//获取手柄模式
unsigned char ps2_mode_get(void)
{
	if( Data[1] == 0X73)
	{
		ps2_mode = PSB_REDLIGHT_MODE;
	}
	else if ( Data[1] == 0X41)
	{
		ps2_mode = PSB_GREENLIGHT_MODE;
	}
	else
	{
		ps2_mode = PSB_LOSE;
	}
	return ps2_mode;
}
//振动设置
void PS2_VibrationMode(void)
{
	CS_L;
	delay_us(50);
	PS2_Cmd(0x01);
	PS2_Cmd(0x4D);
	PS2_Cmd(0X00);
	PS2_Cmd(0x00);
	PS2_Cmd(0X01);
	CS_H;
	delay_us(50);
}
//完成并保存配置
void PS2_ExitConfing(void)
{
    CS_L;
	delay_us(50);
	PS2_Cmd(0x01);
	PS2_Cmd(0x43);
	PS2_Cmd(0X00);
	PS2_Cmd(0x00);
	PS2_Cmd(0x5A);
	PS2_Cmd(0x5A);
	PS2_Cmd(0x5A);
	PS2_Cmd(0x5A);
	PS2_Cmd(0x5A);
	CS_H;
	delay_us(50);
}
//手柄配置初始化
void PS2_SetInit(void)
{
	CLK_H
	CS_H
	PS2_ShortPoll();
	PS2_ShortPoll();
	PS2_ShortPoll();
	PS2_EnterConfing();		//进入配置模式
	PS2_TurnOnAnalogMode();	//“红绿灯”配置模式，并选择是否保存
	//PS2_VibrationMode();	//开启震动模式
	PS2_ExitConfing();//完成并保存配置
	ps2_mode_get();
}
