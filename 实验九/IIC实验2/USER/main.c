#include "sys.h"
#include "delay.h"
#include "oled.h"
#include "adc.h"
#include "led.h"

/**
 * 实验（九）：ADC 应用 2
 * ADC1 通道 1（PA1）采样外部电压，在 I2C OLED 上显示原始值与换算电压。
 * 参考电压按开发板默认 3.3V（Vref+ 接 VDDA）；被测电压不得超过 3.3V。
 */
int main(void)
{
	u16 adc_value;
	float voltage;

	delay_init();
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	OLED_Init();
	OLED_Clear();
	Adc_Init();
	LED_Init();

	OLED_ShowString(0, 0, "ADC Test PA1", 16);
	delay_ms(1500);
	OLED_Clear();

	while (1)
	{
		adc_value = Get_Adc_Average(ADC_Channel_1, 10);
		voltage = (float)adc_value * (3.3f / 4095.0f);

		OLED_ShowString(0, 0, "ADC: ", 16);
		OLED_ShowNum(40, 0, adc_value, 4, 16);

		OLED_ShowString(0, 2, "Voltage:", 16);
		OLED_ShowNum(64, 2, (u32)voltage, 1, 16);
		OLED_ShowString(80, 2, ".", 16);
		OLED_ShowNum(88, 2, (u32)(voltage * 100.0f) % 100, 2, 16);
		OLED_ShowString(112, 2, "V", 16);

		LED0 = !LED0;
		delay_ms(200);
	}
}
