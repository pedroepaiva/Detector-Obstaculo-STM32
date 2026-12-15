
/*
 * alerts.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Interface do modulo de controle dos alertas
 * visuais, sonoros e vibrotateis.
 *
 * PA0 - LED verde.
 * PA1 - LED amarelo.
 * PA2 - LED vermelho.
 * PB5 - Motor vibratorio.
 * PB6 - Buzzer.
 */

#ifndef ALERTS_H
#define ALERTS_H

#include <stdint.h>
#include <stdbool.h>

/*
 * Limites das faixas de distancia em milimetros.
 */

#define ALERT_DISTANCE_WARNING_MM    500U
#define ALERT_DISTANCE_DANGER_MM     200U

/*
 * Intervalos dos alertas de proximidade.
 *
 * Cada intervalo representa o tempo em que
 * o alerta permanece ligado ou desligado.
 */

#define ALERT_SLOW_INTERVAL_MS        500U
#define ALERT_FAST_INTERVAL_MS        100U

/*
 * Intervalo de intermitencia do LED amarelo
 * durante uma falha de medicao.
 */

#define ALERT_FAULT_INTERVAL_MS       250U

/*
 * Temporizacao do alerta sonoro e vibratorio
 * durante uma falha de medicao.
 *
 * O padrao consiste em dois pulsos consecutivos
 * seguidos de uma pausa.
 */

#define ALERT_FAULT_PULSE_MS          200U
#define ALERT_FAULT_GAP_MS            200U
#define ALERT_FAULT_PAUSE_MS          900U

/*
 * Duracao total de um ciclo do alerta de falha.
 *
 * Primeiro pulso + intervalo + segundo pulso + pausa.
 */

#define ALERT_FAULT_CYCLE_MS          (2U * ALERT_FAULT_PULSE_MS + \
                                      ALERT_FAULT_GAP_MS + \
                                      ALERT_FAULT_PAUSE_MS)
/*
 * Modos de alerta disponiveis.
 *
 * Os LEDs permanecem funcionando independentemente
 * do modo de alerta selecionado pelo usuario.
 */

typedef enum
{
    ALERT_MODE_SOUND = 0,     /* Somente buzzer */
    ALERT_MODE_VIBRATION,     /* Somente motor vibratorio */
    ALERT_MODE_BOTH           /* Buzzer e motor vibratorio */

} alert_mode_t;

/*
 * Estados de funcionamento do detector.
 */

typedef enum
{
    ALERT_STATE_OFF = 0,      /* Monitoramento desativado */
    ALERT_STATE_SAFE,         /* Distancia acima de 50 cm */
    ALERT_STATE_WARNING,      /* Distancia entre 20 e 50 cm */
    ALERT_STATE_DANGER,       /* Distancia menor ou igual a 20 cm */
    ALERT_STATE_FAULT         /* Medicao invalida ou indisponivel */

} alert_state_t;

/*
 * Funcao: alerts_init
 *
 * Configura os LEDs, o buzzer e o motor vibratorio
 * como saidas digitais.
 *
 * Inicializa todas as saidas no estado desligado.
 */

void alerts_init(void);

/*
 * Funcao: alerts_set_mode
 *
 * Define o modo de alerta selecionado pelo usuario.
 *
 * Parametro:
 *   mode - Modo sonoro, vibratorio ou ambos.
 */

void alerts_set_mode(alert_mode_t mode);

/*
 * Funcao: alerts_get_mode
 *
 * Retorna o modo de alerta atualmente selecionado.
 */

alert_mode_t alerts_get_mode(void);

/*
 * Funcao: alerts_next_mode
 *
 * Alterna ciclicamente entre os modos de alerta:
 *
 * Sonoro -> Vibratorio -> Ambos -> Sonoro.
 *
 * Utilizada quando o botao PB8 e pressionado.
 */

void alerts_next_mode(void);

/*
 * Funcao: alerts_set_state
 *
 * Define o estado atual de funcionamento do detector.
 *
 * Parametro:
 *   state - Estado de proximidade ou monitoramento.
 */

void alerts_set_state(alert_state_t state);

/*
 * Funcao: alerts_get_state
 *
 * Retorna o estado atual do detector.
 */

alert_state_t alerts_get_state(void);

/*
 * Funcao: alerts_classify_distance
 *
 * Classifica uma distancia valida em uma das
 * tres faixas de proximidade.
 *
 * Parametro:
 *   distance_mm - Distancia medida em milimetros.
 *
 * Retorno:
 *   ALERT_STATE_SAFE
 *   ALERT_STATE_WARNING
 *   ALERT_STATE_DANGER
 *
 * A validade da medicao deve ser verificada
 * antes de chamar esta funcao.
 */

alert_state_t alerts_classify_distance(uint32_t distance_mm);

/*
 * Funcao: alerts_update
 *
 * Atualiza os LEDs, o buzzer e o motor vibratorio
 * conforme o estado e o modo de alerta selecionados.
 *
 * Utiliza millis() para controlar a intermitencia,
 * sem utilizar esperas bloqueantes.
 *
 * Deve ser chamada continuamente dentro do loop().
 */

void alerts_update(void);

#endif /* ALERTS_H */
