#ifndef MAPLOADER_H
#define MAPLOADER_H

#include <QString>
#include "TriangularGrid.h"

class MapLoader {
public:
    // Lee el fichero, infiere filas/columnas, construye y devuelve un nuevo TriangularGrid*
    // Devuelve nullptr si hay error de lectura o formato.
    static TriangularGrid* loadFromFile(const QString& path);
};

#endif // MAPLOADER_H
