# Comportamento numérico — Vector

[Português](NUMERICAL-BEHAVIOR.md) | [English](../en/NUMERICAL-BEHAVIOR.md)

[Voltar ao README](../../README.md)

## Introdução

Este documento descreve as estratégias numéricas,
as decisões de implementação e as limitações conhecidas
da biblioteca Vector.

O objetivo é oferecer operações matemáticas previsíveis,
considerando os limites da aritmética de ponto flutuante.

## Representação numérica

Os componentes dos vetores são armazenados utilizando
o tipo double da linguagem C++.

```cpp
using Vector = std::vector<double>;
```

Essa representação oferece um equilíbrio entre precisão,
desempenho e facilidade de integração.

Entretanto, nem todos os números reais podem ser
representados exatamente.

Os resultados estão sujeitos a:

- Arredondamento.
- Perda de precisão.
- Cancelamento numérico.
- Overflow.
- Underflow.

A biblioteca não utiliza aritmética de precisão arbitrária.

## Princípios numéricos

As decisões de implementação consideram:

- Precisão dos resultados.
- Estabilidade numérica.
- Desempenho computacional.
- Previsibilidade do comportamento.
- Simplicidade de manutenção.
- Compatibilidade entre plataformas.

A estabilidade numérica não representa uma garantia
de resultados matematicamente exatos.

## Adição, subtração e multiplicação por escalar

As operações add, subtract e scale utilizam diretamente
a aritmética de ponto flutuante do C++.

Cada componente é calculado independentemente.

Essas operações permanecem sujeitas aos limites
de representação do tipo double.

## Produto escalar

A implementação inicial do produto escalar utilizava
acumulação convencional.

```cpp
result += a[i] * b[i];
```

Durante a auditoria numérica, foram identificadas
perdas de precisão em situações de cancelamento.

Exemplo:

```cpp
dot({1e16, 1, -1e16}, {1, 1, 1});
```

O resultado matemático esperado é 1.

A acumulação convencional pode produzir zero,
perdendo a contribuição intermediária.

### Soma compensada de Neumaier

A implementação atual utiliza soma compensada
de Neumaier para reduzir erros de acumulação.

A estratégia mantém duas variáveis:

- sum: soma principal.
- correction: compensação dos erros de arredondamento.

O resultado final é obtido por:

```cpp
return sum + correction;
```

Essa abordagem preserva melhor pequenas contribuições
durante a acumulação de valores com magnitudes diferentes.

### Tratamento de resultados não finitos

Quando um produto, uma soma intermediária ou a correção
se torna não finita, a implementação retorna ao cálculo
por acumulação convencional.

Essa estratégia evita continuar a compensação utilizando
valores intermediários não finitos.

Entretanto, ela não elimina overflow nos produtos
individuais nem garante resultados idênticos entre
compiladores.

### Limitações

- Erros nos produtos individuais não são compensados.
- Produtos muito grandes podem produzir infinito.
- Produtos muito pequenos podem sofrer underflow.
- A compensação possui custo computacional adicional.
- Overflow intermediário permanece possível.
- A contração automática de ponto flutuante é desativada
  com GCC, Clang e Apple Clang.

## Produto vetorial

O produto vetorial utiliza diretamente as operações
matemáticas da fórmula tridimensional.

```text
x = ay * bz - az * by
y = az * bx - ax * bz
z = ax * by - ay * bx
```

Essa implementação prioriza simplicidade e clareza.

Entretanto, valores extremos podem produzir overflow
nos produtos intermediários, mesmo quando o resultado
matemático final seria representável.

Vetores paralelos com componentes extremamente grandes
podem produzir resultados não finitos devido a essa
limitação.

Uma estratégia mais robusta poderá ser avaliada
em versões futuras.

## Magnitude

A magnitude euclidiana utiliza std::hypot iterativamente.

```cpp
result = std::hypot(result, component);
```

Essa estratégia reduz os riscos associados ao cálculo
direto dos quadrados dos componentes.

Por exemplo:

```cpp
magnitude({1e200, 1e200});
```

O resultado esperado é aproximadamente:

```text
1.414213562373095e200
```

O cálculo direto dos quadrados poderia produzir
overflow intermediário.

A utilização de std::hypot não elimina overflow
quando a magnitude final excede o intervalo
representável pelo tipo double.

## Normalização

A normalização utiliza uma estratégia de
redimensionamento dos componentes.

O processo consiste em:

1. Validar os componentes.
2. Encontrar o maior valor absoluto.
3. Dividir os componentes por esse valor.
4. Calcular a magnitude do vetor redimensionado.
5. Dividir os componentes pela magnitude obtida.

Essa estratégia reduz riscos de overflow e underflow
durante a normalização.

Exemplo:

```cpp
normalize({1e200, 1e200});
```

Resultado aproximado:

```text
{0.7071067811865475, 0.7071067811865475}
```

Componentes muito pequenos em relação ao maior
componente ainda podem perder precisão ou se tornar zero.

Vetores nulos e vetores com componentes não finitos
são rejeitados pela implementação atual.

## Distância euclidiana

A distância utiliza std::hypot iterativamente sobre
as diferenças dos componentes.

```cpp
result = std::hypot(result, a[i] - b[i]);
```

Essa estratégia reduz riscos numéricos associados
à soma direta dos quadrados.

Também evita a alocação de um vetor intermediário
de diferenças.

As subtrações individuais continuam sujeitas
a arredondamento e overflow.

## Ângulo entre vetores

O cálculo do ângulo utiliza inicialmente a
normalização dos dois vetores.

A relação utilizada é:

```text
angle = 2 * atan2(||u - v||, ||u + v||)
```

Onde u e v são os vetores normalizados.

Essa abordagem foi escolhida para melhorar a estabilidade
numérica em situações envolvendo vetores quase paralelos
ou quase antiparalelos.

O resultado é expresso em radianos.

### Limitações

- A normalização pode introduzir arredondamento.
- Componentes extremamente pequenos podem perder precisão.
- Ângulos extremamente pequenos podem sofrer underflow.
- O resultado não possui garantia de precisão absoluta.

## Valores não finitos

Valores não finitos incluem:

- NaN.
- Infinito positivo.
- Infinito negativo.

A política atual é provisória.

| Operação | Rejeição explícita de valores não finitos |
|---|---|
| add | Não |
| subtract | Não |
| scale | Não |
| dot | Não |
| cross | Não |
| magnitude | Não |
| normalize | Sim |
| distance | Não |
| angle | Sim |

As operações que não rejeitam explicitamente esses
valores seguem o comportamento das operações aritméticas
e das funções matemáticas utilizadas.

Isso não significa que todas as operações propaguem
NaN e infinito da mesma maneira.

A política definitiva deverá considerar:

- Consistência matemática.
- Flexibilidade para o programador.
- Facilidade de identificação de erros.
- Aplicações científicas.
- Compatibilidade com o ecossistema Hurtip.
- Facilidade de manutenção.

## Comparação de resultados

A infraestrutura de testes oferece uma função
auxiliar chamada almostEqual.

Ela permite comparar resultados utilizando
tolerâncias relativas e absolutas.

A tolerância relativa padrão é 1e-12.
A tolerância absoluta padrão é zero.

Essas tolerâncias pertencem à infraestrutura
de testes e não representam uma garantia de erro
máximo para todas as operações da biblioteca.

A comparação aproximada não faz parte da API pública.

## Desempenho e precisão

Durante a auditoria, foram comparadas a acumulação
convencional e a soma compensada do produto escalar.

Em um benchmark local com vetores de 100000 componentes,
a implementação compensada apresentou um tempo médio
aproximadamente 3.64 vezes maior.

A diferença média observada foi de aproximadamente
0.219 milissegundo por operação.

Esses resultados são específicos do ambiente,
dos dados e da configuração utilizados no benchmark.

Não representam uma garantia de desempenho
em outros sistemas.

A implementação compensada foi mantida devido
à melhoria observada na precisão da acumulação.

## Validação numérica

A infraestrutura atual contém nove suítes
e 217 verificações individuais.

Os testes incluem:

- Operações matemáticas básicas.
- Propriedades matemáticas.
- Cancelamento numérico.
- Valores extremos.
- Overflow e underflow.
- Vetores nulos.
- Valores não finitos.
- Argumentos estruturalmente inválidos.

As compilações Debug e Release foram aprovadas
localmente no Linux.

A execução local com AddressSanitizer e
UndefinedBehaviorSanitizer também foi aprovada.

Esses resultados não garantem a ausência
de todos os possíveis problemas numéricos.

## Compatibilidade entre plataformas

A integração contínua está configurada para:

- Linux.
- Windows.
- macOS.

Cada plataforma possui configurações Debug e Release.

Durante a validação inicial, foi identificada uma
divergência no teste de overflow intermediário
do produto escalar no macOS.

A divergência observada foi resolvida após a desativação
da contração automática de operações em ponto flutuante
com a opção `-ffp-contract=off`.

Esse resultado reforça a hipótese de que a contração
automática influenciava o comportamento observado.

### Contração de ponto flutuante e FMA

O FMA (Fused Multiply-Add) combina uma multiplicação
e uma soma em uma operação com arredondamento único.

Essa técnica pode oferecer benefícios de precisão
e desempenho, mas também alterar o comportamento
de resultados intermediários.

A configuração atual prioriza a consistência numérica
e preserva operações intermediárias separadas.

O impacto dessa decisão no desempenho ainda não foi medido.

O uso explícito de `std::fma()` permanece disponível
para futuras melhorias dos algoritmos.

Diferenças entre compiladores, arquiteturas,
bibliotecas matemáticas e estratégias de avaliação
de expressões podem influenciar os resultados.

A validação multiplataforma foi aprovada no Linux,
Windows e macOS, em Debug e Release.

A aprovação dos testes não garante resultados
numericamente idênticos entre plataformas e compiladores.

## Limitações conhecidas

- Precisão limitada ao tipo double.
- Possibilidade de overflow e underflow.
- Erros de arredondamento nos produtos individuais.
- Overflow intermediário no produto vetorial.
- Perda de componentes muito pequenos na normalização.
- Underflow em ângulos extremamente pequenos.
- Política provisória de valores não finitos.

## Evolução futura

Possíveis melhorias incluem:

- Definição da política de valores não finitos.
- Maior robustez do produto vetorial.
- Ampliação dos testes de regressão numérica.
- Investigação de estratégias para valores extremos.
- Avaliação de precisão e desempenho em outras plataformas.
- Avaliação do uso explícito de `std::fma()`.
- Investigação de estratégias para recuperar os benefícios
  do FMA sem comprometer os contratos numéricos.

Essas melhorias deverão ser avaliadas individualmente,
considerando sua necessidade e seu impacto na manutenção.

## Estado do comportamento numérico

A biblioteca encontra-se em desenvolvimento experimental.

As decisões numéricas atuais poderão ser revisadas
conforme novos resultados, contribuições e necessidades
do ecossistema Hurtip.
