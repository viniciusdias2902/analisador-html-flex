#include "dominio/tag.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "util/memoria.h"

#define QUANTIDADE(vetor) (sizeof(vetor) / sizeof((vetor)[0]))

static const char *const TAGS_VAZIAS[] = {
    "area", "base", "br", "col", "embed", "hr", "img", "input",
    "link", "meta", "param", "source", "track", "wbr",
};

static const char *const TAGS_PAR_SOZINHAS[] = {"br", "img"};

static const char *const TAGS_EM_LINHA[] = {
    "a",    "abbr", "b",     "bdi",  "bdo",    "cite",   "code", "data",
    "del",  "dfn",  "em",    "font", "i",      "img",    "ins",  "kbd",
    "label", "mark", "q",    "s",    "samp",   "small",  "span", "strike",
    "strong", "sub", "sup",  "time", "tt",     "u",      "var",  "wbr",
};

static const char *const TAGS_DE_CONTEUDO_BRUTO[] = {"script", "style"};

static bool eh_espaco(char caractere)
{
    return isspace((unsigned char)caractere) != 0;
}

static char *duplicar_em_minusculas(const char *texto, size_t tamanho)
{
    char *copia = memoria_duplicar_texto(texto, tamanho);

    for (size_t i = 0; i < tamanho; i++) {
        copia[i] = (char)tolower((unsigned char)copia[i]);
    }
    return copia;
}

static bool pertence(const char *nome, const char *const *lista,
                     size_t quantidade)
{
    for (size_t i = 0; i < quantidade; i++) {
        if (strcmp(nome, lista[i]) == 0) {
            return true;
        }
    }
    return false;
}

static void inserir_atributo(Tag *tag, char *nome, char *valor)
{
    if (tag->quantidade_atributos == tag->capacidade_atributos) {
        tag->capacidade_atributos =
            tag->capacidade_atributos > 0 ? 2 * tag->capacidade_atributos : 4;
        tag->atributos =
            memoria_realocar(tag->atributos, tag->capacidade_atributos *
                                                 sizeof *tag->atributos);
    }
    tag->atributos[tag->quantidade_atributos].nome = nome;
    tag->atributos[tag->quantidade_atributos].valor = valor;
    tag->quantidade_atributos++;
}

Tag *tag_criar(const char *nome)
{
    Tag *tag = memoria_alocar(sizeof *tag);

    tag->nome = duplicar_em_minusculas(nome, strlen(nome));
    tag->atributos = NULL;
    tag->quantidade_atributos = 0;
    tag->capacidade_atributos = 0;
    return tag;
}

void tag_destruir(Tag *tag)
{
    if (tag == NULL) {
        return;
    }
    for (size_t i = 0; i < tag->quantidade_atributos; i++) {
        free(tag->atributos[i].nome);
        free(tag->atributos[i].valor);
    }
    free(tag->atributos);
    free(tag->nome);
    free(tag);
}

Tag *tag_duplicar(const Tag *tag)
{
    Tag *copia = tag_criar(tag->nome);

    for (size_t i = 0; i < tag->quantidade_atributos; i++) {
        tag_adicionar_atributo(copia, tag->atributos[i].nome,
                               tag->atributos[i].valor);
    }
    return copia;
}

void tag_adicionar_atributo(Tag *tag, const char *nome, const char *valor)
{
    inserir_atributo(
        tag, duplicar_em_minusculas(nome, strlen(nome)),
        valor != NULL ? memoria_duplicar_texto(valor, strlen(valor)) : NULL);
}

void tag_adicionar_atributo_de_lexema(Tag *tag, const char *lexema)
{
    const char *fim_do_nome = lexema;
    const char *valor;
    size_t tamanho_do_valor;

    while (*fim_do_nome != '\0' && *fim_do_nome != '=' &&
           !eh_espaco(*fim_do_nome)) {
        fim_do_nome++;
    }

    valor = strchr(fim_do_nome, '=');
    if (valor == NULL) {
        inserir_atributo(
            tag, duplicar_em_minusculas(lexema, (size_t)(fim_do_nome - lexema)),
            NULL);
        return;
    }

    valor++;
    while (eh_espaco(*valor)) {
        valor++;
    }
    tamanho_do_valor = strlen(valor);
    if (tamanho_do_valor >= 2 && (*valor == '"' || *valor == '\'') &&
        valor[tamanho_do_valor - 1] == *valor) {
        valor++;
        tamanho_do_valor -= 2;
    }
    inserir_atributo(
        tag, duplicar_em_minusculas(lexema, (size_t)(fim_do_nome - lexema)),
        memoria_duplicar_texto(valor, tamanho_do_valor));
}

char *tag_extrair_nome_de_fechamento(const char *lexema)
{
    const char *inicio = lexema;
    const char *fim;

    while (*inicio == '<' || *inicio == '/') {
        inicio++;
    }
    fim = inicio;
    while (*fim != '\0' && *fim != '>' && !eh_espaco(*fim)) {
        fim++;
    }
    return duplicar_em_minusculas(inicio, (size_t)(fim - inicio));
}

bool tag_eh_vazia(const char *nome)
{
    return pertence(nome, TAGS_VAZIAS, QUANTIDADE(TAGS_VAZIAS));
}

bool tag_conta_como_par_sozinha(const char *nome)
{
    return pertence(nome, TAGS_PAR_SOZINHAS, QUANTIDADE(TAGS_PAR_SOZINHAS));
}

bool tag_eh_em_linha(const char *nome)
{
    return pertence(nome, TAGS_EM_LINHA, QUANTIDADE(TAGS_EM_LINHA));
}

bool tag_tem_conteudo_bruto(const char *nome)
{
    return pertence(nome, TAGS_DE_CONTEUDO_BRUTO,
                    QUANTIDADE(TAGS_DE_CONTEUDO_BRUTO));
}
