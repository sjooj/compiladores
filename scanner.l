%{
/* scanner.l - Analisador lexico da linguagem C- (Pessoa A) */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <iostream>
#include "ast.h"
#include "parser.tab.h"

int linha = 1;               /* linha atual do codigo-fonte */
static int linhaComentario;  /* linha onde comecou o comentario aberto */

/* Sequencia de tokens reconhecidos (impressa ao final pelo main.cpp) */
struct RegistroToken {
    int linha;
    std::string tipo;
    std::string lexema;
};
static std::vector<RegistroToken> listaTokens;

static void registrar(const char* tipo) {
    RegistroToken r;
    r.linha = linha;
    r.tipo = tipo;
    r.lexema = yytext;
    listaTokens.push_back(r);
}

/* Interrompe a compilacao, conforme exigido pelo enunciado */
static void erroLexico(const char* lexema, int linhaErro) {
    std::cerr << "ERRO LEXICO: \"" << lexema << "\" - LINHA: " << linhaErro << "\n";
    exit(1);
}

/* Tokens com valor (ID e NUM) carregam lexema e linha para o parser */
static void guardarInfo() {
    yylval.tok.lexema = strdup(yytext);
    yylval.tok.linha = linha;
}

/* Macros curtas para as regras abaixo */
#define TOK(t)       { registrar(#t); yylval.linha = linha; return t; }
%}

%option 8bit
%option noyywrap
%option nounput
%option noinput

%x COMENTARIO

DIGITO  [0-9]
LETRA   [a-zA-Z]

%%

"/*"                    { linhaComentario = linha; BEGIN(COMENTARIO); }
<COMENTARIO>"*/"        { BEGIN(INITIAL); }
<COMENTARIO>\n          { linha++; }
<COMENTARIO>.           { /* ignora conteudo do comentario */ }
<COMENTARIO><<EOF>>     { erroLexico("/*", linhaComentario); }

"else"                  TOK(ELSE)
"if"                    TOK(IF)
"int"                   TOK(INT)
"return"                TOK(RETURN)
"void"                  TOK(VOID)
"while"                 TOK(WHILE)

{LETRA}+                { registrar("ID");  guardarInfo(); return ID; }
{DIGITO}+               { registrar("NUM"); guardarInfo(); return NUM; }
({LETRA}|{DIGITO})+     { erroLexico(yytext, linha); /* ex.: 1abc ou x1 */ }

"+"                     TOK(MAIS)
"-"                     TOK(MENOS)
"*"                     TOK(VEZES)
"/"                     TOK(DIVIDIDO)
"<="                    TOK(MENORIGUAL)
"<"                     TOK(MENOR)
">="                    TOK(MAIORIGUAL)
">"                     TOK(MAIOR)
"=="                    TOK(IGUAL)
"!="                    TOK(DIFERENTE)
"="                     TOK(ATRIB)
";"                     TOK(PVIRG)
","                     TOK(VIRG)
"("                     TOK(APAR)
")"                     TOK(FPAR)
"["                     TOK(ACOL)
"]"                     TOK(FCOL)
"{"                     TOK(ACHAVE)
"}"                     TOK(FCHAVE)

\n                      { linha++; }
[ \t\r]+                { /* ignora espacos em branco */ }
[\xC2-\xF4][\x80-\xBF]+ { erroLexico(yytext, linha); /* caractere acentuado (UTF-8) inteiro, ex.: "ã" */ }
.                       { erroLexico(yytext, linha); }

%%

void imprimirTokens() {
    std::cout << "\n========== SEQUENCIA DE TOKENS ==========\n";
    for (size_t i = 0; i < listaTokens.size(); ++i) {
        std::cout << "LINHA " << listaTokens[i].linha << ": "
                  << listaTokens[i].tipo << " \"" << listaTokens[i].lexema << "\"\n";
    }
}
