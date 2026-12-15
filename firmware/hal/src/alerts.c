
/*
 * alerts.c
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Controle dos alertas visuais, sonoros e vibratorios.
 *
 * PA0 - LED verde.
 * PA1 - LED amarelo.
 * PA2 - LED vermelho.
 * PB5 - Motor vibratorio.
 * PB6 - Buzzer.
 *
 * Utiliza o SysTick, atraves da funcao millis(),
 * para controlar a intermitencia dos alertas.
 *
 * Possui sinalizacao sonora e vibratoria especifica
 * para falhas de medicao do sensor ultrassonico.
 */

#include "board.h"
#include "hal.h"
#include "alerts.h"

/*
 * Variaveis privadas do modulo de alertas.
 */

/* Modo de alerta inicialmente selecionado */

static alert_mode_t modo_atual = ALERT_MODE_BOTH;

/* Estado inicial do detector */

static alert_state_t estado_atual = ALERT_STATE_OFF;

/* Instante de referencia da intermitencia */

static uint32_t ultima_alternancia = 0U;

/* Estado atual do pulso intermitente */

static bool pulso_ativo = false;

/*
 * Instante de referencia do ciclo de alerta de falha.
 *
 * Independente da temporizacao do LED amarelo.
 */

static uint32_t inicio_ciclo_falha = 0U;

/*
 * Desliga todas as saidas do modulo.
 */

static void alerts_all_off(void)
{
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, LOW);
    digitalWrite(LED_VERMELHO, LOW);

    digitalWrite(BUZZER_CTRL, LOW);
    digitalWrite(MOTOR_CTRL, LOW);
}

/*
 * Controla a intermitencia dos alertas.
 *
 * Parametro:
 *   intervalo - Tempo de cada fase em milissegundos.
 *
 * Nao utiliza esperas bloqueantes.
 */

static void alerts_update_pulse(uint32_t intervalo)
{
    uint32_t agora;
    uint32_t ciclos;

    agora = millis();

    /*
     * Calcula quantos intervalos completos
     * decorreram desde a ultima alternancia.
     */

    ciclos = (agora - ultima_alternancia) / intervalo;

    if (ciclos > 0U)
    {
        /*
         * Alterna o pulso caso tenha decorrido
         * uma quantidade impar de intervalos.
         */

        if ((ciclos % 2U) != 0U)
        {
            pulso_ativo = !pulso_ativo;
        }

        /* Atualiza a referencia temporal */

        ultima_alternancia += ciclos * intervalo;
    }
}

/*
 * Funcao: alerts_fault_pulse
 *
 * Determina se o alerta sonoro e vibratorio
 * deve permanecer ligado durante uma falha.
 *
 * Padrao de funcionamento:
 *
 *    0 a  200 ms - Primeiro pulso.
 *  200 a  400 ms - Intervalo.
 *  400 a  600 ms - Segundo pulso.
 *  600 a 1500 ms - Pausa.
 *
 * O ciclo se repete enquanto a falha persistir.
 *
 * Retorno:
 *   true  - Alerta ligado.
 *   false - Alerta desligado.
 *
 * Nao utiliza esperas bloqueantes.
 */

static bool alerts_fault_pulse(void)
{
    uint32_t agora;
    uint32_t decorrido;
    uint32_t fase;
    uint32_t segundo_pulso;

    /* Consulta o tempo atual */

    agora = millis();

    /* Calcula o tempo decorrido desde a referencia */

    decorrido = agora - inicio_ciclo_falha;

    /* Identifica a fase dentro do ciclo de falha */

    fase = decorrido % ALERT_FAULT_CYCLE_MS;

    /* Atualiza a referencia para o ciclo atual */

    inicio_ciclo_falha += decorrido - fase;

    /* Calcula o instante de inicio do segundo pulso */

    segundo_pulso = ALERT_FAULT_PULSE_MS +
                    ALERT_FAULT_GAP_MS;

    /* Primeiro pulso */

    if (fase < ALERT_FAULT_PULSE_MS)
    {
        return true;
    }

    /* Segundo pulso */

    if (fase >= segundo_pulso &&
        fase < segundo_pulso + ALERT_FAULT_PULSE_MS)
    {
        return true;
    }

    /* Intervalo entre pulsos ou pausa entre ciclos */

    return false;
}

/*
 * Aciona o buzzer e o motor de acordo
 * com o modo selecionado pelo usuario.
 */

static void alerts_apply_outputs(bool ativo)
{
    bool buzzer_ativo;
    bool motor_ativo;

    /* Verifica se o modo permite alerta sonoro */

    buzzer_ativo = ativo &&
                   (modo_atual == ALERT_MODE_SOUND ||
                    modo_atual == ALERT_MODE_BOTH);

    /* Verifica se o modo permite alerta vibratorio */

    motor_ativo = ativo &&
                  (modo_atual == ALERT_MODE_VIBRATION ||
                   modo_atual == ALERT_MODE_BOTH);

    /* Atualiza as saidas digitais */

    digitalWrite(BUZZER_CTRL,
                 buzzer_ativo ? HIGH : LOW);

    digitalWrite(MOTOR_CTRL,
                 motor_ativo ? HIGH : LOW);
}

/*
 * Inicializa os componentes de alerta.
 */

void alerts_init(void)
{
    /* Configura os LEDs como saidas digitais */

    pinMode(LED_VERDE, OUTPUT);
    pinMode(LED_AMARELO, OUTPUT);
    pinMode(LED_VERMELHO, OUTPUT);

    /* Configura o buzzer e o motor */

    pinMode(BUZZER_CTRL, OUTPUT);
    pinMode(MOTOR_CTRL, OUTPUT);

    /* Inicializa todas as saidas desligadas */

    alerts_all_off();

    /* Define as configuracoes iniciais */

    modo_atual = ALERT_MODE_BOTH;
    estado_atual = ALERT_STATE_OFF;

    /* Inicializa as referencias temporais */

    ultima_alternancia = millis();

    inicio_ciclo_falha = ultima_alternancia;

    pulso_ativo = false;
}

/*
 * Define o modo de alerta.
 */

void alerts_set_mode(alert_mode_t mode)
{
    /* Verifica se o modo recebido e valido */

    if (mode != ALERT_MODE_SOUND &&
        mode != ALERT_MODE_VIBRATION &&
        mode != ALERT_MODE_BOTH)
    {
        return;
    }

    modo_atual = mode;

    /* Aplica imediatamente o novo modo */

    alerts_update();
}

/*
 * Retorna o modo de alerta atual.
 */

alert_mode_t alerts_get_mode(void)
{
    return modo_atual;
}

/*
 * Alterna ciclicamente entre os modos de alerta.
 */

void alerts_next_mode(void)
{
    switch (modo_atual)
    {
        case ALERT_MODE_SOUND:

            alerts_set_mode(ALERT_MODE_VIBRATION);
            break;

        case ALERT_MODE_VIBRATION:

            alerts_set_mode(ALERT_MODE_BOTH);
            break;

        case ALERT_MODE_BOTH:

            alerts_set_mode(ALERT_MODE_SOUND);
            break;

        default:

            alerts_set_mode(ALERT_MODE_BOTH);
            break;
    }
}

/*
 * Define o estado atual do detector.
 */

void alerts_set_state(alert_state_t state)
{
    /* Verifica se o estado recebido e valido */

    if (state < ALERT_STATE_OFF ||
        state > ALERT_STATE_FAULT)
    {
        return;
    }

    /*
     * Somente reinicia a temporizacao
     * quando ocorre uma mudanca de estado.
     */

    if (state != estado_atual)
    {
        estado_atual = state;

        ultima_alternancia = millis();

        /* Reinicia a referencia do ciclo de falha */

        inicio_ciclo_falha = ultima_alternancia;

        /*
         * Inicia imediatamente o pulso nos
         * estados de atencao, perigo ou falha.
         */

        pulso_ativo = (state == ALERT_STATE_WARNING ||
                       state == ALERT_STATE_DANGER ||
                       state == ALERT_STATE_FAULT);
    }

    /* Atualiza imediatamente as saidas */

    alerts_update();
}

/*
 * Retorna o estado atual do detector.
 */

alert_state_t alerts_get_state(void)
{
    return estado_atual;
}

/*
 * Classifica uma distancia valida em milimetros.
 */

alert_state_t alerts_classify_distance(uint32_t distance_mm)
{
    /* Distancia menor ou igual a 20 cm */

    if (distance_mm <= ALERT_DISTANCE_DANGER_MM)
    {
        return ALERT_STATE_DANGER;
    }

    /* Distancia acima de 20 cm e ate 50 cm */

    if (distance_mm <= ALERT_DISTANCE_WARNING_MM)
    {
        return ALERT_STATE_WARNING;
    }

    /* Distancia acima de 50 cm */

    return ALERT_STATE_SAFE;
}

/*
 * Atualiza continuamente os componentes de alerta.
 *
 * Deve ser chamada dentro do loop() da aplicacao.
 */

void alerts_update(void)
{
    switch (estado_atual)
    {
        /*
         * Monitoramento desativado.
         */

        case ALERT_STATE_OFF:

            alerts_all_off();
            break;

        /*
         * Distancia acima de 50 cm.
         */

        case ALERT_STATE_SAFE:

            digitalWrite(LED_VERDE, HIGH);
            digitalWrite(LED_AMARELO, LOW);
            digitalWrite(LED_VERMELHO, LOW);

            alerts_apply_outputs(false);

            break;

        /*
         * Distancia acima de 20 cm e ate 50 cm.
         * Alertas intermitentes lentos.
         */

        case ALERT_STATE_WARNING:

            digitalWrite(LED_VERDE, LOW);
            digitalWrite(LED_AMARELO, HIGH);
            digitalWrite(LED_VERMELHO, LOW);

            alerts_update_pulse(ALERT_SLOW_INTERVAL_MS);

            alerts_apply_outputs(pulso_ativo);

            break;

        /*
         * Distancia menor ou igual a 20 cm.
         * Alertas intermitentes rapidos.
         */

        case ALERT_STATE_DANGER:

            digitalWrite(LED_VERDE, LOW);
            digitalWrite(LED_AMARELO, LOW);
            digitalWrite(LED_VERMELHO, HIGH);

            alerts_update_pulse(ALERT_FAST_INTERVAL_MS);

            alerts_apply_outputs(pulso_ativo);

            break;

        /*
         * Falha de medicao do sensor.
         *
         * LED amarelo intermitente.
         *
         * Alerta sonoro e vibratorio composto
         * por dois pulsos consecutivos e uma pausa.
         */

        case ALERT_STATE_FAULT:

            /* Desliga os LEDs verde e vermelho */

            digitalWrite(LED_VERDE, LOW);
            digitalWrite(LED_VERMELHO, LOW);

            /* Controla a intermitencia do LED amarelo */

            alerts_update_pulse(ALERT_FAULT_INTERVAL_MS);

            digitalWrite(LED_AMARELO,
                         pulso_ativo ? HIGH : LOW);

            /*
             * Aplica o padrao de falha respeitando
             * o modo de alerta selecionado.
             */

            alerts_apply_outputs(alerts_fault_pulse());

            break;

        /*
         * Estado inesperado: desliga as saidas.
         */

        default:

            alerts_all_off();
            break;
    }
}
