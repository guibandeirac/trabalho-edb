# Análise empírica de complexidade de algoritmos

Trabalho da Unidade I de **IMD0029 - Estruturas de Dados Básicas I** (UFRN/IMD).

A ideia é medir empiricamente o tempo de execução de algoritmos de busca e
ordenação para várias entradas e descobrir, a partir dos dados, qual ordem
de complexidade assintótica melhor descreve o comportamento de cada um.

## Algoritmos analisados

- Busca sequencial
- Busca binária
- Insertion sort
- Quick sort (com pivô do meio)

## Como rodar

Precisa de `g++` (C++17) e Python 3 com `numpy` e `matplotlib`.

```bash
make            # compila
./analise       # roda os experimentos e gera dados/resultados.csv
python3 scripts/analisar.py dados/resultados.csv   # ajuste + gráficos
```

Ou, em um único comando:

```bash
make graficos
```

## Estrutura

```
src/
  buscas.hpp/.cpp        algoritmos de busca
  ordenacoes.hpp/.cpp    algoritmos de ordenação
  utils.hpp/.cpp         medição de tempo, geração de vetores, CSV
  extras.hpp/.cpp        ponto de extensão para algoritmos externos
  main.cpp               harness: orquestra os experimentos
scripts/
  analisar.py            ajuste por mínimos quadrados + plotagem
dados/
  resultados.csv         saída do programa C++ (gerada na execução)
graficos/
  *.png                  gráficos gerados pelo script Python
```

## Plugando algoritmos externos

O enunciado pede que o `main` aceite chamadas a funções externas ao projeto
original. Para isso o projeto tem o arquivo `src/extras.cpp`: é só implementar
sua função lá (ou incluir um header dela) e adicionar uma entrada na lista
retornada por `registrar_extras()`. O `main` chama essa função automaticamente
e o algoritmo é medido e gravado no CSV junto com os outros, sem nenhuma
alteração no `main.cpp`.

Exemplo (já comentado dentro de `extras.cpp`):

```cpp
void meu_sort(std::vector<int>& v) { /* ... */ }

std::vector<AlgoritmoExtra> registrar_extras() {
    return {
        { "meu_sort", Categoria::ORDENACAO,
          nullptr, meu_sort,
          {1000, 5000, 10000, 50000} }
    };
}
```

## Como funciona o ajuste

Para cada algoritmo, o script tenta ajustar os tempos medidos a vários
modelos candidatos da forma `t = a · f(n)` com:

- `f(n) = 1` (constante)
- `f(n) = log₂ n`
- `f(n) = n`
- `f(n) = n log₂ n`
- `f(n) = n²`
- `f(n) = n³`

O coeficiente `a` é estimado por mínimos quadrados (`a = Σ t·f / Σ f²`)
e a qualidade do ajuste é medida pelo coeficiente de determinação R².
O modelo com maior R² é apontado como o melhor ajuste.

## Notas sobre as medições

- Cada medição roda **5 vezes** e usa a **mediana** (mais robusta a outliers).
- As buscas são tão rápidas que uma única chamada mede mais ruído do
  relógio do que o algoritmo. Por isso cada medição executa 1000 buscas
  em loop e divide o tempo total — assim o sinal supera o ruído.
- O insertion sort tem teto de `n = 50.000` porque é O(n²) e acima disso
  vira tortura.
- A busca binária precisa de `n` muito grande (até 10⁸) para que o
  crescimento `log n` seja perceptível acima do overhead de chamada.

## Resultados

Após rodar, os melhores ajustes encontrados foram:

| Algoritmo         | Esperado teórico | Melhor ajuste empírico |
|-------------------|------------------|------------------------|
| busca sequencial  | O(n)             | O(n)                   |
| busca binária     | O(log n)         | O(log n)               |
| insertion sort    | O(n²)            | O(n²)                  |
| quick sort        | O(n log n)       | O(n log n)             |

Ou seja, todos os algoritmos se comportaram empiricamente como prevê
a análise assintótica.
