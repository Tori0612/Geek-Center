#include <stdio.h>
#include "base.h"
#include "loja.h"
#include "ui.h"

int main(void) {
    Arena arena = arena_create(MiB(2));
    // Estoque est = estoque_criar(arena);
    // estoque_inserir(est, arena, "Batman Ano Um", HQ, 59.90, "Edicao definitiva");
    // estoque_inserir(est, arena, "Duna", LIVRO, 74.50, "Capa dura - Frank Herbert");
    //
    // estoque_listar(est);
    Loja loja = loja_criar(arena);
    ui_run(loja, arena);

    arena_print_usage(arena);
    arena_destroy(arena);
    return 0;
}
