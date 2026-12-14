# Sistema Embarcado de Detecção de Obstáculos com Alertas Sonoros e Vibrotáteis

**Disciplina:** Sistemas Embarcados I  
**Instituição:** Universidade Federal de Uberlândia (UFU) — FEELT  
**Responsável:** Pedro Emílio de Paula Paiva  
**Professor:** Daniel Pereira de Carvalho  
**Data prevista de entrega:** 14/12/2026  
**Última atualização:** 13/12/2026  

**Status atual:** Hardware REV1 concluído no Altium Designer, com validação do esquemático sem erros ou advertências e DRC com zero violações nas regras verificadas. PCB enviada para fabricação em 13/12/2026. Estrutura inicial do firmware publicada; montagem, implementação completa e testes experimentais pendentes.

---

## 1. Apresentação do Projeto

### 1.1 Objetivo

Desenvolver um protótipo educacional de tecnologia assistiva baseado no microcontrolador STM32F411, capaz de detectar a proximidade de obstáculos utilizando o sensor ultrassônico HC-SR04 e informar o usuário por meio de alertas luminosos, sonoros e vibratórios.

O sistema também utilizará comunicação UART para transmitir as medições a um computador e receber comandos de configuração.

O projeto possui caráter educacional e demonstrativo, não sendo destinado ao uso como dispositivo de segurança certificado para orientação de pessoas com deficiência visual.

### 1.2 Justificativa

A detecção de obstáculos é uma funcionalidade importante em sistemas de tecnologia assistiva, especialmente em aplicações voltadas ao auxílio à mobilidade.

Nesse contexto, sistemas embarcados podem integrar sensores, microcontroladores e atuadores para fornecer informações sobre o ambiente de maneira acessível.

O projeto propõe a utilização de um sensor ultrassônico para identificar a proximidade de obstáculos e converter as medições em diferentes tipos de alerta.

A utilização de LEDs, buzzer e motor vibratório permite explorar diferentes formas de sinalização ao usuário, enquanto a comunicação UART possibilita o monitoramento e a configuração do sistema.

Além da aplicação demonstrativa, o projeto busca consolidar conhecimentos de desenvolvimento de hardware, programação por registradores, comunicação serial, temporizadores, depuração e validação experimental.

### 1.3 Integrante e responsabilidades

O projeto será desenvolvido individualmente por **Pedro Emílio de Paula Paiva**, responsável pelas seguintes frentes:

| Frente | Responsabilidades |
|---|---|
| Hardware | Desenvolvimento do esquemático, dimensionamento dos componentes, criação e revisão de footprints, layout da PCB no Altium Designer e geração dos arquivos de fabricação |
| Firmware | Desenvolvimento dos drivers de GPIO, temporizadores e UART, além da lógica principal da aplicação, utilizando acesso direto aos registradores |
| Validação | Montagem experimental, testes funcionais, medições, verificação da comunicação e depuração com GDB/OpenOCD |
| Documentação | Organização do repositório, registro da evolução do projeto, elaboração do relatório e documentação dos resultados |

Todas as etapas serão registradas no GitHub, permitindo acompanhar o desenvolvimento e as modificações realizadas.

### 1.4 Diagrama de blocos

```mermaid
flowchart TD
    F["Alimentação 5 V"] --> BP["STM32F411 Black Pill"]
    F --> S["Sensor HC-SR04"]
    F --> Z["Buzzer ativo 5 V"]
    F --> R["Regulador 3 V"]

    R --> V["Motor vibratório 3 V"]

    S --> BP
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

O diagrama representa a arquitetura funcional da REV1. A capacidade da alimentação será verificada em bancada.

### 1.5 Funcionamento previsto

O funcionamento básico do sistema será realizado em etapas:

1. Inicialização do STM32 e configuração dos periféricos.
2. Leitura do estado dos botões.
3. Envio de um pulso TRIG ao sensor HC-SR04.
4. Medição da duração do sinal ECHO.
5. Cálculo da distância até o obstáculo.
6. Classificação da distância em faixas de proximidade.
7. Acionamento dos LEDs, buzzer e motor vibratório.
8. Transmissão das informações pela UART.
9. Recepção e processamento de comandos enviados pelo computador.

Inicialmente, serão utilizadas três faixas de distância:

| Distância estimada | Indicação luminosa | Buzzer e motor |
|---|---|---|
| Acima de 50 cm | LED verde | Desligados |
| Acima de 20 cm até 50 cm | LED amarelo | Alertas intermitentes lentos |
| Até 20 cm | LED vermelho | Alertas intermitentes rápidos |

Os limites apresentados são valores iniciais e poderão ser ajustados durante os testes.

Leituras inválidas ou ausência de resposta do sensor deverão ser tratadas separadamente no firmware, evitando que sejam interpretadas como ausência de obstáculos.

#### Botões de controle

- **Botão 1:** ativar ou desativar o monitoramento.
- **Botão 2:** alternar entre os modos de alerta sonoro, vibratório ou ambos.

Será implementado debounce por software para evitar múltiplos acionamentos decorrentes das oscilações mecânicas dos contatos.

---

## 2. Desenvolvimento do Hardware

### 2.1 Microcontrolador selecionado

O microcontrolador escolhido foi o **STM32F411CEU6**, da STMicroelectronics, baseado no processador ARM Cortex-M4.

Sua escolha foi fundamentada na disponibilidade de recursos adequados para a aplicação:

- GPIOs para leitura dos botões e acionamento dos dispositivos;
- Temporizadores para medição do pulso ECHO;
- Interface USART para comunicação serial;
- Interface SWD para programação e depuração;
- Capacidade de processamento e memória suficientes para a aplicação proposta.

O STM32F411CEU6 possui frequência máxima de operação de 100 MHz, 512 KB de memória Flash e 128 KB de SRAM.

Será utilizada uma placa de desenvolvimento **Black Pill STM32F411CEU6**, integrada a uma PCB própria.

Essa abordagem permite aproveitar os circuitos já existentes no módulo, enquanto a placa desenvolvida no Altium realiza a integração entre o microcontrolador, o sensor e os atuadores.

**Ponto de atenção:** a utilização da Black Pill como módulo na PCB própria deverá ser confirmada com o professor, considerando os requisitos de desenvolvimento do hardware.

### 2.2 Organização do esquemático

O projeto foi desenvolvido no **Altium Designer**, com o esquemático dividido em sete folhas.

| Folha | Descrição | Situação |
|---|---|---|
| `01_Alimentacao.SchDoc` | Folha reservada à alimentação; símbolos isolados removidos na revisão final | Validada |
| `02_STM32.SchDoc` | Módulo Black Pill STM32F411CEU6 | Desenvolvida |
| `03_Sensor_HCSR04.SchDoc` | Sensor ultrassônico e divisor resistivo | Desenvolvida |
| `04_LEDs.SchDoc` | LEDs de sinalização e resistores limitadores | Desenvolvida |
| `05_Botoes.SchDoc` | Botões de controle | Desenvolvida |
| `06_Alertas.SchDoc` | Acionamento do motor vibratório e buzzer | Desenvolvida |
| `07_UART.SchDoc` | Conector para comunicação UART | Desenvolvida |

Os arquivos estão disponíveis em:

`hardware/Altium/Detector_Obstaculos_STM32/`

A divisão do esquemático facilita a organização, a manutenção e a identificação das funções de cada circuito.

### 2.3 Sensor ultrassônico HC-SR04

O HC-SR04 será utilizado para realizar a medição da distância até os obstáculos.

O funcionamento ocorre por meio do envio de um pulso de disparo ao pino TRIG e da medição do tempo de resposta no pino ECHO.

Foram definidos os seguintes sinais:

| Sinal | Pino STM32 | Função |
|---|---|---|
| `HC_TRIG` | PB0 | Disparo do sensor |
| `HC_ECHO` | PB1 | Recepção do pulso de resposta |

O sensor será alimentado com 5 V.

Como o sinal ECHO pode apresentar nível lógico próximo de 5 V, foi incluído um divisor resistivo para adequação à lógica de 3,3 V do STM32.

O divisor utiliza:

- R1 = 10 kΩ;
- R2 = 18 kΩ.

A tensão de saída é calculada por:

$$
V_{out}=V_{in}\frac{R_2}{R_1+R_2}
$$

Considerando uma entrada de 5 V:

$$
V_{out}=5\frac{18}{10+18}
$$

$$
V_{out}\approx3,21\text{ V}
$$

Essa solução permite reduzir o nível do sinal antes de conectá-lo à entrada do microcontrolador.

### 2.4 Indicadores luminosos

Foram incorporados três LEDs THT de aproximadamente 5 mm:

| Componente | Cor | Pino STM32 | Função |
|---|---|---|---|
| D1 | Verde | PA0 | Indicação de distância segura |
| D2 | Amarelo | PA1 | Indicação de atenção |
| D3 | Vermelho | PA2 | Indicação de proximidade crítica |

Cada LED possui um resistor limitador de corrente de **470 Ω**.

Durante o desenvolvimento, os LEDs inicialmente utilizados foram substituídos por componentes comerciais da Würth Elektronik, com símbolos e footprints associados.

Os modelos selecionados foram:

- D1: `151053GS03000`;
- D2: `151051YS04000`;
- D3: `151051RS11000`.

A polaridade dos terminais foi conferida no esquemático, considerando as diferenças de pinagem entre os modelos.

Os footprints foram definidos para a REV1; a compatibilidade com os exemplares adquiridos deverá ser confirmada na montagem.

### 2.5 Botões de controle

O sistema utilizará dois botões táteis normalmente abertos.

| Componente | Pino STM32 | Função |
|---|---|---|
| SW1 | PB7 | Ativar/desativar monitoramento |
| SW2 | PB8 | Alterar modo de alerta |

Foram utilizados símbolos e footprints desenvolvidos na biblioteca personalizada do projeto.

A configuração prevista utiliza resistores de pull-up internos do STM32, fazendo com que o pressionamento conecte a entrada ao GND.

A identificação dos terminais internos dos botões e a correspondência com os pads do footprint serão verificadas após a aquisição dos componentes.

O firmware também incluirá tratamento de debounce.

### 2.6 Motor vibratório

O projeto utilizará um motor vibratório do tipo VibraCall 1027, com tensão nominal de 3 V.

O motor será responsável pelo alerta tátil.

Para seu acionamento, foi desenvolvido um circuito com MOSFET canal N, permitindo que o STM32 controle o motor sem fornecer diretamente a corrente necessária ao seu funcionamento.

Os principais componentes são:

| Referência | Componente | Função |
|---|---|---|
| Q1 | AO3400A | Chaveamento do motor |
| R6 | 100 Ω | Resistor em série com Gate |
| R7 | 100 kΩ | Resistor pull-down |
| D4 | 1N5819 | Proteção contra tensão induzida |
| U2 | AMS1117 ajustável, SOT-223 | Regulador do motor |
| C1, C2, C3 | 10 µF, 47 µF e 100 nF (associação por referência a conferir) | Filtragem e desacoplamento |
| R10, R11, R12 | Valores e funções individuais a conferir no esquemático REV1 | Rede associada ao circuito de alertas/alimentação |
| J2 | Conexão do motor | Integração do motor à PCB |

O sinal `MOTOR_CTRL` foi associado ao pino **PB5** do STM32.

O resistor pull-down mantém o MOSFET desligado quando o pino de controle não está sendo acionado.

O diodo Schottky foi incluído como proteção contra os efeitos indutivos do motor.

Na REV1, o MCP1702 inicialmente previsto foi substituído pelo AMS1117 ajustável em SOT-223. A saída pretendida é de aproximadamente 3 V. O dimensionamento final dos resistores e a tensão efetiva de saída devem ser conferidos antes de conectar o motor.

**Ponto de atenção:** a corrente de partida do motor e a capacidade de fornecimento de corrente do regulador ainda precisam ser verificadas antes da energização do motor.

### 2.7 Buzzer

O sistema utilizará um buzzer ativo de 5 V para fornecer alertas sonoros.

O acionamento será realizado utilizando outro MOSFET AO3400A, permitindo controlar o buzzer por meio de um GPIO do STM32.

Os principais componentes são:

| Referência | Componente | Função |
|---|---|---|
| Q2 | AO3400A | Chaveamento do buzzer |
| R8 | 100 Ω | Resistor em série com Gate |
| R9 | 100 kΩ | Resistor pull-down |
| BZ1 | Buzzer ativo 5 V | Alerta sonoro |
| D5 | Diodo de proteção (modelo a conferir) | Proteção do circuito de acionamento |

O sinal `BUZZER_CTRL` foi associado ao pino **PB6** do STM32.

Foi utilizado provisoriamente um componente comercial com footprint disponível no Altium.

Entretanto, o modelo físico do buzzer será confirmado após a compra.

O footprint foi definido na REV1; a polaridade e o encaixe do componente físico deverão ser conferidos antes da soldagem.

### 2.8 Comunicação UART

Foi desenvolvida uma folha específica para implementar a interface de comunicação serial com um computador.

Será utilizada a interface **USART1** do STM32F411.

O sistema contará com um conector THT de três pinos, destinado à conexão de um módulo USB-UART externo, como o CP2102.

O conector J3 utiliza o modelo comercial Würth Elektronik `61300311121`.

As conexões previstas são:

| Pino STM32 | Sinal | Conexão externa |
|---|---|---|
| PA9 | `UART_TX` | RX do adaptador |
| PA10 | `UART_RX` | TX do adaptador |
| GND | Terra | GND do adaptador |

A comunicação utilizará níveis lógicos de 3,3 V.

A configuração inicialmente prevista é:

| Parâmetro | Valor |
|---|---|
| Interface | USART1 |
| Baud rate | 115200 |
| Bits de dados | 8 |
| Paridade | Nenhuma |
| Bits de parada | 1 |
| Controle de fluxo | Nenhum |
| Níveis lógicos | 3,3 V |

A UART será utilizada para transmitir medições, informar o estado dos alertas e receber comandos enviados pelo computador.

Exemplos de mensagens planejadas:

```text
DIST=80;STATUS=SEGURO;MOTOR=0;BUZZER=0
DIST=40;STATUS=ATENCAO;MOTOR=1;BUZZER=1
DIST=15;STATUS=PERIGO;MOTOR=1;BUZZER=1
```

Exemplos de comandos previstos:

| Comando | Função |
|---|---|
| `STATUS` | Solicitar informações do sistema |
| `MOTOR=ON` | Habilitar alerta vibratório |
| `MOTOR=OFF` | Desabilitar alerta vibratório |
| `BUZZER=ON` | Habilitar alerta sonoro |
| `BUZZER=OFF` | Desabilitar alerta sonoro |
| `LIMITE=30` | Alterar limite de proximidade |

Os comandos de habilitação não significam necessariamente acionamento contínuo dos dispositivos. O funcionamento dos alertas continuará condicionado à lógica definida no firmware.

A configuração da USART será realizada diretamente pelos registradores, sem utilização da HAL para o barramento obrigatório.

### 2.9 Alimentação do sistema

A REV1 prevê alimentação principal de 5 V pela USB-C da Black Pill, com alimentação lógica interna de 3,3 V e regulador dedicado ao motor.

| Rede | Função |
|---|---|
| `USB_5V` | Sensor, buzzer e entrada do regulador do motor |
| `3V3` | Alimentação lógica interna do módulo Black Pill; sem interligação externa dos pinos 3V3 na REV1 |
| `MOTOR_3V` | Saída regulada destinada ao motor |
| `GND` | Referência comum, com plano na Bottom Layer |

Foram realizadas medições de continuidade entre os pinos de mesma alimentação da Black Pill. Com resistência de referência das pontas de 2,5 Ω, foram observados 2,6 Ω entre os pinos de 5 V, entre os pinos de 3,3 V e entre os pinos GND, indicando continuidade compatível com interligação interna. Isso não comprova a capacidade de fornecimento de corrente.

Antes da montagem definitiva, verificar a tensão de saída do regulador, corrente de partida do motor, consumo total, aquecimento e capacidade da alimentação USB. Evitar alimentação simultânea por fontes distintas sem verificar o circuito do módulo.

### 2.10 Bibliotecas e footprints

Durante o desenvolvimento do esquemático, foram criados símbolos e footprints personalizados para componentes que não possuíam modelos comerciais adequados disponíveis.

Entre eles:

- Módulo Black Pill;
- Sensor HC-SR04;
- Botões táteis;
- Resistores axiais;
- Conexões auxiliares.

Também foram utilizadas bibliotecas comerciais para componentes como MOSFETs, LEDs e outros dispositivos eletrônicos.

Os principais arquivos personalizados são:

- `Biblioteca_Detector_STM32.LibPkg`;
- `Componentes_Detector_STM32.SchLib`;
- `Footprints_Detector_STM32.PcbLib`;
- `Biblioteca_Detector_STM32.IntLib`.

Os arquivos de bibliotecas externas estão organizados em:

`hardware/Altium/Bibliotecas_Externas/`

Os footprints foram definidos para fabricação. A conferência com os componentes físicos permanece necessária antes da soldagem.

### 2.11 Verificação do esquemático

A validação do Altium identificou inicialmente objetos de alimentação isolados, corrigidos durante a reorganização do projeto. Em 12/12/2026, a compilação final apresentou **0 erros e 0 advertências**.

A comparação esquemático–PCB (ECO) não propôs alterações de conectividade ou componentes; foram apresentadas somente duas alterações de regras Supply Nets, não executadas.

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

Esta seção apresenta como o sistema proposto pretende atender aos requisitos técnicos da disciplina de Sistemas Embarcados I.

Cada requisito está relacionado às soluções adotadas, às evidências previstas e ao estágio atual do projeto.

### 3.1 Microcontrolador STM32

Será utilizado o STM32F411CEU6, por meio do módulo de desenvolvimento Black Pill.

O microcontrolador foi escolhido devido à disponibilidade de GPIOs, temporizadores, USART, interface SWD e recursos de processamento suficientes para a aplicação.

A Black Pill será integrada a uma PCB própria, responsável pela conexão dos componentes externos.

**Solução adotada:** STM32F411CEU6 Black Pill.

**Evidências:** justificativa técnica, esquemático e arquivos do projeto Altium.

**Situação:** seleção e esquemático desenvolvidos; montagem física pendente.

### 3.2 Desenvolvimento do esquemático

O projeto foi organizado em sete folhas no Altium Designer.

Foram incluídos:

- Módulo STM32;
- Sensor HC-SR04;
- Divisor resistivo para o sinal ECHO;
- LEDs indicadores;
- Botões de controle;
- Circuito de acionamento do motor;
- Circuito de acionamento do buzzer;
- Regulador para o motor;
- Interface UART.

Como o STM32 será utilizado por meio de uma Black Pill, os circuitos de clock, reset, boot e parte da alimentação são recursos do próprio módulo.

A presença, acessibilidade e compatibilidade desses recursos serão verificadas conforme a versão física adquirida.

A utilização do módulo deverá ser confirmada com o professor para garantir atendimento às exigências da disciplina.

**Solução adotada:** esquemático modular no Altium Designer.

**Evidências:** sete arquivos `.SchDoc`, projeto `.PrjPcb` e validação ERC.

**Situação:** esquemático REV1 validado; conferência física pendente.

### 3.3 Desenvolvimento da PCB

Foi desenvolvida uma PCB própria de duas camadas no Altium Designer, com contorno, posicionamento, roteamento, plano de terra, regras de largura e espaçamento, furos de fixação e visualização 3D.

**Solução adotada:** PCB REV1 de 80 × 60 mm com integração da Black Pill e dos componentes externos.

**Evidências:** `.PcbDoc`, relatório DRC com zero violações, Gerbers e arquivos de furação publicados. A BOM definitiva ainda deverá ser conferida.

**Situação:** layout concluído e fabricação solicitada; montagem e validação física pendentes.

### 3.4 Utilização de GPIOs

O projeto utilizará entradas e saídas digitais do STM32.

#### Entradas digitais

| Pino | Função |
|---|---|
| PB7 | Botão de ativação do monitoramento |
| PB8 | Botão de seleção do modo de alerta |
| PB1 | Entrada ECHO do HC-SR04 |

#### Saídas digitais

| Pino | Função |
|---|---|
| PA0 | LED verde |
| PA1 | LED amarelo |
| PA2 | LED vermelho |
| PB0 | Sinal TRIG do HC-SR04 |
| PB5 | Controle do motor vibratório |
| PB6 | Controle do buzzer |

A configuração dos pinos será realizada por acesso direto aos registradores do STM32, sem utilização da HAL para GPIO.

Serão desenvolvidas funções de configuração, leitura e escrita dos pinos.

A escrita nas saídas poderá utilizar o registrador BSRR, permitindo realizar operações de set e reset sem alterar os demais bits da porta.

**Solução adotada:** entradas e saídas digitais para botões, sensor e atuadores.

**Evidências previstas:** mapeamento no esquemático, código-fonte dos drivers e testes funcionais.

**Situação:** hardware desenvolvido e estrutura inicial dos drivers GPIO/RCC publicada; testes pendentes.

### 3.5 Barramento de comunicação obrigatório

Foi selecionada a interface UART, utilizando a USART1 do STM32F411.

A comunicação será bidirecional entre o microcontrolador e um computador por meio de adaptador USB-UART externo.

O barramento permitirá:

- Transmitir as distâncias medidas;
- Informar o estado dos alertas;
- Receber comandos do computador;
- Alterar parâmetros de funcionamento;
- Monitorar o comportamento do sistema.

A USART será configurada diretamente pelos registradores.

Serão implementadas rotinas de transmissão, recepção e interpretação de comandos.

**Solução adotada:** USART1, utilizando PA9 e PA10.

**Evidências previstas:** esquemático UART, código-fonte do driver, terminal serial e medições dos sinais.

**Situação:** esquemático concluído; firmware e testes pendentes.

### 3.6 Integração entre hardware e firmware

O sistema deverá integrar a leitura do sensor, o processamento da distância, os comandos do usuário e os alertas.

O firmware será dividido em módulos responsáveis por:

1. Inicialização do microcontrolador;
2. Configuração dos GPIOs;
3. Configuração dos temporizadores;
4. Medição do pulso ECHO;
5. Cálculo da distância;
6. Classificação das faixas de proximidade;
7. Controle dos LEDs;
8. Acionamento do motor;
9. Acionamento do buzzer;
10. Leitura dos botões;
11. Comunicação UART;
12. Tratamento de comandos recebidos.

O projeto utilizará acesso direto aos registradores para a configuração dos periféricos exigidos pela disciplina.

**Solução prevista:** firmware modular em linguagem C.

**Evidências previstas:** código-fonte, Makefile, testes de integração e demonstração funcional.

**Situação:** estrutura inicial publicada; implementação integral e integração pendentes.

### 3.7 Depuração, testes e documentação

A validação será realizada por meio de testes elétricos, funcionais e de comunicação.

Serão realizadas as seguintes verificações:

| Verificação | Método | Evidência |
|---|---|---|
| Alimentação | Medição das tensões | Multímetro |
| Sensor HC-SR04 | Medição dos pulsos TRIG e ECHO | Osciloscópio ou analisador lógico |
| Cálculo de distância | Comparação com distância de referência | Tabela de resultados |
| LEDs | Acionamento por faixa de distância | Teste funcional |
| Botões | Verificação de leitura e debounce | Teste funcional |
| Motor | Verificação do acionamento | Teste funcional e medição elétrica |
| Buzzer | Verificação dos alertas sonoros | Teste funcional |
| UART | Transmissão e recepção de dados | Terminal serial |
| Sinais UART | Verificação dos quadros de comunicação | Osciloscópio ou analisador lógico |
| Depuração | Breakpoints e leitura de registradores | GDB/OpenOCD via SWD |
| Esquemático | Validação elétrica | ERC |
| PCB | Verificação do layout | DRC |

A documentação incluirá:

- Arquivos CAD;
- Bibliotecas de componentes;
- Código-fonte;
- Instruções de compilação;
- Arquivos de fabricação;
- Lista de materiais;
- Resultados dos testes;
- Capturas de instrumentos;
- Relatório final.

**Solução prevista:** validação experimental e documentação técnica.

**Situação:** documentação, ERC e DRC realizados; testes experimentais pendentes.

### 3.8 Resumo do atendimento

| Requisito | Evidência principal | Situação |
|---|---|---|
| 3.1 — STM32 | Seleção e esquemático da Black Pill | Desenvolvido |
| 3.2 — Esquemático | Sete folhas e ERC | Validado |
| 3.3 — PCB | Layout, DRC e Gerbers | REV1 enviada para fabricação |
| 3.4 — GPIO | Mapeamento de pinos e drivers | Estrutura inicial publicada |
| 3.5 — UART | Esquemático, driver e testes | Hardware desenvolvido |
| 3.6 — Integração | Firmware e testes funcionais | Em desenvolvimento |
| 3.7 — Validação | Medições, depuração e relatório | Parcialmente desenvolvido |

Os requisitos serão considerados integralmente atendidos somente após a implementação e apresentação das evidências correspondentes.

---

## 4. Acompanhamento do Desenvolvimento

### 4.1 Situação geral

**Última atualização:** 13/12/2026

A REV1 foi concluída, validada no CAD e enviada para fabricação. Os arquivos editáveis, Gerbers, furação e relatórios foram publicados na branch `main`. A estrutura inicial do firmware também foi publicada em commit separado. A montagem e os testes físicos ainda não foram realizados.

### 4.2 Acompanhamento por etapa

| Etapa | Status | Evidências |
|---|---|---|
| Proposta, arquitetura e seleção do STM32 | Concluídas | README e esquemático |
| Esquemático | Concluído | Sete folhas `.SchDoc` |
| ERC | Concluído | Zero erros e advertências |
| Alimentação e footprints | Revisão de projeto concluída | REV1; testes físicos pendentes |
| Aquisição dos componentes | Em andamento | Inventário a consolidar |
| Layout e DRC | Concluídos | `.PcbDoc`, zero violações |
| Gerbers e NC Drill | Concluídos | Pacote REV1 |
| Fabricação | Solicitada | Orçamento aprovado |
| Firmware GPIO/RCC | Estrutura inicial publicada | Código-fonte |
| Temporizadores, HC-SR04 e UART | Pendentes de implementação/validação | A desenvolver |
| Montagem, integração e testes | Pendentes | A realizar |
| Depuração e relatório final | Pendentes | A realizar |

### 4.3 Diário de desenvolvimento

#### 19/11/2026 — Proposta inicial

- Criação do repositório GitHub;
- Definição do objetivo e escopo;
- Escolha do STM32F411 Black Pill;
- Seleção do sensor HC-SR04;
- Definição dos alertas luminosos, sonoros e vibratórios;
- Escolha da comunicação UART;
- Elaboração do cronograma e critérios de validação.

#### 21 a 24/11/2026 — Desenvolvimento dos esquemáticos

- Criação do projeto no Altium Designer;
- Desenvolvimento da biblioteca personalizada;
- Criação do símbolo e footprint da Black Pill;
- Desenvolvimento do circuito do HC-SR04;
- Inclusão do divisor resistivo do sinal ECHO;
- Desenvolvimento dos circuitos dos LEDs;
- Desenvolvimento dos circuitos dos botões;
- Organização das conexões entre as folhas.

#### 24 e 25/11/2026 — Circuitos de acionamento e UART

- Desenvolvimento do circuito do motor vibratório;
- Seleção do MOSFET AO3400A;
- Inclusão do diodo de proteção;
- Inclusão do regulador de 3 V;
- Desenvolvimento do circuito de acionamento do buzzer;
- Criação da folha de comunicação UART;
- Inclusão do conector de três pinos;
- Validação das conexões elétricas no Altium.

#### #### 25 a 28/11/2026 — Revisão dos componentes e documentação

- Pesquisa de bibliotecas comerciais;
- Substituição dos LEDs por componentes comerciais;
- Revisão dos resistores do esquemático;
- Manutenção dos footprints personalizados quando necessário;
- Pesquisa de fornecedores;
- Elaboração da lista de compras;
- Avaliação da alimentação pela USB da Black Pill;
- Organização das bibliotecas e arquivos CAD;
- Configuração do `.gitignore`;
- Publicação dos esquemáticos no GitHub;
- Atualização do README com o andamento do projeto.

#### 09 a 12/12/2026 — Revisão e finalização da PCB

- Revisão de componentes, footprints e alimentação do motor;
- Finalização do roteamento, plano de GND, vias e furos de fixação;
- Correção das violações de conectividade, furação e serigrafia;
- DRC com zero violações e inspeção 3D;
- Reorganização dos arquivos do Altium e validação dos vínculos;
- Reexportação dos Gerbers e NC Drill e criação do ZIP REV1.

#### 13/12/2026 — Fabricação e versionamento

- Aprovação do orçamento de R$ 71,88 para uma PCB sem furos metalizados;
- Commit do hardware REV1 e commit separado da estrutura inicial do firmware;
- Sincronização e publicação na branch `main`;
- Registro da necessidade de interligações manuais entre faces na montagem.

### 4.4 Dificuldades e decisões técnicas

Durante o desenvolvimento do esquemático, foram identificadas algumas dificuldades.

**Disponibilidade de footprints**

Nem todos os componentes encontrados nas bibliotecas comerciais possuíam footprints disponíveis para utilização no Altium.

Nesses casos, optou-se por manter componentes e footprints personalizados, com conferência dimensional física ainda necessária antes da montagem.

**Compatibilidade dos componentes**

Alguns componentes comerciais encontrados apresentavam diferenças de dimensões ou pinagem em relação aos modelos inicialmente utilizados.

Por esse motivo, foram realizadas verificações de polaridade e correspondência entre os terminais.

**Alimentação do motor**

Foi identificada a necessidade de utilizar um regulador para alimentar o motor vibratório nominal de 3 V.

A capacidade de fornecimento de corrente do circuito ainda será verificada.

**Alimentação principal**

A REV1 prevê a USB da Black Pill como fonte de alimentação do sistema.

A capacidade de corrente e as tensões deverão ser verificadas em bancada.

**Organização do repositório**

Durante a publicação do projeto, foram identificados numerosos arquivos temporários e backups gerados automaticamente pelo Altium.

O arquivo `.gitignore` foi atualizado para evitar o envio desnecessário desses arquivos.

### 4.5 Próximas etapas

1. Consolidar o inventário e adquirir componentes faltantes.
2. Receber a PCB e conferir dimensões, furação e acabamento.
3. Planejar e executar as interligações entre faces sem metalização.
4. Montar os componentes e testar continuidade e isolamento antes de energizar.
5. Medir as tensões de alimentação e verificar corrente e aquecimento.
6. Completar os drivers, temporização, HC-SR04, UART e lógica dos alertas.
7. Realizar testes funcionais e depuração SWD.
8. Consolidar BOM, resultados e relatório final.

---

## 5. Lista Preliminar de Componentes

A lista apresenta os componentes previstos para uma unidade do protótipo.

As quantidades de compra poderão incluir unidades extras para testes e substituições.

### 5.1 Componentes principais

| Componente | Quantidade | Função |
|---|---|---|
| Black Pill STM32F411CEU6 | 1 | Unidade de processamento |
| Sensor HC-SR04 | 1 | Medição de distância |
| Motor vibratório nominal 3 V | 1 | Alerta tátil |
| Buzzer ativo 5 V | 1 | Alerta sonoro |
| LED verde | 1 | Indicação visual |
| LED amarelo | 1 | Indicação visual |
| LED vermelho | 1 | Indicação visual |
| Botões táteis NO | 2 | Controle |
| Conversor USB-UART CP2102 ou equivalente | 1 | Comunicação com computador |
| MOSFET AO3400A | 2 | Acionamento dos alertas |
| Regulador AMS1117 ajustável (SOT-223) | 1 | Alimentação do motor |
| Diodo D4 (1N5819 previsto) | 1 | Proteção do motor |
| Diodo D5 (modelo a conferir) | 1 | Proteção do buzzer |

### 5.2 Resistores

| Referência | Valor | Quantidade |
|---|---|---|
| R1 | 10 kΩ | 1 |
| R2 | 18 kΩ | 1 |
| R3, R4, R5 | 470 Ω | 3 |
| R6, R8 | 100 Ω | 2 |
| R7, R9 | 100 kΩ | 2 |
| R10, R11, R12 | A conferir no esquemático REV1 | 3 |
| **Total** | | **12** |

Os resistores serão selecionados conforme seus valores, potência e dimensões físicas.

### 5.3 Capacitores

| Referência | Valor | Quantidade |
|---|---|---|
| C1, C2, C3 (associação a confirmar) | 10 µF, 47 µF e 100 nF | 3 (uma unidade de cada valor) |

Os capacitores fazem parte do circuito regulador de alimentação do motor.

Os valores acima correspondem à seleção relatada durante o desenvolvimento. Confirmar a associação por referência, tensão nominal, encapsulamento e compatibilidade com o regulador no esquemático REV1 antes da montagem.

### 5.4 Conectores e acessórios

| Item | Quantidade prevista |
|---|---|
| Conector UART THT de 3 pinos | 1 |
| Conexão para motor vibratório | 1 |
| Conectores para HC-SR04 | Conforme montagem |
| Barras fêmeas para Black Pill | 2 fileiras |
| Cabos jumpers | Conforme necessidade |
| Cabo USB-C | 1 |
| ST-Link para programação e depuração | 1 |
| Protoboard | 1 |
| PCB de duas camadas | 1 |
| Fio de cobre estanhável para interligações entre faces | Conforme necessidade |
| Parafusos e espaçadores compatíveis com furos de 3,2 mm | 4 conjuntos |

A lista será consolidada em uma BOM definitiva após a revisão dos componentes e footprints.

### 5.5 Datasheets e referências técnicas

- [STM32F411CEU6 — STMicroelectronics](https://www.st.com/resource/en/datasheet/stm32f411ce.pdf)
- [HC-SR04 — Documentação técnica](https://www.mouser.com/datasheet/2/813/HCSR04-2307007.pdf)
- [CP2102N — Silicon Labs](https://www.silabs.com/documents/public/data-sheets/cp2102n-datasheet.pdf)
- [Motor vibratório 310-103 — Precision Microdrives](https://precisionmicrodrives.com/cdn/catalog_product/89437681-576e-46e1-97cf-5ae185adeb1c/310-103-datasheet.pdf)

O CP2102N e o motor 310-103 são referências técnicas preliminares. Os modelos efetivamente adquiridos deverão ter suas especificações verificadas.

---

## 6. Cronograma

A entrega acadêmica permanece prevista para **14/12/2026**. O cronograma abaixo distingue o planejamento original do andamento registrado.

| Período | Atividade | Status em 13/12 |
|---|---|---|
| 16 a 19/11 | Proposta e requisitos | Concluída |
| 19 a 25/11 | Esquemático e validação inicial | Concluída |
| 25 a 30/11 | Revisão de componentes e alimentação | Revisada na REV1 |
| 23 a 30/11 | Testes iniciais de GPIO e periféricos | Validação pendente |
| 26/11 a 12/12 | PCB, DRC e arquivos de fabricação | Concluída em 12/12 |
| 01 a 13/12 | Firmware | Estrutura inicial publicada |
| 13/12 | Solicitação de fabricação | Concluída |
| 14/12 | Entrega acadêmica prevista | Pendente |
| Após recebimento da placa | Montagem, integração e testes | Pendente |

O prazo informado pelo fabricante é de três dias após aprovação. Assim, a conclusão física não está prevista a tempo da data original de entrega. Não há confirmação de prorrogação nem de data efetiva de recebimento.

---

## 7. Critérios de Sucesso e Validação

Para avaliar o funcionamento do protótipo, foram definidos critérios técnicos de aceitação.

| Verificação | Critério de aceitação | Evidência |
|---|---|---|
| Alimentação | Tensões dentro das especificações | Multímetro |
| Medição de distância | Meta inicial de erro absoluto de até 2 cm entre 10 e 100 cm | Régua, trena e tabela de resultados |
| LEDs | Acionamento da cor correspondente à distância | Teste funcional |
| Motor | Vibração conforme o estado de alerta | Teste funcional |
| Buzzer | Emissão de alerta sonoro conforme a proximidade | Teste funcional |
| Botões | Uma mudança de estado por pressionamento | Teste de debounce |
| UART | Transmissão e recepção corretas em 115200 8N1 | Terminal serial |
| GPIO e UART | Comandos modificam configurações de alerta | Teste de integração |
| Temporizador | Medição consistente do pulso ECHO | Osciloscópio ou analisador lógico |
| Depuração | Utilização de breakpoint e inspeção de registradores | GDB/OpenOCD |
| Esquemático | ERC sem erros não justificados | Altium Designer |
| PCB | DRC sem erros | Altium Designer |

Os critérios representam metas de desenvolvimento. Até 13/12/2026, somente as verificações de CAD foram concluídas (ERC sem erros/advertências e DRC com zero violações nas regras verificadas). Os demais critérios ainda não possuem resultados experimentais.

Os resultados experimentais serão registrados e comparados com os valores previstos, incluindo limitações e dificuldades encontradas.

---

## 8. Organização do Repositório

O repositório foi estruturado para armazenar os arquivos de hardware, firmware, testes e documentação.

### 8.1 Estrutura de diretórios

```text
Detector-Obstaculo-STM32/
│
├── README.md
├── .gitignore
│
├── hardware/
│   ├── Altium/
│   │   ├── Detector_Obstaculos_STM32/
│   │   │   ├── 01_Alimentacao.SchDoc
│   │   │   ├── 02_STM32.SchDoc
│   │   │   ├── 03_Sensor_HCSR04.SchDoc
│   │   │   ├── 04_LEDs.SchDoc
│   │   │   ├── 05_Botoes.SchDoc
│   │   │   ├── 06_Alertas.SchDoc
│   │   │   ├── 07_UART.SchDoc
│   │   │   ├── Detector_Obstaculos_STM32.PrjPcb
│   │   │   ├── Detector_Obstaculos_STM32_PCB.PcbDoc
│   │   │   └── Detector_Obstaculos_STM32_PCB.PcbLib
│   │   │
│   │   ├── Bibliotecas_Externas/
│   │   │
│   │   ├── Biblioteca_Detector_STM32.LibPkg
│   │   ├── Componentes_Detector_STM32.SchLib
│   │   └── Footprints_Detector_STM32.PcbLib
│
│   └── Fabricacao/
│       ├── Gerbers/
│       ├── Relatorios/
│       └── Detector_Obstaculos_STM32_REV1.zip
│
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
│
├── testes/
│
└── docs/
```

A estrutura apresentada representa a organização principal dos arquivos. Os arquivos de biblioteca compilada e outros modelos comerciais também poderão estar presentes no diretório de hardware.

A estrutura inicial de firmware está publicada. As pastas de testes experimentais e documentação serão complementadas conforme o andamento.

### 8.2 Arquivos do Altium

O projeto principal está localizado em:

`hardware/Altium/Detector_Obstaculos_STM32/Detector_Obstaculos_STM32.PrjPcb`

Os sete esquemáticos e as bibliotecas necessárias foram organizados no diretório de hardware.

Os arquivos temporários, históricos e backups automáticos do Altium foram excluídos do versionamento por meio do `.gitignore`, sempre que aplicável.

### 8.3 Documentação

A pasta `docs/` será utilizada para armazenar documentos complementares, como:

- Esquemáticos exportados em PDF;
- Lista de materiais;
- Relatórios de verificação;
- Imagens e capturas do projeto;
- Documentação final.

### 8.4 Firmware

A pasta `firmware/` contém a estrutura inicial e será complementada com:

- Código-fonte em C;
- Arquivos de cabeçalho;
- Drivers dos periféricos;
- Makefile;
- Script de linker;
- Instruções de compilação;
- Configurações de gravação e depuração.

### 8.5 Testes

A pasta `testes/` será utilizada para armazenar:

- Capturas do osciloscópio;
- Capturas do analisador lógico;
- Resultados das medições;
- Testes de comunicação UART;
- Registros de depuração;
- Evidências de funcionamento do protótipo.

---

## 9. Ferramentas de Desenvolvimento

| Ferramenta | Finalidade |
|---|---|
| Altium Designer | Desenvolvimento do esquemático e layout da PCB |
| Visual Studio Code | Desenvolvimento do firmware em C |
| arm-none-eabi-gcc | Compilação para ARM Cortex-M |
| Makefile | Automação da compilação |
| OpenOCD | Interface de gravação e depuração |
| GDB | Depuração e inspeção de registradores |
| ST-Link | Comunicação SWD com o STM32 |
| Git/GitHub | Versionamento e documentação |
| GitHub Desktop | Commits e sincronização do repositório |
| WSL/Ubuntu | Ambiente de desenvolvimento do firmware |

### 9.1 Desenvolvimento do firmware

O firmware será desenvolvido em linguagem C, utilizando acesso direto aos registradores do STM32.

Para os periféricos exigidos pela disciplina, especialmente GPIO e UART, não será utilizada a HAL para realizar a configuração e o controle.

O código será organizado de maneira modular, separando as responsabilidades dos drivers e da lógica principal.

**Status:** estrutura inicial publicada, incluindo GPIO/RCC, BSP, aplicação inicial, startup, linker e testes. A camada `hal/` do projeto é uma abstração de software; não implica utilização da STM32Cube HAL. A implementação integral ainda está pendente.

### 9.2 Compilação

Está prevista a utilização da toolchain `arm-none-eabi-gcc`, com Makefile para automatizar a compilação.

Após a implementação, esta seção será complementada com:

- Dependências;
- Versões das ferramentas;
- Procedimento de instalação;
- Comandos de compilação;
- Organização dos arquivos gerados.

**Status:** Makefile publicado; compilação completa e resultados dos testes ainda não confirmados. Consultar o README da pasta firmware.

### 9.3 Gravação

A gravação será realizada utilizando a interface SWD do STM32, com auxílio de um ST-Link e OpenOCD.

Os procedimentos serão documentados após a configuração do ambiente.

**Status:** pendente.

### 9.4 Depuração

A depuração utilizará GDB e OpenOCD.

Serão demonstrados:

- Breakpoints;
- Execução passo a passo;
- Leitura de variáveis;
- Inspeção dos registradores GPIO;
- Inspeção dos registradores USART;
- Inspeção dos registradores dos temporizadores.

**Status:** pendente.

---

## 10. Custo Estimado

A estimativa inicial de custo considera os principais componentes eletrônicos do projeto.

| Componente | Estimativa |
|---|---|
| Black Pill STM32F411 | R$ 40–65 |
| HC-SR04 | R$ 8–18 |
| Motor vibratório | R$ 10–25 |
| Buzzer ativo | R$ 3–10 |
| Conversor USB-UART | R$ 12–25 |
| LEDs, botões e resistores | R$ 8–18 |
| MOSFETs, diodos, capacitores e conectores | R$ 15–35 |
| **Total estimado de componentes** | **R$ 96–196** |
| Fabricação de uma PCB (orçamento aprovado) | R$ 71,88 |
| **Estimativa combinada** | **R$ 167,88–267,88** |

Os valores dos componentes permanecem estimativas preliminares. A fabricação de uma unidade foi contratada por R$ 71,88, com prazo informado de três dias após aprovação e sem metalização dos furos. O total combinado não representa o gasto efetivo consolidado.

O total não inclui necessariamente:

- Frete;
- ST-Link;
- Ferramentas de montagem;
- Componentes adicionais;
- Eventuais substituições.

Após a compra dos componentes, será elaborado um registro com os custos efetivamente realizados.

---

## 11. Entregáveis Finais

Os entregáveis previstos para o projeto são:

### Hardware

- [x] Projeto principal do Altium (`.PrjPcb`);
- [x] Sete folhas do esquemático (`.SchDoc`);
- [x] Bibliotecas personalizadas;
- [x] Inclusão de bibliotecas comerciais;
- [x] Validação final do esquemático sem erros e advertências;
- [x] Revisão de projeto da alimentação e dos footprints;
- [ ] Conferência elétrica e dimensional dos componentes físicos;
- [ ] Esquemático completo em PDF;
- [x] Layout da PCB (`.PcbDoc`);
- [ ] Layout da PCB em PDF;
- [x] Arquivos Gerber;
- [x] Arquivos de furação;
- [ ] BOM definitiva;
- [x] Visualização 3D da PCB;
- [x] Verificação DRC;
- [x] Pacote REV1 enviado para fabricação;
- [ ] Recebimento e montagem da placa sem metalização.

### Firmware

- [x] Estrutura inicial do firmware em linguagem C publicada;
- [ ] Firmware completo da aplicação;
- [x] Estrutura inicial dos drivers GPIO e RCC publicada;
- [ ] Validação funcional do driver GPIO;
- [ ] Driver de temporizadores;
- [ ] Driver UART;
- [ ] Leitura e processamento do HC-SR04;
- [ ] Controle dos LEDs;
- [ ] Controle do motor vibratório;
- [ ] Controle do buzzer;
- [ ] Leitura dos botões;
- [ ] Recepção e interpretação de comandos UART;
- [x] Makefile e README do firmware publicados;
- [ ] Confirmar compilação e instruções completas.

### Testes e validação

- [ ] Medições das tensões de alimentação;
- [ ] Validação do sensor ultrassônico;
- [ ] Testes dos alertas;
- [ ] Testes dos botões;
- [ ] Comunicação UART funcional;
- [ ] Capturas com osciloscópio ou analisador lógico;
- [ ] Depuração GDB/OpenOCD;
- [ ] Comparação dos resultados esperados e obtidos;
- [ ] Relatório final.

Os itens marcados como concluídos referem-se aos arquivos e verificações já realizados. Eles não indicam que a fabricação, a montagem ou os testes físicos estejam concluídos.

---

## 12. Questões Técnicas Pendentes

Antes da conclusão do projeto, ainda será necessário resolver algumas questões.

### 12.1 Uso da Black Pill

Confirmar com o professor se a utilização da Black Pill integrada a uma PCB própria atende à exigência de projeto com microcontrolador STM32.

### 12.2 Alimentação

Verificar a alimentação prevista pela USB da Black Pill, a tensão do regulador e a capacidade de corrente disponível para os componentes.

### 12.3 Regulador do motor

Verificar a saída do AMS1117 ajustável, os valores da rede de ajuste, a dissipação térmica e a corrente nominal e de partida do motor vibratório.

### 12.4 Footprints

Conferir as dimensões físicas e a pinagem dos componentes adquiridos, especialmente:

- Black Pill;
- HC-SR04;
- Botões;
- Resistores;
- Buzzer;
- Conectores.

### 12.5 Montagem da PCB sem metalização

Identificar todas as transições entre faces, realizar as interligações manuais necessárias e verificar a acessibilidade dos pads superiores, especialmente sob conectores e Black Pill. Testar continuidade e isolamento antes de energizar.

### 12.6 Validação experimental

Implementar o firmware e comprovar o funcionamento dos periféricos e da comunicação UART por meio de testes em bancada.

---

## 13. Considerações Finais

O projeto integra conhecimentos de desenvolvimento de hardware, programação por registradores, comunicação serial, temporizadores e validação experimental.

A REV1 do hardware foi concluída no Altium Designer, com sete folhas de esquemático, PCB de duas camadas, plano de GND, arquivos de fabricação e relatórios de validação. A compilação do esquemático não apresentou erros ou advertências e o DRC apresentou zero violações nas regras verificadas.

A PCB foi enviada para fabricação em 13/12/2026, sem metalização dos furos, condição que exige interligações manuais entre faces e verificação de continuidade durante a montagem. O firmware possui estrutura inicial publicada no GitHub, mas a implementação integral, a montagem e a validação experimental ainda estão pendentes.

Os resultados de CAD não constituem comprovação de desempenho físico. O projeto permanece um protótipo educacional e demonstrativo, sem certificação para uso como dispositivo de segurança ou auxílio autônomo de mobilidade.

**Entrega acadêmica prevista: 14 de dezembro de 2026.**
