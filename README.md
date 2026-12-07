# Arreglos de enteros en SIMPLE

Proyecto final: extensión del intérprete SIMPLE para soportar arreglos de enteros de tamaño fijo.

**Integrantes:** Thelma, Cristiana y Jorge

## Instrucciones

Requisitos: Flex, Bison y GCC (por ejemplo, desde Cygwin en Windows o terminal en Linux/macOS).

1. Entrar a la carpeta `simple` y escribir (o copiar) el programa SIMPLE en `program.txt`:

```bash
cd simple
```

2. Compilar:

```bash
bison -d parser.y
flex lexer.l
gcc parser.tab.c lex.yy.c expr.c stmt.c table.c -o simple
```

3. Ejecutar:

```bash
./simple
```

### Cómo correr los programas de prueba (`simple/tests/`)

El intérprete siempre lee el archivo `program.txt` dentro de `simple/`. Para ejecutar cada prueba, cópiala a `program.txt` y corre `./simple`:

```bash
cp tests/test1_declaration.txt program.txt && ./simple
cp tests/test2_assignment_access.txt program.txt && ./simple
cp tests/test3_expr_indices.txt program.txt && ./simple
cp tests/test4_traversal.txt program.txt && ./simple
cp tests/test5_multiple_arrays.txt program.txt && ./simple
```

Para probar los accesos inválidos de `tests/test_invalid.txt` (el intérprete se detiene con `exit(1)` al detectar el primer error):

```bash
# 1) Arreglo no declarado (se detiene en ghost[0])
cp tests/test_invalid.txt program.txt && ./simple

# 2) Índice negativo (omite la línea de ghost para llegar a numbers[0 - 1])
grep -v ghost tests/test_invalid.txt > program.txt && ./simple

# 3) Índice >= tamaño (omite ghost y 0 - 1 para llegar a numbers[5])
grep -v -e ghost -e "0 - 1" tests/test_invalid.txt > program.txt && ./simple
```

Sintaxis de arreglos:

```
ARRAY numbers[5];
SET numbers[0] 10;
PRINTNL numbers[0];
```

## Parte de Thelma: lexer, parser y AST

- **Lexer (`lexer.l`):** el lexer lee el programa y lo divide en tokens. Agregué la palabra reservada `ARRAY` y los símbolos `[` y `]`, que devuelven los tokens `ARRAY`, `LBRACKET` y `RBRACKET`. La regla de `ARRAY` va antes que la de nombres de variables, para que no se confunda con una variable.

- **Parser (`parser.y`):** el parser revisa que los tokens sigan la gramática del lenguaje. Agregué los tres tokens nuevos y tres reglas: una para declarar un arreglo (`ARRAY numbers[5];`), otra para asignar un valor a un elemento (`SET numbers[0] 10;`) y otra para usar un elemento dentro de una expresión (`numbers[1] + numbers[2]`). Al declarar, el tamaño debe ser un número, ya que los arreglos son de tamaño fijo. Al asignar o acceder, el índice puede ser un número, una variable o una operación, como `numbers[j + 1]`. También cambié `P: LS YYEOF` por `P: LS` para que compile con Bison 2.3 en Mac.

- **AST de expresiones (`expr.h`, `expr.c`):** el AST representa el programa como un árbol que luego se ejecuta. Agregué el tipo `EXPR_ARRAY` y la función `expr_create_array`, que crea un nodo para el acceso a un elemento. Ese nodo guarda el nombre del arreglo en `vname` y la expresión del índice en `left`.

- **AST de sentencias (`stmt.h`):** agregué el tipo `STMT_ARRAY` para la declaración, que guarda el nombre y el tamaño del arreglo, y el tipo `STMT_SET_ARRAY` para la asignación, que guarda el nombre, el índice y el nuevo valor. Estos nodos quedan listos para que se implemente su ejecución.

Dejé listas las bases de la tabla de símbolos (`table.h` y `table.c`), según el documento de clase. Por ahora solo guardan variables enteras, y Cristiana las va a extender para guardar los arreglos, sus tamaños y sus valores.


## Parte de Cristiana: tabla de símbolos y ejecución

- **Tabla de símbolos (`table.h`, `table.c`):** la tabla de símbolos funciona como la memoria del intérprete. Agregué a `struct symbol` tres campos: `type`, que indica si el símbolo es una variable entera (`SYM_INT`) o un arreglo (`SYM_ARRAY`); `size`, que guarda el tamaño del arreglo; y `values`, un puntero a los elementos del arreglo. Así, un mismo nombre en la tabla puede representar una variable o un arreglo.

- **Declaración e inicialización en cero (`declare_array`):** cuando se declara un arreglo, `declare_array` lo registra en la tabla con su tamaño y reserva la memoria de sus elementos con `calloc`, que deja todos los elementos en cero. Si el arreglo se vuelve a declarar, se libera la memoria anterior y se crea de nuevo con el nuevo tamaño.

- **Acceso a los elementos (`set_array_element`, `get_array_element`):** la primera cambia el valor de un elemento y la segunda lo devuelve. Ambas buscan el arreglo por su nombre con `find_symbol`. En ellas dejé marcado el lugar donde Jorge agrega la detección de errores.

- **Ejecución de sentencias (`stmt.c`):** en `execute_stmt` agregué dos casos. `STMT_ARRAY` (`ARRAY numbers[5];`) evalúa el tamaño y llama a `declare_array`. `STMT_SET_ARRAY` (`SET numbers[i] 10;`) evalúa el índice, guardado en `var->left`, y el nuevo valor, guardado en `val`, y llama a `set_array_element`.

- **Evaluación de expresiones (`expr.c`):** en `expr_evaluate` agregué el caso `EXPR_ARRAY`. Como la función ya evalúa `e->left` antes del `switch`, `l` contiene el índice, y basta con llamar a `get_array_element(e->vname, l)`. Por eso el índice puede ser un número, una variable o una operación, como `numbers[j + 1]`, y el elemento puede usarse en `PRINT` y en operaciones aritméticas.

- **`print_table`:** estaba declarada en `table.h` pero no implementada. La implementé para que muestre las variables y los arreglos con todos sus elementos, lo cual sirve para depurar.

## Parte de Jorge: errores y pruebas

- **Detección de errores (`table.c`):** implementé la función auxiliar `check_array_access`, que es llamada tanto por `set_array_element` como por `get_array_element` antes de leer o modificar `table[pos].values[index]`. Valida en orden los tres errores requeridos e imprime un mensaje descriptivo antes de terminar la ejecución con `exit(1)`:
  1. **Arreglo no declarado (o símbolo que no es arreglo):** verifica `pos < 0 || table[pos].type != SYM_ARRAY`. También protege contra el caso en que se intente indexar una variable entera normal.
  2. **Índice negativo:** verifica `index < 0`.
  3. **Índice fuera de rango:** verifica `index >= table[pos].size`.

- **Programas de prueba válidos (`simple/tests/`):** creé cinco programas para cubrir toda la funcionalidad nueva:
  - `test1_declaration.txt`: declara dos arreglos (`numbers[5]` y `scores[3]`) e imprime todos sus elementos para verificar la inicialización automática en `0`.
  - `test2_assignment_access.txt`: asigna valores con `SET`, imprime elementos con `PRINTNL` y los combina en operaciones aritméticas.
  - `test3_expr_indices.txt`: utiliza constantes, variables (`i`, `j`) y expresiones aritméticas (`j + 1`, `i + j`, `i * 2`, `i * 2 + 1`) como índices tanto en `SET` como en lecturas.
  - `test4_traversal.txt`: recorre un arreglo usando `REPEATN` y `REPEATIF` para llenarlo, imprimir cada elemento y calcular la suma total (`150`).
  - `test5_multiple_arrays.txt`: trabaja con tres arreglos simultáneos (`a`, `b`, `c`) y usa `IF` dentro de un ciclo `REPEATN` para obtener el valor máximo (`11`).

- **Programa de prueba con accesos inválidos (`simple/tests/test_invalid.txt`):** incluye los tres casos de error: acceso a un arreglo no declarado (`ghost[0]`), índice negativo mediante resta (`numbers[0 - 1]`, ya que SIMPLE no tiene operador unario `-`) e índice igual al tamaño del arreglo (`numbers[5]`). Como el intérprete termina al primer error detectado, en la sección de instrucciones se muestran los comandos para verificar cada uno de los tres errores.