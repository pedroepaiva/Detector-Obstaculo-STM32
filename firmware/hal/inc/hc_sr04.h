
/*
 * hc_sr04.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Interface do driver do sensor ultrassonico HC-SR04.
 *
 * Pinos utilizados na Black Pill:
 * PB0 - TRIG: disparo da medicao.
 * PB1 - ECHO: retorno do pulso.
 */

#ifndef HC_SR04_H
#define HC_SR04_H

#include <stdint.h>

/*
 * Parametros de funcionamento do sensor.
 */

/* Tempo em nivel baixo antes do disparo */

#define HC_SR04_TRIGGER_LOW_US     2U

/* Duracao do pulso de disparo */

#define HC_SR04_TRIGGER_HIGH_US    12U

/* Tempo maximo de espera pelo sinal ECHO */

#define HC_SR04_TIMEOUT_US         30000U

/* Intervalo entre os disparos consecutivos */

#define HC_SR04_INTERVAL_MS        100U

/* Limites nominais de medicao do sensor, em milimetros */

#define HC_SR04_MIN_DISTANCE_MM    20U
#define HC_SR04_MAX_DISTANCE_MM    4000U

/*
 * Codigos de retorno das medicoes.
 */

enum hc_sr04_status_e
{
    HC_SR04_OK = 0,          /* Medicao valida */
    HC_SR04_TIMEOUT = -1,    /* Tempo de espera excedido */
    HC_SR04_OUT_OF_RANGE = -2, /* Distancia fora da faixa */
    HC_SR04_INVALID_ARG = -3  /* Ponteiro invalido */
};

/*
 * Funcao: hc_sr04_init
 *
 * Configura os pinos utilizados pelo sensor.
 *
 * PB0 - TRIG: saida digital.
 * PB1 - ECHO: entrada digital.
 *
 * O TIM2 deve ser inicializado antes das medicoes.
 */

void hc_sr04_init(void);

/*
 * Funcao: hc_sr04_measure
 *
 * Realiza uma medicao de distancia utilizando
 * o sensor ultrassonico HC-SR04.
 *
 * Etapas:
 *   1. Gera o pulso TRIG.
 *   2. Aguarda a subida do sinal ECHO.
 *   3. Mede a duracao do pulso ECHO.
 *   4. Calcula a distancia em milimetros.
 *   5. Verifica a validade da medicao.
 *
 * Parametro:
 *   distance_mm - Ponteiro para armazenar a distancia.
 *
 * Retorno:
 *   HC_SR04_OK           - Medicao realizada.
 *   HC_SR04_TIMEOUT      - Tempo de espera excedido.
 *   HC_SR04_OUT_OF_RANGE - Distancia fora da faixa.
 *   HC_SR04_INVALID_ARG  - Ponteiro invalido.
 *
 * A distancia somente e atualizada quando
 * a medicao e valida.
 *
 * A funcao e bloqueante, com timeout.
 * O intervalo entre disparos deve ser controlado
 * pela aplicacao.
 */

int hc_sr04_measure(uint32_t *distance_mm);

#endif /* HC_SR04_H */
