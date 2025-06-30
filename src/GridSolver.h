#ifndef GRIDSOLVER_H
#define GRIDSOLVER_H

#include "GridSolver.h"
#include "TriangularGrid.h"      // <-- Needed for full TriangleCell and TriangularGrid
#include "TriangleCell.h"        // <-- Include if TriangleCell is declared in a separate file
#include "DisguiseUtils.h"       // For Disguise enum
#include <QSet>
#include <QQueue>
#include <QMap>
#include <QVector>  

namespace GridSolver {

struct Solution {
    QVector<TriangleCell*> path;
};

Solution solve(TriangularGrid* grid, TriangleCell* start);

}

#endif 
