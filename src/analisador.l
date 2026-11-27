%{
/*
 * Especificação Flex do analisador de código HTML.
 *
 * Etapa 1 do roteiro: reconhecer uma única tag e exibi-la.
 */
#include "analisador.h"
%}

%option noyywrap nounput noinput nodefault
%option reentrant never-interactive
%option extra-type="FILE *"

%%

"<html>"    { fprintf(yyextra, "%s\n", yytext); }
.|\n        { /* ainda não tratado */ }

%%

void analisador_processar(FILE *entrada, FILE *saida)
{
    yyscan_t leitor;

    yylex_init_extra(saida, &leitor);
    yyset_in(entrada, leitor);
    yylex(leitor);
    yylex_destroy(leitor);
}
