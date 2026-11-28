BUILD_DIR := build

ifeq ($(OS),Windows_NT)
	BIN := $(BUILD_DIR)/loja_jogos.exe
else
	BIN := $(BUILD_DIR)/loja_jogos
endif

.PHONY: all roda verifica limpa

all:
	cmake -S . -B $(BUILD_DIR) -G "Unix Makefiles"
	cmake --build $(BUILD_DIR)

roda: all
	./$(BIN)

verifica: all
	@out=$$(./$(BIN)); \
	printf "%s\n" "$$out"; \
	last=$$(printf "%s\n" "$$out" | tail -n 1); \
	if [ "$$last" != "vivos=0" ]; then \
		echo "ERRO: ultima linha deveria ser 'vivos=0', mas foi '$$last'"; \
		exit 1; \
	fi

limpa:
	cmake -E rm -rf $(BUILD_DIR)