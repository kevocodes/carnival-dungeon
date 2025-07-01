## Guía de Instalación Multiplataforma

Esta guía detalla paso a paso cómo compilar y ejecutar el videojuego `Calabozo Carnaval` en **Windows**, **Linux** y **macOS**, incluyendo todos los requisitos, configuraciones y comandos necesarios.

Repositorio oficial del proyecto: [https://github.com/UCASV/programming-challenge-tsc012025-pc-grupo23](https://github.com/UCASV/programming-challenge-tsc012025-pc-grupo23)

---

### 1. Requisitos Generales

* **Lenguaje de programación:** C++17
* **Sistema de compilación:** CMake ≥ 3.5
* **Biblioteca gráfica:** Qt 5 (Widgets y Multimedia)
* **Entorno de desarrollo recomendado:** Qt Creator (opcional pero útil)
* **Dependencias adicionales:** Manejo de archivos `.qrc` (recursos), permisos de escritura y lectura en `maps/`

---

### 2. Requisitos por Sistema Operativo

#### 2.1 Windows

1. **Instalar Visual Studio 2019 o superior:**

   * Asegúrate de seleccionar la carga de trabajo "Desarrollo de escritorio con C++" durante la instalación.

2. **Instalar Qt 5 (vía Qt Online Installer):**

   * Descargar desde [https://www.qt.io/download](https://www.qt.io/download).
   * Seleccionar módulos: `Qt 5.x`, `Qt Widgets`, `Qt Multimedia`, y `MSVC x64` compatibles con tu versión de Visual Studio.

3. **Instalar CMake:**

   * Descargar desde [https://cmake.org/download](https://cmake.org/download).
   * Durante la instalación, marcar la opción para añadir CMake al `PATH` del sistema.

4. (Opcional) **Instalar Qt Creator**: Se puede instalar desde el Qt Online Installer y simplifica la configuración del entorno.

#### 2.2 Linux (Ubuntu/Debian)

1. Abre una terminal y ejecuta los siguientes comandos:

```bash
sudo apt update
sudo apt install -y qtcreator qtbase5-dev qt5-qmake cmake libqt5multimedia5-plugins build-essential
```

2. Estos paquetes incluyen:

   * `qtcreator`: IDE con integración a Qt y CMake
   * `qtbase5-dev`, `qt5-qmake`: Librerías de desarrollo de Qt
   * `cmake`: Sistema de compilación
   * `libqt5multimedia5-plugins`: Soporte para audio
   * `build-essential`: Compilador `g++` y herramientas base

#### 2.3 macOS

1. **Instalar Xcode**:

   * Desde la App Store o con el comando:

```bash
xcode-select --install
```

2. **Instalar Homebrew (si no lo tienes):**

```bash
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

3. **Instalar CMake y Qt 5:**

```bash
brew install cmake qt@5
```

4. **Configurar variable de entorno para que CMake encuentre Qt:**

```bash
export CMAKE_PREFIX_PATH="/opt/homebrew/opt/qt@5"
```

Puedes agregar esta línea a tu `~/.zprofile` o `~/.bash_profile` para que se cargue automáticamente.

5. (Opcional) **Instalar Qt Creator**:

   * Disponible en [https://www.qt.io/download](https://www.qt.io/download)

---

### 3. Clonar el Repositorio

```bash
git clone https://github.com/UCASV/programming-challenge-tsc012025-pc-grupo23.git
cd programming-challenge-tsc012025-pc-grupo23
```

---

### 4. Compilar el Proyecto

#### Opción A: Usando Qt Creator (Recomendado)

1. Abre Qt Creator.
2. Selecciona "Abrir archivo o proyecto" y elige el archivo `CMakeLists.txt` dentro del repositorio.
3. Qt Creator detectará automáticamente los kits de compilación disponibles. Selecciona uno con soporte para Qt 5.
4. Haz clic en **Configurar**, luego en **Construir (Build)**, y finalmente en **Ejecutar (Run)**.

#### Opción B: Desde la Terminal (para usuarios avanzados)

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

> Esto generará un ejecutable llamado `CARNIVAL_DUNGEON` dentro de la carpeta `build/`.

---

### 5. Ejecutar el Juego

#### En Windows

```bash
cd build
./Debug/CARNIVAL_DUNGEON.exe  # o ./Release/CARNIVAL_DUNGEON.exe dependiendo de la configuración
```

#### En Linux/macOS

```bash
cd build
./CARNIVAL_DUNGEON
```

Si recibes un error de permisos:

```bash
chmod +x CARNIVAL_DUNGEON
```

---

### 6. Verificación de Recursos

1. **Verifica que el directorio `maps/` esté presente** junto al ejecutable. CMake se encarga de copiarlo automáticamente desde el repositorio original:

```cmake
file(GLOB MAP_FILES "${CMAKE_SOURCE_DIR}/maps/*")
foreach(MAPFILE IN LISTS MAP_FILES)
  configure_file(
    "${MAPFILE}"
    "${CMAKE_BINARY_DIR}/maps/${MAPNAME}"
    COPYONLY
  )
endforeach()
```

2. **Verifica los recursos embebidos `.qrc`**:

```cmake
qt5_add_resources(SPRITES resources/sprites.qrc)
qt5_add_resources(FONTS   resources/fonts.qrc)
qt5_add_resources(SOUNDS  resources/sounds.qrc)
```

3. Los archivos de sprites, sonidos y fuentes deben estar correctamente referenciados en estos `.qrc` y presentes en el proyecto.

---

### 7. Problemas Comunes y Soluciones

| Problema                   | Solución                                                                          |
| -------------------------- | --------------------------------------------------------------------------------- |
| Qt5 no detectado por CMake | Asegúrate de establecer `CMAKE_PREFIX_PATH` en macOS o instalar Qt correctamente. |
| Error con `QtMultimedia`   | Instala `libqt5multimedia5-plugins` o su equivalente según tu sistema.            |
| Fallo al cargar mapas      | Verifica que el directorio `maps/` esté correctamente copiado junto al binario.   |
| Recursos no embebidos      | Asegúrate que los archivos `.qrc` estén bien configurados en `CMakeLists.txt`.    |
| Permisos de ejecución      | En Linux/macOS, usa `chmod +x CARNIVAL_DUNGEON` antes de ejecutar.                |

---

Con esta guía detallada deberías poder compilar y ejecutar el videojuego **CARNIVAL\_DUNGEON** sin inconvenientes en cualquier sistema operativo compatible.
