
/*
 * stm32_tim.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Driver do temporizador TIM2 do STM32F411.
 * Implementado diretamente por registradores.
 *
 * Utilizado para temporizacao em microssegundos
 * e medicao dos pulsos do sensor HC-SR04.
 */

#include "armv7m.h"
#include "stm32_rcc.h"
#include "stm32f411_tim.h"
#include "stm32_tim.h"

/*
 * Inicializa o TIM2 como contador livre de 32 bits.
 *
 * O contador sera incrementado a cada 1 microssegundo.
 *
 * Parametro:
 *   clock_hz - Frequencia do clock do TIM2.
 *
 * Retorno:
 *    0 - Inicializacao realizada com sucesso.
 *   -1 - Frequencia ou prescaler invalido.
 */

int stm32_tim2_init(uint32_t clock_hz)
{
    uint32_t prescaler;

    /*
     * Verifica se o clock permite configurar
     * o contador com frequencia exata de 1 MHz.
     */

    if (clock_hz < TIM2_COUNTER_FREQ_HZ ||
        (clock_hz % TIM2_COUNTER_FREQ_HZ) != 0U)
    {
        return -1;
    }

    /*
     * Calcula o prescaler.
     *
     * Frequencia do contador = clock / (PSC + 1).
     */

    prescaler = (clock_hz / TIM2_COUNTER_FREQ_HZ) - 1U;

    /* Verifica o limite de 16 bits do prescaler */

    if (prescaler > TIM_PSC_MAX)
    {
        return -1;
    }

    /* Habilita o clock do TIM2 atraves do RCC */

    stm32_rcc_enable_tim2();

    /* Desabilita o temporizador durante a configuracao */

    putreg32(0U, STM32_TIM2_CR1);

    /* Desabilita configuracoes adicionais */

    putreg32(0U, STM32_TIM2_CR2);

    /* Utiliza o clock interno do temporizador */

    putreg32(0U, STM32_TIM2_SMCR);

    /* Desabilita interrupcoes e solicitacoes DMA */

    putreg32(0U, STM32_TIM2_DIER);

    /* Configura o divisor de frequencia */

    putreg32(prescaler, STM32_TIM2_PSC);

    /*
     * Configura o valor maximo da contagem.
     *
     * O TIM2 possui um contador de 32 bits.
     * Ao atingir o valor maximo, retorna a zero.
     */

    putreg32(TIM_ARR_MAX, STM32_TIM2_ARR);

    /*
     * Gera um evento de atualizacao.
     *
     * Necessario para carregar imediatamente
     * o valor configurado no prescaler.
     */

    putreg32(TIM_EGR_UG, STM32_TIM2_EGR);

    /* Reinicia o contador */

    putreg32(0U, STM32_TIM2_CNT);

    /* Limpa os indicadores de status */

    putreg32(0U, STM32_TIM2_SR);

    /*
     * Habilita o contador.
     *
     * CEN = 1.
     * DIR = 0: contagem crescente.
     * OPM = 0: funcionamento continuo.
     */

    putreg32(TIM_CR1_CEN, STM32_TIM2_CR1);

    return 0;
}

/*
 * Retorna o valor atual do contador TIM2.
 *
 * Cada incremento corresponde a 1 microssegundo.
 *
 * O contador nao e reiniciado durante a leitura.
 */

uint32_t stm32_tim2_micros(void)
{
    return getreg32(STM32_TIM2_CNT);
}

/*
 * Realiza uma espera bloqueante em microssegundos.
 *
 * Parametro:
 *   us - Intervalo de tempo desejado.
 *
 * Utilizada principalmente para gerar
 * o pulso TRIG do sensor HC-SR04.
 *
 * O TIM2 deve estar previamente inicializado.
 */

void stm32_tim2_delay_us(uint32_t us)
{
    uint32_t inicio;

    /* Armazena o instante inicial */

    inicio = stm32_tim2_micros();

    /* Aguarda ate completar o intervalo solicitado */

    while ((uint32_t)(stm32_tim2_micros() - inicio) < us)
    {
        /* Espera ativa */
    }
}
