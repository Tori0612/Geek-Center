#ifndef TABELA_CLIENTES_H
#define TABELA_CLIENTES_H

#include "base.h"
#include "cliente.h"

#define MAX_CLIENTES 70

typedef struct clientes_t_type *TabelaClientes;

TabelaClientes tabela_clientes_criar(Arena arena);
bool tabela_clientes_inserir(TabelaClientes tbl, Arena arena,
    const char *nome, const char *endereco);
bool tabela_clientes_remover(TabelaClientes tbl, const char *id);
Cliente tabela_clientes_buscar_id(TabelaClientes tbl, const char *id);
Cliente tabela_clientes_buscar_nome(TabelaClientes tbl, const char *nome);
Cliente tabela_clientes_get(TabelaClientes tbl, u16 index);
u16 tabela_clientes_qtd(TabelaClientes tbl);
void tabela_clientes_listar(TabelaClientes tbl);
u16 tabela_clientes_filtrar_nome(TabelaClientes tbl, const char *termo, Cliente out[MAX_CLIENTES]);

#endif
