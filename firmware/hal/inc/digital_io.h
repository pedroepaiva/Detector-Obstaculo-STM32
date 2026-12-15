
/*
 * digital_io.h
 *
 * Baseado no codigo de Daniel P. Carvalho (UFU).
 * Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 * Adaptado para o projeto Detector de Obstaculos.
 */

#ifndef __HAL_INC_DIGITAL_IO_H
#define __HAL_INC_DIGITAL_IO_H

/* Niveis logicos dos pinos digitais */

enum digital_io_state_e
{
    LOW = 0,    /* Nivel logico baixo - aproximadamente 0 V */
    HIGH        /* Nivel logico alto - aproximadamente 3,3 V */
};

/* Modos de funcionamento dos pinos digitais */

enum digital_io_mode_e
{
    INPUT,        /* Entrada digital */
    OUTPUT,       /* Saida digital */
    INPUT_PULLUP  /* Entrada com resistor pull-up interno */
};

/*
 * Funcao: digitalRead
 *
 * Realiza a leitura do estado logico de um pino digital.
 *
 * Parametro:
 *   pin - Identificador logico do pino definido em board.h.
 *
 * Retorno:
 *   HIGH - Nivel logico alto.
 *   LOW  - Nivel logico baixo ou erro de mapeamento.
 *
 * Utilizada na leitura dos botoes e do sinal ECHO do HC-SR04.
 */

int digitalRead(int pin);

/*
 * Funcao: digitalWrite
 *
 * Define o nivel logico de um pino digital configurado como saida.
 *
 * Parametros:
 *   pin   - Identificador logico do pino definido em board.h.
 *   value - Nivel logico desejado (HIGH ou LOW).
 *
 * Retorno:
 *   Nenhum.
 *
 * Utilizada no controle dos LEDs, do motor vibratorio,
 * do buzzer e do sinal TRIG do HC-SR04.
 */

void digitalWrite(int pin, int value);

/*
 * Funcao: pinMode
 *
 * Configura o modo de funcionamento de um pino digital.
 *
 * Parametros:
 *   pin  - Identificador logico do pino definido em board.h.
 *   mode - Modo de funcionamento (INPUT, OUTPUT ou INPUT_PULLUP).
 *
 * Retorno:
 *   Nenhum.
 *
 * Utilizada durante a inicializacao dos GPIOs do projeto.
 */

void pinMode(int pin, int mode);

#endif /* __HAL_INC_DIGITAL_IO_H */
