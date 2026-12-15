
/*
 * tests/mocks/armv7m.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Simulacao das primitivas de acesso aos registradores.
 *
 * Utilizado exclusivamente durante os testes
 * unitarios executados no computador.
 *
 * Nao deve ser utilizado na compilacao do firmware
 * destinado ao microcontrolador STM32.
 */

#ifndef TEST_MOCK_ARMV7M_H
#define TEST_MOCK_ARMV7M_H

#include <stdint.h>

/*
 * Funcoes de acesso aos registradores simulados.
 *
 * Implementadas no arquivo test_usart.c.
 */

uint32_t mock_getreg32(uintptr_t addr);

void mock_putreg32(uint32_t value, uintptr_t addr);

/*
 * Redireciona as operacoes de leitura e escrita
 * para as funcoes simuladas.
 */

#define getreg32(a) \
    mock_getreg32((uintptr_t)(a))

#define putreg32(v, a) \
    mock_putreg32((uint32_t)(v), (uintptr_t)(a))

/*
 * Modifica bits de um registrador simulado.
 */

static inline void modifyreg32(uintptr_t addr,
                               uint32_t clearbits,
                               uint32_t setbits)
{
    uint32_t regval;

    regval = getreg32(addr);

    regval &= ~clearbits;

    regval |= setbits;

    putreg32(regval, addr);
}

#endif /* TEST_MOCK_ARMV7M_H */
