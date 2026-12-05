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

- Guardar los arreglos, sus tamaños y sus valores.
- Inicializar los elementos en cero.
- Ejecutar la declaración y la asignación en `stmt.c`.
- Obtener el valor de un elemento en `expr.c`.

_(documentación de lo que le corresponde a Cristiana)_

## Parte de Jorge: errores y pruebas

- Detectar el acceso a un arreglo no declarado.
- Detectar índices negativos.
- Detectar índices mayores o iguales al tamaño del arreglo.
- Crear al menos cinco programas de prueba, incluido el recorrido de arreglos.
- Crear un programa de prueba con accesos inválidos.

_(documentación de lo que le corresponde a Jorge)_