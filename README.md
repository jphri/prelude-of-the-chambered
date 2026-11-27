# Reimplementação do Prelude of the Chambered em C

Reimplementação para fins de estudo de arquitetura em C e renderização 3D por 
software.

## Build

### Dependências

- SDL3

### Dependências de build
- Python
- ImageMagick
- AWK
- GNU Make

## Arquitetura

A arquitetura é inspirada em algumas
decisões de desenvolvimento no [kernel do Plan
9](https://github.com/9front/9front/blob/front/sys/src/9/pc64/pc64),
em uma configuração declarativa e na geração de código para composição
de subsistemas.

Nesse modelo, o C é tratado como uma notação parecida com o assembly:
uma forma de especificar o layout de simbolos e contratos que serão
usados para compor o programa.

A ideia é desenvolver uma arquitetura mais data-driven, baseada em
descoberta de recursos e modularidade de implementação, permitindo
que as unidades sejam mais independentes sem a necessidade de simular
orientação a objetos através de estruturas de classes e interfaces
virtuais para esse caso. Note que isso não elimina a necessidade
de interfaces virtuais, como você pode ver nessa própria codebase,
mas elas acabam tendo um papel mais específico quanto na descoberta de
recursos, que será explicada em breve.

Headers passam a funcionar como contratos de implementação, de
maneira semelhante às interfaces encontradas em linguagens orientadas
a objetos. Entretanto, como o modelo de compilação e ligação
do C é baseado em unidades de tradução e símbolos, e não em
um sistema de módulos com dependências explícitas, é possível
organizar implementações alternativas de um mesmo contrato em unidades
diferentes, deixando a composição a cargo do processo de build. Isso
permite uma maior portabilidade da codebase, sem a necessidade de misturar
condicionais de pré-processamento pela unidade, e até permitir misturas
de outras notações e ferramentas que possam vir a ser mais interessantes
para o caso (considerando os cuidados com o FFI e a ABI).

Além disso, o extern é utilizado extensivamente para declarar símbolos
cuja definição será gerada durante o build. Dessa forma, dados podem
ser gerados e processados antes de serem incorporados ao binário,
sem que as unidades consumidoras precisem conhecer os detalhes dessa
geração. Essa abordagem permite que as unidades sejam compiladas e
verificadas individualmente, mesmo quando dependem de dados ou registros
cuja definição só será fornecida posteriormente.

Combinando essas características com convenções de nomenclatura de
símbolos e geração de tabelas, é possível construir um mecanismo de
descoberta e composição de recursos em tempo de build. O resultado é
uma arquitetura com registro estático de recursos, sem necessidade de
reflexão em runtime, pelo menos de forma extensiva como em linguagens
como o Java fazem.

## Créditos
- Markus "Notch" Person (criador original do Prelude of the Chambered para Ludum Dare 21)
- [skeeto](https://github.com/skeeto) por disponibilizar o código do Prelude of the Chambered

