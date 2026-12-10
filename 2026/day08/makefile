SRC = main.c pt1.c pt2.c
BIN = main

all: $(BIN)

$(BIN): $(SRC)
	@$(CC) $^ $(LDFLAGS) -o $@

# Debug mode: Add the debug flag for lldb`
debug:  
	@$(CC) -g -O0 $(SRC) $(LDFLAGS) -o $(BIN)

clean:
	@echo "Cleaning up/"
	@rm -f $(BIN)
	@rm -rf $(BIN).dSYM*

.PHONY: all debug clean
