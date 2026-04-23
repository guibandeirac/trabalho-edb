#include "utils.hpp"
#include <random>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <iostream>

std::vector<int> gerar_vetor_aleatorio(int n, unsigned semente) {
    std::mt19937 rng(semente);
    std::uniform_int_distribution<int> dist(0, n * 10);

    std::vector<int> v(n);
    for (int i = 0; i < n; i++) {
        v[i] = dist(rng);
    }
    return v;
}

std::vector<int> gerar_vetor_ordenado(int n) {
    std::vector<int> v(n);
    for (int i = 0; i < n; i++) v[i] = i;
    return v;
}

double medir_tempo_ms(std::function<void()> f, int repeticoes) {
    using clock = std::chrono::high_resolution_clock;
    std::vector<double> tempos;
    tempos.reserve(repeticoes);

    for (int i = 0; i < repeticoes; i++) {
        auto inicio = clock::now();
        f();
        auto fim = clock::now();
        double ms = std::chrono::duration<double, std::milli>(fim - inicio).count();
        tempos.push_back(ms);
    }

    std::sort(tempos.begin(), tempos.end());
    int meio = repeticoes / 2;
    if (repeticoes % 2 == 0) {
        return (tempos[meio - 1] + tempos[meio]) / 2.0;
    }
    return tempos[meio];
}

void salvar_csv(const std::string& caminho,
                const std::vector<std::tuple<std::string,int,double>>& dados) {
    std::ofstream out(caminho);
    if (!out) {
        std::cerr << "erro ao abrir " << caminho << " para escrita\n";
        return;
    }
    out << "algoritmo,n,tempo_ms\n";
    for (const auto& [alg, n, t] : dados) {
        out << alg << "," << n << "," << t << "\n";
    }
    out.close();
    std::cout << "CSV salvo em: " << caminho << "\n";
}
