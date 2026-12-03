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

static const char* STATUS_STR[] = {
    [C_ATIVO] = "Ativo",
    [C_INATIVO] = "Inativo",
};

Cliente cliente_criar(
    Arena arena, const char id[6], const char* nome, const char* endereco
) {
    Cliente c = PUSH_STRUCT(arena, struct cliente_type, true);
    if (!c) terminate("Cliente nao pode ser alocado.");

    snprintf(c->ID, sizeof(c->ID), "%s", id);
    snprintf(c->Nome, sizeof(c->Nome), "%s", nome);
    snprintf(c->Endereco, sizeof(c->Endereco), "%s", endereco);

    c->Status = C_ATIVO;

    return c;
}

const char *cliente_id(Cliente c) {
    return c->ID;
}

const char *cliente_nome(Cliente c) {
    return c->Nome;
}

const char *cliente_endereco(Cliente c) {
    return c->Endereco;
}

StatusCliente cliente_status(Cliente c) {
    return c->Status;
}

void cliente_set_status(Cliente c, StatusCliente status) {
    c->Status = status;
}

void cliente_print(Cliente c) {
    printf("| %-5s | %-30.30s | %-7s |\n",
            c->ID, c->Nome, STATUS_STR[c->Status]);
}
