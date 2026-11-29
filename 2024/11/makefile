CC      = clang -g
LDFLAGS = -lblackbox

SRC = main.c pt1.c pt2.c
BIN = main
FILE = input.in
TEST = test.in

all: $(BIN)

$(BIN): $(SRC)
	@$(CC) $^ $(LDFLAGS) -o $@

run: $(BIN)
	@./$(BIN) $(FILE)

# Same only with tests
test: $(BIN)
	@./$(BIN) $(TEST)

clean:
	@echo "Cleaning up/"
	@rm -f $(BIN)
	@rm -rf $(BIN).dSYM*

.PHONY: all run test clean
