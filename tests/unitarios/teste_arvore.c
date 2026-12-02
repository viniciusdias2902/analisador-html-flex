/* Testes da árvore que representa o documento. */
#include "dominio/arvore.h"
#include "unity.h"

static No *raiz = NULL;

void setUp(void)
{
    raiz = arvore_criar();
}

void tearDown(void)
{
    arvore_destruir(raiz);
}

static void nasce_apenas_com_a_raiz(void)
{
    TEST_ASSERT_EQUAL_INT(NO_RAIZ, raiz->tipo);
    TEST_ASSERT_EQUAL_INT(0, raiz->quantidade_filhos);
    TEST_ASSERT_NULL(raiz->tag);
    TEST_ASSERT_NULL(raiz->texto);
}

static void adiciona_elemento_com_copia_da_tag(void)
{
    Tag *tag = tag_criar("a");
    No *no;

    tag_adicionar_atributo(tag, "href", "x.html");
    no = arvore_adicionar_elemento(raiz, tag);
    tag_destruir(tag);

    TEST_ASSERT_EQUAL_INT(NO_ELEMENTO, no->tipo);
    TEST_ASSERT_EQUAL_STRING("a", no->tag->nome);
    TEST_ASSERT_EQUAL_STRING("x.html", no->tag->atributos[0].valor);
    TEST_ASSERT_EQUAL_INT(1, raiz->quantidade_filhos);
    TEST_ASSERT_EQUAL_PTR(no, raiz->filhos[0]);
}

static void adiciona_texto_com_copia_do_conteudo(void)
{
    char conteudo[] = "Olá";
    No *no = arvore_adicionar_texto(raiz, conteudo);

    conteudo[0] = 'x';
    TEST_ASSERT_EQUAL_INT(NO_TEXTO, no->tipo);
    TEST_ASSERT_EQUAL_STRING("Olá", no->texto);
    TEST_ASSERT_NULL(no->tag);
}

static void adiciona_declaracao(void)
{
    No *no = arvore_adicionar_declaracao(raiz, "<!DOCTYPE html>");

    TEST_ASSERT_EQUAL_INT(NO_DECLARACAO, no->tipo);
    TEST_ASSERT_EQUAL_STRING("<!DOCTYPE html>", no->texto);
}

static void preserva_a_ordem_dos_filhos(void)
{
    Tag *tag = tag_criar("p");
    No *paragrafo = arvore_adicionar_elemento(raiz, tag);

    arvore_adicionar_texto(paragrafo, "um");
    arvore_adicionar_elemento(paragrafo, tag);
    arvore_adicionar_texto(paragrafo, "dois");
    tag_destruir(tag);

    TEST_ASSERT_EQUAL_INT(3, paragrafo->quantidade_filhos);
    TEST_ASSERT_EQUAL_STRING("um", paragrafo->filhos[0]->texto);
    TEST_ASSERT_EQUAL_INT(NO_ELEMENTO, paragrafo->filhos[1]->tipo);
    TEST_ASSERT_EQUAL_STRING("dois", paragrafo->filhos[2]->texto);
}

static void aceita_muitos_filhos_e_muitos_niveis(void)
{
    Tag *tag = tag_criar("div");
    No *no = raiz;

    for (int i = 0; i < 200; i++) {
        arvore_adicionar_texto(raiz, "x");
    }
    for (int i = 0; i < 200; i++) {
        no = arvore_adicionar_elemento(no, tag);
    }
    tag_destruir(tag);

    TEST_ASSERT_EQUAL_INT(201, raiz->quantidade_filhos);
    TEST_ASSERT_EQUAL_INT(0, no->quantidade_filhos);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(nasce_apenas_com_a_raiz);
    RUN_TEST(adiciona_elemento_com_copia_da_tag);
    RUN_TEST(adiciona_texto_com_copia_do_conteudo);
    RUN_TEST(adiciona_declaracao);
    RUN_TEST(preserva_a_ordem_dos_filhos);
    RUN_TEST(aceita_muitos_filhos_e_muitos_niveis);
    return UNITY_END();
}
