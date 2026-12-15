
/*
 * test_buttons.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Testes unitarios do modulo de leitura dos botoes.
 *
 * Executado no computador utilizando o GCC nativo,
 * sem a necessidade do microcontrolador.
 *
 * Simula:
 *   - Relogio do sistema (millis).
 *   - Configuracao dos pinos (pinMode).
 *   - Leitura das entradas digitais (digitalRead).
 *
 * Verifica:
 *   - Inicializacao dos botoes.
 *   - Debounce por software.
 *   - Deteccao de pressionamentos.
 *   - Consumo dos eventos.
 *   - Rejeicao de oscilacoes.
 *   - Independencia dos botoes.
 *   - Estouro do contador de tempo.
 */

#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#include "board.h"
#include "hal.h"
#include "buttons.h"

/*
 * Variaveis utilizadas na simulacao.
 */

static uint32_t tempo_simulado = 0U;

static int estado_pinos[BOARD_PIN_COUNT];

static int modo_pinos[BOARD_PIN_COUNT];

/*
 * Simula a funcao millis().
 */

uint32_t millis(void)
{
    return tempo_simulado;
}

/*
 * Simula a configuracao dos pinos.
 */

void pinMode(int pin, int mode)
{
    assert(pin >= 0);
    assert(pin < BOARD_PIN_COUNT);

    modo_pinos[pin] = mode;
}

/*
 * Simula a leitura de uma entrada digital.
 */

int digitalRead(int pin)
{
    assert(pin >= 0);
    assert(pin < BOARD_PIN_COUNT);

    return estado_pinos[pin];
}

/*
 * Avanca o relogio simulado.
 *
 * Atualiza o modulo de botoes apos
 * a passagem do intervalo solicitado.
 */

static void advance_time(uint32_t ms)
{
    tempo_simulado += ms;

    buttons_update();
}

/*
 * Simula o pressionamento de um botao.
 *
 * Com pull-up, LOW indica botao pressionado.
 */

static void press_button(int pin)
{
    estado_pinos[pin] = LOW;

    buttons_update();
}

/*
 * Simula a liberacao de um botao.
 *
 * Com pull-up, HIGH indica botao liberado.
 */

static void release_button(int pin)
{
    estado_pinos[pin] = HIGH;

    buttons_update();
}

/*
 * Reinicializa o ambiente antes de cada teste.
 */

static void reset_test(void)
{
    int i;

    tempo_simulado = 0U;

    /* Inicializa todas as entradas simuladas */

    for (i = 0; i < BOARD_PIN_COUNT; i++)
    {
        estado_pinos[i] = HIGH;

        modo_pinos[i] = -1;
    }

    buttons_init();
}

/*
 * Teste 1 - Inicializacao dos botoes.
 */

static void test_init(void)
{
    reset_test();

    /* Verifica a configuracao dos pinos */

    assert(modo_pinos[BTN_MONITOR] ==
           INPUT_PULLUP);

    assert(modo_pinos[BTN_MODO] ==
           INPUT_PULLUP);

    /* Nenhum evento deve estar pendente */

    assert(!button_monitor_pressed());

    assert(!button_mode_pressed());

    printf("test_init: OK\n");
}

/*
 * Teste 2 - Pressionamento do botao monitor.
 */

static void test_monitor_press(void)
{
    reset_test();

    press_button(BTN_MONITOR);

    /* Ainda nao completou o debounce */

    assert(!button_monitor_pressed());

    advance_time(49U);

    assert(!button_monitor_pressed());

    /* Completa os 50 ms de estabilizacao */

    advance_time(1U);

    assert(button_monitor_pressed());

    /* O evento deve ser consumido */

    assert(!button_monitor_pressed());

    /* O outro botao permanece independente */

    assert(!button_mode_pressed());

    printf("test_monitor_press: OK\n");
}

/*
 * Teste 3 - Pressionamento do botao de modo.
 */

static void test_mode_press(void)
{
    reset_test();

    press_button(BTN_MODO);

    advance_time(49U);

    assert(!button_mode_pressed());

    advance_time(1U);

    assert(button_mode_pressed());

    assert(!button_mode_pressed());

    assert(!button_monitor_pressed());

    printf("test_mode_press: OK\n");
}

/*
 * Teste 4 - Pressionamento muito curto.
 *
 * Um pressionamento inferior a 50 ms
 * nao deve gerar um evento.
 */

static void test_short_press(void)
{
    reset_test();

    press_button(BTN_MONITOR);

    advance_time(20U);

    release_button(BTN_MONITOR);

    advance_time(100U);

    assert(!button_monitor_pressed());

    printf("test_short_press: OK\n");
}

/*
 * Teste 5 - Oscilacao dos contatos mecanicos.
 *
 * Simula varias mudancas entre HIGH e LOW
 * antes da estabilizacao definitiva.
 */

static void test_bounce(void)
{
    reset_test();

    press_button(BTN_MONITOR);

    advance_time(10U);

    release_button(BTN_MONITOR);

    advance_time(10U);

    press_button(BTN_MONITOR);

    advance_time(10U);

    release_button(BTN_MONITOR);

    advance_time(10U);

    /* Ultima oscilacao: instante 40 ms */

    press_button(BTN_MONITOR);

    advance_time(49U);

    /* Instante 89 ms */

    assert(!button_monitor_pressed());

    advance_time(1U);

    /* Instante 90 ms */

    assert(button_monitor_pressed());

    assert(!button_monitor_pressed());

    printf("test_bounce: OK\n");
}

/*
 * Teste 6 - Pressionamento prolongado.
 *
 * Manter o botao pressionado nao deve
 * gerar eventos repetidos.
 */

static void test_long_press(void)
{
    reset_test();

    press_button(BTN_MONITOR);

    advance_time(50U);

    assert(button_monitor_pressed());

    advance_time(1000U);

    assert(!button_monitor_pressed());

    advance_time(5000U);

    assert(!button_monitor_pressed());

    printf("test_long_press: OK\n");
}

/*
 * Teste 7 - Novo pressionamento.
 *
 * O botao deve ser liberado e estabilizado
 * antes de reconhecer um novo pressionamento.
 */

static void test_second_press(void)
{
    reset_test();

    /* Primeiro pressionamento */

    press_button(BTN_MONITOR);

    advance_time(50U);

    assert(button_monitor_pressed());

    /* Libera o botao */

    release_button(BTN_MONITOR);

    advance_time(50U);

    /* A liberacao nao gera evento */

    assert(!button_monitor_pressed());

    /* Segundo pressionamento */

    press_button(BTN_MONITOR);

    advance_time(50U);

    assert(button_monitor_pressed());

    assert(!button_monitor_pressed());

    printf("test_second_press: OK\n");
}

/*
 * Teste 8 - Independencia dos botoes.
 */

static void test_independent_buttons(void)
{
    reset_test();

    /* Pressiona somente o botao monitor */

    press_button(BTN_MONITOR);

    advance_time(50U);

    assert(button_monitor_pressed());

    assert(!button_mode_pressed());

    /*
     * Mantem o primeiro botao pressionado
     * e pressiona o segundo.
     */

    press_button(BTN_MODO);

    advance_time(50U);

    assert(button_mode_pressed());

    assert(!button_monitor_pressed());

    printf("test_independent_buttons: OK\n");
}

/*
 * Teste 9 - Pressionamento simultaneo.
 */

static void test_simultaneous_buttons(void)
{
    reset_test();

    /* Pressiona os dois botoes */

    estado_pinos[BTN_MONITOR] = LOW;

    estado_pinos[BTN_MODO] = LOW;

    buttons_update();

    advance_time(49U);

    assert(!button_monitor_pressed());

    assert(!button_mode_pressed());

    advance_time(1U);

    /* Ambos devem gerar eventos */

    assert(button_monitor_pressed());

    assert(button_mode_pressed());

    /* Ambos os eventos foram consumidos */

    assert(!button_monitor_pressed());

    assert(!button_mode_pressed());

    printf("test_simultaneous_buttons: OK\n");
}

/*
 * Teste 10 - Estouro do contador de tempo.
 *
 * Verifica o debounce quando o contador
 * atravessa o limite de 32 bits.
 */

static void test_overflow(void)
{
    reset_test();

    /* Instante proximo ao estouro */

    tempo_simulado = 0xfffffff0U;

    buttons_init();

    press_button(BTN_MONITOR);

    /*
     * A passagem de 49 ms atravessa
     * o limite de uint32_t.
     */

    advance_time(49U);

    assert(!button_monitor_pressed());

    advance_time(1U);

    assert(button_monitor_pressed());

    assert(!button_monitor_pressed());

    printf("test_overflow: OK\n");
}

/*
 * Teste 11 - Preservacao de evento pendente.
 *
 * Um evento valido deve permanecer armazenado
 * ate ser consultado pela aplicacao.
 */

static void test_pending_event(void)
{
    reset_test();

    press_button(BTN_MONITOR);

    advance_time(50U);

    /* Nao consulta o evento imediatamente */

    advance_time(100U);

    release_button(BTN_MONITOR);

    advance_time(50U);

    /* O evento ainda deve estar pendente */

    assert(button_monitor_pressed());

    /* A segunda consulta deve retornar false */

    assert(!button_monitor_pressed());

    printf("test_pending_event: OK\n");
}

/*
 * Teste 12 - Botao pressionado na inicializacao.
 *
 * Um botao mantido pressionado durante a
 * inicializacao nao gera evento automaticamente.
 *
 * Deve ser liberado e pressionado novamente.
 */

static void test_pressed_at_startup(void)
{
    reset_test();

    estado_pinos[BTN_MONITOR] = LOW;

    buttons_init();

    advance_time(100U);

    assert(!button_monitor_pressed());

    /* Libera o botao */

    release_button(BTN_MONITOR);

    advance_time(50U);

    assert(!button_monitor_pressed());

    /* Realiza um novo pressionamento */

    press_button(BTN_MONITOR);

    advance_time(50U);

    assert(button_monitor_pressed());

    printf("test_pressed_at_startup: OK\n");
}

/*
 * Teste 13 - Liberacao instavel.
 *
 * Uma liberacao inferior a 50 ms nao deve
 * permitir um novo evento de pressionamento.
 */

static void test_unstable_release(void)
{
    reset_test();

    press_button(BTN_MONITOR);

    advance_time(50U);

    assert(button_monitor_pressed());

    /* Libera por apenas 20 ms */

    release_button(BTN_MONITOR);

    advance_time(20U);

    /* Pressiona novamente antes de estabilizar */

    press_button(BTN_MONITOR);

    advance_time(100U);

    /* Nao houve uma liberacao valida */

    assert(!button_monitor_pressed());

    printf("test_unstable_release: OK\n");
}

/*
 * Funcao principal dos testes.
 */

int main(void)
{
    printf("\n");
    printf("================================\n");
    printf("TESTES UNITARIOS - BOTOES\n");
    printf("================================\n");

    test_init();

    test_monitor_press();

    test_mode_press();

    test_short_press();

    test_bounce();

    test_long_press();

    test_second_press();

    test_independent_buttons();

    test_simultaneous_buttons();

    test_overflow();

    test_pending_event();

    test_pressed_at_startup();

    test_unstable_release();

    printf("================================\n");
    printf("test_buttons: OK\n");
    printf("13 grupos de testes aprovados.\n");
    printf("================================\n");

    return 0;
}
