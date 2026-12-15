
/*
 * stm32_gpio.c
 *
 * Baseado no codigo de Daniel P. Carvalho (UFU).
 * Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 * Adaptado para o projeto Detector de Obstaculos.
 */

#include "armv7m.h"
#include "stm32_rcc.h"
#include "stm32_gpio.h"
#include "stm32f411_memmap.h"

/* Deslocamentos dos registradores de funcoes alternativas */

#define STM32_GPIO_AFRL_OFFSET  0x0020U
#define STM32_GPIO_AFRH_OFFSET  0x0024U

#define GPIO_PORT_COUNT 8U

/*
 * Enderecos base das portas GPIO do STM32F411.
 *
 * Os enderecos sao definidos em stm32f411_memmap.h,
 * centralizando o mapa de memoria do microcontrolador.
 *
 * O indice corresponde ao campo GPIO_PORT do pinset.
 * As portas F e G nao existem neste microcontrolador.
 */

static const uint32_t g_gpiobase[GPIO_PORT_COUNT] =
{
    STM32_GPIOA_BASE, /* GPIOA */
    STM32_GPIOB_BASE, /* GPIOB */
    STM32_GPIOC_BASE, /* GPIOC */
    STM32_GPIOD_BASE, /* GPIOD */
    STM32_GPIOE_BASE, /* GPIOE */
    0,               /* GPIOF - indisponivel */
    0,               /* GPIOG - indisponivel */
    STM32_GPIOH_BASE  /* GPIOH */
};

/*
 * Realiza a leitura do estado logico de um GPIO.
 *
 * IDR: leitura de um pino configurado como entrada.
 * ODR: leitura do estado armazenado em uma saida.
 */

bool stm32_gpio_read(uint32_t pinset)
{
    uint32_t pin;
    uint32_t port;
    uint32_t regval;
    uint32_t base_address;
    uint32_t pin_mode;

    /* Extrai o numero do pino e da porta */
    pin = (pinset & GPIO_PIN_MASK) >> GPIO_PIN_SHIFT;
    port = (pinset & GPIO_PORT_MASK) >> GPIO_PORT_SHIFT;

    /* Verifica se a porta existe */
    if (port >= GPIO_PORT_COUNT || g_gpiobase[port] == 0)
    {
        return false;
    }

    /* Obtem o endereco base da porta */
    base_address = g_gpiobase[port];

    /* Identifica o modo de funcionamento do pino */
    regval = getreg32(base_address + STM32_GPIO_MODER_OFFSET);

    pin_mode = (regval & (3U << GPIO_MODER_SHIFT(pin)))
               >> GPIO_MODER_SHIFT(pin);

    if (pin_mode == GPIO_MODER_INPUT)
    {
        /* Le o nivel logico presente na entrada */
        regval = getreg32(base_address + STM32_GPIO_IDR_OFFSET);
    }
    else if (pin_mode == GPIO_MODER_OUTPUT)
    {
        /* Le o estado armazenado na saida */
        regval = getreg32(base_address + STM32_GPIO_ODR_OFFSET);
    }
    else
    {
        /* Modo nao suportado pela leitura digital */
        return false;
    }

    /* Isola o bit correspondente ao pino */
    return (regval & (1U << pin)) != 0;
}

/*
 * Define o nivel logico de um GPIO configurado como saida.
 *
 * Utiliza o registrador BSRR para alterar apenas o pino
 * desejado, sem modificar as demais saidas da porta.
 */

void stm32_gpio_write(uint32_t pinset, bool value)
{
    uint32_t pin;
    uint32_t port;
    uint32_t regval;
    uint32_t base_address;
    uint32_t pin_mode;

    /* Extrai o numero do pino e da porta */
    pin = (pinset & GPIO_PIN_MASK) >> GPIO_PIN_SHIFT;
    port = (pinset & GPIO_PORT_MASK) >> GPIO_PORT_SHIFT;

    /* Verifica se a porta existe */
    if (port >= GPIO_PORT_COUNT || g_gpiobase[port] == 0)
    {
        return;
    }

    base_address = g_gpiobase[port];

    /* Verifica o modo atual do GPIO */
    regval = getreg32(base_address + STM32_GPIO_MODER_OFFSET);

    pin_mode = (regval & (3U << GPIO_MODER_SHIFT(pin)))
               >> GPIO_MODER_SHIFT(pin);

    if (pin_mode == GPIO_MODER_OUTPUT)
    {
        /*
         * BSRR:
         * Bits  0 a 15 - colocam a saida em nivel alto.
         * Bits 16 a 31 - colocam a saida em nivel baixo.
         */

        if (value)
        {
            putreg32(1U << pin,
                     base_address + STM32_GPIO_BSRR_OFFSET);
        }
        else
        {
            putreg32(1U << (pin + 16U),
                     base_address + STM32_GPIO_BSRR_OFFSET);
        }
    }
}

/*
 * Configura os registradores de um GPIO.
 *
 * MODER   - Modo de funcionamento.
 * OTYPER  - Tipo de saida.
 * OSPEEDR - Velocidade da saida.
 * PUPDR   - Resistores internos.
 * AFRL/H  - Funcao alternativa.
 *
 * Retorno:
 *  0 - Configuracao realizada com sucesso.
 * -1 - Configuracao invalida.
 */

int stm32_gpio_config(uint32_t configset)
{
    uint32_t pin;
    uint32_t port;
    uint32_t pin_mode;
    uint32_t pin_setting;
    uint32_t base_address;
    uint32_t af;
    uint32_t af_shift;
    uint32_t af_offset;

    /* Extrai o numero do pino e da porta */
    pin = (configset & GPIO_PIN_MASK) >> GPIO_PIN_SHIFT;
    port = (configset & GPIO_PORT_MASK) >> GPIO_PORT_SHIFT;

    /* Verifica se a porta existe */
    if (port >= GPIO_PORT_COUNT || g_gpiobase[port] == 0)
    {
        return -1;
    }

    /* Habilita o clock da porta GPIO atraves do RCC */
    if (stm32_rcc_enable_gpio(port) < 0)
    {
        return -1;
    }

    base_address = g_gpiobase[port];

    /* Identifica o modo de funcionamento solicitado */
    switch (configset & GPIO_MODE_MASK)
    {
        case GPIO_INPUT:
            pin_mode = GPIO_MODER_INPUT;
            break;

        case GPIO_OUTPUT:
            pin_mode = GPIO_MODER_OUTPUT;
            break;

        case GPIO_ALT:
            pin_mode = GPIO_MODER_ALT;
            break;

        case GPIO_ANALOG:
            pin_mode = GPIO_MODER_ANALOG;
            break;

        default:
            return -1;
    }

    /*
     * Configura o tipo de saida no OTYPER.
     * 0 - Push-pull.
     * 1 - Open-drain.
     */

    pin_setting = GPIO_OTYPER_PP;

    if ((pin_mode == GPIO_MODER_OUTPUT ||
         pin_mode == GPIO_MODER_ALT) &&
        (configset & GPIO_OPENDRAIN) != 0)
    {
        pin_setting = GPIO_OTYPER_OD;
    }

    modifyreg32(base_address + STM32_GPIO_OTYPER_OFFSET,
                1U << pin,
                pin_setting << pin);

    /*
     * Configura a velocidade da saida no OSPEEDR.
     * Cada pino utiliza dois bits.
     */

    pin_setting = (configset & GPIO_SPEED_MASK)
                  >> GPIO_SPEED_SHIFT;

    modifyreg32(base_address + STM32_GPIO_OSPEEDR_OFFSET,
                3U << (pin * 2U),
                pin_setting << (pin * 2U));

    /*
     * Configura os resistores internos no PUPDR.
     * 00 - Sem resistor.
     * 01 - Pull-up.
     * 10 - Pull-down.
     */

    pin_setting = GPIO_PUPDR_NONE;

    if (pin_mode != GPIO_MODER_ANALOG)
    {
        switch (configset & GPIO_PUPD_MASK)
        {
            case GPIO_PULLUP:
                pin_setting = GPIO_PUPDR_PULLUP;
                break;

            case GPIO_PULLDOWN:
                pin_setting = GPIO_PUPDR_PULLDOWN;
                break;

            case GPIO_FLOAT:
            default:
                pin_setting = GPIO_PUPDR_NONE;
                break;
        }
    }

    modifyreg32(base_address + STM32_GPIO_PUPDR_OFFSET,
                3U << (pin * 2U),
                pin_setting << (pin * 2U));

    /*
     * Configura a funcao alternativa do GPIO.
     *
     * AFRL - Pinos 0 a 7.
     * AFRH - Pinos 8 a 15.
     *
     * Cada pino utiliza quatro bits.
     */

    if (pin_mode == GPIO_MODER_ALT)
    {
        /* Extrai o numero da funcao alternativa */
        af = (configset & GPIO_AF_MASK) >> GPIO_AF_SHIFT;

        /* Seleciona o registrador correspondente */
        if (pin < 8U)
        {
            af_offset = STM32_GPIO_AFRL_OFFSET;
        }
        else
        {
            af_offset = STM32_GPIO_AFRH_OFFSET;
        }

        /* Calcula a posicao dos quatro bits do pino */
        af_shift = (pin % 8U) * 4U;

        /* Limpa a configuracao anterior e seleciona a AF */
        modifyreg32(base_address + af_offset,
                    15U << af_shift,
                    af << af_shift);
    }

    /*
     * Configura o modo de funcionamento no MODER.
     *
     * 00 - Entrada.
     * 01 - Saida.
     * 10 - Funcao alternativa.
     * 11 - Analogico.
     *
     * O modo e aplicado por ultimo, depois dos demais
     * parametros de configuracao.
     */

    modifyreg32(base_address + STM32_GPIO_MODER_OFFSET,
                3U << (pin * 2U),
                pin_mode << (pin * 2U));

    return 0;
}
