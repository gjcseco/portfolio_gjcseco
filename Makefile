.PHONY: all clean build debug release help

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I./include
CFLAGS_DEBUG = $(CFLAGS) -g -O0 -DDEBUG
CFLAGS_RELEASE = $(CFLAGS) -O2 -DNDEBUG

LDFLAGS = -lpthread

SRC_DIR = src
BIN_DIR = bin

COMMON_OBJS = src/error.o src/ipc_utils.o src/signals.o src/string_utils.o

all: release

debug: CFLAGS += $(CFLAGS_DEBUG)
debug: clean bin/balcao bin/cliente bin/medico
	@echo "Debug build complete"

release: CFLAGS += $(CFLAGS_RELEASE)
release: clean bin/balcao bin/cliente bin/medico
	@echo "Release build complete"

bin:
	@mkdir -p bin

bin/balcao: bin src/balcao.o $(COMMON_OBJS)
	$(CC) src/balcao.o $(COMMON_OBJS) -o bin/balcao $(LDFLAGS)
	@echo "Built: bin/balcao"

bin/cliente: bin src/cliente.o $(COMMON_OBJS)
	$(CC) src/cliente.o $(COMMON_OBJS) -o bin/cliente $(LDFLAGS)
	@echo "Built: bin/cliente"

bin/medico: bin src/medico.o $(COMMON_OBJS)
	$(CC) src/medico.o $(COMMON_OBJS) -o bin/medico $(LDFLAGS)
	@echo "Built: bin/medico"

bin/classificador: bin src/classificador.c
	$(CC) $(CFLAGS) src/classificador.c -o bin/classificador
	@echo "Built: bin/classificador"

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f src/*.o
	@rm -f bin/balcao bin/cliente bin/medico bin/classificador
	@rm -f fifoBalcao* con* cli* med*
	@echo "Clean complete"

distclean: clean
	@rm -rf bin
	@echo "Distribution clean complete"

help:
	@echo "MEDICALso - Healthcare System Build"
	@echo ""
	@echo "Usage:"
	@echo "  make              - Build release version"
	@echo "  make debug        - Build debug version"
	@echo "  make clean        - Remove binaries"
	@echo "  make distclean    - Remove everything"
	@echo "  make help         - Show this help"
