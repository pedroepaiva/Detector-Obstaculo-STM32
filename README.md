# Sistema Embarcado de Detecção de Obstáculos com Alertas Sonoros e Vibrotáteis

**Disciplina:** Sistemas Embarcados I  
**Instituição:** Universidade Federal de Uberlândia (UFU) — FEELT  
**Responsável:** Pedro Emílio de Paula Paiva  
**Professor:** Daniel Pereira de Carvalho  
**Data originalmente prevista para entrega:** 14/12/2026  
**Última atualização:** 15/12/2026

**Status atual:** Hardware REV1 concluído no Altium Designer, com ERC sem erros ou advertências e DRC com zero violações nas regras verificadas. PCB enviada para fabricação em 13/12/2026, sem metalização dos furos. Firmware implementado, compilado e aprovado nos seis módulos de testes unitários. Versionamento desta atualização, montagem, gravação e validação física pendentes.

> Protótipo acadêmico de tecnologia assistiva. Não é um dispositivo de segurança certificado e não deve ser utilizado como recurso único de orientação ou mobilidade.

---

## 1. Apresentação do Projeto

### 1.1 Objetivo

Desenvolver um protótipo educacional baseado no STM32F411CEU6, capaz de detectar a proximidade de obstáculos com o sensor ultrassônico HC-SR04 e informar o usuário por meio de alertas luminosos, sonoros e vibratórios. A comunicação UART permite transmitir medições e receber comandos de controle de um computador.

### 1.2 Justificativa

O projeto explora aplicações de sistemas embarcados em tecnologia assistiva e consolida conhecimentos de desenvolvimento de hardware, programação por registradores, comunicação serial, temporizadores, depuração e validação experimental.

### 1.3 Integrante e responsabilidades

O projeto é individual, sob responsabilidade de Pedro Emílio de Paula Paiva.

| Frente | Responsabilidades |
|---|---|
| Hardware | Esquemático, dimensionamento, bibliotecas, footprints, layout da PCB e fabricação |
| Firmware | Drivers, temporizadores, USART1 e lógica da aplicação em C |
| Validação | Testes unitários, montagem, medições, integração e depuração |
| Documentação | Versionamento, histórico, relatório e registro dos resultados |

### 1.4 Diagrama de blocos

```mermaid
flowchart TD
    F["Alimentação 5 V"] --> BP["STM32F411 Black Pill"]
    F --> S["Sensor HC-SR04"]
    F --> Z["Buzzer ativo 5 V"]
    F --> R["AMS1117-ADJ — 3 V nominal"]
    R --> V["Motor vibratório 3 V"]
    BP -->|TRIG| S
    S -->|ECHO via divisor| BP
    B["Dois botões"] --> BP
    BP --> L["Três LEDs"]
    BP --> Q1["MOSFET do motor"]
    BP --> Q2["MOSFET do buzzer"]
    Q1 --> V
    Q2 --> Z
    BP <-->|UART| U["Conversor USB-UART"]
    U <--> PC["Computador"]
    D["ST-Link / SWD"] --> BP
```

O diagrama representa as conexões funcionais previstas no projeto; a alimentação e o funcionamento dos circuitos serão confirmados na bancada.

### 1.5 Funcionamento implementado

O sistema inicia com monitoramento desligado e modo BOTH. Quando ativado, realiza medições periódicas, classifica a distância e atualiza os alertas. A aplicação também processa os botões e os comandos seriais.

| Estado | Condição | LED | Alerta sonoro/vibratório |
|---|---|---|---|
| OFF | Monitoramento desativado | Apagados | Desligado |
| SAFE | Distância válida acima de 50 cm | Verde | Desligado |
| WARNING | Acima de 20 cm até 50 cm | Amarelo | 500 ms ligado / 500 ms desligado |
| DANGER | Distância válida de 2 a 20 cm | Vermelho | 100 ms ligado / 100 ms desligado |
| FAULT | Medição inválida ou indisponível | Amarelo piscando | Dois pulsos de 200 ms, separados por 200 ms, seguidos de 900 ms de pausa |

No estado FAULT, o LED amarelo alterna nominalmente a cada 250 ms. Os intervalos dos alertas dependem da frequência de atualização do loop.

- SW1: ativa ou desativa o monitoramento.
- SW2: alterna entre SOUND, VIBRATION e BOTH.
- Debounce por software: 50 ms.
- Leituras inválidas não são interpretadas como caminho livre.

---

## 2. Desenvolvimento do Hardware

### 2.1 Microcontrolador selecionado

Foi selecionado o STM32F411CEU6, ARM Cortex-M4, integrado ao módulo Black Pill. Possui frequência máxima de 100 MHz, 512 KiB de Flash e 128 KiB de SRAM. O firmware utiliza o clock interno HSI de 16 MHz.

A PCB própria integra o módulo, o sensor e os atuadores. A confirmação formal do atendimento aos requisitos da disciplina quanto ao uso do módulo depende do professor.

### 2.2 Organização do esquemático

O projeto foi desenvolvido no Altium Designer, em sete folhas.

| Folha | Descrição |
|---|---|
| 01_Alimentacao.SchDoc | Organização prevista da alimentação; conexões distribuídas nas outras folhas |
| 02_STM32.SchDoc | Módulo Black Pill |
| 03_Sensor_HCSR04.SchDoc | Sensor e divisor resistivo |
| 04_LEDs.SchDoc | Indicadores luminosos |
| 05_Botoes.SchDoc | Botões de controle |
| 06_Alertas.SchDoc | Motor, buzzer e regulador |
| 07_UART.SchDoc | Comunicação serial |

Projeto Altium: [hardware/Altium/](hardware/Altium/).

### 2.3 Sensor ultrassônico HC-SR04

O sensor é alimentado em 5 V. O sinal ECHO passa por um divisor resistivo formado por R1 = 10 kΩ (série) e R2 = 18 kΩ (para GND).

$$
V_{out}=5\frac{18}{10+18}=3,2143\text{ V}
$$

O valor é nominal; a tensão real deve ser medida na bancada.

### 2.4 Indicadores luminosos

| Componente | Cor | Pino | Modelo de referência no CAD |
|---|---|---|---|
| D1 | Verde | PA0 | 151053GS03000 |
| D2 | Amarelo | PA1 | 151051YS04000 |
| D3 | Vermelho | PA2 | 151051RS11000 |

Cada LED THT utiliza resistor de 470 Ω e acionamento em nível alto. Conferir a polaridade e o encaixe físico antes da soldagem.

### 2.5 Botões de controle

SW1 (PB7) ativa/desativa o monitoramento; SW2 (PB8) seleciona o modo de alerta. Os botões táteis normalmente abertos conectam a entrada ao GND. O firmware habilita pull-up interno e debounce de 50 ms. Os símbolos e footprints personalizados devem ser conferidos na montagem.

### 2.6 Motor vibratório

| Referência | Componente | Função |
|---|---|---|
| Q1 | AO3400A | Chaveamento do motor |
| R6 | 100 Ω | Resistor de gate |
| R7 | 100 kΩ | Pull-down |
| D4 | 1N5819G | Proteção contra transientes indutivos |
| J2 | Conector | Motor nominal de 3 V |
| U2 | AMS1117-ADJ | Regulador ajustável |
| R10 | 120 Ω | Rede de ajuste |
| R11 | 150 Ω | Rede de ajuste |
| R12 | 18 Ω | Rede de ajuste |
| C1 | 10 µF | Capacitor de entrada |
| C2 | 47 µF | Capacitor de saída |
| C3 | 100 nF | Desacoplamento |

O regulador MCP1702 previsto inicialmente foi substituído pelo AMS1117-ADJ na REV1. Considerando referência nominal de 1,25 V e desprezando a corrente ADJ:

$$
V_{out}=1,25\left(1+\frac{150+18}{120}\right)=3,0000\text{ V}
$$

A tensão de saída, a corrente de partida do motor, a estabilidade e a dissipação do regulador devem ser verificadas antes do uso.

O motor previsto é do tipo VibraCall 1027, nominal de 3 V; confirmar o exemplar físico.

### 2.7 Buzzer

O buzzer ativo de 5 V é controlado por PB6 através de Q2 (AO3400A), R8 (100 Ω), R9 (100 kΩ) e D5 (1N5819G). O footprint foi ajustado para o componente de referência TMBI2A05, com diâmetro de 12 mm e espaçamento de terminais de 8 mm.

**Atenção na montagem:** confirmar a polaridade real do buzzer e identificar por continuidade o pad ligado a USB_5V. O terminal positivo deve ser conectado a esse pad e o negativo ao dreno de Q2.

### 2.8 Comunicação UART

O conector J3 de três pinos conecta a USART1 ao CP2102.

| PCB | Adaptador |
|---|---|
| PA9 / TX | RXD |
| PA10 / RX | TXD |
| GND | GND |

Configuração: 115200 bps, 8 bits, sem paridade, 1 stop bit, sem controle de fluxo, níveis lógicos compatíveis com 3,3 V.

J3 utiliza o modelo de referência Würth Elektronik `61300311121`.

| Comando | Função |
|---|---|
| ON | Ativar monitoramento |
| OFF | Desativar monitoramento |
| SOUND | Modo sonoro |
| VIBRATION | Modo vibratório |
| BOTH | Ambos os alertas |
| STATUS | Consultar estado |
| HELP | Listar comandos |

Os comandos são ASCII, terminados por CR ou LF. O sistema informa estado, distância quando válida e modo selecionado. Os limites de distância ainda não são configuráveis pela UART.

### 2.9 Alimentação do sistema

| Rede | Função |
|---|---|
| USB_5V | Sensor, buzzer e entrada do regulador do motor |
| 3V3 | Lógica do STM32 |
| MOTOR_3V | Motor vibratório |
| GND | Referência comum |

A alimentação pela USB da Black Pill é a solução prevista. A capacidade de corrente, as tensões sob carga e a compatibilidade entre as fontes conectadas serão verificadas antes da integração.

Na REV1 os pinos 3V3 do módulo não são interligados externamente; o plano de GND está na Bottom Layer. Com resistência de referência das pontas de 2,5 Ω, foram medidos 2,6 Ω entre os pinos de 5 V, entre os pinos de 3,3 V e entre os pinos GND da Black Pill, indicando continuidade compatível com interligação interna. Isso não comprova capacidade de corrente. Evitar alimentar simultaneamente por fontes distintas sem verificar o circuito do módulo.

### 2.10 Bibliotecas e footprints

Foram utilizadas bibliotecas comerciais e personalizadas para símbolos e footprints. Os arquivos principais incluem:

- `Biblioteca_Detector_STM32.LibPkg`
- `Componentes_Detector_STM32.SchLib`
- `Footprints_Detector_STM32.PcbLib`
- `Biblioteca_Detector_STM32.IntLib`


As bibliotecas externas estão em `hardware/Altium/Bibliotecas_Externas/`. Há modelos personalizados da Black Pill, HC-SR04, botões, resistores axiais e conexões auxiliares.

### 2.11 Verificação do esquemático

Em 12/12/2026, após remoção dos objetos de alimentação isolados, a compilação final apresentou 0 erros e 0 advertências. A comparação esquemático–PCB (ECO) não propôs alterações de conectividade ou componentes; somente duas alterações de regras Supply Nets, não executadas.

### 2.12 PCB REV1 e arquivos de fabricação

| Parâmetro | Especificação de projeto |
|---|---|
| Dimensões | 80 × 60 mm |
| Camadas | 2 |
| Substrato | FR-4 |
| Espessura nominal | 1,6 mm |
| Cobre nominal | 1 oz |
| Largura mínima geral de trilha | 0,30 mm |
| Largura mínima das redes de alimentação e motor | 0,50 mm |
| Clearance elétrico | 0,30 mm |
| Plano de terra | Bottom Layer |
| Vias de GND | Diâmetro 0,80 mm; furo 0,40 mm |
| Fixação | 4 furos não metalizados de 3,20 mm |
| DRC | 0 violações nas regras verificadas |

O layout inclui roteamento nas duas faces, plano de GND, áreas de exclusão de cobre nos furos mecânicos e serigrafia superior. Os Gerbers e NC Drill foram regenerados após a reorganização dos arquivos. O pacote contém seis Gerbers e dois arquivos de furação, com 105 posições de furo (101 originalmente destinadas à metalização e quatro mecânicas).

- [Projeto Altium](hardware/Altium/Detector_Obstaculos_STM32/)
- [Gerbers e furação](hardware/Fabricacao/Gerbers/)
- [Relatórios de validação](hardware/Fabricacao/Relatorios/)
- [Pacote REV1](hardware/Fabricacao/Detector_Obstaculos_STM32_REV1.zip)

### 2.13 Limitação da fabricação contratada

A fabricação contratada em 13/12/2026 prevê uma PCB dupla face **sem metalização dos furos**. A especificação de fabricação difere, portanto, da premissa de continuidade entre camadas utilizada no CAD.

Será necessário identificar todas as transições entre faces e estabelecer continuidade por condutores soldados nas duas faces, inclusive nas vias de GND de Q1 e Q2. Nos componentes passantes e conectores, verificar o acesso aos pads superiores antes de instalar os corpos plásticos e o módulo Black Pill. Quando o acesso for inviável, avaliar uma interligação alternativa antes da montagem.

Antes de energizar a placa, verificar continuidade das redes, isolamento entre alimentações e GND e ausência de curtos. A aprovação ERC/DRC não comprova a continuidade da placa fabricada sem metalização nem o funcionamento físico do protótipo.

---

## 3. Atendimento aos Requisitos do Projeto

### 3.1 Microcontrolador STM32

Black Pill STM32F411CEU6 selecionada e integrada ao esquemático. Montagem e confirmação formal dos requisitos pelo professor pendentes.

### 3.2 Desenvolvimento do esquemático

Sete folhas e bibliotecas desenvolvidas; ERC final sem erros ou advertências conforme registro de 12/12.

### 3.3 Desenvolvimento da PCB

REV1 de 80 × 60 mm, layout, DRC, Gerbers e furação concluídos; fabricação solicitada, montagem pendente. BOM definitiva a consolidar.

### 3.4 Utilização de GPIOs

| Sinal | Pino | Função |
|---|---|---|
| LED_VERDE | PA0 | Saída digital |
| LED_AMARELO | PA1 | Saída digital |
| LED_VERMELHO | PA2 | Saída digital |
| HC_TRIG | PB0 | Disparo do sensor |
| HC_ECHO | PB1 | Entrada digital |
| MOTOR_CTRL | PB5 | Controle do motor |
| BUZZER_CTRL | PB6 | Controle do buzzer |
| BTN_MONITOR | PB7 | Entrada pull-up |
| BTN_MODO | PB8 | Entrada pull-up |
| UART_TX | PA9 | USART1 AF7 |
| UART_RX | PA10 | USART1 AF7 |

Os 11 sinais externos foram conferidos em relação ao firmware. O LED integrado PC13 está reservado.

Drivers GPIO/RCC implementados por registradores, com escrita via BSRR. Validação física pendente.

### 3.5 Barramento de comunicação obrigatório

USART1 implementada por registradores, transmissão por polling e recepção por interrupção com buffer circular. Testes unitários aprovados; comunicação física com CP2102 pendente.

### 3.6 Integração entre hardware e firmware

| Camada | Responsabilidade |
|---|---|
| APP | Monitoramento, comandos e estados |
| HAL | Alertas, botões, HC-SR04, GPIO abstrato e temporização |
| BSP | Mapeamento de pinos |
| STM32 | GPIO, RCC, TIM2 e USART1 |
| ARMv7-M | Primitivas de registradores, SysTick e NVIC |

A estrutura inicial foi baseada no material didático do professor Daniel Pereira de Carvalho, com preservação dos créditos de autoria.

| Recurso | Configuração |
|---|---|
| HSI | 16 MHz |
| SysTick | 1 kHz |
| TIM2 | 1 MHz, contador de 32 bits |
| USART1 | 115200 bps, 8N1 |
| NVIC | IRQ 37, vetor 53 |
| Buffer RX | 128 posições, 127 bytes úteis |
| Aquisição HC-SR04 | Intervalo nominal de 100 ms |
| Telemetria | Intervalo nominal de 500 ms |
| Debounce | 50 ms |

O sensor utiliza pulso TRIG de 12 µs, timeout de 30 ms por etapa de espera e faixa nominal de 20 a 4000 mm. A transmissão UART é por polling e a recepção por interrupção com buffer circular.

A aplicação integra sensor, alertas, botões e UART no software. A integração física ainda não foi validada.

### 3.7 Depuração, testes e documentação

Os testes unitários, compilação e inspeção dos símbolos foram concluídos. Permanecem pendentes medições em bancada, depuração SWD e relatório final. Os critérios e evidências estão na seção 7.

### 3.8 Resumo do atendimento

| Requisito | Evidência | Situação |
|---|---|---|
| 3.1 — STM32 | Black Pill e esquemático | Selecionado |
| 3.2 — Esquemático | Sete folhas e ERC final | Validado |
| 3.3 — PCB | PcbDoc, DRC e Gerbers | REV1 enviada para fabricação |
| 3.4 — GPIO | Drivers por registradores e mapeamento | Implementado |
| 3.5 — UART | USART1, interrupção e testes | Implementado e testado em simulação |
| 3.6 — Integração | Aplicação, Makefile e testes | Integração de software concluída; física pendente |
| 3.7 — Validação | Testes unitários, análise de memória e símbolos | Parcialmente concluída; bancada pendente |

O atendimento integral depende das evidências físicas e da avaliação do professor.

---

## 4. Acompanhamento do Desenvolvimento

### 4.1 Situação geral

**Última atualização:** 15/12/2026.

A REV1 foi concluída, validada no CAD e enviada para fabricação. Os arquivos editáveis, Gerbers, furação e relatórios foram publicados na branch `main`, assim como a estrutura inicial do firmware em commit separado. A implementação completa e os testes unitários foram concluídos localmente; o novo commit ainda será realizado.

### 4.2 Acompanhamento por etapa

| Etapa | Situação |
|---|---|
| Proposta e arquitetura | Concluídas |
| Esquemático e bibliotecas | Desenvolvidos |
| PCB, DRC e Gerbers | Concluídos para REV1 |
| Fabricação | Solicitada |
| Aquisição de componentes | A confirmar integralmente |
| Firmware e testes unitários | Concluídos nesta versão |
| Montagem e testes físicos | Pendentes |
| Gravação e depuração SWD | Pendentes |
| Relatório final | A confirmar |

### 4.3 Diário de desenvolvimento

#### 19/11/2026 — Proposta inicial

- Criação do repositório GitHub; definição do escopo, STM32F411, HC-SR04, alertas, UART, cronograma e critérios de validação.

#### 21 a 24/11/2026 — Desenvolvimento dos esquemáticos

- Criação do projeto Altium e da biblioteca personalizada; símbolos e footprints da Black Pill; circuitos do sensor, divisor ECHO, LEDs e botões; conexões entre folhas.

#### 24 e 25/11/2026 — Circuitos de acionamento e UART

- Circuitos de motor e buzzer, seleção do AO3400A, diodos de proteção, regulador de 3 V, folha UART, conector e validação das conexões.

#### 25 a 28/11/2026 — Revisão dos componentes e documentação

- Pesquisa de bibliotecas comerciais e fornecedores, substituição dos LEDs, revisão dos resistores e footprints, lista de compras, avaliação da USB, organização do CAD, `.gitignore`, publicação dos esquemáticos e README.

#### 09 a 12/12/2026 — Revisão e finalização da PCB

- Revisão de componentes, footprints e alimentação do motor; roteamento, plano GND, vias e fixação; correções de conectividade, furação e serigrafia; DRC com zero violações, inspeção 3D, reorganização e exportação dos arquivos REV1.

#### 13/12/2026 — Fabricação e versionamento

- Aprovação do orçamento de R$ 71,88 para uma PCB sem furos metalizados; commit do hardware REV1 e commit separado da estrutura inicial do firmware; publicação na branch `main`; registro das interligações manuais necessárias.

#### Até 15/12/2026 — Implementação e validação do firmware

- Implementação dos drivers, temporizadores, sensor, botões, alertas, UART com interrupções e aplicação principal.
- Seis módulos de testes unitários aprovados; compilação limpa, análise de memória e símbolos.
- Comparação dos onze sinais externos com o esquemático; atualização da documentação do firmware.

### 4.4 Dificuldades e decisões técnicas

A disponibilidade de footprints e diferenças de pinagem exigiram bibliotecas personalizadas e revisão dimensional. O regulador do motor foi substituído pelo AMS1117 ajustável. A alimentação pela USB depende de verificação sob carga. A fabricação sem metalização exige interligações manuais. O firmware utiliza recepção UART por interrupção para reduzir perdas durante as medições, mas o buffer permanece limitado. Arquivos temporários e de compilação devem permanecer fora do Git.

### 4.5 Próximas etapas

1. Consolidar o inventário e adquirir componentes faltantes.
2. Finalizar `.gitignore`, commit e push do firmware e documentação.
3. Receber e inspecionar a PCB.
4. Planejar e executar interligações entre faces sem metalização.
5. Montar e verificar continuidade e isolamento antes de energizar.
6. Medir tensões, corrente e aquecimento.
7. Gravar o firmware, realizar testes funcionais e depuração SWD.
8. Consolidar BOM, resultados e relatório final.

---

## 5. Lista Preliminar de Componentes

### 5.1 Componentes principais

Lista de referência de uma unidade da REV1; não representa confirmação de estoque ou aquisição de todos os itens.

| Componente | Quantidade |
|---|---:|
| Black Pill STM32F411CEU6 | 1 |
| HC-SR04 | 1 |
| Motor vibratório nominal 3 V | 1 |
| Buzzer ativo 5 V | 1 |
| LEDs verde, amarelo e vermelho | 3 |
| Botões táteis NA | 2 |
| CP2102 ou equivalente | 1 |
| AO3400A | 2 |
| AMS1117-ADJ | 1 |
| 1N5819G | 2 |
| PCB de duas camadas | 1 |

### 5.2 Resistores

| Resistores| Valor | Quantidade |
|---|---|---:|
| R1 | 10 kΩ | 1 |
| R2 | 18 kΩ | 1 |
| R3–R5 | 470 Ω | 3 |
| R6, R8 | 100 Ω | 2 |
| R7, R9 | 100 kΩ | 2 |
| R10 | 120 Ω | 1 |
| R11 | 150 Ω | 1 |
| R12 | 18 Ω | 1 |

Total: 12 resistores.

### 5.3 Capacitores

| Capacitores| Valor | Quantidade |
|---|---|---:|
| C1 | 10 µF | 1 |
| C2 | 47 µF | 1 |
| C3 | 100 nF | 1 |

### 5.4 Conectores e acessórios

conector UART de três pinos, conector do motor, headers da Black Pill e HC-SR04, cabo USB-C, jumpers, protoboard e ST-Link. Também são necessários fio de cobre estanhável para interligações entre faces e quatro conjuntos de parafusos e espaçadores compatíveis com os furos de 3,2 mm. A BOM definitiva e o inventário devem ser conferidos.

### 5.5 Datasheets e referências técnicas

- [STM32F411CEU6 — STMicroelectronics](https://www.st.com/resource/en/datasheet/stm32f411ce.pdf)
- [HC-SR04 — documentação técnica](https://www.mouser.com/datasheet/2/813/HCSR04-2307007.pdf)
- [CP2102N — Silicon Labs](https://www.silabs.com/documents/public/data-sheets/cp2102n-datasheet.pdf)
- [Motor 310-103 — Precision Microdrives (referência preliminar)](https://precisionmicrodrives.com/cdn/catalog_product/89437681-576e-46e1-97cf-5ae185adeb1c/310-103-datasheet.pdf)

Os modelos CP2102N e 310-103 são referências técnicas da proposta inicial, não confirmação dos modelos adquiridos.

---

## 6. Cronograma

A data originalmente prevista para entrega acadêmica foi **14/12/2026**. Não há confirmação de entrega ou prorrogação.

| Período | Atividade | Status em 15/12 |
|---|---|---|
| 16 a 19/11 | Proposta e requisitos | Concluída |
| 19 a 25/11 | Esquemático e validação inicial | Concluída |
| 25 a 30/11 | Revisão de componentes e alimentação | Revisada na REV1 |
| 23 a 30/11 | Testes iniciais de GPIO e periféricos | Validação física pendente |
| 26/11 a 12/12 | PCB, DRC e fabricação | Arquivos concluídos em 12/12 |
| 01 a 15/12 | Firmware | Implementado e testado em simulação |
| 13/12 | Solicitação de fabricação | Concluída |
| 14/12 | Entrega acadêmica originalmente prevista | Não confirmada |
| Após recebimento | Montagem, integração e testes | Pendente |

O fabricante informou prazo de três dias após aprovação. A conclusão física não estava prevista a tempo da data original de entrega. O recebimento efetivo não foi confirmado.

---

## 7. Critérios de Sucesso e Validação

### 7.1 Critérios de aceitação

| Verificação | Critério de aceitação | Evidência prevista | Situação |
|---|---|---|---|
| Alimentação | Tensões dentro das especificações | Multímetro | Pendente |
| Distância | Erro absoluto de até 2 cm entre 10 e 100 cm (meta inicial) | Régua/trena e tabela | Pendente |
| LEDs | Cor correspondente à distância | Teste funcional | Pendente em bancada |
| Motor | Vibração conforme o alerta | Teste funcional | Pendente em bancada |
| Buzzer | Alerta conforme proximidade | Teste funcional | Pendente em bancada |
| Botões | Uma mudança por pressionamento | Teste de debounce | Simulação aprovada |
| UART | Comunicação correta em 115200 8N1 | Terminal serial | Simulação aprovada |
| GPIO e UART | Comandos alteram modos de alerta | Teste de integração | Pendente em bancada |
| Temporizador | Medição consistente do ECHO | Osciloscópio/analisador lógico | Pendente |
| Depuração | Breakpoint e inspeção de registradores | GDB/OpenOCD | Pendente |
| Esquemático | ERC sem erros não justificados | Altium | ERC final sem erros ou advertências |
| PCB | DRC sem erros | Relatório Altium | Aprovado no relatório |

### 7.2 Testes unitários

Em 15/12/2026, os seis módulos foram recompilados e executados pelo comando `make test` após uma compilação limpa.

| Módulo | Grupos contabilizados | Resultado |
|---|---:|---|
| Registradores | Não discriminado | Aprovado |
| Temporização | 6 | Aprovado |
| Alertas | 12 | Aprovado |
| Botões | 13 | Aprovado |
| HC-SR04 | 14 | Aprovado |
| USART1 | 18 | Aprovado |

**Resultado: 6/6 módulos aprovados, com 63 grupos contabilizados além dos testes de registradores.**

Os testes executam o código no computador com simulação de periféricos. Não representam testes físicos nem comprovam cobertura integral do firmware.

### 7.3 Consumo de memória

Resultado de `make size`:

```text
   text    data     bss     dec     hex
   8036       4     256    8296    2068
```

| Memória | Utilização | Capacidade | Percentual |
|---|---:|---:|---:|
| Flash (text + data) | 8040 bytes | 512 KiB | 1,5335% |
| SRAM estática (data + bss) | 260 bytes | 128 KiB | 0,1984% |

O consumo da SRAM não inclui a utilização da pilha em execução.

### 7.4 Compatibilidade e revisão

- Os 11 sinais externos do firmware correspondem ao esquemático.
- A tabela de vetores está localizada em `0x08000000`.
- As rotinas `usart1_handler` e `systick_handler` estão presentes no ELF.
- A PCB apresenta DRC sem violações no relatório conferido.
- Os testes físicos e a confirmação da conectividade final da placa fabricada permanecem pendentes.

---

## 8. Organização do Repositório

### 8.1 Estrutura de diretórios

```text
Detector-Obstaculo-STM32/
├── README.md
├── .gitignore
├── hardware/
│   ├── Altium/
│   │   ├── Detector_Obstaculos_STM32/
│   │   └── Bibliotecas_Externas/
│   └── Fabricacao/
│       ├── Gerbers/
│       ├── Relatorios/
│       └── Detector_Obstaculos_STM32_REV1.zip
├── firmware/
│   ├── app/
│   ├── armv7m/
│   ├── bsp/
│   ├── hal/
│   ├── stm32/
│   ├── tests/
│   │   └── mocks/
│   ├── main.c
│   ├── startup.c
│   ├── stm32f411-flash.ld
│   ├── Makefile
│   └── README.md
├── testes/  (previsto para evidências de bancada)
└── docs/    (previsto para documentação complementar)
```

Estrutura resumida. As pastas de compilação `build/` e `deps/`, executáveis e arquivos temporários devem permanecer fora do versionamento.

### 8.2 Arquivos do Altium

Projeto principal: `hardware/Altium/Detector_Obstaculos_STM32/Detector_Obstaculos_STM32.PrjPcb`. Os sete esquemáticos, PCB e bibliotecas estão no diretório de hardware.

### 8.3 Documentação

`docs/` é destinada a PDFs, BOM, relatórios e documentação final.

### 8.4 Firmware

[Documentação técnica completa do firmware](firmware/README.md), incluindo arquitetura, configuração, compilação, gravação e testes.

### 8.5 Testes

Os testes unitários estão em `firmware/tests/`; `testes/` é destinada a evidências experimentais, capturas de instrumentos e resultados de bancada.

---

## 9. Ferramentas de Desenvolvimento

| Ferramenta | Finalidade |
|---|---|
| Altium Designer | Esquemático, layout e fabricação |
| Visual Studio Code / WSL Ubuntu | Desenvolvimento em C |
| arm-none-eabi-gcc | Compilação ARM |
| GCC nativo | Testes unitários |
| GNU Make | Automação da compilação |
| OpenOCD / GDB / ST-Link | Gravação e depuração SWD |
| Git / GitHub / GitHub Desktop | Controle de versão |

### 9.1 Desenvolvimento do firmware

Firmware em C por registradores. A camada `hal/` é uma abstração própria, não a STM32Cube HAL. A estrutura inicial deriva do material didático do professor Daniel Pereira de Carvalho.

### 9.2 Compilação e testes

A partir da raiz do repositório:

```bash
cd firmware
make
make test
make size
make symbols
```

A compilação gera `detector_obstaculos.elf`, `detector_obstaculos.bin` e `detector_obstaculos.map`.

Para limpar os artefatos:

```bash
make clean
```



### 9.3 Gravação

Após conferir a alimentação e a conexão SWD, executar `make flash` dentro de `firmware/`. Gravação física pendente.

### 9.4 Depuração

GDB/OpenOCD via ST-Link para breakpoints, execução passo a passo, leitura de variáveis e inspeção dos registradores GPIO, USART e temporizadores. Procedimento detalhado no [README do firmware](firmware/README.md); validação física pendente.

---

## 10. Custo Estimado

Estimativa histórica da proposta inicial, não atualizada para os valores de compra:

| Componente | Estimativa inicial |
|---|---:|
| Black Pill STM32F411 | R$ 40–65 |
| HC-SR04 | R$ 8–18 |
| Motor vibratório | R$ 10–25 |
| Buzzer | R$ 3–10 |
| USB-UART | R$ 12–25 |
| LEDs, botões e resistores | R$ 8–18 |
| MOSFETs, diodos, capacitores e conectores | R$ 15–35 |
| **Total estimado de componentes** | **R$ 96–196** |
| Fabricação de uma PCB (orçamento aprovado) | R$ 71,88 |
| **Estimativa combinada** | **R$ 167,88–267,88** |

A fabricação foi contratada em 13/12/2026, sem metalização dos furos, com prazo informado de três dias após aprovação. O total combinado não representa gasto efetivo consolidado e não inclui necessariamente frete, ferramentas, ST-Link e substituições.

---

## 11. Entregáveis Finais

### Hardware

- [x] Projeto Altium e sete folhas de esquemático.
- [x] ERC final sem erros ou advertências.
- [x] Revisão de projeto da alimentação e footprints.
- [x] Visualização 3D.
- [ ] Exportar esquemático e layout em PDF.
- [x] Bibliotecas de componentes.
- [x] Layout da PCB REV1.
- [x] Relatório DRC.
- [x] Gerbers e arquivos de furação.
- [x] Envio para fabricação.
- [ ] Consolidar BOM definitiva de compra e montagem.
- [ ] Receber, inspecionar e montar a PCB sem metalização, com interligações entre faces.
- [ ] Confirmar tensões, correntes e polaridades.

### Firmware

- [x] Drivers GPIO, RCC, SysTick, TIM2, NVIC e USART1.
- [x] Sensor, alertas e botões.
- [x] Aplicação e comandos UART.
- [x] Makefile e seis módulos de testes unitários.
- [x] Compilação, consumo de memória e símbolos.
- [x] Documentação técnica do firmware.
- [ ] Commit e push da versão completa do firmware.
- [ ] Gravação e depuração na Black Pill.

### Validação

- [ ] Medir alimentação, ECHO e corrente do motor.
- [ ] Testar LEDs, botões, HC-SR04, buzzer e motor.
- [ ] Testar comunicação serial com CP2102.
- [ ] Registrar medições instrumentais.
- [ ] Comparar resultados físicos com os critérios de aceitação.
- [ ] Consolidar relatório e evidências finais.

Os itens concluídos não implicam montagem ou validação física concluídas.

---

## 12. Questões Técnicas Pendentes

### 12.1 Uso da Black Pill

Confirmar com o professor o atendimento aos requisitos da disciplina.

### 12.2 Alimentação

Verificar capacidade da USB, tensões sob carga e consumo total.

### 12.3 Regulador do motor

Medir a saída do AMS1117-ADJ, verificar estabilidade, dissipação e corrente de partida antes de conectar o motor.

### 12.4 Footprints

Conferir dimensões, pinagem e polaridade dos componentes físicos, especialmente LEDs, buzzer, diodos e capacitores.

### 12.5 Montagem da PCB sem metalização

Identificar todas as transições, executar interligações e verificar acesso aos pads superiores antes da instalação de conectores e Black Pill. Conferir continuidade e isolamento antes de energizar.

### 12.6 Validação experimental e limitações do firmware

- A aquisição ultrassônica é bloqueante e pode atrasar a atualização dos alertas e a leitura dos botões.
- A ausência de eco é classificada como FAULT, inclusive quando não houver obstáculo dentro do alcance.
- O buffer UART pode transbordar sob recepção contínua; há tratamento de perda de dados.
- O estado FAULT pode ser sinalizado enquanto o sistema aguarda a primeira medição válida.
- A alimentação USB, a estabilidade do AMS1117-ADJ, a corrente do motor e as polaridades dos componentes precisam ser confirmadas na bancada.
- A eficácia como tecnologia assistiva ainda não foi validada experimentalmente.

Uma evolução futura poderá utilizar medição não bloqueante ou Input Capture e ampliar os testes de integração.

---

## 13. Considerações Finais

O projeto integra uma PCB própria e firmware modular por registradores para detecção de obstáculos e sinalização multimodal. A REV1 foi encaminhada para fabricação em 13/12/2026, sem metalização dos furos, exigindo interligações manuais entre faces, e o firmware foi compilado e aprovado nos seis módulos de testes unitários.

As próximas etapas concentram-se na montagem, gravação, depuração e validação experimental. Os resultados de bancada serão documentados sem confundir a aprovação dos testes simulados com a comprovação do desempenho físico do protótipo.

**Status: hardware encaminhado para fabricação; firmware implementado e testado em simulação; validação física pendente.**

**Data originalmente prevista para entrega acadêmica: 14/12/2026.**
