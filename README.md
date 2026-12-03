# Geek Center - Mini Sistema de Gestão

## Compilar e Executar

* **Linux / macOS (com `make`):**
```bash
make
./build/geek_center
```

* **Linux / Windows (diretamente com `gcc`):**
```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/*.c -o geek_center -lm
./geek_center
```

Repositório no GitHub: [Geek Center](https://github.com/Tori0612/Geek-Center)

---

## Sobre o Projeto

### Organização
Decidi separar completamente os arquivos de cabeçalho (`.h`) dos arquivos de código-fonte (`.c`). Apesar de o código seguir um design modular, achei essa estrutura mais simples de configurar no `Makefile`. Além disso, optei por utilizar nomenclaturas de tipos mais explícitas, como `u8`, `i16`, `f64`, entre outras.

### Planejamento
Desenvolvi o projeto inspirando-me em conceitos de Programação Orientada a Objetos (POO). Poderia ter seguido uma abordagem puramente procedural, mas considerei esse modelo mais *elegante* e organizado. Também implementei um pequeno **Arena Allocator**, pois gerenciar `malloc` e `free` manualmente em múltiplas etapas seria trabalhoso e propenso a erros.

### Componentes / Módulos
Os módulos do sistema estão divididos da seguinte forma:
* **Alocador:**
  * `arena`
* **Ponto de Entrada:**
  * `main`
* **Funções Genéricas (Helpers):**
  * `utils`
* **Objetos:**
  * `produto`
  * `cliente`
  * `compra`
* **Relações:**
  * `estoque`
  * `tabela_clientes`
  * `loja`
* **Interface:**
  * `ui`

---

## Sobre o Código

Abaixo estão os principais detalhes de implementação seguindo a ordem dos módulos listados acima.

### Alocador (`arena`)
É um *arena allocator* simples, com algumas funções auxiliares que pouco utilizo no projeto, mantendo o foco principalmente nestas três funções:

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

E nestas duas macros auxiliares:
```c
#define PUSH_STRUCT(arena, T, zero) ((T*)arena_push((arena), sizeof(T), zero))
#define PUSH_ARRAY(arena, T, n, zero) ((T*)arena_push((arena), sizeof(T) * (n), zero))
```

* `arena_create`: aloca a capacidade solicitada para o alocador e define a posição inicial relativa.
* `arena_destroy`: libera toda a memória alocada pela arena de uma só vez.
* `arena_push`: reserva espaço para qualquer dado ou estrutura no *pool* da arena, avançando apenas o deslocamento (`pos`) do ponteiro.

### Main (`main`)
O código da `main` é o mais enxuto possível: inicializa o alocador, instancia a estrutura `loja` e executa o loop principal da interface (`ui`). Ao encerrar a interface, exibe a quantidade de memória utilizada na arena e libera todo o espaço alocado.

### Utils (`utils`)
* **`permutar_u16`**: transforma e permuta um inteiro simples (por exemplo, um número sequencial de `0` a `100`) em um valor pseudoaleatório de até 5 dígitos (o tamanho padrão da ID).
* **`utils_gerar_id`**: recebe um array de `char` (string de destino) e um ponteiro para um inteiro (`counter`). Converte o valor permutado do contador em uma string de 5 dígitos (finalizada com `'\0'`) e pós-incrementa a variável apontada pelo ponteiro.
* **Busca de substring (`str_contains_icase`)**: verifica se uma palavra está contida dentro de outra (ignorando maiúsculas e minúsculas), como `aba` em `abacaxi`.

### Objetos (`produto`, `cliente`, `compra`)
Para aplicar conceitos de orientação a objetos em C, utilizei o padrão de **ponteiros opacos** aliado às regras de *linkage* da linguagem. O arquivo `.h` expõe apenas os métodos públicos e a declaração opaca do tipo, por exemplo:

```c
typedef struct produto_type *Produto;
```

Dessa forma, os demais módulos sabem que o tipo `Produto` existe, mas não têm acesso direto aos seus atributos internos (que permanecem privados dentro da `struct produto_type`, definida apenas no `.c`). Assim, qualquer leitura ou alteração de estado ocorre exclusivamente por meio das funções públicas.

* **`produto`**: segue a estrutura base dos objetos, com construtor e funções de acesso (`get`) e modificação (`set`). Um destaque é a *lookup table* `TIPO_STR`, que mapeia cada valor da enumeração `TipoProduto` diretamente para sua respectiva string literal.
* **`cliente`**: segue o mesmo padrão de `produto`, adaptado aos atributos de cliente.
* **`compra`**: segue a mesma estrutura, atuando como entidade de ligação entre `produto` e `cliente`.

### Relações (`estoque`, `tabela_clientes`, `loja`)
A camada de relações conecta a interface (`ui`) aos objetos e agrupa as entidades unitárias em coleções: `estoque` gerencia um conjunto de `produto`, `tabela_clientes` gerencia um conjunto de `cliente` e `loja` centraliza tudo junto ao registro de `compra`.

* **`estoque`**: a `struct estoque_type` possui três campos: um array de produtos (posicionado primeiro para evitar *memory padding* desnecessário), a quantidade atual de itens e o contador `next_id`, incrementado a cada inserção. Embora o ID visível tenha 5 dígitos aparentemente aleatórios, o contador interno preserva a ordem sequencial de cadastro. Destaque para `estoque_filtrar_nome`, que preenche um array com todos os produtos que correspondem parcialmente ao termo pesquisado.
* **`tabela_clientes`**: segue exatamente a mesma lógica de `estoque`, aplicada aos clientes.
* **`loja`**: é o segundo módulo mais complexo do projeto. Sua estrutura reúne o estoque de produtos, a tabela de clientes e o array de compras.
  * **Ordenação:** para os relatórios ordenados (incluindo critérios extras além do solicitado), utilizei a função `qsort()` de `<stdlib.h>`, que recebe o array, a quantidade de elementos, o tamanho de cada elemento e um ponteiro para uma função de comparação. Essas funções recebem dois ponteiros genéricos (`void *`), fazem o *cast* para o tipo esperado e retornam um valor positivo, negativo ou zero conforme a ordem desejada.
  * **Recomendação:** analisa o histórico de compras do cliente para identificar seu tipo de produto favorito (o de maior frequência) e, em seguida, busca entre os itens mais vendidos da loja o primeiro que pertence a esse mesmo tipo.
  * **Relatórios:** organizam os dados utilizando as funções de comparação do `qsort` e formatam a saída para exibição.
  * **Dados de teste:** ao final do arquivo há uma função que popula dados fictícios para facilitar os testes e a demonstração do sistema *(PS: esta função foi gerada com auxílio de IA)*.

### Interface (`ui`)
A interface foi a parte mais trabalhosa do projeto:
* **Leitura segura:** funções de entrada que leem a linha completa com validação de tamanho, checagem de tipo e limites numéricos para evitar falhas de buffer no `stdin`.
* **Controle de tela e feedback:** funções como `clear`, `pause` e `flush_status` gerenciam a limpeza do terminal e a exibição de mensagens temporárias, apoiadas por `ok` e `err` para formatar avisos de sucesso ou erro.
* **Menus e fluxos:** o restante do módulo constrói os prompts de interação e organiza a navegação por meio de blocos `switch` encadeados.
