# Algoritmo de Resolución

## Descripción General

La siguiente sección documenta la implementación de un algoritmo de búsqueda basado en **Búsqueda en Anchura (BFS) modificada** para encontrar un camino óptimo en una **grid triangular**. El grid incluye restricciones como **muros temporales**, **disfraces necesarios** para  moverse a  ciertas celdas, y **disfraces obtenibles**. Además, el usuario puede moverse manualmente antes de activar el algoritmo, por lo que el estado inicial incluye el turno actual y el disfraz poseído.

---

## Representación del Grafo

El mapa de juego se modela como un **grafo dirigido no ponderado**, donde:

- Los **nodos** o **estados de búsqueda** (`SearchState`) son pares definidos como 
  $$ \text{SearchState} = (\text{celda actual}, \text{disfraz actual}) $$
- Las **aristas**  de dicho grafo existen si una celda adyacente es alcanzable cumpliendo las siguientes condiciones:
  - No ser un muro permanente
  - No estar bloqueada por un muro temporal en el turno actual
  - No requerir un disfraz que el jugador no tenga en ese momento.
  - Se puede obtener un disfraz al moverse al moverse a un vertice o celda.

La **lista de adyacencia** está implícita en el vector `TriangleCell::neighbors`, que define las celdas vecinas para cada celda.

Este modelo de grafo es **dinámico**:
- La posibilidad de moverse cambia según el turno (`turnCount`)
- Los nodos alcanzables pueden variar si se obtiene un disfraz en específico.

---

## Manejo del Espacio de Búsqueda

Dado que los estados no solo dependen de la posición del jugador en el grafo sino también del disfraz que usa, se extiende el espacio de búsqueda a:

- Posibles combinaciones de:  
  `(posición, disfraz) ∈ Celdas × Disfraces`

Para evitar ciclos y sobreexploración:
- Se utiliza un conjunto (`std::set`) (Red Black Tree)de estados visitados
- Se guarda el "padre", de cada estado para reconstruir el camino
- Se registra el turno exacto en que se alcanzó un estado (`std::map<SearchState, int>`)

---


## Manejo con la interfaz

Se utiliza una función definida en la cabecera GridSolver.h,  llamada solve , la cual toma como parámetro el grid(lista de adyacencia),
el nodo o celda  de inicio, y el turno actual.

El algoritmo como tal, como se mencionó anteriormente es una modificación de Breadth First Search para encontrar la ruta más corta en un grafo 
no ponderado.

La función retorna un vector de celdas con el camino optimo, para alcanzar el nodo meta, esta se reconstruye en GuiMainWindow.cpp.
Cabe mencionar que realizan validaciones antes  de reconstruir la solución y animar los movimentos del personaje, para indicar si existe o no un camino óptimo.


## Durante la ejecución del BFS

- Se inicia desde un estado compuesto por la celda de partida y el disfraz actual.
- Cada estado considera el número de turno (`turnCount`) para evaluar la presencia de muros temporales.
- Se exploran las celdas vecinas, validando:

  - Que **no sean muros permanentes** (`isWall`)
  - Que **no estén bloqueadas por muros temporales** (`wallOnEven`, `wallOnOdd`)
  - Que el jugador tenga el **disfraz requerido**, si aplica

- Si una celda **otorga un disfraz**, este se actualiza en el nuevo estado.
- Se **registra el turno** en el que se llega a cada estado para aplicar correctamente las reglas condicionales.
- El algoritmo finaliza exitosamente cuando se alcanza una celda con `isGoal == true`.

---

## Reconstrucción de la solución

Una vez alcanzado un estado objetivo, se reconstruye el camino óptimo utilizando un mapa de padres (`parent`):

1. Se parte del estado objetivo (`goalState`)
2. Se sigue el mapa `parent[state]` hacia atrás hasta llegar al estado inicial
3. Se insertan las celdas recorridas en orden inverso
4. Finalmente, se invierte el orden para obtener la secuencia desde el inicio hasta la meta

Este procedimiento garantiza que el camino reconstruido:
- Es válido (pues se forma solo con pasos legales)
- Representa una solución óptima en número de pasos (por ser BFS)

---

## Estructuras de datos usadas

| Estructura                          | Propósito                                                     |
|------------------------------------|---------------------------------------------------------------|
| `std::queue<SearchState>`          | Procesar los estados en orden BFS                             |
| `std::set<SearchState>`            | Evitar visitar el mismo estado más de una vez                 |
| `std::map<SearchState, SearchState>` | Registrar el estado padre para reconstrucción del camino      |
| `std::map<SearchState, int>`       | Registrar el turno en el que se alcanza cada estado           |



### `std::set<SearchState>`

Se utiliza para llevar un registro de todos los estados ya visitados durante la ejecución del algoritmo. Cada estado está compuesto por una celda y un disfraz, y debe evitarse revisitar combinaciones previamente exploradas.

- Internamente, `std::set` se implementa como un **árbol rojo-negro (Red-Black Tree)**.
- Esto garantiza que **las operaciones de inserción, búsqueda y eliminación tienen complejidad**:

\[
O(\log N)
\]

donde \( N \) es el número de elementos ya insertados.

Esto resulta crucial para mantener el rendimiento del algoritmo conforme el espacio de búsqueda crece.

### `std::map<SearchState, ...>`

Se utiliza para:

- Registrar el **estado padre** de cada nodo visitado, facilitando la reconstrucción del camino.
- Registrar el **turno** en que se llega a un estado.

También está basado en un árbol rojo-negro, por lo tanto:

- Las operaciones de búsqueda e inserción tienen **complejidad \(O(\log N)\)**.
- **No hay colisiones**, ya que los elementos se ordenan y gestionan jerárquicamente.

Esto lo diferencia de `std::unordered_map`, donde podría haber **colisiones en el hash** si no se define adecuadamente una función de `hash`.

---

### Consideraciones computacionales

En un BFS tradicional, se espera que cada nodo sea insertado y consultado una sola vez. Usar `std::set` y `std::map` con claves ordenadas asegura:

- **Desempeño estable** sin necesidad de definir funciones hash
- **Ausencia de colisiones** que afecten la consistencia
- **Orden de ejecución predecible**, lo cual facilita la depuración y análisis

## Análisis del Algoritmo

### Modelado como grafo

Sea $$G = (V, E)$$ un grafo no dirigido donde:

- $$V = \{ (c, d) \mid c \in \text{Celdas del grid},\ d \in \text{ disfraces posibles} \}$$
- $$E = \{ ((c_1, d_1), (c_2, d_2)) transición válida entre celdas con reglas de turnos y disfraces  \}$$

### Objetivo

Encontrar un camino desde el estado inicial $$(c_0, d_0)$$ hasta un estado final $$(c_g, d_k)$$ tal que:

\[
\min \sum_{i=0}^{k-1} w(P_i, P_{i+1}) = k
\]

### Propiedades de BFS

1. Explora en capas (niveles).
2. Es óptimo cuando todas las aristas tienen el mismo peso.
3. Greedy property: un nodo alcanzado primero no tiene otro camino más corto.

### Impacto de `turnCount`

Pasar el `turnCount` modifica el grafo efectivo:
- Cambia el estado inicial.
- Cambia la validez dinámica de aristas (muro par/impar).
- BFS sigue garantizando optimalidad, ahora desde ese turno.

### Complejidad

Sea $$g = \text{número de celdas}$$, $$k = \text{disfraces posibles}$$

\[
n = |V| \leq g \cdot k
\]

Cada estado visitado una vez: $$O(n)$$  
Cada inserción/búsqueda en `std::set` y `std::map`: $$O(\log n)$$

\[
T(n) = O(n \log n)
\]

Esto implica que, en el peor caso, si se visitan \( N \cdot D \) estados (donde \( D \) es la cantidad de disfraces posibles):

- El costo total por inserciones y búsquedas es aproximadamente:

\[
O(N \cdot D \cdot \log(N \cdot D))
\]


### Correctitud

**Invariante:** si $$(c, d)$$ es alcanzado por BFS en turno $$t$$, no hay camino más corto posible desde el inicio.

**Demostración:** por inducción sobre la distancia del estado al inicio.  
BFS garantiza exploración por niveles => optimalidad del camino bajo restricciones dinámicas.[1]

### Conclusión

La modificación con `turnCount` reserva la correctitud y optimalidad de BFS. El algoritmo sigue siendo eficiente y correcto para grafos dinámicos construidos sobre cualquier configuración que pueda tomar el mapa(grafo).


## Referencias

[1] T. H. Cormen, C. E. Leiserson, R. L. Rivest, and C. Stein. *Introduction to Algorithms*. 4th ed., The MIT Press, 2022. Capítulo 22: Elementary Graph Algorithms.


