
/*
 * armv7m_systick.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Implementacao do driver SysTick do Cortex-M4.
 * Responsavel pela base de tempo em milissegundos.
 */

#include "armv7m.h"
#include "armv7m_systick.h"

/* Quantidade de interrupcoes desejadas por segundo */

#define SYSTICK_FREQ_HZ 1000U

/*
 * Contador de milissegundos.
 *
 * static: restringe o acesso direto a este arquivo.
 * volatile: informa que o valor pode ser alterado
 *           pela rotina de interrupcao.
 */

static volatile uint32_t g_millis = 0;

/*
 * Inicializa o temporizador SysTick.
 *
 * Parametro:
 *   clock_hz - Frequencia do clock do processador.
 *
 * Retorno:
 *    0 - Inicializacao realizada com sucesso.
 *   -1 - Frequencia invalida.
 */

int systick_init(uint32_t clock_hz)
{
    uint32_t reload;

    /* Verifica se a frequencia permite um periodo exato de 1 ms */
    if ((clock_hz < 2U * SYSTICK_FREQ_HZ) ||
        ((clock_hz % SYSTICK_FREQ_HZ) != 0U))
    {
        return -1;
    }

    /* Calcula o valor de recarga do contador */
    reload = (clock_hz / SYSTICK_FREQ_HZ) - 1U;

    /* Verifica o limite de 24 bits do registrador LOAD */
    if (reload > SYSTICK_LOAD_MASK)
    {
        return -1;
    }

    /* Desabilita o SysTick durante a configuracao */
    putreg32(0U, SYSTICK_CTRL);

    /* Reinicia o contador de milissegundos */
    g_millis = 0U;

    /* Define o valor de recarga */
    putreg32(reload, SYSTICK_LOAD);

    /* Limpa o valor atual do contador */
    putreg32(0U, SYSTICK_VAL);

    /*
     * Habilita o SysTick:
     *
     * CLKSOURCE - Utiliza o clock do processador.
     * TICKINT   - Habilita a interrupcao.
     * ENABLE    - Inicia o temporizador.
     */

    putreg32(SYSTICK_CTRL_CLKSOURCE |
             SYSTICK_CTRL_TICKINT |
             SYSTICK_CTRL_ENABLE,
             SYSTICK_CTRL);

    return 0;
}

/*
 * Retorna o tempo decorrido em milissegundos
 * desde a inicializacao do SysTick.
 */

uint32_t systick_millis(void)
{
    return g_millis;
}

/*
 * Rotina de atendimento da interrupcao do SysTick.
 *
 * Vinculada ao vetor de interrupcoes do startup.c.
 * Executada a cada 1 ms quando o SysTick esta habilitado.
 */

void systick_handler(void)
{
    g_millis++;
}