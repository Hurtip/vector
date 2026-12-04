# Changelog

[Português](CHANGELOG.md) | [English](CHANGELOG.en.md)

Todas as alterações relevantes da biblioteca Vector
serão registradas neste documento.

O projeto adota o versionamento semântico e utiliza
o formato Keep a Changelog como referência.

## [Unreleased]

## [0.1.0-alpha.1] - 2026-12-03

### Adicionado

- Infraestrutura inicial da biblioteca Vector em C++17.
- Tipo Vector baseado em std::vector<double>.
- Namespace público hurtip::vector.
- Operação de adição de vetores: add.
- Operação de subtração de vetores: subtract.
- Multiplicação por escalar: scale.
- Produto escalar: dot.
- Produto vetorial tridimensional: cross.
- Magnitude euclidiana: magnitude.
- Normalização de vetores: normalize.
- Distância euclidiana: distance.
- Ângulo entre vetores: angle.
- Validação centralizada de argumentos.
- Tratamento de erros através de exceções padrão do C++.
- Configuração de compilação com CMake.
- Biblioteca estática hurtip_vector.
- Alias público Hurtip::Vector.
- Propagação do requisito de C++17 aos consumidores.
- Geração de código independente de posição.
- Infraestrutura compartilhada de testes.
- Comparação aproximada de valores em ponto flutuante.
- Nove suítes de testes automatizados.
- 217 verificações individuais.
- Integração contínua para Linux, Windows e macOS.
- Configurações Debug e Release na integração contínua.
- Documentação bilíngue em português e inglês.
- Referência completa da API pública.
- Documentação da arquitetura.
- Documentação do comportamento numérico.

### Alterado

- Produto escalar aprimorado com soma compensada
  de Neumaier.
- Centralização dos recursos compartilhados de testes.
- Estratégias numéricas voltadas à redução de riscos
  de overflow e underflow.

### Exemplos

- Exemplo de operações básicas com vetores.
- Exemplo de operações geométricas.
- Exemplo de estabilidade e comportamento numérico.
- Compilação opcional através de `BUILD_EXAMPLES`.
- Três exemplos compilados e executados com sucesso
  no Linux, em Release, com GCC 14.2.0.

### Corrigido

- Divergência numérica no teste de overflow
  intermediário do produto escalar no macOS.
- Desativação da contração automática de ponto
  flutuante com GCC, Clang e Apple Clang.

### Validação

- Compilações Debug e Release aprovadas localmente
  no Linux.
- Testes locais com AddressSanitizer e
  UndefinedBehaviorSanitizer aprovados.
- Consumo da biblioteca por um projeto C++ externo
  validado através do CMake.
- Auditoria técnica e numérica realizada.
- Validação multiplataforma aprovada no Linux, Windows e macOS, nas configurações Debug e Release.

### Limitações conhecidas

- Precisão limitada à representação do tipo double.
- Possibilidade de overflow e underflow.
- Overflow intermediário no produto escalar e vetorial.
- Possível impacto da desativação da contração
  automática no desempenho, ainda não mensurado.
- Política provisória de tratamento de valores não finitos.
- Integração com o runtime da Hurtip ainda indisponível.
- Instalação e exportação pelo CMake ainda indisponíveis.

## Histórico de versões

A primeira versão experimental planejada é:

v0.1.0-alpha.1

Nenhuma versão oficial foi publicada até o momento.
