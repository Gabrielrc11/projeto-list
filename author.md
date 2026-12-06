## Identificação Pessoal

Preencha os dados abaixo para identificar a autoria do trabalho.

- Nome: Gabriel Henrique Rocha de Carvalho / Leandro Antony Batista Lemos
- Email: gabrielhenriquerc11@gmail.com / leanttonny@gmail.com
- Turma: DM0119 - ESTRUTURA DE DADOS BÁSICAS I - T01 (2026.2)

## Troca de duplsa
Os dois discentes presentes na dupla atual deste projeto estavam em duplas diferentes no projeto da unidade 1.

### Duplas anteriores
- **Leandro Antony** e Maria Alice 
- **Gabriel Henrique** (Sozinho) 

## Indique quais métodos das classes abaixo foram implementados

Marque cada item abaixo com os seguintes símbolos

    ✅: terminei a questão com sucesso!
    ❌: não consegui terminar ou nem tentei.
    ❗: começei a fazer mas não consegui terminar.

## Implementação de List

**Special members (20 credits)**

- [✅] Regular constructor (3 credits)
- [✅] Constructor size (3 credits)
- [✅] Destructor (3 credits)
- [✅] Copy constructor (3 credits)
- [✅] Constructor from range (3 credits)
- [✅] Constructor from initialize list (2 credits)
- [✅] Assignment operator `operator=(list)` (2 credits)
- [✅] Assignment operator `operator=(initializer list)` (2 credits)

**Iterator methods (4 credits)**

- [✅] `begin()` (1 credits)
- [✅] `end()` (1 credits)
- [✅] `cbegin()` (1 credits)
- [✅] `cend()` (1 credits)

**Access operations (6 credits)**

- [✅] `empty()` (1 credits);
- [✅] `size()` (1 credits);
- [✅] `front()` (2 credits);
- [✅] `back()` (2 credits);

**Modifiers methods (21 credits)**

- [✅] `clear()` (1 credits)
- [✅] `push_front()` (3 credits)
- [✅] `push_back()` (3 credits)
- [✅] `pop_front()` (3 credits)
- [✅] `pop_back()` (3 credits)
- [✅] `assign(range)` (3 credits)
- [✅] `assign(initializer list)` (3 credits)

**Operator overloading (4 credits)**

- [✅] `operator==()` (2 credits)
- [✅] `operator!=()` (2 credits)

**Methods that require iterators (19 credits)**

- [✅] `insert(iterator,value)` (4 credits)
- [✅] `insert(iterator,range)` (4 credits)
- [✅] `insert(iterator,initializer list)` (4 credits)
- [✅] `erase(iterator)` (3 credits)
- [✅] `erase(range)` (3 credits)

**Utility methods (40 credits)**

- [✅] `merge(other)` (8 credits)
- [✅] `splice(pos,other)` (8 credits)
- [✅] `reverse()` (8 credits)
- [✅] `unique()` (8 credits)
- [✅] `sort()` (8 credits)

## Implementação do Iterator

**Special members (3 credits)**

- [✅] Regular constructor (1 credits)
- [✅] Copy constructor (1 credits)
- [✅] Assignment operator (1 credits)

**Navigation methods (7 credits)**

- [✅] increment operator `++it` and `it++` (2 credits)
- [✅] decrement operator `--it` and `it--` (2 credits)
- [✅] dereference operator `*it` (1 credits)
- [✅] equality/difference operators `it1==it2` and `it1!=it2` (2 credits)

## Dificuldades encontradas

Algumas dificuldades enfrentadas ao longo da implementação da lista duplamente encadeada foram relacionadas à maneira como se estruturar inicialmente a lista encadeada e levemente sobre manipular os nodos dentro dela de acordo com o que as funções necessitavam.

## Utilização de Inteligência Artificial

A utilização de ferramentas de Inteligência Artificial durante o desenvolvimento do projeto consistiu no auxílio em debug de alguns problemas encontrados ao longo da implementações e também para direcionamento de pesquisas sobre a estruturação da lista duplamente encadeada.
Gabriel: Utilizei o Gemini para debugar em alguns momentos

## Divisão de tarefas

A divisão do trabalho entre a dupla foi feita por métodos implementados no `list.hpp`.

### Classes Iterator do `list.hpp`

| Classe | Descrição | Responsável |
|--------|-----------|-------------|
| `iterator` | Define um iterador bidirecional que permite acessar e alterar os elementos da lista, implementando todos os seus métodos e operadores. | Leandro Antony |
| `const_iterator` | Define um iterador bidirecional constante, que permite acessar os elementos da lista sem modificá-los, implementando todos os seus métodos e operadores. | Leandro Antony |

### Métodos do `list.hpp`

| Método | Descrição | Responsável |
|--------|-----------|-------------|
| `Construtores` | Constroem a lista por padrão, por quantidade de elementos, por intervalo de iteradores, por cópia de outra lista ou por uma lista de inicialização. | Leandro Antony |
| `Destrutor` | Destrói a lista, desalocando os nós que armazenam os elementos e os nós sentinelas. | Gabriel Henrique |
| `operator=` | Substitui o conteúdo da lista por meio de atribuição de outra lista ou de uma lista de inicialização. | Gabriel Henrique |
| `begin()` | Retorna um iterador para o primeiro elemento da lista. | Leandro Antony |
| `cbegin()` | Retorna um iterador constante para o primeiro elemento da lista. | Leandro Antony |
| `end()` | Retorna um iterador para a posição após o último elemento da lista. | Leandro Antony |
| `cend()` | Retorna um iterador constante para a posição após o último elemento da lista. | Leandro Antony |
| `empty()` | Retorna um valor booleano indicando se a lista está vazia. | Leandro Antony |
| `size()` | Retorna a quantidade de elementos armazenados na lista. | Leandro Antony |
| `clear()` | Remove todos os elementos da lista, desalocando seus nós e mantendo os nós sentinelas. | Leandro Antony |
| `front()` | Retorna uma cópia do primeiro elemento da lista, com versões para listas constantes e não constantes. | Leandro Antony |
| `back()` | Retorna uma cópia do último elemento da lista, com versões para listas constantes e não constantes. | Leandro Antony |
| `push_front()` | Insere um elemento no início da lista. | Gabriel Henrique |
| `push_back()` | Insere um elemento no final da lista. | Gabriel Henrique |
| `pop_front()` | Remove o primeiro elemento da lista, caso exista. | Gabriel Henrique |
| `pop_back()` | Remove o último elemento da lista, caso exista. | Gabriel Henrique |
| `assign()` | Substitui o conteúdo da lista pelos elementos de um intervalo de iteradores ou de uma lista de inicialização. | Gabriel Henrique |
| `insert()` | Insere um elemento, um intervalo de elementos ou uma lista de inicialização antes de uma posição informada. | Gabriel Henrique |
| `erase()` | Remove um elemento ou um intervalo de elementos da lista com base em iteradores. | Leandro Antony |
| `merge()` | Combina duas listas ordenadas em uma única lista ordenada, transferindo os nós sem copiar seus valores. | Gabriel Henrique |
| `splice()` | Transfere todos os elementos ou um intervalo de nós de outra lista para uma posição especificada, sem copiar ou destruir os elementos. | Leandro Antony |
| `reverse()` | Inverte a ordem dos valores armazenados na lista por meio da troca dos valores dos nós simétricos. | Leandro Antony |
| `unique()` | Remove elementos duplicados consecutivos da lista. | Leandro Antony |
| `middle()` | Retorna um iterador constante para a posição central da lista. | Leandro Antony |
| `sort()` | Ordena os elementos da lista em ordem crescente utilizando o algoritmo Merge Sort. | Leandro Antony |
| `operator==` | Retorna um valor booleano indicando se duas listas possuem o mesmo tamanho e elementos iguais nas mesmas posições. | Gabriel Henrique |
| `operator!=` | Retorna um valor booleano indicando se duas listas são diferentes. | Gabriel Henrique |

---

&copy; DIMAp/UFRN 2021-2026.
