
/*
 * armv7m.h
 *
 * Baseado no codigo disponibilizado pelos professores da UFU.
 * Adaptado para o projeto Detector de Obstaculos.
 *
 * Interface de acesso aos registradores dos processadores
 * ARM Cortex-M3, Cortex-M4 e Cortex-M7.
 */

#ifndef __ARMV7M_INC_ARMV7M_H
#define __ARMV7M_INC_ARMV7M_H

#include <stdint.h>

/*
 * Regras de organizacao desta camada:
 *
 * 1. Disponibilizar apenas primitivas de acesso aos
 *    registradores e definicoes relacionadas ao nucleo.
 *
 * 2. Nao incluir arquivos das camadas STM32, BSP, HAL
 *    ou da aplicacao.
 *
 * 3. Utilizar apenas macros e funcoes static inline.
 *    As implementacoes dos drivers ficam em arquivos .c.
 *
 * 4. Manter compatibilidade com o compilador nativo
 *    do PC para permitir testes unitarios.
 *    Assembly ARM deve ficar sob #ifdef __arm__.
 */

/*
 * Macro: getreg32
 *
 * Realiza a leitura de um registrador de 32 bits.
 *
 * Parametro:
 *   a - Endereco de memoria do registrador.
 *
 * O volatile informa ao compilador que o conteudo
 * do registrador pode ser alterado pelo hardware.
 */

#define getreg32(a)     (*(volatile uint32_t *)(a))

/*
 * Macro: putreg32
 *
 * Realiza a escrita em um registrador de 32 bits.
 *
 * Parametros:
 *   v - Valor que sera escrito.
 *   a - Endereco de memoria do registrador.
 */

#define putreg32(v,a)   (*(volatile uint32_t *)(a) = (v))

/*
 * Funcao: modifyreg32
 *
 * Modifica bits especificos de um registrador,
 * preservando os demais bits.
 *
 * Parametros:
 *   addr      - Endereco do registrador.
 *   clearbits - Mascara dos bits que serao limpos.
 *   setbits   - Mascara dos bits que serao ativados.
 *
 * Etapas:
 *   1. Le o conteudo atual do registrador.
 *   2. Limpa os bits selecionados.
 *   3. Ativa os bits selecionados.
 *   4. Escreve o novo valor no registrador.
 *
 * A operacao nao e atomica. Caso o registrador seja
 * compartilhado com interrupcoes, deve-se proteger
 * a sequencia ou utilizar registradores set/reset,
 * como o BSRR dos GPIOs.
 */

static inline void modifyreg32(uintptr_t addr,
                               uint32_t clearbits,
                               uint32_t setbits)
{
    uint32_t regval;

    /* Le o conteudo atual do registrador */
    regval = getreg32(addr);

    /* Limpa os bits selecionados */
    regval &= ~clearbits;

    /* Ativa os bits selecionados */
    regval |= setbits;

    /* Escreve o novo conteudo no registrador */
    putreg32(regval, addr);
}

#endif /* __ARMV7M_INC_ARMV7M_H */
