CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Isrc

SRCS := src/main.cpp src/buscas.cpp src/ordenacoes.cpp src/utils.cpp src/extras.cpp
OBJS := $(SRCS:.cpp=.o)
BIN := analise

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(BIN)
	./$(BIN)

graficos: run
	python3 scripts/analisar.py dados/resultados.csv

clean:
	rm -f $(OBJS) $(BIN)

.PHONY: all run graficos clean
