# Cómo se manejó la visualización

## 1. Modelo de visualización

El videojuego *Calabozo Carnaval* utiliza el modelo de **escena-vista** de Qt para representar visualmente el entorno de juego. Este modelo se basa en las clases `QGraphicsScene` y `QGraphicsView`, que permiten una manipulación detallada de elementos gráficos, ideal para renderizar una grilla de celdas triangulares, un jugador animado y elementos interactivos como disfraces o muros.

### Justificación del tamaño máximo del mapa

Durante el desarrollo se realizaron pruebas para determinar el tamaño máximo razonable del mapa que puede soportar la aplicación sin comprometer la jugabilidad ni el tiempo de respuesta. Se utilizó un `QElapsedTimer` para medir el tiempo que tomaba resolver un mapa automáticamente usando el autosolver.

Se determinó que el tiempo promedio de resolución por celda es de aproximadamente **0.35 segundos**. Con base en esto, se calcularon los tiempos de resolución aproximados:

* **25 × 25** → 625 celdas → \~218.75 segundos → **3.64 minutos**
* **30 × 30** → 900 celdas → \~315 segundos → **5.25 minutos**

Este cálculo representa un **peor escenario**, asumiendo que se recorren todas las celdas posibles. Por lo tanto, se decidió **fijar el tamaño máximo en 25×25** para asegurar un balance entre legibilidad del mapa y tiempo de ejecución aceptable.

Esta decisión sigue la estrategia sugerida en el enunciado de la definición del proyecto:

> * Usar una cantidad de celdas en el rango 10–20.
> * Medir el tiempo de ejecución.
> * Aumentar progresivamente hasta encontrar un límite razonable.

La elección de 25×25 se justifica como el punto óptimo que permite flexibilidad en el diseño de niveles, manteniendo una ejecución eficiente dentro de los márgenes establecidos para la experiencia de juego.

### Clases utilizadas

* **`ZoomableView`**: hereda de `QGraphicsView` y se encarga de mostrar la escena completa con soporte para zoom y eventos del ratón.
* **`TriangularGrid`**: contiene la estructura lógica del mapa y su función `addToScene()` agrega visualmente las celdas a la escena.
* **`TriangleCell`**: representa una celda individual y mantiene una referencia a su `tileItem`, que es un `QGraphicsPixmapItem`.
* **`PlayerItem`**: una subclase personalizada que representa al jugador, maneja la animación y el movimiento.

### Inicialización de la escena y la vista

En `GuiMainWindow.cpp`, la escena se crea con:

```cpp
scene = new QGraphicsScene(this);
```

Y se asocia a la vista `ZoomableView`:

```cpp
view = new ZoomableView(scene, this);
view->setBackgroundBrush(QBrush(QColor("#38170f")));
view->setRenderHint(QPainter::Antialiasing, false);
view->setFrameShape(QFrame::NoFrame);
view->setFrameShadow(QFrame::Plain);
```

Esta vista se coloca dentro de un `QVBoxLayout` en un contenedor central junto a una barra de estado personalizada:

```cpp
vlay->addWidget(view, /*stretch=*/1);
vlay->addWidget(viewStatusBar);
```

### Composición del mapa en la escena

La función `TriangularGrid::addToScene()` dibuja cada celda del mapa con un `QGraphicsPixmapItem`. Cada celda triangular se representa con una imagen seleccionada en función de su tipo y orientación:

```cpp
QString key = tileKeyForCell(tc, r, c, 0);  // decide el sprite según el estado de la celda
QPixmap pix = AssetManager::tilePixmap(key);
auto *item = scene->addPixmap(pix);
item->setScale(SPRITE_SCALE);

// Posición según fila y columna
QPointF p0(c * halfW, r * triH);
item->setPos(p0);
tc->tileItem = item;
```

Esto garantiza un posicionamiento "pixel-perfect" para celdas triangulares. Además, si la celda da un disfraz, se le asigna un `ZValue` más alto para superponerla:

```cpp
if (tc->givesDisguise != Disguise::None) {
    item->setZValue(1.0);
}
```

### Posicionamiento del jugador

El jugador se crea con `PlayerItem` y se posiciona en el centro exacto de la celda inicial:

```cpp
const float halfW = TILE_SIDE * 0.5f;
const float triH = TILE_SIDE * std::sqrt(3.0f) / 2.0f;
QPointF center = currentCell->tileItem->pos() + QPointF(halfW, triH * 0.5f);

player = new PlayerItem();
player->loadSprites(disguiseKey(currentDisguise));
player->setPos(center);
player->setZValue(1);
scene->addItem(player);
```

### Centrado de la vista y ajustes visuales

Una vez que se han agregado todos los elementos a la escena, se centra la vista en el mapa y se ajusta su rectángulo de escena:

```cpp
QRectF bounds = scene->itemsBoundingRect();
scene->setSceneRect(bounds);
view->centerOn(bounds.center());
```

Al cargar o reiniciar un nivel, la vista se centra en la celda de inicio del jugador:

```cpp
view->centerOn(currentCell->tileItem);
```

### Justificación técnica

El modelo escena-vista de Qt fue seleccionado por las siguientes razones:

* **Separación clara** entre lógica y representación visual.
* **Soporte nativo** para zoom, desplazamiento y detección de colisiones.
* **Rendimiento eficiente** al manejar cientos de elementos en escena.
* **Facilidad de animación** y actualización visual con `QGraphicsItem::update()`.

Esta arquitectura ha permitido implementar una visualización rica, interactiva y escalable en el contexto de un mapa triangular con reglas visuales que cambian en función del turno, disfraces y objetivos del jugador.

## 2. Diseño y renderizado del mapa

El mapa del juego está compuesto por una grilla de celdas triangulares representadas mediante objetos de la clase `TriangleCell`. Cada celda contiene información lógica (posición, si es un muro, si contiene un disfraz, etc.) y una referencia visual a su representación gráfica (`tileItem`) dentro de la escena.

### Generación de la grilla

La clase `TriangularGrid` genera la grilla en su constructor, alternando la orientación de los triángulos y enlazando vecinos según su disposición geométrica:

```cpp
for (int r = 0; r < rows; ++r) {
  for (int c = 0; c < cols; ++c) {
    bool up = ((r + c) % 2 == 0);
    grid[r][c] = new TriangleCell(r, c, up);
  }
}
```

Luego se asignan los vecinos dependiendo de si el triángulo apunta hacia arriba o hacia abajo:

```cpp
if (cell->pointingUp && r + 1 < rows)
  cell->setNeighbor(idx++, grid[r + 1][c]);
else if (!cell->pointingUp && r - 1 >= 0)
  cell->setNeighbor(idx++, grid[r - 1][c]);
```

### Representación visual en escena

La función `addToScene(QGraphicsScene *scene, float side)` de `TriangularGrid` posiciona gráficamente cada celda utilizando `QGraphicsPixmapItem`, basado en su tipo y orientación:

```cpp
QString key = tileKeyForCell(tc, r, c, 0);
QPixmap pix = AssetManager::tilePixmap(key);
auto *item = scene->addPixmap(pix);
item->setScale(SPRITE_SCALE);
QPointF p0(c * halfW, r * triH);
item->setPos(p0);
tc->tileItem = item;
```

Las claves visuales (`tileKeyForCell`) consideran múltiples estados:

* `wall`, `visited_cell`, `goal`, `start`
* `give_<disguise>` para celdas que otorgan un disfraz
* `requires_<disguise>` para zonas restringidas
* `changing_wall` o `changing_wall_inactive` según el turno

Esto permite que la visualización se adapte automáticamente a las reglas del juego.

### Refrescado dinámico por turno

Cada vez que el jugador realiza una acción, las celdas pueden cambiar de estado visual dependiendo de si el turno es par o impar. Para esto se utiliza:

```cpp
void TriangularGrid::refreshTiles(int turn) {
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < cols; ++c) {
      TriangleCell *tc = grid[r][c];
      QString key = tileKeyForCell(tc, r, c, turn);
      QPixmap pix = AssetManager::tilePixmap(key);
      tc->tileItem->setPixmap(pix);
      tc->tileItem->setScale(SPRITE_SCALE);
    }
  }
}
```

Este mecanismo asegura que la representación del mapa se actualice correctamente para reflejar muros dinámicos, caminos visitados, zonas de disfraces y otras reglas visuales del entorno.

### Posicionamiento y escala

Los triángulos se colocan utilizando geometría precisa basada en sus dimensiones:

```cpp
const int halfW = int(side / 2.0f + 0.5f);
const int triH = int(side * std::sqrt(3.0f) / 2.0f + 0.5f);
QPointF p0(c * halfW, r * triH);
```

Esta fórmula posiciona las celdas para lograr el efecto de una grilla compacta de triángulos con orientación alterna, sin espacios entre ellos.

Este sistema permite un renderizado eficiente y flexible, capaz de adaptarse dinámicamente al estado del juego mientras mantiene una representación clara y visualmente atractiva para el jugador.

## 3. Escalado y navegación

La vista principal del juego está controlada por la clase `ZoomableView`, una subclase de `QGraphicsView` que implementa zoom dinámico, animación de centrado y soporte opcional para desplazamiento manual (modo "manita").

### Zoom con la rueda del ratón

El método `wheelEvent()` redefine el comportamiento de la rueda del mouse para hacer zoom con límites configurables entre 50% y 300%:

```cpp title="ZoomableView.h"
void wheelEvent(QWheelEvent* event) override {
    constexpr double step = 1.15;
    double current = transform().m11();
    if (event->angleDelta().y() > 0) {
        if (current < _maxScale) {
            double factor = qMin(step, _maxScale / current);
            scale(factor, factor);
        }
    } else {
        if (current > _minScale) {
            double factor = qMin(step, current / _minScale);
            scale(1.0 / factor, 1.0 / factor);
        }
    }
}
```

Este método asegura una experiencia fluida y controlada para el usuario, manteniendo la escala dentro de los márgenes definidos:

```cpp
_minScale = 0.5;  // Zoom mínimo 50%
_maxScale = 3.0;  // Zoom máximo 300%
```

### Desplazamiento (modo pan)

Con solo presionar la tecla **espacio**, el jugador puede activar o desactivar el modo de arrastre de vista. Esto se maneja con `keyPressEvent()`:

```cpp title="ZoomableView.h"
void keyPressEvent(QKeyEvent* event) override {
    if (event->key() == Qt::Key_Space && !event->isAutoRepeat()) {
        setDragMode(dragMode() == QGraphicsView::NoDrag
                    ? QGraphicsView::ScrollHandDrag
                    : QGraphicsView::NoDrag);
    }
    QGraphicsView::keyPressEvent(event);
}
```

Esto facilita la navegación libre por el mapa sin depender exclusivamente del centrado automático.

### Centrarse en un punto con animación

El método `animateCenterOn()` permite mover suavemente la cámara hacia una coordenada específica dentro de la escena. Esto se usa, por ejemplo, al iniciar un nivel o tras realizar un movimiento:

```cpp title="ZoomableView.cpp"
void ZoomableView::animateCenterOn(const QPointF &scenePoint, int duration) {
    QPointF start = mapToScene(viewport()->rect().center());
    auto *anim = new QVariantAnimation(this);
    anim->setStartValue(start);
    anim->setEndValue(scenePoint);
    anim->setDuration(duration);
    anim->setEasingCurve(QEasingCurve::InOutQuad);
    connect(anim, &QVariantAnimation::valueChanged, this,
            [this](const QVariant &v) {
                centerOn(v.toPointF());
            });
    connect(anim, &QAbstractAnimation::finished, anim, &QObject::deleteLater);
    anim->start();
}
```

Este sistema de navegación visual permite tanto control manual como movimientos automáticos suaves, mejorando la percepción espacial del jugador y facilitando el seguimiento de sus acciones dentro del mapa.

## 4. Gestión de capas y elementos visuales

El orden de representación de los elementos gráficos dentro del juego se gestiona a través del sistema de **capas Z (`ZValue`)** de Qt. Esto permite controlar qué elementos se dibujan por encima o por debajo de otros dentro de la `QGraphicsScene`.

### Celdas del mapa

Cada celda triangular del mapa es un `QGraphicsPixmapItem` almacenado en el campo `tileItem` de la clase `TriangleCell`. Por defecto, todas las celdas tienen un `ZValue` de 0, lo que las coloca en la capa base.

No se asigna manualmente un `ZValue` a la mayoría de las celdas, pero si una celda otorga un disfraz, se le asigna una capa más alta para resaltarla visualmente:

```cpp title="TriangularGrid.cpp"
if (tc->givesDisguise != Disguise::None) {
    item->setZValue(1.0); // celda con disfraz
}
```

Esto asegura que los íconos de disfraces se dibujen encima del resto del mapa, manteniendo su visibilidad.

### Jugador

El personaje del jugador (`PlayerItem`) se posiciona explícitamente en una capa superior con:

```cpp title="GuiMainWindow.cpp"
player->setZValue(1);
```

Esto garantiza que el jugador siempre sea visible por encima del terreno base, sin importar el tipo de celda en la que se encuentre.

### Banner de fin de juego

El banner de victoria o derrota es un `QLabel` superpuesto directamente sobre la `viewport()` de `ZoomableView`. Aunque no se gestiona mediante `ZValue` de la escena, se posiciona visualmente por encima de toda la interfaz mediante `QGraphicsOpacityEffect` y `setVisible(true)`:

```cpp
endBannerLabel = new QLabel(view->viewport());
endBannerLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
endBannerLabel->setVisible(false);
```

### Resultado

Con esta estrategia, el juego mantiene una jerarquía visual clara:

1. **Capa 0** – mapa base (celdas estándar)
2. **Capa 1** – celdas con disfraces, jugador (`PlayerItem`)
3. **Superposición** – banner de fin de juego (`QLabel` sobre la vista)

Esto permite una visualización coherente donde los elementos importantes destacan naturalmente por encima del entorno sin afectar el rendimiento o requerir estructuras complejas de renderizado.

## 5. Interfaz gráfica y componentes adicionales

La interfaz del juego está compuesta por varios elementos visuales clave que proporcionan información al jugador y permiten controlar la ejecución del juego. Esta interfaz se presenta como una barra lateral (`Sidebar`) y una barra de estado (`QStatusBar`) ubicada debajo de la vista principal.

### Sidebar

La clase `Sidebar` hereda de `QWidget` y organiza los componentes en un `QVBoxLayout` centralizado:

```cpp title="Sidebar.cpp"
mainLay->addStretch();
mainLay->addWidget(group);
mainLay->addStretch();
```

Dentro de esta barra se incluyen:

* Un retrato del jugador (`QLabel`):

  ```cpp
  portrait_->setFixedSize(106, 106);
  portrait_->setAlignment(Qt::AlignCenter);
  ```
* Una barra de batería personalizada (`BatteryWidget`).
* Cinco botones con íconos personalizados para acciones del juego:

  * Resolver
  * Reiniciar
  * Cargar
  * Resetear Zoom
  * Salir

Cada botón es plano (`setFlat(true)`) y tiene un tamaño fijo de 234×46 con íconos en PNG:

```cpp
b->setIcon(QIcon(":/sprites/ui/" + img));
b->setIconSize(QSize(234, 46));
```

Las señales de cada botón están conectadas a señales públicas personalizadas, lo que permite a `GuiMainWindow` conectarlas con lógica de juego:

```cpp
connect(btnRestart_, &QPushButton::clicked, this, &Sidebar::restartRequested);
```

### BatteryWidget

`BatteryWidget` es un `QWidget` personalizado que renderiza visualmente el estado de energía del jugador. Utiliza un PNG como marco (`btn_battery.png`) y un rectángulo interno que se rellena proporcionalmente al valor de batería:

```cpp title="BatteryWidget.cpp"
double pct = (_value - _min) / double(_max - _min);
int chunkW = qRound(innerW * pct);
p.fillRect(fillRect, _fillColor);
```

El color del relleno cambia dinámicamente según un umbral de advertencia:

```cpp
_fillColor = (_value <= _warnThreshold ? WARN_COLOR : OK_COLOR);
```

Los colores usados son:

* Verde translúcido (`OK_COLOR`) para estado normal.
* Rojo apagado (`WARN_COLOR`) si el nivel está por debajo del umbral.

### Barra de estado inferior (`QStatusBar`)

Además del `Sidebar`, `GuiMainWindow` integra una barra de estado visual bajo la vista principal. En ella se muestran tres etiquetas con íconos:

```cpp
auto makeFaded = [](QLabel *lbl, qreal opacity) {
    auto *fx = new QGraphicsOpacityEffect(lbl);
    fx->setOpacity(opacity);
    lbl->setGraphicsEffect(fx);
};
```

Estas etiquetas informan sobre:

* Turno actual (par/impar)
* Nivel de batería
* Disfraz equipado

El estilo visual de la barra está personalizado para integrarse con el fondo general:

```cpp
viewStatusBar->setStyleSheet(R"(
    QStatusBar {
      background-color: #38170f;
      border: none;
    }
    QStatusBar QLabel {
      color: #DDD;
      font-weight: bold;
      font-size: 12px;
    }
  )");
```

### Integración visual

Todos los componentes mencionados comparten un esquema de color coherente (`#38170f`) y son insertados directamente en el layout central del `GuiMainWindow`, lo que permite una visualización clara, coherente y funcional de toda la información relevante del juego.

## 6. Optimización visual

La aplicación implementa varias técnicas para garantizar un rendimiento fluido durante la visualización del mapa y la interacción del usuario, especialmente considerando que el renderizado involucra múltiples elementos gráficos animados y actualizables.

### Antialiasing controlado

El `QGraphicsView` principal (`ZoomableView`) puede activar o desactivar el antialiasing. En este caso, se ha decidido desactivarlo explícitamente para priorizar el rendimiento y mantener un estilo visual pixelado, consistente con el arte del juego:

```cpp title="GuiMainWindow.cpp"
view->setRenderHint(QPainter::Antialiasing, false);
```

Esto evita efectos de suavizado que pueden ser costosos en términos de rendimiento y que no aportan valor en un diseño de sprites de baja resolución.

### Transformaciones sin suavizado

Para evitar interpolaciones que degraden el aspecto de los gráficos, también se desactiva el suavizado en transformaciones de imágenes:

```cpp title="ZoomableView.h"
setRenderHint(QPainter::SmoothPixmapTransform, false);
```

Esto asegura que las escalas aplicadas por zoom u otros efectos mantengan la nitidez característica del estilo pixel art.

### Reducción de elementos visibles innecesarios

Durante la ejecución, se evita mantener elementos gráficos fuera de uso. Por ejemplo:

* `scene->clear()` elimina todos los elementos antiguos al cargar un nuevo mapa.
* `player`, `endBannerItem` y otros se eliminan de la escena antes de insertar una nueva instancia.

```cpp
scene->removeItem(player);
delete player;
```

### Uso controlado del Z-buffer

Solo se emplean `setZValue()` en elementos que realmente lo requieren (jugador y celdas con disfraz), evitando sobrecarga innecesaria en la gestión de capas internas.

### Sobrecarga mínima de efectos visuales

Los efectos visuales (como la opacidad en los `QLabel` del `QStatusBar`) se aplican una única vez mediante `QGraphicsOpacityEffect` sin animaciones continuas ni redibujados constantes:

```cpp
auto *fx = new QGraphicsOpacityEffect(lbl);
fx->setOpacity(0.3);
lbl->setGraphicsEffect(fx);
```

### Carga eficiente de recursos

Los recursos visuales como sprites, íconos y fondos se gestionan a través de `AssetManager` y acceden a imágenes ya escaladas previamente, minimizando conversiones en tiempo de ejecución.

## 7. Ejemplo visual del flujo

A continuación se describe el flujo visual típico que ocurre desde el momento en que se carga un mapa hasta que el jugador interactúa con él. Este recorrido ilustra cómo se integran las piezas de visualización descritas previamente.

### 1. Carga del mapa

Cuando se inicia el juego o se carga un nuevo nivel, el método `loadLevel()` en `GuiMainWindow` realiza las siguientes acciones visuales:

* Se limpia la escena actual con `scene->clear()`.
* Se crea una nueva instancia de `TriangularGrid`.
* Se dibujan todas las celdas del mapa en la escena mediante `addToScene()`.

```cpp
grid->addToScene(scene, 50.0f);
```

### 2. Posicionamiento y centrado

Tras poblar la escena, se calcula el rectángulo total de elementos (`itemsBoundingRect`) y se centra la vista sobre ese punto:

```cpp
scene->setSceneRect(bounds);
view->centerOn(bounds.center());
```

Posteriormente, también se centra en la celda inicial del jugador:

```cpp
view->centerOn(currentCell->tileItem);
```

### 3. Creación del jugador

El personaje se crea con `PlayerItem`, se le asignan sprites según su disfraz inicial, y se posiciona gráficamente en el centro de su celda:

```cpp
QPointF center = currentCell->tileItem->pos() + QPointF(TILE_SIDE * 0.5f, TILE_SIDE * std::sqrt(3.0f) / 4.0f);
player->setPos(center);
scene->addItem(player);
```

### 4. Interacción visual

Cuando el jugador hace clic en una celda válida:

* El personaje se anima hacia esa celda con `walkTo()`.
* La cámara se mueve suavemente con `animateCenterOn()`.
* Se actualiza la barra de estado (turno, batería, disfraz).

```cpp
view->animateCenterOn(destCenter, 300);
player->walkTo(destCenter.x(), destCenter.y(), 300, dir);
```

### 5. Actualización de celdas

Cada vez que se realiza un movimiento, las celdas se actualizan visualmente según el turno actual mediante:

```cpp
grid->refreshTiles(turnCount);
```

Esto puede modificar dinámicamente los sprites de muros cambiantes, zonas activas/inactivas, y otras reglas visuales.

### 6. Finalización del nivel

Cuando se alcanza la meta o se agota la batería:

* Se reproduce un sonido de victoria o derrota.
* Se muestra un banner visual en el centro de la pantalla:

```cpp
endBannerLabel->setPixmap(pix);
endBannerLabel->setVisible(true);
```

Este flujo visual cohesivo permite que el jugador experimente el juego de manera clara, dinámica y responsiva, con un sistema visual que refleja fielmente el estado lógico del juego en todo momento.
