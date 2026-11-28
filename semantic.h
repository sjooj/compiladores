#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <string>
#include "ast.h"
#include "symtab.h"

class AnalisadorSemantico {
private:
    TabelaSimbolos* tabela;
    int totalErros;
    int contadorBlocos;
    TipoDado tipoRetornoFuncAtual;
    std::string nomeFuncAtual;

    void reportarErro(const std::string& id, int linha);
    void analisarPrograma(const NoAST* no);
    void analisarDeclVar(const NoAST* no, const std::string& escopo);
    void analisarDeclFunc(const NoAST* no);
    void analisarBloco(const NoAST* no, const std::string& escopo, bool criarNovoEscopo);
    void analisarComando(const NoAST* no, const std::string& escopo);
    TipoDado analisarExpr(const NoAST* no, const std::string& escopo);

public:
    AnalisadorSemantico();

    // Percorre a AST, popula a Tabela de Simbolos e verifica regras semanticas.
    // Retorna true se nao houver erros semanticos.
    bool analisar(const NoAST* raiz, TabelaSimbolos& tab);

    int getTotalErros() const;
};

#endif // SEMANTIC_H
