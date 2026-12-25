/*
 * exti.c
 *
 *  Created on: Dec 21, 2026
 *      Author: md.sarfarajsikder
 */


#include "exti.h"

#define GPIOCEN					(1U<<2)
#define SYSCFGEN				(1U<<0)

void pc13_exti_init (void)
{
	//disable global interrupts
	__disable_irq();

	//enable clk access for GPIOc
	RCC->AHB2ENR |= GPIOCEN;

	//set PC13 as input
	GPIOC->MODER &=~(1U<<26);
	GPIOC->MODER &=~(1U<<27);

	//enable clk access to SYSCFG
	RCC->APB2ENR |= SYSCFGEN;

	//select PORTC for EXTI13
	SYSCFG->EXTICR[3] |= (1U<<5);

	//unmask EXTI13
	EXTI->IMR1 |= (1U<<13);

	//Select falling edge trigger
	EXTI->FTSR1 |= (1U<<13);

	//Enable EXTI line in NVIC
	NVIC_EnableIRQ(EXTI15_10_IRQn);

	//Enable global interrupts
	__enable_irq();
}
