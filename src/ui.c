#include "ui.h"
#include "base.h"
#include "cliente.h"
#include "clientes_t.h"
#include "estoque.h"
#include "loja.h"
#include "produto.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void ui_read_line(const char *prompt, char *buf, sz cap) {
    printf("%s", prompt);
    if (!fgets(buf, (int)cap, stdin)) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\r\n")] = '\0';
}

static i32 ui_read_int(const char *prompt, i32 min, i32 max) {
    char line[64];
    for (;;) {
        ui_read_line(prompt, line, sizeof(line));
        char *end = NULL;
        long val = strtol(line, &end, 10);
        if (end != line && *end == '\0' && val >= min && val <= max) {
            return (i32)val;
        }
        printf("  [!] Opcao invalida. Digite entre %d e %d.\n", min, max);
    }
}

static f64 ui_read_f64(const char *prompt, f64 min) {
    char line[64];
    for (;;) {
        ui_read_line(prompt, line, sizeof(line));
        char *end = NULL;
        f64 val = strtod(line, &end);
        if (end != line && *end == '\0' && val >= min) {
            return (f64)val;
        }
        printf("  [!] Valor invalido (minimo %.2f).\n", min);
    }
}

static void ui_ok(const char *fmt, ...) {
    va_list args;
    printf("  [OK] ");
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}

static void ui_err(const char *fmt, ...) {
    va_list args;
    printf("  [ERRO] ");
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}

// PRODUTO
static void handle_produto_inserir(Loja loja, Arena arena) {
    char nome[30];
    char desc[30];

    ui_read_line("Nome do produto: ", nome, sizeof(nome));
    printf("Tipos: [0] Action Figure  [1] HQ  [2] Poster  [3] Livro  [4] Filme\n");
    TipoProduto tipo = (TipoProduto)ui_read_int("Tipo: ", 0, 4);
    f64 valor = ui_read_f64("Valor (R$): ", 0.01);
    ui_read_line("Descricao: ", desc, sizeof(desc));

    if (estoque_inserir(loja_estoque(loja), arena, nome, tipo, valor, desc)) {
        ui_ok("Produto '%s' cadastrado", nome);
    } else {
        ui_err("Estoque cheio.");
    }
}

static void handle_produto_remover(Loja loja) {
    char termo[30];
    ui_read_line("ID (5 digitos) ou nome do produto: ", termo, sizeof(termo));
    Estoque est = loja_estoque(loja);

    Produto p = estoque_buscar_id(est, termo);
    if (!p) p = estoque_buscar_nome(est, termo);

    if (p) {
        char id[6];
        strcpy(id, produto_id(p));

        if (estoque_remover(est, id)) {
            ui_ok("Produto '%s' removido.", produto_nome(p));
        } else {
            ui_err("Produto '%s' nao encontrado.", produto_nome(p));
        }
    }
}

static void handle_produto_buscar(Loja loja) {
    char termo[30];
    ui_read_line("Digite o ID ou Nome do produto: ", termo, sizeof(termo));

    Estoque est = loja_estoque(loja);
    Produto p = estoque_buscar_id(est, termo);
    if (!p) p = estoque_buscar_nome(est, termo);

    if (p) {
        produto_print(p);
    } else {
        ui_err("Nenhum produto encontrado para '%s'.", termo);
    }
}

static void handle_produto_listar(Loja loja) {
    Estoque est = loja_estoque(loja);
    estoque_listar(est);
}

static void menu_produtos(Loja loja, Arena arena) {
    for (;;) {
        printf("\n--- GEEK CENTER > PRODUTOS ---\n");
        printf("[1] Inserir produto\n");
        printf("[2] Remover produto\n");
        printf("[3] Buscar produto\n");
        printf("[4] Listar produtos\n");
        printf("[0] Voltar\n");

        switch(ui_read_int("Escolha: ", 0, 4)) {
        case 1: handle_produto_inserir(loja, arena); break;
        case 2: handle_produto_remover(loja); break;
        case 3: handle_produto_buscar(loja); break;
        case 4: handle_produto_listar(loja); break;
        case 0: return;
        }
    }
}

// CLIENTE
static void handle_cliente_inserir(Loja loja, Arena arena) {
    char nome[30];
    char endereco[100];

    ui_read_line("Nome do cliente: ", nome, sizeof(nome));
    ui_read_line("Endereco do cliente: ", endereco, sizeof(endereco));

    if (tabela_clientes_inserir(loja_clientes(loja), arena, nome, endereco)) {
        ui_ok("Cliente '%s' cadastrado", nome);
    } else {
        ui_err("Nao foi possivel cadastrar o cliente.");
    }
}

static void handle_cliente_remover(Loja loja) {
    char termo[30];
    ui_read_line("ID (5 digitos) ou nome do cliente: ", termo, sizeof(termo));
    TabelaClientes tbl = loja_clientes(loja);

    Cliente c = tabela_clientes_buscar_id(tbl, termo);
    if (!c) c = tabela_clientes_buscar_nome(tbl, termo);

    if (c) {
        char id[6];
        strcpy(id, cliente_id(c));

        if (tabela_clientes_remover(tbl, id)) {
            ui_ok("Cliente '%s' removido.", cliente_nome(c));
        } else {
            ui_err("Cliente '%s' nao encontrado.", cliente_nome(c));
        }
    }
}

static void handle_recomendar(Loja loja) {
    char termo[30];
    ui_read_line("Digite o Nome ou ID do cliente: ", termo, sizeof(termo));

    Cliente c = tabela_clientes_buscar_id(loja_clientes(loja), termo);
    if (!c) c = tabela_clientes_buscar_nome(loja_clientes(loja), termo);

    if (!c) {
        ui_err("Cliente '%s' nao encontrado.", termo);
        return;
    }

    Produto rec = loja_recomendar_produto(loja, cliente_id(c));
    if (!rec) {
        ui_err("Cliente '%s' nao possui compras para recomendacao.", cliente_nome(c));
        return;
    }

    printf("\n>>> Recomendacao para '%s':\n", cliente_nome(c));
    produto_print(rec);
}

// RELATORIOS
static const char* SORT_STR[] = {
    [VENDAS] = "Vendas",
    [RECEITA] = "Receita",
    [NOME] = "Nome",
};

// -- // ~produtos
static void handle_relatorio_produtos(Loja loja, Sorting sort)
{
        RelatorioProduto prods[MAX_PRODUTOS];
        f64 receita_geral = 0.0;
        u16 n_prods = loja_relatorio_produtos(loja, prods, &receita_geral, sort);

        printf("\n=== PRODUTOS (%s ↓) ===\n", SORT_STR[sort]);
        printf("+-------+----------------------------+---------------+--------+-------------+\n");
        printf("| ID    | Nome                       | Tipo          | Vendas | Receita     |\n");
        printf("+-------+----------------------------+---------------+--------+-------------+\n");
        for (u16 i = 0; i < n_prods; i++) {
                Produto p = prods[i].produto;
                printf("| %-5s | %-26.26s | %-13s | %6u | R$ %8.2f |\n",
                       produto_id(p),
                       produto_nome(p),
                       produto_tipo_nome(produto_tipo(p)),
                       prods[i].qtd_vendas,
                       prods[i].receita_total);
        }
        printf("+-------+----------------------------+---------------+--------+-------------+\n");
        printf("VALOR TOTAL VENDIDO: R$ %.2f\n", receita_geral);
}

static void match_sorting_produtos(Loja loja) {
    printf("Ordenar por: [0] Vendas  [1] Receita  [2] Nome\n");
    Sorting sort = (Sorting)ui_read_int("Escolha: ", 0, 2);

    handle_relatorio_produtos(loja, sort);
}

// -- // ~clientes
static void handle_relatorio_clientes(Loja loja, Sorting sort) {
    RelatorioCliente clientes[MAX_CLIENTES];
    f64 total_gasto = 0.0;
    u16 n_clientes = loja_relatorio_clientes(loja, clientes);
}

static void menu_relatorios(Loja loja) {
    for (;;) {
        printf("\n--- GEEK CENTER > RELATORIOS ---\n");
        printf("[1] Relatorio Produtos\n");
        printf("[2] Relatorio Clientes\n");
        printf("[0] Voltar\n");
        switch(ui_read_int("Escolha: ", 0, 1)) {
        case 1: match_sorting_produtos(loja); break;
        case 0: return;
        }
    }
}

void ui_run(Loja loja, Arena arena) {
    for (;;) {
        printf("\n==============================\n");
        printf("     GEEK CENTER - GESTAO     \n");
        printf("==============================\n");
        printf("[1] Produtos\n");
        printf("[2] Clientes\n");
        printf("[3] Compras & Recomendacao\n");
        printf("[4] Relatorios\n");
        printf("[5] Carregar dados de teste\n");
        printf("[0] Sair\n");
        switch (ui_read_int("Escolha: ", 0, 5)) {
        case 1: menu_produtos(loja, arena); break;
        // case 2: menu_clientes(loja, arena); break;
        // case 3: menu_compras(loja, arena); break;
        case 4: menu_relatorios(loja); break;
        case 5: loja_popular_demo(loja, arena); ui_ok("Dados carregados."); break;
        case 0: printf("Encerrando...\n"); return;
        }
    }
}
