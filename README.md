# analisador-html-flex

Lê um documento HTML e mostra **como ele está organizado** e **quanto ele
tem**: a árvore de tags com seus conteúdos, o número de pares de tags, de
linhas e de caracteres exibidos pela página. A leitura é feita por um
analisador léxico gerado pelo **Flex**; o restante é C puro.

Trabalho Prático II da disciplina de Compiladores.

![Saída do programa para exemplos/receita.html](docs/imagens/uso-arquivo.svg)

## Em 30 segundos

```sh
sudo apt install gcc flex make     # o que é preciso ter instalado
make                               # gera ./analisador
./analisador exemplos/receita.html
```

O arquivo [exemplos/receita.html](exemplos/receita.html) é o documento da
imagem acima; qualquer outro `.html` pode ser passado no lugar dele.

## Sem arquivo, o programa lê do teclado

Chamado sem argumentos, o analisador lê a entrada padrão. Digite (ou cole) o
HTML e encerre com `Ctrl+D`; a árvore só aparece depois disso, porque ela é
desenhada quando o documento termina.

![Sessão lendo o HTML do teclado](docs/imagens/uso-teclado.svg)

O mesmo caminho serve para redirecionamento e pipes:

```sh
./analisador < exemplos/receita.html
cat exemplos/receita.html | ./analisador
```

## Como ler a árvore

- Uma linha com `<...>` é uma **tag**, com os atributos que ela tinha no
  documento. As tags de fechamento não aparecem: o fim de um elemento é o
  fim do seu ramo.
- Uma linha sem `<...>` é um **texto**, pendurado na tag a que pertence e já
  sem a indentação do código-fonte.
- `├─` liga um filho que tem irmãos depois dele, `└─` liga o último filho, e
  `│` acompanha um ramo que ainda vai continuar mais abaixo.
- `<!DOCTYPE ...>` aparece na margem, antes de `<html>`. Comentários e o
  código dentro de `<script>` e `<style>` ficam de fora.

## Como cada número é calculado

Usando a receita da primeira imagem:

| Estatística | Valor | De onde vem |
|---|---|---|
| Pares de tags | 9 | `html`, `head`, `title`, `body`, `h1`, `p`, `b` (abrem e fecham) + `br` + `img` |
| Linhas | 13 | as 13 linhas do arquivo, incluindo a do comentário |
| Caracteres | 67 | `Receita` (7) + `Bolo de cenoura` (15) + `Leva 3 cenouras e açúcar.` (25) + `Asse por 40 minutos.` (20) |

As regras por trás desses números:

**Pares.** Conta um par cada tag de fechamento que encerra uma tag aberta.
`<br>` e `<img>` contam um par cada, como manda o enunciado, escritas como
`<br>`, `<br/>` ou `<br />`. As outras tags que não se fecham (`<meta>`,
`<link>`, `<hr>`, `<input>`) aparecem na árvore e não contam, já que o
enunciado só abre exceção para aquelas duas.

**Linhas.** Uma por quebra de linha, mais a última se o arquivo não terminar
em quebra. Linha em branco, linha de comentário e linha de script contam.

**Caracteres.** Conta o que o navegador mostra, não o que está digitado:

- marcação não conta (tags, atributos, comentários, `DOCTYPE`, código de
  `<script>` e `<style>`);
- vários espaços, tabulações e quebras de linha seguidos valem um espaço só,
  e os das pontas de um parágrafo somem, de modo que reindentar o arquivo
  não muda o resultado;
- o espaço encostado em uma tag em linha continua valendo: em
  `Leva <b>3 cenouras</b> e açúcar.` os dois espaços em volta do negrito são
  exibidos, por isso a frase vale 25 e não 23;
- `ç`, `ú` e qualquer outro caractere acentuado valem 1, e uma entidade como
  `&nbsp;` ou `&#233;` também vale 1, porque vira um único símbolo na tela.

## Do enunciado ao código

| O que o enunciado pede | Onde está |
|---|---|
| Analisador construído com Flex | [src/lexico/analisador.l](src/lexico/analisador.l) |
| Arquivo `.html` por argumento, ou entrada padrão | [src/principal.c](src/principal.c) |
| Estrutura hierárquica com tags e conteúdos | [src/analise/documento.c](src/analise/documento.c) monta, [src/saida/impressao.c](src/saida/impressao.c) desenha |
| Quantidade de linhas, pares e caracteres | [src/dominio/estatisticas.c](src/dominio/estatisticas.c) e [src/dominio/conteudo.c](src/dominio/conteudo.c) |
| Tags com atributos no formato nome e valor | expressão regular `ATRIBUTO`, no estado `ETIQUETA` do `.l` |
| `<br>` e `<img>` contam como par | `tag_conta_como_par_sozinha`, em [src/dominio/tag.c](src/dominio/tag.c) |
| `DOCTYPE` e comentários `<!-- ... -->` | regra `DOCTYPE` e estado `COMENTARIO` do `.l` |
| Compilar com `make` | [Makefile](Makefile) |

## Por dentro

O documento percorre o programa em uma única direção:

```
arquivo ou teclado
        │
        ▼
  analisador.l  ── reconhece: declaração, abre tag, fecha tag, texto
        │
        ▼
   documento    ── pilha de elementos abertos  →  árvore de nós
        │          contadores de linhas, pares e caracteres
        ▼
   impressão    ── desenha a árvore e as estatísticas
```

O analisador léxico não sabe nada de hierarquia: ele só reconhece pedaços e
avisa o `documento`. Para isso usa quatro estados do Flex: o inicial, para
textos e começos de tag; `ETIQUETA`, dentro de uma tag de abertura, onde cada
atributo é casado nas formas `nome`, `nome=valor`, `nome="valor"` e
`nome='valor'`; `COMENTARIO`, para que tags comentadas não sejam contadas; e
`BRUTO`, dentro de `<script>` e `<style>`, onde `<` e `>` são só código.
A macro `YY_USER_ACTION` entrega cada pedaço reconhecido ao contador de
linhas, e é isso que garante que nenhuma linha fique de fora.

O `documento` guarda uma pilha com os elementos que ainda não foram
fechados. Abrir uma tag cria um nó como filho do topo e o empilha; fechar
desempilha até encontrar a tag de mesmo nome. A árvore resultante só é
desenhada no final, porque para escolher entre `├─` e `└─` é preciso saber
se o nó tem irmãos depois dele.

Os fontes estão separados em camadas, com os cabeçalhos em
`include/<camada>/` e as implementações em `src/<camada>/`. Uma camada só
inclui as que vêm antes dela:

| Camada | Módulos |
|---|---|
| `util` | `memoria`, `texto`, `pilha` |
| `dominio` | `tag`, `arvore`, `estatisticas`, `conteudo` |
| `saida` | `impressao` |
| `analise` | `documento` |
| `lexico` | `analisador` |

## Testes

```sh
make teste
```

![Trecho da execução dos testes](docs/imagens/testes.svg)

São 100 testes unitários, um arquivo por módulo em `tests/unitarios/`,
escritos com o [Unity](https://github.com/ThrowTheSwitch/Unity). O Unity vai
junto no repositório, em `vendor/unity/`, então não há nada a instalar.
Depois deles rodam 8 testes de integração (`tests/integracao/`), que
executam o programa compilado sobre documentos de exemplo, por arquivo e
pela entrada padrão, e comparam a saída inteira com a esperada.

O desenvolvimento seguiu o roteiro incremental do enunciado (uma tag, todas
as tags, textos, hierarquia e estatísticas) com TDD: no histórico, cada
`feat:` é precedido pelo `test:` que o descreve.

## Limites conhecidos

- O programa não valida HTML. Um fechamento sem abertura é ignorado, e uma
  tag deixada aberta é encerrada junto com a tag que a contém.
- O espaçamento de `<pre>` e `<textarea>` é tratado como o de qualquer outro
  texto, embora o navegador o preserve.
- As entidades são contadas, não traduzidas: `&nbsp;` aparece na árvore como
  foi escrito.

`make pacote` gera `analisador-html.zip` com o último commit, para a entrega.
