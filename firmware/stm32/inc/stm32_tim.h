
/*
 * stm32_tim.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Interface do driver do temporizador TIM2 do STM32F411.
 *
 * Responsavel pela temporizacao em microssegundos
 * utilizada no funcionamento do sensor HC-SR04.
 */

#ifndef STM32_TIM_H
#define STM32_TIM_H

#include <stdint.h>

/*
 * Frequencia desejada para o contador TIM2.
 *
 * 1 MHz corresponde a um incremento
 * do contador a cada 1 microssegundo.
 */

#define TIM2_COUNTER_FREQ_HZ 1000000U

/*
 * Funcao: stm32_tim2_init
 *
 * Inicializa o temporizador TIM2 como um contador
 * livre de 32 bits, com resolucao de 1 microssegundo.
 *
 * Parametro:
 *   clock_hz - Frequencia do clock do temporizador.
 *
 * Retorno:
 *    0 - Inicializacao realizada com sucesso.
 *   -1 - Erro de configuracao.
 */

int stm32_tim2_init(uint32_t clock_hz);

/*
 * Funcao: stm32_tim2_micros
 *
 * Retorna o valor atual do contador TIM2,
 * correspondente ao tempo em microssegundos
 * desde sua inicializacao, modulo 2^32.
 *
 * Parametros: nenhum.
 *
 * Retorno:
 *   Valor atual do contador de 32 bits.
 */

uint32_t stm32_tim2_micros(void);

/*
 * Funcao: stm32_tim2_delay_us
 *
 * Realiza uma espera bloqueante em microssegundos.
 *
 * Parametro:
 *   us - Intervalo de tempo desejado.
 *
 * Retorno: nenhum.
 *
 * Utilizada principalmente para gerar o pulso
 * TRIG do sensor ultrassonico HC-SR04.
 *
 * O TIM2 deve estar previamente inicializado.
 */

void stm32_tim2_delay_us(uint32_t us);

#endif /* STM32_TIM_H */
