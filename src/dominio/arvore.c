#include "dominio/arvore.h"

#include <stdlib.h>
#include <string.h>

#include "util/memoria.h"

static No *criar_no(TipoDeNo tipo)
{
    No *no = memoria_alocar(sizeof *no);

    no->tipo = tipo;
    no->tag = NULL;
    no->texto = NULL;
    no->filhos = NULL;
    no->quantidade_filhos = 0;
    no->capacidade_filhos = 0;
    return no;
}

static No *anexar(No *pai, No *filho)
{
    if (pai->quantidade_filhos == pai->capacidade_filhos) {
        pai->capacidade_filhos =
            pai->capacidade_filhos > 0 ? 2 * pai->capacidade_filhos : 4;
        pai->filhos = memoria_realocar(
            pai->filhos, pai->capacidade_filhos * sizeof *pai->filhos);
    }
    pai->filhos[pai->quantidade_filhos++] = filho;
    return filho;
}

static No *criar_no_de_texto(TipoDeNo tipo, const char *texto)
{
    No *no = criar_no(tipo);

    no->texto = memoria_duplicar_texto(texto, strlen(texto));
    return no;
}

No *arvore_criar(void)
{
    return criar_no(NO_RAIZ);
}

void arvore_destruir(No *no)
{
    if (no == NULL) {
        return;
    }
    for (size_t i = 0; i < no->quantidade_filhos; i++) {
        arvore_destruir(no->filhos[i]);
    }
    free(no->filhos);
    free(no->texto);
    tag_destruir(no->tag);
    free(no);
}

No *arvore_adicionar_declaracao(No *pai, const char *texto)
{
    return anexar(pai, criar_no_de_texto(NO_DECLARACAO, texto));
}

No *arvore_adicionar_elemento(No *pai, const Tag *tag)
{
    No *no = criar_no(NO_ELEMENTO);

    no->tag = tag_duplicar(tag);
    return anexar(pai, no);
}

No *arvore_adicionar_texto(No *pai, const char *texto)
{
    return anexar(pai, criar_no_de_texto(NO_TEXTO, texto));
}
