%{
/* parser.y - Analisador sintatico da linguagem C- e construcao da AST (Pessoa A)
 * Gramatica do Apendice A do livro de Kenneth C. Louden. */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <iostream>
#include "ast.h"

int yylex();
void yyerror(const char* msg);

extern char* yytext;
extern int linha;

NoAST* raizAST = NULL;          /* raiz da AST construida pelo parser */
int totalErrosSintaticos = 0;

/* Converte o comando vazio ';' (NULL) em bloco vazio onde um no e obrigatorio (if/while) */
static NoAST* comandoOuBlocoVazio(NoAST* cmd, int linhaCmd) {
    if (cmd) return cmd;
    return criarNo(NO_BLOCO, "bloco", linhaCmd);
}

/* Cria no de operacao binaria com os dois operandos */
static NoAST* criarOpBin(const char* op, NoAST* esq, NoAST* dir) {
    NoAST* no = criarNo(NO_OP_BIN, op, esq ? esq->linha : linha);
    adicionarFilho(no, esq);
    adicionarFilho(no, dir);
    return no;
}
%}

%code requires {
#include "ast.h"
/* Informacao carregada pelos tokens ID e NUM */
struct InfoToken {
    char* lexema;
    int linha;
};
}

%union {
    NoAST* no;
    InfoToken tok;
    int linha;
    TipoDado tipo;
    const char* op;
}

%error-verbose

/* Tokens com alias: os nomes entre aspas aparecem nas mensagens de erro */
%token <tok>   ID "identificador"
%token <tok>   NUM "numero"
%token <linha> ELSE "else" IF "if" INT "int" RETURN "return" VOID "void" WHILE "while"
%token <linha> MAIS "+" MENOS "-" VEZES "*" DIVIDIDO "/"
%token <linha> MENOR "<" MENORIGUAL "<=" MAIOR ">" MAIORIGUAL ">=" IGUAL "==" DIFERENTE "!="
%token <linha> ATRIB "=" PVIRG ";" VIRG "," APAR "(" FPAR ")" ACOL "[" FCOL "]" ACHAVE "{" FCHAVE "}"

%type <no>   programa lista_decl declaracao decl_var decl_func params lista_params param
%type <no>   bloco decl_locais lista_cmd comando cmd_expr cmd_selecao cmd_iteracao cmd_retorno
%type <no>   expressao var expr_simples expr_aditiva termo fator chamada args lista_args
%type <tipo> tipo
%type <op>   relop addop mulop

/* Resolve o "else pendurado": else associa ao if mais proximo */
%nonassoc MENOS_QUE_ELSE
%nonassoc ELSE

%start programa

%%

programa
    : lista_decl                        { raizAST = $1; $$ = $1; }
    ;

lista_decl
    : lista_decl declaracao             { $$ = $1; adicionarFilho($$, $2); }
    | declaracao                        { $$ = criarNo(NO_PROGRAMA, "programa", 1); adicionarFilho($$, $1); }
    ;

declaracao
    : decl_var                          { $$ = $1; }
    | decl_func                         { $$ = $1; }
    | error PVIRG                       { yyerrok; $$ = NULL; }
    | error FCHAVE                      { yyerrok; $$ = NULL; }
    ;

decl_var
    : tipo ID PVIRG {
          $$ = criarNo(NO_DECL_VAR, $2.lexema, $2.linha, $1);
          free($2.lexema);
      }
    | tipo ID ACOL NUM FCOL PVIRG {
          $$ = criarNo(NO_DECL_VAR, $2.lexema, $2.linha, $1);
          $$->ehVetor = true;
          $$->valorInt = atoi($4.lexema);
          free($2.lexema);
          free($4.lexema);
      }
    | tipo error PVIRG                  { yyerrok; $$ = NULL; /* recuperacao: descarta ate ';' */ }
    ;

tipo
    : INT                               { $$ = TIPO_INT; }
    | VOID                              { $$ = TIPO_VOID; }
    ;

decl_func
    : tipo ID APAR params FPAR bloco {
          $$ = criarNo(NO_DECL_FUNC, $2.lexema, $2.linha, $1);
          free($2.lexema);
          if ($4) {  /* $4 e um no auxiliar que apenas agrupa os parametros */
              for (size_t i = 0; i < $4->filhos.size(); ++i) adicionarFilho($$, $4->filhos[i]);
              $4->filhos.clear();
              liberarAST($4);
          }
          adicionarFilho($$, $6);
      }
    | tipo ID APAR error FPAR bloco {
          /* recuperacao: erro na lista de parametros; descarta ate ')' e segue com o corpo */
          $$ = NULL;
          free($2.lexema);
          liberarAST($6);
      }
    ;

params
    : lista_params                      { $$ = $1; }
    | VOID                              { $$ = NULL; }
    ;

lista_params
    : lista_params VIRG param           { $$ = $1; adicionarFilho($$, $3); }
    | param                             { $$ = criarNo(NO_BLOCO, "params", $1->linha); adicionarFilho($$, $1); }
    ;

param
    : tipo ID {
          $$ = criarNo(NO_PARAM, $2.lexema, $2.linha, $1);
          free($2.lexema);
      }
    | tipo ID ACOL FCOL {
          $$ = criarNo(NO_PARAM, $2.lexema, $2.linha, $1);
          $$->ehVetor = true;
          free($2.lexema);
      }
    ;

bloco
    : ACHAVE decl_locais lista_cmd FCHAVE {
          $$ = criarNo(NO_BLOCO, "bloco", $1);
          for (size_t i = 0; i < $2->filhos.size(); ++i) adicionarFilho($$, $2->filhos[i]);
          for (size_t i = 0; i < $3->filhos.size(); ++i) adicionarFilho($$, $3->filhos[i]);
          $2->filhos.clear(); liberarAST($2);
          $3->filhos.clear(); liberarAST($3);
      }
    ;

/* decl_locais e lista_cmd usam nos auxiliares temporarios, desmontados em 'bloco' */
decl_locais
    : decl_locais decl_var              { $$ = $1; adicionarFilho($$, $2); }
    | /* vazio */                       { $$ = criarNo(NO_BLOCO, "decls", linha); }
    ;

lista_cmd
    : lista_cmd comando                 { $$ = $1; adicionarFilho($$, $2); }
    | /* vazio */                       { $$ = criarNo(NO_BLOCO, "cmds", linha); }
    ;

comando
    : cmd_expr                          { $$ = $1; }
    | bloco                             { $$ = $1; }
    | cmd_selecao                       { $$ = $1; }
    | cmd_iteracao                      { $$ = $1; }
    | cmd_retorno                       { $$ = $1; }
    | error PVIRG                       { yyerrok; $$ = NULL; }
    | error bloco                       { yyerrok; $$ = NULL; liberarAST($2); /* ex.: if (x < 1 { ... } */ }
    ;

cmd_expr
    : expressao PVIRG                   { $$ = $1; }
    | PVIRG                             { $$ = NULL; /* comando vazio */ }
    ;

cmd_selecao
    : IF APAR expressao FPAR comando %prec MENOS_QUE_ELSE {
          $$ = criarNo(NO_IF, "if", $1);
          adicionarFilho($$, $3);
          adicionarFilho($$, comandoOuBlocoVazio($5, $1));
      }
    | IF APAR expressao FPAR comando ELSE comando {
          $$ = criarNo(NO_IF, "if", $1);
          adicionarFilho($$, $3);
          adicionarFilho($$, comandoOuBlocoVazio($5, $1));
          adicionarFilho($$, comandoOuBlocoVazio($7, $6));
      }
    ;

cmd_iteracao
    : WHILE APAR expressao FPAR comando {
          $$ = criarNo(NO_WHILE, "while", $1);
          adicionarFilho($$, $3);
          adicionarFilho($$, comandoOuBlocoVazio($5, $1));
      }
    ;

cmd_retorno
    : RETURN PVIRG                      { $$ = criarNo(NO_RETURN, "return", $1); }
    | RETURN expressao PVIRG            { $$ = criarNo(NO_RETURN, "return", $1); adicionarFilho($$, $2); }
    ;

expressao
    : var ATRIB expressao {
          $$ = criarNo(NO_ATRIB, "=", $1->linha);
          adicionarFilho($$, $1);
          adicionarFilho($$, $3);
      }
    | expr_simples                      { $$ = $1; }
    ;

var
    : ID {
          $$ = criarNo(NO_VAR, $1.lexema, $1.linha);
          free($1.lexema);
      }
    | ID ACOL expressao FCOL {
          $$ = criarNo(NO_VAR, $1.lexema, $1.linha);
          adicionarFilho($$, $3);
          free($1.lexema);
      }
    ;

expr_simples
    : expr_aditiva relop expr_aditiva   { $$ = criarOpBin($2, $1, $3); }
    | expr_aditiva                      { $$ = $1; }
    ;

relop
    : MENORIGUAL { $$ = "<="; } | MENOR { $$ = "<"; } | MAIOR { $$ = ">"; }
    | MAIORIGUAL { $$ = ">="; } | IGUAL { $$ = "=="; } | DIFERENTE { $$ = "!="; }
    ;

expr_aditiva
    : expr_aditiva addop termo          { $$ = criarOpBin($2, $1, $3); }
    | termo                             { $$ = $1; }
    ;

addop
    : MAIS { $$ = "+"; } | MENOS { $$ = "-"; }
    ;

termo
    : termo mulop fator                 { $$ = criarOpBin($2, $1, $3); }
    | fator                             { $$ = $1; }
    ;

mulop
    : VEZES { $$ = "*"; } | DIVIDIDO { $$ = "/"; }
    ;

fator
    : APAR expressao FPAR               { $$ = $2; /* parenteses nao geram no */ }
    | var                               { $$ = $1; }
    | chamada                           { $$ = $1; }
    | NUM {
          /* guarda o valor normalizado: "001" vira "1" na AST e no TAC */
          int valor = atoi($1.lexema);
          char texto[16];
          sprintf(texto, "%d", valor);
          $$ = criarNo(NO_NUM, texto, $1.linha, TIPO_INT);
          $$->valorInt = valor;
          free($1.lexema);
      }
    ;

chamada
    : ID APAR args FPAR {
          $$ = criarNo(NO_CHAMADA, $1.lexema, $1.linha);
          free($1.lexema);
          if ($3) {
              for (size_t i = 0; i < $3->filhos.size(); ++i) adicionarFilho($$, $3->filhos[i]);
              $3->filhos.clear();
              liberarAST($3);
          }
      }
    ;

args
    : lista_args                        { $$ = $1; }
    | /* vazio */                       { $$ = NULL; }
    ;

lista_args
    : lista_args VIRG expressao         { $$ = $1; adicionarFilho($$, $3); }
    | expressao                         { $$ = criarNo(NO_BLOCO, "args", $1->linha); adicionarFilho($$, $1); }
    ;

%%

/* Traduz nomes internos do Bison para texto legivel */
static std::string traduzirToken(std::string t) {
    if (t == "$end" || t == "end of file") return "fim de arquivo";
    return t;
}

/* Reformata a mensagem do %error-verbose ("syntax error, unexpected X, expecting Y or Z")
 * para o formato exigido pelo enunciado. */
void yyerror(const char* msg) {
    totalErrosSintaticos++;
    std::string m(msg);

    std::string inesperado = (yytext && yytext[0] != '\0') ? yytext : "fim de arquivo";

    std::string esperado;
    size_t pos = m.find("expecting ");
    if (pos != std::string::npos) {
        std::string lista = m.substr(pos + 10);
        size_t p;
        while ((p = lista.find(" or ")) != std::string::npos) {
            esperado += traduzirToken(lista.substr(0, p)) + "\" ou \"";
            lista = lista.substr(p + 4);
        }
        esperado += traduzirToken(lista);
    } else if (inesperado == "fim de arquivo") {
        esperado = "}";  /* arquivo acabou com bloco aberto */
    } else {
        esperado = "comando ou declaracao valida";
    }

    std::cerr << "ERRO SINTATICO: token inesperado \"" << inesperado
              << "\", esperado \"" << esperado << "\" - LINHA: " << linha << "\n";
}
