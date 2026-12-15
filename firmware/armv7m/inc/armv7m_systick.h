
/*
 * armv7m_systick.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Driver do temporizador SysTick do processador Cortex-M4.
 * Responsavel pela base de tempo em milissegundos.
 */

#ifndef ARMV7M_SYSTICK_H
#define ARMV7M_SYSTICK_H

#include <stdint.h>

/*
 * Enderecos dos registradores do SysTick.
 */

#define SYSTICK_CTRL    0xE000E010UL
#define SYSTICK_LOAD    0xE000E014UL
#define SYSTICK_VAL     0xE000E018UL
#define SYSTICK_CALIB   0xE000E01CUL

/*
 * Bits do registrador de controle CTRL.
 */

#define SYSTICK_CTRL_ENABLE      (1U << 0)
#define SYSTICK_CTRL_TICKINT     (1U << 1)
#define SYSTICK_CTRL_CLKSOURCE   (1U << 2)
#define SYSTICK_CTRL_COUNTFLAG   (1U << 16)

/* Valor maximo do contador de 24 bits */

#define SYSTICK_LOAD_MASK        0x00FFFFFFUL

/*
 * Inicializa o SysTick para gerar uma interrupcao
 * a cada 1 milissegundo.
 *
 * Parametro:
 *   clock_hz - Frequencia do clock do processador.
 *
 * Retorno:
 *    0 - Sucesso.
 *   -1 - Frequencia invalida.
 */

int systick_init(uint32_t clock_hz);

/*
 * Retorna a quantidade de milissegundos decorridos
 * desde a inicializacao do SysTick.
 */

uint32_t systick_millis(void);

/*
 * Rotina de atendimento da interrupcao do SysTick.
 * Incrementa o contador de milissegundos.
 */

void systick_handler(void);

#endif /* ARMV7M_SYSTICK_H */
