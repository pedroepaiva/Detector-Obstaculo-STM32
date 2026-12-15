
/*
 * buttons.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Leitura dos botoes digitais com debounce por software.
 *
 * PB7 - Botao de monitoramento.
 * PB8 - Botao de selecao do modo de alerta.
 */

#include "board.h"
#include "hal.h"
#include "buttons.h"

/*
 * Estruturas que armazenam os estados
 * individuais de cada botao.
 */

static button_t botao_monitor;
static button_t botao_modo;

/*
 * Inicializa um botao individual.
 *
 * Parametros:
 *   botao - Ponteiro para a estrutura do botao.
 *   pin   - Identificador logico do pino.
 */

static void button_init(button_t *botao, int pin)
{
    /* Armazena o identificador do pino */

    botao->pin = pin;

    /* Configura o pino como entrada com pull-up */

    pinMode(pin, INPUT_PULLUP);

    /* Armazena o estado inicial do botao */

    botao->estado_anterior = digitalRead(pin);
    botao->estado_estavel = botao->estado_anterior;

    /* Registra o instante de inicializacao */

    botao->ultima_mudanca = millis();

    /* Nenhum evento de pressionamento pendente */

    botao->pressionado = false;
}

/*
 * Atualiza a leitura e o debounce de um botao.
 *
 * Uma mudanca somente sera confirmada quando
 * permanecer estavel durante 50 ms.
 *
 * Esta funcao nao utiliza esperas bloqueantes.
 */

static void button_update(button_t *botao)
{
    int leitura;
    uint32_t agora;

    /* Realiza a leitura instantanea do pino */

    leitura = digitalRead(botao->pin);

    /* Consulta o tempo atual em milissegundos */

    agora = millis();

    /*
     * Se a leitura mudou, reinicia a contagem
     * do tempo de estabilizacao.
     */

    if (leitura != botao->estado_anterior)
    {
        botao->ultima_mudanca = agora;

        botao->estado_anterior = leitura;
    }

    /*
     * Verifica se o sinal permaneceu estavel
     * durante o intervalo de debounce.
     */

    if ((uint32_t)(agora - botao->ultima_mudanca)
        >= BUTTON_DEBOUNCE_MS)
    {
        /*
         * Verifica se existe uma mudanca
         * em relacao ao estado confirmado.
         */

        if (leitura != botao->estado_estavel)
        {
            botao->estado_estavel = leitura;

            /*
             * Com pull-up, LOW indica que
             * o botao foi pressionado.
             */

            if (botao->estado_estavel == LOW)
            {
                botao->pressionado = true;
            }
        }
    }
}

/*
 * Consulta e consome o evento de pressionamento.
 *
 * Retorna true apenas quando existe um novo
 * pressionamento valido ainda nao processado.
 */

static bool button_get_event(button_t *botao)
{
    bool evento;

    /* Armazena o evento atual */

    evento = botao->pressionado;

    /* Limpa o evento para evitar repeticoes */

    botao->pressionado = false;

    return evento;
}

/*
 * Inicializa os dois botoes do projeto.
 */

void buttons_init(void)
{
    button_init(&botao_monitor, BTN_MONITOR);

    button_init(&botao_modo, BTN_MODO);
}

/*
 * Atualiza continuamente os dois botoes.
 *
 * Deve ser chamada dentro do loop().
 */

void buttons_update(void)
{
    button_update(&botao_monitor);

    button_update(&botao_modo);
}

/*
 * Verifica se o botao de monitoramento
 * foi pressionado.
 */

bool button_monitor_pressed(void)
{
    return button_get_event(&botao_monitor);
}

/*
 * Verifica se o botao de selecao do modo
 * de alerta foi pressionado.
 */

bool button_mode_pressed(void)
{
    return button_get_event(&botao_modo);
}
