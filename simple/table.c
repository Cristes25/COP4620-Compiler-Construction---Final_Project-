#include "table.h"

struct symbol table[MAX_VAR];
int num_sym = 0;

int find_symbol(char *sname) {
  for(int i=0; i < num_sym; i++)
    if(strcmp(table[i].name, sname) == 0)
      return i;
  return -1;
}

void set_symbol(char *sname, int svalue) {
  int pos = find_symbol(sname);
  if (pos < 0) {
    if(num_sym >= MAX_VAR)
    { printf("Var limit"); exit(0); }
    table[num_sym].name = sname;
    table[num_sym].type = SYM_INT;
    table[num_sym].value = svalue;
    table[num_sym].size = 0;
    table[num_sym].values = 0;
    num_sym++;
  } else {
    table[pos].name = sname;
    table[pos].value = svalue;
  }
}

/* NUEVO: declara un arreglo de tamano fijo.
   calloc reserva 'size' enteros y los inicializa en cero. */
void declare_array(char *sname, int size) {
  int pos = find_symbol(sname);
  if (pos < 0) {
    if(num_sym >= MAX_VAR)
    { printf("Var limit"); exit(0); }
    pos = num_sym;
    num_sym++;
  } else if (table[pos].values) {
    free(table[pos].values);   /* se vuelve a declarar: se reinicia */
  }
  table[pos].name = sname;
  table[pos].type = SYM_ARRAY;
  table[pos].value = 0;
  table[pos].size = size;
  table[pos].values = calloc(size, sizeof(int));
}

/* NUEVO: valida que el arreglo exista y el indice este dentro de rango */
static int check_array_access(char *sname, int index) {
  int pos = find_symbol(sname);
  if (pos < 0 || table[pos].type != SYM_ARRAY) {
    printf("Error: undeclared array %s\n", sname);
    exit(1);
  }
  if (index < 0) {
    printf("Error: negative index %d for array %s\n", index, sname);
    exit(1);
  }
  if (index >= table[pos].size) {
    printf("Error: index %d out of bounds for array %s (size %d)\n",
           index, sname, table[pos].size);
    exit(1);
  }
  return pos;
}

/* NUEVO: asigna un valor a un elemento del arreglo */
void set_array_element(char *sname, int index, int svalue) {
  int pos = check_array_access(sname, index);
  table[pos].values[index] = svalue;
}

/* NUEVO: devuelve el valor de un elemento del arreglo */
int get_array_element(char *sname, int index) {
  int pos = check_array_access(sname, index);
  return table[pos].values[index];
}

void print_table(void) {
  for(int i=0; i < num_sym; i++) {
    if(table[i].type == SYM_ARRAY) {
      printf("%s[%d] = {", table[i].name, table[i].size);
      for(int j=0; j < table[i].size; j++)
        printf(j ? ", %d" : "%d", table[i].values[j]);
      printf("}\n");
    } else {
      printf("%s = %d\n", table[i].name, table[i].value);
    }
  }
}
