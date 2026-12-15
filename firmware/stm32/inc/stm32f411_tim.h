
/*
 * stm32f411_tim.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Definicoes dos registradores do temporizador TIM2
 * do microcontrolador STM32F411.
 *
 * O TIM2 sera utilizado como contador de microssegundos
 * para o funcionamento do sensor ultrassonico HC-SR04.
 */

#ifndef STM32F411_TIM_H
#define STM32F411_TIM_H

#include "stm32f411_memmap.h"

/*
 * Deslocamentos dos registradores do temporizador
 * em relacao ao endereco base do periferico.
 */

#define STM32_TIM_CR1_OFFSET   0x0000U
#define STM32_TIM_CR2_OFFSET   0x0004U
#define STM32_TIM_SMCR_OFFSET  0x0008U
#define STM32_TIM_DIER_OFFSET  0x000CU
#define STM32_TIM_SR_OFFSET    0x0010U
#define STM32_TIM_EGR_OFFSET   0x0014U
#define STM32_TIM_CNT_OFFSET   0x0024U
#define STM32_TIM_PSC_OFFSET   0x0028U
#define STM32_TIM_ARR_OFFSET   0x002CU

/*
 * Enderecos dos registradores do TIM2.
 *
 * Endereco = endereco base + deslocamento.
 */

#define STM32_TIM2_CR1  (STM32_TIM2_BASE + STM32_TIM_CR1_OFFSET)
#define STM32_TIM2_CR2  (STM32_TIM2_BASE + STM32_TIM_CR2_OFFSET)
#define STM32_TIM2_SMCR (STM32_TIM2_BASE + STM32_TIM_SMCR_OFFSET)
#define STM32_TIM2_DIER (STM32_TIM2_BASE + STM32_TIM_DIER_OFFSET)
#define STM32_TIM2_SR   (STM32_TIM2_BASE + STM32_TIM_SR_OFFSET)
#define STM32_TIM2_EGR  (STM32_TIM2_BASE + STM32_TIM_EGR_OFFSET)
#define STM32_TIM2_CNT  (STM32_TIM2_BASE + STM32_TIM_CNT_OFFSET)
#define STM32_TIM2_PSC  (STM32_TIM2_BASE + STM32_TIM_PSC_OFFSET)
#define STM32_TIM2_ARR  (STM32_TIM2_BASE + STM32_TIM_ARR_OFFSET)

/*
 * CR1 - Control Register 1.
 *
 * Controla o funcionamento do contador.
 */

#define TIM_CR1_CEN   (1U << 0) /* Habilita o contador */
#define TIM_CR1_UDIS  (1U << 1) /* Desabilita eventos de atualizacao */
#define TIM_CR1_URS   (1U << 2) /* Fonte da solicitacao de atualizacao */
#define TIM_CR1_OPM   (1U << 3) /* Modo de pulso unico */
#define TIM_CR1_DIR   (1U << 4) /* Direcao da contagem */
#define TIM_CR1_ARPE  (1U << 7) /* Pre-carregamento do ARR */

/*
 * DIER - DMA/Interrupt Enable Register.
 *
 * Controla as solicitacoes de interrupcao e DMA.
 * Nesta implementacao nao utilizaremos interrupcoes do TIM2.
 */

#define TIM_DIER_UIE  (1U << 0) /* Interrupcao de atualizacao */

/*
 * SR - Status Register.
 *
 * Indica eventos ocorridos no temporizador.
 */

#define TIM_SR_UIF    (1U << 0) /* Flag de atualizacao */

/*
 * EGR - Event Generation Register.
 *
 * Permite gerar eventos por software.
 */

#define TIM_EGR_UG    (1U << 0) /* Gera evento de atualizacao */

/*
 * Limites dos registradores do TIM2.
 *
 * PSC: prescaler de 16 bits.
 * CNT: contador de 32 bits.
 * ARR: valor de recarga de 32 bits.
 */

#define TIM_PSC_MAX   0xFFFFU
#define TIM_CNT_MAX   0xFFFFFFFFU
#define TIM_ARR_MAX   0xFFFFFFFFU

#endif /* STM32F411_TIM_H */
