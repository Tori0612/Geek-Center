#include "produto.h"
#include "base.h"
#include <stdio.h>

#define ID_SIZE 6
#define NOME_SIZE 30
#define DESC_SIZE 100

struct produto_type {
    char ID[ID_SIZE]; //6 (5 + null [\0])
    char Nome[NOME_SIZE]; //30
    TipoProduto Tipo;
    f64 Valor;
    char Descricao[DESC_SIZE]; //100
    StatusProduto Status;
};

static const char* TIPO_STR[] = {
    [AF] = "Action Figure",
    [HQ] = "HQ",
    [POSTER] =  "Poster",
    [LIVRO] =  "Livro",
    [FILME] =  "Filme",
};

Produto produto_criar(
    Arena arena, const char id[6], const char *nome,
    TipoProduto tipo, f64 valor, const char *desc
) {
    Produto p = PUSH_STRUCT(arena, struct produto_type, true);
    if (!p) terminate("Produto nao pode ser alocado.");

    snprintf(p->ID, sizeof(p->ID), "%s", id);
    snprintf(p->Nome, sizeof(p->Nome), "%s", nome);
    snprintf(p->Descricao, sizeof(p->Descricao), "%s", desc);

    p->Tipo = tipo;
    p->Valor = valor;
    p->Status = ATIVO;

    return p;
}
const char *produto_id(Produto p) {
    return p->ID;
}
const char *produto_nome(Produto p) {
    return p->Nome;
}

f64 produto_valor(Produto p) {
    return p->Valor;
}

TipoProduto produto_tipo(Produto p) {
    return p->Tipo;
}

const char *produto_tipo_nome(TipoProduto tipo) {
    return TIPO_STR[tipo];
}

StatusProduto produto_status(Produto p) {
    return p->Status;
}

void produto_set_status(Produto p, StatusProduto status) {
    p->Status = status;
}

void produto_print(Produto p) {
    printf("[%s] %s (%s) - R$ %.2f\n",
            p->ID, p->Nome, TIPO_STR[p->Tipo], p->Valor);
    printf("          %s\n", p->Descricao);
}
