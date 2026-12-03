# Geek Center - Mini Sistema de Gestão

## Compilar e Executar:
- (Linux/macOS):
```txt
make

./build/geek_center
```

- (Linux/Windows):
```txt
gcc -Wall -Wextra -std=c11 -Iinclude src/*.c -o out/geek_center -lm
```

Github com o projeto: [Geek Center](https://github.com/Tori0612/Geek-Center)

## Sobre o projeto:
### Organização:
Decidi separar as header files (`.h`) das source files (`.c`) completamente, apesar de ter feito o codigo num design modular, acho assim mais simples de implementar na `Makefile`, além disso, escolhi usar nomencalturas de tipagem mais especificas, como `u8`, `i16`, `f64`, etc.

### Planejamento:
Escolhi desenvolver o projeto pensando em aspectos de OOP, poderia ter feito de modo mais procedural, mas achei que desta forma seria mais _elegante_. Escolhi também criar um mini **Arena Allocator**, porque seria muito trabalhoso e 'perigoso' usar `malloc` e `free` em varias etapas.

### Componentes/Modulos:
Os componentes são separados primariamente em:
- Alocador:
    + `arena`
- Main:
    + `main`
- Funções Genéricas (helper functions):
    + `utils`
- Objetos:
    + `produto`
    + `cliente`
    + `compra`
- Relações:
    + `estoque`
    + `tabela_clientes`
    + `loja`
- Interface:
    + `ui`

## Sobre o código:
Vou usar a lista de componentes para me guiar na ordem do que demonstrar, e listarei apenas os pontos mais importantes.
### Alocador
É um arena allocator bem simples, com funções, que no projeto mal uso, o foco está primariamente nestas 3 funções:
```c
Arena arena_create(u64 capacity) {
    Arena arena = (Arena)malloc(capacity);
    arena->capacity = capacity;
    arena->pos = ARENA_BASE_POS;

    return arena;
}

void arena_destroy(Arena arena) {
    free(arena);
}

void* arena_push(Arena arena, u64 size, b32 non_zero) {
    u64 pos_aligned = ALIGN_UP_POW2(arena->pos, ARENA_ALIGN);
    u64 new_pos = pos_aligned + size;

    if (new_pos > arena->capacity) { return NULL; }

    arena->pos = new_pos;

    u8* out = (u8*)arena + pos_aligned;

    if (!non_zero) {
        memset(out, 0, size);
    }

    return out;
}
```
e nestas duas metafunções:
```c
#define PUSH_STRUCT(arena, T, zero) ((T*)arena_push((arena), sizeof(T), zero))
#define PUSH_ARRAY(arena, T, n, zero) ((T*)arena_push((arena), sizeof(T) * (n), zero))
```
`arena_create` simplesmente aloca a capacidade necessária (inputada) para o alocador, e seta a posição inicial relativa, `arena_destroy` libera a capacidade que havia sido alocada, e `arena_push`, adiciona qualquer dado/estrutura de dado a pool da arena, movendo apenas a posição do ponteiro.

### Main
o código na main é o mais simples possivel, ele 'cria' o alocador, aloca o struct 'loja', e roda a interface, que é apenas um loop infinito, ao sair da interface, printa o tanto que foi usado da arena, e após, libera este espaço novamente.

### Utils
a primeira função, `permutar_u16` transforma e permuta um digito simples, por exemplo, um digito qualquer de 0 a 100, e o transforma em um número de 5 digitos (numero de digitos da ID).
a segunda função, `utils_gerar_id` recebe um array de chars (que essencialmente será uma string), e um pointeiro para um inteiro chamado `counter` (contdor), converte o número do contador para um genérico de 5 digitos, e asinala cada digito a um char do array (o último será o `'\0'`), ao mesmo que converte o numero, pós-incrementa o valor da variavel para o qual o ponteiro aponta.
a terceira e última checa se caracteres de uma palavra se relacionam com uma outra, ou seja, se `aba` está em `abacaxi`, por exemplo.
### Objetos
Decidi implementar o projeto remetendo a orientação a objetos, para tal, utilizei o clássico conceito de ponteiros opacos, e as restrições de linkeage em C, é simples, a header file tem as funções, métodos públicos, relacionadas ao objeto (como a header file é passada de arquivo para arquivo, é de se esperar que estes sejam públicos), e contém um ponteiro opaco, por exemplo:
```c
typedef struct produto_type *Produto;
```
isto quer dizer que, os outros arquivos sabem que há um objeto chamado Produto, mas não sabem quais os seus atributos (estes são privados, e estão contidos no struct `produto_type`). já na source file está a definição do struct, e as implementações de seus métodos, desta forma, a unica forma de acessar atributos do objeto e fazer qualquer coisa em relação a ele é através destas funções/métodos públicos.
- `produto`
o código de todos os objetos é semelhante, há um método para criar, métodos para interagir (`get`) e modificar (`set`) seus atributos. Uma parte interessante deste código é a **_lookup table_** `TIPO_STR`, que toma um elemento da enumeração `TipoProduto` e mapeia para uma string literal.
- `cliente`
essencialmente o mesmo que produto, mas com atributos diferentes.
- `compra`
essencialmente o mesmo que os outros dois, mas relaciona produto e cliente.
### Relações
a camada de relações serve para linkar a camada de interface (`ui`) e os objetos, além de generalizar os objetos unitários, a conjuntos de si próprio, como por exemplo `estoque` é um conjunto de `produto`, `tabela_clientes` é um conjunto de `cliente`, e `loja` é um conjunto de `compra`.
- `estoque`
o struct `estoque_type`, que implementa o tipo `Estoque` (definido no header), tem 3 atributos, uma array de produtos (primeiro elemento do struct por conta de memory padding), quantidade, e o próximo id, quantidade fala quantos produtos há no array, e o próximo id, é sempre incrementado após um produto ser adicionado ao estoque, por mais que a uuid visivél no produto sejam 5 digitos aparentemente estranhos, há um back track no estoque que contém a ordem em que os produtos foram adicionados. o resto das funções fazem o que dizem fazer. Mas, gostaria de chamar uma atenção especial a `estoque_filtrar_nome`, que incrementa um array de Produtos com elementos que dão match (por nome) no nome procurado.
- `tabela_clientes`
é essencialmente o mesmo que estoque, só que para clientes
- `loja:`
O segundo arquivo mais complexo do projeto. Para começar, há o struct, com, um estoque de produtos, uma tabela de clientes, e um array de compras, que essencialmente relacionará clientes e produtos.
Escolhi não pensar muito em como implementar as ordenações requeridas (e aproveitei a simplicidade para implementar mais que o necessário), para isto, utilizo a função `qsort()`, disponível em `<stdlib.h>`, a função toma 4 argumentos, o array que será ordenado, o número de membros do array, o tamanho de cada elemento do array, e a função que o algoritmo utilizará para comparar quaisquer dois membros. sendo assim, meu único trabalho foi implementar as funções de comparação, e estas também são simples: elas recebem dois inputs `a` e `b`, ambos ponteiros 'vazios', que serão inferidos ao tipo desejado na função, e a função retorna um valor positivo, se `a` for maior que `b`, negativo se `a` for menor que `b` e zero se `a == b`.
A função de recomendar produto também é simples, ela lista e seleciona os produtos comprados pelo cliente com seu tipo favorito (o com a maior quantidade de compras) do cliente,  e após, vê dos itens mais vendidos, o primeiro que tem o mesmo tipo que o tipo favorito do cliente.
As funções de relatorio simplesmente printam os valores organizados e ordena eles utilizando as funções genéricas implementadas para qsort.
e ao final há uma função, que gera dummy data para melhor visualização de algumas funções do projeto na experimentação (PS: esta foi completamente gerada por IA)

### UI
a ui foi de longe a parte mais trabalhosa do projeto.
Há funções de read, que simplesmente leem os valores que estão na linha, com constraints, type checking e type inference, para evitar qualquer erro.
Há as funções `clear`, `pause`, e `flush_status`, que limpam a tela, ou esperam confirmação para 'limpar', e `ok` e `err`. que confirmam o sucesso de uma ação ou relatam o erro, nada automático, é apenas uma função que formata uma string.
e o resto das funções essencialmente geram os prompts para interação com o estoque ou a tabela de clientes da loja, e os menus são apenas grandes swich statements
