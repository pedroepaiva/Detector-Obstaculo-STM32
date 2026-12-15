
/*
 * stm32f411_rcc.h
 *
 * Baseado no codigo de Daniel P. Carvalho (UFU).
 * Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 * Adaptado para o projeto Detector de Obstaculos.
 */

#ifndef __STM32F411_RCC_H
#define __STM32F411_RCC_H

#include "stm32f411_memmap.h"

/*
 * Deslocamentos dos registradores RCC em relacao
 * ao endereco base do periferico.
 */

#define STM32_RCC_CR_OFFSET       0x0000U
#define STM32_RCC_AHB1ENR_OFFSET  0x0030U
#define STM32_RCC_APB1ENR_OFFSET  0x0040U
#define STM32_RCC_APB2ENR_OFFSET  0x0044U

/*
 * Enderecos dos registradores RCC.
 *
 * Endereco do registrador = endereco base + offset.
 */

#define STM32_RCC_CR       (STM32_RCC_BASE + STM32_RCC_CR_OFFSET)
#define STM32_RCC_AHB1ENR  (STM32_RCC_BASE + STM32_RCC_AHB1ENR_OFFSET)
#define STM32_RCC_APB1ENR  (STM32_RCC_BASE + STM32_RCC_APB1ENR_OFFSET)
#define STM32_RCC_APB2ENR  (STM32_RCC_BASE + STM32_RCC_APB2ENR_OFFSET)

/*
 * RCC_CR - Clock Control Register.
 *
 * Responsavel pelo controle dos osciladores do STM32.
 * O projeto utiliza o oscilador interno HSI de 16 MHz.
 */

#define RCC_CR_HSION           (1U << 0) /* Habilita o HSI */
#define RCC_CR_HSIRDY          (1U << 1) /* Indica HSI pronto */

#define RCC_CR_HSITRIM_SHIFT   3
#define RCC_CR_HSITRIM         (0x1FU << RCC_CR_HSITRIM_SHIFT)

#define RCC_CR_HSICAL_SHIFT    8
#define RCC_CR_HSICAL          (0xFFU << RCC_CR_HSICAL_SHIFT)

/*
 * RCC_AHB1ENR - AHB1 Peripheral Clock Enable Register.
 *
 * Habilita os clocks dos perifericos do barramento AHB1.
 * Utilizado no projeto para configurar os GPIOs.
 */

#define RCC_AHB1ENR_GPIOAEN    (1U << 0) /* Clock GPIOA */
#define RCC_AHB1ENR_GPIOBEN    (1U << 1) /* Clock GPIOB */
#define RCC_AHB1ENR_GPIOCEN    (1U << 2) /* Clock GPIOC */
#define RCC_AHB1ENR_GPIODEN    (1U << 3) /* Clock GPIOD */
#define RCC_AHB1ENR_GPIOEEN    (1U << 4) /* Clock GPIOE */
#define RCC_AHB1ENR_GPIOHEN    (1U << 7) /* Clock GPIOH */

/*
 * RCC_APB1ENR - APB1 Peripheral Clock Enable Register.
 *
 * Habilita o clock do temporizador TIM2.
 * Utilizado para medir o tempo do pulso ECHO do HC-SR04.
 */

#define RCC_APB1ENR_TIM2EN     (1U << 0) /* Clock TIM2 */

/*
 * RCC_APB2ENR - APB2 Peripheral Clock Enable Register.
 *
 * Habilita o clock do USART1.
 * Utilizado para comunicacao serial com o computador.
 *
 * PA9  - USART1 TX.
 * PA10 - USART1 RX.
 */

#define RCC_APB2ENR_USART1EN   (1U << 4) /* Clock USART1 */

#endif /* __STM32F411_RCC_H */
