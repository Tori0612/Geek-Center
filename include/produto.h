#ifndef PRODUTO_H
#define PRODUTO_H

#include "base.h"
#include <stdbool.h>

typedef enum { AF, HQ, POSTER, LIVRO, FILME } TipoProduto;
typedef enum { P_ATIVO = 1, P_INATIVO = 0 } StatusProduto;

typedef struct produto_type *Produto;

Produto produto_criar(Arena arena, const char id[6], const char *nome, TipoProduto tipo, f64 valor, const char *desc);
const char *produto_id(Produto p);
const char *produto_nome(Produto p);
f64 produto_valor(Produto p);
TipoProduto produto_tipo(Produto p);
const char *produto_tipo_nome(TipoProduto tipo);
StatusProduto produto_status(Produto p);
void produto_set_status(Produto p, StatusProduto status);
void produto_print(Produto p);

#endif
