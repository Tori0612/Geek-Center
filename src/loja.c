#include "loja.h"
#include "base.h"
#include "cliente.h"
#include "tabela_clientes.h"
#include "compra.h"
#include "estoque.h"
#include "produto.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct loja_type {
    Estoque estoque;
    TabelaClientes clientes;
    Compra compras[MAX_COMPRAS];
    u16 qtd_compras;
    u16 next_compra_id;
};

static int cmp_relatorio_produto_vendas(const void *a, const void *b) {
    const RelatorioProduto *pa = (const RelatorioProduto *)a;
    const RelatorioProduto *pb = (const RelatorioProduto *)b;

    if (pb->qtd_vendas != pa->qtd_vendas) {
        return (pb->qtd_vendas > pa->qtd_vendas) - (pb->qtd_vendas < pa->qtd_vendas);
    }
    return (pb->receita_total > pa->receita_total) - (pb->receita_total < pa->receita_total);
}

static int cmp_relatorio_produto_receita(const void *a, const void *b) {
    const RelatorioProduto *pa = (const RelatorioProduto *)a;
    const RelatorioProduto *pb = (const RelatorioProduto *)b;

    if (pb->receita_total != pa->receita_total) {
        return (pb->receita_total > pa->receita_total) - (pb->receita_total < pa->receita_total);
    }
    return (pb->qtd_vendas > pa->qtd_vendas) - (pb->qtd_vendas < pa->qtd_vendas);
}

static int cmp_relatorio_produto_nome(const void *a, const void *b) {
    const RelatorioProduto *pa = (const RelatorioProduto *)a;
    const RelatorioProduto *pb = (const RelatorioProduto *)b;

    return strcmp(produto_nome(pa->produto), produto_nome(pb->produto));
}

static int cmp_relatorio_cliente_compras(const void *a, const void *b) {
    const RelatorioCliente *ca = (const RelatorioCliente *)a;
    const RelatorioCliente *cb = (const RelatorioCliente *)b;

    if (cb->qtd_compras != ca->qtd_compras) {
        return (cb->qtd_compras > ca->qtd_compras) - (cb->qtd_compras < ca->qtd_compras);
    }
    return (cb->total_gasto > ca->total_gasto) - (cb->total_gasto < ca->total_gasto);
}

static int cmp_relatorio_cliente_gastos(const void *a, const void *b) {
    const RelatorioCliente *ca = (const RelatorioCliente *)a;
    const RelatorioCliente *cb = (const RelatorioCliente *)b;

    if (cb->total_gasto != ca->total_gasto) {
        return (cb->total_gasto > ca->total_gasto) - (cb->total_gasto < ca->total_gasto);
    }
    return (cb->qtd_compras > ca->qtd_compras) - (cb->qtd_compras < ca->qtd_compras);
}

static int cmp_relatorio_cliente_nome(const void *a, const void *b) {
    const RelatorioCliente *ca = (const RelatorioCliente *)a;
    const RelatorioCliente *cb = (const RelatorioCliente *)b;

    return strcmp(cliente_nome(ca->cliente), cliente_nome(cb->cliente));
}

Produto loja_recomendar_produto(Loja loja, const char* id_cliente) {
    if (!tabela_clientes_buscar_id(loja->clientes, id_cliente)) return NULL;

    u16 freq_tipo[5] = {0};
    bool comprou_algo = false;

    for (u16 i = 0; i < loja->qtd_compras; i++) {
        Compra c = loja->compras[i];
        if (strcmp(compra_id_cliente(c), id_cliente) == 0) {
            Produto p = estoque_buscar_id(loja->estoque, compra_id_produto(c));
            if (p) {
                freq_tipo[produto_tipo(p)]++;
                comprou_algo = true;
            }
        }
    }
    if (!comprou_algo) return NULL;
    
    TipoProduto tipo_favorito = AF;
    for (i32 t = 1; t < 5; t++) {
        if (freq_tipo[t] > freq_tipo[tipo_favorito]) {
            tipo_favorito = (TipoProduto)t;
        }
    }
    
    RelatorioProduto ranking[MAX_PRODUTOS];
    f64 ignored = 0.0;
    u16 n = loja_relatorio_produtos(loja, ranking, &ignored, VENDAS);

    for (u16 i = 0; i < n; i++) {
        if (produto_tipo(ranking[i].produto) == tipo_favorito) {
            return ranking[i].produto;
        }
    }
    return NULL;
}

Compra loja_buscar_compra_id(Loja loja, const char* id_compra) {
    for (u16 i = 0; i < loja->qtd_compras; i++) {
        Compra c = loja->compras[i];
        if (strcmp(compra_id(c), id_compra) == 0) {
            return c;
        }
    }
    return NULL;
}

u16 loja_filtrar_compras(Loja loja, const char* id_cliente, const char* id_produto, Compra out[MAX_COMPRAS]) {
    u16 count = 0;
    for (u16 i = 0; i < loja->qtd_compras; i++) {
        Compra c = loja->compras[i];
        bool match_cli = (id_cliente == NULL) || (strcmp(compra_id_cliente(c), id_cliente) == 0);
        bool match_prod = (id_produto == NULL) || (strcmp(compra_id_produto(c), id_produto) == 0);

        if (match_cli && match_prod) {
            out[count++] = c;
        }
    }
    return count;
}

u16 loja_relatorio_produtos(Loja loja, RelatorioProduto out[MAX_PRODUTOS], f64 *receita_geral, SortingProdutos sorting) {
    u16 n = 0;
    *receita_geral = 0.0;

    u16 total_est = estoque_qtd(loja->estoque);
    for (u16 i = 0; i < total_est; i++) {
        Produto p = estoque_get(loja->estoque, i);
        if (produto_status(p) == P_ATIVO) {
            out[n++] = (RelatorioProduto){ .produto = p, .qtd_vendas = 0, .receita_total = 0.0 };
        }
    }

    for (u16 i = 0; i < loja->qtd_compras; i++) {
        const char *pid = compra_id_produto(loja->compras[i]);
        for (u16 j = 0; j < n; j++) {
            if (strcmp(produto_id(out[j].produto), pid) == 0) {
                f64 preco = produto_valor(out[j].produto);
                out[j].qtd_vendas++;
                out[j].receita_total += preco;
                *receita_geral += preco;
                break;
            }
        }
    }

    switch (sorting) {
        case VENDAS: qsort(out, n, sizeof(RelatorioProduto), cmp_relatorio_produto_vendas); break;
        case RECEITA: qsort(out, n, sizeof(RelatorioProduto), cmp_relatorio_produto_receita); break;
        case NOME: qsort(out, n, sizeof(RelatorioProduto), cmp_relatorio_produto_nome); break;
    }
    return n;
}

u16 loja_relatorio_clientes(Loja loja, RelatorioCliente out[MAX_CLIENTES], SortingClientes sorting) {
    u16 n = 0;

    u16 total_cli = tabela_clientes_qtd(loja->clientes);
    for (u16 i = 0; i < total_cli; i++) {
        Cliente c = tabela_clientes_get(loja->clientes, i);
        if (cliente_status(c) == C_ATIVO) {
            out[n++] = (RelatorioCliente){ .cliente = c, .qtd_compras = 0, .total_gasto = 0.0 };
        }
    }

    for (u16 i = 0; i < loja->qtd_compras; i++) {
        Compra comp = loja->compras[i];
        const char *cid = compra_id_cliente(comp);
        const char *pid = compra_id_produto(comp);

        for (u16 j = 0; j < n; j++) {
            if (strcmp(cliente_id(out[j].cliente), cid) == 0) {
                Produto p = estoque_buscar_id(loja->estoque, pid);
                f64 preco = p ? produto_valor(p) : 0.0;

                out[j].qtd_compras++;
                out[j].total_gasto += preco;
                break;
            }
        }
    }

    switch (sorting) {
        case VENDAS: qsort(out, n, sizeof(RelatorioCliente), cmp_relatorio_cliente_compras); break;
        case RECEITA: qsort(out, n, sizeof(RelatorioCliente), cmp_relatorio_cliente_gastos); break;
        case NOME: qsort(out, n, sizeof(RelatorioCliente), cmp_relatorio_cliente_nome); break;
    }
    return n;
}

Loja loja_criar(Arena arena) {
    Loja loja = PUSH_STRUCT(arena, struct loja_type, true);
    if (!loja) terminate("Loja nao pode ser alocada.");

    loja->estoque = estoque_criar(arena);
    loja->clientes = tabela_clientes_criar(arena);
    loja->qtd_compras = 0;
    loja->next_compra_id = 1;

    return loja;
}

Estoque loja_estoque(Loja l) {
    return l->estoque;
}

TabelaClientes loja_clientes(Loja l) {
    return l->clientes;
}

bool loja_registrar_compra(Loja loja, Arena arena, const char *id_cliente, const char *id_produto) {
    if (loja->qtd_compras >= MAX_COMPRAS) return false;
    Cliente c = tabela_clientes_buscar_id(loja->clientes, id_cliente);
    Produto p = estoque_buscar_id(loja->estoque, id_produto);
    if (!c || !p || produto_status(p) != P_ATIVO) return false;
    char novo_id[6];
    utils_gerar_id(novo_id, &loja->next_compra_id);

    Compra compra = compra_criar(arena, novo_id, id_cliente, id_produto);

    loja->compras[loja->qtd_compras++] = compra;
    return true;
}

static u32 demo_rand(u32* state) {
    *state = (*state * 1664525u) + 1013904223u;
    return *state >> 16;
}

bool loja_popular_demo(Loja loja, Arena arena) {
    Estoque est = loja_estoque(loja);
    TabelaClientes cad = loja_clientes(loja);

    if (estoque_qtd(est) + DEMO_TOTAL_PROD > MAX_PRODUTOS ||
            tabela_clientes_qtd(cad) + DEMO_TOTAL_CLI > MAX_CLIENTES) {
        return false;
    }
    u16 base_prod = estoque_qtd(est);
    u16 base_cli = tabela_clientes_qtd(cad);

    struct {
        const char *titulo;
        TipoProduto tipo;
        f64 preco_base;
    } bases[DEMO_BASE_PRODS] = {
        { "Evangelion Unit-01", AF,     180.00 },
        { "Batman: Ano Um",     HQ,      45.00 },
        { "Blade Runner 2049",  POSTER,  30.00 },
        { "Duna",               LIVRO,   65.00 },
        { "Akira",              FILME,   55.00 },
    };

    struct {
        const char* sufixo;
        const char *desc;
        f64 mult;
    } edicoes[DEMO_EDICOES] = {
        { "Standard",    "Edicao regular de catalogo",          1.0 },
        { "Luxo",        "Edicao especial com acabamento extra", 1.4 },
        { "Colecionador","Tiragem limitada numerada",            1.9 }
    };

    for (u16 b = 0; b < DEMO_BASE_PRODS; b++) {
        for (u16 e = 0; e < DEMO_EDICOES; e++) {
            char nome[30];
            snprintf(nome, sizeof(nome), "%s (%s)", bases[b].titulo, edicoes[e].sufixo);
            estoque_inserir(est, arena, nome, bases[b].tipo, bases[b].preco_base * edicoes[e].mult, edicoes[e].desc);
        }
    }
    const char *nomes[DEMO_NOMES] = { "Lucas", "Mariana", "Rafael" };
    const char *sobrenomes[DEMO_SOBRENOMES] = { "Silva", "Costa" };
    const char *ruas[DEMO_TOTAL_CLI] = {
        "Rua das Flores, 101 - Centro",
        "Av. Boa Viagem, 420 - Zona Sul",
        "Rua do Sol, 88 - Boa Vista",
        "Travessa Aurora, 15 - Santo Amaro",
        "Rua da Harmonia, 310 - Casa Amarela",
        "Av. Conde da Boa Vista, 900 - Centro"
    };

    u16 c_idx = 0;
    for (u16 n = 0; n < DEMO_NOMES; n++) {
        for (u16 s = 0; s < DEMO_SOBRENOMES; s++) {
            char nome_completo[30];
            snprintf(nome_completo, sizeof(nome_completo), "%s %s", nomes[n], sobrenomes[s]);
            tabela_clientes_inserir(cad, arena, nome_completo, ruas[c_idx]);
            c_idx++;
        }
    }

    u32 seed = 42u;

    for (u16 c = 0; c < DEMO_TOTAL_CLI; c++) {
        Cliente cli = tabela_clientes_get(cad, base_cli + c);
        const char *id_cli = cliente_id(cli);

        u16 qtd_compras = 5 + c;
        u16 fav_base = c % DEMO_BASE_PRODS;

        for (u16 k = 0; k < qtd_compras; k++) {
            u16 prod_offset;

            if ((demo_rand(&seed) % 100) < 65) {
                u16 ed = (demo_rand(&seed) % 10 < 7) ? 0 : 1;
                prod_offset = fav_base * DEMO_EDICOES + ed;
            } else {
                prod_offset = (u16)(demo_rand(&seed) % (DEMO_TOTAL_PROD - 2));
            }

            Produto prod = estoque_get(est, base_prod + prod_offset);
            if (!loja_registrar_compra(loja, arena, id_cli, produto_id(prod))) {
                return false;
            }
        }
    }
    return true;
}
