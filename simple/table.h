#ifndef TABLE_H
#define TABLE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Tipos de simbolo */
#define SYM_INT   0   /* variable entera */
#define SYM_ARRAY 1   /* arreglo de enteros */

struct symbol {
  char* name;
  int type;     /* SYM_INT o SYM_ARRAY */
  int value;    /* valor de una variable entera */
  int size;     /* tamano del arreglo (solo SYM_ARRAY) */
  int *values;  /* elementos del arreglo (solo SYM_ARRAY) */
};

#define MAX_VAR 30
extern struct symbol table[MAX_VAR];
extern int num_sym;

int find_symbol(char *sname);
void set_symbol(char *sname, int svalue);
void print_table(void);

/* NUEVO: arreglos */
void declare_array(char *sname, int size);
void set_array_element(char *sname, int index, int svalue);
int get_array_element(char *sname, int index);

#endif
