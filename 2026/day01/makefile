CC      = clang

SRC = main.c pt1.c pt2.c
BIN = main
FILE = input.in
TEST = test.in

all: $(BIN)

$(BIN): $(SRC)
	@$(CC) $^ $(LDFLAGS) -o $@

run: $(BIN)
	./$(BIN) $(FILE)

# Debug mode: Add the debug flag for lldb`
debug:  
	@$(CC) -g -O0 $(SRC) $(LDFLAGS) -o $(BIN)

# Same only with tests
test : $(BIN)
	./$(BIN) $(TEST)

clean:
	@echo "Cleaning up/"
	@rm -f $(BIN)
	@rm -rf $(BIN).dSYM*

.PHONY: all run test debug clean
