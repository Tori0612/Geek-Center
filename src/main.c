#include <stdio.h>
#include "base.h"
#include "loja.h"
#include "ui.h"

int main(void) {
    Arena arena = arena_create(MiB(1));

    Loja loja = loja_criar(arena);
    ui_run(loja, arena);

    arena_print_usage(arena);
    arena_destroy(arena);
    return 0;
}
