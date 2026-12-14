/****************************************************************************
 * bsp/inc/board.h
 *
 *   Authors: Daniel P. Carvalho <daniel.carvalho@ufu.br>
 *   Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 *
 ****************************************************************************/

#ifndef __BSP_INC_BOARD_H
#define __BSP_INC_BOARD_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Frequencia do clock do sistema (SYSCLK/HCLK), em Hz. Depois do reset o
 * STM32F4 roda no oscilador interno HSI de 16 MHz, e nenhum codigo deste
 * projeto reconfigura o clock. E a UNICA fonte desse valor: tudo que depende
 * dele (SysTick, baud rate da USART) deve usar esta constante. Se o clock
 * mudar (cristal externo, PLL), muda-se aqui. */

#define BOARD_SYSCLK_HZ  16000000UL

/****************************************************************************
 * Public Functions
 ****************************************************************************/

 int pinMap(int pin, uint32_t *pinset);

#endif /* __BSP_INC_BOARD_H */