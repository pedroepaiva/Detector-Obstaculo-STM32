
/*
 * stm32_usart.h
 *
 * Desenvolvido para o projeto Detector de Obstaculos.
 *
 * Interface do driver USART1 do STM32F411.
 *
 * Comunicacao serial bidirecional com o computador
 * utilizando o adaptador USB-UART CP2102.
 *
 * Transmissao por polling.
 * Recepcao por interrupcao com buffer circular.
 */

#ifndef STM32_USART_H
#define STM32_USART_H

#include <stdint.h>
#include <stdbool.h>

/* Velocidade padrao da comunicacao serial */

#define USART1_DEFAULT_BAUDRATE 115200U

/*
 * Numero da interrupcao do USART1 no NVIC.
 *
 * IRQ 37 corresponde ao indice 53
 * da tabela de vetores do startup.c.
 */

#define USART1_IRQ_NUMBER 37U

/*
 * Tamanho do buffer circular de recepcao.
 *
 * Uma posicao e reservada para distinguir
 * o buffer cheio do buffer vazio.
 *
 * Capacidade efetiva: 127 bytes.
 */

#define USART1_RX_BUFFER_SIZE 128U

/*
 * Funcao: stm32_usart1_init
 *
 * Inicializa o periferico USART1.
 *
 * Configuracao:
 *   PA9  - TX (transmissao).
 *   PA10 - RX (recepcao).
 *   Funcao alternativa AF7.
 *   8 bits de dados.
 *   Sem paridade.
 *   1 stop bit.
 *   Sem controle de fluxo.
 *
 * Inicializa o buffer circular e habilita
 * a interrupcao de recepcao no USART1 e no NVIC.
 *
 * Parametros:
 *   clock_hz - Frequencia do barramento APB2.
 *   baudrate - Velocidade da comunicacao serial.
 *
 * Retorno:
 *    0 - Inicializacao realizada com sucesso.
 *   -1 - Erro de configuracao.
 */

int stm32_usart1_init(uint32_t clock_hz,
                     uint32_t baudrate);

/*
 * Funcao: stm32_usart1_write
 *
 * Transmite um byte pela USART1.
 *
 * Parametro:
 *   data - Byte que sera transmitido.
 *
 * A funcao aguarda a disponibilidade do
 * registrador de transmissao.
 *
 * Transmissao bloqueante por polling.
 */

void stm32_usart1_write(uint8_t data);

/*
 * Funcao: stm32_usart1_write_string
 *
 * Transmite uma cadeia de caracteres pela USART1.
 *
 * Parametro:
 *   str - Ponteiro para a string terminada em '\0'.
 *
 * Utilizada para enviar mensagens de distancia,
 * status e diagnostico ao computador.
 */

void stm32_usart1_write_string(const char *str);

/*
 * Funcao: stm32_usart1_available
 *
 * Verifica se existe pelo menos um byte
 * armazenado no buffer circular de recepcao.
 *
 * Retorno:
 *   true  - Existe um dado disponivel.
 *   false - Nenhum dado disponivel.
 *
 * Esta funcao nao bloqueia a execucao do firmware.
 */

bool stm32_usart1_available(void);

/*
 * Funcao: stm32_usart1_read
 *
 * Retira um byte do buffer circular de recepcao.
 *
 * A recepcao dos dados ocorre por interrupcao,
 * independentemente da execucao desta funcao.
 *
 * Parametro:
 *   data - Ponteiro para armazenar o byte recebido.
 *
 * Retorno:
 *    1 - Byte lido com sucesso.
 *    0 - Nenhum byte disponivel.
 *   -1 - Erro de recepcao, perda de dados
 *        ou ponteiro invalido.
 *
 * Em caso de perda de dados, os dados pendentes
 * serao descartados para evitar o processamento
 * de comandos corrompidos.
 *
 * Esta funcao nao bloqueia a execucao do firmware.
 */

int stm32_usart1_read(uint8_t *data);

/*
 * Funcao: usart1_handler
 *
 * Rotina de atendimento da interrupcao do USART1.
 *
 * Executada automaticamente pelo processador
 * quando ocorre uma interrupcao do periferico.
 *
 * Responsavel por:
 *   - Ler o registrador de status.
 *   - Receber o byte do registrador de dados.
 *   - Armazenar o byte no buffer circular.
 *   - Identificar erros de recepcao.
 *   - Identificar perdas por buffer cheio.
 *
 * Vinculada ao vetor de interrupcoes do startup.c.
 *
 * Nao deve ser chamada diretamente pela aplicacao.
 */

void usart1_handler(void);

#endif /* STM32_USART_H */
