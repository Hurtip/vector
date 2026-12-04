# Vector

[Português](README.md) | [English](README.en.md)

Uma biblioteca de matemática vetorial desenvolvida em C++17
para o ecossistema Hurtip.

## Visão geral

A Vector oferece operações matemáticas para manipulação
de vetores de dimensões dinâmicas, com foco em simplicidade,
precisão numérica, extensibilidade e facilidade de manutenção.

A biblioteca foi projetada para funcionar de forma independente
do interpretador da Hurtip, permitindo sua utilização em
projetos C++ e sua futura integração com o Hurtip Library System.

## Características

- Desenvolvida em C++17.
- Vetores de dimensões dinâmicas.
- Biblioteca estática.
- API pública independente.
- Sem dependências externas.
- Algoritmos com foco em estabilidade numérica.
- Soma compensada no produto escalar.
- Validação de argumentos.
- Preservação dos vetores originais.
- Integração com CMake e CTest.
- Testes automatizados.

## Operações disponíveis

| Função | Descrição |
|---|---|
| `add()` | Adição de vetores |
| `subtract()` | Subtração de vetores |
| `scale()` | Multiplicação por escalar |
| `dot()` | Produto escalar |
| `cross()` | Produto vetorial tridimensional |
| `magnitude()` | Magnitude euclidiana |
| `normalize()` | Normalização de vetores |
| `distance()` | Distância euclidiana |
| `angle()` | Ângulo entre vetores em radianos |

## Requisitos

- Compilador compatível com C++17.
- CMake 3.16 ou superior.
- Git para obtenção do código-fonte.

## Compilação

```bash
git clone -b feature/initial-implementation https://github.com/Hurtip/vector.git
cd vector

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Durante o desenvolvimento inicial, a implementação completa
está disponível na branch `feature/initial-implementation`.

## Testes

```bash
ctest --test-dir build -C Release --output-on-failure
```

A biblioteca possui atualmente:

- 9 suítes de testes automatizados.
- 217 verificações individuais.
- Testes de propriedades matemáticas.
- Testes de argumentos inválidos.
- Testes de regressão numérica.
- Testes com valores extremos.

As compilações Debug e Release foram validadas no Linux,
assim como a execução com AddressSanitizer e
UndefinedBehaviorSanitizer.

Validação multiplataforma aprovada no Linux, Windows e macOS, nas configurações Debug e Release.

## Exemplo de utilização

```cpp
#include "vector/vector.hpp"

#include <iostream>

int main()
{
    using namespace hurtip::vector;

    const Vector a = {1, 2, 3};
    const Vector b = {4, 5, 6};

    const Vector result = add(a, b);

    for (double component : result)
    {
        std::cout << component << ' ';
    }

    std::cout << '\n';
    std::cout << dot(a, b) << '\n';

    return 0;
}
```

Saída:

```text
5 7 9
32
```

## Exemplos práticos

O diretório `examples/` contém três programas
independentes que demonstram a utilização da biblioteca:

| Exemplo | Descrição |
| --- | --- |
| `basic.cpp` | Operações básicas com vetores |
| `geometry.cpp` | Operações geométricas |
| `numerical.cpp` | Estabilidade e comportamento numérico |

### Compilar os exemplos

```bash
cmake -S . -B build-examples -DBUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-examples --config Release
```

### Executar no Linux e macOS

Com um gerador de configuração única:

```bash
./build-examples/examples/vector_basic_example
./build-examples/examples/vector_geometry_example
./build-examples/examples/vector_numerical_example
```

### Executar no Windows

Com o gerador Visual Studio, utilizando PowerShell:

```powershell
.\build-examples\examples\Release\vector_basic_example.exe
.\build-examples\examples\Release\vector_geometry_example.exe
.\build-examples\examples\Release\vector_numerical_example.exe
```

A compilação dos exemplos é opcional e permanece
desativada por padrão (`BUILD_EXAMPLES=OFF`).

Os três exemplos foram compilados e executados
localmente no Linux, em Release, com GCC 14.2.0.

## Integração com CMake

A Vector pode ser incorporada a outros projetos C++
através de `add_subdirectory()`.

```cmake
add_subdirectory(vector)

target_link_libraries(my_application PRIVATE
    Hurtip::Vector
)
```

O requisito mínimo de C++17 é propagado automaticamente
ao alvo consumidor.

## Estado do desenvolvimento

A Vector encontra-se em desenvolvimento experimental.

As nove operações iniciais estão implementadas e foram
submetidas a uma auditoria técnica e numérica.

A integração com o runtime da Hurtip ainda não está disponível.

A biblioteca possui limitações relacionadas à representação
de números em ponto flutuante, incluindo arredondamento,
overflow e underflow.

A política de tratamento de valores não finitos permanece
em discussão.

## Documentação

- [Referência da API](docs/pt-br/API.md)
- [Arquitetura](docs/pt-br/ARCHITECTURE.md)
- [Comportamento numérico](docs/pt-br/NUMERICAL-BEHAVIOR.md)
- [Histórico de alterações](CHANGELOG.md)

## Ecossistema Hurtip

A Vector faz parte do ecossistema de bibliotecas da Hurtip.

- Linguagem: https://github.com/Hurtip/hurtip
- Organização: https://github.com/Hurtip
- Biblioteca Path: https://github.com/Hurtip/path

## Contribuições

Contribuições, sugestões, propostas técnicas e relatórios
de problemas são bem-vindos.

## Licença

Consulte o arquivo [LICENSE](LICENSE).
