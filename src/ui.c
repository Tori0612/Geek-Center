#include "ui.h"
#include "base.h"
#include "cliente.h"
#include "tabela_clientes.h"
#include "estoque.h"
#include "loja.h"
#include "produto.h"
#include "compra.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char g_status[128] = {0}; //banner buffer

static void ui_read_line(const char *prompt, char *buf, sz cap) {
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, (int)cap, stdin)) {
            buf[0] = '\0';
            return;
        }

        char *newline = strchr(buf, '\n');
        if (newline) {
            *newline = '\0';
        } else {
            int ch = getchar();
            if (ch != '\n' && ch != EOF) {
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf("  [!] Muito longo (maximo %zu caracteres). Tente novamente.\n", cap - 1);
                continue;
            }
        }
        sz len = strlen(buf);
        if (len > 0 && buf[len-1] == '\r') {
            buf[--len] = '\0';
        }

        if (len == 0) {
            printf("[!] O campo nao pode ficar vazio.\n");
            continue;
        }
        
        return;
    }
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

static void ui_clear(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[3J\033[H");
    fflush(stdout);
#endif
}

static void ui_pause(void) {
    printf("\nPressione ENTER para continuar...");
    fflush(stdout);
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

static void ui_ok(const char *fmt, ...) {
    char msg[112];
    va_list args;
    va_start(args, fmt);
    vsnprintf(msg, sizeof(msg), fmt, args);
    va_end(args);

    snprintf(g_status, sizeof(g_status), "  [OK] %s", msg);
}

static void ui_err(const char *fmt, ...) {
    char msg[112];
    va_list args;

    va_start(args, fmt);
    vsnprintf(msg, sizeof(msg), fmt, args);
    va_end(args);

    snprintf(g_status, sizeof(g_status), "  [ERRO] %s", msg);
}

static void ui_flush_status(void)
{
        if (g_status[0] != '\0') {
                printf("%s\n\n", g_status);
                g_status[0] = '\0';
        }
}

// PRODUTO
static Produto ui_selecionar_produto(Loja loja, const char* prompt) {
    char termo[31];
    ui_read_line(prompt, termo, sizeof(termo));
    Estoque est = loja_estoque(loja);

    Produto exato = estoque_buscar_id(est, termo);
    if (exato) return exato;

    Produto matches[MAX_PRODUTOS];
    u16 count = estoque_filtrar_nome(est, termo, matches);

    if (count == 0) {
        ui_err("Nenhum produto encontrado para '%s'.", termo);
        return NULL;
    }

    if (count == 1) {
        return matches[0];
    }

    printf("Foram encontrados %u produtos para '%s':\n", count, termo);
    for (u16 i = 0; i < count; i++) {
        printf("  [%u] [%s] %s\n", i+1, produto_id(matches[i]), produto_nome(matches[i]));
    }
    printf("  [0] Cancelar\n");
    i32 escolha = ui_read_int("Selecione o produto: ", 0, (i32)count);
    if (escolha == 0) return NULL;

    return matches[escolha-1];
}

static void handle_produto_inserir(Loja loja, Arena arena) {
    char nome[30];
    char desc[100];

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
    Produto p = ui_selecionar_produto(loja, "Digite o ID ou nome do produto a ser removido: ");
    Estoque est = loja_estoque(loja);

    if (p) {
        if (estoque_remover(est, produto_id(p))) {
            ui_ok("Produto '%s' removido.", produto_nome(p));
        } else {
            ui_err("Produto '%s' nao encontrado.", produto_nome(p));
        }
    }
}

static void handle_produto_buscar(Loja loja) {
    Produto p = ui_selecionar_produto(loja, "Buscar produto (ID ou nome): ");
    if (p) produto_print(p);
}

static void handle_produto_listar(Loja loja) {
    Estoque est = loja_estoque(loja);
    estoque_listar(est);
}

static void menu_produtos(Loja loja, Arena arena) {
    for (;;) {
        ui_clear();
        ui_flush_status();

        printf("\n--- GEEK CENTER > PRODUTOS ---\n");
        printf("[1] Inserir produto\n");
        printf("[2] Remover produto\n");
        printf("[3] Buscar produto\n");
        printf("[4] Listar produtos\n");
        printf("[0] Voltar\n");

        switch(ui_read_int("Escolha: ", 0, 4)) {
        case 1: handle_produto_inserir(loja, arena); break;
        case 2: handle_produto_remover(loja); break;
        case 3:
                handle_produto_buscar(loja);
                if (g_status[0] == '\0') ui_pause();
                break;
        case 4:
                handle_produto_listar(loja);
                ui_pause();
                break;
        case 0: return;
        }
    }
}

// CLIENTE
static Cliente ui_selecionar_cliente(Loja loja, const char* prompt) {
    char termo[31];
    ui_read_line(prompt, termo, sizeof(termo));
    TabelaClientes tbl = loja_clientes(loja);

    Cliente exato = tabela_clientes_buscar_id(tbl, termo);
    if (exato) return exato;

    Cliente matches[MAX_CLIENTES];
    u16 count = tabela_clientes_filtrar_nome(tbl, termo, matches);

    if (count == 0) {
        ui_err("Nenhum cliente encontrado para '%s'.", termo);
        return NULL;
    }

    if (count == 1) {
        return matches[0];
    }

    printf("Foram encontrados %u clientes para '%s':\n", count, termo);
    for (u16 i = 0; i < count; i++) {
        printf("  [%u] [%s] %s\n", i+1, cliente_id(matches[i]), cliente_nome(matches[i]));
    }
    printf("  [0] Cancelar\n");
    i32 escolha = ui_read_int("Selecione o cliente: ", 0, (i32)count);
    if (escolha == 0) return NULL;

    return matches[escolha-1];
}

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
    Cliente c = ui_selecionar_cliente(loja, "Digite o ID ou nome do cliente a ser removido: ");
    TabelaClientes tbl = loja_clientes(loja);

    if (c) {
        if (tabela_clientes_remover(tbl, cliente_id(c))) {
            ui_ok("Cliente '%s' removido.", cliente_nome(c));
        } else {
            ui_err("Cliente '%s' nao encontrado.", cliente_nome(c));
        }
    }
}

static void handle_cliente_buscar(Loja loja) {
    Cliente c = ui_selecionar_cliente(loja, "Buscar cliente (ID ou nome): ");
    if (c) cliente_print(c);
}

static void handle_cliente_listar(Loja loja) {
    TabelaClientes tbl = loja_clientes(loja);
    tabela_clientes_listar(tbl);
}

static void menu_clientes(Loja loja, Arena arena) {
    for (;;) {
        ui_clear();
        ui_flush_status();

        printf("\n--- GEEK CENTER > CLIENTES ---\n");
        printf("[1] Inserir cliente\n");
        printf("[2] Remover cliente\n");
        printf("[3] Buscar cliente\n");
        printf("[4] Listar cliente\n");
        printf("[0] Voltar\n");

        switch(ui_read_int("Escolha: ", 0, 4)) {
        case 1: handle_cliente_inserir(loja, arena); break;
        case 2: handle_cliente_remover(loja); break;
        case 3:
                handle_cliente_buscar(loja);
                if (g_status[0] == '\0') ui_pause();
                break;
                break;
        case 4:
                handle_cliente_listar(loja);
                ui_pause();
                break;
        case 0: return;
        }
    }
}
// COMPRAS E RECOMENDACAO
static void handle_compra_inserir(Loja loja, Arena arena) {
    Cliente c = ui_selecionar_cliente(loja, "Digite o ID ou nome do cliente: ");
    if (!c) return;
    Produto p = ui_selecionar_produto(loja, "Digite o ID ou nome do produto: ");
    if (!p) return;

    if (loja_registrar_compra(loja, arena, cliente_id(c), produto_id(p))) {
        ui_ok("Compra registrada.", "");
    } else {
        ui_err("Estoque cheio.");
    }
}

static void handle_recomendar(Loja loja) {
    ui_clear();
    ui_flush_status();

    Cliente c = ui_selecionar_cliente(loja, "Digite o ID ou nome do cliente: ");
    if (!c) return;

    Produto rec = loja_recomendar_produto(loja, cliente_id(c));
    if (!rec) {
        ui_err("Cliente '%s' nao possui compras para recomendacao.", cliente_nome(c));
        return;
    }

    printf("\n>>> Recomendacao para '%s':\n", cliente_nome(c));
    produto_print(rec);
}

static Cliente ui_resolver_cliente(Loja loja, const char* id) {
    TabelaClientes tbl = loja_clientes(loja);
    for (u16 i = 0; i < tabela_clientes_qtd(tbl); i++) {
        Cliente c = tabela_clientes_get(tbl, i);
        if (strcmp(cliente_id(c), id) == 0) return c;
    }
    return NULL;
}

static Produto ui_resolver_produto(Loja loja, const char* id) {
    Estoque est = loja_estoque(loja);
    for (u16 i = 0; i < estoque_qtd(est); i++) {
        Produto p = estoque_get(est, i);
        if (strcmp(produto_id(p), id) == 0) return p;
    }
    return NULL;
}

static void ui_print_compras(Loja loja, const Compra compras[], u16 qtd) {
    printf("\n+-------+-------------------------------+--------------------------------+\n");
    printf("| ID    | Cliente                        | Produto                        |\n");
    printf("+-------+--------------------------------+--------------------------------+\n");
    for (u16 i = 0; i < qtd; i++) {
        Compra c = compras[i];
        Cliente cli = ui_resolver_cliente(loja, compra_id_cliente(c));
        Produto p = ui_resolver_produto(loja, compra_id_produto(c));

        const char *nome_c = c ? cliente_nome(cli) : "(Removido)";
        const char *nome_p = p ? produto_nome(p) : "(Removido)";

        printf("| %-5s | %-30.30s | %-30.30s |\n",
               compra_id(c),
               nome_c,
               nome_p);
    }
}

static void handle_compras_buscar(Loja loja) {
    ui_clear();
    ui_flush_status();

    printf("\nBuscar compra por:\n");
    printf("  [1] ID da compra\n");
    printf("  [2] Cliente\n");
    printf("  [3] Produto\n");
    printf("  [4] Cliente e Produto\n");
    printf("  [0] Cancelar\n");

    i32 modo = ui_read_int("Opcao: ", 0, 4);
    if (modo == 0) {
        g_status[0] = ' ';
        return;
    }

    Compra matches[MAX_COMPRAS];
    u16 qtd = 0;

    switch (modo) {
        case 1: {
            char id[6];
            ui_read_line("Digite o ID da compra: ", id, sizeof(id));
            Compra c = loja_buscar_compra_id(loja, id);
            if (c) matches[qtd++] = c;
        } break;
        case 2: {
            Cliente c = ui_selecionar_cliente(loja, "Cliente (ID ou nome): ");
            if (!c) return;
            qtd = loja_filtrar_compras(loja, cliente_id(c), NULL, matches);
        } break;
        case 3: {
            Produto p = ui_selecionar_produto(loja, "Produto (ID ou nome): ");
            if (!p) return;
            qtd = loja_filtrar_compras(loja, NULL, produto_id(p), matches);
        } break;
        case 4: {
            Cliente c = ui_selecionar_cliente(loja, "Cliente (ID ou nome): ");
            if (!c) return;
            Produto p = ui_selecionar_produto(loja, "Produto (ID ou nome): ");
            if (!p) return;
            qtd = loja_filtrar_compras(loja, cliente_id(c), produto_id(p), matches);
        } break;
    }
    if (qtd == 0) {
        ui_err("Nenhuma compra encontrada.");
        return;
    }
    ui_print_compras(loja, matches, qtd);
}

static void menu_compras_recomendacao(Loja loja, Arena arena) {
    for (;;) {
        ui_clear();
        ui_flush_status();

        printf("\n--- GEEK CENTER > COMPRAS E RECOMEDACAO ---\n");
        printf("[1] Inserir Compra\n");
        printf("[2] Buscar Compra\n");
        printf("[3] Recomendar Produto\n");
        printf("[0] Voltar\n");

        switch(ui_read_int("Escolha: ", 0, 3)) {
        case 1: handle_compra_inserir(loja, arena); break;
        case 2:
                handle_compras_buscar(loja);
                if (g_status[0] == '\0') ui_pause();
                break;
        case 3:
            handle_recomendar(loja);
            ui_pause();
            break;
        case 0: return;
        }
    }
}

// RELATORIOS
static const char* SORT_STR[] = {
    [VENDAS] = "Vendas",
    [RECEITA] = "Receita",
    [NOME] = "Nome",
};

// -- // ~produtos
static void handle_relatorio_produtos(Loja loja, SortingProdutos sort)
{
        RelatorioProduto prods[MAX_PRODUTOS];
        f64 receita_geral = 0.0;
        u16 n_prods = loja_relatorio_produtos(loja, prods, &receita_geral, sort);

        ui_clear();
        ui_flush_status();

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

        ui_pause();
}

static void match_sorting_produtos(Loja loja) {
    printf("Ordenar por: [0] Vendas  [1] Receita  [2] Nome\n");
    SortingProdutos sort = (SortingProdutos)ui_read_int("Escolha: ", 0, 2);

    handle_relatorio_produtos(loja, sort);
}

// -- // ~clientes
static void handle_relatorio_clientes(Loja loja, SortingClientes sort) {
    RelatorioCliente clientes[MAX_CLIENTES];
    u16 n_clientes = loja_relatorio_clientes(loja, clientes, sort);

    ui_clear();
    ui_flush_status();

    printf("\n=== CLIENTES (%s ↓) ===\n", SORT_STR[sort]);
    printf("+-------+--------------------------------+--------------------------------+---------------+\n");
    printf("| ID    | Nome                           | Endereco                       | Total Gasto   |\n");
    printf("+-------+--------------------------------+--------------------------------+---------------+\n");
    for (u16 i = 0; i < n_clientes; i++) {
        Cliente c = clientes[i].cliente;
        printf("| %-5s | %-30.30s | %-30.30s | R$ %10.2f |\n",
               cliente_id(c),
                cliente_nome(c),
                cliente_endereco(c),
                clientes[i].total_gasto);
    }
    printf("+-------+--------------------------------+--------------------------------+---------------+\n");
    
    ui_pause();
}

static void match_sorting_clientes(Loja loja) {
    printf("Ordenar por: [0] Compras  [1] Gastos  [2] Nome\n");
    SortingClientes sort = (SortingClientes)ui_read_int("Escolha: ", 0, 2);

    handle_relatorio_clientes(loja, sort);
}

static void menu_relatorios(Loja loja) {
    for (;;) {
        ui_clear();
        ui_flush_status();

        printf("\n--- GEEK CENTER > RELATORIOS ---\n");
        printf("[1] Relatorio Produtos\n");
        printf("[2] Relatorio Clientes\n");
        printf("[0] Voltar\n");
        switch(ui_read_int("Escolha: ", 0, 2)) {
        case 1: match_sorting_produtos(loja); break;
        case 2: match_sorting_clientes(loja); break;
        case 0: return;
        }
    }
}

void ui_run(Loja loja, Arena arena) {
    for (;;) {
        ui_clear();
        ui_flush_status();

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
        case 2: menu_clientes(loja, arena); break;
        case 3: menu_compras_recomendacao(loja, arena); break;
        case 4: menu_relatorios(loja); break;
        case 5:
                if (loja_popular_demo(loja, arena)) {
                    ui_ok("Dados carregados.");
                } else {
                    ui_err("Capacidade insuficiente.");
                }
                break;
        case 0:
                ui_clear();
                printf("Encerrando...\n");
                return;
        }
    }
}
