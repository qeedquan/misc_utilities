BIN=fib

LLVM_CONFIG=llvm-config-22

CC=clang
CXX=clang++

CFLAGS=`$(LLVM_CONFIG) --cflags`
CXXFLAGS=`$(LLVM_CONFIG) --cxxflags`

CLANG_LDFLAGS=
LDFLAGS=$(CLANG_LDFLAGS) `$(LLVM_CONFIG) --ldflags --libs support`

all:
	$(CC) -o $(BIN) *.c $(CFLAGS) $(LDFLAGS)

clean:
	rm -f $(BIN)
