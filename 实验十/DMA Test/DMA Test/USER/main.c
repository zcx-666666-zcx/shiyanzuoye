#include "led.h"
#include "delay.h"
#include "key.h"
#include "sys.h"
#include "oled.h"
#include "usart.h"
#include "dma.h"

#define SEND_BUF_SIZE 8200

u8 SendBuff[SEND_BUF_SIZE];
/* 串口发送内容请使用纯 ASCII，避免 UTF-8/GBK 与串口助手编码不一致导致乱码 */
const u8 TEXT_TO_SEND[] = {"STM32F103ZE DMA Transfer Test  "};

int main(void)
{
	u16 i;
	u8 t = 0;
	u8 j, mask = 0;
	u16 remain;
	u8 pro = 0;

	delay_init();
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	uart_init(115200);
	LED_Init();
	OLED_Init();
	KEY_Init();

	MYDMA_Config(DMA1_Channel4, (u32)&USART1->DR, (u32)SendBuff, SEND_BUF_SIZE);

	j = sizeof(TEXT_TO_SEND);
	for (i = 0; i < SEND_BUF_SIZE; i++)
	{
		if (t >= j)
		{
			if (mask)
			{
				SendBuff[i] = 0x0a;
				t = 0;
			}
			else
			{
				SendBuff[i] = 0x0d;
				mask++;
			}
		}
		else
		{
			mask = 0;
			SendBuff[i] = TEXT_TO_SEND[t];
			t++;
		}
	}

	OLED_Clear();
	OLED_ShowString(0, 0, "DMA Test", 16);
	OLED_ShowString(0, 2, "UART Transmit", 16);
	OLED_ShowString(0, 4, "KEY0:Start", 16);
	OLED_ShowString(0, 6, "Progress:    %", 16);

	i = 0;
	while (1)
	{
		t = KEY_Scan(0);
		if (t == KEY0_PRES)
		{
			OLED_Clear();
			OLED_ShowString(0, 0, "DMA Sending...", 16);
			OLED_ShowString(0, 2, "Total:8200 Byte", 16);
			OLED_ShowString(0, 6, "Progress:    %", 16);
			printf("\r\nDMA DATA:\r\n");

			USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);
			MYDMA_Enable(DMA1_Channel4);

			while (1)
			{
				if (DMA_GetFlagStatus(DMA1_FLAG_TC4) != RESET)
				{
					DMA_ClearFlag(DMA1_FLAG_TC4);
					break;
				}
				remain = DMA_GetCurrDataCounter(DMA1_Channel4);
				pro = (u8)((SEND_BUF_SIZE - remain) * 100UL / SEND_BUF_SIZE);
				OLED_ShowNum(80, 6, pro, 3, 16);
			}

			OLED_ShowNum(80, 6, 100, 3, 16);
			OLED_ShowString(0, 0, "Send Complete!", 16);
		}

		i++;
		delay_ms(10);
		if (i == 20)
		{
			LED0 = !LED0;
			i = 0;
		}
	}
}
