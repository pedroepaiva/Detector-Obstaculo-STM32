# Sistema Embarcado de Detecção de Obstáculos com Alertas Sonoros e Vibrotáteis

**Disciplina:** Sistemas Embarcados I — FEELT/UFU  
**Autor:** Pedro Emílio de Paula Paiva  
**Professor:** Daniel Pereira de Carvalho  
**Revisão:** REV1 — dezembro de 2026  
**Modalidade:** Trabalho individual

## 1. Apresentação

O projeto propõe um sistema embarcado de detecção de obstáculos com o STM32F411CEU6, utilizando o sensor ultrassônico HC-SR04 para medir distâncias. A aplicação classifica a proximidade do obstáculo e aciona alertas luminosos, sonoros e vibrotáteis. A comunicação UART permite monitorar o estado do sistema e receber comandos de um computador, por meio do conversor USB-UART CP2102.

O objetivo acadêmico é integrar projeto elétrico, layout de PCB, programação por registradores, comunicação serial e validação. O dispositivo possui caráter educacional e não foi validado para uso como equipamento de segurança ou auxílio à mobilidade.

### Estado do projeto

- Esquemático, layout e documentação técnica da REV1 elaborados.
- PCB de duas camadas fabricada e recebida; montagem definitiva não concluída.
- Firmware implementado e compilado com GCC ARM e Makefile.
- Seis módulos de testes unitários aprovados no computador.
- Black Pill e CP2102 com conectores soldados; CP2102 submetido a verificações preliminares de continuidade e isolamento.
- ST-Link reconhecido pelo Windows e pelo WSL; validação integral da gravação, depuração e operação física não documentada neste README.
- Validação experimental integrada e captura instrumental da UART ainda pendentes.

## 2. Arquitetura e funcionamento

```mermaid
flowchart LR
    F[Alimentação 5 V] --> MCU[Black Pill STM32F411]
    F --> S[HC-SR04]
    F --> B[Buzzer 5 V]
    F --> R[AMS1117-ADJ: 3 V]
    R --> M[Motor vibratório]
    MCU -->|TRIG| S
    S -->|ECHO via divisor| MCU
    BT[Dois botões] --> MCU
    MCU --> L[Três LEDs]
    MCU --> Q1[MOSFET Q1]
    Q1 -->|Acionamento| M
    MCU --> Q2[MOSFET Q2]
    Q2 -->|Acionamento| B
    MCU <-->|USART1| U[CP2102]
    U <-->|USB| PC[Computador]
    ST[ST-Link] <-->|SWD| MCU
```

O firmware inicia com monitoramento desativado e modo de alerta `BOTH`. Com o monitoramento ativo, o STM32 realiza medições ultrassônicas, classifica a distância e atualiza os alertas. Os botões e os comandos UART permitem alterar o funcionamento do sistema.

| Estado | Distância válida | LED | Alertas habilitados |
| --- | --- | --- | --- |
| SAFE | > 50 cm | Verde | Desligados |
| WARNING | > 20 cm e ≤ 50 cm | Amarelo | Intermitência lenta |
| DANGER | ≤ 20 cm | Vermelho | Intermitência rápida |
| FAULT | Leitura inválida ou timeout | Amarelo intermitente | Padrão de falha |
| OFF | Monitoramento desativado | Desligados | Desligados |

Os modos `SOUND`, `VIBRATION` e `BOTH` determinam quais atuadores são habilitados. As faixas e temporizações são parâmetros implementados no código, não resultados de medições físicas.

## 3. Hardware

### 3.1 Plataforma

O STM32F411CEU6 (ARM Cortex-M4, 512 KiB Flash e 128 KiB SRAM) foi escolhido pela disponibilidade do módulo Black Pill, custo acessível, quantidade de GPIOs, temporizadores, USART e interface SWD. O firmware utiliza como referência o oscilador interno HSI de 16 MHz. O módulo integra o circuito básico do microcontrolador; a PCB própria realiza a conexão e o condicionamento dos periféricos.

### 3.2 Mapeamento de pinos

| Pino | Função | Direção / nível | Conexão |
| --- | --- | --- | --- |
| PA0 | LED verde | Saída, 3,3 V | R3 / D1 |
| PA1 | LED amarelo | Saída, 3,3 V | R4 / D2 |
| PA2 | LED vermelho | Saída, 3,3 V | R5 / D3 |
| PB0 | HC_TRIG | Saída, 3,3 V | J1.2 |
| PB1 | HC_ECHO | Entrada, divisor para 3,21 V nominal | J1.3 |
| PB5 | MOTOR_CTRL | Saída, 3,3 V | Q1 / J2 |
| PB6 | BUZZER_CTRL | Saída, 3,3 V | Q2 / BZ1 |
| PB7 | BTN_MONITOR | Entrada pull-up, ativa em zero | SW1 |
| PB8 | BTN_MODO | Entrada pull-up, ativa em zero | SW2 |
| PA9 | USART1_TX | Saída AF7, 3,3 V | J3.1 / RX CP2102 |
| PA10 | USART1_RX | Entrada AF7, 3,3 V | J3.2 / TX CP2102 |
| GND | Referência comum | 0 V | J1.4 / J3.3 / retornos |

### 3.3 Dimensionamento elétrico

- **Sensor:** HC-SR04 alimentado com 5 V. O divisor R1 = 10 kΩ e R2 = 18 kΩ reduz nominalmente o ECHO de 5 V para 3,2143 V.
- **LEDs:** R3, R4 e R5 de 470 Ω limitam a corrente dos LEDs.
- **Botões:** entradas com pull-up interno e debounce de 50 ms por software.
- **Atuadores:** dois MOSFETs AO3400A em chaveamento low-side, resistores de gate de 100 Ω, pull-down de 100 kΩ e diodos Schottky 1N5819 de roda livre.
- **Regulador do motor:** AMS1117-ADJ com R10 = 120 Ω e R11 + R12 = 150 Ω + 18 Ω, saída nominal calculada de 3,0092 V. Capacitores de 10 µF, 47 µF e 100 nF.
- **Consumo estimado:** 185,47 mA em regime e 305,47 mA na partida, conforme hipóteses do memorial de cálculos. Esses valores não foram medidos. A estabilidade do regulador, a corrente de partida e as tensões reais precisam ser validadas.

Não foi identificado fusível ou TVS dedicado na REV1. A primeira energização da placa montada deve ser realizada com limitação de corrente e verificação das redes de alimentação.

### 3.4 PCB

O layout foi desenvolvido no Altium Designer, com dimensão projetada de 80 × 60 mm, duas camadas de cobre e plano de terra na camada inferior. A documentação prevê espaçamento de 0,30 mm, trilhas gerais de 0,30 mm e trilhas de alimentação/motor de pelo menos 0,50 mm.

- ERC: compilação do esquemático sem erros registrados.
- DRC: 0 advertências e 0 violações nas regras configuradas.
- Arquivos CAD, Gerbers, furação, contorno da placa e documentação de fabricação gerados.
- A PCB recebida não possui metalização dos furos; as interligações entre camadas devem ser realizadas manualmente durante a montagem e verificadas por continuidade.

![Vista 3D superior da REV1](docs/PCB_3D_Top.png)

![Vista 3D inferior da REV1](docs/PCB_3D_Bot.png)

## 4. Firmware

O firmware foi desenvolvido em C, com acesso direto aos registradores, sem STM32CubeMX ou HAL da ST. A pasta `hal/` contém abstrações próprias, organizadas a partir da arquitetura didática disponibilizada pelo professor.

| Camada | Responsabilidade |
| --- | --- |
| `armv7m/` | Operações de registradores, NVIC e SysTick |
| `stm32/` | Drivers GPIO, RCC, TIM2 e USART1 |
| `bsp/` | Mapa de pinos e parâmetros específicos da Black Pill |
| `hal/` | GPIO digital, delay, botões, sensor e alertas |
| `app/` | Lógica do detector, comandos UART e telemetria |
| `tests/` | Testes unitários no computador |
| `startup.c` e linker script | Vetores, inicialização e organização de memória |

O `main.c` inicializa o SysTick, chama `setup()` e executa `loop()` continuamente. O RCC habilita os clocks dos periféricos; o GPIO utiliza MODER, PUPDR, AFR, IDR e BSRR. O SysTick fornece a base de 1 ms; o TIM2 utiliza prescaler 15 para obter um contador nominal de 1 MHz. A recepção da USART1 utiliza interrupção e buffer circular de 128 posições.

### Medição da distância

O HC-SR04 recebe um pulso TRIG de 12 µs. A duração do ECHO é medida por polling com referência do TIM2 e timeout de 30 ms em cada espera. Considerando a velocidade do som de 343 m/s, a distância é calculada em milímetros mediante aritmética inteira:

```text
distancia_mm = (tempo_us × 343 + 1000) / 2000
```

O firmware aceita distâncias de 20 a 4000 mm, com intervalo nominal de 100 ms entre medições. Leituras inválidas levam ao estado de falha, e não ao estado seguro.

## 5. Comunicação UART

A USART1 opera em 115200 bit/s, 8 bits de dados, sem paridade e 1 stop bit (8N1), sem endereçamento de barramento. Um quadro contém 1 start bit, 8 bits de dados e 1 stop bit. A duração nominal de um bit é 8,6806 µs; a de um quadro é 86,8056 µs. São valores calculados, ainda não medidos com analisador lógico ou osciloscópio.

| CP2102 | Black Pill |
| --- | --- |
| RXI | PA9 (TX) |
| TXD | PA10 (RX) |
| GND | GND |

As alimentações do CP2102 não devem ser interligadas às da Black Pill quando ambos forem alimentados separadamente. O GND deve ser comum.

| Comando | Função |
| --- | --- |
| `ON` / `OFF` | Ativa / desativa o monitoramento |
| `SOUND` | Seleciona alerta sonoro |
| `VIBRATION` | Seleciona alerta vibratório |
| `BOTH` | Seleciona os dois alertas |
| `STATUS` | Consulta o estado atual |
| `HELP` | Exibe os comandos disponíveis |

Os comandos são ASCII, terminados por CR ou LF. Com o monitoramento ativo, a telemetria é enviada nominalmente a cada 500 ms.

Exemplo ilustrativo do formato de mensagem (não é captura experimental):

```text
MONITOR: ON | DIST: 65.0 cm | STATUS: SAFE | MODE: BOTH
```

## 6. Reprodução do firmware

### Dependências

- GCC ARM (`arm-none-eabi-gcc`), GNU Make, GCC nativo (testes), OpenOCD e GDB compatível com ARM.
- ST-Link V2, Black Pill STM32F411CEU6 e conexão SWD para gravação e depuração.
- Ambiente Linux ou WSL 2 (com USBIPD-WIN configurado para acesso ao ST-Link).

Em Ubuntu:

```bash
sudo apt update
sudo apt install git make gcc gcc-arm-none-eabi binutils-arm-none-eabi openocd gdb-multiarch usbutils
```

### Compilação e testes

```bash
git clone https://github.com/pedroepaiva/Detector-Obstaculo-STM32.git
cd Detector-Obstaculo-STM32/firmware
make -B
make size
make symbols
make test
```

A compilação gera `detector_obstaculos.elf`, `detector_obstaculos.bin` e `detector_obstaculos.map`. Na compilação registrada, `make size` apresentou 8048 bytes em `text`, 4 em `data` e 256 em `bss` (os valores podem variar conforme a versão do código e da toolchain).

### Gravação pelo ST-Link

Com a Black Pill alimentada por uma única fonte adequada, conectar SWDIO (DIO), SWCLK (SCK) e GND ao ST-Link. Quando o adaptador fornece alimentação de 3,3 V, ela pode ser utilizada para a placa isolada, sem alimentação simultânea via USB-C. Verificar a pinagem e a alimentação do adaptador antes de conectar.

No Windows com WSL 2, conectar o ST-Link, abrir o Ubuntu e, no PowerShell com permissão administrativa para o compartilhamento, executar:

```powershell
usbipd list
usbipd bind --busid <BUSID>
usbipd attach --wsl --busid <BUSID>
```

Substituir `<BUSID>` pelo identificador exibido por `usbipd list`. No Ubuntu, executar `lsusb` para confirmar o reconhecimento do ST-Link.

Na pasta `firmware/`:

```bash
make flash
```

Caso seja necessário reduzir a velocidade da interface SWD:

```bash
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "adapter speed 100" -c "program detector_obstaculos.elf verify reset exit"
```

O procedimento deve finalizar com a confirmação da verificação da gravação. O reconhecimento por `lsusb` isoladamente não comprova que o firmware foi gravado.

### Depuração (roteiro previsto)

Em um terminal, iniciar:

```bash
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "adapter speed 100"
```

Em outro terminal, na pasta `firmware/`:

```bash
gdb-multiarch detector_obstaculos.elf
```

No GDB, após conectar ao alvo:

```gdb
target remote localhost:3333
monitor reset halt
break loop
continue
print g_millis
print monitor_ativo
print distancia_mm
x/wx 0x40020000
x/wx 0x40011008
```

Os dois últimos comandos leem GPIOA_MODER e USART1_BRR, respectivamente. A sessão deve ser registrada com evidências reais; este roteiro não representa uma depuração já realizada.

## 7. Validação e resultados

### Testes realizados

A execução de `make test` em ambiente host, registrada em 15/12/2026, aprovou os seis módulos:

| Módulo | Cobertura | Resultado |
| --- | --- | --- |
| Regops | Operações de registradores | Aprovado |
| Delay | Ticks, espera e overflow | Aprovado |
| Alertas | Faixas, modos, falhas e temporização | Aprovado (12 grupos) |
| Botões | Debounce e eventos | Aprovado (13 grupos) |
| HC-SR04 | Conversão de distância e timeouts | Aprovado (14 grupos) |
| USART1 | Inicialização, buffer circular, erros e transmissão | Aprovado (18 grupos) |

Exemplos de resultados de conversão de distância em testes com ECHO simulado:

| ECHO simulado (µs) | Distância esperada (mm) | Distância obtida (mm) |
| ---: | ---: | ---: |
| 117 | 20 | 20 |
| 1000 | 172 | 172 |
| 2000 | 343 | 343 |
| 5000 | 858 | 858 |
| 10000 | 1715 | 1715 |
| 23324 | 4000 | 4000 |

Esses testes utilizaram dependências simuladas no computador. Portanto, não caracterizam medições físicas do sensor, níveis elétricos ou temporização real da UART.

### Plano de validação experimental

| Ensaio | Critério previsto | Situação |
| --- | --- | --- |
| Alimentação e continuidade da PCB | Tensões nominais, ausência de curtos e continuidade entre camadas | Pendente |
| Gravação e depuração SWD | Verificação da Flash, breakpoint, variáveis e registradores | Evidência não consolidada |
| Botões | Um evento por pressionamento | Pendente no circuito integrado |
| HC-SR04 | Comparação com referência; erro absoluto ≤ 2 cm de 10 a 100 cm | Pendente |
| LEDs e atuadores | Alertas correspondentes às faixas e ao modo selecionado | Pendente |
| USART1 | Comunicação real com PC e captura 8N1 a 115200 bit/s | Pendente |
| Integração | Sensor, GPIO, alertas e UART operando em conjunto | Pendente |

A montagem definitiva não foi concluída, de modo que a validação experimental do sistema permanece parcial. A PCB fabricada, o build e os testes unitários demonstram etapas distintas do desenvolvimento, mas não comprovam o funcionamento completo do protótipo.

## 8. Organização do repositório e documentação

```text
Detector-Obstaculo-STM32/
├── docs/       Documentos técnicos e imagens
├── firmware/   Código-fonte, Makefile e testes unitários
├── hardware/   Projeto Altium e arquivos de fabricação
├── testes/     Registros e evidências de testes
└── README.md
```

Documentação REV1:

- [Esquemático](docs/Esquematico_REV1.pdf)
- [Layout](docs/Layout_REV1.pdf)
- [Memorial de cálculos](docs/Memorial_de_Calculos_REV1.pdf)
- [BOM](docs/BOM_REV1_Final.xlsx)
- [Registro ERC](docs/ERC_REV1.png)
- [Relatório DRC](docs/DRC_REV1.pdf)
- [Firmware](firmware/)
- [Arquivos de hardware e fabricação](hardware/)
- [Evidências de testes](testes/)

## 9. Contribuição individual

| Frente | Responsabilidade do autor |
| --- | --- |
| Hardware | Seleção dos componentes, dimensionamento, esquemático, footprints, layout, ERC/DRC e fabricação da PCB |
| Firmware | Adaptação da base didática, implementação dos drivers, mapeamento dos pinos, aplicação e testes unitários |
| Validação e documentação | Plano de testes, verificações CAD, testes de software, organização do GitHub e elaboração do relatório |

O trabalho foi desenvolvido individualmente. A arquitetura e os arquivos provenientes das atividades da disciplina mantêm os créditos ao professor Daniel Pereira de Carvalho.

## 10. Conclusão

A REV1 consolidou o projeto elétrico, o layout de duas camadas, a fabricação da PCB e o firmware modular com GPIO, temporização e comunicação UART. A compilação e os testes unitários foram concluídos com sucesso. Permanecem como próximas etapas a montagem, a confirmação da operação no alvo e a validação física e instrumental integrada, necessárias para demonstrar o funcionamento completo do sistema.
