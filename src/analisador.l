%{
/*
 * Especificação Flex do analisador de código HTML.
 *
 * O analisador apenas reconhece os elementos léxicos do documento e os
 * repassa ao módulo `documento`, que monta a hierarquia e as estatísticas.
 *
 * Estados exclusivos:
 *   ETIQUETA    interior de uma tag de abertura. "<nome" entra no estado,
 *               cada atributo é casado por uma expressão regular no formato
 *               nome/valor, e ">" ou "/>" encerra a tag.
 *   COMENTARIO  interior de <!-- ... -->, para que nada ali dentro seja
 *               confundido com tags ou texto.
 */
#include "analisador.h"
#include "tag.h"

/* Dados que acompanham o analisador durante a varredura. */
typedef struct {
    Documento *documento;
    Tag *tag_em_construcao;
} Contexto;

static void concluir_tag(Contexto *contexto, bool autofechada);

/* Todo lexema reconhecido passa por aqui: é assim que as linhas são contadas. */
#define YY_USER_ACTION \
    documento_registrar_fonte(yyextra->documento, yytext, (size_t)yyleng);
%}

%option noyywrap nounput noinput nodefault
%option reentrant never-interactive
%option extra-type="Contexto *"

%x ETIQUETA COMENTARIO

ESPACO          [ \t\r\n\f]
NOME_TAG        [A-Za-z][A-Za-z0-9:_.-]*
NOME_ATRIBUTO   [^ \t\r\n\f"'<>/=]+
VALOR_DUPLAS    \"[^"]*\"
VALOR_SIMPLES   '[^']*'
VALOR_SEM_ASPAS [^ \t\r\n\f"'<>=`]+
VALOR           {VALOR_DUPLAS}|{VALOR_SIMPLES}|{VALOR_SEM_ASPAS}
ATRIBUTO        {NOME_ATRIBUTO}({ESPACO}*"="{ESPACO}*{VALOR})?
DOCTYPE         "<!"[Dd][Oo][Cc][Tt][Yy][Pp][Ee][^>]*">"
    /* O [^->] impede que um comentário seja lido como declaração qualquer. */
DECLARACAO      "<!"[^->][^>]*">"|"<!>"|"<?"[^>]*">"
    /* Um "<" que não inicia tag, comentário nem declaração faz parte do texto. */
TEXTO           ([^<]|"<"[^A-Za-z/!?<])+

%%

"<"{NOME_TAG} {
    yyextra->tag_em_construcao = tag_criar(yytext + 1);
    BEGIN(ETIQUETA);
}

"</"{NOME_TAG}{ESPACO}*">" {
    char *nome = tag_extrair_nome_de_fechamento(yytext);

    documento_fechar_tag(yyextra->documento, nome);
    free(nome);
}

"<!--"              { BEGIN(COMENTARIO); }
{DOCTYPE}           { documento_declarar(yyextra->documento, yytext,
                                         (size_t)yyleng); }
{DECLARACAO}        { /* outras declarações e instruções: ignoradas */ }

{TEXTO}             { documento_adicionar_texto(yyextra->documento, yytext,
                                                (size_t)yyleng); }
"<"                 { documento_adicionar_texto(yyextra->documento, yytext,
                                                (size_t)yyleng); }

<ETIQUETA>{
    {ATRIBUTO}      { tag_adicionar_atributo_de_lexema(
                          yyextra->tag_em_construcao, yytext); }
    ">"             { concluir_tag(yyextra, false); BEGIN(INITIAL); }
    "/>"            { concluir_tag(yyextra, true); BEGIN(INITIAL); }
    {ESPACO}+       { /* separador entre atributos */ }
    .               { /* caractere solto dentro da tag: ignorado */ }
}

<COMENTARIO>{
    "-->"           { BEGIN(INITIAL); }
    [^-]+           { /* conteúdo do comentário */ }
    "-"             { /* hífen que não encerra o comentário */ }
}

%%

static void concluir_tag(Contexto *contexto, bool autofechada)
{
    documento_abrir_tag(contexto->documento, contexto->tag_em_construcao,
                        autofechada);
    tag_destruir(contexto->tag_em_construcao);
    contexto->tag_em_construcao = NULL;
}

void analisador_processar(FILE *entrada, Documento *documento)
{
    Contexto contexto = {documento, NULL};
    yyscan_t leitor;

    yylex_init_extra(&contexto, &leitor);
    yyset_in(entrada, leitor);
    yylex(leitor);
    yylex_destroy(leitor);

    /* Sobra apenas se o arquivo terminar no meio de uma tag. */
    tag_destruir(contexto.tag_em_construcao);
}
