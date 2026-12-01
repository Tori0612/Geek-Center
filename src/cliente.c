#include "cliente.h"
#include "base.h"
#include <stdio.h>

#define ID_SIZE 6
#define NOME_SIZE 30
#define ENDERECO_SIZE 100

struct cliente_type {
    char ID[ID_SIZE];
    char Nome[NOME_SIZE];
    char Endereco[ENDERECO_SIZE];
    StatusCliente Status;
};

Cliente cliente_criar(
    Arena arena, const char id[6], const char* nome, const char* endereco
) {
    Cliente c = PUSH_STRUCT(arena, struct cliente_type, true);
    if (!c) terminate("Cliente nao pode ser alocado.");

    snprintf(c->ID, sizeof(c->ID), "%s", id);
    snprintf(c->Nome, sizeof(c->Nome), "%s", nome);
    snprintf(c->Endereco, sizeof(c->Endereco), "%s", endereco);

    c->Status = ATIVO;

    return c;
}

const char *cliente_id(Cliente c) {
    return c->ID;
}

const char *cliente_nome(Cliente c) {
    return c->Nome;
}

StatusCliente cliente_status(Cliente c) {
    return c->Status;
}

void cliente_set_status(Cliente c, StatusCliente status) {
    c->Status = status;
}
