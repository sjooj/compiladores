#include "symtab.h"
#include <iostream>
#include <cassert>

int main() {
    TabelaSimbolos tab;

    // 1. Verifica funcoes pre-definidas
    assert(tab.buscar("input", "main") != NULL);
    assert(tab.buscar("output", "main") != NULL);

    // 2. Insere funcao e variaveis
    Simbolo f;
    f.nome = "soma";
    f.tipo = TIPO_INT;
    f.categoria = CAT_FUNC;
    f.escopo = "global";
    f.linha = 2;
    f.params.push_back(TIPO_INT);
    f.params.push_back(TIPO_INT);
    assert(tab.inserir(f) == true);

    Simbolo x;
    x.nome = "x";
    x.tipo = TIPO_INT;
    x.categoria = CAT_VAR;
    x.escopo = "main";
    x.linha = 9;
    assert(tab.inserir(x) == true);

    // 3. Duplicata no mesmo escopo deve falhar
    assert(tab.inserir(x) == false);

    // 4. Mesmo nome em escopo interno diferente deve funcionar
    Simbolo xBloco = x;
    xBloco.escopo = "main/b1";
    xBloco.linha = 12;
    assert(tab.inserir(xBloco) == true);

    // 5. Busca em escopo aninhado encontra o mais interno e tambem enxerga o global
    const Simbolo* achou = tab.buscar("x", "main/b1");
    assert(achou != NULL && achou->linha == 12);
    assert(tab.buscar("soma", "main/b1") != NULL);
    assert(tab.buscar("naoExiste", "main/b1") == NULL);

    tab.imprimir();
    std::cout << "Todos os testes da Tabela de Simbolos passaram!\n";
    return 0;
}
