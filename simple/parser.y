%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "table.h"
#include "expr.h"
#include "stmt.h"

extern FILE *yyin;
extern int yylex(void);
void yyerror(const char*);

struct stmt * parser_result = 0;
%}

%token PLUS MINUS TIMES DIVIDE MODULE
       LESS GREATER EQUAL AND OR NOT
       LBRACE RBRACE SEMI LBRACKET RBRACKET
       SET IF IFELSE THEN ELSE REPEATN REPEATIF PRINT PRINTNL ARRAY

%union {
  struct stmt * stmt;
  struct expr * expr;
  char* str;
  int numb;
};

%type <stmt> LS S
%type <expr> EXPR VARNAME
%token <numb> NUMBER
%token <str> STRING VNAME

%left AND OR
%nonassoc LESS GREATER EQUAL
%left PLUS MINUS
%left TIMES DIVIDE MODULE
%right NOT

%%
P: LS { parser_result = $1; }
LS: S LS { $$ = $1; $1->next = $2; }
LS: /* epsilon */ { $$ = 0; }
S: SET VARNAME EXPR SEMI { $$ = stmt_create(STMT_SET, $2, $3, 0, 0, 0, 0); }
S: ARRAY VARNAME LBRACKET NUMBER RBRACKET SEMI { $$ = stmt_create(STMT_ARRAY, $2, expr_create_int_value($4), 0, 0, 0, 0); }
S: SET VARNAME LBRACKET EXPR RBRACKET EXPR SEMI { $$ = stmt_create(STMT_SET_ARRAY, expr_create_array($2->vname, $4), $6, 0, 0, 0, 0); }
S: IFELSE EXPR THEN S S { $$ = stmt_create(STMT_IFELSE, 0, $2, $4, $5, 0, 0); }
S: IF EXPR THEN S { $$ = stmt_create(STMT_IF, 0, $2, $4, 0, 0, 0); }
S: REPEATN EXPR S { $$ = stmt_create(STMT_REPEATN, 0, $2, $3, 0, 0, 0); }
S: REPEATIF EXPR S { $$ = stmt_create(STMT_REPEATIF, 0, $2, $3, 0, 0, 0); }
S: PRINT EXPR SEMI { $$ = stmt_create(STMT_PRINT, $2, 0, 0, 0, 0, 0); }
S: PRINTNL EXPR SEMI { $$ = stmt_create(STMT_PRINTNL, $2, 0, 0, 0, 0, 0); }
S: LBRACE LS RBRACE { $$ = stmt_create(STMT_BLOCK, 0, 0, 0, 0, $2, 0); }
EXPR: EXPR PLUS EXPR { $$ = expr_create(EXPR_ADD, $1, $3); }
EXPR: EXPR MINUS EXPR { $$ = expr_create(EXPR_SUB, $1, $3); }
EXPR: EXPR TIMES EXPR { $$ = expr_create(EXPR_MULTIPLY, $1, $3); }
EXPR: EXPR DIVIDE EXPR { $$ = expr_create(EXPR_DIV, $1, $3); }
EXPR: EXPR MODULE EXPR { $$ = expr_create(EXPR_MOD, $1, $3); }
EXPR: EXPR LESS EXPR { $$ = expr_create(EXPR_LESS, $1, $3); }
EXPR: EXPR EQUAL EXPR { $$ = expr_create(EXPR_EQUAL, $1, $3); }
EXPR: EXPR GREATER EXPR { $$ = expr_create(EXPR_GREATER, $1, $3); }
EXPR: EXPR AND EXPR { $$ = expr_create(EXPR_AND, $1, $3); }
EXPR: EXPR OR EXPR { $$ = expr_create(EXPR_OR, $1, $3); }
EXPR: NOT EXPR { $$ = expr_create(EXPR_NOT, $2, 0); }
EXPR: VARNAME { $$ = $1; }
EXPR: VARNAME LBRACKET EXPR RBRACKET { $$ = expr_create_array($1->vname, $3); }
EXPR: NUMBER { $$ = expr_create_int_value($1); }
EXPR: STRING { $$ = expr_create_str_value($1); }
VARNAME: VNAME { $$ = expr_create_vname($1); }
%%

int main(void) {
  yyin = fopen("program.txt", "r");
  if(yyparse() == 0)
    execute_stmt(parser_result);
}

void yyerror(const char *s) { printf("error: %s\n", s); }