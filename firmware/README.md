
# Firmware — Detector de Obstáculos STM32F411

**Autor:** Pedro Emílio de Paula Paiva  
**Disciplina:** Sistemas Embarcados I — UFU  
**Microcontrolador:** STM32F411CEU6 — Black Pill  
**Linguagem:** C  
**Revisão:** REV1

## 1. Objetivo

Implementar o firmware de um sistema embarcado de detecção de obstáculos, integrando a medição ultrassônica, alertas luminosos, sonoros e vibrotáteis, botões de controle e comunicação UART bidirecional.

O firmware utiliza acesso direto aos registradores do STM32, sem utilização de STM32Cube HAL ou CubeMX para configuração dos periféricos.

A implementação foi desenvolvida a partir da estrutura didática disponibilizada pelo professor Daniel P. Carvalho (UFU), preservando as atribuições originais do código-fonte.

## 2. Estrutura do firmware

```text
firmware/
├── app/
│   └── src/
│       └── detector_obstaculos.c
├── armv7m/
│   ├── inc/
│   └── src/
├── bsp/
│   ├── inc/
│   └── src/
├── hal/
│   ├── inc/
│   └── src/
├── stm32/
│   ├── inc/
│   └── src/
├── tests/
├── main.c
├── startup.c
├── stm32f411-flash.ld
├── Makefile
├── .gitignore
└── README.md
```

### Responsabilidades das camadas

| Camada | Responsabilidade |
|---|---|
| app | Lógica principal da aplicação |
| armv7m | SysTick, NVIC e operações com registradores |
| bsp | Mapeamento dos pinos e configuração da placa |
| hal | Interfaces próprias para GPIO, temporização, botões, sensor e alertas |
| stm32 | Drivers dos periféricos |
| tests | Testes unitários em computador |

A camada hal/ é uma abstração desenvolvida na estrutura do projeto e não corresponde à biblioteca STM32Cube HAL.

## 3. Principais módulos

| Arquivo | Função |
|---|---|
| main.c | Inicialização e execução da aplicação |
| startup.c | Tabela de vetores e inicialização do MCU |
| stm32_gpio.c | Configuração, leitura e escrita dos GPIOs |
| stm32_rcc.c | Habilitação dos clocks |
| stm32_tim.c | Configuração do temporizador TIM2 |
| stm32_usart.c | Comunicação USART1 |
| armv7m_systick.c | Temporização do núcleo |
| armv7m_nvic.c | Gerenciamento de interrupções |
| digital_io.c | Interface de acesso aos GPIOs |
| delay.c | Funções de temporização |
| buttons.c | Leitura e debounce dos botões |
| hc_sr04.c | Medição ultrassônica |
| alerts.c | Classificação e controle dos alertas |
| detector_obstaculos.c | Integração da aplicação |

## 4. Mapeamento dos pinos

| Pino | Identificador | Função |
|---|---|---|
| PC13 | LED_ONBOARD | LED integrado |
| PA0 | LED_VERDE | Indicação de distância segura |
| PA1 | LED_AMARELO | Indicação de atenção |
| PA2 | LED_VERMELHO | Indicação de perigo |
| PB0 | HC_TRIG | Disparo do sensor |
| PB1 | HC_ECHO | Recepção do pulso ultrassônico |
| PB5 | MOTOR_CTRL | Acionamento do motor |
| PB6 | BUZZER_CTRL | Acionamento do buzzer |
| PB7 | BTN_MONITOR | Controle do monitoramento |
| PB8 | BTN_MODO | Seleção do modo de alerta |
| PA9 | UART_TX | Transmissão USART1 |
| PA10 | UART_RX | Recepção USART1 |

O mapeamento é definido no arquivo bsp/inc/board.h e implementado na camada BSP.

## 5. Configuração dos periféricos

| Periférico | Configuração |
|---|---|
| Clock de referência | HSI de 16 MHz |
| GPIO | Entradas e saídas digitais |
| SysTick | Referência temporal de 1 ms |
| TIM2 | Contador de 1 MHz |
| USART1 | 115200 bit/s, 8N1 |
| NVIC | Interrupção de recepção da USART1 |
| Botões | Pull-up interno e debounce de 50 ms |

## 6. Funcionamento da aplicação

O sistema inicia com o monitoramento desativado e modo BOTH.

O fluxo principal realiza:

1. Processamento dos comandos UART.
2. Leitura dos botões.
3. Atualização dos alertas.
4. Medição periódica da distância.
5. Classificação da distância.
6. Atualização dos dispositivos de sinalização.
7. Transmissão periódica do estado do sistema.

### Estados de funcionamento

| Estado | Condição |
|---|---|
| OFF | Monitoramento desativado |
| SAFE | Distância acima de 50 cm |
| WARNING | Distância acima de 20 até 50 cm |
| DANGER | Distância válida de até 20 cm |
| FAULT | Medição inválida ou ausência de resposta |

### Temporização

| Parâmetro | Valor |
|---|---|
| Intervalo nominal de medição | 100 ms |
| Intervalo nominal de telemetria UART | 500 ms |
| Debounce | 50 ms |
| Pulso TRIG | 12 µs |
| Timeout por espera do ECHO | 30 ms |
| Faixa válida de distância | 20 a 4000 mm |

## 7. Comunicação UART

A USART1 utiliza:

- PA9 como TX.
- PA10 como RX.
- Função alternativa AF7.
- Baud rate de 115200 bit/s.
- 8 bits de dados.
- Sem paridade.
- 1 stop bit.
- Transmissão por polling.
- Recepção por interrupção com buffer circular.

### Conexão com o CP2102

| STM32 | CP2102 |
|---|---|
| PA9 — TX | RX |
| PA10 — RX | TX |
| GND | GND |

Utilizar níveis lógicos compatíveis com 3,3 V.

### Comandos disponíveis

| Comando | Função |
|---|---|
| ON | Ativar monitoramento |
| OFF | Desativar monitoramento |
| SOUND | Selecionar alerta sonoro |
| VIBRATION | Selecionar alerta vibratório |
| BOTH | Selecionar ambos os alertas |
| STATUS | Consultar o estado do sistema |
| HELP | Listar os comandos disponíveis |

Os comandos são finalizados por CR ou LF.

Exemplo teórico de resposta:

```text
MONITOR: ON | DIST: 65.0 cm | STATUS: SAFE | MODE: BOTH
```

Este exemplo representa o formato implementado, não uma captura realizada no hardware.

## 8. Preparação do ambiente

Utilizar WSL/Ubuntu ou ambiente Linux equivalente.

### Instalação das ferramentas

```bash
sudo apt update
sudo apt install build-essential gcc-arm-none-eabi binutils-arm-none-eabi openocd gdb-multiarch
```

Verificar as ferramentas:

```bash
arm-none-eabi-gcc --version
gcc --version
make --version
openocd --version
gdb-multiarch --version
```

O arm-none-eabi-gdb também pode ser utilizado quando disponível na toolchain ARM.

## 9. Compilação

Acessar a pasta firmware a partir da raiz do repositório:

```bash
cd firmware
```

Compilar:

```bash
make
```

Arquivos gerados:

- detector_obstaculos.elf
- detector_obstaculos.bin
- detector_obstaculos.map

Para consultar o consumo de memória:

```bash
make size
```

Para consultar os símbolos:

```bash
make symbols
```

Para limpar a compilação:

```bash
make clean
```

Para recompilar:

```bash
make clean
make
```

## 10. Gravação do microcontrolador

A gravação utiliza um ST-Link conectado à interface SWD da Black Pill.

| Sinal | Conexão STM32 |
|---|---|
| SWDIO | PA13 |
| SWCLK | PA14 |
| GND | GND |
| VTref, quando disponível | Referência de 3,3 V |

Confirmar a pinagem do modelo de ST-Link utilizado e a alimentação da placa antes de conectar. Evitar fontes de alimentação simultâneas sem verificar o circuito.

No WSL, o ST-Link deve estar disponibilizado ao ambiente Linux.

Para gravar:

```bash
make flash
```

O Makefile utiliza:

- interface/stlink.cfg
- target/stm32f4x.cfg

O procedimento realiza a programação, verificação e reinicialização do microcontrolador.

**Situação na entrega:** a gravação bem-sucedida no STM32 não foi confirmada.

## 11. Depuração com GDB

Procedimento previsto para depuração após estabelecer a comunicação SWD.

No primeiro terminal:

```bash
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg
```

No segundo terminal, dentro da pasta firmware:

```bash
gdb-multiarch detector_obstaculos.elf
```

No console do GDB:

```gdb
target extended-remote localhost:3333
monitor reset halt
break process_distance
continue
```

Para consultar uma variável:

```gdb
print distancia_mm
```

Para consultar registradores do processador:

```gdb
info registers
```

Para encerrar:

```gdb
quit
```

Este procedimento está documentado como roteiro de validação futura. A sessão de depuração no microcontrolador não foi concluída.

## 12. Testes unitários

Os testes unitários são executados no computador, sem necessidade de conexão com o STM32.

```bash
make test
```

Para forçar a recompilação:

```bash
make -B test
```

### Resultados obtidos

| Arquivo | Resultado |
|---|---|
| test_regops.c | Aprovado |
| test_delay.c | Aprovado |
| test_alerts.c | Aprovado |
| test_buttons.c | Aprovado |
| test_hc_sr04.c | Aprovado |
| test_usart.c | Aprovado |

**Resultado: seis de seis módulos aprovados.**

O registro da execução encontra-se em:

[Resultados dos testes de firmware](../docs/Resultados_Testes_Firmware_REV1.txt)

Os testes validam aspectos da implementação de software, incluindo cálculo de distância, tratamento de falhas, debounce, classificação dos alertas e operações do driver USART.

Não substituem a validação dos sinais físicos do microcontrolador.

## 13. Versionamento

Os arquivos-fonte, cabeçalhos, Makefile, linker script e testes fazem parte do versionamento.

Os arquivos gerados automaticamente são excluídos por meio do .gitignore:

- build/
- deps/
- *.elf
- *.bin
- *.map
- *.o
- *.d

Materiais restritos do instrutor não devem ser publicados sem autorização. As atribuições e avisos de direitos autorais originais do código devem ser preservados.

## 14. Situação final

O firmware foi implementado e os seis módulos de testes unitários foram aprovados em ambiente computacional.

Entretanto, a dificuldade de gravação no STM32 impediu a validação integrada com o hardware, a captura instrumental da UART e a demonstração de depuração com GDB.

A funcionalidade física do protótipo permanece não comprovada.

## 15. Documentação complementar

- [README principal](../README.md)
- [Relatório técnico](../docs/Relatorio_Tecnico_REV1_Final.pdf)
- [Memorial de cálculos](../docs/Memorial_de_Calculos_REV1.pdf)
- [Esquemático](../docs/Esquematico_REV1.pdf)
- [Layout PCB](../docs/Layout_REV1.pdf)
