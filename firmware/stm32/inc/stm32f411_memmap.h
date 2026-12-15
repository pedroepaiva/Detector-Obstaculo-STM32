
/*
 * stm32f411_memmap.h
 *
 * Baseado no codigo de Daniel P. Carvalho (UFU).
 * Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 * Adaptado para o projeto Detector de Obstaculos.
 *
 * Mapeamento dos enderecos base dos perifericos
 * do microcontrolador STM32F411.
 */

#ifndef __STM32F411_MEMMAP_H
#define __STM32F411_MEMMAP_H

/*
 * Barramento APB1
 *
 * Enderecos base dos temporizadores.
 */

#define STM32_TIM2_BASE      0x40000000UL
#define STM32_TIM3_BASE      0x40000400UL
#define STM32_TIM4_BASE      0x40000800UL
#define STM32_TIM5_BASE      0x40000C00UL

/*
 * Barramento APB2
 *
 * Endereco base do USART1.
 * Utilizado na comunicacao serial com o computador.
 *
 * PA9  - USART1 TX.
 * PA10 - USART1 RX.
 */

#define STM32_USART1_BASE    0x40011000UL

/*
 * Barramento AHB1
 *
 * Enderecos base das portas GPIO do STM32F411.
 * Este microcontrolador nao possui GPIOF nem GPIOG.
 */

#define STM32_GPIOA_BASE     0x40020000UL
#define STM32_GPIOB_BASE     0x40020400UL
#define STM32_GPIOC_BASE     0x40020800UL
#define STM32_GPIOD_BASE     0x40020C00UL
#define STM32_GPIOE_BASE     0x40021000UL
#define STM32_GPIOH_BASE     0x40021C00UL

/*
 * Endereco base do RCC (Reset and Clock Control).
 *
 * Responsavel pelo controle dos clocks
 * dos perifericos do microcontrolador.
 */

#define STM32_RCC_BASE       0x40023800UL

#endif /* __STM32F411_MEMMAP_H */
