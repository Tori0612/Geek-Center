#include "estoque.h"
#include "produto.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

struct estoque_type {
    Produto produtos[MAX_PRODUTOS];
    u16 qtd;
    u16 next_id;
};

Estoque estoque_criar(Arena arena) {
    Estoque est = PUSH_STRUCT(arena, struct estoque_type, true);
    if (!est) terminate("Estoque nao pode ser alocado.");

    est->qtd = 0;
    est->next_id = 1;

    return est;
}

bool estoque_inserir(
    Estoque est, Arena arena, const char *nome,
    TipoProduto tipo, f64 valor, const char *desc
) {
    if (est->qtd == MAX_PRODUTOS) return false;

    char novo_id[6];
    utils_gerar_id(novo_id, &est->next_id);

    Produto p = produto_criar(arena, novo_id, nome, tipo, valor, desc);
    est->produtos[est->qtd++] = p;
    return true;
}

Produto estoque_get(Estoque est, u16 index) {
    if (index >= est->qtd) return NULL;
    return est->produtos[index];
}

Produto estoque_buscar_id(Estoque est, const char *id) {
    for (u16 i = 0; i < est->qtd; i++) {
        Produto p = est->produtos[i];
        if (produto_status(p) == P_ATIVO &&
                strcmp(produto_id(p), id) == 0) {
                    return p;
        }
    }
    return NULL;
}

Produto estoque_buscar_nome(Estoque est, const char *nome) {
    for (u16 i = 0; i < est->qtd; i++) {
        Produto p = est->produtos[i];
        if (produto_status(p) == P_ATIVO &&
                strcmp(produto_nome(p), nome) == 0) {
                    return p;
        }
    }
    return NULL;
}

u16 estoque_filtrar_nome(Estoque est, const char *termo, Produto out[MAX_PRODUTOS]) {
    u16 count = 0;
    for (u16 i = 0; i < est->qtd; i++) {
        Produto p = est->produtos[i];
        if (produto_status(p) == P_ATIVO &&
                utils_str_contains_icase(produto_nome(p), termo)) {
            out[count++] = p;
        }
    }
    return count;
}

u16 estoque_qtd(Estoque est) {
    return est->qtd;
}

void estoque_listar(Estoque est) {
    printf("\n=== Estoque ===\n");
    printf("+-------+--------------------------------+---------------+---------------+\n");
    printf("| ID    | Nome                           | Tipo          | Valor         |\n");
    printf("+-------+--------------------------------+---------------+---------------+\n");
    for (u16 i = 0; i < est->qtd; i++) {
        Produto p = est->produtos[i];
        if (produto_status(p) == P_ATIVO) {
            produto_print(p);
        }
    }
    printf("+-------+--------------------------------+---------------+---------------+\n");
}

bool estoque_remover(Estoque est, const char *id) {
    Produto p = estoque_buscar_id(est, id);
    if (!p) return false;

    produto_set_status(p, P_INATIVO);

    return true;
}
