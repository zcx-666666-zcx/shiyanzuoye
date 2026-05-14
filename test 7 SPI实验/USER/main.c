#include "led.h"
#include "delay.h"
#include "key.h"
#include "sys.h"
#include "lcd.h"
#include "usart.h"	 
#include "w25qxx.h"	 
#include "oled.h"
/************************************************
//STM32F103ZE核心板
 SPI 实验   

************************************************/

 				 	
//要写入到W25Q16的字符串数组
const u8 TEXT_Buffer[]={"STM32F103ZE SPI-W25Q16"};
#define SSIZE sizeof(TEXT_Buffer)

	u8 key;
	u16 i=0;
	u8 datatemp[SSIZE];
	u32 FLASH_SIZE; 

 int main(void)
 {	 

	 
	delay_init();	    	 //延时函数初始化	  
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置中断优先级分组为组2：2位抢占优先级，2位响应优先级
	uart_init(115200);	 	//串口初始化为115200
	LED_Init();		  		//初始化与LED连接的硬件接口
	// LCD_Init();			   	//初始化LCD 	
	KEY_Init();				//按键初始化		 	 	
	W25QXX_Init();			//W25QXX初始化
   OLED_Init();
	 OLED_Clear(); 
		OLED_ShowString(8,2,"SPI TEST",2);  
		OLED_ShowString(8,4,"2026/05/05",2);  
	  OLED_ShowString(0,6,"KEY1:W KEY0:R",2);  
	   
	 
	while(W25QXX_ReadID()!=W25Q16)								//检测不到W25Q16
	{
		OLED_ShowString(0,0,"W25Q16 Check Failed!",2);
		delay_ms(500);
		OLED_ShowString(0,2,"Please Check!",2);
		delay_ms(500);
		LED0=!LED0;//DS0闪烁
	}
	OLED_ShowString(0,0,"W25Q16 Ready!",2);    
	/* W25Q16：16 Mbit = 2 MB；读写地址必须在此范围内 */
	FLASH_SIZE = 2UL * 1024UL * 1024UL;
	 	
	
	while(1)
	{
		
		key=KEY_Scan(0);
		
		if(key==KEY1_PRES)	//KEY1按下,写入W25QXX
		{ 
 			OLED_Clear(); 
			OLED_ShowString(0,2,"Start Write W25Q16....",2); 		
			W25QXX_Write((u8*)TEXT_Buffer,FLASH_SIZE-100,SSIZE);			//从倒数第100个地址处开始,写入SSIZE长度的数据
			delay_ms(1000);
			OLED_Clear(); 
			OLED_ShowString(0,4,"W25Q16 Write Finished!",2);	//提示传送完成
		}
		if(key==KEY0_PRES)	//KEY0按下,读取字符串并显示
		{
			//POINT_COLOR=BLUE;//设置字体为蓝色	  
 			OLED_Clear(); 
			OLED_ShowString(0,2,"Start Read W25Q16.... ",2);
			W25QXX_Read(datatemp,FLASH_SIZE-100,SSIZE);					//从倒数第100个地址处开始,读出SSIZE个字节
			
			delay_ms(1000);
			OLED_Clear();
			OLED_ShowString(0,2,"The Data Is:  ",2);	//提示传送完成
			OLED_ShowString(0,4,datatemp,2);//显示读到的字符串
			
		}
		i++;
		delay_ms(10);
		if(i==20)
		{
			LED0=!LED0;//提示系统正在运行	
			i=0;
		}		   
	}
}


