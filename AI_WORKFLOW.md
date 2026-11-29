# Fluxo de trabalho assistido por IA

Este documento define como transformar o `ROADMAP.md` em trabalho rastreável.
O objetivo é permitir que agentes de IA executem a maior parte do ciclo de
manutenção, mantendo evidências técnicas e decisões científicas auditáveis.

## Fonte de verdade

- **GitHub Issues**: unidade de trabalho e estado corrente.
- **GitHub Project**: visão do fluxo e das prioridades.
- **Pull request**: proposta de mudança, discussão e revisão.
- **Código, testes e logs de CI**: prova de que uma tarefa foi concluída.
- **ROADMAP.md**: direção de longo prazo; não é uma lista operacional.

Não mantenha uma segunda checklist manual de tarefas no repositório. A issue
fechada somente significa "concluída" quando o PR correspondente foi integrado
e suas evidências de validação foram registradas.

## Quadro de tarefas

Criar um GitHub Project com estas colunas:

| Estado | Significado |
| --- | --- |
| Backlog | Ideia registrada, ainda sem escopo aprovado. |
| Pronta para IA | Escopo, critérios de aceite e comandos de validação definidos. |
| Em execução | Um agente está investigando, implementando ou testando. |
| Precisa de decisão | Há uma escolha científica, de compatibilidade ou de escopo a ser feita pelo mantenedor. |
| Em revisão | Há um PR e evidências; falta revisão independente. |
| Concluída | PR integrado, CI aprovado e issue fechada. |
| Bloqueada | Depende de ambiente, ferramenta ou decisão externa identificada. |

Use também os campos `Fase` (0 a 4), `Tipo`, `Prioridade`, `Aplicação`,
`Interface`, `Modelo` e `Esforço`. Os rótulos mínimos são:

`bug`, `build`, `correctness`, `test`, `documentation`, `runner`, `ci`,
`methodology`, `enhancement`, `good first task`, `needs-decision`.

## Formato obrigatório de uma issue

```md
## Objetivo
<resultado observável; uma única mudança coerente>

## Escopo
- Inclui: ...
- Não inclui: ...

## Contexto científico
<como a implementação sequencial, a entrada ou a medição devem ser preservadas>

## Critérios de aceite
- [ ] ...
- [ ] ...

## Verificação exigida
<comandos, entradas pequenas e saída/invariante esperada>

## Modelo sugerido
<leve ou principal; esforço baixo/médio/alto>

## Riscos e decisões abertas
<não inventar respostas; promover para “Precisa de decisão”>
```

Uma issue deve cobrir apenas uma aplicação/interface ou uma mudança transversal
pequena. Por exemplo, "validar PI sequencial versus OpenMP" é boa; "modernizar
toda a suíte" deve ser um épico dividido em issues menores.

## Roteamento de tarefas para modelos

Os nomes disponíveis variam com o plano e a interface. Use as funções abaixo:

| Tipo de tarefa | Modelo | Esforço | Exemplo no PAMPAR |
| --- | --- | --- | --- |
| Leitura, inventário, formatação, documentação factual, alteração mecânica pequena | Modelo leve | Baixo | Listar warnings de `Apps/PI`; padronizar títulos do README. |
| Um teste unitário/integração já bem especificado; correção local com reprodução conhecida | Modelo leve | Médio | Criar teste de entrada pequena para PI; corrigir flag ausente no Makefile de uma aplicação. |
| Auditoria de compilação, investigação de bug, correção que atravessa C/Makefile/script | Modelo principal | Médio | Fazer PI compilar em GCC/Clang atuais e documentar as mudanças. |
| Corretude paralela, memória, MPI, medições, desenho de CLI/runner e refactors | Modelo principal | Alto | Comparar resultados MPI/OpenMP com o sequencial e implementar o runner não interativo. |
| Decisão metodológica ou expansão grande e aberta | Modelo principal | Alto, primeiro em modo de análise | Escolher a primeira interface nova e seu conjunto piloto de aplicações. |

Na interface atual, se os nomes **Luna** e **Terra** aparecerem, trate Luna
como o modelo leve e Terra como o principal. Se houver um modelo ainda mais
capaz disponível, reserve-o para decisões de arquitetura e investigação
realmente ambígua; não o desperdice em alterações mecânicas.

## Ciclo por issue

1. **Preparar:** criar a issue completa e movê-la para “Pronta para IA”.
2. **Investigar:** pedir à IA uma auditoria de leitura, com arquivos afetados,
   hipótese, riscos e plano. Para tarefas pequenas e já bem definidas, esta
   etapa pode ser combinada com a implementação.
3. **Implementar:** um agente trabalha em uma branch e altera somente o escopo
   da issue. Ele deve executar os comandos de verificação e relatar resultados
   e limitações reais.
4. **Revisar independentemente:** outro agente revisa o diff com foco em
   corretude, regressões, equivalência com a versão sequencial e documentação.
   O agente implementador não aprova a própria mudança.
5. **Integrar:** após CI e revisão, integrar o PR, fechar a issue e registrar
   qualquer limitação ou seguimento em novas issues.

## Papéis mínimos

| Papel | Responsabilidade |
| --- | --- |
| Mantenedor humano | Define propósito científico, aprova decisões abertas e publica releases. |
| IA implementadora | Investiga, altera, testa e documenta uma issue delimitada. |
| IA revisora | Examina diff e evidências sem implementar a mesma solução. |
| CI | Executa verificações repetíveis; é a evidência automática, não um substituto para revisão. |

O mantenedor não precisa programar no dia a dia, mas não deve delegar decisões
como alterar a definição de um benchmark, aceitar tolerância numérica ou mudar
a metodologia de timing sem aprovação explícita.

## Prompts reutilizáveis

### Investigação

```text
Trabalhe na issue #<número> do PAMPAR. Não altere arquivos ainda.
Leia ROADMAP.md, AI_WORKFLOW.md e AGENTS.md. Investigue o objetivo e retorne:
arquivos relevantes, como reproduzir, hipótese de causa, riscos para a versão
sequencial, plano mínimo, comandos de validação e decisões que precisam de mim.
```

### Implementação

```text
Implemente somente a issue #<número> do PAMPAR. Leia ROADMAP.md,
AI_WORKFLOW.md e AGENTS.md. Preserve a semântica da implementação sequencial.
Adicione/atualize testes de entrada pequena quando aplicável. Execute a
verificação definida na issue. Ao terminar, informe arquivos alterados,
comandos executados, resultados, limitações e sugestões de issues posteriores.
Não faça commit, push ou release sem pedido explícito.
```

### Revisão independente

```text
Revise o PR da issue #<número> do PAMPAR. Não altere arquivos. Verifique
corretude, regressões, segurança de memória, build portátil, equivalência com a
versão sequencial, metodologia de medição e documentação. Liste somente
achados acionáveis, classificados por severidade, com arquivo/linha e motivo.
Se não houver achados, diga isso e informe quais verificações ainda faltam.
```

## Primeiro backlog recomendado

1. F0-01: auditoria de compilação contemporânea de toda a suíte.
2. F0-02: matriz de execução de entradas de teste por aplicação/interface.
3. F0-03: definir invariantes e tolerâncias de corretude por aplicação.
4. F1-01: modernizar o build para metas específicas e compiladores configuráveis.
5. F1-02: substituir o fluxo interativo por execução direta para uma aplicação
   piloto (PI ou DP).
6. F2-01: criar a infraestrutura de testes sequencial versus paralelo para a
   mesma aplicação piloto.

Execute F0-01 primeiro; as demais issues devem aproveitar suas evidências.
