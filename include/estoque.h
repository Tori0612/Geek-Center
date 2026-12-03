#ifndef ESTOQUE_H
#define ESTOQUE_H

#include "base.h"
#include "produto.h"

#define MAX_PRODUTOS 300

typedef struct estoque_type *Estoque;

Estoque estoque_criar(Arena arena);
bool estoque_inserir(Estoque est, Arena arena,
    const char *nome, TipoProduto tipo, f64 valor, const char *desc);
bool estoque_remover(Estoque est, const char *id);
Produto estoque_get(Estoque est, u16 index);
Produto estoque_buscar_id(Estoque est, const char *id);
Produto estoque_buscar_nome(Estoque est, const char *nome);
u16 estoque_filtrar_nome(Estoque est, const char *termo, Produto out[MAX_PRODUTOS]);
u16 estoque_qtd(Estoque est);
void estoque_listar(Estoque est);

#endif
