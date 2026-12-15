
/*
 * armv7m_nvic.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Driver do controlador de interrupcoes NVIC
 * do nucleo ARM Cortex-M4.
 *
 * Implementado diretamente por registradores.
 */

#include "armv7m.h"
#include "armv7m_nvic.h"

/*
 * Habilita uma interrupcao externa no NVIC.
 *
 * Parametro:
 *   irq - Numero da interrupcao externa.
 *
 * Retorno:
 *    0 - Operacao realizada com sucesso.
 *   -1 - Numero de interrupcao invalido.
 */

int nvic_enable_irq(uint32_t irq)
{
    uint32_t reg;
    uint32_t bit;
    uint32_t endereco;

    /* Verifica o limite arquitetural de interrupcoes */

    if (irq >= NVIC_MAX_IRQS)
    {
        return -1;
    }

    /* Identifica o registrador correspondente */

    reg = irq / NVIC_IRQ_PER_REGISTER;

    /* Identifica o bit dentro do registrador */

    bit = irq % NVIC_IRQ_PER_REGISTER;

    /* Calcula o endereco do registrador ISER */

    endereco = NVIC_ISER_BASE + (reg * 4U);

    /*
     * Escreve 1 no bit correspondente.
     *
     * Os demais bits permanecem inalterados,
     * pois o ISER utiliza escrita do tipo
     * write-one-to-set.
     */

    putreg32(1U << bit, endereco);

    return 0;
}

/*
 * Desabilita uma interrupcao externa no NVIC.
 *
 * Parametro:
 *   irq - Numero da interrupcao externa.
 *
 * Retorno:
 *    0 - Operacao realizada com sucesso.
 *   -1 - Numero de interrupcao invalido.
 */

int nvic_disable_irq(uint32_t irq)
{
    uint32_t reg;
    uint32_t bit;
    uint32_t endereco;

    /* Verifica se o numero da interrupcao e valido */

    if (irq >= NVIC_MAX_IRQS)
    {
        return -1;
    }

    /* Identifica o registrador e o bit */

    reg = irq / NVIC_IRQ_PER_REGISTER;

    bit = irq % NVIC_IRQ_PER_REGISTER;

    /* Calcula o endereco do registrador ICER */

    endereco = NVIC_ICER_BASE + (reg * 4U);

    /*
     * Escreve 1 no bit correspondente
     * para desabilitar a interrupcao.
     */

    putreg32(1U << bit, endereco);

    /*
     * Garante a conclusao da desabilitacao
     * antes de continuar a execucao.
     */

#ifdef __arm__
    __asm__ volatile ("dsb" ::: "memory");
    __asm__ volatile ("isb" ::: "memory");
#endif

    return 0;
}

/*
 * Limpa uma solicitacao de interrupcao pendente.
 *
 * Parametro:
 *   irq - Numero da interrupcao externa.
 *
 * Retorno:
 *    0 - Operacao realizada com sucesso.
 *   -1 - Numero de interrupcao invalido.
 */

int nvic_clear_pending(uint32_t irq)
{
    uint32_t reg;
    uint32_t bit;
    uint32_t endereco;

    /* Verifica se o numero da interrupcao e valido */

    if (irq >= NVIC_MAX_IRQS)
    {
        return -1;
    }

    /* Identifica o registrador e o bit */

    reg = irq / NVIC_IRQ_PER_REGISTER;

    bit = irq % NVIC_IRQ_PER_REGISTER;

    /* Calcula o endereco do registrador ICPR */

    endereco = NVIC_ICPR_BASE + (reg * 4U);

    /*
     * Escreve 1 no bit correspondente
     * para limpar a interrupcao pendente.
     */

    putreg32(1U << bit, endereco);

    return 0;
}
