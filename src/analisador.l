%{
/*
 * Especificação Flex do analisador de código HTML.
 *
 * Etapa 3 do roteiro: reconhecer todas as tags (com atributos) e os textos
 * existentes entre elas, exibindo-os.
 *
 * Uma tag de abertura é reconhecida em partes, com o auxílio de um estado
 * exclusivo: "<nome" entra em ETIQUETA, onde cada atributo é casado por uma
 * expressão regular no formato nome/valor, até que ">" ou "/>" encerre a tag.
 * Comentários usam outro estado exclusivo (COMENTARIO), de modo que nada do
 * que estiver dentro deles seja confundido com tags ou texto.
 */
#include "analisador.h"
#include "impressao.h"
#include "tag.h"
#include "texto.h"

/* Dados que acompanham o analisador durante a varredura. */
typedef struct {
    FILE *saida;
    Tag *tag_em_construcao;
} Contexto;

static void concluir_tag(Contexto *contexto);
static void exibir_texto(Contexto *contexto, const char *texto, size_t tamanho);
static void exibir_declaracao(Contexto *contexto, const char *texto,
                              size_t tamanho);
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

    impressao_fechamento(yyextra->saida, 0, nome);
    free(nome);
}

"<!--"              { BEGIN(COMENTARIO); }
{DOCTYPE}           { exibir_declaracao(yyextra, yytext, (size_t)yyleng); }
{DECLARACAO}        { /* outras declarações e instruções: ignoradas */ }

{TEXTO}             { exibir_texto(yyextra, yytext, (size_t)yyleng); }
"<"                 { exibir_texto(yyextra, yytext, (size_t)yyleng); }

<COMENTARIO>{
    "-->"           { BEGIN(INITIAL); }
    [^-]+           { /* conteúdo do comentário */ }
    "-"             { /* hífen que não encerra o comentário */ }
}

<ETIQUETA>{
    {ATRIBUTO}      { tag_adicionar_atributo_de_lexema(
                          yyextra->tag_em_construcao, yytext); }
    "/"?">"         { concluir_tag(yyextra); BEGIN(INITIAL); }
    {ESPACO}+       { /* separador entre atributos */ }
    .               { /* caractere solto dentro da tag: ignorado */ }
}

%%

static void concluir_tag(Contexto *contexto)
{
    impressao_abertura(contexto->saida, 0, contexto->tag_em_construcao);
    tag_destruir(contexto->tag_em_construcao);
    contexto->tag_em_construcao = NULL;
}

static void exibir_texto(Contexto *contexto, const char *texto, size_t tamanho)
{
    char *normalizado = texto_normalizar(texto, tamanho);

    if (normalizado[0] != '\0') {
        impressao_texto(contexto->saida, 0, normalizado);
    }
    free(normalizado);
}

static void exibir_declaracao(Contexto *contexto, const char *texto,
                              size_t tamanho)
{
    char *normalizada = texto_normalizar(texto, tamanho);

    impressao_declaracao(contexto->saida, normalizada);
    free(normalizada);
}

void analisador_processar(FILE *entrada, FILE *saida)
{
    Contexto contexto = {saida, NULL};
    yyscan_t leitor;

    yylex_init_extra(&contexto, &leitor);
    yyset_in(entrada, leitor);
    yylex(leitor);
    yylex_destroy(leitor);

    /* Sobra apenas se o arquivo terminar no meio de uma tag. */
    tag_destruir(contexto.tag_em_construcao);
}
