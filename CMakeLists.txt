cmake_minimum_required(VERSION 3.5)
project(CARNIVAL_DUNGEON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Ahora buscamos Widgets **y** Multimedia
find_package(Qt5 COMPONENTS Widgets Multimedia REQUIRED)

qt5_add_resources(SPRITES resources/sprites.qrc)
qt5_add_resources(FONTS   resources/fonts.qrc)
qt5_add_resources(SOUNDS  resources/sounds.qrc)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/GuiMainWindow.cpp
    src/TriangularGrid.cpp
    src/TriangleCell.cpp
    src/MapLoader.cpp
    src/ZoomableView.cpp
    src/AssetManager.cpp
    src/PlayerItem.cpp
    src/Sidebar.cpp
    src/BatteryWidget.cpp
    src/StartScreen.cpp
    src/MapEditor.cpp
    src/SoundManager.cpp
    src/GridSolver.cpp
    ${SPRITES}
    ${FONTS}
    ${SOUNDS}
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

# Linkeamos Widgets **y** Multimedia
target_link_libraries(${PROJECT_NAME}
    Qt5::Widgets
    Qt5::Multimedia
)

# Crea el directorio de destino
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/maps")

# Copia todos los archivos de maps/ al build/maps/ en cada configure
file(GLOB MAP_FILES "${CMAKE_SOURCE_DIR}/maps/*")
foreach(MAPFILE IN LISTS MAP_FILES)
  get_filename_component(MAPNAME "${MAPFILE}" NAME)
  configure_file(
    "${MAPFILE}"
    "${CMAKE_BINARY_DIR}/maps/${MAPNAME}"
    COPYONLY
  )
endforeach()
