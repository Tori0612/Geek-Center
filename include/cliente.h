#ifndef CLIENTE_H
#define CLIENTE_H

#include "base.h"
#include <stdbool.h>

typedef enum { C_ATIVO = 1, C_INATIVO = 0 } StatusCliente;

typedef struct cliente_type *Cliente;

Cliente cliente_criar(Arena arena, const char id[6], const char* nome, const char* endereco);
const char *cliente_id(Cliente c);
const char *cliente_nome(Cliente c);
const char *cliente_endereco(Cliente c);
StatusCliente cliente_status(Cliente c);
void cliente_set_status(Cliente c, StatusCliente status);
void cliente_print(Cliente c);

#endif
