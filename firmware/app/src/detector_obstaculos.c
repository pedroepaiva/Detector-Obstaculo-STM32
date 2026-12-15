
/*
 * detector_obstaculos.c
 *
 * Baseado na estrutura de aplicacao de Daniel P. Carvalho (UFU).
 * Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 * Adaptado para o projeto Detector de Obstaculos.
 *
 * Sistema Embarcado de Deteccao de Obstaculos
 * com Alertas Sonoros e Vibrotateis.
 *
 * Microcontrolador: STM32F411CEU6 - Black Pill.
 * Sensor: HC-SR04.
 * Comunicacao: USART1 - CP2102.
 *
 * Transmissao UART por polling.
 * Recepcao UART por interrupcao com buffer circular.
 */

/* Arquivos de cabecalho */

#include <stdint.h>
#include <stdbool.h>

#include "board.h"
#include "hal.h"
#include "buttons.h"
#include "alerts.h"
#include "hc_sr04.h"
#include "stm32_tim.h"
#include "stm32_usart.h"

/*
 * Constantes de funcionamento da aplicacao.
 */

/* Intervalo entre transmissoes de status pela UART */

#define STATUS_INTERVAL_MS 500U

/* Tamanho do buffer utilizado para receber comandos */

#define UART_COMMAND_SIZE 32U

/* Limite de bytes processados por chamada do loop */

#define UART_RX_BUDGET 128U

/*
 * Variaveis privadas da aplicacao.
 */

/* Indica se o monitoramento esta ativado */

static bool monitor_ativo = false;

/* Indica se a ultima medicao foi valida */

static bool distancia_valida = false;

/* Ultima distancia valida, em milimetros */

static uint32_t distancia_mm = 0U;

/* Referencias temporais */

static uint32_t ultima_medicao = 0U;
static uint32_t ultimo_status = 0U;

/* Buffer de recepcao dos comandos UART */

static char comando[UART_COMMAND_SIZE];

static uint32_t comando_indice = 0U;

/* Indica que o comando atual deve ser descartado */

static bool descartar_comando = false;

/*
 * Compara duas strings.
 *
 * Retorna true quando todos os caracteres
 * das duas strings sao iguais.
 *
 * Evita a dependencia da funcao strcmp().
 */

static bool strings_equal(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0')
    {
        if (*a != *b)
        {
            return false;
        }

        a++;
        b++;
    }

    return *a == *b;
}

/*
 * Transmite um numero inteiro sem sinal pela UART.
 *
 * Converte os algarismos do numero em caracteres ASCII.
 *
 * Evita a dependencia da funcao printf().
 */

static void uart_write_uint(uint32_t valor)
{
    char digitos[10];
    uint32_t quantidade = 0U;

    /*
     * Extrai os algarismos do numero,
     * comecando pelo menos significativo.
     */

    do
    {
        digitos[quantidade] =
            (char)('0' + (valor % 10U));

        quantidade++;

        valor /= 10U;

    } while (valor > 0U);

    /*
     * Transmite os algarismos na ordem correta.
     */

    while (quantidade > 0U)
    {
        quantidade--;

        stm32_usart1_write(
            (uint8_t)digitos[quantidade]);
    }
}

/*
 * Retorna uma string correspondente
 * ao estado atual do detector.
 */

static const char *state_to_string(alert_state_t estado)
{
    switch (estado)
    {
        case ALERT_STATE_OFF:
            return "OFF";

        case ALERT_STATE_SAFE:
            return "SAFE";

        case ALERT_STATE_WARNING:
            return "WARNING";

        case ALERT_STATE_DANGER:
            return "DANGER";

        case ALERT_STATE_FAULT:
            return "FAULT";

        default:
            return "UNKNOWN";
    }
}

/*
 * Retorna uma string correspondente
 * ao modo atual de alerta.
 */

static const char *mode_to_string(alert_mode_t modo)
{
    switch (modo)
    {
        case ALERT_MODE_SOUND:
            return "SOUND";

        case ALERT_MODE_VIBRATION:
            return "VIBRATION";

        case ALERT_MODE_BOTH:
            return "BOTH";

        default:
            return "UNKNOWN";
    }
}

/*
 * Transmite o estado atual do sistema pela UART.
 *
 * A distancia e apresentada em centimetros
 * com uma casa decimal.
 */

static void send_status(void)
{
    stm32_usart1_write_string("MONITOR: ");

    if (monitor_ativo)
    {
        stm32_usart1_write_string("ON");
    }
    else
    {
        stm32_usart1_write_string("OFF");
    }

    stm32_usart1_write_string(" | DIST: ");

    /*
     * Somente transmite uma distancia numerica
     * quando existe uma medicao valida.
     */

    if (!monitor_ativo)
    {
        stm32_usart1_write_string("---");
    }
    else if (!distancia_valida)
    {
        stm32_usart1_write_string("INVALID");
    }
    else
    {
        /* Parte inteira da distancia em centimetros */

        uart_write_uint(distancia_mm / 10U);

        stm32_usart1_write('.');

        /* Parte decimal da distancia */

        uart_write_uint(distancia_mm % 10U);

        stm32_usart1_write_string(" cm");
    }

    stm32_usart1_write_string(" | STATUS: ");

    stm32_usart1_write_string(
        state_to_string(alerts_get_state()));

    stm32_usart1_write_string(" | MODE: ");

    stm32_usart1_write_string(
        mode_to_string(alerts_get_mode()));

    stm32_usart1_write_string("\r\n");
}

/*
 * Ativa ou desativa o monitoramento.
 *
 * Utilizada tanto pelo botao PB7 quanto
 * pelos comandos recebidos pela UART.
 */

static void set_monitor(bool ativo)
{
    /* Evita reinicializacao desnecessaria */

    if (monitor_ativo == ativo)
    {
        return;
    }

    monitor_ativo = ativo;

    /* Invalida medicoes anteriores */

    distancia_valida = false;
    distancia_mm = 0U;

    if (monitor_ativo)
    {
        /*
         * Aguarda uma nova medicao antes de
         * indicar uma condicao de caminho livre.
         */

        alerts_set_state(ALERT_STATE_FAULT);

        /*
         * A primeira medicao ocorrera quando
         * completar o intervalo de 100 ms.
         */

        ultima_medicao = millis();

        stm32_usart1_write_string(
            "OK: Monitoramento ativado.\r\n");
    }
    else
    {
        /* Desliga imediatamente todos os alertas */

        alerts_set_state(ALERT_STATE_OFF);

        stm32_usart1_write_string(
            "OK: Monitoramento desativado.\r\n");
    }
}

/*
 * Apresenta os comandos disponiveis pela UART.
 */

static void send_help(void)
{
    stm32_usart1_write_string(
        "\r\nCOMANDOS DISPONIVEIS:\r\n");

    stm32_usart1_write_string(
        "ON        - Ativar monitoramento\r\n");

    stm32_usart1_write_string(
        "OFF       - Desativar monitoramento\r\n");

    stm32_usart1_write_string(
        "SOUND     - Alerta sonoro\r\n");

    stm32_usart1_write_string(
        "VIBRATION - Alerta vibratorio\r\n");

    stm32_usart1_write_string(
        "BOTH      - Ambos os alertas\r\n");

    stm32_usart1_write_string(
        "STATUS    - Consultar estado atual\r\n");

    stm32_usart1_write_string(
        "HELP      - Listar comandos\r\n");
}

/*
 * Interpreta um comando completo recebido pela UART.
 */

static void process_command(const char *cmd)
{
    if (strings_equal(cmd, "ON"))
    {
        set_monitor(true);
    }
    else if (strings_equal(cmd, "OFF"))
    {
        set_monitor(false);
    }
    else if (strings_equal(cmd, "SOUND"))
    {
        alerts_set_mode(ALERT_MODE_SOUND);

        stm32_usart1_write_string(
            "OK: Modo sonoro.\r\n");
    }
    else if (strings_equal(cmd, "VIBRATION"))
    {
        alerts_set_mode(ALERT_MODE_VIBRATION);

        stm32_usart1_write_string(
            "OK: Modo vibratorio.\r\n");
    }
    else if (strings_equal(cmd, "BOTH"))
    {
        alerts_set_mode(ALERT_MODE_BOTH);

        stm32_usart1_write_string(
            "OK: Ambos os alertas.\r\n");
    }
    else if (strings_equal(cmd, "STATUS"))
    {
        send_status();
    }
    else if (strings_equal(cmd, "HELP"))
    {
        send_help();
    }
    else
    {
        stm32_usart1_write_string(
            "ERRO: Comando desconhecido.\r\n");
    }
}

   /*
 * Funcao: uart_process
 *
 * Processa os caracteres armazenados no buffer
 * circular do driver USART1.
 *
 * A recepcao dos dados ocorre por interrupcao,
 * independentemente da execucao da aplicacao.
 *
 * Esta funcao retira os caracteres do buffer
 * e monta os comandos enviados pelo computador.
 *
 * Um comando termina quando recebe CR ou LF.
 *
 * Tambem realiza:
 *   - Tratamento de erros de recepcao.
 *   - Conversao de minusculas para maiusculas.
 *   - Tratamento da tecla Backspace.
 *   - Protecao contra comandos muito longos.
 */

static void uart_process(void)
{
    uint8_t recebido;
    int resultado;
    uint32_t quantidade;

    /*
     * Limita o numero de caracteres processados
     * para permitir a execucao das demais tarefas.
     */

    for (quantidade = 0U;
         quantidade < UART_RX_BUDGET;
         quantidade++)
    {
        resultado = stm32_usart1_read(&recebido);

        /* Nenhum dado disponivel */

        if (resultado == 0)
        {
            break;
        }

        /*
         * Erro de recepcao ou perda de dados.
         *
         * O driver USART1 descarta os dados pendentes
         * do buffer circular quando ocorre um erro.
         *
         * A aplicacao descarta o comando incompleto
         * ate receber um novo delimitador CR ou LF.
         */

        if (resultado < 0)
        {
            comando_indice = 0U;
            descartar_comando = true;

            stm32_usart1_write_string(
                "ERRO: Perda de dados na UART.\r\n");

            stm32_usart1_write_string(
                "Pressione ENTER e reenvie o comando.\r\n");

            break;
        }

        /*
         * CR ou LF indica o final do comando.
         */

        if (recebido == '\r' || recebido == '\n')
        {
            if (descartar_comando)
            {
                stm32_usart1_write_string(
                    "ERRO: Comando invalido. Tente novamente.\r\n");
            }
            else if (comando_indice > 0U)
            {
                /* Finaliza a string */

                comando[comando_indice] = '\0';

                /* Interpreta o comando recebido */

                process_command(comando);
            }

            /* Prepara a recepcao do proximo comando */

            comando_indice = 0U;
            descartar_comando = false;

            continue;
        }

        /*
         * Ignora caracteres de comandos
         * que ja apresentaram algum erro.
         */

        if (descartar_comando)
        {
            continue;
        }

        /*
         * Converte letras minusculas em maiusculas.
         * Permite receber "on", "ON" ou "On".
         */

        if (recebido >= 'a' && recebido <= 'z')
        {
            recebido = recebido - 'a' + 'A';
        }

        /*
         * Trata a tecla Backspace.
         */

        if (recebido == '\b' || recebido == 127U)
        {
            if (comando_indice > 0U)
            {
                comando_indice--;
            }

            continue;
        }

        /*
         * Os comandos deste projeto possuem
         * somente letras.
         */

        if (recebido < 'A' || recebido > 'Z')
        {
            descartar_comando = true;

            continue;
        }

        /*
         * Armazena o caractere recebido,
         * reservando espaco para o terminador '\0'.
         */

        if (comando_indice < UART_COMMAND_SIZE - 1U)
        {
            comando[comando_indice] = (char)recebido;

            comando_indice++;
        }
        else
        {
            /*
             * Protecao contra comandos maiores
             * que a capacidade do buffer.
             */

            comando_indice = 0U;

            descartar_comando = true;
        }
    }
}

/*
 * Processa os eventos dos botoes fisicos.
 */

static void process_buttons(void)
{
    /* Atualiza a leitura e o debounce */

    buttons_update();

    /*
     * PB7 - Ativa ou desativa o monitoramento.
     */

    if (button_monitor_pressed())
    {
        set_monitor(!monitor_ativo);
    }

    /*
     * PB8 - Alterna o modo de alerta.
     */

    if (button_mode_pressed())
    {
        alerts_next_mode();

        stm32_usart1_write_string("MODE: ");

        stm32_usart1_write_string(
            mode_to_string(alerts_get_mode()));

        stm32_usart1_write_string("\r\n");
    }
}

/*
 * Realiza a medicao periodica de distancia.
 */

static void process_distance(void)
{
    uint32_t agora;
    uint32_t nova_distancia;
    int resultado;

    /* Nao mede quando o monitoramento esta desligado */

    if (!monitor_ativo)
    {
        return;
    }

    agora = millis();

    /*
     * Verifica se completou o intervalo
     * entre duas medicoes consecutivas.
     */

    if ((uint32_t)(agora - ultima_medicao)
        < HC_SR04_INTERVAL_MS)
    {
        return;
    }

    /* Atualiza a referencia temporal */

    ultima_medicao = agora;

    /* Realiza a medicao de distancia */

    resultado = hc_sr04_measure(&nova_distancia);

    if (resultado == HC_SR04_OK)
    {
        /* Armazena a nova distancia valida */

        distancia_mm = nova_distancia;
        distancia_valida = true;

        /*
         * Classifica a distancia e atualiza
         * o estado do modulo de alertas.
         */

        alerts_set_state(
            alerts_classify_distance(distancia_mm));
    }
    else
    {
        /*
         * Uma medicao invalida nao significa
         * que o caminho esta livre de obstaculos.
         */

        distancia_valida = false;

        alerts_set_state(ALERT_STATE_FAULT);
    }
}

/*
 * Funcao de inicializacao da aplicacao.
 *
 * Executada uma unica vez pelo main.c.
 */

void setup(void)
{
    /*
     * Inicializa as saidas de alerta
     * no estado desligado.
     */

    alerts_init();

    /* Inicializa o temporizador TIM2 */

    if (stm32_tim2_init(BOARD_SYSCLK_HZ) != 0)
    {
        /* Falha critica de inicializacao */

        alerts_set_state(ALERT_STATE_FAULT);

        while (1)
        {
            alerts_update();
        }
    }

    /* Inicializa a comunicacao USART1 */

    if (stm32_usart1_init(
            BOARD_SYSCLK_HZ,
            USART1_DEFAULT_BAUDRATE) != 0)
    {
        /* Falha critica de inicializacao */

        alerts_set_state(ALERT_STATE_FAULT);

        while (1)
        {
            alerts_update();
        }
    }

    /* Inicializa o sensor ultrassonico */

    hc_sr04_init();

    /* Inicializa os botoes */

    buttons_init();

    /* Define o estado inicial do sistema */

    monitor_ativo = false;
    distancia_valida = false;
    distancia_mm = 0U;

    alerts_set_mode(ALERT_MODE_BOTH);
    alerts_set_state(ALERT_STATE_OFF);

    /* Inicializa as referencias temporais */

    ultima_medicao = millis();
    ultimo_status = millis();

    /* Inicializa o buffer de comandos */

    comando_indice = 0U;
    descartar_comando = false;

    /* Mensagem de inicializacao pela UART */

    stm32_usart1_write_string(
        "\r\n================================\r\n");

    stm32_usart1_write_string(
        "DETECTOR DE OBSTACULOS - STM32F411\r\n");

    stm32_usart1_write_string(
        "Sistema inicializado.\r\n");

    stm32_usart1_write_string(
        "Monitoramento: OFF\r\n");

    stm32_usart1_write_string(
        "Modo: BOTH\r\n");

    stm32_usart1_write_string(
        "Digite HELP para listar os comandos.\r\n");

    stm32_usart1_write_string(
        "================================\r\n");
}

/*
 * Funcao principal da aplicacao.
 *
 * Executada continuamente pelo main.c.
 */

void loop(void)
{
    uint32_t agora;

    uart_process();

    /* Processa os eventos dos botoes */

    process_buttons();

    /* Atualiza os componentes de alerta */

    alerts_update();

    /* Realiza a medicao periodica de distancia */

    process_distance();

    /* Atualiza os alertas apos a medicao */

    alerts_update();

    /* Verifica novamente a recepcao UART */

    uart_process();

    /* Consulta o tempo atual */

    agora = millis();

    /*
     * Transmite periodicamente o estado do sistema
     * enquanto o monitoramento estiver ativado.
     */

    if (monitor_ativo &&
        (uint32_t)(agora - ultimo_status)
        >= STATUS_INTERVAL_MS)
    {
        ultimo_status = agora;

        send_status();
    }
}
