BUILD_DIR := build

ifeq ($(OS),Windows_NT)
	BIN := $(BUILD_DIR)/loja_jogos.exe
	BIN_GUI := $(BUILD_DIR)/loja_jogos_gui.exe
else
	BIN := $(BUILD_DIR)/loja_jogos
	BIN_GUI := $(BUILD_DIR)/loja_jogos_gui
endif

.PHONY: all sem_gui roda roda_gui verifica limpa

all:
	cmake -S . -B $(BUILD_DIR) -G "Unix Makefiles" -DCOM_GUI=ON
	cmake --build $(BUILD_DIR)

sem_gui:
	cmake -S . -B $(BUILD_DIR) -G "Unix Makefiles" -DCOM_GUI=OFF
	cmake --build $(BUILD_DIR)

roda: all
	./$(BIN)

roda_gui: all
	./$(BIN_GUI)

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
