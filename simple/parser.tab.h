/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     PLUS = 258,
     MINUS = 259,
     TIMES = 260,
     DIVIDE = 261,
     MODULE = 262,
     LESS = 263,
     GREATER = 264,
     EQUAL = 265,
     AND = 266,
     OR = 267,
     NOT = 268,
     LBRACE = 269,
     RBRACE = 270,
     SEMI = 271,
     LBRACKET = 272,
     RBRACKET = 273,
     SET = 274,
     IF = 275,
     IFELSE = 276,
     THEN = 277,
     ELSE = 278,
     REPEATN = 279,
     REPEATIF = 280,
     PRINT = 281,
     PRINTNL = 282,
     ARRAY = 283,
     NUMBER = 284,
     STRING = 285,
     VNAME = 286
   };
#endif
/* Tokens.  */
#define PLUS 258
#define MINUS 259
#define TIMES 260
#define DIVIDE 261
#define MODULE 262
#define LESS 263
#define GREATER 264
#define EQUAL 265
#define AND 266
#define OR 267
#define NOT 268
#define LBRACE 269
#define RBRACE 270
#define SEMI 271
#define LBRACKET 272
#define RBRACKET 273
#define SET 274
#define IF 275
#define IFELSE 276
#define THEN 277
#define ELSE 278
#define REPEATN 279
#define REPEATIF 280
#define PRINT 281
#define PRINTNL 282
#define ARRAY 283
#define NUMBER 284
#define STRING 285
#define VNAME 286




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 21 "parser.y"
{
  struct stmt * stmt;
  struct expr * expr;
  char* str;
  int numb;
}
/* Line 1529 of yacc.c.  */
#line 118 "parser.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

