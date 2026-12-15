
/*
 * stm32_gpio.h
 *
 * Baseado no codigo de Daniel Pereira de Carvalho
 * e Marcelo Barros de Almeida (UFU).
 *
 * Adaptado para o projeto Detector de Obstaculos.
 */

#ifndef __STM32_INC_STM32_GPIO_H
#define __STM32_INC_STM32_GPIO_H

#include <stdbool.h>
#include <stdint.h>
#include "stm32f411_gpio.h"

/*
 * Organizacao dos bits da variavel de configuracao GPIO:
 *
 * Bits  0 -  3: Numero do pino (0 a 15).
 * Bits  4 -  7: Identificacao da porta GPIO.
 * Bits  8 -  9: Modo de funcionamento.
 * Bit       10: Tipo de saida.
 * Bits 11 - 12: Velocidade da saida.
 * Bits 13 - 14: Configuracao pull-up/pull-down.
 * Bits 15 - 18: Funcao alternativa.
 *
 * Esta codificacao e utilizada pelo software para
 * transportar as configuracoes ate o driver GPIO.
 * Nao representa diretamente um registrador fisico.
 */

/* Identificacao do numero do pino - bits 0 a 3 */

#define GPIO_PIN_SHIFT          0
#define GPIO_PIN_MASK           (15 << GPIO_PIN_SHIFT)

#define GPIO_PIN0               ( 0 << GPIO_PIN_SHIFT)
#define GPIO_PIN1               ( 1 << GPIO_PIN_SHIFT)
#define GPIO_PIN2               ( 2 << GPIO_PIN_SHIFT)
#define GPIO_PIN3               ( 3 << GPIO_PIN_SHIFT)
#define GPIO_PIN4               ( 4 << GPIO_PIN_SHIFT)
#define GPIO_PIN5               ( 5 << GPIO_PIN_SHIFT)
#define GPIO_PIN6               ( 6 << GPIO_PIN_SHIFT)
#define GPIO_PIN7               ( 7 << GPIO_PIN_SHIFT)
#define GPIO_PIN8               ( 8 << GPIO_PIN_SHIFT)
#define GPIO_PIN9               ( 9 << GPIO_PIN_SHIFT)
#define GPIO_PIN10              (10 << GPIO_PIN_SHIFT)
#define GPIO_PIN11              (11 << GPIO_PIN_SHIFT)
#define GPIO_PIN12              (12 << GPIO_PIN_SHIFT)
#define GPIO_PIN13              (13 << GPIO_PIN_SHIFT)
#define GPIO_PIN14              (14 << GPIO_PIN_SHIFT)
#define GPIO_PIN15              (15 << GPIO_PIN_SHIFT)

/* Identificacao da porta GPIO - bits 4 a 7 */

#define GPIO_PORT_SHIFT         4
#define GPIO_PORT_MASK          (15 << GPIO_PORT_SHIFT)

#define GPIO_PORTA              (0 << GPIO_PORT_SHIFT)
#define GPIO_PORTB              (1 << GPIO_PORT_SHIFT)
#define GPIO_PORTC              (2 << GPIO_PORT_SHIFT)
#define GPIO_PORTD              (3 << GPIO_PORT_SHIFT)
#define GPIO_PORTE              (4 << GPIO_PORT_SHIFT)
#define GPIO_PORTF              (5 << GPIO_PORT_SHIFT)
#define GPIO_PORTG              (6 << GPIO_PORT_SHIFT)
#define GPIO_PORTH              (7 << GPIO_PORT_SHIFT)

/* Modo de funcionamento - bits 8 e 9.
 * Configuracao aplicada ao registrador MODER.
 */

#define GPIO_MODE_SHIFT         8
#define GPIO_MODE_MASK          (3 << GPIO_MODE_SHIFT)

#define GPIO_INPUT              (0 << GPIO_MODE_SHIFT) /* Entrada */
#define GPIO_OUTPUT             (1 << GPIO_MODE_SHIFT) /* Saida */
#define GPIO_ALT                (2 << GPIO_MODE_SHIFT) /* Funcao alternativa */
#define GPIO_ANALOG             (3 << GPIO_MODE_SHIFT) /* Analogico */

/* Tipo de saida - bit 10.
 * Configuracao aplicada ao registrador OTYPER.
 */

#define GPIO_OPENDRAIN          (1 << 10) /* Dreno aberto */
#define GPIO_PUSHPULL           (0)       /* Saida push-pull */

/* Velocidade da saida - bits 11 e 12.
 * Configuracao aplicada ao registrador OSPEEDR.
 * Controla as caracteristicas de comutacao do GPIO.
 */

#define GPIO_SPEED_SHIFT        11
#define GPIO_SPEED_MASK         (3 << GPIO_SPEED_SHIFT)

#define GPIO_SPEED_LOW          (0 << GPIO_SPEED_SHIFT) /* Baixa */
#define GPIO_SPEED_MEDIUM       (1 << GPIO_SPEED_SHIFT) /* Media */
#define GPIO_SPEED_FAST         (2 << GPIO_SPEED_SHIFT) /* Rapida */
#define GPIO_SPEED_HIGH         (3 << GPIO_SPEED_SHIFT) /* Alta */

/* Resistores internos de polarizacao - bits 13 e 14.
 * Configuracao aplicada ao registrador PUPDR.
 */

#define GPIO_PUPD_SHIFT         13
#define GPIO_PUPD_MASK          (3 << GPIO_PUPD_SHIFT)

#define GPIO_FLOAT              (0 << GPIO_PUPD_SHIFT) /* Sem resistor */
#define GPIO_PULLUP             (1 << GPIO_PUPD_SHIFT) /* Pull-up */
#define GPIO_PULLDOWN           (2 << GPIO_PUPD_SHIFT) /* Pull-down */

/* Funcoes alternativas - bits 15 a 18.
 * Configuracao aplicada aos registradores AFRL e AFRH.
 *
 * Permitem associar os pinos aos perifericos internos,
 * como USART, SPI, I2C e temporizadores.
 *
 * No projeto:
 * PA9  - USART1 TX - AF7.
 * PA10 - USART1 RX - AF7.
 */

#define GPIO_AF_SHIFT           15
#define GPIO_AF_MASK            (15 << GPIO_AF_SHIFT)
#define GPIO_AF(n)              ((n) << GPIO_AF_SHIFT)

#define GPIO_AF0                (0 << GPIO_AF_SHIFT)
#define GPIO_AF1                (1 << GPIO_AF_SHIFT)
#define GPIO_AF2                (2 << GPIO_AF_SHIFT)
#define GPIO_AF3                (3 << GPIO_AF_SHIFT)
#define GPIO_AF4                (4 << GPIO_AF_SHIFT)
#define GPIO_AF5                (5 << GPIO_AF_SHIFT)
#define GPIO_AF6                (6 << GPIO_AF_SHIFT)
#define GPIO_AF7                (7 << GPIO_AF_SHIFT)
#define GPIO_AF8                (8 << GPIO_AF_SHIFT)
#define GPIO_AF9                (9 << GPIO_AF_SHIFT)
#define GPIO_AF10               (10 << GPIO_AF_SHIFT)
#define GPIO_AF11               (11 << GPIO_AF_SHIFT)
#define GPIO_AF12               (12 << GPIO_AF_SHIFT)
#define GPIO_AF13               (13 << GPIO_AF_SHIFT)
#define GPIO_AF14               (14 << GPIO_AF_SHIFT)
#define GPIO_AF15               (15 << GPIO_AF_SHIFT)

/*
 * Funcao: stm32_gpio_read
 *
 * Realiza a leitura do estado logico de um GPIO
 * por meio dos registradores do STM32.
 *
 * Parametro:
 *   pinset - Codificacao da porta e do pino.
 *
 * Retorno:
 *   true  - Nivel logico alto.
 *   false - Nivel logico baixo.
 */

bool stm32_gpio_read(uint32_t pinset);

/*
 * Funcao: stm32_gpio_write
 *
 * Define o nivel logico de um GPIO configurado
 * como saida utilizando o registrador BSRR.
 *
 * Parametros:
 *   pinset - Codificacao da porta e do pino.
 *   value  - Nivel logico desejado.
 *
 * true  - Nivel alto.
 * false - Nivel baixo.
 */

void stm32_gpio_write(uint32_t pinset, bool value);

/*
 * Funcao: stm32_gpio_config
 *
 * Configura um GPIO por meio dos registradores
 * do microcontrolador.
 *
 * Parametro:
 *   configset - Codificacao da porta, pino, modo,
 *               tipo de saida, velocidade, resistores
 *               internos e funcao alternativa.
 *
 * Retorno:
 *   0  - Configuracao realizada com sucesso.
 *   -1 - Erro de configuracao.
 *
 * O suporte efetivo a cada modo depende da
 * implementacao presente em stm32_gpio.c.
 */

int stm32_gpio_config(uint32_t configset);

#endif /* __STM32_INC_STM32_GPIO_H */
