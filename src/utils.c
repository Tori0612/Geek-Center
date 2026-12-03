#include "utils.h"
#include <ctype.h>

static u16 permutar_u16(u16 i) {
    i ^= i >> 8;
    i *= 0x9E37u;
    i ^= i >> 7;
    i *= 0x85EBu;
    i ^= i >> 8;

    return i;
}

void utils_gerar_id(char out[6], u16 *counter) {
    u16 raw = permutar_u16((*counter)++);
    snprintf(out, 6, "%05u", raw);
}

bool utils_str_contains_icase(const char* haystack, const char* needle) {
    if (!*needle) return true;

    for (const char* h = haystack; *h; h++) {
        const char* h_it = h;
        const char* n_it= needle;
        while (*h_it && *n_it &&
                tolower((unsigned char)*h_it) == tolower((unsigned char)*n_it)) {
            h_it++;
            n_it++;
        }
        if (*n_it == '\0') return true;
    }
    return false;
}

