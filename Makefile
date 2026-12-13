BUILD_DIR := build
BIN_CLI := $(BUILD_DIR)/rpg_app
BIN_GUI := $(BUILD_DIR)/rpg_gui

.PHONY: all roda gui sem-gui verifica limpa

all:
	cmake -S . -B $(BUILD_DIR) -DCONSTRUIR_GUI=ON
	cmake --build $(BUILD_DIR)

roda: all
	./$(BIN_CLI)

gui: all
	./$(BIN_GUI)

sem-gui: limpa
	cmake -S . -B $(BUILD_DIR) -DCONSTRUIR_GUI=OFF
	cmake --build $(BUILD_DIR)

verifica: all
	@echo "Executando verificacao..."
	@OUT=$$(./$(BIN_CLI)); \
	echo "$$OUT"; \
	LAST_LINE=$$(echo "$$OUT" | tail -n 1); \
	if [ "$$LAST_LINE" = "vivos=0" ]; then \
		echo "[OK] Portao passou: ultima linha e vivos=0"; \
	else \
		echo "[ERRO] Esperado 'vivos=0', obtido '$$LAST_LINE'"; \
		exit 1; \
	fi

limpa:
	rm -rf $(BUILD_DIR)