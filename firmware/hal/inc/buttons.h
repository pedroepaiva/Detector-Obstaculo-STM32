
/*
 * buttons.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Interface do modulo de leitura dos botoes digitais
 * com tratamento de debounce por software.
 *
 * PB7 - Botao de ativacao do monitoramento.
 * PB8 - Botao de selecao do modo de alerta.
 */

#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>
#include <stdbool.h>

/*
 * Tempo de estabilizacao dos contatos mecanicos.
 *
 * Uma alteracao no estado do botao somente sera
 * reconhecida depois de permanecer estavel por 50 ms.
 */

#define BUTTON_DEBOUNCE_MS 50U

/*
 * Estrutura utilizada para armazenar as informacoes
 * necessarias ao debounce de cada botao.
 */

typedef struct
{
    int pin;                   /* Identificador logico do pino */

    int estado_anterior;       /* Ultima leitura instantanea */

    int estado_estavel;        /* Estado confirmado pelo debounce */

    uint32_t ultima_mudanca;   /* Instante da ultima oscilacao */

    bool pressionado;          /* Evento de pressionamento pendente */

} button_t;

/*
 * Funcao: buttons_init
 *
 * Configura os dois botoes como entradas digitais
 * com resistores pull-up internos.
 *
 * Inicializa as variaveis utilizadas no debounce.
 */

void buttons_init(void);

/*
 * Funcao: buttons_update
 *
 * Atualiza a leitura e o debounce dos dois botoes.
 *
 * Deve ser chamada continuamente dentro do loop().
 * Nao utiliza esperas bloqueantes.
 */

void buttons_update(void);

/*
 * Funcao: button_monitor_pressed
 *
 * Verifica se ocorreu um pressionamento valido
 * do botao de monitoramento.
 *
 * Retorno:
 *   true  - Novo pressionamento detectado.
 *   false - Nenhum novo pressionamento.
 *
 * O evento e consumido apos a consulta.
 */

bool button_monitor_pressed(void);

/*
 * Funcao: button_mode_pressed
 *
 * Verifica se ocorreu um pressionamento valido
 * do botao de selecao do modo de alerta.
 *
 * Retorno:
 *   true  - Novo pressionamento detectado.
 *   false - Nenhum novo pressionamento.
 *
 * O evento e consumido apos a consulta.
 */

bool button_mode_pressed(void);

#endif /* BUTTONS_H */
