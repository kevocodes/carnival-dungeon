# Controles Generales del Juego

**Calabozo Carnaval** está diseñado para jugarse exclusivamente con el ratón, ofreciendo una experiencia centrada en la interacción visual y táctil sobre un mapa de celdas triangulares. Esta sección detalla todas las formas de control que el jugador utiliza durante el desarrollo normal de una partida.

## Mover al jugador

* **Qué hace**: Desplaza al personaje desde su posición actual a una celda adyacente.
* **Cómo se activa**: Haz clic izquierdo sobre una celda contigua que esté habilitada.
* **Condiciones para que funcione**:

    * La celda debe estar vacía o ser una celda especial que el jugador pueda atravesar.
    * El jugador debe portar el disfraz requerido si la celda lo exige.
    * La celda debe estar activa según el turno actual (par o impar).
    * Debe haber suficiente energía (batería) para realizar el movimiento.

## Movimiento no permitido

Si la celda clickeada no cumple con las condiciones anteriores:

  * El personaje no se mueve.
  * Puede emitirse un sonido de error (si el volumen está activo).
  * No se consume energía.

## Botón "Solve"

* **Qué hace**: Calcula y ejecuta la ruta óptima hacia la meta usando un algoritmo interno.
* **Cómo se activa**: Clic izquierdo sobre el botón "Solve".
* **Resultado**: El personaje se mueve automáticamente siguiendo la solución calculada.

    ![Resolver mapa](../img/solve.gif)

## Botón "Restart"

* **Qué hace**: Restaura el estado inicial del mapa, reiniciando el juego desde cero.
* **Cómo se activa**: Clic izquierdo sobre el botón "Restart".
* **Cuándo se puede usar**: En cualquier momento, incluyendo tras perder o ganar.
* **Resultado**: Se reinicia la batería, el disfraz, y la posición del jugador. Todas las celdas vuelven a su estado inicial.

## Botón "Leave Game"

* **Qué hace**: Cierra la partida actual y regresa al menú principal del juego.
* **Cómo se activa**: Clic izquierdo sobre el botón "Leave Game".
* **Cuándo se puede usar**: En cualquier momento.
* **Resultado**: El juego vuelve a la pantalla inicial. No se guarda el progreso actual.

## Botón "Load Level"

* **Qué hace**: Carga un mapa personalizado desde la carpeta de mapas.
* **Cómo se activa**: Clic izquierdo sobre el botón "Load Level" en la interfaz.
* **Cuándo se puede usar**: Desde el menú principal o el editor de mapas.
* **Resultado**: Se abre un selector de archivo, el jugador elige un mapa y este se carga para jugar o editar.

## Cómo hacer zoom

* **Con ratón**: Usa la rueda de scroll hacia arriba para acercar (*zoom in*) y hacia abajo para alejar (*zoom out*) mientras apuntas sobre el área del mapa.
* **Con touchpad**: Usa el gesto de "pellizcar para alejar" o "expandir para acercar" con dos dedos.

## Botón "Reset Zoom"

* **Qué hace**: Restaura el nivel de zoom de la vista del mapa a su escala original.
* **Cómo se activa**: Clic izquierdo sobre el botón "Reset Zoom".
* **Cuándo se puede usar**: En cualquier momento durante el juego o la edición.
* **Resultado**: La cámara se reajusta para mostrar el mapa a su tamaño predeterminado, ideal para orientarse rápidamente.

## Indicador de batería

El indicador de batería muestra cuánta energía le queda al jugador antes de que el juego finalice. Cada paso realizado por el personaje consume una unidad de batería. Si la batería llega a cero, la partida termina y se muestra una pantalla de derrota.

* Qué hace: Informa visualmente el número de movimientos restantes.
* Cómo se muestra: A través de un icono de batería o número visible en el HUD.
* Cuándo cambia: Se actualiza automáticamente con cada movimiento realizado.

    ![Bateria](../img/bateria.png)

## Indicador de turno (par/impar)

El juego alterna entre turnos pares e impares con cada acción del jugador. Algunas celdas especiales cambian su estado dependiendo del tipo de turno. Este indicador permite al jugador anticiparse a esos cambios.

* Qué hace: Indica si el turno actual es par o impar.
* Cómo se muestra: En la esquina inferior izquierda se encuentra un texto indicando si el turno es par o impar.
* Cuándo cambia: Al realizar un movimiento, el turno se incrementa y se actualiza el indicador.

    ![Turno par e impar](../img/parImpar.gif)

## Indicador de disfraz actual

El jugador puede obtener disfraces especiales durante la partida, y cada uno permite acceder a diferentes zonas del mapa. El indicador de disfraz actual muestra cuál está equipado en ese momento.

* Qué hace: Informa al jugador qué disfraz tiene activo.
* Cómo se muestra: El retrato del personaje usa el disfraz capturado.
* Cuándo cambia: Al recoger un nuevo disfraz, el indicador se actualiza para reflejar el cambio.

## Ingreso al editor desde el botón "Map editor"

El editor de mapas puede abrirse desde el botón "Map editor" ubicado en la pantalla principal o en la interfaz durante la partida. Permite modificar mapas existentes o crear otros nuevos.

* Qué hace: Abre el modo de edición.
* Cómo se activa: Clic izquierdo sobre el botón "Map editor".
* Cuándo se puede usar: En cualquier momento desde el menú o dentro de una partida.

## Selección de tipo de celda

En el editor, el jugador puede seleccionar el tipo de celda que desea colocar en el mapa utilizando un panel lateral.
* Qué hace: Define qué tipo de celda se colocará al hacer clic sobre el mapa.
* Cómo se activa: Seleccionando la celda que desea colocar en el panel de herramientas.
* Tipos disponibles: celda libre, pared, inicio, meta, otorgador de disfraz, requerimiento de disfraz, celda sensible a turno.

  ![Celdas](../img/celdasDiferentes.png)

## Colocación de celda: libre, pared, inicio, meta

Una vez seleccionado el tipo de celda, el jugador puede colocarla directamente sobre el mapa haciendo clic izquierdo.

* Qué hace: Inserta el tipo de celda elegido en la posición seleccionada.
* Cómo se activa: Clic izquierdo sobre la cuadrícula del mapa.
* Tipos comunes: celda libre (transitable), pared (bloqueada), celda de inicio, celda de meta.

![Colocar celdas](../img/colocarCelda.gif)

## Colocación de celda que otorga disfraz

Estas celdas permiten que el jugador obtenga un disfraz al pasar sobre ellas.

* Qué hace: Agrega al mapa una celda que otorga un disfraz específico.
* Cómo se activa: Seleccionar el tipo correspondiente y hacer clic en el mapa.
* Disfraces posibles: caballero, troll, calavera, vikingo, hechicero.

## Colocación de celda que requiere disfraz

Estas celdas solo permiten el paso si el jugador lleva el disfraz correcto.

* Qué hace: Coloca una celda que bloquea el paso a menos que se cumpla el requisito de disfraz.
* Cómo se activa: Seleccionar tipo de requerimiento y hacer clic sobre el mapa.

## Edición de celdas sensibles a turno (par/impar)

Algunas celdas pueden comportarse diferente según el turno. El editor permite definir este comportamiento.

* Qué hace: Marca una celda para que cambie su estado dependiendo del turno.
* Cómo se activa: Seleccionando la opción correspondiente en el panel y haciendo clic sobre la celda deseada (una celda es exclusivamente para turno par y otra para turno impar).

## ¿Cómo cambiar una celda?

En el editor de mapas, no es necesario eliminar manualmente una celda para colocar otra en su lugar. El sistema está diseñado para ser rápido y fluido.

* Qué hace: Permite reemplazar cualquier celda existente simplemente colocando una nueva encima.
* Cómo se activa: Selecciona el tipo de celda deseado en el panel de herramientas y haz clic izquierdo directamente sobre la celda que deseas cambiar.
* Resultado: La celda original se sustituye inmediatamente por la nueva sin necesidad de borrado previo.

![Cambiar celdas](../img/cambiarCelda.gif)

## Guardado del mapa

Una vez que el mapa está configurado, se puede guardar para futuras partidas.

* Qué hace: Guarda el diseño actual del mapa en un archivo.
* Cómo se activa: Clic izquierdo sobre el botón "Guardar" en la interfaz del editor.
* Cuándo se puede usar: En cualquier momento dentro del modo editor.

