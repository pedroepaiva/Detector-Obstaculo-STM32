
/*
 * stm32_rcc.h
 *
 * Baseado no codigo disponibilizado pelos professores da UFU.
 * Adaptado para o projeto Detector de Obstaculos.
 *
 * Driver RCC (Reset and Clock Control) do STM32F411.
 */

#ifndef __STM32_INC_STM32_RCC_H
#define __STM32_INC_STM32_RCC_H

#include <stdint.h>
#include "stm32f411_rcc.h"

/*
 * Funcao: stm32_rcc_enable_gpio
 *
 * Habilita o clock de uma porta GPIO.
 * Sem clock, o periferico nao pode operar corretamente.
 *
 * Parametro:
 *   port - Indice da porta GPIO:
 *          0 = GPIOA
 *          1 = GPIOB
 *          2 = GPIOC
 *          3 = GPIOD
 *          4 = GPIOE
 *          7 = GPIOH
 *
 * Registrador utilizado: RCC_AHB1ENR.
 *
 * Retorno:
 *    0 - Clock habilitado com sucesso.
 *   -1 - Porta GPIO inexistente ou invalida.
 */

int stm32_rcc_enable_gpio(uint32_t port);

/*
 * Funcao: stm32_rcc_enable_tim2
 *
 * Habilita o clock do temporizador TIM2.
 *
 * Utilizada para permitir a medicao de intervalos
 * de tempo em microssegundos no sensor HC-SR04.
 *
 * Registrador utilizado: RCC_APB1ENR.
 * Bit 0 - TIM2EN.
 *
 * Parametros: nenhum.
 * Retorno: nenhum.
 */

void stm32_rcc_enable_tim2(void);

/*
 * Funcao: stm32_rcc_enable_usart1
 *
 * Habilita o clock do periferico USART1.
 *
 * Utilizada para permitir a comunicacao serial
 * bidirecional entre o STM32 e o computador.
 *
 * Pinos utilizados:
 * PA9  - USART1 TX.
 * PA10 - USART1 RX.
 *
 * Registrador utilizado: RCC_APB2ENR.
 * Bit 4 - USART1EN.
 *
 * Parametros: nenhum.
 * Retorno: nenhum.
 */

void stm32_rcc_enable_usart1(void);

#endif /* __STM32_INC_STM32_RCC_H */
