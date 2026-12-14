/****************************************************************************
 * stm32/src/stm32_rcc.c
 *
 *   Driver do RCC (Reset and Clock Control) do STM32F411.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include "armv7m.h"
#include "stm32_rcc.h"

/****************************************************************************
 * Private Data
 ****************************************************************************/

/* Bit de habilitacao de clock, no AHB1ENR, de cada porta (indice = porta).
 * Zero significa que o chip nao tem essa porta (o F411 nao tem GPIOF/G). */

static const uint32_t g_gpio_clock_bit[8] =
{
  RCC_AHB1ENR_GPIOAEN, RCC_AHB1ENR_GPIOBEN, RCC_AHB1ENR_GPIOCEN,
  RCC_AHB1ENR_GPIODEN, RCC_AHB1ENR_GPIOEEN, 0, 0, RCC_AHB1ENR_GPIOHEN
};

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int stm32_rcc_enable_gpio(uint32_t port)
{
  if (port >= 8 || g_gpio_clock_bit[port] == 0)
    {
      return -1;
    }

  modifyreg32(STM32_RCC_AHB1ENR, 0, g_gpio_clock_bit[port]);

  /* A leitura de volta garante que o clock ja esta ativo antes do primeiro
   * acesso ao periferico: a errata do chip recomenda um pequeno atraso
   * depois de habilitar o clock de um periferico. */

  (void)getreg32(STM32_RCC_AHB1ENR);

  return 0;
}
