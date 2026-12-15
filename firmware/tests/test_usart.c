
/*
 * test_usart.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Testes unitarios do driver USART1.
 *
 * Executado no computador utilizando o GCC nativo,
 * sem a necessidade do microcontrolador.
 *
 * Simula:
 *   - Registradores do USART1.
 *   - Controlador de interrupcoes NVIC.
 *   - Configuracao dos GPIOs.
 *   - Habilitacao do clock do periferico.
 *   - Recepcao e transmissao de caracteres.
 *
 * Verifica:
 *   - Inicializacao.
 *   - Configuracao do baud rate.
 *   - Buffer circular.
 *   - Recepcao e transmissao.
 *   - Tratamento de erros.
 *   - Recuperacao apos perda de dados.
 */

#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "armv7m.h"
#include "armv7m_nvic.h"
#include "stm32_gpio.h"
#include "stm32_rcc.h"
#include "stm32f411_usart.h"
#include "stm32_usart.h"

/*
 * Constantes utilizadas nos testes.
 */

#define TEST_CLOCK_HZ       16000000U
#define TEST_TX_BUFFER_SIZE 512U
#define TEST_RX_CAPACITY    (USART1_RX_BUFFER_SIZE - 1U)

/*
 * Registradores simulados do USART1.
 */

static uint32_t reg_sr;
static uint32_t reg_dr;
static uint32_t reg_brr;
static uint32_t reg_cr1;
static uint32_t reg_cr2;
static uint32_t reg_cr3;

/*
 * Variaveis de controle da simulacao.
 */

static bool clock_habilitado;
static bool irq_habilitada;
static bool sr_lido;

static uint32_t irq_pendente_limpa;

static uint32_t quantidade_gpio;

static uint32_t gpio_configurados[2];

static uint32_t quantidade_leituras_sr;

static uint32_t quantidade_leituras_dr;

/*
 * Buffer utilizado para registrar os
 * caracteres transmitidos pelo driver.
 */

static uint8_t tx_buffer[TEST_TX_BUFFER_SIZE];

static uint32_t tx_quantidade;

/*
 * Simula a leitura dos registradores.
 */

uint32_t mock_getreg32(uintptr_t addr)
{
    uint32_t dado;

    assert(clock_habilitado);

    switch (addr)
    {
        case STM32_USART1_SR:

            quantidade_leituras_sr++;

            /*
             * Protecao contra espera infinita
             * durante a transmissao.
             */

            if (quantidade_leituras_sr > 1000000U)
            {
                fprintf(stderr,
                        "FALHA: Espera infinita na USART.\n");

                exit(2);
            }

            sr_lido = true;

            return reg_sr;

        case STM32_USART1_DR:

            quantidade_leituras_dr++;

            dado = reg_dr;

            /* A leitura de DR limpa RXNE */

            reg_sr &= ~USART_SR_RXNE;

            /*
             * A leitura de SR seguida de DR
             * limpa os indicadores de erro.
             */

            if (sr_lido)
            {
                reg_sr &= ~USART_SR_ERROR_MASK;
            }

            sr_lido = false;

            return dado;

        case STM32_USART1_BRR:

            return reg_brr;

        case STM32_USART1_CR1:

            return reg_cr1;

        case STM32_USART1_CR2:

            return reg_cr2;

        case STM32_USART1_CR3:

            return reg_cr3;

        default:

            fprintf(stderr,
                    "FALHA: Registrador desconhecido.\n");

            exit(2);
    }
}

/*
 * Simula a escrita nos registradores.
 */

void mock_putreg32(uint32_t value, uintptr_t addr)
{
    assert(clock_habilitado);

    switch (addr)
    {
        case STM32_USART1_DR:

            assert((reg_cr1 & USART_CR1_UE) != 0U);
            assert((reg_cr1 & USART_CR1_TE) != 0U);

            assert((reg_sr & USART_SR_TXE) != 0U);

            assert(tx_quantidade < TEST_TX_BUFFER_SIZE);

            /*
             * Registra o caractere transmitido.
             *
             * Nesta simulacao, o transmissor
             * permanece sempre disponivel.
             */

            tx_buffer[tx_quantidade] =
                (uint8_t)(value & USART_DR_DATA_MASK);

            tx_quantidade++;

            break;

        case STM32_USART1_BRR:

            reg_brr = value;

            break;

        case STM32_USART1_CR1:

            reg_cr1 = value;

            break;

        case STM32_USART1_CR2:

            reg_cr2 = value;

            break;

        case STM32_USART1_CR3:

            reg_cr3 = value;

            break;

        default:

            fprintf(stderr,
                    "FALHA: Escrita em registrador desconhecido.\n");

            exit(2);
    }
}

/*
 * Simula a habilitacao do clock do USART1.
 */

void stm32_rcc_enable_usart1(void)
{
    clock_habilitado = true;
}

/*
 * Simula a configuracao dos GPIOs.
 */

int stm32_gpio_config(uint32_t pinset)
{
    assert(clock_habilitado);

    assert(quantidade_gpio < 2U);

    gpio_configurados[quantidade_gpio] = pinset;

    quantidade_gpio++;

    return 0;
}

/*
 * Simula a habilitacao da interrupcao USART1.
 */

int nvic_enable_irq(uint32_t irq)
{
    assert(irq == USART1_IRQ_NUMBER);

    irq_habilitada = true;

    return 0;
}

/*
 * Simula a desabilitacao da interrupcao USART1.
 */

int nvic_disable_irq(uint32_t irq)
{
    assert(irq == USART1_IRQ_NUMBER);

    irq_habilitada = false;

    return 0;
}

/*
 * Simula a limpeza de uma interrupcao pendente.
 */

int nvic_clear_pending(uint32_t irq)
{
    assert(irq == USART1_IRQ_NUMBER);

    irq_pendente_limpa++;

    return 0;
}

/*
 * Reinicializa os registradores simulados.
 */

static void reset_mock(void)
{
    /*
     * O transmissor inicia disponivel.
     */

    reg_sr = USART_SR_TXE | USART_SR_TC;

    reg_dr = 0U;
    reg_brr = 0U;
    reg_cr1 = 0U;
    reg_cr2 = 0U;
    reg_cr3 = 0U;

    clock_habilitado = false;

    irq_habilitada = false;

    sr_lido = false;

    irq_pendente_limpa = 0U;

    quantidade_gpio = 0U;

    gpio_configurados[0] = 0U;
    gpio_configurados[1] = 0U;

    quantidade_leituras_sr = 0U;
    quantidade_leituras_dr = 0U;

    tx_quantidade = 0U;

    memset(tx_buffer, 0, sizeof(tx_buffer));
}

/*
 * Inicializa o driver para um novo teste.
 */

static void reset_test(void)
{
    reset_mock();

    assert(stm32_usart1_init(
               TEST_CLOCK_HZ,
               USART1_DEFAULT_BAUDRATE) == 0);
}

/*
 * Simula a chegada de um byte.
 *
 * A chamada direta do handler ocorre somente
 * no ambiente de testes.
 */

static void receive_byte(uint8_t data)
{
    assert(clock_habilitado);

    assert(irq_habilitada);

    assert((reg_cr1 & USART_CR1_UE) != 0U);
    assert((reg_cr1 & USART_CR1_RE) != 0U);
    assert((reg_cr1 & USART_CR1_RXNEIE) != 0U);

    reg_dr = data;

    reg_sr |= USART_SR_RXNE;

    usart1_handler();

    assert((reg_sr & USART_SR_RXNE) == 0U);
}

/*
 * Simula um erro de recepcao.
 */

static void receive_error(uint32_t erro)
{
    assert(irq_habilitada);

    assert((erro & USART_SR_ERROR_MASK) != 0U);

    reg_dr = 0xAAU;

    reg_sr |= USART_SR_RXNE | erro;

    usart1_handler();

    /*
     * Verifica se o driver realizou a
     * sequencia de limpeza dos indicadores.
     */

    assert((reg_sr & USART_SR_ERROR_MASK) == 0U);

    assert((reg_sr & USART_SR_RXNE) == 0U);
}

/*
 * Verifica a leitura de um caractere.
 */

static void check_byte(uint8_t esperado)
{
    uint8_t recebido = 0U;

    assert(stm32_usart1_read(&recebido) == 1);

    assert(recebido == esperado);

    assert(irq_habilitada);
}

/*
 * Teste 1 - Inicializacao da USART1.
 */

static void test_init(void)
{
    reset_test();

    assert(clock_habilitado);

    assert(irq_habilitada);

    assert(irq_pendente_limpa == 1U);

    assert(quantidade_gpio == 2U);

    /* Configuracao de PA9 - TX */

    assert(gpio_configurados[0] ==
           (GPIO_PORTA |
            GPIO_PIN9 |
            GPIO_ALT |
            GPIO_AF7 |
            GPIO_PUSHPULL |
            GPIO_SPEED_MEDIUM |
            GPIO_PULLUP));

    /* Configuracao de PA10 - RX */

    assert(gpio_configurados[1] ==
           (GPIO_PORTA |
            GPIO_PIN10 |
            GPIO_ALT |
            GPIO_AF7 |
            GPIO_PULLUP |
            GPIO_SPEED_MEDIUM));

    /*
     * 16 MHz / 115200 = 138,888...
     * BRR arredondado = 139.
     */

    assert(reg_brr == 139U);

    assert(reg_cr1 ==
           (USART_CR1_TE |
            USART_CR1_RE |
            USART_CR1_RXNEIE |
            USART_CR1_UE));

    assert(reg_cr2 == USART_CR2_STOP_1);

    assert(reg_cr3 == USART_CR3_EIE);

    assert(!stm32_usart1_available());

    printf("test_init: OK\n");
}

/*
 * Teste 2 - Parametros invalidos.
 */

static void test_invalid_init(void)
{
    reset_mock();

    assert(stm32_usart1_init(0U, 115200U) == -1);

    assert(stm32_usart1_init(16000000U, 0U) == -1);

    /* BRR inferior ao minimo permitido */

    assert(stm32_usart1_init(
               16000000U, 2000000U) == -1);

    /* BRR superior ao limite de 16 bits */

    assert(stm32_usart1_init(
               16000000U, 1U) == -1);

    assert(!clock_habilitado);

    printf("test_invalid_init: OK\n");
}

/*
 * Teste 3 - Configuracao do baud rate.
 */

static void test_baudrate(void)
{
    reset_mock();

    assert(stm32_usart1_init(
               16000000U, 9600U) == 0);

    assert(reg_brr == 1667U);

    reset_mock();

    assert(stm32_usart1_init(
               16000000U, 57600U) == 0);

    assert(reg_brr == 278U);

    reset_mock();

    assert(stm32_usart1_init(
               16000000U, 1000000U) == 0);

    assert(reg_brr == 16U);

    printf("test_baudrate: OK\n");
}

/*
 * Teste 4 - Buffer vazio.
 */

static void test_empty_buffer(void)
{
    uint8_t dado = 0xAAU;

    reset_test();

    assert(!stm32_usart1_available());

    assert(stm32_usart1_read(&dado) == 0);

    /* O dado deve permanecer inalterado */

    assert(dado == 0xAAU);

    assert(irq_habilitada);

    printf("test_empty_buffer: OK\n");
}

/*
 * Teste 5 - Recepcao de um byte.
 */

static void test_single_receive(void)
{
    reset_test();

    receive_byte('A');

    assert(stm32_usart1_available());

    check_byte('A');

    assert(!stm32_usart1_available());

    printf("test_single_receive: OK\n");
}

/*
 * Teste 6 - Ordem dos caracteres.
 *
 * FIFO: First In, First Out.
 */

static void test_fifo(void)
{
    const char *mensagem = "STATUS\r\n";

    uint32_t i;

    reset_test();

    for (i = 0U; mensagem[i] != '\0'; i++)
    {
        receive_byte((uint8_t)mensagem[i]);
    }

    for (i = 0U; mensagem[i] != '\0'; i++)
    {
        check_byte((uint8_t)mensagem[i]);
    }

    assert(!stm32_usart1_available());

    printf("test_fifo: OK\n");
}

/*
 * Teste 7 - Capacidade maxima do buffer.
 */

static void test_full_buffer(void)
{
    uint32_t i;

    reset_test();

    /* Preenche as 127 posicoes uteis */

    for (i = 0U; i < TEST_RX_CAPACITY; i++)
    {
        receive_byte((uint8_t)i);
    }

    assert(stm32_usart1_available());

    /* Verifica todos os bytes armazenados */

    for (i = 0U; i < TEST_RX_CAPACITY; i++)
    {
        check_byte((uint8_t)i);
    }

    assert(!stm32_usart1_available());

    printf("test_full_buffer: OK\n");
}

/*
 * Teste 8 - Transbordamento do buffer.
 */

static void test_buffer_overflow(void)
{
    uint32_t i;

    uint8_t dado = 0xAAU;

    reset_test();

    /* Preenche completamente o buffer */

    for (i = 0U; i < TEST_RX_CAPACITY; i++)
    {
        receive_byte((uint8_t)i);
    }

    /* Envia um byte alem da capacidade */

    receive_byte(0xFFU);

    /* O driver deve indicar perda de dados */

    assert(!stm32_usart1_available());

    assert(stm32_usart1_read(&dado) == -1);

    assert(dado == 0xAAU);

    /*
     * Todos os dados pendentes devem
     * ter sido descartados.
     */

    assert(stm32_usart1_read(&dado) == 0);

    /* Verifica a recuperacao da comunicacao */

    receive_byte('R');

    check_byte('R');

    assert(!stm32_usart1_available());

    printf("test_buffer_overflow: OK\n");
}

/*
 * Teste 9 - Retorno dos indices ao inicio.
 */

static void test_wraparound(void)
{
    uint32_t i;

    reset_test();

    /*
     * Armazena 100 caracteres.
     */

    for (i = 0U; i < 100U; i++)
    {
        receive_byte((uint8_t)i);
    }

    /*
     * Retira os primeiros 80 caracteres.
     */

    for (i = 0U; i < 80U; i++)
    {
        check_byte((uint8_t)i);
    }

    /*
     * Adiciona outros 100 caracteres.
     *
     * O indice de escrita atravessa
     * o final do vetor.
     */

    for (i = 100U; i < 200U; i++)
    {
        receive_byte((uint8_t)i);
    }

    /*
     * Verifica se a ordem foi preservada
     * mesmo apos o retorno do indice.
     */

    for (i = 80U; i < 200U; i++)
    {
        check_byte((uint8_t)i);
    }

    assert(!stm32_usart1_available());

    printf("test_wraparound: OK\n");
}

/*
 * Teste 10 - Operacao circular prolongada.
 */

static void test_multiple_cycles(void)
{
    uint32_t i;

    reset_test();

    /*
     * Faz os indices atravessarem o buffer
     * diversas vezes.
     */

    for (i = 0U; i < 1000U; i++)
    {
        receive_byte((uint8_t)i);

        check_byte((uint8_t)i);
    }

    assert(!stm32_usart1_available());

    printf("test_multiple_cycles: OK\n");
}

/*
 * Teste 11 - Indicadores de erro do USART.
 */

static void test_receive_errors(void)
{
    const uint32_t erros[] =
    {
        USART_SR_PE,
        USART_SR_FE,
        USART_SR_NE,
        USART_SR_ORE
    };

    uint32_t i;

    uint8_t dado;

    for (i = 0U;
         i < sizeof(erros) / sizeof(erros[0]);
         i++)
    {
        reset_test();

        dado = 0x55U;

        /* Armazena dados antes da falha */

        receive_byte('A');

        receive_byte('B');

        /* Simula um erro de recepcao */

        receive_error(erros[i]);

        assert(!stm32_usart1_available());

        assert(stm32_usart1_read(&dado) == -1);

        assert(dado == 0x55U);

        /* Confirma o descarte dos dados */

        assert(stm32_usart1_read(&dado) == 0);

        /* Verifica a recuperacao */

        receive_byte('C');

        check_byte('C');
    }

    printf("test_receive_errors: OK\n");
}

/*
 * Teste 12 - Descarte durante erro pendente.
 */

static void test_pending_error(void)
{
    uint8_t dado = 0U;

    reset_test();

    receive_byte('A');

    receive_error(USART_SR_ORE);

    /*
     * Estes caracteres chegaram antes
     * de a aplicacao tratar o erro.
     */

    receive_byte('B');

    receive_byte('C');

    assert(!stm32_usart1_available());

    assert(stm32_usart1_read(&dado) == -1);

    assert(stm32_usart1_read(&dado) == 0);

    /* Novos caracteres podem ser recebidos */

    receive_byte('D');

    check_byte('D');

    assert(!stm32_usart1_available());

    printf("test_pending_error: OK\n");
}

/*
 * Teste 13 - Ponteiro invalido.
 */

static void test_null_pointer(void)
{
    reset_test();

    receive_byte('X');

    assert(stm32_usart1_read(NULL) == -1);

    /*
     * O ponteiro invalido nao deve
     * consumir o caractere armazenado.
     */

    assert(stm32_usart1_available());

    check_byte('X');

    assert(irq_habilitada);

    printf("test_null_pointer: OK\n");
}

/*
 * Teste 14 - Interrupcao sem dado recebido.
 */

static void test_empty_interrupt(void)
{
    uint32_t leituras_anteriores;

    reset_test();

    leituras_anteriores =
        quantidade_leituras_dr;

    /*
     * Executa o handler sem RXNE
     * e sem indicadores de erro.
     */

    usart1_handler();

    assert(!stm32_usart1_available());

    /*
     * O registrador DR nao deve
     * ser lido desnecessariamente.
     */

    assert(quantidade_leituras_dr ==
           leituras_anteriores);

    printf("test_empty_interrupt: OK\n");
}

/*
 * Teste 15 - Transmissao de um byte.
 */

static void test_transmit_byte(void)
{
    reset_test();

    stm32_usart1_write('A');

    assert(tx_quantidade == 1U);

    assert(tx_buffer[0] == 'A');

    printf("test_transmit_byte: OK\n");
}

/*
 * Teste 16 - Transmissao de uma string.
 */

static void test_transmit_string(void)
{
    const char *mensagem = "STATUS: SAFE\r\n";

    reset_test();

    stm32_usart1_write_string(mensagem);

    assert(tx_quantidade == strlen(mensagem));

    assert(memcmp(tx_buffer,
                  mensagem,
                  tx_quantidade) == 0);

    printf("test_transmit_string: OK\n");
}

/*
 * Teste 17 - String vazia e ponteiro nulo.
 */

static void test_invalid_string(void)
{
    reset_test();

    stm32_usart1_write_string("");

    stm32_usart1_write_string(NULL);

    assert(tx_quantidade == 0U);

    printf("test_invalid_string: OK\n");
}

/*
 * Teste 18 - Reinicializacao do driver.
 */

static void test_reinitialization(void)
{
    reset_test();

    receive_byte('A');

    receive_byte('B');

    assert(stm32_usart1_available());

    /*
     * Reinicializa os registradores
     * e o driver USART1.
     */

    reset_test();

    /* O buffer deve estar vazio */

    assert(!stm32_usart1_available());

    receive_byte('C');

    check_byte('C');

    assert(!stm32_usart1_available());

    printf("test_reinitialization: OK\n");
}

/*
 * Funcao principal dos testes.
 */

int main(void)
{
    printf("\n");
    printf("================================\n");
    printf("TESTES UNITARIOS - USART1\n");
    printf("================================\n");

    test_init();

    test_invalid_init();

    test_baudrate();

    test_empty_buffer();

    test_single_receive();

    test_fifo();

    test_full_buffer();

    test_buffer_overflow();

    test_wraparound();

    test_multiple_cycles();

    test_receive_errors();

    test_pending_error();

    test_null_pointer();

    test_empty_interrupt();

    test_transmit_byte();

    test_transmit_string();

    test_invalid_string();

    test_reinitialization();

    printf("================================\n");
    printf("test_usart: OK\n");
    printf("18 grupos de testes aprovados.\n");
    printf("================================\n");

    return 0;
}
