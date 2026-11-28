#ifndef TAC_H
#define TAC_H

#include <string>
#include <vector>
#include "ast.h"
#include "symtab.h"

class GeradorTAC {
private:
    std::vector<std::string> instrucoes;
    int contTemp;
    int contRotulo;
    const TabelaSimbolos* tabela;

    std::string novoTemp();
    std::string novoRotulo();
    void emitir(const std::string& linha);

    void gerarPrograma(const NoAST* no);
    void gerarFuncao(const NoAST* no);
    void gerarBloco(const NoAST* no);
    void gerarComando(const NoAST* no);
    std::string gerarExpr(const NoAST* no);

public:
    GeradorTAC();

    // Lineariza a AST em codigo de tres enderecos (TAC) sem otimizacoes.
    void gerar(const NoAST* raiz, const TabelaSimbolos* tab = NULL);

    // Imprime o codigo intermediario gerado no terminal.
    void imprimir() const;

    const std::vector<std::string>& listar() const;
};

#endif // TAC_H
