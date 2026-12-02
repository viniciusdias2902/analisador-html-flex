/* Testes dos contadores de estatísticas do documento. */
#include "dominio/estatisticas.h"
#include "teste.h"

static void registrar(Estatisticas *estatisticas, const char *trecho)
{
    estatisticas_registrar_trecho(estatisticas, trecho, strlen(trecho));
}

static void comeca_zerada(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    VERIFICAR_INT(0, estatisticas_linhas(&estatisticas));
    VERIFICAR_INT(0, estatisticas_pares(&estatisticas));
    VERIFICAR_INT(0, estatisticas_caracteres(&estatisticas));
}

static void conta_linhas_terminadas_por_quebra(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "um\ndois\ntres\n");
    VERIFICAR_INT(3, estatisticas_linhas(&estatisticas));
}

static void conta_ultima_linha_sem_quebra(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "um\ndois");
    VERIFICAR_INT(2, estatisticas_linhas(&estatisticas));
}

static void conta_linhas_em_branco(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "um\n\n\ndois\n");
    VERIFICAR_INT(4, estatisticas_linhas(&estatisticas));
}

static void acumula_linhas_entre_trechos(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "<p>");
    registrar(&estatisticas, "um\ndo");
    registrar(&estatisticas, "is\n");
    registrar(&estatisticas, "</p>");
    VERIFICAR_INT(3, estatisticas_linhas(&estatisticas));
}

static void quebra_no_estilo_windows_conta_uma_linha(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    registrar(&estatisticas, "um\r\ndois\r\n");
    VERIFICAR_INT(2, estatisticas_linhas(&estatisticas));
}

static void conta_pares_de_tags(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    estatisticas_registrar_par(&estatisticas);
    estatisticas_registrar_par(&estatisticas);
    VERIFICAR_INT(2, estatisticas_pares(&estatisticas));
}

static void soma_caracteres_de_conteudo(void)
{
    Estatisticas estatisticas;

    estatisticas_iniciar(&estatisticas);
    estatisticas_somar_caracteres(&estatisticas, 10);
    estatisticas_somar_caracteres(&estatisticas, 5);
    VERIFICAR_INT(15, estatisticas_caracteres(&estatisticas));
}

int main(void)
{
    EXECUTAR(comeca_zerada);
    EXECUTAR(conta_linhas_terminadas_por_quebra);
    EXECUTAR(conta_ultima_linha_sem_quebra);
    EXECUTAR(conta_linhas_em_branco);
    EXECUTAR(acumula_linhas_entre_trechos);
    EXECUTAR(quebra_no_estilo_windows_conta_uma_linha);
    EXECUTAR(conta_pares_de_tags);
    EXECUTAR(soma_caracteres_de_conteudo);
    return RESUMO();
}
