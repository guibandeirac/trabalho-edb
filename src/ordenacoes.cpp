#include "ordenacoes.hpp"
#include <algorithm>

void insertion_sort(std::vector<int>& v) {
    int n = (int)v.size();
    for (int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > chave) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

static int particionar(std::vector<int>& v, int lo, int hi) {
    int meio = lo + (hi - lo) / 2;
    std::swap(v[meio], v[hi]);

    int pivo = v[hi];
    int i = lo - 1;

    for (int j = lo; j < hi; j++) {
        if (v[j] <= pivo) {
            i++;
            std::swap(v[i], v[j]);
        }
    }
    std::swap(v[i + 1], v[hi]);
    return i + 1;
}

static void quick_rec(std::vector<int>& v, int lo, int hi) {
    if (lo < hi) {
        int p = particionar(v, lo, hi);
        quick_rec(v, lo, p - 1);
        quick_rec(v, p + 1, hi);
    }
}

void quick_sort(std::vector<int>& v) {
    if (v.empty()) return;
    quick_rec(v, 0, (int)v.size() - 1);
}
