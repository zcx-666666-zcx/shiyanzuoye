#include "led.h"
#include "delay.h"
//#include "key.h"
#include "sys.h"
//#include "lcd.h"
#include "usart.h"	
#include "oled.h" 
#include "rtc.h" 

/************************************************
 //STM32F103ZE核心板
 RTC实时时钟实验  

************************************************/

 u8 week_str[7][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};

 int main(void)
 {	
	// 1. 系统初始化
	delay_init();                  // 延时函数初始化
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置中断优先级分组为组2          // 中断分组配置（标准库必备）
	OLED_Init();                    // OLED初始化
	OLED_Clear();                   // 清屏，消除上电乱码
  
	// 2. RTC初始化判断
	if(RTC_Init() == 0)  // 初始化成功
	{
		OLED_ShowString(0, 0, "RTC Init OK", 16);
	}
	else  // 初始化失败（晶振/硬件问题）
	{
		OLED_ShowString(0, 0, "RTC Error", 16);
		while(1); // 卡死报错
	}
	delay_ms(1000);  // 延时1秒，切换到时间显示
	OLED_Clear();

	// 3. 死循环：实时刷新时间
	while(1) 
	{		
		// ===================== 第一行：显示 年月日 =====================
		// 坐标：x=0，y=0（屏幕顶部），字体16(8*16)
		OLED_ShowNum(0,  0, calendar.w_year,  4, 16);  // 年（4位）
		OLED_ShowString(32, 0, "-", 16);
		OLED_ShowNum(40, 0, calendar.w_month, 2, 16);  // 月（2位）
		OLED_ShowString(56, 0, "-", 16);
		OLED_ShowNum(64, 0, calendar.w_date,  2, 16);  // 日（2位）

		// ===================== 第二行：显示 时分秒 =====================
		// 坐标：x=0，y=2（屏幕中间）
		OLED_ShowNum(0,  2, calendar.hour, 2, 16);     // 时
		OLED_ShowString(32, 2, ":", 16);
		OLED_ShowNum(40, 2, calendar.min,  2, 16);     // 分
		OLED_ShowString(56, 2, ":", 16);
		OLED_ShowNum(64, 2, calendar.sec,  2, 16);     // 秒

		// ===================== 第三行：显示 星期 =====================
		// 坐标：x=0，y=4（屏幕底部）
		OLED_ShowString(0, 4, "Week:", 16);
		OLED_ShowString(48, 4, week_str[calendar.week], 16);

		delay_ms(200);  // 每200ms刷新一次，流畅不闪屏
	}	  
}

