#ifndef COMPRA_H
#define COMPRA_H

#include "base.h"
#include <stdbool.h>

typedef struct compra_type *Compra;

Compra compra_criar(Arena arena, const char id[6], const char id_cliente[6], const char id_produto[6]);
const char *compra_id(Compra c);
const char *compra_id_cliente(Compra c);
const char *compra_id_produto(Compra c);

#endif
