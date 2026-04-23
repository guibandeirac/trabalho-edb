#include "buscas.hpp"

int busca_sequencial(const std::vector<int>& v, int alvo) {
    for (int i = 0; i < (int)v.size(); i++) {
        if (v[i] == alvo) return i;
    }
    return -1;
}

int busca_binaria(const std::vector<int>& v, int alvo) {
    int esq = 0;
    int dir = (int)v.size() - 1;

    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        if (v[meio] == alvo) {
            return meio;
        } else if (v[meio] < alvo) {
            esq = meio + 1;
        } else {
            dir = meio - 1;
        }
    }
    return -1;
}
