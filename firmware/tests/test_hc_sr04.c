
/*
 * test_hc_sr04.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Testes unitarios do driver do sensor HC-SR04.
 *
 * Executado no computador utilizando o GCC nativo,
 * sem a necessidade do sensor ou do microcontrolador.
 *
 * Simula:
 *   - Configuracao dos pinos digitais.
 *   - Escrita no pino TRIG.
 *   - Leitura do pino ECHO.
 *   - Temporizador TIM2.
 *   - Pulsos de resposta do sensor.
 *
 * Verifica:
 *   - Inicializacao.
 *   - Geracao do pulso TRIG.
 *   - Calculo de distancia.
 *   - Limites de medicao.
 *   - Tratamento de timeout.
 *   - Argumentos invalidos.
 *   - Estouro do contador de tempo.
 */

#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "board.h"
#include "digital_io.h"
#include "stm32_tim.h"
#include "hc_sr04.h"

/*
 * Modos de funcionamento do sensor simulado.
 */

typedef enum
{
    ECHO_NORMAL = 0,
    ECHO_SEM_RESPOSTA,
    ECHO_TRAVADO_ALTO,
    ECHO_SEM_DESCIDA,
    ECHO_ANTERIOR

} echo_mode_t;

/*
 * Variaveis utilizadas na simulacao.
 */

static uint32_t tempo_simulado;

static int estado_pinos[BOARD_PIN_COUNT];

static int modo_pinos[BOARD_PIN_COUNT];

static echo_mode_t echo_modo;

static uint32_t echo_duracao;

static uint32_t echo_atraso;

static uint32_t echo_anterior_inicio;

static uint32_t echo_anterior_duracao;

static uint32_t inicio_trigger;

static uint32_t fim_trigger;

static uint32_t duracao_trigger;

static uint32_t quantidade_triggers;

static uint32_t inicio_nivel_baixo;

static uint32_t duracao_nivel_baixo;

static uint32_t consultas_timer;

static bool trigger_ativo;

static bool trigger_realizado;

/*
 * Simula a configuracao dos pinos digitais.
 */

void pinMode(int pin, int mode)
{
    assert(pin >= 0);
    assert(pin < BOARD_PIN_COUNT);

    modo_pinos[pin] = mode;
}

/*
 * Simula a escrita nas saidas digitais.
 *
 * Registra os instantes de subida e descida
 * do pulso TRIG.
 */

void digitalWrite(int pin, int value)
{
    assert(pin >= 0);
    assert(pin < BOARD_PIN_COUNT);

    assert(value == HIGH || value == LOW);

    if (pin == HC_TRIG)
    {
        if (value == HIGH &&
            estado_pinos[pin] == LOW)
        {
            inicio_trigger = tempo_simulado;

            duracao_nivel_baixo =
                tempo_simulado - inicio_nivel_baixo;

            trigger_ativo = true;
        }

        if (value == LOW)
        {
            if (trigger_ativo)
            {
                fim_trigger = tempo_simulado;

                duracao_trigger =
                    fim_trigger - inicio_trigger;

                quantidade_triggers++;

                trigger_ativo = false;

                trigger_realizado = true;
            }

            inicio_nivel_baixo = tempo_simulado;
        }
    }

    estado_pinos[pin] = value;
}

/*
 * Simula a leitura das entradas digitais.
 *
 * O ECHO depende do modo de simulacao
 * e do tempo decorrido desde o disparo.
 */

int digitalRead(int pin)
{
    uint32_t decorrido;

    assert(pin >= 0);
    assert(pin < BOARD_PIN_COUNT);

    if (pin != HC_ECHO)
    {
        return estado_pinos[pin];
    }

    /*
     * Falha: ECHO permanece em nivel alto
     * mesmo antes do disparo.
     */

    if (echo_modo == ECHO_TRAVADO_ALTO)
    {
        return HIGH;
    }

    /*
     * Simula um pulso anterior que ainda
     * nao terminou.
     */

    if (echo_modo == ECHO_ANTERIOR &&
        !trigger_realizado)
    {
        decorrido =
            tempo_simulado - echo_anterior_inicio;

        if (decorrido < echo_anterior_duracao)
        {
            return HIGH;
        }

        return LOW;
    }

    /* Nenhuma medicao foi disparada */

    if (!trigger_realizado)
    {
        return LOW;
    }

    /* Sensor nao responde ao disparo */

    if (echo_modo == ECHO_SEM_RESPOSTA)
    {
        return LOW;
    }

    decorrido = tempo_simulado - fim_trigger;

    /* Aguarda o inicio do pulso ECHO */

    if (decorrido < echo_atraso)
    {
        return LOW;
    }

    /* Falha: ECHO sobe, mas nao desce */

    if (echo_modo == ECHO_SEM_DESCIDA)
    {
        return HIGH;
    }

    /* Pulso ECHO normal */

    if ((decorrido - echo_atraso) < echo_duracao)
    {
        return HIGH;
    }

    return LOW;
}

/*
 * Simula a leitura do contador TIM2.
 *
 * Cada consulta avanca o relogio em
 * um microssegundo.
 */

uint32_t stm32_tim2_micros(void)
{
    consultas_timer++;

    /*
     * Protecao contra lacos infinitos
     * durante os testes.
     */

    if (consultas_timer > 200000U)
    {
        fprintf(stderr,
                "FALHA: Medicao nao terminou.\n");

        exit(2);
    }

    return tempo_simulado++;
}

/*
 * Simula a espera em microssegundos.
 *
 * O tempo e avancado diretamente,
 * sem realizar uma espera real.
 */

void stm32_tim2_delay_us(uint32_t us)
{
    tempo_simulado += us;
}

/*
 * Reinicializa o ambiente de testes.
 */

static void reset_test(void)
{
    int i;

    tempo_simulado = 0U;

    echo_modo = ECHO_NORMAL;

    echo_duracao = 2000U;

    echo_atraso = 100U;

    echo_anterior_inicio = 0U;

    echo_anterior_duracao = 0U;

    inicio_trigger = 0U;

    fim_trigger = 0U;

    duracao_trigger = 0U;

    quantidade_triggers = 0U;

    inicio_nivel_baixo = 0U;

    duracao_nivel_baixo = 0U;

    consultas_timer = 0U;

    trigger_ativo = false;

    trigger_realizado = false;

    for (i = 0; i < BOARD_PIN_COUNT; i++)
    {
        estado_pinos[i] = LOW;

        modo_pinos[i] = -1;
    }

    hc_sr04_init();
}

/*
 * Executa uma medicao com determinada
 * duracao simulada do pulso ECHO.
 */

static void check_distance(uint32_t pulso_us,
                           uint32_t esperado_mm)
{
    uint32_t distancia = 0U;

    int resultado;

    reset_test();

    echo_duracao = pulso_us;

    resultado = hc_sr04_measure(&distancia);

    assert(resultado == HC_SR04_OK);

    assert(distancia == esperado_mm);

    printf("ECHO: %u us | Distancia: %u mm | OK\n",
           (unsigned)pulso_us,
           (unsigned)distancia);
}

/*
 * Teste 1 - Inicializacao do sensor.
 */

static void test_init(void)
{
    reset_test();

    assert(modo_pinos[HC_TRIG] == OUTPUT);

    assert(modo_pinos[HC_ECHO] == INPUT);

    assert(estado_pinos[HC_TRIG] == LOW);

    assert(quantidade_triggers == 0U);

    printf("test_init: OK\n");
}

/*
 * Teste 2 - Geracao do pulso TRIG.
 */

static void test_trigger(void)
{
    uint32_t distancia = 0U;

    reset_test();

    assert(hc_sr04_measure(&distancia) ==
           HC_SR04_OK);

    assert(quantidade_triggers == 1U);

    assert(duracao_nivel_baixo ==
           HC_SR04_TRIGGER_LOW_US);

    assert(duracao_trigger ==
           HC_SR04_TRIGGER_HIGH_US);

    assert(estado_pinos[HC_TRIG] == LOW);

    printf("test_trigger: OK\n");
}

/*
 * Teste 3 - Calculo de distancias.
 */

static void test_distances(void)
{
    check_distance(1000U, 172U);

    check_distance(2000U, 343U);

    check_distance(5000U, 858U);

    check_distance(10000U, 1715U);

    printf("test_distances: OK\n");
}

/*
 * Teste 4 - Limite inferior de distancia.
 */

static void test_min_distance(void)
{
    check_distance(117U, 20U);

    printf("test_min_distance: OK\n");
}

/*
 * Teste 5 - Limite superior de distancia.
 */

static void test_max_distance(void)
{
    check_distance(23324U, 4000U);

    printf("test_max_distance: OK\n");
}

/*
 * Teste 6 - Distancia abaixo da faixa.
 */

static void test_below_range(void)
{
    uint32_t distancia = 1234U;

    reset_test();

    echo_duracao = 100U;

    assert(hc_sr04_measure(&distancia) ==
           HC_SR04_OUT_OF_RANGE);

    /* O valor de saida deve ser preservado */

    assert(distancia == 1234U);

    printf("test_below_range: OK\n");
}

/*
 * Teste 7 - Distancia acima da faixa.
 */

static void test_above_range(void)
{
    uint32_t distancia = 1234U;

    reset_test();

    echo_duracao = 25000U;

    assert(hc_sr04_measure(&distancia) ==
           HC_SR04_OUT_OF_RANGE);

    assert(distancia == 1234U);

    printf("test_above_range: OK\n");
}

/*
 * Teste 8 - Timeout antes do disparo.
 *
 * ECHO permanece em nivel alto.
 */

static void test_initial_timeout(void)
{
    uint32_t distancia = 1234U;

    reset_test();

    echo_modo = ECHO_TRAVADO_ALTO;

    assert(hc_sr04_measure(&distancia) ==
           HC_SR04_TIMEOUT);

    assert(distancia == 1234U);

    /* Nenhum disparo deve ser realizado */

    assert(quantidade_triggers == 0U);

    assert(tempo_simulado >=
           HC_SR04_TIMEOUT_US);

    printf("test_initial_timeout: OK\n");
}

/*
 * Teste 9 - Timeout na subida do ECHO.
 *
 * O sensor recebe TRIG, mas nao responde.
 */

static void test_rising_timeout(void)
{
    uint32_t distancia = 1234U;

    reset_test();

    echo_modo = ECHO_SEM_RESPOSTA;

    assert(hc_sr04_measure(&distancia) ==
           HC_SR04_TIMEOUT);

    assert(distancia == 1234U);

    assert(quantidade_triggers == 1U);

    assert(tempo_simulado >=
           HC_SR04_TIMEOUT_US);

    printf("test_rising_timeout: OK\n");
}

/*
 * Teste 10 - Timeout na descida do ECHO.
 *
 * O sensor responde, mas permanece
 * em nivel alto.
 */

static void test_falling_timeout(void)
{
    uint32_t distancia = 1234U;

    reset_test();

    echo_modo = ECHO_SEM_DESCIDA;

    assert(hc_sr04_measure(&distancia) ==
           HC_SR04_TIMEOUT);

    assert(distancia == 1234U);

    assert(quantidade_triggers == 1U);

    assert(tempo_simulado >=
           HC_SR04_TIMEOUT_US);

    printf("test_falling_timeout: OK\n");
}

/*
 * Teste 11 - Ponteiro invalido.
 */

static void test_invalid_argument(void)
{
    reset_test();

    assert(hc_sr04_measure(NULL) ==
           HC_SR04_INVALID_ARG);

    /* Nao deve acessar o sensor */

    assert(quantidade_triggers == 0U);

    assert(consultas_timer == 0U);

    printf("test_invalid_argument: OK\n");
}

/*
 * Teste 12 - Estouro do contador TIM2
 * durante a medicao do pulso ECHO.
 */

static void test_overflow(void)
{
    uint32_t distancia = 0U;

    reset_test();

    /*
     * Inicia 256 microssegundos antes
     * do estouro do contador.
     */

    tempo_simulado = 0xffffff00U;

    echo_duracao = 2000U;

    assert(hc_sr04_measure(&distancia) ==
           HC_SR04_OK);

    assert(distancia == 343U);

    /* Confirma que o contador deu a volta */

    assert(tempo_simulado < 10000U);

    printf("test_overflow: OK\n");
}

/*
 * Teste 13 - Estouro do contador
 * durante um timeout.
 */

static void test_timeout_overflow(void)
{
    uint32_t distancia = 1234U;

    reset_test();

    tempo_simulado = 0xfffffff0U;

    echo_modo = ECHO_SEM_RESPOSTA;

    assert(hc_sr04_measure(&distancia) ==
           HC_SR04_TIMEOUT);

    assert(distancia == 1234U);

    assert(quantidade_triggers == 1U);

    assert(tempo_simulado < 100000U);

    printf("test_timeout_overflow: OK\n");
}

/*
 * Teste 14 - Pulso ECHO anterior.
 *
 * O driver deve aguardar o termino
 * do pulso anterior antes de gerar TRIG.
 */

static void test_previous_echo(void)
{
    uint32_t distancia = 0U;

    reset_test();

    echo_modo = ECHO_ANTERIOR;

    echo_anterior_inicio = tempo_simulado;

    echo_anterior_duracao = 500U;

    echo_duracao = 2000U;

    assert(hc_sr04_measure(&distancia) ==
           HC_SR04_OK);

    assert(distancia == 343U);

    assert(inicio_trigger >= 502U);

    assert(quantidade_triggers == 1U);

    printf("test_previous_echo: OK\n");
}

/*
 * Funcao principal dos testes.
 */

int main(void)
{
    printf("\n");
    printf("================================\n");
    printf("TESTES UNITARIOS - HC-SR04\n");
    printf("================================\n");

    test_init();

    test_trigger();

    test_distances();

    test_min_distance();

    test_max_distance();

    test_below_range();

    test_above_range();

    test_initial_timeout();

    test_rising_timeout();

    test_falling_timeout();

    test_invalid_argument();

    test_overflow();

    test_timeout_overflow();

    test_previous_echo();

    printf("================================\n");
    printf("test_hc_sr04: OK\n");
    printf("14 grupos de testes aprovados.\n");
    printf("================================\n");

    return 0;
}
