#ifndef LOJA_H
#define LOJA_H

#include "base.h"
#include "tabela_clientes.h"
#include "estoque.h"
#include "produto.h"
#include "cliente.h"
#include "compra.h"
#include <stdbool.h>

#define MAX_COMPRAS 200

// DEMO
#define DEMO_BASE_PRODS 5
#define DEMO_EDICOES 3
#define DEMO_TOTAL_PROD ((DEMO_BASE_PRODS) * (DEMO_EDICOES))

#define DEMO_NOMES 3
#define DEMO_SOBRENOMES 2
#define DEMO_TOTAL_CLI ((DEMO_NOMES) * (DEMO_SOBRENOMES))

typedef struct loja_type *Loja;

typedef struct {
    Produto produto;
    u16 qtd_vendas;
    f64 receita_total;
} RelatorioProduto;

typedef struct {
    Cliente cliente;
    u16 qtd_compras;
    f64 total_gasto;
} RelatorioCliente;

typedef enum { VENDAS, RECEITA, NOME } SortingProdutos;
typedef enum { COMPRAS, GASTOS, C_NOME } SortingClientes;

Loja loja_criar(Arena arena);
bool loja_popular_demo(Loja loja, Arena arena);

Estoque loja_estoque(Loja l);
TabelaClientes loja_clientes(Loja l);

bool loja_registrar_compra(Loja loja, Arena arena, const char* id_cliente, const char* id_produto);
Produto loja_recomendar_produto(Loja loja, const char* id_cliente);

Compra loja_buscar_compra_id(Loja loja, const char* id_compra);
u16 loja_filtrar_compras(Loja loja, const char* id_cliente, const char* id_produto, Compra out[MAX_COMPRAS]);

u16 loja_relatorio_produtos(Loja loja, RelatorioProduto out[MAX_PRODUTOS], f64 *receita_geral, SortingProdutos sorting);
u16 loja_relatorio_clientes(Loja loja, RelatorioCliente out[MAX_CLIENTES], SortingClientes sorting);

const char *loja_compras(Loja l);

#endif
