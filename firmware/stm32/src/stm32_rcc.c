
/*
 * stm32_rcc.c
 *
 * Baseado no codigo disponibilizado pelos professores da UFU.
 * Adaptado para o projeto Detector de Obstaculos.
 *
 * Driver RCC (Reset and Clock Control) do STM32F411.
 */

#include "armv7m.h"
#include "stm32_rcc.h"

/*
 * Mascaras dos bits de habilitacao dos clocks GPIO.
 *
 * Cada indice corresponde a uma porta GPIO.
 * As portas F e G nao existem no STM32F411.
 */

static const uint32_t g_gpio_clock_bit[8] =
{
    RCC_AHB1ENR_GPIOAEN, /* GPIOA - Indice 0 */
    RCC_AHB1ENR_GPIOBEN, /* GPIOB - Indice 1 */
    RCC_AHB1ENR_GPIOCEN, /* GPIOC - Indice 2 */
    RCC_AHB1ENR_GPIODEN, /* GPIOD - Indice 3 */
    RCC_AHB1ENR_GPIOEEN, /* GPIOE - Indice 4 */
    0,                  /* GPIOF - Indisponivel */
    0,                  /* GPIOG - Indisponivel */
    RCC_AHB1ENR_GPIOHEN  /* GPIOH - Indice 7 */
};

/*
 * Habilita o clock de uma porta GPIO.
 *
 * Registrador: RCC_AHB1ENR.
 *
 * Retorno:
 *  0 - Sucesso.
 * -1 - Porta invalida ou indisponivel.
 */

int stm32_rcc_enable_gpio(uint32_t port)
{
    /* Verifica se a porta GPIO existe */
    if (port >= 8U || g_gpio_clock_bit[port] == 0)
    {
        return -1;
    }

    /* Habilita o clock sem alterar os demais bits */
    modifyreg32(STM32_RCC_AHB1ENR,
                0,
                g_gpio_clock_bit[port]);

    /* Leitura de volta para respeitar o atraso de habilitacao */
    (void)getreg32(STM32_RCC_AHB1ENR);

    return 0;
}

/*
 * Habilita o clock do temporizador TIM2.
 *
 * Barramento: APB1.
 * Registrador: RCC_APB1ENR.
 * Bit 0: TIM2EN.
 *
 * O TIM2 sera utilizado para medir intervalos de
 * tempo em microssegundos no sensor HC-SR04.
 */

void stm32_rcc_enable_tim2(void)
{
    /* Habilita o bit TIM2EN */
    modifyreg32(STM32_RCC_APB1ENR,
                0,
                RCC_APB1ENR_TIM2EN);

    /* Aguarda a propagacao da habilitacao do clock */
    (void)getreg32(STM32_RCC_APB1ENR);
}

/*
 * Habilita o clock do periferico USART1.
 *
 * Barramento: APB2.
 * Registrador: RCC_APB2ENR.
 * Bit 4: USART1EN.
 *
 * Comunicacao serial bidirecional com o computador:
 * PA9  - USART1 TX.
 * PA10 - USART1 RX.
 */

void stm32_rcc_enable_usart1(void)
{
    /* Habilita o bit USART1EN */
    modifyreg32(STM32_RCC_APB2ENR,
                0,
                RCC_APB2ENR_USART1EN);

    /* Aguarda a propagacao da habilitacao do clock */
    (void)getreg32(STM32_RCC_APB2ENR);
}
