
/*
 * hc_sr04.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Driver do sensor ultrassonico HC-SR04.
 *
 * PB0 - TRIG: disparo da medicao.
 * PB1 - ECHO: retorno do pulso.
 *
 * Utiliza o TIM2 para medir intervalos de tempo
 * com resolucao de 1 microssegundo.
 */

#include "board.h"
#include "digital_io.h"
#include "stm32_tim.h"
#include "hc_sr04.h"

/*
 * Inicializa os pinos utilizados pelo sensor.
 */

void hc_sr04_init(void)
{
    /* Configura TRIG como saida digital */

    pinMode(HC_TRIG, OUTPUT);

    /* Configura ECHO como entrada digital */

    pinMode(HC_ECHO, INPUT);

    /* Mantem o TRIG inicialmente em nivel baixo */

    digitalWrite(HC_TRIG, LOW);
}

/*
 * Realiza uma medicao de distancia.
 *
 * A distancia e calculada em milimetros.
 * O timeout evita esperas infinitas caso
 * o sensor nao responda corretamente.
 */

int hc_sr04_measure(uint32_t *distance_mm)
{
    uint32_t inicio_espera;
    uint32_t inicio_echo;
    uint32_t fim_echo;
    uint32_t duracao_us;
    uint32_t distancia;

    /* Verifica se o ponteiro recebido e valido */

    if (distance_mm == 0)
    {
        return HC_SR04_INVALID_ARG;
    }

    /*
     * Verifica se o ECHO ainda esta em nivel alto.
     *
     * Evita iniciar uma nova medicao enquanto
     * existir um pulso anterior ou uma falha.
     */

    inicio_espera = stm32_tim2_micros();

    while (digitalRead(HC_ECHO) == HIGH)
    {
        if ((uint32_t)(stm32_tim2_micros() -
                       inicio_espera) >= HC_SR04_TIMEOUT_US)
        {
            return HC_SR04_TIMEOUT;
        }
    }

    /*
     * ETAPA 1 - Geracao do pulso TRIG.
     */

    digitalWrite(HC_TRIG, LOW);

    stm32_tim2_delay_us(HC_SR04_TRIGGER_LOW_US);

    digitalWrite(HC_TRIG, HIGH);

    stm32_tim2_delay_us(HC_SR04_TRIGGER_HIGH_US);

    digitalWrite(HC_TRIG, LOW);

    /*
     * ETAPA 2 - Aguarda a subida do sinal ECHO.
     *
     * O sensor coloca o ECHO em nivel alto
     * para iniciar a indicacao do tempo medido.
     */

    inicio_espera = stm32_tim2_micros();

    while (digitalRead(HC_ECHO) == LOW)
    {
        /* Verifica se o tempo de espera foi excedido */

        if ((uint32_t)(stm32_tim2_micros() -
                       inicio_espera) >= HC_SR04_TIMEOUT_US)
        {
            return HC_SR04_TIMEOUT;
        }
    }

    /*
     * ETAPA 3 - Registra o inicio do pulso ECHO.
     */

    inicio_echo = stm32_tim2_micros();

    /*
     * ETAPA 4 - Aguarda a descida do sinal ECHO.
     *
     * Enquanto ECHO estiver em nivel alto,
     * o pulso ainda nao terminou.
     */

    while (digitalRead(HC_ECHO) == HIGH)
    {
        /* Protecao contra pulso excessivamente longo */

        if ((uint32_t)(stm32_tim2_micros() -
                       inicio_echo) >= HC_SR04_TIMEOUT_US)
        {
            return HC_SR04_TIMEOUT;
        }
    }

    /* Registra o instante final do pulso */

    fim_echo = stm32_tim2_micros();

    /*
     * ETAPA 5 - Calcula a duracao do pulso.
     *
     * A subtracao sem sinal permite tratar
     * o transbordamento do contador TIM2.
     */

    duracao_us = fim_echo - inicio_echo;

    /*
     * ETAPA 6 - Calcula a distancia em milimetros.
     *
     * Velocidade nominal do som: 343 m/s.
     *
     * distancia_mm = duracao_us * 343 / 2000.
     *
     * O valor 1000 permite arredondar o resultado
     * para o milimetro mais proximo.
     */

    distancia = (duracao_us * 343U + 1000U) / 2000U;

    /*
     * ETAPA 7 - Verifica os limites nominais
     * de funcionamento do sensor.
     */

    if (distancia < HC_SR04_MIN_DISTANCE_MM ||
        distancia > HC_SR04_MAX_DISTANCE_MM)
    {
        return HC_SR04_OUT_OF_RANGE;
    }

    /*
     * ETAPA 8 - Armazena a distancia medida.
     *
     * O valor de saida somente sera atualizado
     * quando a medicao for considerada valida.
     */

    *distance_mm = distancia;

    return HC_SR04_OK;
}
