# Arreglos de enteros en SIMPLE

Proyecto final: extensión del intérprete SIMPLE para soportar arreglos de enteros de tamaño fijo.

**Integrantes:** Thelma, Cristiana y Jorge

## Instrucciones

Requisitos: Flex, Bison y GCC.

1. Escribir el programa SIMPLE en `program.txt`, en la misma carpeta.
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

- Detectar el acceso a un arreglo no declarado.
- Detectar índices negativos.
- Detectar índices mayores o iguales al tamaño del arreglo.
- Crear al menos cinco programas de prueba, incluido el recorrido de arreglos.
- Crear un programa de prueba con accesos inválidos.

_(documentación de lo que le corresponde a Jorge)_