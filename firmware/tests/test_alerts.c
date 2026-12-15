
/*
 * test_alerts.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Testes unitarios do modulo de alertas.
 *
 * Executado no computador utilizando o GCC nativo,
 * sem a necessidade do microcontrolador.
 *
 * Simula:
 *   - Relogio do sistema (millis).
 *   - Configuracao dos pinos (pinMode).
 *   - Escrita nas saidas digitais (digitalWrite).
 *
 * Verifica:
 *   - Inicializacao.
 *   - Classificacao de distancias.
 *   - Estados de funcionamento.
 *   - Modos de alerta.
 *   - Temporizacao dos pulsos.
 *   - Sinalizacao de falhas.
 *   - Estouro do contador de tempo.
 */

#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#include "board.h"
#include "hal.h"
#include "alerts.h"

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
 * Simula a escrita nas saidas digitais.
 */

void digitalWrite(int pin, int value)
{
    assert(pin >= 0);
    assert(pin < BOARD_PIN_COUNT);

    assert(value == HIGH || value == LOW);

    estado_pinos[pin] = value;
}

/*
 * Avanca o relogio simulado e atualiza os alertas.
 */

static void advance_time(uint32_t ms)
{
    tempo_simulado += ms;

    alerts_update();
}

/*
 * Reinicializa o modulo antes de cada teste.
 */

static void reset_test(void)
{
    tempo_simulado = 0U;

    alerts_init();
}

/*
 * Verifica o estado dos LEDs.
 */

static void check_leds(int verde,
                       int amarelo,
                       int vermelho)
{
    assert(estado_pinos[LED_VERDE] == verde);

    assert(estado_pinos[LED_AMARELO] == amarelo);

    assert(estado_pinos[LED_VERMELHO] == vermelho);
}

/*
 * Verifica o estado do buzzer e do motor.
 */

static void check_outputs(int buzzer, int motor)
{
    assert(estado_pinos[BUZZER_CTRL] == buzzer);

    assert(estado_pinos[MOTOR_CTRL] == motor);
}

/*
 * Teste 1 - Inicializacao do modulo.
 */

static void test_init(void)
{
    reset_test();

    assert(modo_pinos[LED_VERDE] == OUTPUT);
    assert(modo_pinos[LED_AMARELO] == OUTPUT);
    assert(modo_pinos[LED_VERMELHO] == OUTPUT);

    assert(modo_pinos[BUZZER_CTRL] == OUTPUT);
    assert(modo_pinos[MOTOR_CTRL] == OUTPUT);

    assert(alerts_get_mode() == ALERT_MODE_BOTH);

    assert(alerts_get_state() == ALERT_STATE_OFF);

    check_leds(LOW, LOW, LOW);

    check_outputs(LOW, LOW);

    printf("test_init: OK\n");
}

/*
 * Teste 2 - Classificacao das distancias.
 *
 * Considera distancias previamente validadas
 * pelo modulo do sensor ultrassonico.
 */

static void test_distance(void)
{
    assert(alerts_classify_distance(20U) ==
           ALERT_STATE_DANGER);

    assert(alerts_classify_distance(199U) ==
           ALERT_STATE_DANGER);

    assert(alerts_classify_distance(200U) ==
           ALERT_STATE_DANGER);

    assert(alerts_classify_distance(201U) ==
           ALERT_STATE_WARNING);

    assert(alerts_classify_distance(499U) ==
           ALERT_STATE_WARNING);

    assert(alerts_classify_distance(500U) ==
           ALERT_STATE_WARNING);

    assert(alerts_classify_distance(501U) ==
           ALERT_STATE_SAFE);

    assert(alerts_classify_distance(4000U) ==
           ALERT_STATE_SAFE);

    printf("test_distance: OK\n");
}

/*
 * Teste 3 - Estado seguro.
 */

static void test_safe(void)
{
    reset_test();

    alerts_set_state(ALERT_STATE_SAFE);

    assert(alerts_get_state() == ALERT_STATE_SAFE);

    check_leds(HIGH, LOW, LOW);

    check_outputs(LOW, LOW);

    advance_time(1000U);

    check_leds(HIGH, LOW, LOW);

    check_outputs(LOW, LOW);

    printf("test_safe: OK\n");
}

/*
 * Teste 4 - Alerta de atencao.
 *
 * 500 ms ligado.
 * 500 ms desligado.
 */

static void test_warning(void)
{
    reset_test();

    alerts_set_state(ALERT_STATE_WARNING);

    check_leds(LOW, HIGH, LOW);

    /* Instante inicial: alerta ligado */

    check_outputs(HIGH, HIGH);

    /* Instante 499 ms */

    advance_time(499U);

    check_outputs(HIGH, HIGH);

    /* Instante 500 ms */

    advance_time(1U);

    check_outputs(LOW, LOW);

    /* Instante 999 ms */

    advance_time(499U);

    check_outputs(LOW, LOW);

    /* Instante 1000 ms */

    advance_time(1U);

    check_outputs(HIGH, HIGH);

    printf("test_warning: OK\n");
}

/*
 * Teste 5 - Alerta de perigo.
 *
 * 100 ms ligado.
 * 100 ms desligado.
 */

static void test_danger(void)
{
    reset_test();

    alerts_set_state(ALERT_STATE_DANGER);

    check_leds(LOW, LOW, HIGH);

    check_outputs(HIGH, HIGH);

    /* Instante 99 ms */

    advance_time(99U);

    check_outputs(HIGH, HIGH);

    /* Instante 100 ms */

    advance_time(1U);

    check_outputs(LOW, LOW);

    /* Instante 199 ms */

    advance_time(99U);

    check_outputs(LOW, LOW);

    /* Instante 200 ms */

    advance_time(1U);

    check_outputs(HIGH, HIGH);

    printf("test_danger: OK\n");
}

/*
 * Teste 6 - Modos de alerta.
 */

static void test_modes(void)
{
    reset_test();

    alerts_set_state(ALERT_STATE_DANGER);

    /* Somente buzzer */

    alerts_set_mode(ALERT_MODE_SOUND);

    check_outputs(HIGH, LOW);

    /* Somente motor */

    alerts_set_mode(ALERT_MODE_VIBRATION);

    check_outputs(LOW, HIGH);

    /* Ambos */

    alerts_set_mode(ALERT_MODE_BOTH);

    check_outputs(HIGH, HIGH);

    /* Verifica a alternancia ciclica */

    alerts_next_mode();

    assert(alerts_get_mode() == ALERT_MODE_SOUND);

    alerts_next_mode();

    assert(alerts_get_mode() ==
           ALERT_MODE_VIBRATION);

    alerts_next_mode();

    assert(alerts_get_mode() == ALERT_MODE_BOTH);

    printf("test_modes: OK\n");
}

/*
 * Teste 7 - Sinalizacao de falha.
 *
 * Primeiro pulso:    0 a 199 ms.
 * Intervalo:       200 a 399 ms.
 * Segundo pulso:   400 a 599 ms.
 * Pausa:           600 a 1499 ms.
 */

static void test_fault(void)
{
    reset_test();

    alerts_set_state(ALERT_STATE_FAULT);

    /* Instante 0 ms */

    check_leds(LOW, HIGH, LOW);

    check_outputs(HIGH, HIGH);

    /* Instante 199 ms */

    advance_time(199U);

    check_outputs(HIGH, HIGH);

    /* Instante 200 ms */

    advance_time(1U);

    check_outputs(LOW, LOW);

    /* Instante 250 ms */

    advance_time(50U);

    check_leds(LOW, LOW, LOW);

    check_outputs(LOW, LOW);

    /* Instante 399 ms */

    advance_time(149U);

    check_outputs(LOW, LOW);

    /* Instante 400 ms */

    advance_time(1U);

    check_outputs(HIGH, HIGH);

    /* Instante 500 ms */

    advance_time(100U);

    check_leds(LOW, HIGH, LOW);

    check_outputs(HIGH, HIGH);

    /* Instante 599 ms */

    advance_time(99U);

    check_outputs(HIGH, HIGH);

    /* Instante 600 ms */

    advance_time(1U);

    check_outputs(LOW, LOW);

    /* Instante 1499 ms */

    advance_time(899U);

    check_outputs(LOW, LOW);

    /* Instante 1500 ms: novo ciclo */

    advance_time(1U);

    check_outputs(HIGH, HIGH);

    printf("test_fault: OK\n");
}

/*
 * Teste 8 - Modos durante uma falha.
 */

static void test_fault_modes(void)
{
    reset_test();

    alerts_set_state(ALERT_STATE_FAULT);

    alerts_set_mode(ALERT_MODE_SOUND);

    check_outputs(HIGH, LOW);

    alerts_set_mode(ALERT_MODE_VIBRATION);

    check_outputs(LOW, HIGH);

    alerts_set_mode(ALERT_MODE_BOTH);

    check_outputs(HIGH, HIGH);

    advance_time(200U);

    check_outputs(LOW, LOW);

    printf("test_fault_modes: OK\n");
}

/*
 * Teste 9 - Desativacao do monitoramento.
 */

static void test_off(void)
{
    reset_test();

    alerts_set_state(ALERT_STATE_DANGER);

    check_outputs(HIGH, HIGH);

    alerts_set_state(ALERT_STATE_OFF);

    check_leds(LOW, LOW, LOW);

    check_outputs(LOW, LOW);

    advance_time(2000U);

    check_leds(LOW, LOW, LOW);

    check_outputs(LOW, LOW);

    printf("test_off: OK\n");
}

/*
 * Teste 10 - Estouro do contador de tempo.
 */

static void test_overflow(void)
{
    reset_test();

    tempo_simulado = 0xfffffff0U;

    alerts_set_state(ALERT_STATE_DANGER);

    check_outputs(HIGH, HIGH);

    /* A soma atravessa o limite do uint32_t */

    advance_time(100U);

    check_outputs(LOW, LOW);

    advance_time(100U);

    check_outputs(HIGH, HIGH);

    printf("test_overflow: OK\n");
}

/*
 * Teste 11 - Manutencao da temporizacao.
 *
 * Uma nova medicao com o mesmo estado nao
 * deve reiniciar a temporizacao do alerta.
 */

static void test_same_state(void)
{
    reset_test();

    alerts_set_state(ALERT_STATE_WARNING);

    advance_time(300U);

    alerts_set_state(ALERT_STATE_WARNING);

    check_outputs(HIGH, HIGH);

    advance_time(200U);

    check_outputs(LOW, LOW);

    /* Repete a verificacao no estado de falha */

    reset_test();

    alerts_set_state(ALERT_STATE_FAULT);

    advance_time(100U);

    alerts_set_state(ALERT_STATE_FAULT);

    advance_time(100U);

    check_outputs(LOW, LOW);

    advance_time(200U);

    check_outputs(HIGH, HIGH);

    printf("test_same_state: OK\n");
}

/*
 * Teste 12 - Atualizacao apos varios intervalos.
 */

static void test_multiple_intervals(void)
{
    reset_test();

    alerts_set_state(ALERT_STATE_DANGER);

    /* Tres intervalos: pulso desligado */

    advance_time(300U);

    check_outputs(LOW, LOW);

    /* Dois intervalos: mantem desligado */

    advance_time(200U);

    check_outputs(LOW, LOW);

    /* Um intervalo: pulso ligado */

    advance_time(100U);

    check_outputs(HIGH, HIGH);

    printf("test_multiple_intervals: OK\n");
}

/*
 * Funcao principal dos testes.
 */

int main(void)
{
    printf("\n");
    printf("================================\n");
    printf("TESTES UNITARIOS - ALERTAS\n");
    printf("================================\n");

    test_init();

    test_distance();

    test_safe();

    test_warning();

    test_danger();

    test_modes();

    test_fault();

    test_fault_modes();

    test_off();

    test_overflow();

    test_same_state();

    test_multiple_intervals();

    printf("================================\n");
    printf("test_alerts: OK\n");
    printf("12 grupos de testes aprovados.\n");
    printf("================================\n");

    return 0;
}
