
#############################################################################
# Makefile - Detector de Obstaculos (STM32F411, Cortex-M4)
#
# Baseado na estrutura original disponibilizada pelo professor
# Daniel P. Carvalho (UFU).
#
# Adaptado para o projeto Detector de Obstaculos com Alertas
# Sonoros e Vibratorios.
#
# Uso:
#   make                 compila e gera o firmware
#   make flash           grava o firmware pelo ST-Link
#   make test            executa os testes unitarios no PC
#   make size            exibe o consumo de memoria
#   make symbols         exibe os simbolos do firmware
#   make clean           remove os arquivos gerados
#   make -n              mostra os comandos sem executa-los
#   make -j4             permite ate quatro tarefas paralelas
#   make CC=outro-gcc    sobrescreve o compilador
#
# Arquivos gerados:
#   detector_obstaculos.elf
#   detector_obstaculos.bin
#   detector_obstaculos.map
#
# Requisitos:
#   arm-none-eabi-gcc - Compilacao do firmware
#   openocd           - Gravacao pelo ST-Link
#   gcc               - Testes unitarios no PC
#
# Secoes:
#   1. Toolchain
#   2. Diretorios e flags
#   3. Fontes e objetos
#   4. Regras de compilacao
#   5. Dependencias automaticas de headers
#   6. Limpeza
#   7. Testes no PC
#############################################################################

#############################################################################
# 1. Toolchain
#
# Os programas sao definidos em variaveis para facilitar
# a manutencao e permitir sua substituicao pela linha de comando.
#############################################################################

PROGNAME = detector_obstaculos

CC   = arm-none-eabi-gcc
LD   = arm-none-eabi-gcc
CP   = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size
NM   = arm-none-eabi-nm
RM   = rm -rf

# Gravacao do firmware pelo ST-Link.
#
# O OpenOCD realiza a comunicacao entre o computador,
# o ST-Link e o microcontrolador STM32F411.

OPENOCD  = openocd
OCDFLAGS = -f interface/stlink.cfg -f target/stm32f4x.cfg

#############################################################################
# 2. Diretorios e flags
#############################################################################

# Diretorios dos arquivos gerados durante a compilacao.
#
# OBJDIR - Arquivos objeto (.o).
# DEPDIR - Arquivos de dependencia (.d).
#
# Os diretorios reproduzem a estrutura das pastas
# de codigo-fonte do projeto.

OBJDIR = build
DEPDIR = deps

# Diretorios que contem os arquivos de cabecalho.
#
# A funcao addprefix acrescenta a opcao -I
# antes de cada diretorio.

INCDIRS := armv7m/inc bsp/inc hal/inc stm32/inc

# Flags de compilacao:
#
#   -g                 Informacoes para depuracao.
#
#   -mcpu=cortex-m4    Gera codigo para o nucleo Cortex-M4
#                      utilizado pelo STM32F411.
#
#   -mthumb            Utiliza o conjunto de instrucoes Thumb.
#
#   -O0                Desabilita as otimizacoes para facilitar
#                      a depuracao e o acompanhamento do codigo.
#
#   -Wall              Habilita os avisos mais comuns.
#
#   -ffreestanding     Indica que o firmware nao depende de
#                      um ambiente de execucao convencional.
#
#   -I                 Define os diretorios de cabecalhos.

CFLAGS = -g -mcpu=cortex-m4 -mthumb -O0 -Wall -ffreestanding \
         $(addprefix -I,$(INCDIRS))

# Flags de geracao automatica de dependencias.
#
#   -MMD   Gera as dependencias dos cabecalhos do projeto.
#
#   -MP    Cria alvos auxiliares para os cabecalhos.
#
#   -MF    Define o caminho do arquivo de dependencias.
#
# A variavel automatica $* representa o caminho
# correspondente ao padrao da regra de compilacao.

DEPFLAGS = -MMD -MP -MF $(DEPDIR)/$*.d

# Linker script.
#
# Define a distribuicao das secoes do programa
# nas memorias FLASH e SRAM do STM32F411.

LDSCRIPT = stm32f411-flash.ld

# Flags de linkedicao:
#
#   -mcpu=cortex-m4    Seleciona a arquitetura do processador.
#
#   -mthumb            Mantem a arquitetura Thumb.
#
#   -nostdlib          Nao utiliza as bibliotecas padrao
#                      nem o startup fornecido pelo compilador.
#
#   -T                 Seleciona o linker script do projeto.
#
#   -Wl,-Map           Solicita a geracao de um mapa de memoria.
#
# O arquivo .map permite consultar os enderecos das
# funcoes, variaveis e secoes do firmware.

LFLAGS = -mcpu=cortex-m4 -mthumb -nostdlib \
         -T$(LDSCRIPT) -Wl,-Map=$(PROGNAME).map

#############################################################################
# 3. Fontes e objetos
#
# Diferenca entre "=" e ":=":
#
#   =   Expansao recursiva.
#       O valor e avaliado quando a variavel e utilizada.
#
#   :=  Expansao imediata.
#       O valor e avaliado no momento da definicao.
#############################################################################

# Diretorios que contem os arquivos-fonte.
#
# Todos os arquivos .c dessas pastas sao incluidos
# automaticamente durante a compilacao.
#
# O diretorio "." corresponde a raiz do firmware,
# onde estao main.c e startup.c.
#
# A pasta tests nao faz parte desta lista, pois seus
# arquivos sao compilados separadamente para o PC.

SRCDIRS := . app/src bsp/src hal/src stm32/src armv7m/src

# Localiza automaticamente os arquivos .c.

SRCS := $(foreach d,$(SRCDIRS),$(wildcard $(d)/*.c))

# Converte os caminhos dos arquivos-fonte em
# caminhos dos respectivos arquivos objeto.
#
# Exemplo:
#   app/src/detector_obstaculos.c
#   build/app/src/detector_obstaculos.o

OBJS := $(patsubst %.c,$(OBJDIR)/%.o,$(SRCS))

# Define os caminhos dos arquivos de dependencia.
#
# Exemplo:
#   deps/app/src/detector_obstaculos.d

DEPS := $(patsubst %.c,$(DEPDIR)/%.d,$(SRCS))

#############################################################################
# 4. Regras de compilacao
#
# Formato de uma regra:
#
#   alvo: dependencias
#       comando
#
# As linhas que executam comandos devem comecar
# com TAB, e nao com espacos.
#############################################################################

# Define os alvos que nao correspondem diretamente
# a arquivos existentes no sistema.

.PHONY: all clean flash test size symbols

# Alvo padrao.
#
# Executado quando o usuario digita apenas "make".
#
# Gera o executavel ELF e a imagem binaria
# do firmware.

all: $(PROGNAME).elf $(PROGNAME).bin

# Linkedicao do firmware.
#
# Reune todos os arquivos objeto em um executavel ELF,
# utilizando o linker script do STM32F411.
#
# Tambem gera o arquivo de mapa de memoria (.map).
#
# Variaveis automaticas:
#
#   $@ - Nome do alvo.
#   $< - Primeira dependencia.
#   $^ - Todas as dependencias.
#   $* - Caminho correspondente ao padrao.
#
# O Makefile e o linker script sao dependencias
# para permitir uma nova linkedicao quando forem alterados.

$(PROGNAME).elf: $(OBJS) $(LDSCRIPT) Makefile
	$(LD) $(LFLAGS) $(OBJS) -o $@

# Geracao do arquivo binario.
#
# Extrai do ELF os bytes que serao armazenados
# na memoria FLASH do microcontrolador.
#
# Possui uma regra independente para permitir
# a regeneracao do .bin caso ele seja removido.

$(PROGNAME).bin: $(PROGNAME).elf
	$(CP) -O binary $< $@

# Gravacao do firmware pelo ST-Link.
#
#   program - Grava o firmware.
#   verify  - Verifica os dados gravados.
#   reset   - Reinicia o microcontrolador.
#   exit    - Encerra o OpenOCD.
#
# O firmware e recompilado automaticamente
# antes da gravacao, quando necessario.

flash: $(PROGNAME).elf
	$(OPENOCD) $(OCDFLAGS) -c "program $< verify reset exit"

# Exibe o consumo de memoria do firmware.
#
#   text - Codigo e dados somente para leitura.
#   data - Variaveis inicializadas.
#   bss  - Variaveis com inicializacao em zero.

size: $(PROGNAME).elf
	$(SIZE) $<

# Exibe os simbolos presentes no executavel ELF.
#
# A opcao -n organiza os simbolos por endereco.
#
# Permite consultar funcoes, variaveis e rotinas
# de atendimento de interrupcoes.

symbols: $(PROGNAME).elf
	$(NM) -n $<

# Regra generica de compilacao dos arquivos .c.
#
# Cada arquivo-fonte e compilado separadamente,
# gerando seu respectivo arquivo objeto (.o).
#
# Os diretorios sao criados somente quando necessario.
#
# A dependencia do Makefile garante uma recompilacao
# quando suas configuracoes forem modificadas.

$(OBJDIR)/%.o: %.c Makefile
	@mkdir -p $(dir $@) $(dir $(DEPDIR)/$*.d)
	$(CC) -c $(CFLAGS) $(DEPFLAGS) $< -o $@

#############################################################################
# 5. Dependencias automaticas de headers
#
# Os arquivos .d armazenam as dependencias entre
# os arquivos-fonte e seus respectivos cabecalhos.
#
# Dessa forma, uma alteracao em um arquivo .h provoca
# a recompilacao dos arquivos .c que dependem dele.
#
# O caractere "-" antes de include permite ignorar
# arquivos .d ainda inexistentes, como ocorre
# durante a primeira compilacao.
#############################################################################

-include $(DEPS)

#############################################################################
# 6. Limpeza
#
# Remove os arquivos gerados durante a compilacao
# e os executaveis dos testes unitarios.
#
# Nao remove os arquivos-fonte do projeto.
#############################################################################

clean:
	$(RM) $(OBJDIR) $(DEPDIR) \
	      $(PROGNAME).elf \
	      $(PROGNAME).bin \
	      $(PROGNAME).map

#############################################################################
# 7. Testes no PC
#
# Permite testar partes do firmware sem a necessidade
# do microcontrolador ou dos componentes fisicos.
#
# Os testes sao compilados utilizando o GCC nativo
# do computador, e nao o compilador ARM.
#
# Os testes utilizam assert() para verificar
# o comportamento esperado das funcoes.
#
# Caso algum teste falhe, o make interrompe a execucao
# e apresenta o erro.
#############################################################################

TESTCC    = gcc
TESTFLAGS = -Wall -Wextra -g $(addprefix -I,$(INCDIRS))
TESTDIR   = $(OBJDIR)/test

# Testes unitarios:
#
#   test_regops  - Operacoes sobre registradores.
#   test_delay   - Funcoes relacionadas a temporizacao.
#   test_alerts  - Estados e modos de alerta.
#   test_buttons - Leitura e debounce dos botoes.
#   test_hc_sr04 - Medicao de distancia e timeouts.
#   test_usart   - Comunicacao serial e buffer circular.
#
# O cabecalho simulado em tests/mocks e utilizado
# exclusivamente pelo teste da USART1. Sua pasta deve
# preceder os diretorios de cabecalhos originais.

test:
	@mkdir -p $(TESTDIR)
	$(TESTCC) $(TESTFLAGS) tests/test_regops.c -o $(TESTDIR)/test_regops
	$(TESTDIR)/test_regops
	$(TESTCC) $(TESTFLAGS) tests/test_delay.c hal/src/delay.c -o $(TESTDIR)/test_delay
	$(TESTDIR)/test_delay
	$(TESTCC) $(TESTFLAGS) tests/test_alerts.c hal/src/alerts.c -o $(TESTDIR)/test_alerts
	$(TESTDIR)/test_alerts
	$(TESTCC) $(TESTFLAGS) tests/test_buttons.c hal/src/buttons.c -o $(TESTDIR)/test_buttons
	$(TESTDIR)/test_buttons
	$(TESTCC) $(TESTFLAGS) tests/test_hc_sr04.c hal/src/hc_sr04.c -o $(TESTDIR)/test_hc_sr04
	$(TESTDIR)/test_hc_sr04
	$(TESTCC) -Itests/mocks $(TESTFLAGS) tests/test_usart.c stm32/src/stm32_usart.c -o $(TESTDIR)/test_usart
	$(TESTDIR)/test_usart
	@echo "Todos os seis modulos de testes foram aprovados."
