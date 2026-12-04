# Arquitetura — Vector

[Português](ARCHITECTURE.md) | [English](../en/ARCHITECTURE.md)

[Voltar ao README](../../README.md)

## Visão geral

A Vector é uma biblioteca de matemática vetorial desenvolvida
em C++17 para o ecossistema Hurtip.

Sua arquitetura prioriza simplicidade, independência,
extensibilidade e facilidade de manutenção.

A implementação não depende diretamente do interpretador
da Hurtip, permitindo sua utilização em projetos C++
independentes.

## Princípios arquiteturais

- Separação entre interface pública e implementação.
- Responsabilidades bem definidas.
- Ausência de dependências externas.
- Preservação dos dados recebidos.
- Validação centralizada de argumentos.
- Testabilidade das operações.
- Integração futura com o Hurtip Library System.

## Organização do projeto

```text
vector/
├── .github/
│   └── workflows/
│       └── ci.yml
├── docs/
│   ├── en/
│   └── pt-br/
├── include/
│   └── vector/
│       └── vector.hpp
├── src/
│   └── vector.cpp
├── tests/
│   ├── CMakeLists.txt
│   ├── test_utils.hpp
│   └── arquivos de teste
├── CMakeLists.txt
├── LICENSE
├── README.md
└── README.en.md
```

## Componentes

| Componente | Responsabilidade |
|---|---|
| include/vector/vector.hpp | Interface pública |
| src/vector.cpp | Implementação das operações |
| tests/test_utils.hpp | Infraestrutura compartilhada de testes |
| tests/ | Testes individuais das operações |
| docs/ | Documentação técnica |
| CMakeLists.txt | Configuração de compilação |
| .github/workflows/ci.yml | Integração contínua |

## Interface pública

O arquivo vector.hpp define o tipo Vector e as assinaturas
das operações disponibilizadas aos consumidores.

```cpp
namespace hurtip::vector
{
    using Vector = std::vector<double>;
}
```

A interface utiliza tipos da biblioteca padrão do C++,
evitando a necessidade de estruturas de dados próprias
nesta fase do desenvolvimento.

A referência completa está disponível em [API.md](API.md).

## Implementação interna

O arquivo vector.cpp concentra a implementação das nove
operações matemáticas iniciais.

As funções auxiliares internas são mantidas em um namespace
anônimo, restringindo sua visibilidade à unidade de tradução.

Essas funções não fazem parte da API pública.

A implementação permanece centralizada em um único arquivo
enquanto sua dimensão e complexidade permitirem uma
manutenção adequada.

Uma divisão futura deverá ser motivada por necessidades
reais de organização e manutenção.

## Fluxo de execução

```text
Aplicação consumidora
         |
         v
Interface pública
         |
         v
Validação de argumentos
         |
         v
Operação matemática
         |
         v
Resultado
```

Quando um argumento não atende ao contrato da operação,
uma exceção apropriada é lançada.

## Validação de argumentos

A implementação utiliza três funções auxiliares:

| Função | Responsabilidade |
|---|---|
| validateNonEmpty | Rejeitar vetores vazios |
| validateSameDimension | Validar vetores não vazios e dimensões iguais |
| validateThreeDimensions | Exigir exatamente três componentes |

As operações normalize e angle também possuem restrições
relacionadas ao domínio matemático aceito.

A função angle utiliza normalize, reutilizando suas
validações e sua estratégia numérica.

## Gerenciamento de memória

O armazenamento dos componentes utiliza std::vector<double>.

A biblioteca utiliza o gerenciamento automático de recursos
oferecido pela biblioteca padrão do C++.

Os vetores de entrada são recebidos por referência constante,
evitando cópias desnecessárias e modificações diretas.

As operações que produzem vetores retornam novos objetos
por valor.

Não há gerenciamento manual de memória na implementação
atual.

## Estado e independência

As operações matemáticas não dependem de um estado global
mutável mantido pela biblioteca.

Cada chamada realiza seus cálculos a partir dos argumentos
recebidos.

A biblioteca não depende de:

- Interpretador da Hurtip.
- Runtime da Hurtip.
- Gerenciador de módulos da Hurtip.
- Serviços externos.
- Bibliotecas matemáticas de terceiros.

Essa independência permite desenvolver, testar e utilizar
a Vector separadamente do restante do ecossistema.

## Sistema de compilação

A compilação é gerenciada pelo CMake.

O alvo principal é:

```cmake
hurtip_vector
```

A biblioteca também disponibiliza o alias:

```cmake
Hurtip::Vector
```

A configuração atual produz uma biblioteca estática.

O requisito de C++17 e o diretório de cabeçalhos públicos
são propagados aos alvos consumidores.

A geração de código independente de posição está habilitada,
facilitando uma possível vinculação futura a bibliotecas
compartilhadas.

### Configuração de ponto flutuante

A compilação com GCC, Clang e Apple Clang utiliza
a opção `-ffp-contract=off` para desativar a contração
automática de operações em ponto flutuante.

Essa configuração busca preservar operações intermediárias
separadas e favorecer a consistência numérica entre plataformas.

A opção é privada ao alvo `hurtip_vector` e não é
propagada aos projetos consumidores.

A configuração do MSVC permanece inalterada.

O uso explícito de `std::fma()` poderá ser avaliado
futuramente, considerando precisão, desempenho e portabilidade.

## Infraestrutura de testes

Cada operação possui um executável de testes independente.

A infraestrutura compartilhada está localizada em:

```text
tests/test_utils.hpp
```

Ela oferece recursos para:

- Registro de verificações aprovadas e reprovadas.
- Comparação de valores em ponto flutuante.
- Verificação de exceções.
- Retorno do estado final dos testes.

Os testes são registrados e executados através do CTest.

As verificações permanecem ativas nas configurações
Debug e Release.

## Integração contínua

O GitHub Actions está configurado para compilar e testar
a biblioteca nos seguintes ambientes:

| Plataforma | Configurações |
|---|---|
| Linux | Debug e Release |
| Windows | Debug e Release |
| macOS | Debug e Release |

Validação multiplataforma aprovada no Linux, Windows e macOS, nas configurações Debug e Release.

A existência dessa configuração não representa, por si só,
uma garantia de compatibilidade entre plataformas.

## Integração futura com a Hurtip

A arquitetura independente permite que a Vector evolua
sem depender diretamente do código-fonte do interpretador.

A integração futura deverá considerar uma camada adaptadora
entre a biblioteca matemática e o Hurtip Library System.

```text
Programa Hurtip
       |
       v
Hurtip Library System
       |
       v
Camada adaptadora
       |
       v
Vector — núcleo C++
```

Essa estrutura representa uma proposta de integração futura,
não uma funcionalidade disponível atualmente.

Os contratos de comunicação, carregamento dinâmico,
conversão de tipos e gerenciamento de erros dependerão
da evolução do Hurtip Library System.

## Evolução arquitetural

Possíveis melhorias futuras incluem:

- Camada adaptadora para a Hurtip.
- Distribuição como biblioteca compartilhada.
- Configuração de instalação e exportação pelo CMake.
- Ampliação da infraestrutura de testes.
- Novas operações matemáticas.

Essas possibilidades não fazem parte da implementação
inicial e deverão ser avaliadas conforme as necessidades
do projeto.

## Estado da arquitetura

A arquitetura encontra-se em desenvolvimento experimental.

Mudanças futuras deverão preservar a simplicidade,
a clareza das responsabilidades e a independência
do núcleo matemático sempre que possível.
