#include <iostream>
#include <vector>
#include <string>
#include <tuple>

#include "buscas.hpp"
#include "ordenacoes.hpp"
#include "utils.hpp"
#include "extras.hpp"

const std::vector<int> TAMANHOS_BUSCA_SEQ = {
    1000, 5000, 10000, 50000, 100000, 200000, 500000, 1000000
};

const std::vector<int> TAMANHOS_BUSCA_BIN = {
    1000, 10000, 100000, 1000000, 10000000, 100000000
};

const std::vector<int> TAMANHOS_INSERTION = {
    1000, 2000, 5000, 10000, 20000, 30000, 50000
};

const std::vector<int> TAMANHOS_QUICK = {
    1000, 5000, 10000, 50000, 100000, 500000, 1000000
};

const int REPETICOES = 5;
const unsigned SEMENTE = 42;

void experimento_buscas(std::vector<std::tuple<std::string,int,double>>& dados) {
    const int BUSCAS_POR_MEDICAO = 1000;

    std::cout << "\n[busca sequencial]\n";
    for (int n : TAMANHOS_BUSCA_SEQ) {
        auto v = gerar_vetor_ordenado(n);

        double t_seq = medir_tempo_ms([&]() {
            volatile int acc = 0;
            for (int k = 0; k < BUSCAS_POR_MEDICAO; k++) {
                int alvo = (k * 7919) % n;
                acc += busca_sequencial(v, alvo);
            }
            (void)acc;
        }, REPETICOES) / BUSCAS_POR_MEDICAO;

        std::cout << "  n=" << n << "  t=" << t_seq << "ms\n";
        dados.emplace_back("busca_sequencial", n, t_seq);
    }

    std::cout << "\n[busca binaria]\n";
    for (int n : TAMANHOS_BUSCA_BIN) {
        auto v = gerar_vetor_ordenado(n);

        double t_bin = medir_tempo_ms([&]() {
            volatile int acc = 0;
            for (int k = 0; k < BUSCAS_POR_MEDICAO; k++) {
                int alvo = (k * 7919) % n;
                acc += busca_binaria(v, alvo);
            }
            (void)acc;
        }, REPETICOES) / BUSCAS_POR_MEDICAO;

        std::cout << "  n=" << n << "  t=" << t_bin << "ms\n";
        dados.emplace_back("busca_binaria", n, t_bin);
    }
}

void experimento_ordenacoes(std::vector<std::tuple<std::string,int,double>>& dados) {
    std::cout << "\n[insertion sort]\n";
    for (int n : TAMANHOS_INSERTION) {
        auto base = gerar_vetor_aleatorio(n, SEMENTE);

        double t = medir_tempo_ms([&]() {
            auto copia = base;
            insertion_sort(copia);
        }, REPETICOES);

        std::cout << "  n=" << n << "  t=" << t << "ms\n";
        dados.emplace_back("insertion_sort", n, t);
    }

    std::cout << "\n[quick sort]\n";
    for (int n : TAMANHOS_QUICK) {
        auto base = gerar_vetor_aleatorio(n, SEMENTE);

        double t = medir_tempo_ms([&]() {
            auto copia = base;
            quick_sort(copia);
        }, REPETICOES);

        std::cout << "  n=" << n << "  t=" << t << "ms\n";
        dados.emplace_back("quick_sort", n, t);
    }
}

void experimento_extras(std::vector<std::tuple<std::string,int,double>>& dados) {
    auto extras = registrar_extras();
    if (extras.empty()) return;

    std::cout << "\n[extras]\n";
    for (const auto& alg : extras) {
        std::cout << " " << alg.nome << ":\n";
        for (int n : alg.tamanhos) {
            double t = 0.0;

            if (alg.categoria == Categoria::BUSCA) {
                auto v = gerar_vetor_ordenado(n);
                t = medir_tempo_ms([&]() {
                    volatile int acc = 0;
                    for (int k = 0; k < 1000; k++) {
                        int alvo = (k * 7919) % n;
                        acc += alg.func_busca(v, alvo);
                    }
                    (void)acc;
                }, REPETICOES) / 1000.0;
            } else {
                auto base = gerar_vetor_aleatorio(n, SEMENTE);
                t = medir_tempo_ms([&]() {
                    auto copia = base;
                    alg.func_ordenacao(copia);
                }, REPETICOES);
            }

            std::cout << "  n=" << n << "  t=" << t << "ms\n";
            dados.emplace_back(alg.nome, n, t);
        }
    }
}

int main(int argc, char** argv) {
    std::string saida = "dados/resultados.csv";
    if (argc > 1) saida = argv[1];

    std::cout << "=== Analise empirica de complexidade ===\n";
    std::cout << "repeticoes por medicao: " << REPETICOES << " (mediana)\n";

    std::vector<std::tuple<std::string,int,double>> dados;
    dados.reserve(64);

    experimento_buscas(dados);
    experimento_ordenacoes(dados);
    experimento_extras(dados);

    salvar_csv(saida, dados);

    std::cout << "\nfim. agora rode: python3 scripts/analisar.py " << saida << "\n";
    return 0;
}
