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
 *   BRUTO       interior de <script> e <style>: código que não é exibido
 *               pela página e que pode conter "<" e ">" à vontade. Só a tag
 *               de fechamento correspondente encerra o estado.
 */
#include <string.h>

#include "lexico/analisador.h"
#include "util/memoria.h"
#include "dominio/tag.h"

/* Dados que acompanham o analisador durante a varredura. */
typedef struct {
    Documento *documento;
    Tag *tag_em_construcao;
    char *tag_bruta; /* nome da tag de conteúdo bruto aberta, ou NULL */
} Contexto;

/* Devolve true se a tag concluída inicia um trecho de conteúdo bruto. */
static bool concluir_tag(Contexto *contexto, bool autofechada);

/* Devolve true se `lexema` fecha a tag de conteúdo bruto aberta. */
static bool fechar_tag_bruta(Contexto *contexto, const char *lexema);

/* Todo lexema reconhecido passa por aqui: é assim que as linhas são contadas. */
#define YY_USER_ACTION \
    documento_registrar_fonte(yyextra->documento, yytext, (size_t)yyleng);
%}

%option noyywrap nounput noinput nodefault
%option reentrant never-interactive
%option extra-type="Contexto *"

%x ETIQUETA COMENTARIO BRUTO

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
    ">"             { BEGIN(concluir_tag(yyextra, false) ? BRUTO : INITIAL); }
    "/>"            { BEGIN(concluir_tag(yyextra, true) ? BRUTO : INITIAL); }
    {ESPACO}+       { /* separador entre atributos */ }
    .               { /* caractere solto dentro da tag: ignorado */ }
}

<COMENTARIO>{
    "-->"           { BEGIN(INITIAL); }
    [^-]+           { /* conteúdo do comentário */ }
    "-"             { /* hífen que não encerra o comentário */ }
}

<BRUTO>{
    "</"{NOME_TAG}{ESPACO}*">" {
        if (fechar_tag_bruta(yyextra, yytext)) {
            BEGIN(INITIAL);
        }
    }
    [^<]+           { /* código: não é exibido nem contado */ }
    "<"             { /* "<" que faz parte do código */ }
}

%%

static bool concluir_tag(Contexto *contexto, bool autofechada)
{
    const Tag *tag = contexto->tag_em_construcao;
    bool inicia_conteudo_bruto =
        !autofechada && tag_tem_conteudo_bruto(tag->nome);

    documento_abrir_tag(contexto->documento, tag, autofechada);
    if (inicia_conteudo_bruto) {
        contexto->tag_bruta = memoria_duplicar_texto(tag->nome,
                                                     strlen(tag->nome));
    }
    tag_destruir(contexto->tag_em_construcao);
    contexto->tag_em_construcao = NULL;
    return inicia_conteudo_bruto;
}

static bool fechar_tag_bruta(Contexto *contexto, const char *lexema)
{
    char *nome = tag_extrair_nome_de_fechamento(lexema);
    bool fecha = strcmp(nome, contexto->tag_bruta) == 0;

    if (fecha) {
        documento_fechar_tag(contexto->documento, nome);
        free(contexto->tag_bruta);
        contexto->tag_bruta = NULL;
    }
    free(nome);
    return fecha;
}

void analisador_processar(FILE *entrada, Documento *documento)
{
    Contexto contexto = {documento, NULL, NULL};
    yyscan_t leitor;

    yylex_init_extra(&contexto, &leitor);
    yyset_in(entrada, leitor);
    yylex(leitor);
    yylex_destroy(leitor);

    /* Sobram apenas se o arquivo terminar no meio de uma tag ou script. */
    tag_destruir(contexto.tag_em_construcao);
    free(contexto.tag_bruta);
}
