#include "tabela_clientes.h"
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
        if (strcmp(cliente_nome(c), nome) == 0) {
            return c;
        }
    }
    return NULL;
}

u16 tabela_clientes_filtrar_nome(TabelaClientes tbl, const char *termo, Cliente out[MAX_CLIENTES]) {
    u16 count = 0;
    for (u16 i = 0; i < tbl->qtd; i++) {
        Cliente c = tbl->clientes[i];
        if (cliente_status(c) == C_ATIVO &&
                utils_str_contains_icase(cliente_nome(c), termo)) {
            out[count++] = c;
        }
    }
    return count;
}

Cliente tabela_clientes_get(TabelaClientes tbl, u16 index) {
    return tbl->clientes[index];
}

u16 tabela_clientes_qtd(TabelaClientes tbl) {
    return tbl->qtd;
}

void tabela_clientes_listar(TabelaClientes tbl) {
    printf("\n=== CLIENTES ===\n");
    printf("+-------+--------------------------------+--------------------------------+---------+\n");
    printf("| ID    | Nome                           | Endereco                       | Status  |\n");
    printf("+-------+--------------------------------+--------------------------------+---------+\n");
    for (u16 i = 0; i < tbl->qtd; i++) {
        Cliente c = tbl->clientes[i];
        const char *status_str = (cliente_status(c) == C_ATIVO) ? "Ativo" : "Inativo";
        printf("| %-5s | %-30.30s | %-30.30s | %-7s |\n",
               cliente_id(c),
               cliente_nome(c),
               cliente_endereco(c),
               status_str);
    }
    printf("+-------+--------------------------------+--------------------------------+---------+\n");
}

bool tabela_clientes_remover(TabelaClientes tbl, const char *id) {
    Cliente c = tabela_clientes_buscar_id(tbl, id);
    if (!c) return false;

    cliente_set_status(c, C_INATIVO);

    return true;
}
