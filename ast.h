#ifndef AST_H
#define AST_H

#include <string>
#include <vector>

enum TipoDado {
    TIPO_INT,
    TIPO_VOID,
    TIPO_INDEFINIDO
};

enum TipoNo {
    NO_PROGRAMA,   // filhos: declaracoes (NO_DECL_VAR ou NO_DECL_FUNC)
    NO_DECL_VAR,   // lexema = nome, tipoDado, ehVetor, valorInt = tamanho (se vetor)
    NO_DECL_FUNC,  // lexema = nome, tipoDado = retorno, filhos: [NO_PARAM..., NO_BLOCO]
    NO_PARAM,      // lexema = nome, tipoDado, ehVetor
    NO_BLOCO,      // filhos: declaracoes locais e comandos
    NO_IF,         // filhos: [condicao, bloco_then] ou [condicao, bloco_then, bloco_else]
    NO_WHILE,      // filhos: [condicao, corpo]
    NO_RETURN,     // filhos: [] ou [expressao]
    NO_ATRIB,      // filhos: [NO_VAR, expressao]
    NO_OP_BIN,     // lexema = "+", "-", "*", "/", "<", "<=", ">", ">=", "==", "!=", filhos: [esq, dir]
    NO_VAR,        // lexema = nome, filhos: [] (escalar) ou [indice] (vetor)
    NO_CHAMADA,    // lexema = nome da funcao, filhos: [arg1, arg2, ...]
    NO_NUM         // lexema = texto do numero, valorInt = valor numerico
};

struct NoAST {
    TipoNo tipoNo;
    TipoDado tipoDado;
    std::string lexema;
    int valorInt;
    bool ehVetor;
    int linha;
    std::vector<NoAST*> filhos;

    NoAST()
        : tipoNo(NO_PROGRAMA),
          tipoDado(TIPO_INDEFINIDO),
          valorInt(0),
          ehVetor(false),
          linha(0) {}
};

// Funcoes a serem implementadas em ast.cpp (Pessoa A)
NoAST* criarNo(TipoNo tipo, const std::string& lexema, int linha, TipoDado tipoDado = TIPO_INDEFINIDO);
void adicionarFilho(NoAST* pai, NoAST* filho);
void liberarAST(NoAST* raiz);
void imprimirASTTexto(const NoAST* raiz, int nivel = 0);
void gerarASTDot(const NoAST* raiz, const std::string& caminhoArquivo);
std::string tipoDadoParaStr(TipoDado t);
std::string tipoNoParaStr(TipoNo t);

#endif // AST_H
