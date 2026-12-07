# Compila o projeto e gera o executavel max_folhas
CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2 -Iinclude
EXECUTAVEL = max_folhas
FONTES = $(wildcard src/*.cpp)

all: $(EXECUTAVEL)

$(EXECUTAVEL): $(FONTES) $(wildcard include/*.hpp)
	$(CXX) $(CXXFLAGS) $(FONTES) -o $(EXECUTAVEL)

# Roda os 3 algoritmos nas instancias pequenas (otimos: p1=5, p2=2, p3=2, p4=4, p5=6)
teste: $(EXECUTAVEL)
	@for instancia in instancias/pequenas/*.txt; do \
		echo "== $$instancia"; \
		./$(EXECUTAVEL) $$instancia guloso | grep -E "^Folhas:|confere|valida"; \
		./$(EXECUTAVEL) $$instancia randomizado 0.1 30 | grep -E "^Folhas:|confere|valida"; \
		./$(EXECUTAVEL) $$instancia reativo 0.05,0.10,0.20 300 30 | grep -E "^Folhas:|confere|valida"; \
	done

clean:
	rm -f $(EXECUTAVEL)

.PHONY: all teste clean
