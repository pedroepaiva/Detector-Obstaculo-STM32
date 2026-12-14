/****************************************************************************
 * stm32/inc/stm32_rcc.h
 *
 *   Driver do RCC (Reset and Clock Control) do STM32F411.
 *
 ****************************************************************************/

#ifndef __STM32_INC_STM32_RCC_H
#define __STM32_INC_STM32_RCC_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

#include "stm32f411_rcc.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: stm32_rcc_enable_gpio
 *
 * Description:
 *   Habilita o clock de uma porta GPIO. Sem clock, o periferico nao
 *   responde: escritas sao ignoradas e leituras devolvem o ultimo dado que
 *   passou pelo barramento (lixo).
 *
 * Input Parameters:
 *   port - indice da porta: 0 = A, 1 = B, 2 = C, 3 = D, 4 = E, 7 = H (o
 *          mesmo valor do campo GPIO_PORT de stm32_gpio.h).
 *
 * Returned Value:
 *   0 em caso de sucesso; -1 se o STM32F411 nao tiver a porta pedida.
 *
 ****************************************************************************/

int stm32_rcc_enable_gpio(uint32_t port);

#endif /* __STM32_INC_STM32_RCC_H */
