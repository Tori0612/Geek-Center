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

u16 utils_read_line(char str[], int n) {
    int ch, i = 0;
    while (isspace(ch = getchar()));
    while (ch != '\n' && ch != EOF) {
        if (i < n) str[i++] = ch;
        ch = getchar();
    }
    str[i] = '\0';
    return i;
}
