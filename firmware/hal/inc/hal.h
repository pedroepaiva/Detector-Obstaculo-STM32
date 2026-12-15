
/*
 * hal.h
 *
 * Baseado no codigo de Daniel P. Carvalho (UFU).
 * Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 * Adaptado para o projeto Detector de Obstaculos.
 *
 * Interface principal da camada de abstracao de hardware
 * (HAL - Hardware Abstraction Layer).
 */

#ifndef HAL_INC_HAL_H
#define HAL_INC_HAL_H

#include <stdint.h>
#include "digital_io.h"

/*
 * Funcao: setup
 *
 * Executada uma unica vez durante a inicializacao.
 * Responsavel pela configuracao dos componentes
 * e perifericos utilizados pela aplicacao.
 */

void setup(void);

/*
 * Funcao: loop
 *
 * Executada continuamente pelo main.c.
 *
 * Responsavel pela logica de funcionamento do sistema:
 *
 * - Medicao da distancia.
 * - Leitura dos botoes.
 * - Controle dos LEDs.
 * - Controle do buzzer e motor vibratorio.
 * - Processamento dos comandos recebidos pela UART.
 */

void loop(void);

/*
 * Funcao: millis
 *
 * Retorna o tempo decorrido em milissegundos
 * desde a inicializacao do SysTick.
 *
 * Utilizada para temporizacao nao bloqueante.
 */

uint32_t millis(void);

/*
 * Funcao: delay
 *
 * Realiza uma espera bloqueante em milissegundos.
 *
 * Parametro:
 *   ms - Tempo de espera em milissegundos.
 *
 * O SysTick deve estar previamente inicializado.
 */

void delay(uint32_t ms);

#endif /* HAL_INC_HAL_H */
