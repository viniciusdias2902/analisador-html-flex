/*
 * Operações sobre o conteúdo textual de um documento HTML.
 *
 * Os trechos são passados como ponteiro + tamanho porque vêm diretamente do
 * analisador léxico e não precisam terminar em '\0'.
 */
#ifndef TEXTO_H
#define TEXTO_H

#include <stdbool.h>
#include <stddef.h>

/* Espaço em branco segundo o HTML: espaço, tabulação e quebras de linha. */
bool texto_eh_espaco(char caractere);

/*
 * Devolve uma cópia do trecho como o navegador o exibiria: sem espaços nas
 * pontas e com cada sequência de espaços reduzida a um único espaço.
 * O resultado deve ser liberado com free().
 */
char *texto_normalizar(const char *texto, size_t tamanho);

/*
 * Quantidade de bytes ocupada pelo caractere que começa em `texto`, sem
 * ultrapassar `restante` (que deve ser maior que zero). Uma sequência UTF-8
 * e uma entidade como &amp; ou &#233; valem, cada uma, um único caractere.
 */
size_t texto_tamanho_do_caractere(const char *texto, size_t restante);

#endif /* TEXTO_H */
