# Biblioteca Gráfica

## Investigación

### 1. Nombre de la biblioteca y versión utilizada

En el desarrollo del proyecto `Calabozo Carnaval`, se utilizó la biblioteca gráfica **Qt**, específicamente la versión **Qt 5**, tal como se configura en el archivo `CMakeLists.txt` del proyecto:

```cmake
find_package(Qt5 COMPONENTS Widgets Multimedia REQUIRED)
```

Esta versión incluye soporte para los módulos **Widgets** y **Multimedia**, que son fundamentales para la construcción de interfaces gráficas ricas en interactividad, así como para el manejo de sonidos y otros elementos multimedia.

La elección de **Qt 5** se fundamenta en su madurez, estabilidad, documentación extensa y amplia comunidad de usuarios. Además, Qt 5 está completamente soportado por herramientas modernas de desarrollo como Qt Creator y sistemas de construcción como CMake, facilitando la integración con otros componentes del sistema del juego.

La compatibilidad de Qt 5 con C++17, definido también en el proyecto:

```cmake
set(CMAKE_CXX_STANDARD 17)
```

asegura una integración fluida con características modernas del lenguaje, mejorando la eficiencia y legibilidad del código fuente.

**Qt 5** fue seleccionada por ser una solución robusta, bien documentada y adecuada para proyectos de mediana a alta complejidad con necesidades gráficas, como lo es un videojuego interactivo en 2D.

### 2. Justificación de selección

La selección de **Qt** como biblioteca gráfica para el proyecto se justifica principalmente por su enfoque integral para el desarrollo de interfaces gráficas y su capacidad de integración con recursos multimedia. Las razones clave son las siguientes:

* **Versatilidad**: Qt permite desarrollar desde interfaces simples hasta aplicaciones complejas con soporte para eventos, multimedia, animaciones y renderizado personalizado.
* **Amplia documentación y comunidad**: La existencia de una base extensa de tutoriales, foros y ejemplos facilita el aprendizaje y la resolución de problemas durante el desarrollo.
* **Facilidad de integración con CMake**: Qt es compatible con CMake, lo que simplifica su uso en entornos de desarrollo modernos. El proyecto utiliza directamente `qt5_add_resources` para integrar sprites, fuentes y sonidos.
* **Soporte para eventos complejos**: A través del sistema de señales y slots, Qt permite implementar interactividad personalizada de forma clara y estructurada.

#### Comparación con otras bibliotecas

| Biblioteca | Enfoque      | Ventajas                 | Desventajas                    |
| ---------- | ------------ | ------------------------ | ------------------------------ |
| **Qt**     | Completo     | GUI, multimedia, eventos | Curva de aprendizaje moderada  |
| **SFML**   | Juegos 2D    | Rápida, sencilla         | GUI limitada                   |
| **SDL2**   | Bajo nivel   | Muy flexible             | Trabajo manual para GUI        |
| **ImGui**  | Herramientas | Ideal para depuración    | No adecuada para UI de usuario |

!!! note "Observación"
    Qt ofrece el mejor balance entre potencia, facilidad de uso y soporte para múltiples tipos de recursos.

Dado que el proyecto requiere tanto interacción gráfica como manejo de recursos y sonidos, **Qt** representó la opción más equilibrada entre facilidad de uso, potencia y compatibilidad con el lenguaje C++.

### 3. Características principales de la biblioteca

Las características más relevantes de **Qt** aprovechadas en este proyecto incluyen:

* **Sistema de Widgets**: Permite construir interfaces gráficas organizadas mediante elementos reutilizables como botones, etiquetas, barras y contenedores visuales.
* **Gestión de eventos**: Qt emplea un mecanismo eficiente de señales y slots para manejar la interacción del usuario, como clics, movimientos del ratón y actualizaciones visuales.
* **Manejo de recursos gráficos**: A través de archivos `.qrc`, se integran imágenes, sonidos y fuentes en el ejecutable, facilitando la portabilidad y organización del proyecto.
* **Renderizado personalizado**: Qt proporciona clases como `QGraphicsView` y `QGraphicsScene` para representar visualmente elementos personalizados, como las celdas triangulares del mapa.
* **Soporte multimedia**: Gracias al módulo `QtMultimedia`, se incorpora fácilmente audio en la aplicación para efectos de sonido o música de fondo.
* **Compatibilidad multiplataforma**: Qt permite compilar la aplicación en Windows, Linux o macOS sin cambiar el código fuente.
* **Herramientas integradas**: Qt Creator ofrece un entorno visual para diseñar interfaces, depurar y gestionar el proyecto de forma centralizada.

```xml title="Ejemplo de archivo .qrc"
<RCC>
  <qresource prefix="/sprites">
    <file>player.png</file>
  </qresource>
</RCC>
```

Estas capacidades convierten a Qt en una herramienta completa y flexible, ideal para aplicaciones interactivas como juegos educativos o de simulación.

### 4. Compatibilidad y portabilidad

Una de las grandes ventajas de utilizar **Qt** es su capacidad de funcionar en múltiples plataformas sin necesidad de modificar el código fuente principal. Esta característica es fundamental para nuestro proyecto ya que pueden ejecutarse en diferentes entornos operativos según se prefiera.

* **Compatibilidad multiplataforma**: Qt permite compilar y ejecutar aplicaciones en **Windows**, **Linux** y **macOS**, utilizando el mismo código base. Esta característica es especialmente útil en equipos de trabajo heterogéneos o cuando se requiere desplegar el proyecto en distintos dispositivos.

* **Soporte para múltiples compiladores**: Qt es compatible con GCC, Clang y MSVC, lo que permite flexibilidad a la hora de seleccionar herramientas de desarrollo.

* **Integración con IDEs**: Qt Creator es un entorno de desarrollo que facilita la portabilidad del proyecto gracias a su compatibilidad con múltiples kits de compilación, configuración de entornos y gestión de dependencias. Además, Qt también puede integrarse con Visual Studio o entornos como CLion.

* **CMake y automatización**: La configuración del proyecto con CMake, como se muestra en el archivo `CMakeLists.txt`, permite generar proyectos nativos para cualquier plataforma objetivo, mejorando la portabilidad y automatizando la compilación.

* **Distribución de recursos embebidos**: Qt permite empaquetar imágenes, sonidos y fuentes directamente en el ejecutable usando archivos `.qrc`, lo que evita problemas de rutas relativas o recursos faltantes al mover la aplicación entre sistemas.

!!! note "Observación"
    Estas características hacen que Qt no solo sea potente y flexible durante el desarrollo, sino también altamente eficiente en la distribución y ejecución del software resultante en múltiples entornos.

### 5. Licenciamiento

Qt se distribuye bajo un modelo dual de licencias: **licencia comercial** y **licencia de código abierto (Open Source)**.

* **Licencia LGPL (Lesser General Public License)**: Qt 5 está disponible bajo LGPL versión 3, que permite el uso gratuito de la biblioteca en proyectos abiertos o incluso cerrados, siempre que se respeten ciertas condiciones, como la posibilidad de relinkeo dinámico y el acceso a las modificaciones del código fuente de Qt en caso de alteraciones.

* **Licencia GPL (General Public License)**: También se puede usar bajo GPL v3, lo que obliga a liberar el código fuente completo del proyecto que utilice Qt bajo esta licencia.

* **Licencia Comercial**: Otorgada por The Qt Company, permite evitar las restricciones de las licencias abiertas, siendo ideal para desarrollos empresariales que desean mantener su código propietario sin publicar modificaciones.

Esta flexibilidad en licenciamiento ha sido uno de los factores clave para optar por Qt en el entorno universitario del proyecto.

## Manual Básico de Uso de Qt

### 1. Instalación de la biblioteca

A continuación se detallan los pasos para instalar la biblioteca **Qt 5** y sus dependencias en los sistemas operativos más comunes. Este proceso está orientado al uso de **CMake** como sistema de construcción.

#### 1.1 Windows

Para instalar Qt en Windows sin usar Qt Creator:

##### Requisitos previos:

* Un compilador compatible como **MinGW** o **Microsoft Visual C++ Build Tools**
* **CMake**
* **Git** (opcional, para clonar proyectos)

##### Instrucciones:

1. Descarga e instala el instalador oficial desde [https://www.qt.io/download-qt-installer](https://www.qt.io/download-qt-installer).
2. Ejecuta el instalador y crea una cuenta gratuita si es necesario.
3. Durante la instalación, selecciona:

   * Qt 5.x (por ejemplo, **Qt 5.15.2**)
   * Solo los componentes deseados, como "MSVC 2019 64-bit" o "MinGW 64-bit"
4. Asegúrate de agregar el directorio `bin` de Qt al **PATH del sistema** (o configura el entorno en CMake manualmente).

```cmake title="Ejemplo de CMake con ruta personalizada"
set(CMAKE_PREFIX_PATH "C:/Qt/5.15.2/msvc2019_64")
find_package(Qt5 COMPONENTS Widgets REQUIRED)
```

#### 1.2 Linux (Ubuntu/Debian)

##### Requisitos previos:

* Compilador: `g++`
* Herramientas: `cmake`, `make`

##### Instalación vía apt:

```bash
sudo apt update
sudo apt install qt5-default qtbase5-dev qtbase5-dev-tools cmake g++
```

Este comando instala Qt 5 y sus componentes esenciales, incluyendo los módulos de Widgets.

#### 1.3 macOS

#### Requisitos previos:

* Xcode y sus herramientas de desarrollo
* Homebrew instalado

#### Instalación vía Homebrew:

```bash
brew update
brew install qt@5
```

Qt se instalará en una ruta como `/usr/local/opt/qt@5`. Puedes configurarla en CMake con:

```cmake
set(CMAKE_PREFIX_PATH "/usr/local/opt/qt@5")
```

!!! warning "Advertencia"
    **Nota:** Algunas versiones de macOS requieren exportar variables de entorno para encontrar correctamente las librerías de Qt en tiempo de ejecución.


En todos los casos, una vez instalado Qt y sus dependencias, se puede utilizar junto con CMake y un entorno de desarrollo de preferencia como Visual Studio Code, CLion o simplemente la terminal.

### 2. Estructura básica de un programa con Qt

La estructura básica de una aplicación Qt en C++ incluye una función `main()` que crea una instancia de `QApplication`, un widget principal (como `QMainWindow`), y luego inicia el bucle de eventos con `app.exec()`.

A continuación, se muestra un ejemplo mínimo funcional:

```cpp title="main.cpp"
#include <QApplication>
#include <QMainWindow>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Ejemplo Qt");
    window.resize(800, 600);
    window.show();

    return app.exec();
}
```

#### Descripción del flujo:

1. **QApplication**: Maneja el ciclo de vida de la aplicación, argumentos y eventos.
2. **QMainWindow**: Ventana principal estándar, con soporte para menús, barras de herramientas, widgets centrales, etc.
3. **show()**: Hace visible la ventana.
4. **app.exec()**: Inicia el bucle de eventos de Qt.

Este programa puede compilarse integrando adecuadamente Qt en un archivo `CMakeLists.txt`, utilizando las configuraciones explicadas en el punto anterior.

### 3. Integración con CMake

Para compilar correctamente una aplicación Qt utilizando **CMake**, es necesario configurar el archivo `CMakeLists.txt` con una serie de ajustes específicos para habilitar la compilación automática de los archivos de metainformación de Qt (como MOC, UIC, RCC) y enlazar las bibliotecas necesarias.

#### Ejemplo básico de CMakeLists.txt

```cmake title="CMakeLists.txt"
cmake_minimum_required(VERSION 3.5)
project(EjemploQt)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

add_executable(${PROJECT_NAME}
    main.cpp
    # otros archivos fuente .cpp, .h o .ui
)

target_link_libraries(${PROJECT_NAME} Qt5::Widgets)
```

#### Explicación de los comandos clave:

* `CMAKE_AUTOMOC`, `AUTORCC`, `AUTOUIC`: Activan el procesamiento automático de archivos de Qt (headers con macros Q\_OBJECT, archivos `.qrc` y `.ui`).
* `find_package`: Busca e incluye los módulos requeridos de Qt.
* `add_executable`: Define los archivos fuente que componen el programa.
* `target_link_libraries`: Enlaza las bibliotecas de Qt requeridas por el ejecutable.

!!! note "Consejo"
    Si se tienen recursos `.qrc`, agregar una línea como `qt5_add_resources  (RESOURCES resources.qrc)` y añadir `${RESOURCES}` al `add_executable`.

Con esta configuración, se puede compilar la aplicación Qt en cualquier sistema con CMake y las bibliotecas correctamente instaladas.

### 4. Creación de interfaces gráficas

Qt permite crear interfaces gráficas tanto de forma manual (desde código) como mediante archivos `.ui` diseñados con Qt Designer. En este manual nos enfocaremos en la creación directa desde código.

#### Creación desde código

Se pueden usar widgets individuales o componer interfaces con `QWidget`, `QVBoxLayout`, `QHBoxLayout`, entre otros.

```cpp title="ventana.cpp"
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>

QWidget* crearVentana() {
    QWidget* ventana = new QWidget;
    QPushButton* boton = new QPushButton("Presióname");

    QVBoxLayout* layout = new QVBoxLayout;
    layout->addWidget(boton);

    ventana->setLayout(layout);
    ventana->setWindowTitle("Mi interfaz Qt");
    return ventana;
}
```

Y luego en `main.cpp`:

```cpp
QWidget* ventana = crearVentana();
ventana->show();
```

#### Alternativa con `.ui` (opcional)

Si se utilizan archivos `.ui` diseñados visualmente con Qt Designer:

1. Asegúrate de tener `CMAKE_AUTOUIC` activado.
2. Agrega el archivo `.ui` al `add_executable` en CMake.
3. Incluye el encabezado generado automáticamente y úsalo desde código:

```cpp
#include "ui_miventana.h"

class MiVentana : public QMainWindow {
    Q_OBJECT
    Ui::MiVentana ui;

public:
    MiVentana() {
        ui.setupUi(this);
    }
};
```

!!! warning "Advertencia"
    Esta opción requiere mantener sincronizados el diseño visual y el código fuente, pero puede acelerar el desarrollo de interfaces complejas.

Ambos métodos son válidos, y pueden combinarse según las necesidades del proyecto.

### 5. Manejo de eventos e interactividad

Una de las características más potentes de Qt es su sistema de **señales y slots**, que permite una comunicación flexible entre objetos. Este mecanismo se utiliza para responder a eventos como clics de botones, cambios de estado, entrada de texto, entre otros.

#### Conectando señales y slots

El método `QObject::connect()` permite vincular una señal emitida por un objeto a un slot (función) de otro objeto.

```cpp title="ejemplo_evento.cpp"
#include <QPushButton>
#include <QObject>

QPushButton* boton = new QPushButton("Haz clic");
QObject::connect(boton, &QPushButton::clicked, []() {
    qDebug("¡Botón presionado!");
});
```

#### Slots personalizados en clases

Si deseas definir slots en tus propias clases, utiliza la macro `Q_OBJECT` y declara los slots como funciones públicas dentro de la sección `slots:`.

```cpp title="miwidget.h"
#include <QWidget>
#include <QPushButton>

class MiWidget : public QWidget {
    Q_OBJECT

public:
    MiWidget();

private slots:
    void manejarClic();

private:
    QPushButton* boton;
};
```

```cpp title="miwidget.cpp"
#include "miwidget.h"
#include <QVBoxLayout>
#include <QDebug>

MiWidget::MiWidget() {
    boton = new QPushButton("Presiona aquí");
    QVBoxLayout* layout = new QVBoxLayout;
    layout->addWidget(boton);
    setLayout(layout);

    connect(boton, &QPushButton::clicked, this, &MiWidget::manejarClic);
}

void MiWidget::manejarClic() {
    qDebug() << "Se hizo clic en el botón";
}
```
!!! warning "Nota"
    Para que los slots funcionen correctamente, asegúrate de que la clase tenga la macro `Q_OBJECT` y que esté compilada con el sistema MOC (activado por `CMAKE_AUTOMOC`).

Este sistema de eventos es fundamental para construir interfaces interactivas y reactivas con Qt.

### 6. Carga de recursos

Qt permite integrar y acceder a recursos como imágenes, fuentes, sonidos y archivos de configuración mediante su sistema de recursos embebidos (`.qrc`). Esto facilita la distribución de la aplicación, ya que todos los recursos pueden compilarse dentro del ejecutable.

#### Creación de un archivo `.qrc`

Un archivo `.qrc` es un archivo XML que lista los recursos utilizados en el proyecto. Por ejemplo:

```xml title="resources.qrc"
<RCC>
  <qresource prefix="/imagenes">
    <file>icono.png</file>
    <file>personaje.png</file>
  </qresource>
</RCC>
```

Este archivo debe incluirse en el `CMakeLists.txt` mediante:

```cmake
qt5_add_resources(RESOURCES resources.qrc)
add_executable(${PROJECT_NAME} main.cpp ${RESOURCES})
```

#### Acceso a recursos desde el código

Una vez que los recursos están compilados, pueden accederse utilizando rutas relativas con el prefijo `:/`:

```cpp
QPixmap icono(":/imagenes/icono.png");
QLabel* etiqueta = new QLabel;
etiqueta->setPixmap(icono);
```

También es posible cargar archivos de sonido, fuentes o incluso archivos de texto con este mismo mecanismo:

```cpp
QSound::play(":/sonidos/salto.wav");
```

!!! note "Consejo" 
    Los prefijos definidos en el archivo `.qrc` actúan como carpetas virtuales dentro del sistema de archivos embebido.

Este sistema garantiza que todos los recursos estén disponibles independientemente del sistema operativo o la ubicación del ejecutable.
