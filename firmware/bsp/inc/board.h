
/*
 * board.h
 *
 * Baseado no codigo de Daniel P. Carvalho (UFU).
 * Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 * Adaptado para o projeto Detector de Obstaculos.
 */

#ifndef __BSP_INC_BOARD_H
#define __BSP_INC_BOARD_H

#include <stdint.h>

/* Frequencia do clock interno HSI - 16 MHz */

#define BOARD_SYSCLK_HZ 16000000UL

/* Identificadores logicos dos pinos da Black Pill */

enum board_pin_e
{
    LED_ONBOARD = 0, /* PC13 - LED integrado */

    LED_VERDE,       /* PA0  - LED verde */
    LED_AMARELO,     /* PA1  - LED amarelo */
    LED_VERMELHO,    /* PA2  - LED vermelho */

    HC_TRIG,         /* PB0  - Trigger HC-SR04 */
    HC_ECHO,         /* PB1  - Echo HC-SR04 */

    MOTOR_CTRL,      /* PB5  - Motor vibratorio */
    BUZZER_CTRL,     /* PB6  - Buzzer */

    BTN_MONITOR,     /* PB7  - Botao monitoramento */
    BTN_MODO,        /* PB8  - Botao modo de alerta */

    UART_TX,         /* PA9  - USART1 TX */
    UART_RX,         /* PA10 - USART1 RX */

    BOARD_PIN_COUNT  /* Quantidade de pinos mapeados */
};

/* Funcao de mapeamento dos pinos */

int pinMap(int pin, uint32_t *pinset);

#endif /* __BSP_INC_BOARD_H */
