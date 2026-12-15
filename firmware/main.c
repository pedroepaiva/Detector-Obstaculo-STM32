
/*
 * main.c
 *
 * Baseado no codigo de Daniel P. Carvalho (UFU).
 * Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 * Adaptado para o projeto Detector de Obstaculos.
 *
 * Responsavel pela inicializacao e execucao do firmware.
 */

#include "hal.h"
#include "board.h"
#include "armv7m_systick.h"

int main(void)
{
    /*
     * Inicializa o SysTick utilizando o clock de 16 MHz.
     * O temporizador gera uma interrupcao a cada 1 ms.
     */

    if (systick_init(BOARD_SYSCLK_HZ) != 0)
    {
        /* Interrompe a execucao em caso de falha */
        while (1)
        {
        }
    }

    /* Configura os componentes e perifericos do projeto */

    setup();

    /* Executa continuamente a logica do detector de obstaculos */

    while (1)
    {
        loop();
    }

    return 0;
}
