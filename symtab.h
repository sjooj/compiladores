#ifndef SYMTAB_H
#define SYMTAB_H

#include <string>
#include <vector>
#include "ast.h"

enum CategoriaSimbolo {
    CAT_VAR,
    CAT_VETOR,
    CAT_FUNC
};

struct Simbolo {
    std::string nome;
    TipoDado tipo;
    CategoriaSimbolo categoria;
    std::string escopo;
    int linha;
    std::vector<TipoDado> params; // usado apenas para funcoes

    Simbolo()
        : tipo(TIPO_INDEFINIDO),
          categoria(CAT_VAR),
          escopo("global"),
          linha(0) {}
};

class TabelaSimbolos {
private:
    std::vector<Simbolo> simbolos;

public:
    TabelaSimbolos();

    // Verifica se ja existe identificador com esse nome exatamente nesse escopo
    bool existeNoEscopo(const std::string& nome, const std::string& escopo) const;

    // Insere simbolo; retorna false se ja existir no mesmo escopo (duplicata)
    bool inserir(const Simbolo& s);

    // Busca no escopo atual (subindo blocos aninhados separados por '/') e por fim no global
    const Simbolo* buscar(const std::string& nome, const std::string& escopoAtual) const;

    // Imprime a tabela completa em formato legivel
    void imprimir() const;

    // Acesso somente leitura aos simbolos registrados
    const std::vector<Simbolo>& listar() const;
};

std::string categoriaParaStr(CategoriaSimbolo c);

#endif // SYMTAB_H
