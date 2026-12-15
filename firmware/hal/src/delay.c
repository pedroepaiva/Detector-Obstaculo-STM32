
/*
 * delay.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Implementa as funcoes de temporizacao da camada HAL
 * utilizando o temporizador SysTick do Cortex-M4.
 */

#include <stdint.h>
#include "armv7m_systick.h"
#include "hal.h"

/*
 * Funcao: millis
 *
 * Retorna o tempo decorrido, em milissegundos,
 * desde a inicializacao do SysTick.
 *
 * Parametros: nenhum.
 *
 * Retorno:
 *   Contador de milissegundos de 32 bits.
 */

uint32_t millis(void)
{
    return systick_millis();
}

/*
 * Funcao: delay
 *
 * Suspende a execucao do fluxo principal durante
 * pelo menos a quantidade solicitada de milissegundos.
 *
 * Parametro:
 *   ms - Tempo de espera em milissegundos.
 *
 * Retorno: nenhum.
 *
 * O SysTick deve estar inicializado e suas
 * interrupcoes devem estar habilitadas.
 *
 * A subtracao entre valores uint32_t permite
 * tratar corretamente o estouro do contador.
 */

void delay(uint32_t ms)
{
    uint32_t inicio;
    uint32_t agora;

    /* Armazena o instante inicial da espera */

    inicio = millis();

    /* Nao realiza espera quando o intervalo e zero */

    if (ms == 0U)
    {
        return;
    }

    /*
     * Aguarda o inicio do proximo tick.
     *
     * Isso garante que a contagem do intervalo
     * solicitado comece em um novo milissegundo.
     */

    do
    {
        agora = millis();

    } while (agora == inicio);

    /* Atualiza o instante de referencia */

    inicio = agora;

    /*
     * Aguarda ate completar o intervalo solicitado.
     *
     * A aritmetica sem sinal permite continuar
     * funcionando durante o estouro do contador.
     */

    while ((uint32_t)(millis() - inicio) < ms)
    {
        /* Espera ativa */
    }
}
