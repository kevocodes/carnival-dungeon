# Desafíos enfrentados y cómo se resolvieron

Durante el desarrollo de `Calabozo Carnaval`, surgieron múltiples retos técnicos que exigieron soluciones prácticas y eficientes. A continuación, se describen los principales desafíos enfrentados, junto con sus respectivas soluciones implementadas usando el código real del proyecto.

## 1. Renderizado de celdas triangulares

**Desafío:** Qt no ofrece soporte nativo para grillas triangulares. Se requería una cuadrícula donde los triángulos alternaran su orientación y fueran navegables.

**Solución:** Se creó la clase `TriangularGrid`, que construye una malla alternante y calcula sus vecinos de forma manual. Las celdas se posicionan así:

```cpp
QPointF p0(c * halfW, r * triH);
item->setPos(p0);
```

Las conexiones entre celdas consideran si el triángulo apunta hacia arriba o abajo:

```cpp
if (cell->pointingUp) {
  if (r + 1 < rows)
    cell->setNeighbor(idx++, grid[r + 1][c]);
} else {
  if (r - 1 >= 0)
    cell->setNeighbor(idx++, grid[r - 1][c]);
}
```

## 2. Movimiento e interacción 100% con ratón

**Desafío:** El juego debía funcionar únicamente con entrada de ratón.

**Solución:** Se implementó un filtro de eventos sobre el `viewport()` del `QGraphicsView`. El método `eventFilter()` captura clics válidos para mover al jugador:

```cpp
if (ev->type() == QEvent::MouseButtonPress) {
    // Obtener coordenadas, buscar celda clicada y mover jugador
}
```

## 3. Muros dinámicos según paridad del turno

**Desafío:** Algunas celdas deben comportarse como muros solo en turnos pares o impares.

**Solución:** Se añadieron atributos `wallOnEven` y `wallOnOdd` a `TriangleCell`. Luego, `tileKeyForCell()` genera claves específicas para cada caso:

```cpp
if (tc->wallOnEven && even)
  key = "changing_wall";
else if (tc->wallOnEven && !even)
  key = "changing_wall_inactive";
```

## 4. Manejo visual de mapas grandes con centrado automático

**Desafío:** El mapa puede ser demasiado grande para ajustarse a pantalla.

**Solución:** Tras cargar el mapa, se centra automáticamente la cámara en su contenido:

```cpp
QRectF bounds = scene->itemsBoundingRect();
scene->setSceneRect(bounds);
view->centerOn(bounds.center());
```

Posteriormente se centra sobre el jugador:

```cpp
view->centerOn(currentCell->tileItem);
```

## 5. Animaciones de movimiento y desplazamiento de cámara

**Desafío:** Se requería un movimiento suave del jugador y del enfoque visual.

**Solución:** Se desarrolló el método `walkTo()` en `PlayerItem` para animar al jugador, y `animateCenterOn()` en `ZoomableView` para desplazar suavemente la vista:

```cpp
view->animateCenterOn(destCenter, 300);
player->walkTo(destCenter.x(), destCenter.y(), 300, dir);
```

## 6. Manejo de sprites animados

**Desafío:** Se necesitaban animaciones fluidas sin un motor de juegos externo.

**Solución:** Se usó una convención de nombres para frames en `AssetManager`, y `PlayerItem::loadSprites()` los registra para animar al personaje:

```cpp
player->loadSprites(disguiseKey(currentDisguise));
player->setPixmap(
  AssetManager::characterFrames(disguiseKey(currentDisguise) + "_iddle")[0]);
```

## 7. Visualización con zoom en mapas grandes

**Desafío:** El usuario debía poder acercar o alejar la vista sobre el mapa.

**Solución:** Se implementó la clase `ZoomableView`, que hereda de `QGraphicsView` y redefine `wheelEvent()` para aplicar zoom:

```cpp
void ZoomableView::wheelEvent(QWheelEvent* event) {
  double current = transform().m11();
  if (event->angleDelta().y() > 0 && current < _maxScale)
    scale(factor, factor);
  else if (event->angleDelta().y() < 0 && current > _minScale)
    scale(1.0 / factor, 1.0 / factor);
}
```

## 8. Indicadores visuales del HUD

**Desafío:** Mostrar batería, turno y disfraz de forma clara.

**Solución:** En `GuiMainWindow`, se crea una `QStatusBar` personalizada con etiquetas:

```cpp
viewBatteryLabel->setText(QString("🔋 %1").arg(battery));
viewTurnLabel->setText(QString("🔄 %1").arg(...));
viewDisguiseLabel->setText(...);
```

Cada etiqueta tiene un efecto de opacidad aplicado:

```cpp
auto *fx = new QGraphicsOpacityEffect(lbl);
fx->setOpacity(0.3);
lbl->setGraphicsEffect(fx);
```

## 9. Gestor global de audio

**Desafío:** Reproducir sonidos desde cualquier lugar del código sin acoplamientos.

**Solución:** Se diseñó un singleton `SoundManager` accesible mediante `SoundManager::instance()`:

```cpp
SoundManager::instance().playSfx(Sfx::Move);
SoundManager::instance().playBlockingSfx(Sfx::Win);
```

## 10. Creación de sprites sin experiencia en diseño gráfico

**Desafío:** No se contaba con experiencia previa en herramientas de diseño.

**Solución:** Se utilizó Aseprite como solución de pixel art. Se compiló desde código fuente (versión desarrollador) para poder usarlo sin licencia paga, generando sprites fácilmente en formato PNG listos para el juego.

![Aseprite](../img/aseprite.png)

## 11. Editor de mapas personalizado

**Desafío:** Crear una herramienta de edición visual de mapas que fuera estable, intuitiva y validara estructura mínima.

**Solución:** Se diseñó el módulo `MapEditor`, que reutiliza `TriangularGrid` para representar visualmente las celdas, pero con herramientas de edición integradas:

* Selección por clic.
* Asignación de atributos (`isStart`, `isGoal`, `givesDisguise`, etc.).
* Validación de unicidad (solo una celda Start y una Goal).
* Guardado en formato `.map` compatible.

Este editor es modular y mantiene separación entre lógica y presentación. Su implementación superó la complejidad del motor de juego y fue el mayor reto técnico del proyecto.

![Editor de mapas personalizado](../img/mapeditor.png)

!!! note "Nota"
    Cada uno de estos desafíos fue resuelto con un enfoque modular, aprovechando las capacidades de Qt y extendiéndolas mediante programación orientada a objetos. El resultado es un sistema visual sólido, flexible y escalable que cumple con todos los requisitos del proyecto y ofrece una experiencia fluida tanto para jugadores como desarrolladores.
