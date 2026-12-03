#ifndef UTILS_H
#define UTILS_H
#include "base.h"

u16 utils_read_line(char str[], int n);
void utils_gerar_id(char out[6], u16 *counter);
bool utils_str_contains_icase(const char* haystack, const char* needle);

#endif
