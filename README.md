
# Sistema Embarcado de Detecção de Obstáculos com Alertas Sonoros e Vibrotáteis

**Instituição:** Universidade Federal de Uberlândia (UFU) — FEELT  
**Disciplina:** Sistemas Embarcados I  
**Professor:** Daniel Pereira de Carvalho  
**Autor:** Pedro Emílio de Paula Paiva  
**Modalidade:** Trabalho individual  
**Revisão:** REV1  
**Última atualização:** 15/12/2026

---

## 1. Apresentação do projeto

O projeto consiste no desenvolvimento de um protótipo educacional de tecnologia assistiva baseado no microcontrolador STM32F411CEU6, capaz de detectar obstáculos por meio de um sensor ultrassônico HC-SR04 e fornecer alertas luminosos, sonoros e vibrotáteis.

O sistema integra hardware próprio, firmware desenvolvido em linguagem C por acesso direto aos registradores e comunicação UART bidirecional com um computador.

O trabalho abrange as etapas de planejamento, projeto elétrico, desenvolvimento de PCB, implementação do firmware, testes unitários e documentação técnica.

## 2. Objetivos

- Desenvolver um sistema embarcado baseado na família STM32.
- Projetar o esquemático completo e uma PCB de duas camadas.
- Configurar GPIO, temporizadores e USART por registradores.
- Implementar a medição de distância por ultrassom.
- Acionar alertas conforme a proximidade de obstáculos.
- Implementar comunicação serial bidirecional.
- Desenvolver firmware modular e testes unitários.
- Documentar os resultados e as limitações do projeto.

## 3. Arquitetura do sistema

```mermaid
flowchart TD
    F["Alimentação 5 V"] --> STM["STM32F411 Black Pill"]
    F --> HC["HC-SR04"]
    F --> BUZ["Buzzer 5 V"]
    F --> REG["Regulador 3 V"]
    REG --> MOT["Motor vibratório"]
    STM -->|TRIG| HC
    HC -->|ECHO / Divisor resistivo| STM
    BTN["Dois botões"] --> STM
    STM --> LED["LEDs verde, amarelo e vermelho"]
    STM --> Q1["MOSFET Q1"]
    STM --> Q2["MOSFET Q2"]
    Q1 --> MOT
    Q2 --> BUZ
    STM <-->|USART1| CP["CP2102"]
    CP <--> PC["Computador"]
    SWD["ST-Link / SWD"] <--> STM
```

## 4. Hardware

O hardware foi desenvolvido no Altium Designer, utilizando uma placa Black Pill STM32F411CEU6 integrada a uma PCB própria.

### 4.1 Componentes principais

| Componente | Função |
|---|---|
| STM32F411CEU6 | Processamento e controle |
| HC-SR04 | Medição de distância |
| LEDs | Sinalização visual |
| Buzzer ativo 5 V | Alerta sonoro |
| Motor vibratório 3 V | Alerta tátil |
| Dois botões táteis | Controle do monitoramento e modo |
| AO3400A | Acionamento das cargas |
| AMS1117 ajustável | Regulação da alimentação do motor |
| CP2102 | Comunicação USB-UART |
| ST-Link | Programação e depuração SWD |

### 4.2 Mapeamento dos pinos

| Pino STM32 | Função | Configuração |
|---|---|---|
| PA0 | LED verde | Saída digital |
| PA1 | LED amarelo | Saída digital |
| PA2 | LED vermelho | Saída digital |
| PB0 | TRIG do HC-SR04 | Saída digital |
| PB1 | ECHO do HC-SR04 | Entrada digital protegida por divisor |
| PB5 | Motor vibratório | Saída digital |
| PB6 | Buzzer | Saída digital |
| PB7 | Botão de monitoramento | Entrada com pull-up |
| PB8 | Botão de modo | Entrada com pull-up |
| PA9 | USART1 TX | Função alternativa AF7 |
| PA10 | USART1 RX | Função alternativa AF7 |

Os sinais lógicos do microcontrolador operam em 3,3 V. O divisor resistivo do sinal ECHO utiliza resistores de 10 kΩ e 18 kΩ para reduzir a tensão nominal de 5 V para aproximadamente 3,21 V.

### 4.3 Projeto da PCB

| Característica | Especificação |
|---|---|
| Dimensões | 80 × 60 mm |
| Número de camadas | 2 |
| Substrato previsto | FR-4 |
| Espessura nominal | 1,6 mm |
| Clearance elétrico | 0,30 mm |
| Largura mínima geral | 0,30 mm |
| Plano de terra | Bottom Layer |
| Furos de fixação | 4 × 3,2 mm |
| DRC | Zero violações nas regras verificadas |

#### Visualização superior

![PCB superior](docs/PCB_3D_Top.png)

#### Visualização inferior

![PCB inferior](docs/PCB_3D_Bot.png)

### 4.4 Fabricação

A PCB REV1 foi enviada para fabricação, com orçamento aprovado de R$ 71,88.

A fabricação contratada não inclui metalização dos furos. Portanto, a montagem exige atenção às conexões entre as duas faces e posterior verificação de continuidade elétrica.

A aprovação das regras do CAD não substitui a validação elétrica da placa fabricada.

## 5. Firmware

O firmware foi implementado em C, utilizando acesso direto aos registradores do STM32, sem STM32Cube HAL ou CubeMX para configuração dos periféricos obrigatórios.

### 5.1 Periféricos utilizados

- RCC: habilitação dos clocks.
- GPIO: leitura e acionamento dos dispositivos.
- SysTick: referência temporal em milissegundos.
- TIM2: temporização em microssegundos.
- USART1: comunicação serial.
- NVIC: gerenciamento de interrupções.

### 5.2 Arquitetura do firmware

| Diretório | Responsabilidade |
|---|---|
| app/ | Lógica principal da aplicação |
| armv7m/ | Recursos da arquitetura ARM |
| bsp/ | Configuração e mapeamento da placa |
| hal/ | Abstrações próprias de hardware |
| stm32/ | Drivers dos periféricos STM32 |
| tests/ | Testes unitários |

A camada hal/ contém abstrações próprias e não corresponde à biblioteca STM32Cube HAL.

A estrutura didática utilizada como base mantém as atribuições originais presentes nos arquivos-fonte.

### 5.3 Medição de distância

A distância é calculada a partir do tempo de propagação do pulso ultrassônico:

$$
d = \frac{v \cdot t}{2}
$$

Considerando a velocidade nominal do som de 343 m/s, o firmware calcula a distância em milímetros utilizando o tempo medido pelo TIM2.

| Parâmetro | Valor |
|---|---|
| Clock nominal | 16 MHz |
| Frequência do TIM2 | 1 MHz |
| Pulso TRIG | 12 µs |
| Timeout de cada espera do ECHO | 30 ms |
| Intervalo nominal de medição | 100 ms |
| Faixa válida | 2 a 400 cm |
| Debounce dos botões | 50 ms |

### 5.4 Estados de funcionamento

| Estado | Distância válida | LED | Alertas selecionados |
|---|---|---|---|
| SAFE | Acima de 50 cm | Verde | Desligados |
| WARNING | Acima de 20 até 50 cm | Amarelo | Intermitência lenta |
| DANGER | Até 20 cm | Vermelho | Intermitência rápida |
| FAULT | Medição inválida | Amarelo intermitente | Padrão de falha |
| OFF | Monitoramento desativado | Desligado | Desligados |

O sistema permite selecionar três modos de alerta:

- SOUND: sonoro.
- VIBRATION: vibratório.
- BOTH: sonoro e vibratório.

## 6. Comunicação UART

A comunicação foi implementada por meio da USART1, com transmissão por polling e recepção por interrupção.

| Parâmetro | Configuração |
|---|---|
| Interface | USART1 |
| Baud rate | 115200 bit/s |
| Bits de dados | 8 |
| Paridade | Nenhuma |
| Stop bits | 1 |
| Controle de fluxo | Nenhum |
| Buffer circular de recepção | 128 posições |
| Intervalo nominal de telemetria | 500 ms |

### 6.1 Comandos implementados

| Comando | Função |
|---|---|
| ON | Ativar monitoramento |
| OFF | Desativar monitoramento |
| SOUND | Selecionar alerta sonoro |
| VIBRATION | Selecionar alerta vibratório |
| BOTH | Selecionar ambos os alertas |
| STATUS | Solicitar estado do sistema |
| HELP | Exibir comandos disponíveis |

Exemplo teórico de mensagem gerada pelo firmware:

```text
MONITOR: ON | DIST: 65.0 cm | STATUS: SAFE | MODE: BOTH
```

O exemplo representa o formato implementado no código, não uma captura experimental.

## 7. Compilação e gravação

### 7.1 Ferramentas necessárias

- WSL/Ubuntu ou ambiente Linux equivalente.
- arm-none-eabi-gcc.
- GNU Make.
- GCC para testes unitários em computador.
- OpenOCD.
- GDB para ARM.
- ST-Link.

### 7.2 Compilação

Na raiz do repositório:

```bash
cd firmware
make
```

### 7.3 Testes unitários

```bash
make test
```

Para forçar a recompilação dos testes:

```bash
make -B test
```

### 7.4 Gravação

Com o ST-Link conectado pela interface SWD:

```bash
make flash
```

A rotina de gravação utiliza OpenOCD. A gravação bem-sucedida no microcontrolador não foi confirmada até a entrega acadêmica.

### 7.5 Consumo de memória

```bash
make size
```

## 8. Resultados e validação

### 8.1 Verificação do hardware

- Compilação do esquemático sem erros registrados.
- DRC com zero advertências e zero violações nas regras verificadas.
- Geração dos Gerbers e arquivos de furação.
- Inspeção das visualizações 3D.
- Conferência dimensional dos footprints selecionados.
- Verificação preliminar de continuidade da Black Pill.

### 8.2 Testes unitários do firmware

Os seis módulos de testes foram recompilados e executados com sucesso em ambiente de computador.

| Módulo | Resultado |
|---|---|
| Operações com registradores | Aprovado |
| Delay | Aprovado |
| Alertas | Aprovado |
| Botões e debounce | Aprovado |
| HC-SR04 | Aprovado |
| USART1 | Aprovado |

**Resultado: 6 de 6 módulos aprovados.**

O registro completo está disponível no arquivo:

[Resultados dos testes unitários](docs/Resultados_Testes_Firmware_REV1.txt)

Esses testes validam aspectos da implementação de software, mas não comprovam o funcionamento físico dos periféricos.

### 8.3 Limitações experimentais

Durante a etapa de integração, não foi possível concluir a gravação do firmware na Black Pill dentro do prazo acadêmico.

Consequentemente, permaneceram não concluídos:

- Validação integrada do hardware e firmware.
- Medições físicas de distância.
- Testes dos alertas no protótipo.
- Capturas da comunicação UART por analisador lógico ou osciloscópio.
- Demonstração de depuração com GDB/OpenOCD.

A causa da falha de gravação não foi definitivamente identificada.

## 9. Documentação técnica

| Documento | Arquivo |
|---|---|
| Relatório técnico final | [PDF](docs/Relatorio_Tecnico_REV1_Final.pdf) |
| Relatório editável | [DOCX](docs/Relatorio_Tecnico_REV1_Final.docx) |
| Memorial de cálculos | [PDF](docs/Memorial_de_Calculos_REV1.pdf) |
| Esquemático completo | [PDF](docs/Esquematico_REV1.pdf) |
| Layout da PCB | [PDF](docs/Layout_REV1.pdf) |
| Lista de materiais — BOM | [XLSX](docs/BOM_REV1_Final.xlsx) |
| Relatório DRC | [PDF](docs/DRC_REV1.pdf) |
| Evidência ERC | [PNG](docs/ERC_REV1.png) |
| Visualização 3D superior | [PNG](docs/PCB_3D_Top.png) |
| Visualização 3D inferior | [PNG](docs/PCB_3D_Bot.png) |
| Testes unitários | [TXT](docs/Resultados_Testes_Firmware_REV1.txt) |

## 10. Organização do repositório

```text
Detector-Obstaculo-STM32/
├── hardware/
│   ├── Altium/
│   └── Fabricacao/
├── firmware/
│   ├── app/
│   ├── armv7m/
│   ├── bsp/
│   ├── hal/
│   ├── stm32/
│   ├── tests/
│   ├── main.c
│   ├── startup.c
│   ├── stm32f411-flash.ld
│   ├── Makefile
│   └── README.md
├── docs/
├── testes/
├── .gitignore
└── README.md
```

## 11. Atendimento aos requisitos da disciplina

| Requisito | Situação |
|---|---|
| Plataforma STM32 | Selecionada e documentada |
| Esquemático | Concluído |
| PCB própria de duas camadas | Concluída no CAD |
| ERC e DRC | Realizados |
| Gerbers e BOM | Concluídos |
| GPIO por registradores | Implementado |
| UART por registradores | Implementada |
| Firmware modular | Implementado |
| Temporizadores | Implementados |
| Recepção UART por interrupção | Implementada |
| Testes unitários | Seis módulos aprovados |
| Relatório técnico | Concluído |
| Fabricação | Solicitada |
| Integração física | Não validada |
| Validação instrumental | Não realizada |
| Depuração no alvo | Não demonstrada |

## 12. Contribuição individual

O trabalho foi desenvolvido individualmente por Pedro Emílio de Paula Paiva, responsável por:

- Planejamento e definição do projeto.
- Seleção e dimensionamento dos componentes.
- Desenvolvimento do esquemático e da PCB.
- Preparação dos arquivos de fabricação.
- Desenvolvimento e adaptação do firmware.
- Verificações CAD e testes de software.
- Elaboração do memorial de cálculos e relatório técnico.
- Organização e versionamento do repositório.

## 13. Referências técnicas

- [Datasheet STM32F411](https://www.st.com/resource/en/datasheet/stm32f411ce.pdf)
- [Documentação STM32F411 — STMicroelectronics](https://www.st.com/en/microcontrollers-microprocessors/stm32f411/documentation.html)
- [Datasheet HC-SR04](https://www.mouser.com/datasheet/2/813/HCSR04-2307007.pdf)
- [Datasheet AO3400A](https://www.aosmd.com/sites/default/files/res/datasheets/AO3400A.pdf)

As demais referências e os cálculos de dimensionamento encontram-se no memorial de cálculos.

## 14. Considerações finais

O projeto resultou no desenvolvimento de um hardware próprio de duas camadas, firmware modular por registradores e documentação técnica completa das etapas realizadas.

As verificações do CAD e os testes unitários apresentaram resultados positivos. Entretanto, a dificuldade de gravação no STM32 impediu a conclusão da validação experimental.

O projeto apresenta, portanto, resultados parciais de validação e possibilidades de continuidade para montagem, integração e testes físicos.

Trata-se de um protótipo acadêmico e demonstrativo, não certificado para utilização como dispositivo de segurança ou auxílio autônomo à mobilidade.
