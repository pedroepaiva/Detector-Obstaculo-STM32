
/*
 * bsp_gpio.c
 *
 * Baseado no codigo de Daniel Pereira de Carvalho (UFU).
 * Adaptado para o projeto Detector de Obstaculos.
 */

#include "board.h"
#include "stm32_gpio.h"

/* Mapeamento dos pinos fisicos da Black Pill */

static const uint32_t digitalPins[BOARD_PIN_COUNT] =
{
    [LED_ONBOARD]  = GPIO_PORTC | GPIO_PIN13, /* PC13 - LED integrado */

    [LED_VERDE]    = GPIO_PORTA | GPIO_PIN0,  /* PA0  - LED verde */
    [LED_AMARELO]  = GPIO_PORTA | GPIO_PIN1,  /* PA1  - LED amarelo */
    [LED_VERMELHO] = GPIO_PORTA | GPIO_PIN2,  /* PA2  - LED vermelho */

    [HC_TRIG]      = GPIO_PORTB | GPIO_PIN0,  /* PB0  - Trigger HC-SR04 */
    [HC_ECHO]      = GPIO_PORTB | GPIO_PIN1,  /* PB1  - Echo HC-SR04 */

    [MOTOR_CTRL]   = GPIO_PORTB | GPIO_PIN5,  /* PB5  - Motor vibratorio */
    [BUZZER_CTRL]  = GPIO_PORTB | GPIO_PIN6,  /* PB6  - Buzzer */

    [BTN_MONITOR]  = GPIO_PORTB | GPIO_PIN7,  /* PB7  - Botao monitoramento */
    [BTN_MODO]     = GPIO_PORTB | GPIO_PIN8,  /* PB8  - Botao modo de alerta */

    [UART_TX]      = GPIO_PORTA | GPIO_PIN9,  /* PA9  - USART1 TX */
    [UART_RX]      = GPIO_PORTA | GPIO_PIN10  /* PA10 - USART1 RX */
};

/* Funcao de mapeamento dos pinos */

int pinMap(int pin, uint32_t *pinset)
{
    /* Verifica se o indice do pino e valido */
    if ((pin < 0) || (pin >= BOARD_PIN_COUNT))
    {
        return -1;
    }

    /* Verifica se o ponteiro e nulo */
    if (pinset == 0)
    {
        return -1;
    }

    /* Armazena a codificacao do pino fisico */
    *pinset = digitalPins[pin];

    return 0;
}
