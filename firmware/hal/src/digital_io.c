
/*
 * digital_io.c
 *
 * Baseado no codigo de Daniel Pereira de Carvalho (UFU).
 * Adaptado para o projeto Detector de Obstaculos.
 */

#include "board.h"
#include "stm32_gpio.h"
#include "digital_io.h"

/*
 * Realiza a leitura do estado logico de um pino digital.
 *
 * Utilizada para ler os botoes e o sinal ECHO do HC-SR04.
 */

int digitalRead(int pin)
{
    uint32_t pinset;
    bool value;

    /* Identifica o pino fisico correspondente ao pino logico */
    if (pinMap(pin, &pinset) != 0)
    {
        return LOW;
    }

    /* Realiza a leitura do pino atraves do driver GPIO */
    value = stm32_gpio_read(pinset);

    /* Retorna o nivel logico identificado */
    return value ? HIGH : LOW;
}

/*
 * Define o nivel logico de um pino digital.
 *
 * Utilizada para controlar os LEDs, o buzzer, o motor
 * vibratorio e o sinal TRIG do HC-SR04.
 */

void digitalWrite(int pin, int value)
{
    uint32_t pinset;

    /* Identifica o pino fisico e verifica se ele e valido */
    if (pinMap(pin, &pinset) != 0)
    {
        return;
    }

    /* Converte o valor para booleano e aciona o GPIO */
    stm32_gpio_write(pinset, (bool)value);
}

/*
 * Configura o modo de funcionamento de um pino digital.
 *
 * Modos disponiveis:
 * INPUT        - Entrada digital.
 * OUTPUT       - Saida digital push-pull.
 * INPUT_PULLUP - Entrada com resistor pull-up interno.
 */

void pinMode(int pin, int mode)
{
    uint32_t configset = 0;

    /* Identifica o pino fisico que sera configurado */
    if (pinMap(pin, &configset) != 0)
    {
        return;
    }

    /* Seleciona o modo de funcionamento do pino */
    switch (mode)
    {
        case INPUT:
            /* Configura o GPIO como entrada digital */
            configset |= GPIO_INPUT;
            break;

        case OUTPUT:
            /* Configura o GPIO como saida push-pull */
            configset |= (GPIO_OUTPUT | GPIO_PUSHPULL);
            break;

        case INPUT_PULLUP:
            /* Configura a entrada com resistor pull-up interno */
            configset |= (GPIO_INPUT | GPIO_PULLUP);
            break;

        default:
            /* Encerra a funcao caso o modo seja invalido */
            return;
    }

    /* Aplica a configuracao aos registradores do STM32 */
    stm32_gpio_config(configset);
}
