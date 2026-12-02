/* Testes das operações sobre o conteúdo textual. */
#include <stdlib.h>

#include "teste.h"
#include "util/texto.h"

static void identifica_os_espacos_do_html(void)
{
    VERIFICAR(texto_eh_espaco(' '));
    VERIFICAR(texto_eh_espaco('\t'));
    VERIFICAR(texto_eh_espaco('\n'));
    VERIFICAR(texto_eh_espaco('\r'));
    VERIFICAR(texto_eh_espaco('\f'));
    VERIFICAR(!texto_eh_espaco('a'));
    VERIFICAR(!texto_eh_espaco('\xC3'));
}

static void normaliza_espacos_das_pontas_e_do_meio(void)
{
    const char *bruto = "\n   Olá,\n\t  mundo   cruel  \n";
    char *normalizado = texto_normalizar(bruto, strlen(bruto));

    VERIFICAR_TEXTO("Olá, mundo cruel", normalizado);
    free(normalizado);
}

static void normaliza_texto_so_de_espacos_para_vazio(void)
{
    char *normalizado = texto_normalizar(" \n\t ", 4);

    VERIFICAR_TEXTO("", normalizado);
    free(normalizado);
}

static void normaliza_apenas_o_trecho_indicado(void)
{
    char *normalizado = texto_normalizar("um dois tres", 6);

    VERIFICAR_TEXTO("um doi", normalizado);
    free(normalizado);
}

static void caractere_ascii_ocupa_um_byte(void)
{
    VERIFICAR_INT(1, texto_tamanho_do_caractere("abc", 3));
}

static void caractere_utf8_ocupa_varios_bytes(void)
{
    VERIFICAR_INT(2, texto_tamanho_do_caractere("éa", 3));
    VERIFICAR_INT(3, texto_tamanho_do_caractere("€a", 4));
    VERIFICAR_INT(4, texto_tamanho_do_caractere("😀a", 5));
}

static void caractere_utf8_truncado_nao_ultrapassa_o_trecho(void)
{
    VERIFICAR_INT(2, texto_tamanho_do_caractere("€", 2));
}

static void entidade_conta_como_um_unico_caractere(void)
{
    VERIFICAR_INT(5, texto_tamanho_do_caractere("&amp;x", 6));
    VERIFICAR_INT(6, texto_tamanho_do_caractere("&nbsp;", 6));
    VERIFICAR_INT(6, texto_tamanho_do_caractere("&#233;", 6));
    VERIFICAR_INT(6, texto_tamanho_do_caractere("&#xE9;", 6));
}

static void e_comercial_solto_e_um_caractere_comum(void)
{
    VERIFICAR_INT(1, texto_tamanho_do_caractere("& b", 3));
    VERIFICAR_INT(1, texto_tamanho_do_caractere("&;", 2));
    VERIFICAR_INT(1, texto_tamanho_do_caractere("&semfim", 7));
    VERIFICAR_INT(1, texto_tamanho_do_caractere("&amp;", 4));
    VERIFICAR_INT(1, texto_tamanho_do_caractere("&#;", 3));
}

int main(void)
{
    EXECUTAR(identifica_os_espacos_do_html);
    EXECUTAR(normaliza_espacos_das_pontas_e_do_meio);
    EXECUTAR(normaliza_texto_so_de_espacos_para_vazio);
    EXECUTAR(normaliza_apenas_o_trecho_indicado);
    EXECUTAR(caractere_ascii_ocupa_um_byte);
    EXECUTAR(caractere_utf8_ocupa_varios_bytes);
    EXECUTAR(caractere_utf8_truncado_nao_ultrapassa_o_trecho);
    EXECUTAR(entidade_conta_como_um_unico_caractere);
    EXECUTAR(e_comercial_solto_e_um_caractere_comum);
    return RESUMO();
}
