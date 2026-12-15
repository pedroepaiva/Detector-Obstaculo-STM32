
/*
 * stm32f411_usart.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Definicoes dos registradores do USART1 do STM32F411.
 * Comunicacao serial bidirecional com o computador.
 *
 * PA9  - USART1 TX - AF7.
 * PA10 - USART1 RX - AF7.
 */

#ifndef STM32F411_USART_H
#define STM32F411_USART_H

#include "stm32f411_memmap.h"

/*
 * Deslocamentos dos registradores USART
 * em relacao ao endereco base do periferico.
 */

#define STM32_USART_SR_OFFSET    0x0000U
#define STM32_USART_DR_OFFSET    0x0004U
#define STM32_USART_BRR_OFFSET   0x0008U
#define STM32_USART_CR1_OFFSET   0x000CU
#define STM32_USART_CR2_OFFSET   0x0010U
#define STM32_USART_CR3_OFFSET   0x0014U
#define STM32_USART_GTPR_OFFSET  0x0018U

/*
 * Enderecos dos registradores do USART1.
 *
 * Endereco = endereco base + deslocamento.
 */

#define STM32_USART1_SR    (STM32_USART1_BASE + STM32_USART_SR_OFFSET)
#define STM32_USART1_DR    (STM32_USART1_BASE + STM32_USART_DR_OFFSET)
#define STM32_USART1_BRR   (STM32_USART1_BASE + STM32_USART_BRR_OFFSET)
#define STM32_USART1_CR1   (STM32_USART1_BASE + STM32_USART_CR1_OFFSET)
#define STM32_USART1_CR2   (STM32_USART1_BASE + STM32_USART_CR2_OFFSET)
#define STM32_USART1_CR3   (STM32_USART1_BASE + STM32_USART_CR3_OFFSET)
#define STM32_USART1_GTPR  (STM32_USART1_BASE + STM32_USART_GTPR_OFFSET)

/*
 * SR - Status Register.
 *
 * Indica o estado da transmissao, da recepcao
 * e eventuais erros de comunicacao.
 */

#define USART_SR_PE       (1U << 0) /* Erro de paridade */
#define USART_SR_FE       (1U << 1) /* Erro de enquadramento */
#define USART_SR_NE       (1U << 2) /* Erro de ruido */
#define USART_SR_ORE      (1U << 3) /* Erro de sobrecarga na recepcao */
#define USART_SR_IDLE     (1U << 4) /* Linha ociosa */
#define USART_SR_RXNE     (1U << 5) /* Dado recebido disponivel */
#define USART_SR_TC       (1U << 6) /* Transmissao concluida */
#define USART_SR_TXE      (1U << 7) /* Registrador de transmissao vazio */

/* Mascara dos erros de recepcao */

#define USART_SR_ERROR_MASK (USART_SR_PE  | USART_SR_FE | \
                             USART_SR_NE  | USART_SR_ORE)

/*
 * DR - Data Register.
 *
 * Utilizado para transmitir e receber dados.
 * O projeto utiliza palavras de 8 bits, sem paridade.
 */

#define USART_DR_DATA_MASK  0xFFU

/*
 * BRR - Baud Rate Register.
 *
 * Define a velocidade da comunicacao serial.
 * O valor sera calculado pelo driver USART.
 */

#define USART_BRR_FRACTION_SHIFT  0U
#define USART_BRR_FRACTION_MASK  (0xFU << USART_BRR_FRACTION_SHIFT)

#define USART_BRR_MANTISSA_SHIFT  4U
#define USART_BRR_MANTISSA_MASK   (0xFFFU << USART_BRR_MANTISSA_SHIFT)

/*
 * CR1 - Control Register 1.
 *
 * Responsavel pela habilitacao do USART,
 * transmissao, recepcao e formato dos dados.
 */

#define USART_CR1_RE       (1U << 2)  /* Habilita recepcao */
#define USART_CR1_TE       (1U << 3)  /* Habilita transmissao */

#define USART_CR1_RXNEIE   (1U << 5)  /* Interrupcao de recepcao */
#define USART_CR1_TCIE     (1U << 6)  /* Interrupcao de transmissao concluida */
#define USART_CR1_TXEIE    (1U << 7)  /* Interrupcao de transmissor vazio */

#define USART_CR1_PS       (1U << 9)  /* Selecao da paridade */
#define USART_CR1_PCE      (1U << 10) /* Habilita paridade */
#define USART_CR1_M        (1U << 12) /* Comprimento da palavra */
#define USART_CR1_UE       (1U << 13) /* Habilita USART */
#define USART_CR1_OVER8    (1U << 15) /* Sobreamostragem por 8 */

/*
 * CR2 - Control Register 2.
 *
 * Configuracao da quantidade de stop bits.
 * O projeto utiliza um stop bit.
 */

#define USART_CR2_STOP_SHIFT  12U
#define USART_CR2_STOP_MASK   (3U << USART_CR2_STOP_SHIFT)

#define USART_CR2_STOP_1      (0U << USART_CR2_STOP_SHIFT)
#define USART_CR2_STOP_0_5    (1U << USART_CR2_STOP_SHIFT)
#define USART_CR2_STOP_2      (2U << USART_CR2_STOP_SHIFT)
#define USART_CR2_STOP_1_5    (3U << USART_CR2_STOP_SHIFT)

/*
 * CR3 - Control Register 3.
 *
 * Configuracoes adicionais da comunicacao.
 * Nao utilizaremos DMA nem controle de fluxo por hardware.
 */

#define USART_CR3_EIE      (1U << 0) /* Interrupcao de erro */
#define USART_CR3_DMAR     (1U << 6) /* DMA na recepcao */
#define USART_CR3_DMAT     (1U << 7) /* DMA na transmissao */
#define USART_CR3_RTSE     (1U << 8) /* Controle de fluxo RTS */
#define USART_CR3_CTSE     (1U << 9) /* Controle de fluxo CTS */

#endif /* STM32F411_USART_H */
