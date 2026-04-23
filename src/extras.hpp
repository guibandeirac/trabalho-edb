#ifndef EXTRAS_HPP
#define EXTRAS_HPP

#include <vector>
#include <string>
#include <functional>
#include <tuple>

enum class Categoria { BUSCA, ORDENACAO };

using FuncBusca     = std::function<int(const std::vector<int>&, int)>;
using FuncOrdenacao = std::function<void(std::vector<int>&)>;

struct AlgoritmoExtra {
    std::string nome;
    Categoria categoria;
    FuncBusca func_busca;
    FuncOrdenacao func_ordenacao;
    std::vector<int> tamanhos;
};

std::vector<AlgoritmoExtra> registrar_extras();

#endif
