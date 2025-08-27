#include <stdlib.h>

typedef enum {H1, H2, H3, P, B, N} type_t;

typedef struct
{
    type_t type;
    char* text;
} Token_t;

Token_t create_token(type_t type, char* text)
{
    Token_t* tk = malloc(sizeof(tk));
    tk->type = type;
    tk->text = text;

    return *tk;
}
