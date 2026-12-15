
/*
 * stm32_usart.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Driver de comunicacao serial USART1 do STM32F411.
 * Implementado diretamente por registradores.
 *
 * PA9  - USART1 TX - AF7.
 * PA10 - USART1 RX - AF7.
 *
 * Configuracao padrao: 115200 bps, 8N1.
 *
 * Transmissao por polling.
 * Recepcao por interrupcao com buffer circular.
 */

#include "armv7m.h"
#include "armv7m_nvic.h"
#include "stm32_gpio.h"
#include "stm32_rcc.h"
#include "stm32f411_usart.h"
#include "stm32_usart.h"

/*
 * Variaveis privadas do buffer circular.
 *
 * volatile informa ao compilador que os valores
 * podem ser alterados pela rotina de interrupcao.
 */

/* Vetor que armazena os caracteres recebidos */

static volatile uint8_t rx_buffer[USART1_RX_BUFFER_SIZE];

/* Indice da proxima posicao de escrita */

static volatile uint32_t rx_head = 0U;

/* Indice da proxima posicao de leitura */

static volatile uint32_t rx_tail = 0U;

/* Indica erro de recepcao ou perda de dados */

static volatile bool rx_error = false;

/*
 * Calcula a proxima posicao do buffer circular.
 *
 * Quando o indice chega ao final do vetor,
 * retorna automaticamente para a posicao zero.
 */

static uint32_t rx_next_index(uint32_t indice)
{
    return (indice + 1U) % USART1_RX_BUFFER_SIZE;
}

/*
 * Inicializa o periferico USART1.
 *
 * Configura o clock, os pinos, o baud rate,
 * o buffer circular e as interrupcoes.
 */

int stm32_usart1_init(uint32_t clock_hz,
                     uint32_t baudrate)
{
    uint32_t brr;

    /* Verifica se os parametros sao validos */

    if (clock_hz == 0U || baudrate == 0U)
    {
        return -1;
    }

    /*
     * Calcula o BRR com sobreamostragem por 16.
     * Arredonda para o inteiro mais proximo.
     */

    brr = clock_hz / baudrate;

    if ((clock_hz % baudrate) >=
        (baudrate / 2U + baudrate % 2U))
    {
        brr++;
    }

    /* Verifica os limites do registrador BRR */

    if (brr < 16U || brr > 0xFFFFU)
    {
        return -1;
    }

    /*
     * Desabilita a interrupcao durante
     * a configuracao do periferico.
     */

    if (nvic_disable_irq(USART1_IRQ_NUMBER) != 0)
    {
        return -1;
    }

    /* Habilita o clock do USART1 no APB2 */

    stm32_rcc_enable_usart1();

    /* Desabilita o USART durante a configuracao */

    putreg32(0U, STM32_USART1_CR1);

    /*
     * Configura PA9 como USART1 TX.
     * Funcao alternativa AF7 e saida push-pull.
     */

    if (stm32_gpio_config(GPIO_PORTA |
                          GPIO_PIN9 |
                          GPIO_ALT |
                          GPIO_AF7 |
                          GPIO_PUSHPULL |
                          GPIO_SPEED_MEDIUM |
                          GPIO_PULLUP) != 0)
    {
        return -1;
    }

    /*
     * Configura PA10 como USART1 RX.
     *
     * O pull-up mantem a linha em nivel alto
     * quando nao houver transmissor conectado.
     */

    if (stm32_gpio_config(GPIO_PORTA |
                          GPIO_PIN10 |
                          GPIO_ALT |
                          GPIO_AF7 |
                          GPIO_PULLUP |
                          GPIO_SPEED_MEDIUM) != 0)
    {
        return -1;
    }

    /* Configura um stop bit */

    putreg32(USART_CR2_STOP_1, STM32_USART1_CR2);

    /*
     * Habilita interrupcoes de erro.
     *
     * DMA e controle de fluxo por hardware
     * permanecem desabilitados.
     */

    putreg32(USART_CR3_EIE, STM32_USART1_CR3);

    /* Configura a velocidade da comunicacao */

    putreg32(brr, STM32_USART1_BRR);

    /*
     * Inicializa o buffer circular.
     *
     * head == tail indica que o buffer esta vazio.
     */

    rx_head = 0U;
    rx_tail = 0U;
    rx_error = false;

    /*
     * Limpa eventuais indicadores de recepcao
     * e dados residuais do periferico.
     */

    (void)getreg32(STM32_USART1_SR);
    (void)getreg32(STM32_USART1_DR);

    /* Limpa solicitacoes pendentes no NVIC */

    if (nvic_clear_pending(USART1_IRQ_NUMBER) != 0)
    {
        return -1;
    }

    /*
     * Configura o registrador CR1:
     *
     * M      = 0: 8 bits de dados.
     * PCE    = 0: sem paridade.
     * OVER8  = 0: sobreamostragem por 16.
     * TE     = 1: transmissao habilitada.
     * RE     = 1: recepcao habilitada.
     * RXNEIE = 1: interrupcao de recepcao.
     * UE     = 1: USART habilitado.
     */

    putreg32(USART_CR1_TE |
             USART_CR1_RE |
             USART_CR1_RXNEIE |
             USART_CR1_UE,
             STM32_USART1_CR1);

    /*
     * Habilita a IRQ 37 no NVIC.
     *
     * A partir deste momento, os caracteres
     * recebidos serao tratados pela interrupcao.
     */

    if (nvic_enable_irq(USART1_IRQ_NUMBER) != 0)
    {
        putreg32(0U, STM32_USART1_CR1);

        return -1;
    }

    return 0;
}

/*
 * Transmite um byte pela USART1.
 *
 * A transmissao continua utilizando polling.
 */

void stm32_usart1_write(uint8_t data)
{
    /* Aguarda o registrador de transmissao */

    while ((getreg32(STM32_USART1_SR) &
            USART_SR_TXE) == 0U)
    {
        /* Espera ativa */
    }

    /* Escreve o byte no registrador de dados */

    putreg32((uint32_t)data, STM32_USART1_DR);
}

/*
 * Transmite uma string completa pela USART1.
 */

void stm32_usart1_write_string(const char *str)
{
    /* Verifica se o ponteiro e valido */

    if (str == 0)
    {
        return;
    }

    /*
     * Transmite os caracteres individualmente
     * ate encontrar o terminador da string.
     */

    while (*str != '\0')
    {
        stm32_usart1_write((uint8_t)*str);

        str++;
    }
}

/*
 * Verifica se existe um byte armazenado
 * no buffer circular de recepcao.
 *
 * Esta funcao nao bloqueia a execucao.
 */

bool stm32_usart1_available(void)
{
    return !rx_error && (rx_head != rx_tail);
}

/*
 * Retira um byte do buffer circular.
 *
 * Retorno:
 *    1 - Byte lido com sucesso.
 *    0 - Nenhum byte disponivel.
 *   -1 - Erro de recepcao, perda de dados
 *        ou ponteiro invalido.
 */

int stm32_usart1_read(uint8_t *data)
{
    int resultado;

    /* Verifica se o ponteiro e valido */

    if (data == 0)
    {
        return -1;
    }

    /*
     * Desabilita temporariamente a IRQ do USART1.
     *
     * Protege o acesso as variaveis compartilhadas
     * entre a aplicacao e a rotina de interrupcao.
     */

    nvic_disable_irq(USART1_IRQ_NUMBER);

    /*
     * Verifica se ocorreu algum erro de recepcao
     * ou perda de dados por buffer cheio.
     */

    if (rx_error)
    {
        /* Descarta os dados armazenados */

        rx_tail = rx_head;

        /* Limpa o indicador de erro */

        rx_error = false;

        resultado = -1;
    }
    else if (rx_head == rx_tail)
    {
        /* Buffer vazio */

        resultado = 0;
    }
    else
    {
        /* Retira o caractere do buffer */

        *data = rx_buffer[rx_tail];

        /* Avanca o indice de leitura */

        rx_tail = rx_next_index(rx_tail);

        resultado = 1;
    }

    /* Habilita novamente a interrupcao */

    nvic_enable_irq(USART1_IRQ_NUMBER);

    return resultado;
}

/*
 * Rotina de atendimento da interrupcao USART1.
 *
 * Vinculada ao indice 53 da tabela de vetores
 * definida no arquivo startup.c.
 *
 * Executada automaticamente pelo processador
 * quando o USART1 recebe dados ou detecta erros.
 */

void usart1_handler(void)
{
    uint32_t status;
    uint32_t dado;
    uint32_t proximo_head;

    /* Le o registrador de status */

    status = getreg32(STM32_USART1_SR);

    /*
     * Verifica erros de recepcao.
     *
     * PE  - Erro de paridade.
     * FE  - Erro de enquadramento.
     * NE  - Erro de ruido.
     * ORE - Sobrecarga na recepcao.
     */

    if ((status & USART_SR_ERROR_MASK) != 0U)
    {
        /*
         * A leitura de SR seguida da leitura de DR
         * limpa os indicadores de erro.
         */

        (void)getreg32(STM32_USART1_DR);

        rx_error = true;

        return;
    }

    /* Verifica se existe um novo byte recebido */

    if ((status & USART_SR_RXNE) == 0U)
    {
        return;
    }

    /* Retira o dado do registrador de recepcao */

    dado = getreg32(STM32_USART1_DR);

    /*
     * Enquanto existir um erro pendente,
     * descarta novos caracteres.
     */

    if (rx_error)
    {
        return;
    }

    /* Calcula a proxima posicao de escrita */

    proximo_head = rx_next_index(rx_head);

    /*
     * Verifica se o buffer esta cheio.
     *
     * Se a proxima posicao de escrita coincidir
     * com a posicao de leitura, nao existe espaco.
     */

    if (proximo_head == rx_tail)
    {
        rx_error = true;

        return;
    }

    /* Armazena o caractere recebido */

    rx_buffer[rx_head] =
        (uint8_t)(dado & USART_DR_DATA_MASK);

    /* Atualiza o indice de escrita */

    rx_head = proximo_head;
}
