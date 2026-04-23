#ifndef UTILS_HPP
#define UTILS_HPP

#include <vector>
#include <string>
#include <functional>
#include <tuple>

std::vector<int> gerar_vetor_aleatorio(int n, unsigned semente);
std::vector<int> gerar_vetor_ordenado(int n);
double medir_tempo_ms(std::function<void()> f, int repeticoes);
void salvar_csv(const std::string& caminho,
                const std::vector<std::tuple<std::string,int,double>>& dados);

#endif
