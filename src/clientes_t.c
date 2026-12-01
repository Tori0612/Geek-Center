#include "clientes_t.h"
#include "base.h"
#include "cliente.h"
#include "utils.h"
#include <string.h>

struct clientes_t_type {
    Cliente clientes[MAX_CLIENTES];
    u16 qtd;
    u16 next_id;
};

TabelaClientes tabela_clientes_criar(Arena arena) {
    TabelaClientes tbl = PUSH_STRUCT(arena, struct clientes_t_type, true);
    if (!tbl) terminate("Tabela nao pode ser alocada.");

    tbl->qtd = 0;
    tbl->next_id = 1;

    return tbl;
}

bool tabela_clientes_inserir(
    TabelaClientes tbl, Arena arena,
    const char *nome, const char *endereco
) {
    if (tbl->qtd == MAX_CLIENTES) return false;

    char novo_id[6];
    utils_gerar_id(novo_id, &tbl->next_id);

    Cliente c = cliente_criar(arena, novo_id, nome, endereco);
    tbl->clientes[tbl->qtd++] = c;

    return true;
}

Cliente tabela_clientes_buscar_id(TabelaClientes tbl, const char *id) {
    for (u16 i = 0; i < tbl->qtd; i++) {
        Cliente c = tbl->clientes[i];
        if (strcmp(cliente_id(c), id) == 0) {
            return c;
        }
    }
    return NULL;
}

Cliente tabela_clientes_buscar_nome(TabelaClientes tbl, const char *nome) {
    for (u16 i = 0; i < tbl->qtd; i++) {
        Cliente c = tbl->clientes[i];
        if (strcmp(cliente_id(c), nome) == 0) {
            return c;
        }
    }
    return NULL;
}

Cliente tabela_clientes_get(TabelaClientes tbl, u16 index) {
    return tbl->clientes[index];
}

u16 tabela_clientes_qtd(TabelaClientes tbl) {
    return tbl->qtd;
}

void tabela_clientes_listar(TabelaClientes tbl);

bool tabela_clientes_remover(TabelaClientes tbl, const char *id) {
    Cliente c = tabela_clientes_buscar_id(tbl, id);
    if (!c) return false;

    cliente_set_status(c, COMUM);

    return true;
}
