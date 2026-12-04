# Referência da API — Vector

[Português](API.md) | [English](../en/API.md)

[Voltar ao README](../../README.md)

## Introdução

Este documento descreve a API pública da biblioteca Vector,
seus contratos, parâmetros, retornos, exceções e complexidade
computacional.

## Cabeçalho público

```cpp
#include "vector/vector.hpp"
```

Os exemplos de utilização pressupõem a inclusão do cabeçalho `vector/vector.hpp` e o uso do namespace `hurtip::vector`.

Todas as operações estão disponíveis no namespace:

```cpp
hurtip::vector
```

## Tipo Vector

```cpp
using Vector = std::vector<double>;
```

O tipo Vector representa um vetor de dimensão dinâmica,
cujos componentes são armazenados como valores double.

Exemplos:

```cpp
Vector a = {5};
Vector b = {1, 2};
Vector c = {1, 2, 3};
Vector d = {1, 2, 3, 4};
```

A dimensão é determinada pela quantidade de componentes.

## Contratos gerais

- As operações exigem vetores não vazios.
- Operações binárias exigem dimensões iguais.
- O produto vetorial exige exatamente três dimensões.
- Os vetores recebidos não são modificados.
- Os resultados vetoriais são retornados por valor.
- Os cálculos utilizam aritmética de ponto flutuante double.
- Os ângulos são expressos em radianos.

## Operações

### add

Realiza a adição componente a componente de dois vetores.

#### Assinatura

```cpp
Vector add(const Vector& a, const Vector& b);
```

#### Parâmetros

- `a`: primeiro vetor.
- `b`: segundo vetor.

#### Retorno

Um novo vetor contendo a soma dos componentes correspondentes.

#### Exceções

- `std::invalid_argument`: vetor vazio ou dimensões diferentes.

#### Complexidade

- Tempo: O(n).
- Espaço auxiliar: O(1).
- Espaço do resultado: O(n).

#### Exemplo

```cpp
Vector result = add({1, 2, 3}, {4, 5, 6});
// {5, 7, 9}
```

### subtract

Realiza a subtração componente a componente de dois vetores.

#### Assinatura

```cpp
Vector subtract(const Vector& a, const Vector& b);
```

#### Parâmetros

- `a`: vetor minuendo.
- `b`: vetor subtraendo.

#### Retorno

Um novo vetor contendo a diferença entre os componentes
correspondentes.

#### Exceções

- `std::invalid_argument`: vetor vazio ou dimensões diferentes.

#### Complexidade

- Tempo: O(n).
- Espaço auxiliar: O(1).
- Espaço do resultado: O(n).

#### Exemplo

```cpp
Vector result = subtract({5, 7, 9}, {1, 2, 3});
// {4, 5, 6}
```

### scale

Multiplica todos os componentes de um vetor por um escalar.

#### Assinatura

```cpp
Vector scale(const Vector& value, double scalar);
```

#### Parâmetros

- `value`: vetor de entrada.
- `scalar`: fator de multiplicação.

#### Retorno

Um novo vetor contendo os componentes multiplicados pelo escalar.

#### Exceções

- `std::invalid_argument`: vetor vazio.

#### Complexidade

- Tempo: O(n).
- Espaço auxiliar: O(1).
- Espaço do resultado: O(n).

#### Exemplo

```cpp
Vector result = scale({1, 2, 3}, 2);
// {2, 4, 6}
```

### dot

Calcula o produto escalar de dois vetores.

#### Assinatura

```cpp
double dot(const Vector& a, const Vector& b);
```

#### Parâmetros

- `a`: primeiro vetor.
- `b`: segundo vetor.

#### Retorno

A soma dos produtos dos componentes correspondentes.

#### Exceções

- `std::invalid_argument`: vetor vazio ou dimensões diferentes.

#### Complexidade

- Tempo: O(n).
- Espaço auxiliar: O(1).

#### Exemplo

```cpp
double result = dot({1, 2, 3}, {4, 5, 6});
// 32
```

#### Comportamento numérico

A implementação utiliza soma compensada de Neumaier
para reduzir erros de acumulação e cancelamento numérico.

Quando um produto, uma soma intermediária ou a correção
se torna não finita, a operação é recalculada utilizando
a acumulação convencional.

A compensação não elimina erros de arredondamento dos
produtos individuais, overflow ou underflow.

A contração automática de operações em ponto flutuante
é desativada na compilação da biblioteca com GCC, Clang
e Apple Clang para preservar operações intermediárias
separadas e favorecer a consistência numérica.

Essa configuração não elimina overflow intermediário
nem garante resultados idênticos entre plataformas.

### cross

Calcula o produto vetorial de dois vetores tridimensionais.

#### Assinatura

```cpp
Vector cross(const Vector& a, const Vector& b);
```

#### Parâmetros

- `a`: primeiro vetor tridimensional.
- `b`: segundo vetor tridimensional.

#### Retorno

Um novo vetor tridimensional correspondente ao produto vetorial.

#### Exceções

- `std::invalid_argument`: qualquer vetor cuja dimensão seja
  diferente de três.

#### Complexidade

- Tempo: O(1).
- Espaço auxiliar: O(1).
- Espaço do resultado: O(1).

#### Exemplo

```cpp
Vector result = cross({1, 0, 0}, {0, 1, 0});
// {0, 0, 1}
```

#### Comportamento numérico

A implementação utiliza diretamente as multiplicações
e subtrações da fórmula do produto vetorial.

Valores extremos podem produzir overflow, underflow
ou cancelamento numérico.

### magnitude

Calcula a magnitude euclidiana de um vetor.

#### Assinatura

```cpp
double magnitude(const Vector& value);
```

#### Parâmetros

- `value`: vetor de entrada.

#### Retorno

A norma euclidiana do vetor.

#### Exceções

- `std::invalid_argument`: vetor vazio.

#### Complexidade

- Tempo: O(n).
- Espaço auxiliar: O(1).

#### Exemplo

```cpp
double result = magnitude({3, 4});
// 5
```

#### Comportamento numérico

A implementação utiliza std::hypot de forma iterativa
para reduzir riscos de overflow e underflow intermediários.

Um vetor nulo possui magnitude zero.

Resultados cuja magnitude excede a capacidade de representação
do tipo double ainda podem produzir infinito.

### normalize

Calcula um vetor unitário com a mesma direção do vetor original.

#### Assinatura

```cpp
Vector normalize(const Vector& value);
```

#### Parâmetros

- `value`: vetor finito e não nulo.

#### Retorno

Um novo vetor com magnitude aproximadamente igual a um.

#### Exceções

- `std::invalid_argument`: vetor vazio.
- `std::domain_error`: vetor nulo.
- `std::domain_error`: presença de componentes NaN ou infinitos.

#### Complexidade

- Tempo: O(n).
- Espaço auxiliar: O(1).
- Espaço do resultado: O(n).

#### Exemplo

```cpp
Vector result = normalize({3, 4});
// Aproximadamente {0.6, 0.8}
```

#### Comportamento numérico

Antes de calcular a magnitude, os componentes são
redimensionados pelo maior valor absoluto encontrado.

Essa estratégia reduz riscos de overflow e underflow
durante a normalização de vetores com valores extremos.

Componentes muito pequenos em relação ao maior componente
ainda podem perder precisão ou se tornar zero.

### distance

Calcula a distância euclidiana entre dois vetores.

#### Assinatura

```cpp
double distance(const Vector& a, const Vector& b);
```

#### Parâmetros

- `a`: primeiro vetor.
- `b`: segundo vetor.

#### Retorno

A distância euclidiana entre os vetores.

#### Exceções

- `std::invalid_argument`: vetor vazio ou dimensões diferentes.

#### Complexidade

- Tempo: O(n).
- Espaço auxiliar: O(1).

#### Exemplo

```cpp
double result = distance({0, 0}, {3, 4});
// 5
```

#### Comportamento numérico

A implementação utiliza std::hypot iterativamente
sobre as diferenças dos componentes correspondentes.

Essa estratégia evita a necessidade de criar um vetor
intermediário de diferenças.

As subtrações individuais continuam sujeitas aos limites
da representação em ponto flutuante.

### angle

Calcula o menor ângulo entre dois vetores.

#### Assinatura

```cpp
double angle(const Vector& a, const Vector& b);
```

#### Parâmetros

- `a`: primeiro vetor finito e não nulo.
- `b`: segundo vetor finito e não nulo.

#### Retorno

O ângulo em radianos, no intervalo de zero a pi.

#### Exceções

- `std::invalid_argument`: vetor vazio ou dimensões diferentes.
- `std::domain_error`: qualquer vetor nulo.
- `std::domain_error`: presença de componentes NaN ou infinitos.

#### Complexidade

- Tempo: O(n).
- Espaço auxiliar: O(n).

#### Exemplo

```cpp
double result = angle({1, 0}, {0, 1});
// Aproximadamente 1.5707963267948966
```

#### Comportamento numérico

Os vetores são normalizados antes do cálculo.

A implementação utiliza a seguinte relação:

```text
angle = 2 * atan2(||u - v||, ||u + v||)
```

Onde u e v representam os vetores normalizados.

Essa abordagem melhora a estabilidade do cálculo para
vetores quase paralelos ou quase antiparalelos.

Ângulos extremamente pequenos ainda podem sofrer
perda de precisão ou underflow.

## Resumo de complexidade

Na tabela abaixo, n representa a quantidade de componentes.
O espaço auxiliar não inclui o armazenamento do resultado.

| Operação | Tempo | Espaço auxiliar | Espaço do resultado |
|---|---|---|---|
| add | O(n) | O(1) | O(n) |
| subtract | O(n) | O(1) | O(n) |
| scale | O(n) | O(1) | O(n) |
| dot | O(n) | O(1) | O(1) |
| cross | O(1) | O(1) | O(1) |
| magnitude | O(n) | O(1) | O(1) |
| normalize | O(n) | O(1) | O(n) |
| distance | O(n) | O(1) | O(1) |
| angle | O(n) | O(n) | O(1) |

## Tratamento de erros

A biblioteca utiliza exceções da biblioteca padrão do C++.

| Exceção | Finalidade |
|---|---|
| std::invalid_argument | Argumentos estruturalmente inválidos |
| std::domain_error | Operações fora do domínio aceito |

Operações que alocam memória também podem propagar exceções
da biblioteca padrão relacionadas à alocação.

Exemplo:

```cpp
#include "vector/vector.hpp"

#include <iostream>
#include <stdexcept>

int main()
{
    using namespace hurtip::vector;

    try
    {
        Vector result = normalize({0, 0, 0});
    }
    catch (const std::domain_error& error)
    {
        std::cerr << error.what() << '\n';
    }

    return 0;
}
```

## Valores não finitos

Atualmente, normalize e angle rejeitam explicitamente
componentes NaN e infinitos.

As demais operações não realizam essa validação explícita
e seguem o comportamento das operações de ponto flutuante
e das funções matemáticas utilizadas.

A política definitiva de tratamento de valores não finitos
permanece em discussão.

## Limitações

- A precisão está limitada à representação do tipo double.
- Resultados matemáticos podem sofrer arredondamento.
- Overflow e underflow não são completamente eliminados.
- Resultados numericamente idênticos entre plataformas
  e compiladores não são garantidos.
- A integração com o runtime da Hurtip ainda não está
  disponível.

## Estado da API

A API encontra-se em desenvolvimento experimental e poderá
sofrer alterações antes de uma versão estável.
