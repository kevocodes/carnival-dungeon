Calabozo Carnaval es un juego desarrollado en C++17 utilizando la biblioteca gráfica Qt5. Para compilarlo correctamente, es necesario contar con un entorno de desarrollo que soporte herramientas modernas de construcción como CMake y un compilador C++ compatible. A continuación se describen los pasos para compilar el proyecto en los tres sistemas operativos principales: Linux (Ubuntu/Debian), macOS y Windows.

## Requsitos generales

Antes de iniciar la compilación, asegúrate de tener instalados los siguientes componentes:

- CMake ≥ 3.5

- Compilador C++ con soporte para C++17

  - GCC ≥ 7.0, Clang ≥ 6.0, MSVC ≥ 2019, etc.

- Qt5 (con módulos Widgets y Multimedia)

- Make (o herramienta de construcción equivalente según el sistema operativo)

- Git (opcional, si deseas clonar el repositorio directamente)

⚠️ Nota: El proyecto incluye recursos gráficos y de sonido que deben mantenerse en la misma estructura de carpetas para garantizar su correcta carga al ejecutar el juego.