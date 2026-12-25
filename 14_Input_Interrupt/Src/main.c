#include "stm32l4xx.h"
#include <stdio.h>
#include <stdint.h>
#include "adc.h"
#include "uart.h"
#include "systick.h"
#include "tim.h"
#include "exti.h"


#define GPIOBEN					(1U<<1)
#define PIN14					(1U<<14)
#define BLUE_LED				PIN14

static void exti_callback(void);

int main (void)
{

	//LED initialization
	RCC->AHB2ENR |= GPIOBEN;

	GPIOB->MODER |= (1U<<28);
	GPIOB->MODER &= ~(1U<<29);

	pc13_exti_init();

	uart1_rxtx_init ();


	while (1)
	{


	}
}

static void exti_callback(void)
{
	printf("BTN Pressed...\n\r");
	GPIOB->ODR ^=BLUE_LED;
}

void EXTI15_10_IRQHandler(void)
{
	if((EXTI->PR1 & LINE13)!=0)
	{
		//Clear flag
		EXTI->PR1 |=LINE13;

		exti_callback();
	}
}
