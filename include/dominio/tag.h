/*
 * Representação de uma tag HTML de abertura e de seus atributos.
 *
 * Nomes de tags e de atributos são guardados em minúsculas, pois o HTML não
 * diferencia maiúsculas de minúsculas neles.
 */
#ifndef TAG_H
#define TAG_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    char *nome;
    char *valor; /* NULL quando o atributo não possui valor (ex.: disabled) */
} Atributo;

typedef struct {
    char *nome;
    Atributo *atributos;
    size_t quantidade_atributos;
    size_t capacidade_atributos;
} Tag;

Tag *tag_criar(const char *nome);
void tag_destruir(Tag *tag);

/* Devolve uma cópia independente da tag e de seus atributos. */
Tag *tag_duplicar(const Tag *tag);

/* Acrescenta um atributo; `valor` pode ser NULL. As strings são copiadas. */
void tag_adicionar_atributo(Tag *tag, const char *nome, const char *valor);

/*
 * Acrescenta um atributo a partir do lexema reconhecido pelo analisador
 * léxico, em uma das formas: nome, nome=valor, nome="valor" ou nome='valor'
 * (com espaços opcionais em torno do sinal de igual).
 */
void tag_adicionar_atributo_de_lexema(Tag *tag, const char *lexema);

/* Devolve o nome contido em um lexema de fechamento como "</Nome >". */
char *tag_extrair_nome_de_fechamento(const char *lexema);

/* Tags vazias (void elements) nunca possuem conteúdo nem fechamento. */
bool tag_eh_vazia(const char *nome);

/*
 * Tags que, mesmo sem fechamento, contam como um par nas estatísticas.
 * O enunciado define exatamente duas: <br> e <img>.
 */
bool tag_conta_como_par_sozinha(const char *nome);

/*
 * Tags em linha (como <b>, <a> e <span>) não interrompem o fluxo do texto:
 * um espaço ao lado delas continua sendo exibido pelo navegador.
 */
bool tag_eh_em_linha(const char *nome);

/*
 * Tags cujo conteúdo é código (JavaScript ou CSS), e não texto exibido pela
 * página: nada dentro delas deve ser interpretado como tag ou como conteúdo.
 */
bool tag_tem_conteudo_bruto(const char *nome);

#endif /* TAG_H */
