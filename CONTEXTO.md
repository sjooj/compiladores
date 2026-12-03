# Contexto do Projeto — Compilador C−

> **Para agentes de IA:** Leia este arquivo antes de mexer no código. Atualize-o junto com `DEVLOG.md` a cada etapa concluída. **Use apenas caminhos relativos.**

---

## 1. Resumo do Projeto
Compilador didático para a linguagem **C−** (Apêndice A do livro de Kenneth C. Louden), implementado em **C++** com **Flex** e **Bison**.

- **Ambiente:** Windows, `g++ 4.7.2`, `flex 2.5.4`, `bison 2.4.1`, `mingw32-make`.
  - *Nota de build no Windows:* quando o Bison está em pasta com espaço no caminho (ex.: `Flex Windows`), definir `BISON_PKGDATADIR` para o caminho curto (8.3) da pasta `share/bison` antes de rodar `mingw32-make`.
- **Divisão da dupla:**
  - **Pessoa A:** Front-End (`scanner.l`, `parser.y`, `ast.cpp`, `README.md`).
  - **Pessoa B:** Back-End/Semântica (`symtab.h/.cpp`, `semantic.h/.cpp`, `tac.h/.cpp`, `exemplos/`).
  - **Integração (A + B):** `ast.h`, `Makefile`, `main.cpp`, testes ponta a ponta e entregáveis finais.

---

## 2. Estrutura Atual de Diretórios (relativa à raiz do projeto)

```text
compiladores/
├── AGENTS.md           # Diretrizes universais para agentes de IA
├── CLAUDE.md           # Ponteiro para AGENTS.md e CONTEXTO.md
├── GEMINI.md           # Ponteiro para AGENTS.md e CONTEXTO.md
├── CONTEXTO.md         # Este arquivo (mapa vivo do projeto)
├── DEVLOG.md           # Log cronológico de desenvolvimento
├── .gitignore          # Ignora binários (.exe), arquivos gerados por Flex/Bison e ast.dot
├── Makefile            # Build com mingw32-make (alvos: all, test_symtab, test_backend, clean)
├── scanner.l           # Analisador lexico (Flex) + lista de tokens
├── parser.y            # Gramatica C- (Bison), construcao da AST e recuperacao de erros
├── ast.h               # Contrato compartilhado da AST (NoAST, TipoNo, TipoDado)
├── ast.cpp             # Criação, liberação e impressão da AST (texto + .dot)
├── scanner.l           # Analisador léxico em Flex (tokens, comentários, erro léxico)
├── parser.y            # Analisador sintático em Bison (gramática C-, AST, recuperação de erro)
├── symtab.h            # Interface da Tabela de Símbolos
├── symtab.cpp          # Implementação da Tabela de Símbolos
├── semantic.h          # Interface do Analisador Semântico
├── semantic.cpp        # Implementação do Analisador Semântico
├── tac.h               # Interface do Gerador de Código Intermediário (3 endereços)
├── tac.cpp             # Implementação do Gerador de TAC (padrão do material de apoio)
├── main.cpp            # Executável integrado (Léxico -> Sintático -> Semântico -> TAC)
├── test_symtab.cpp     # Teste unitário isolado da Tabela de Símbolos
├── test_backend.cpp    # Teste integrado isolado da Trilha B (SymTab + Semântico + TAC)
├── RELATORIO.md        # Relatório técnico em Markdown com documentação, testes e apêndice de código
├── RELATORIO.tex       # Relatório técnico em LaTeX (pronto para Overleaf/pdflatex)
├── exemplos/
│   ├── valido.cm       # Exemplo C- válido (função, if/else, input/output)
│   ├── gcd.cm          # Exemplo clássico do Louden (MDC recursivo)
│   ├── sort.cm         # Exemplo clássico do Louden (Selection Sort com vetores e escopo aninhado)
│   ├── erro_lex.cm     # Exemplo com erro léxico
│   ├── erro_sin.cm     # Exemplo com erro sintático (com recuperação)
│   └── erro_sem.cm     # Exemplo com erros semânticos
└── saidas/             # Saídas salvas dos exemplos (tokens, tabela, AST texto/.dot e TAC)
    ├── valido_saida.txt / valido_ast.dot
    ├── gcd_saida.txt    / gcd_ast.dot
    ├── sort_saida.txt   / sort_ast.dot
    ├── erro_lex_saida.txt
    ├── erro_sin_saida.txt / erro_sin_ast.dot
    └── erro_sem_saida.txt / erro_sem_ast.dot
```

---

## 3. Estado das Tasks

### Passo 0 (Setup & Contratos)
- [x] `0.1` Estrutura inicial, `Makefile` e diretrizes (`AGENTS.md`, `CLAUDE.md`, `GEMINI.md`, `CONTEXTO.md`, `DEVLOG.md`)
- [x] `0.2` Contrato `ast.h` definido
- [x] `0.3` Arquivos de exemplo em `exemplos/`

### Trilha A (Pessoa A — Front-End)
- [x] `A1–A2` `scanner.l` (tokens, comentários `/* ... */`, linha, erro léxico com parada imediata)
- [x] `A3` `ast.cpp` (construtores e liberação)
- [x] `A4–A5` `parser.y` (gramática C− completa, construção da AST, `%error-verbose` + recuperação com `error ';' / '}'`)
- [x] `A6` Impressão da AST (texto indentado + `ast.dot` para Graphviz)

### Trilha B (Pessoa B — Semântica & TAC)
- [x] `B1` `symtab.h` / `symtab.cpp` (Tabela de Símbolos com `input`/`output` pré-registrados e escopos aninhados)
- [x] `B2` `semantic.h` / `semantic.cpp` (escopos, duplicatas, variáveis/funções não declaradas)
- [x] `B3` `semantic.cpp` (checagem de tipos, `main()`, `input()`, `output()`, vetores e `return`)
- [x] `B4` `tac.h` / `tac.cpp` (expressões, atribuições, vetores com deslocamento `* 4`)
- [x] `B5` `tac.cpp` (`if`/`else`, `while`, funções, chamadas encadeadas, `input`/`output`)

### Integração e Entregáveis
- [x] `I1` `main.cpp` implementado integrando todas as fases e imprimindo Tabela de Símbolos, AST (texto + `.dot`) e TAC
- [x] `I2` Compilação completa (`compilador.exe`) com 0 warnings e validação ponta a ponta em todos os 6 arquivos de `exemplos/`
- [ ] `E1` `README.md` com instruções de compilação e execução
- [x] `E2` Salvar saídas geradas dos exemplos (Tabela de Símbolos, AST texto/`.dot` e TAC)
- [x] `E3` Relatório técnico com documentação do código e divisão explícita da participação de cada membro
- [ ] `E4` Revisão cruzada entre Pessoa A e Pessoa B para a apresentação individual

---

## 4. Contratos e Convenções Técnicas

- **AST (`ast.h`, `ast.cpp`):** estrutura única `NoAST` com `tipoNo`, `tipoDado`, `lexema`, `valorInt`, `ehVetor`, `linha` e `std::vector<NoAST*> filhos`. Alinhada ao material `AAS` do professor (sem nós redundantes).
- **Scanner (`scanner.l`):** registra tokens com linha, trata comentários multilinha e interrompe imediatamente em erro léxico (`ERRO LEXICO: "lexema" - LINHA: X`).
- **Parser (`parser.y`):** gramática C− do Apêndice A do Louden, resolve *dangling-else*, formata `yyerror` com `%error-verbose` (`ERRO SINTATICO: token inesperado "X", esperado "Y" - LINHA: Z`) e faz recuperação de erro.
- **Tabela de Símbolos (`symtab.h/.cpp`):** escopos hierárquicos com `/` (`"global"`, `"main"`, `"sort/b1"`), `input`/`output` pré-registrados, impressão completa ao final.
- **Analisador Semântico (`semantic.h/.cpp`):** percorre `NoAST*` validando escopos, duplicatas, variáveis `void`, tipos, vetores, `return`, `input`/`output` e `main()`, emitindo `ERRO SEMANTICO: identificador "id" - LINHA: X`.
- **Código Intermediário — TAC (`tac.h/.cpp`, Seção 2 do material `GCI`):** temporários `t1, t2...`, rótulos `_L1:, _L2:`, funções `L_<nome>:`, `ifFalse ... goto`, acesso a vetores com `i * 4`, `param`, `call f, n` e `output t`.
- **Pipeline (`main.cpp`):** uso `./compilador.exe <arquivo.cm> [saida_ast.dot]`. Imprime tokens, Tabela de Símbolos, AST (texto + salva `.dot`) e, sem erros, imprime o TAC.
