BIN=format

LLVM_CONFIG=llvm-config-22

CC=clang
CXX=clang++

CFLAGS=`$(LLVM_CONFIG) --cflags`
CXXFLAGS=`$(LLVM_CONFIG) --cxxflags`

CLANG_LDFLAGS=-lclangFormat \
			  -lclangToolingInclusions \
			  -lclangToolingCore \
			  -lclangRewrite \
			  -lclangLex \
			  -lclangBasic \
			  -lclangAST
LDFLAGS=$(CLANG_LDFLAGS) `$(LLVM_CONFIG) --ldflags --libs support`

all:
	$(CXX) -o $(BIN) *.cpp $(CXXFLAGS) $(LDFLAGS)

clean:
	rm -f $(BIN)
