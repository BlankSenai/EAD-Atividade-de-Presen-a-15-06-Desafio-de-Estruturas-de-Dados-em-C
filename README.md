# Mini Sistema de Ranking de Jogadores

**Nome do aluno:** Gabriel Blank

**Data:** 15/06/2026

## Descrição do desafio

Sistema desenvolvido em linguagem C para controle de jogadores e suas
pontuações. Cada jogador possui `id`, `nome` e `pontos`, armazenados em um
vetor de `struct` com capacidade para até **20 jogadores**.

O programa apresenta um menu interativo (`switch`) com as seguintes opções:

```text
1 - Cadastrar jogador
2 - Listar jogadores
3 - Buscar jogador por ID
4 - Ordenar ranking por pontuação
5 - Exibir campeão
6 - Exibir média e jogadores acima da média
7 - Salvar em arquivo
0 - Sair
```

## Como compilar

Com o compilador GCC instalado, execute no terminal:

```bash
gcc main.c -o ranking
```

## Como executar

No Linux/macOS:

```bash
./ranking
```

No Windows:

```bash
ranking.exe
```
