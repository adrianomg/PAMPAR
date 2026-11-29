# Plano de ação para o PAMPAR 2.0

## Visão

O PAMPAR 2.0 será uma suíte de benchmarks paralelos **reprodutível, fácil de
usar e extensível**. Seu valor central é oferecer, para cada aplicação, uma
implementação sequencial clara ao lado de implementações paralelas equivalentes.
Assim, pesquisadores podem adotar o benchmark para perguntas experimentais
independentes — e não apenas para tentar reproduzir os números do artigo
original.

Os resultados publicados no artigo permanecem um registro histórico das
plataformas, compiladores, entradas e metodologia da época. A versão 2.0 deve
registrar completamente seu próprio ambiente experimental, em vez de prometer
comparação numérica direta entre máquinas diferentes.

## Princípios que guiam as decisões

1. **A versão sequencial é parte essencial de cada benchmark.** Ela serve como
   especificação executável, oráculo de corretude e baseline de desempenho;
   não é um artefato secundário.
2. **Acesso direto é requisito de produto.** Deve ser possível descobrir,
   compilar e executar uma aplicação sem navegar por scripts interativos ou
   conhecer a estrutura interna do repositório.
3. **Corretude antes de desempenho.** Nenhuma otimização ou nova interface
   paralela entra sem comparação verificável contra a implementação sequencial
   para entradas pequenas.
4. **Reprodutibilidade acima de números absolutos.** Cada execução registra
   versão do PAMPAR, compilador, flags, implementação MPI, hardware, sistema,
   afinidade e parâmetros usados.
5. **Evolução incremental.** Interfaces e aplicações novas entram uma por vez,
   com regras de contribuição e validação comuns.

## Estado inicial conhecido

- 13 aplicações, entre microbenchmarks, kernels e pseudoaplicações.
- Implementações sequenciais, Pthreads, OpenMP, MPI-1 e MPI-2 (spawn dinâmico)
  em C/C++.
- Processo de compilação e execução centrado em Makefiles e `run.sh`
  interativo.
- Documentação referencia Ubuntu 18.04 e Intel ICC 18.
- GL/MPI e SH foram apontados no README como ainda necessitando polimento.

## Fase 0 — estabelecer uma linha de base (1–2 semanas)

Objetivo: entender o comportamento atual sem alterar a semântica dos
benchmarks.

- Definir como matriz mínima inicial: GCC atual e Open MPI em Linux x86-64.
  Clang e MPICH são verificações de portabilidade futuras, não requisitos para
  o lançamento inicial.
- Compilar cada aplicação e cada implementação, registrando erros, warnings e
  dependências implícitas.
- Executar um conjunto de entradas pequenas e registrar quais variantes
  terminam, falham ou produzem resultados incompatíveis.
- Catalogar problemas em issues por aplicação/interface, com severidade:
  bloqueia compilação, bloqueia corretude, afeta medição ou documentação.
- Preservar uma tag de referência do PAMPAR original antes das mudanças.

**Entrega:** relatório de compatibilidade e inventário de bugs, sem prometer
que resultados atuais reproduzam os valores do artigo.

## Fase 1 — tornar o PAMPAR confiável e acessível (2–6 semanas)

Objetivo: atualizar o núcleo sem ampliar o escopo científico.

- Definir uma convenção de diretórios e nomes uniforme por aplicação:
  fontes, entradas, executáveis e documentação local.
- Substituir gradualmente fluxos interativos por comandos diretos e
  documentados, por exemplo:

  ```bash
  make APP=PI IMPL=openmp
  ./build/PI/openmp --threads 4 --input 4000
  mpirun -np 4 ./build/PI/mpi-static --input 4000
  ```

- Manter comandos simples também para quem preferir executar binários sem uma
  ferramenta nova.
- Modernizar o build com metas específicas, compiladores configuráveis e flags
  separadas para otimização, depuração e sanitizers.
- Remover pressupostos inseguros do `run.sh`; se ele permanecer, que seja uma
  camada opcional sobre os comandos diretos.
- Corrigir erros de compilação, comportamento indefinido e problemas óbvios de
  alocação/índices, acompanhados de um teste que os cubra.
- Escrever um guia de instalação enxuto e uma página por aplicação contendo:
  algoritmo, complexidade, parâmetros, formato de saída, limitações e exemplos
  sequencial/paralelo.

**Critério de aceite:** um usuário consegue clonar, instalar dependências,
compilar uma aplicação e executar suas versões sequencial e OpenMP/MPI seguindo
apenas o README.

## Fase 2 — corretude e metodologia experimental (em paralelo à Fase 1)

Objetivo: fazer da implementação sequencial uma garantia prática, não somente
uma disponibilidade no código.

- Para cada aplicação, definir entradas pequenas de teste e o resultado ou
  invariante esperado.
- Criar testes que comparem as saídas paralelas com a sequencial, respeitando
  tolerâncias numéricas explicitamente declaradas quando necessário.
- Separar claramente modos `test`, `small`, `medium` e `large`; entradas de
  teste devem terminar rapidamente em CI.
- Padronizar a saída de tempo: relógio usado, região medida, unidade e número
  de repetições.
- Oferecer um runner não interativo que aceite aplicação, implementação,
  tamanho, quantidade de workers, aquecimento e repetições.
- Exportar resultados em CSV ou JSON, com metadados completos do experimento.
- Documentar o que é comparável dentro de uma execução e o que não deve ser
  comparado entre plataformas, compiladores ou versões.

**Critério de aceite:** a integração contínua valida as saídas de todas as
variantes suportadas em entradas pequenas; execuções experimentais geram dados
que terceiros conseguem interpretar.

## Fase 3 — lançamento do PAMPAR 2.0 (1–2 semanas)

Objetivo: publicar uma versão acadêmica estável e citável.

- Criar `CHANGELOG`, política de versionamento e guia de contribuição.
- Preparar um arquivo de citação para a suíte e preservar a referência ao
  artigo original de 2020.
- Publicar releases com binários não obrigatórios, código-fonte, notas de
  migração e um arquivo de manifesto das aplicações/interfaces.
- Adicionar integração contínua para compilação e testes, inicialmente no
  ambiente mínimo suportado.
- Criar um experimento de exemplo completo, desde o comando até gráficos ou
  tabelas derivados do CSV/JSON.
- Descrever as diferenças entre PAMPAR original e 2.0, evitando afirmar
  equivalência de resultados históricos.

## Fase 4 — expansão deliberada (após estabilização)

Objetivo: incorporar novos modelos de paralelismo sem perder a coerência da
suíte.

Para cada candidata (por exemplo, OpenMP moderno, C++ threads, oneTBB, SYCL,
CUDA/HIP ou OpenACC), avaliar:

- Que questão experimental ela permite responder que as interfaces atuais não
  respondem?
- Em quais aplicações ela tem ajuste natural?
- Há baseline sequencial e teste de corretude já estabelecidos?
- A dependência é sustentável para usuários e CI?
- A nova implementação usa o mesmo problema, entrada e convenção de saída?

Começar com poucas combinações representativas, em vez de exigir que toda nova
interface cubra as 13 aplicações no primeiro release.

## Priorização sugerida

| Prioridade | Trabalho | Por quê |
| --- | --- | --- |
| P0 | Build atual + inventário de falhas | Sem isso, não há base para usuários nem contribuidores. |
| P0 | Testes sequencial versus paralelo | Protege o principal diferencial científico da suíte. |
| P1 | CLI/runner e resultados estruturados | Transforma uso manual em experimento reproduzível. |
| P1 | README e documentação por aplicação | Reduz drasticamente a barreira de adoção. |
| P1 | CI e release 2.0 | Evita nova estagnação após a modernização. |
| P2 | Interfaces, aceleradores e novas aplicações | Amplia alcance após estabilizar o núcleo. |

## Próxima ação concreta

Fazer uma auditoria de leitura/execução do repositório atual: compilar com um
toolchain contemporâneo, executar somente entradas de teste e produzir uma
tabela por aplicação e interface com estado, warnings, falhas e suspeitas de
corretude. Esse diagnóstico define um backlog realista para a Fase 1.
