#include <stdio.h>
#include <stdint.h>
#include "stm32l4xx.h"
#include "uart.h"

char data;

#define GPIOCEN					(1U<<2)
#define PIN6					(1U<<6)
#define GREEN_LED				PIN6


int main (void)
{
	//Enable clk access to LED
	RCC->AHB2ENR |= GPIOCEN;

	//PIN6 set as output
	GPIOC->MODER |= (1U<<12);
	GPIOC->MODER &= ~(1U<<13);



	uart1_rx_interrupt_init();


	while (1)
	{


	}
}

static void usart_callback (void)
{
			//do
			data = USART1->RDR;


			if (data == '1')
			{
				GPIOC->ODR |= GREEN_LED;
			}
			else
			{
				GPIOC->ODR &= ~GREEN_LED;
			}
}

void USART1_IRQHandler (void)
{
	//check if RXFNE is set
	if (USART1->ISR & ISR_RXFNE)
	{
		//do smth
		usart_callback();

	}
}

