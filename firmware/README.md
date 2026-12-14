# Lab 13 — Interrupções, SysTick e `delay()` no estilo Arduino

Neste laboratório o firmware ganha **noção de tempo**. Até aqui, "esperar" era um laço que contava instruções (`for (int i = 0; i < 50000; i++);`), que depende do compilador e do clock. Agora você vai usar o **SysTick**, o temporizador do núcleo Cortex-M, e uma **interrupção** para contar milissegundos, e construir `millis()` e `delay()` por cima disso, camada por camada, sem usar nenhuma biblioteca de terceiros.

O laboratório parte do código do lab-12 já corrigido (Makefile completo, linker script, driver de RCC e `armv7m.h`). O roteiro guiado cobre o essencial; o restante é a **prática em casa**, que faz parte do laboratório: a **teoria por trás dela** pode ser cobrada na prova (há partes **com** e **sem** a placa).

## O que você vai aprender

- o que é uma exceção/interrupção no Cortex-M e como a CPU chega ao seu código (tabela de vetores);
- o SysTick: como configurá-lo e como a sua função de tratamento substitui a padrão sem mexer no `startup.c`;
- por que uma variável compartilhada com uma interrupção precisa ser `volatile`;
- aritmética sem sinal e o problema do contador que "dá a volta" (*rollover*);
- escrever lógica que **não conhece o hardware** e testá-la no PC.

## Antes de começar

Ferramentas, para que servem e as versões com que tudo foi validado:

| Ferramenta | Para quê | Versão validada |
|---|---|---|
| `arm-none-eabi-gcc` | compilar o firmware | 15.3.1 20260627 (Arm GNU Toolchain 15.3.Rel1) |
| GNU Make | `make`, `make flash`, `make test` | 4.3 |
| OpenOCD | gravar e ler registradores pelo ST-Link | 0.12.0 |
| `arm-none-eabi-gdb` | depurar dentro da interrupção (passo 6) | 16.3.90 (Arm GNU Toolchain 15.3.Rel1) |
| `gcc` do PC | `make test` (testes no PC) | 13.3.0 (Ubuntu 24.04) |
| Black Pill + ST-Link | gravar e depurar (**só os passos com a placa**) | Black Pill (STM32F411), ST-Link V2 |

Endereços, tamanhos e mensagens podem variar com outra versão do compilador. Valores medidos na placa (como a
frequência real do clock) variam **de placa para placa**. Setup do ST-Link no WSL (`usbipd`) e como gravar: veja o
[`README` do lab-12](../lab-12/README.md).

## Estrutura do projeto (o que já vem pronto)

```
main.c               chama setup()/loop() (você vai acrescentar init())
startup.c            vetores e reset_handler
stm32f411-flash.ld   linker script
Makefile             make, make flash, make test, make clean
armv7m/              código comum a Cortex-M (já tem armv7m.h com getreg32/putreg32/modifyreg32)
stm32/               drivers do chip (GPIO e RCC)
bsp/                 placa (BOARD_SYSCLK_HZ = 16 MHz, mapa de pinos)
hal/                 API estilo Arduino (pinMode, digitalWrite...)
app/                 sua aplicação (blinky)
tests/               testes que rodam no PC (test_regops.c, test_delay.c)
exercicios/          roteiro guiado e listas de exercícios
```

Você vai **criar**: `armv7m/inc/armv7m_nvic.h`, `armv7m/inc/armv7m_systick.h`, `armv7m/src/armv7m_systick.c`,
`hal/src/delay.c`, `hal/inc/hal_init.h` e `hal/src/init.c`, e alterar `hal/inc/arduino.h`, `main.c` e `app/src/blinky.c`.
O `Makefile` encontra os arquivos novos sozinho (pastas já listadas em `SRCDIRS`).

## Etapas do roteiro

| Passo | Placa? |
|---|---|
| Preparação: `make test` ("vermelho" de propósito) | não |
| **1.** Conectar e gravar o firmware pela primeira vez; ler o hardware e o mapa de memória do Cortex-M | sim |
| **2.** Registradores do SysTick (`armv7m_nvic.h`) | não |
| **3.** Driver do SysTick e o `systick_handler` | sim |
| **4.** `millis()` e `delay()` na HAL: do teste vermelho ao verde | não |
| **5.** O blinky com `delay(500)` | sim |
| **6.** Parar dentro da interrupção com o gdb | sim |
| Fechamento e perguntas | não |

O roteiro completo está em [`exercicios/01-roteiro-guiado.md`](exercicios/01-roteiro-guiado.md).

## Prática em casa

Faz parte do conteúdo do laboratório. A prova pode cobrar a **teoria por trás** dessas práticas (o porquê dos resultados), e não a execução da prática em si.

Tudo que **não** precisa da placa está marcado como "sem placa" no roteiro e nas listas.

| Arquivo | Conteúdo |
|---|---|
| [`exercicios/01-roteiro-guiado.md`](exercicios/01-roteiro-guiado.md) | passo a passo + práticas em casa |
| [`exercicios/02-lista-arquitetura-cortex-m.md`](exercicios/02-lista-arquitetura-cortex-m.md) | lista: exceções, pilha, prioridades |
| [`exercicios/03-lista-perifericos-stm32.md`](exercicios/03-lista-perifericos-stm32.md) | lista: RCC, clock, SysTick, GPIO |
