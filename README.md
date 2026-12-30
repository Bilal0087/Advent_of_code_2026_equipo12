# Advent of Code 2026 — Equipo 12

En este documento describimos las técnicas algorítmicas y las estructuras de datos utilizadas en nuestras soluciones de los días 5, 7 y 10, así como el funcionamiento general de cada una y la motivación del grupo para elegir estos problemas.

---

## Día 5

### Técnicas algorítmicas y estructuras de datos

- **Divide y Vencerás:** hemos dividido recursivamente el conjunto de números que hay que procesar en dos mitades. Resolvemos cada mitad por separado y después combinamos sus resultados mediante una función de fusión que mantiene el orden y elimina los duplicados.
- **Generación iterativa de estados:** partimos del número 0 y generamos progresivamente los valores que pueden obtenerse aplicando los botones disponibles.
- **`ListArray<long long>`:** almacena los números alcanzables y los resultados de las operaciones.
- **`ListArray<string>`:** almacena los botones disponibles.
- **`stringstream`:** permite realizar la conversión a base octal.

### Funcionamiento de la solución

Cada botón representa una operación que transforma el número actual. Entre las operaciones disponibles se encuentran añadir un dígito al final, multiplicar o dividir por un valor, sustituir un dígito por otro, convertir el número a octal y eliminar su último dígito.

Comenzamos con una lista que contiene únicamente el número 0. En cada iteración tomamos los números que ya hemos obtenido y aplicamos sobre ellos todos los botones, generando así los posibles resultados de una pulsación adicional.

Para realizar esta generación utilizamos Divide y Vencerás: dividimos recursivamente el intervalo de números que estamos procesando, generamos los resultados de cada mitad y finalmente fusionamos ambas listas. La fusión mantiene los resultados ordenados y evita que aparezcan valores repetidos. Después combinamos los nuevos resultados con los que ya teníamos para preparar la siguiente iteración.

### Diferencias entre las dos partes

- **Parte 1:** repetimos el proceso hasta contemplar las posibilidades de un máximo de tres pulsaciones.
- **Parte 2:** continuamos generando nuevos números mientras aparezcan resultados que todavía no habíamos obtenido, descartando los valores superiores a 9999.

Al terminar, sumamos todos los números diferentes que se han encontrado.

### Motivación del grupo

Hemos elegido este problema porque nos pareció interesante explorar las distintas combinaciones de operaciones que permiten obtener nuevos números. Nos gustó especialmente el reto de evitar resultados repetidos y organizar las posibilidades que aparecen en cada pulsación. Además, nos permitió poner en práctica Divide y Vencerás y trabajar con nuestra propia implementación de listas dinámicas.

---

## Día 7 — Lava Flows

### Técnicas y estructuras de datos

- **Árbol binario de búsqueda (ABB):** hemos utilizado nuestra implementación de `BSTreeDict` para almacenar y localizar las instrucciones mediante sus identificadores.
- **Listas enlazadas:** hemos utilizado nuestra implementación de `ListLinked` para almacenar varias instrucciones asociadas a una misma clave.
- **Árbol de dependencias:** hemos construido un árbol binario en el que cada nodo representa un punto y sus hijos representan los puntos necesarios para calcular sus coordenadas.
- **Recorrido en postorden (DFS):** lo hemos utilizado para calcular primero las coordenadas de los nodos dependientes y después las del nodo padre.
- **Recursividad:** la hemos utilizado tanto para construir el árbol de dependencias como para recorrerlo.
- **Sistemas de ecuaciones:** hemos representado y combinado las relaciones entre coordenadas mediante ecuaciones lineales cuando las coordenadas conocidas no eran suficientes para determinar la solución.

### Funcionamiento de la solución

Primero leemos las instrucciones y las agrupamos por identificador. Para ello utilizamos el ABB como diccionario: cada identificador permite localizar una lista enlazada que contiene todas las instrucciones asociadas a ese punto.

En la primera parte calculamos las coordenadas de `SHOVEL`. Construimos recursivamente un árbol de dependencias: cuando una instrucción indica que un punto se obtiene a partir de otro, creamos una dependencia; cuando se obtiene a partir de dos puntos, representamos ambas dependencias como hijos. Las instrucciones que proporcionan directamente unas coordenadas conocidas actúan como hojas del árbol. Una vez construido, realizamos un recorrido en postorden, de manera que primero calculamos las coordenadas de los hijos y después las del punto del que dependen.

En la segunda parte buscamos las coordenadas de `X`. En este caso no basta con seguir las dependencias en un único sentido: también aprovechamos las relaciones inversas. Por ejemplo, si conocemos el punto resultante de una instrucción `from`, podemos despejar las coordenadas del punto de origen. De forma similar, si conocemos dos de los tres puntos de una relación `between`, podemos calcular el tercero.

Repetimos este proceso mientras sigamos obteniendo coordenadas nuevas y las almacenamos en otro ABB. Si ya no es posible avanzar mediante sustituciones directas, construimos y combinamos ecuaciones lineales para eliminar incógnitas intermedias y tratar de despejar las coordenadas de `X`.

### Motivación del grupo

Elegimos este problema porque nos pareció una buena oportunidad para aplicar los árboles binarios y los recorridos estudiados en clase, además de reutilizar las estructuras de datos que habíamos implementado en las prácticas anteriores. Nos llamó especialmente la atención la posibilidad de combinar dos tipos de árboles con funciones diferentes, utilizando el ABB para localizar las instrucciones y el árbol de dependencias para representar las relaciones entre los puntos. También nos pareció interesante el reto de la segunda parte, que nos obligó a replantear la solución inicial y combinar conocimientos de programación y matemáticas.

---

## Día 10 — Icy Expanse

### Técnicas y estructuras de datos

- **Grafos:** hemos modelado el problema como un grafo de estados. Cada vértice representa una configuración concreta del tablero, es decir, las posiciones de todos los robots. Las aristas representan las configuraciones que se pueden alcanzar al ejecutar una instrucción válida.
- **Búsqueda en anchura (BFS):** la hemos utilizado para explorar el grafo por niveles y encontrar el menor número de instrucciones necesario para que todos los robots lleguen a los refugios.
- **Colas:** hemos utilizado `std::queue` para mantener los estados pendientes de explorar y procesarlos en el orden en que se descubren.
- **Tablas hash:** hemos implementado nuestra propia tabla hash para guardar los estados visitados y asociar a cada uno la profundidad a la que se ha alcanzado.
- **Listas enlazadas y encadenamiento:** hemos utilizado listas enlazadas en cada posición de la tabla hash para resolver las colisiones.

### Funcionamiento de la solución

La idea principal consiste en considerar que una configuración completa de los robots es un estado. Por tanto, no buscamos caminos para cada robot por separado, sino una secuencia de instrucciones que transforme la configuración inicial en otra en la que todos los robots estén situados en refugios.

Para resolverlo utilizamos BFS. Introducimos el estado inicial en una cola y lo marcamos como visitado con profundidad 0. En cada paso extraemos el primer estado de la cola, comprobamos si cumple la condición objetivo y, si no es así, generamos sus estados sucesores. Cada sucesor nuevo se registra con una profundidad igual a la del estado actual más uno y se añade al final de la cola.

La tabla hash nos permite comprobar rápidamente si una configuración ya había sido explorada y evitar procesarla varias veces. Además, guardamos en ella la profundidad de cada estado para conocer cuántas instrucciones han sido necesarias para alcanzarlo. Como diferentes estados pueden producir el mismo índice hash, resolvemos las colisiones mediante encadenamiento con listas enlazadas.

La generación de sucesores cambia según la parte del problema:

- **Parte 1 — Movimiento individual:** cada instrucción mueve un único robot una casilla hacia arriba, abajo, izquierda o derecha. Para generar los sucesores, probamos las cuatro direcciones para cada robot. Si el movimiento lleva al robot fuera del tablero o a una casilla no válida, este permanece en su posición. Después comprobamos que no haya dos robots en la misma casilla; si la configuración resultante contiene una colisión, descartamos ese movimiento y mantenemos el estado original.
- **Parte 2 — Movimiento colectivo (*broadcast mode*):** cada instrucción indica una dirección común para todos los robots. Cada uno intenta avanzar una casilla en esa dirección; si no puede hacerlo porque la posición de destino no es válida, permanece donde está. A continuación comprobamos que las posiciones finales no se solapen. Si se produce una colisión, se descarta la configuración resultante y se conserva el estado anterior.

En ambas partes, el objetivo se alcanza cuando cada robot ocupa una posición que corresponde a un refugio. Como BFS procesa primero los estados con menor profundidad, la primera vez que encontramos un estado objetivo obtenemos el mínimo número de instrucciones necesario para llegar a él.

### Motivación del grupo

Hemos elegido este problema porque nos pareció interesante el reto de coordinar varios robots dentro de un laberinto, respetando las restricciones de movimiento y evitando colisiones. También nos llamó la atención que el problema tuviera dos modalidades distintas, porque permite comparar cómo cambia la búsqueda cuando podemos mover los robots individualmente o todos a la vez. Además, nos pareció una buena oportunidad para poner en práctica BFS, los grafos y las tablas hash.
