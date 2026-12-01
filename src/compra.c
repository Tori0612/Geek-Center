#include "compra.h"
#include "base.h"
#include <stdio.h>

#define ID_SIZE 6

struct compra_type {
    char ID[ID_SIZE];
    char ID_Cliente[ID_SIZE];
    char ID_Produto[ID_SIZE];
};

Compra compra_criar(Arena arena, const char id[6], const char id_cliente[6], const char id_produto[6]) {
    Compra c = PUSH_STRUCT(arena, struct compra_type, true);
    if (!c) terminate("Compra nao pode ser alocada.");

    snprintf(c->ID, sizeof(c->ID), "%s", id);
    snprintf(c->ID_Cliente, sizeof(c->ID_Cliente), "%s", id_cliente);
    snprintf(c->ID_Produto, sizeof(c->ID_Produto), "%s", id_produto);

    return c;
}

const char *compra_id(Compra c) { return c->ID; }

const char *compra_id_cliente(Compra c) { return c->ID_Cliente; }

const char *compra_id_produto(Compra c) { return c->ID_Produto; }
