# F0-01 — Auditoria de compilação contemporânea

Data da auditoria: 29 de novembro de 2026.

## Escopo e limite da evidência

Esta auditoria verifica **compilação**, não corretude funcional, desempenho ou
comparabilidade com os resultados históricos do artigo. As versões sequenciais
não foram alteradas nem executadas nesta etapa.

## Ambiente observado

| Componente | Estado |
| --- | --- |
| Sistema | Ubuntu 22.04 em WSL |
| GCC | 11.4.0 |
| GNU Make | 4.3 |
| Clang | Não instalado; fora da matriz mínima inicial |
| MPI | Open MPI 4.1.2 (`mpicc` e `mpic++`) |

## Comandos executados

```bash
make build

for app_dir in Apps/*; do
  for target in sequential openmp pthread; do
    make -B -C "$app_dir" "$target" \
      CC=gcc CPP=g++ MACRO=-DELAPSEDTIME \
      CFLAGS='-O2 -lm -Wall -Wextra -Wpedantic'
  done
done

for app_dir in Apps/*; do
  for target in mpi1 pai filho; do
    make -B -C "$app_dir" "$target" \
      CC=gcc CPP=g++ MPICC=mpicc MPICPP=mpic++ MACRO=-DELAPSEDTIME \
      CFLAGS='-O2 -lm -Wall -Wextra -Wpedantic'
  done
done
```

O primeiro comando representa o fluxo de build raiz atual e concluiu com
sucesso após a instalação do Open MPI. Os demais isolam variantes para produzir
uma matriz detalhada e usam warnings adicionais; eles replicam explicitamente
as variáveis exportadas pelo Makefile raiz, incluindo `CPP=g++` para HA.

## Matriz de compilação

| Aplicação | Sequencial (GCC) | OpenMP (GCC) | Pthreads (GCC) | MPI-1 | MPI-2 dinâmico |
| --- | --- | --- | --- | --- | --- |
| DFT | Compila | Compila | Compila | Compila | Compila |
| DJ | Compila | Compila | Compila | Compila | Compila |
| DP | Compila | Compila | Compila | Compila | Compila |
| GL | Compila | Compila | Compila | Compila | Compila |
| GS | Compila | Compila | Compila | Compila | Compila |
| HA | Compila | Compila | Compila | Compila | Compila |
| JA | Compila | Compila | Compila | Compila | Compila |
| MM | Compila | Compila | Compila | Compila | Compila |
| NI | Compila | Compila | Compila | Compila | Compila |
| OE | Compila | Compila | Compila | Compila | Compila |
| PI | Compila | Compila | Compila | Compila | Compila |
| SH | Compila | Compila | Compila | Compila | Compila |
| TR | Compila | Compila | Compila | Compila | Compila |

## Achados priorizados

### P2 — build raiz interrompe diagnóstico

`make build` usa um loop com falha imediata: antes da instalação do Open MPI,
a primeira chamada a `mpicc` interrompia a varredura. Um build moderno deve
preservar um modo *fail fast*, mas também oferecer um relatório por
aplicação/implementação ou metas específicas.

### P1 — warnings de comportamento potencialmente incorreto

- `Apps/GL/pthread.c`: uma função não-void alcança o fim sem retornar valor.
- `Apps/SH/pthread.c`: uma função não-void alcança o fim sem retornar valor.
- `Apps/SH/openmp.c` e `Apps/SH/pthread.c`: `gettimeofday` é usado sem
  declaração visível, sinalizando include ausente.
- `Apps/DJ/filho.c`: o compilador detecta que `rank` pode ser usado sem ter
  sido inicializado.

Esses achados requerem issues separadas, com teste de corretude antes de uma
correção.

### P2 — portabilidade e higiene de warnings

- HA usa arrays de tamanho variável em C++, que não são ISO C++.
- DJ, GL e SH ignoram retornos de `fscanf`.
- Há variáveis e parâmetros não usados em diversas aplicações. Eles não
  bloqueiam o build, mas dificultam o uso de `-Werror` no futuro.

## Próximas ações

1. Criar issues pequenas para os quatro itens P1 identificados acima.
2. Registrar GCC + Open MPI em Linux x86-64 como a matriz mínima inicial do
   PAMPAR 2.0. Clang e MPICH permanecem como verificações de portabilidade
   futuras, fora do escopo bloqueador desta issue.

## Checkpoint para retomada

**Estado em 29 de novembro de 2026:** a Fase 0 de compilação está concluída.
O baseline suportado é **Ubuntu 22.04 em WSL, GCC 11.4, GNU Make 4.3 e Open
MPI 4.1.2**. Todas as 78 variantes compilaram; não foram feitas execuções de
benchmark nem alterações de código.

Ao retomar, não refaça a auditoria de compilação. Crie primeiro issues
pequenas para os quatro achados P1, começando por SH (include de
`gettimeofday` e retorno da função de thread). Depois, avance para a Fase 2
do roadmap: testes de entrada pequena que comparem cada implementação paralela
com a sequencial.
