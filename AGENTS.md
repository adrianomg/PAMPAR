# PAMPAR: instruções para agentes

Leia `ROADMAP.md` e `AI_WORKFLOW.md` antes de iniciar uma tarefa.

O PAMPAR é uma suíte de benchmarks paralelos. As implementações sequenciais são
artefatos científicos essenciais: preserve suas semânticas e use-as como
referência de corretude para variantes paralelas.

## Regras de trabalho

- Trabalhe somente no escopo da issue ou solicitação atual; não faça refactors
  oportunistas.
- Comece por inspeção e reprodução. Relate fatos observados, não presuma que
  resultados históricos serão reproduzíveis em ferramentas atuais.
- Para alterações de código, build ou execução, execute a verificação adequada
  e reporte comandos, resultado e limitações.
- Quando uma saída paralela for comparável à sequencial, adicione ou atualize
  uma verificação de corretude com entrada pequena e tolerância explícita.
- Preserve acesso direto: compile e execute aplicações por comandos simples e
  documentados; não introduza dependência desnecessária em menus interativos.
- Starting with the next change, write all new repository artifacts in English,
  including documentation, issue and pull-request titles/bodies, commit
  messages, source comments, and user-facing command output. Do not translate
  existing Portuguese material unless a task explicitly asks for it.
- Não altere a definição do problema, conjuntos de entrada, região temporizada
  ou tolerância numérica sem registrar a decisão e pedir aprovação quando ela
  não estiver definida.
- Não faça commit, push, release, nem modifique serviços externos sem pedido
  explícito.

Ao finalizar, liste arquivos alterados, testes/comandos executados, resultados,
limitações e próximos passos sugeridos.
