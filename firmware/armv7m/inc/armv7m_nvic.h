
/*
 * armv7m_nvic.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Interface do controlador de interrupcoes NVIC
 * do nucleo ARM Cortex-M4.
 *
 * Utilizado para habilitar e controlar as
 * interrupcoes externas dos perifericos.
 */

#ifndef ARMV7M_NVIC_H
#define ARMV7M_NVIC_H

#include <stdint.h>

/*
 * Endereco base dos registradores do NVIC.
 */

#define ARMV7M_NVIC_BASE 0xE000E100UL

/*
 * Deslocamentos dos grupos de registradores.
 *
 * ISER - Interrupt Set Enable Register.
 * ICER - Interrupt Clear Enable Register.
 * ISPR - Interrupt Set Pending Register.
 * ICPR - Interrupt Clear Pending Register.
 */

#define NVIC_ISER_OFFSET 0x0000U
#define NVIC_ICER_OFFSET 0x0080U
#define NVIC_ISPR_OFFSET 0x0100U
#define NVIC_ICPR_OFFSET 0x0180U

/*
 * Enderecos base dos grupos de registradores.
 */

#define NVIC_ISER_BASE (ARMV7M_NVIC_BASE + NVIC_ISER_OFFSET)

#define NVIC_ICER_BASE (ARMV7M_NVIC_BASE + NVIC_ICER_OFFSET)

#define NVIC_ISPR_BASE (ARMV7M_NVIC_BASE + NVIC_ISPR_OFFSET)

#define NVIC_ICPR_BASE (ARMV7M_NVIC_BASE + NVIC_ICPR_OFFSET)

/*
 * Cada registrador possui 32 bits.
 * Cada bit corresponde a uma interrupcao externa.
 */

#define NVIC_IRQ_PER_REGISTER 32U

/*
 * O Cortex-M4 suporta arquiteturalmente
 * ate 240 interrupcoes externas.
 *
 * A quantidade efetivamente implementada
 * depende do microcontrolador.
 */

#define NVIC_MAX_IRQS 240U

/*
 * Funcao: nvic_enable_irq
 *
 * Habilita uma interrupcao externa.
 *
 * Parametro:
 *   irq - Numero da interrupcao.
 *
 * Retorno:
 *    0 - Operacao realizada.
 *   -1 - Numero fora do limite arquitetural.
 */

int nvic_enable_irq(uint32_t irq);

/*
 * Funcao: nvic_disable_irq
 *
 * Desabilita uma interrupcao externa.
 *
 * Parametro:
 *   irq - Numero da interrupcao.
 *
 * Retorno:
 *    0 - Operacao realizada.
 *   -1 - Numero fora do limite arquitetural.
 */

int nvic_disable_irq(uint32_t irq);

/*
 * Funcao: nvic_clear_pending
 *
 * Limpa uma solicitacao de interrupcao
 * que esteja pendente no NVIC.
 *
 * Parametro:
 *   irq - Numero da interrupcao.
 *
 * Retorno:
 *    0 - Operacao realizada.
 *   -1 - Numero fora do limite arquitetural.
 */

int nvic_clear_pending(uint32_t irq);

#endif /* ARMV7M_NVIC_H */
