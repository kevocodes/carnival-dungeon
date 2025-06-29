# SIMU-PROYECTO

## Requisitos

- Qt5 (Widgets)
- CMake ≥ 3.5
- Compilador C++ con soporte C++17

## Cómo compilar y ejecutar

### Linux (Ubuntu/Debian)

1. Instala dependencias:
   ```bash
   sudo apt update
   sudo apt install -y qtcreator qtbase5-dev qt5-qmake cmake libqt5multimedia5-plugins
   ```
2. Crea y entra al directorio de compilación:
   ```bash
   mkdir -p build
   cd build
   ```
3. Genera Makefiles y compila:
   ```bash
   cmake ..
   make
   ```
4. Ejecuta la aplicación:
   ```bash
   ./SIMU_PROYECTO
   ```

---

### macOS

1. Instala Homebrew (si no lo tienes):  
   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```
2. Instala dependencias:
   ```bash
   brew update
   brew install cmake qt@5
   ```
3. (Opcional) Añade Qt5 a CMake:
   ```bash
   export Qt5_DIR="$(brew --prefix qt@5)/lib/cmake/Qt5"
   ```
4. Compila y ejecuta:
   ```bash
   mkdir -p build
   cd build
   cmake ..
   make
   ./SIMU_PROYECTO
   ```

---

### Windows

1. Descarga e instala:
   - **Qt 5.x** (incluye QtWidgets) desde el instalador oficial.
   - **CMake** y añade `cmake.exe` a tu PATH.
2. Abre una terminal "Qt 5.x for Desktop" (del menú de Qt).
3. En la raíz del proyecto:
   ```powershell
   mkdir build
   cd build
   ```
4. Genera y compila (ajusta el generador si usas otra versión de Visual Studio):
   ```powershell
   cmake .. -G "Visual Studio 16 2019"
   cmake --build . --config Release
   ```
5. Ejecuta:
   ```powershell
   .\Release\SIMU_PROYECTO.exe
   ```
