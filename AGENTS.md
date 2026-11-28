# Diretrizes de Desenvolvimento para Agentes de IA

Este documento define as regras que **qualquer agente** (Gemini, Claude, Codex, Cursor, etc.) deve seguir ao atuar neste repositório.

---

## 1. Princípios Fundamentais

1. **Parcimônia (KISS / YAGNI):**
   - Este é um **trabalho acadêmico da disciplina de Compiladores**, não um produto comercial.
   - Priorize soluções simples, diretas e fáceis de entender/explicar.
   - **Não faça overengineering:** evite hierarquias complexas de classes, padrões de projeto rebuscados, otimizações desnecessárias ou frameworks de teste pesados.
   - O objetivo é um compilador C− **minimamente funcional**, limpo e fiel aos requisitos do enunciado.

2. **Não reinventar a roda:**
   - Use livremente a biblioteca padrão do C++ (`std::string`, `std::vector`, `std::map`, `<iostream>`, `<fstream>`, `<sstream>`, `<cstdlib>`).
   - Use **Flex** para análise léxica e **Bison** para análise sintática.

3. **Compatibilidade com o ambiente local:**
   - Toolchain instalada: `g++ 4.7.2`, `flex 2.5.4`, `bison 2.4.1`, `mingw32-make` (Windows).
   - Escreva C++ compatível com **C++98 / C++11 básico** (evite recursos de C++14/17/20).
   - No Flex 2.5.4, prefira contar linhas manualmente (`extern int linha;` incrementado em `\n`).
   - No Bison 2.4.1, use `%error-verbose` (e não `%define parse.error verbose`).

4. **Fidelidade aos requisitos do enunciado:**
   - **Erro Léxico** (interrompe compilação): `ERRO LEXICO: "lexema" - LINHA: X`
   - **Erro Sintático** (tenta recuperar): `ERRO SINTATICO: token inesperado "token", esperado "token" - LINHA: X`
   - **Erro Semântico**: `ERRO SEMANTICO: identificador "id" - LINHA: X`
   - **Saídas obrigatórias ao final da compilação:**
     1. Tabela de Símbolos completa;
     2. AST em formato textual **e** arquivo `.dot` (Graphviz);
     3. Código Intermediário em 3 endereços (sem otimizações).

5. **Código explicável (avaliação individual):**
   - Na apresentação, ambos os integrantes respondem sobre **todo** o compilador.
   - Mantenha funções curtas, nomes claros em português (ou inglês consistente) e comentários objetivos nos trechos menos óbvios.

6. **Respeito à divisão de papéis (Pessoa A vs Pessoa B):**
   - **Pessoa A:** `scanner.l`, `parser.y`, `ast.cpp`, `main.cpp`, `README.md`.
   - **Pessoa B:** `symtab.h/.cpp`, `semantic.h/.cpp`, `tac.h/.cpp`, `exemplos/`.
   - **Contrato compartilhado:** `ast.h` e `Makefile`. Não quebre assinaturas de `ast.h` sem documentar claramente a mudança em `CONTEXTO.md` e `DEVLOG.md`.

---

## 2. Protocolo Obrigatório de Contexto e Log

### Antes de iniciar qualquer tarefa
- **Leia `CONTEXTO.md` primeiro** (e, se precisar de histórico recente, as últimas entradas de `DEVLOG.md`).
- Evite reler todo o repositório desnecessariamente — use `CONTEXTO.md` como mapa.

### Ao concluir qualquer etapa (ou antes de cada commit)
1. **Atualize `DEVLOG.md`** adicionando uma entrada curta com:
   - Data;
   - Papel/Autor (Pessoa A ou Pessoa B);
   - O que foi feito/alterado;
   - Arquivos criados ou modificados (caminhos relativos);
   - Como foi compilado/testado.
2. **Atualize `CONTEXTO.md`** mantendo sempre atualizados:
   - Estado atual das tasks (pronto / em andamento / pendente);
   - Estrutura de diretórios do projeto (**sempre caminhos relativos**, nunca caminhos absolutos);
   - Contratos compartilhados e decisões técnicas relevantes.

---

## 3. Regras de Higiene
- **Nunca** coloque caminhos absolutos de máquina (como `C:\Users\...`) em `CONTEXTO.md`, `DEVLOG.md`, `Makefile` ou código-fonte.
- Sempre teste a compilação com `mingw32-make` (ou `g++`) antes de considerar uma tarefa concluída.
- **Mensagens de commit:** escreva mensagens curtas e diretas em português, **sem** prefixos de Conventional Commits (`feat:`, `chore:`, `fix:`, etc.) — apenas a mensagem principal (ex.: `implementa analisador semantico`).
