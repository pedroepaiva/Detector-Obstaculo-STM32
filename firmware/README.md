
# Firmware — Detector de Obstáculos STM32

## 1. Visão geral

Firmware desenvolvido para o projeto individual da disciplina
Sistemas Embarcados I, da Universidade Federal de Uberlândia (UFU).

O sistema utiliza um microcontrolador STM32F411CEU6 (Black Pill)
para realizar a detecção de obstáculos por meio de um sensor
ultrassônico HC-SR04, fornecendo alertas visuais, sonoros e
vibrotáteis de acordo com a distância medida.

O firmware foi desenvolvido em linguagem C, utilizando acesso
direto aos registradores do microcontrolador, sem dependência
da biblioteca HAL da STMicroelectronics, do STM32CubeMX ou
do framework Arduino.

## 2. Funcionalidades

- Medição de distância utilizando o sensor HC-SR04.
- Classificação de obstáculos por faixa de distância.
- Sinalização visual por três LEDs.
- Alertas sonoros por buzzer ativo.
- Alertas vibrotáteis por motor vibratório.
- Ativação e desativação do monitoramento por botão.
- Seleção do modo de alerta por botão.
- Debounce dos botões por software.
- Comunicação serial bidirecional com o computador.
- Recepção UART por interrupção com buffer circular.
- Transmissão periódica do estado do sistema.
- Tratamento de falhas e medições inválidas.
- Testes unitários executados no computador.

## 3. Arquitetura do firmware

O firmware possui uma arquitetura modular, organizada em
camadas com responsabilidades específicas.

| Camada | Responsabilidade |
|--------|------------------|
| APP | Lógica de funcionamento do detector |
| HAL | Abstração dos componentes e funcionalidades |
| BSP | Definições e mapeamento dos pinos da placa |
| STM32 | Drivers dos periféricos do microcontrolador |
| ARMv7-M | Acesso aos registradores, SysTick e NVIC |

A separação em módulos facilita a manutenção, a reutilização,
a depuração e a realização de testes unitários.

### 3.1. Estrutura de diretórios

```text
firmware/
├── app/
│   └── src/
│       └── detector_obstaculos.c
│
├── armv7m/
│   ├── inc/
│   │   ├── armv7m.h
│   │   ├── armv7m_nvic.h
│   │   └── armv7m_systick.h
│   └── src/
│       ├── armv7m_nvic.c
│       └── armv7m_systick.c
│
├── bsp/
│   ├── inc/
│   │   └── board.h
│   └── src/
│       └── bsp_gpio.c
│
├── hal/
│   ├── inc/
│   └── src/
│       ├── alerts.c
│       ├── buttons.c
│       ├── delay.c
│       ├── digital_io.c
│       └── hc_sr04.c
│
├── stm32/
│   ├── inc/
│   └── src/
│       ├── stm32_gpio.c
│       ├── stm32_rcc.c
│       ├── stm32_tim.c
│       └── stm32_usart.c
│
├── tests/
│   ├── mocks/
│   │   └── armv7m.h
│   ├── test_regops.c
│   ├── test_delay.c
│   ├── test_alerts.c
│   ├── test_buttons.c
│   ├── test_hc_sr04.c
│   └── test_usart.c
│
├── main.c
├── startup.c
├── stm32f411-flash.ld
├── Makefile
├── .gitignore
└── README.md
```

Os diretórios `build/` e `deps/` são gerados automaticamente
durante a compilação e não fazem parte dos arquivos-fonte
versionados.

A estrutura apresentada destaca os arquivos necessários ao
desenvolvimento e à validação do firmware.

## 4. Mapeamento dos pinos

| Identificador | Pino | Configuração | Componente |
|---------------|------|--------------|------------|
| LED_ONBOARD | PC13 | Reservado | LED integrado |
| LED_VERDE | PA0 | Saída digital | LED verde |
| LED_AMARELO | PA1 | Saída digital | LED amarelo |
| LED_VERMELHO | PA2 | Saída digital | LED vermelho |
| HC_TRIG | PB0 | Saída digital | HC-SR04 TRIG |
| HC_ECHO | PB1 | Entrada digital | HC-SR04 ECHO |
| MOTOR_CTRL | PB5 | Saída digital | Motor vibratório |
| BUZZER_CTRL | PB6 | Saída digital | Buzzer ativo |
| BTN_MONITOR | PB7 | Entrada pull-up | Botão de monitoramento |
| BTN_MODO | PB8 | Entrada pull-up | Botão de modo |
| UART_TX | PA9 | AF7 | USART1 TX |
| UART_RX | PA10 | AF7 | USART1 RX |

O mapeamento é centralizado nos arquivos `board.h`
e `bsp_gpio.c`, permitindo que a aplicação utilize
identificadores lógicos em vez dos endereços físicos
dos registradores.

Os sinais externos foram conferidos em relação aos
esquemáticos do hardware.

## 5. Configuração dos periféricos

| Recurso | Configuração | Finalidade |
|---------|--------------|------------|
| HSI | 16 MHz | Clock interno do sistema |
| GPIO | Entrada, saída e AF | Controle dos componentes |
| SysTick | 1 kHz | Temporização em milissegundos |
| TIM2 | 1 MHz | Temporização em microssegundos |
| USART1 | 115200 bps | Comunicação serial |
| NVIC | IRQ 37 | Interrupção da USART1 |
| Buffer RX | 128 bytes | Recepção de caracteres |
| Debounce | 50 ms | Estabilização dos botões |
| Medição de distância | 100 ms | Intervalo entre medições |
| Telemetria | 500 ms | Envio periódico do estado |

### 5.1. GPIO

O driver GPIO permite configurar, escrever e ler os
pinos digitais do microcontrolador.

A escrita nas saídas utiliza o registrador BSRR,
permitindo a alteração dos bits sem modificar os demais
pinos da porta.

### 5.2. SysTick

O SysTick é configurado para gerar uma interrupção
a cada milissegundo.

A partir dessa referência temporal são implementadas
as funções `millis()` e `delay()`.

A contagem é utilizada para o debounce dos botões,
a atualização dos alertas e o controle das atividades
periódicas da aplicação.

### 5.3. TIM2

O TIM2 opera como um contador livre de 32 bits, com
frequência de 1 MHz e resolução de 1 microssegundo.

É utilizado para gerar o pulso TRIG do HC-SR04 e medir
a duração do pulso ECHO.

O driver utiliza aritmética sem sinal para tratar
o transbordamento do contador.

### 5.4. USART1

A USART1 realiza a comunicação bidirecional entre
o microcontrolador e o computador.

A transmissão utiliza polling, enquanto a recepção
ocorre por interrupção.

Os caracteres recebidos são armazenados em um buffer
circular de 128 posições, com capacidade efetiva
de 127 bytes.

O driver possui tratamento de erros de recepção
e transbordamento do buffer.

Em caso de perda de dados, os caracteres pendentes
são descartados para evitar o processamento de
comandos corrompidos.

### 5.5. NVIC

O controlador NVIC é utilizado para habilitar,
desabilitar e limpar as interrupções externas.

A USART1 utiliza a interrupção IRQ 37, correspondente
à posição 53 da tabela de vetores.

## 6. Medição de distância

O sensor HC-SR04 realiza a medição utilizando o tempo
de propagação e retorno de uma onda ultrassônica.

O procedimento implementado consiste em:

1. Verificar se o sinal ECHO está inicialmente em nível baixo.
2. Manter o sinal TRIG em nível baixo durante 2 microssegundos.
3. Gerar um pulso TRIG de 12 microssegundos.
4. Aguardar a subida do sinal ECHO.
5. Registrar o instante inicial do pulso.
6. Aguardar a descida do sinal ECHO.
7. Calcular a duração do pulso.
8. Converter a duração em distância.
9. Validar a faixa de medição.

A distância é calculada considerando a velocidade
nominal do som de 343 m/s.

```text
Distancia_mm = (Duracao_us * 343 + 1000) / 2000
```

O termo adicional permite o arredondamento para
o milímetro mais próximo.

### 6.1. Parâmetros do sensor

| Parâmetro | Valor |
|-----------|-------|
| Distância mínima nominal | 20 mm |
| Distância máxima nominal | 4000 mm |
| Resolução temporal do contador | 1 us |
| Pulso TRIG | 12 us |
| Timeout por etapa de espera | 30000 us |
| Intervalo entre medições | 100 ms |

### 6.2. Códigos de retorno

| Código | Valor | Significado |
|--------|-------|-------------|
| HC_SR04_OK | 0 | Medição válida |
| HC_SR04_TIMEOUT | -1 | Tempo de espera excedido |
| HC_SR04_OUT_OF_RANGE | -2 | Distância fora da faixa |
| HC_SR04_INVALID_ARG | -3 | Ponteiro inválido |

A variável de distância somente é atualizada
quando a medição é considerada válida.

## 7. Estados de funcionamento

O detector possui cinco estados operacionais.

| Estado | Condição | LED | Alerta sonoro/vibratório |
|--------|----------|-----|--------------------------|
| OFF | Monitoramento desativado | Apagados | Desligado |
| SAFE | Distância válida acima de 50 cm | Verde | Desligado |
| WARNING | Distância acima de 20 cm até 50 cm | Amarelo | Intermitente lento |
| DANGER | Distância válida de 2 cm até 20 cm | Vermelho | Intermitente rápido |
| FAULT | Medição inválida ou indisponível | Amarelo intermitente | Dois pulsos consecutivos |

O sistema inicia com o monitoramento desativado
e o modo de alerta configurado como BOTH.

### 7.1. Temporização dos alertas

| Estado | Tempo ligado | Tempo desligado |
|--------|--------------|-----------------|
| WARNING | 500 ms | 500 ms |
| DANGER | 100 ms | 100 ms |

No estado FAULT, o LED amarelo alterna a cada
250 ms.

O alerta sonoro e/ou vibratório de falha utiliza
um padrão diferente dos alertas de proximidade:

```text
200 ms ligado
200 ms desligado
200 ms ligado
900 ms desligado
```

O ciclo completo possui duração nominal de 1500 ms.

Esse padrão permite diferenciar uma falha de medição
dos alertas relacionados à proximidade de obstáculos.

Os tempos representam os intervalos programados.
A temporização efetiva das saídas depende da frequência
de atualização da aplicação.

## 8. Modos de alerta

O usuário pode selecionar três modos de funcionamento.

| Modo | Buzzer | Motor vibratório |
|------|--------|------------------|
| SOUND | Habilitado | Desabilitado |
| VIBRATION | Desabilitado | Habilitado |
| BOTH | Habilitado | Habilitado |

Os LEDs permanecem independentes do modo selecionado.

A seleção pode ser realizada pelo botão BTN_MODO
ou por comandos enviados pela comunicação serial.

## 9. Botões de controle

O sistema possui dois botões digitais.

| Botão | Pino | Função |
|-------|------|--------|
| BTN_MONITOR | PB7 | Ativar ou desativar o monitoramento |
| BTN_MODO | PB8 | Alternar o modo de alerta |

Os botões utilizam resistores pull-up internos
ao microcontrolador.

O nível lógico baixo representa um pressionamento.

O debounce é implementado por software, com um
intervalo de estabilização de 50 ms.

Cada pressionamento válido gera um evento consumido
pela aplicação, evitando repetições enquanto o
botão permanece pressionado.

## 10. Comunicação serial

A comunicação com o computador é realizada por
meio de um adaptador USB-UART CP2102.

### 10.1. Configuração do terminal

| Parâmetro | Valor |
|-----------|-------|
| Baud rate | 115200 |
| Bits de dados | 8 |
| Paridade | Nenhuma |
| Stop bits | 1 |
| Controle de fluxo | Nenhum |

### 10.2. Conexões

| STM32 / PCB | CP2102 |
|-------------|--------|
| TX — PA9 | RXD |
| RX — PA10 | TXD |
| GND | GND |

O adaptador deve utilizar níveis lógicos compatíveis
com 3,3 V.

Não é necessário conectar o terminal de alimentação
do adaptador quando a placa já estiver alimentada.

### 10.3. Comandos disponíveis

| Comando | Descrição |
|---------|-----------|
| ON | Ativar o monitoramento |
| OFF | Desativar o monitoramento |
| SOUND | Selecionar alerta sonoro |
| VIBRATION | Selecionar alerta vibratório |
| BOTH | Selecionar ambos os alertas |
| STATUS | Consultar o estado atual |
| HELP | Listar os comandos disponíveis |

Os comandos são enviados como caracteres ASCII,
finalizados por CR ou LF.

### 10.4. Exemplo de telemetria

```text
MONITOR: ON | DIST: 75.0 cm | STATUS: SAFE | MODE: BOTH
MONITOR: ON | DIST: 35.0 cm | STATUS: WARNING | MODE: BOTH
MONITOR: ON | DIST: 15.0 cm | STATUS: DANGER | MODE: BOTH
MONITOR: ON | DIST: INVALID | STATUS: FAULT | MODE: BOTH
MONITOR: OFF | DIST: --- | STATUS: OFF | MODE: BOTH
```

Os exemplos representam mensagens previstas pela
implementação do firmware, não registros de testes físicos.

Durante o monitoramento, o estado é transmitido
periodicamente a cada 500 ms, sujeito ao tempo
de execução das demais tarefas.

## 11. Inicialização e execução

O arquivo `startup.c` contém a tabela de vetores e
a rotina de inicialização do microcontrolador.

A rotina de reset realiza:

- Inicialização da seção `.data`.
- Inicialização em zero da seção `.bss`.
- Transferência da execução para a função `main()`.

A função `main()` inicializa o SysTick, executa
`setup()` e chama continuamente `loop()`.

### 11.1. Setup

A função `setup()` realiza:

- Inicialização das saídas de alerta.
- Inicialização do TIM2.
- Inicialização da USART1.
- Inicialização do HC-SR04.
- Inicialização dos botões.
- Configuração do estado inicial do detector.
- Envio da mensagem de inicialização pela UART.

### 11.2. Loop

A função `loop()` realiza continuamente:

- Processamento dos comandos UART.
- Leitura dos eventos dos botões.
- Atualização dos alertas.
- Medição periódica de distância.
- Classificação do estado do detector.
- Transmissão periódica da telemetria.

## 12. Ambiente de desenvolvimento

Ferramentas utilizadas:

| Ferramenta | Finalidade |
|------------|------------|
| Visual Studio Code | Edição do código-fonte |
| WSL / Ubuntu | Ambiente de desenvolvimento |
| arm-none-eabi-gcc | Compilação para ARM |
| arm-none-eabi-objcopy | Geração do arquivo binário |
| arm-none-eabi-size | Análise de memória |
| arm-none-eabi-nm | Consulta de símbolos |
| arm-none-eabi-gdb | Depuração |
| GNU Make | Automação da compilação |
| GCC nativo | Testes unitários no computador |
| OpenOCD | Gravação e depuração |
| ST-Link | Interface de programação SWD |
| Git / GitHub | Controle de versão |

## 13. Compilação

No terminal, acesse o diretório `firmware/`
e execute:

```bash
make
```

O processo gera os seguintes arquivos:

```text
detector_obstaculos.elf
detector_obstaculos.bin
detector_obstaculos.map
```

| Arquivo | Finalidade |
|---------|------------|
| ELF | Executável com informações para depuração |
| BIN | Imagem binária do firmware |
| MAP | Mapa de memória e símbolos |

Os arquivos objeto são armazenados em `build/`
e as dependências em `deps/`.

### 13.1. Limpeza

```bash
make clean
```

Remove os artefatos de compilação e os executáveis
dos testes unitários.

### 13.2. Recompilação completa

```bash
make clean
make
```

### 13.3. Consulta do consumo de memória

```bash
make size
```

### 13.4. Consulta dos símbolos

```bash
make symbols
```

### 13.5. Simulação dos comandos de compilação

```bash
make -n
```

### 13.6. Compilação paralela

```bash
make -j4
```

## 14. Gravação do firmware

A gravação é realizada pela interface SWD,
utilizando um ST-Link e o OpenOCD.

### 14.1. Conexões básicas

| ST-Link | Black Pill |
|---------|------------|
| SWDIO | SWDIO |
| SWCLK | SWCLK |
| GND | GND |

A conexão de referência de tensão deve respeitar
as especificações do modelo de ST-Link utilizado.

A placa deve estar corretamente alimentada,
evitando a conexão simultânea de fontes incompatíveis.

### 14.2. Gravação

Com o ST-Link conectado e reconhecido pelo sistema:

```bash
make flash
```

O Makefile utiliza as configurações do OpenOCD
para a interface ST-Link e a família STM32F4.

O procedimento realiza a gravação, a verificação
dos dados gravados e o reset do microcontrolador.

A gravação física permanece pendente de validação.

## 15. Depuração

A depuração pode ser realizada utilizando
OpenOCD e GDB.

Em um primeiro terminal:

```bash
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg
```

Em um segundo terminal:

```bash
arm-none-eabi-gdb detector_obstaculos.elf
```

Dentro do GDB:

```gdb
target extended-remote localhost:3333
monitor reset halt
load
monitor reset halt
break main
continue
```

Alguns comandos úteis:

| Comando | Finalidade |
|---------|------------|
| break setup | Interromper na inicialização |
| break loop | Interromper na aplicação principal |
| break hc_sr04_measure | Depurar a medição de distância |
| break usart1_handler | Depurar a interrupção USART1 |
| next | Executar a próxima linha |
| step | Entrar em uma função |
| continue | Continuar a execução |
| info registers | Consultar os registradores |
| print distancia_mm | Consultar a distância armazenada |
| quit | Encerrar a sessão |

A depuração física depende da conexão correta
com o microcontrolador.

## 16. Testes unitários

Os testes unitários são executados no computador,
utilizando o GCC nativo.

Os módulos utilizam funções simuladas para representar
o comportamento de componentes, temporizadores,
registradores e periféricos.

Para executar todos os testes:

```bash
make test
```

### 16.1. Resultados

| Módulo | Arquivo | Grupos aprovados | Resultado |
|--------|---------|------------------|-----------|
| Registradores | test_regops.c | Não contabilizado | Aprovado |
| Temporização | test_delay.c | 6 | Aprovado |
| Alertas | test_alerts.c | 12 | Aprovado |
| Botões | test_buttons.c | 13 | Aprovado |
| Sensor HC-SR04 | test_hc_sr04.c | 14 | Aprovado |
| USART1 | test_usart.c | 18 | Aprovado |

Resultado consolidado:

- 6 de 6 módulos aprovados.
- 63 grupos de testes contabilizados e aprovados.
- Teste adicional de operações sobre registradores aprovado.

### 16.2. Funcionalidades verificadas

- Operações de leitura, escrita e modificação de registradores.
- Temporização em milissegundos.
- Tratamento do transbordamento dos contadores.
- Estados e modos de alerta.
- Temporização dos alertas.
- Debounce e consumo de eventos dos botões.
- Cálculo de distância.
- Limites de medição do HC-SR04.
- Tratamento de timeouts.
- Inicialização da USART1.
- Ordem dos caracteres recebidos.
- Capacidade e transbordamento do buffer circular.
- Tratamento de erros de recepção.
- Recuperação após perda de dados.
- Transmissão de caracteres e strings.

### 16.3. Simulação dos registradores

O teste da USART1 utiliza um cabeçalho exclusivo:

```text
tests/mocks/armv7m.h
```

Esse cabeçalho redireciona os acessos aos registradores
para funções simuladas.

O Makefile utiliza esse arquivo exclusivamente durante
a compilação do teste da USART1.

A compilação destinada ao STM32 utiliza as definições
originais presentes em `armv7m/inc/`.

Os testes unitários não substituem a validação física
do hardware e da integração completa do sistema.

## 17. Consumo de memória

Resultado obtido pelo comando `make size`
em 15/12/2026:

```text
   text    data     bss     dec     hex
   8036       4     256    8296    2068
```

O STM32F411CEU6 possui 512 KiB de memória Flash
e 128 KiB de SRAM.

| Memória | Utilização | Capacidade | Percentual |
|---------|------------|------------|------------|
| Flash | 8040 bytes | 524288 bytes | 1,5335% |
| SRAM estática | 260 bytes | 131072 bytes | 0,1984% |

A utilização da Flash considera as seções `text`
e `data`.

A utilização estática da SRAM considera as seções
`data` e `bss`, sem contabilizar o consumo da pilha
durante a execução.

Os resultados correspondem à compilação analisada
e podem variar com modificações no firmware ou
nas configurações do compilador.

## 18. Limitações e pontos de atenção

- A medição ultrassônica utiliza esperas bloqueantes,
  protegidas por timeout.
- As esperas do sensor podem afetar a responsividade
  dos botões e a temporização dos alertas.
- A ausência de eco é interpretada como uma
  medição inválida.
- O buffer UART possui capacidade limitada e pode
  transbordar durante transmissões contínuas.
- A precisão da distância depende das características
  do sensor e das condições ambientais.
- Os níveis elétricos e a alimentação dos componentes
  devem ser verificados antes da integração.
- O sistema pode sinalizar FAULT durante a espera
  pela primeira medição válida.
- A eficácia do dispositivo como tecnologia assistiva
  ainda não foi validada experimentalmente.

O projeto constitui um protótipo acadêmico e não deve
ser utilizado como recurso único de segurança ou
mobilidade sem validação apropriada.

## 19. Estado atual do desenvolvimento

### Firmware

- [x] Arquitetura modular.
- [x] Drivers GPIO e RCC.
- [x] Temporização por SysTick.
- [x] Temporização por TIM2.
- [x] Driver HC-SR04.
- [x] Controle dos alertas.
- [x] Leitura dos botões.
- [x] Comunicação USART1.
- [x] Recepção por interrupção.
- [x] Buffer circular.
- [x] Aplicação principal.
- [x] Tratamento de falhas.
- [x] Compilação completa.
- [x] Testes unitários.
- [x] Integração dos testes ao Makefile.
- [x] Verificação do consumo de memória.
- [x] Verificação dos símbolos.
- [x] Revisão de compatibilidade com os esquemáticos.
- [ ] Gravação e validação física do firmware.
- [ ] Depuração no microcontrolador.

### Integração hardware e software

- [ ] Verificação elétrica da PCB montada.
- [ ] Teste físico dos LEDs.
- [ ] Teste físico dos botões.
- [ ] Teste físico do sensor HC-SR04.
- [ ] Teste físico do buzzer.
- [ ] Teste físico do motor vibratório.
- [ ] Teste da comunicação com o CP2102.
- [ ] Validação integrada do sistema.
- [ ] Avaliação dos critérios de sucesso do projeto.

## 20. Possíveis melhorias futuras

- Implementação da medição ultrassônica não bloqueante.
- Utilização de Input Capture para medir o sinal ECHO.
- Aprimoramento do tratamento de ausência de eco.
- Ajuste configurável das faixas de distância.
- Monitoramento do estado da alimentação.
- Ampliação dos testes de integração.
- Avaliação experimental da precisão das medições.
- Validação de usabilidade e acessibilidade.

## 21. Créditos

Projeto desenvolvido no contexto da disciplina
Sistemas Embarcados I, da Universidade Federal
de Uberlândia (UFU).

A estrutura inicial do firmware é baseada nos materiais
didáticos disponibilizados pelo professor
Daniel P. Carvalho.

Os créditos e avisos de autoria presentes nos
arquivos-fonte originais foram preservados.

A arquitetura foi adaptada e ampliada para o
desenvolvimento do Sistema Embarcado de Detecção
de Obstáculos com Alertas Sonoros e Vibrotáteis.

## 22. Status do projeto

**Firmware implementado, compilado e aprovado nos testes
unitários. Validação física pendente.**
