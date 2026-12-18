# Firmware — Detector de Obstáculos STM32

Firmware em C para a Black Pill STM32F411CEU6, desenvolvido no trabalho individual de Sistemas Embarcados I — FEELT/UFU, por Pedro Emílio de Paula Paiva, a partir da arquitetura didática disponibilizada pelo professor Daniel Pereira de Carvalho.

## Arquitetura

```text
firmware/
├── app/                 Lógica de aplicação (setup/loop)
├── armv7m/              NVIC, SysTick e operações de registradores
├── bsp/                 Mapa de pinos e parâmetros da Black Pill
├── hal/                 Abstrações próprias e drivers de componentes
├── stm32/               Drivers GPIO, RCC, TIM2 e USART1
├── tests/               Testes unitários e mocks
├── exercicios/          Material de laboratório da disciplina
├── main.c               Inicialização e laço principal
├── startup.c            Vetores de interrupção e reset
├── stm32f411-flash.ld   Organização de memória
└── Makefile             Build, gravação e testes
```

O firmware configura diretamente registradores do STM32, sem STM32CubeMX ou HAL da ST. O clock nominal utilizado é o HSI de 16 MHz. O SysTick conta milissegundos, o TIM2 opera a 1 MHz para medir o ECHO e a USART1 recebe comandos por interrupção com buffer circular. A aplicação integra sensor, botões com debounce, alertas luminosos, sonoros e vibratórios e interface serial.

## Compilação

Em Ubuntu ou WSL:

```bash
sudo apt update
sudo apt install make gcc gcc-arm-none-eabi binutils-arm-none-eabi openocd gdb-multiarch usbutils
```

Dentro desta pasta:

```bash
make -B
make size
make symbols
make test
```

| Comando | Finalidade |
| --- | --- |
| `make` | Compilar e gerar ELF e BIN |
| `make flash` | Gravar, verificar e reiniciar via ST-Link |
| `make size` | Exibir o tamanho das seções do firmware |
| `make symbols` | Listar funções e variáveis com seus endereços |
| `make test` | Executar os seis módulos de testes no computador |
| `make clean` | Remover artefatos gerados |

O build gera `detector_obstaculos.elf` (símbolos para depuração), `detector_obstaculos.bin` (imagem binária) e `detector_obstaculos.map` (mapa de memória).

## Gravação e depuração

Conectar o ST-Link ao conector SWD da Black Pill (SWDIO/DIO, SWCLK/SCK e GND), mantendo uma única fonte de alimentação adequada. No WSL 2, disponibilizar previamente o ST-Link pelo USBIPD-WIN e confirmar `lsusb`.

```bash
make flash
```

Alternativamente, com frequência SWD reduzida:

```bash
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "adapter speed 100" -c "program detector_obstaculos.elf verify reset exit"
```

Para depuração, iniciar o OpenOCD em um terminal:

```bash
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "adapter speed 100"
```

Em outro terminal:

```bash
gdb-multiarch detector_obstaculos.elf
```

Comandos GDB previstos para demonstração:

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

Os endereços correspondem a GPIOA_MODER e USART1_BRR. A execução e evidência da sessão no alvo devem ser registradas separadamente.

## Interface serial

USART1: PA9 (TX), PA10 (RX), AF7, 115200 bit/s, 8N1, lógica de 3,3 V. Conectar TX ao RX do CP2102, RX ao TX e GND comum. A telemetria é enviada nominalmente a cada 500 ms quando o monitoramento está ativo.

| Comando ASCII (CR ou LF ao final) | Ação |
| --- | --- |
| `ON`, `OFF` | Liga ou desliga monitoramento |
| `SOUND`, `VIBRATION`, `BOTH` | Seleciona modo |
| `STATUS` | Consulta estado |
| `HELP` | Lista comandos |

## Validação

Os módulos `test_regops`, `test_delay`, `test_alerts`, `test_buttons`, `test_hc_sr04` e `test_usart` foram aprovados em ambiente host. Os resultados não substituem ensaios físicos. A validação integrada e as capturas instrumentais permanecem pendentes.

Para a documentação do hardware, mapa de pinos, cálculos e critérios de teste, consultar o [README principal](../README.md) e a pasta [docs](../docs/).
