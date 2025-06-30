#ifndef GRIDSOLVER_H
#define GRIDSOLVER_H

#include "TriangularGrid.h"
#include "TriangleCell.h"
#include "DisguiseUtils.h"
#include <QSet>
#include <QQueue>
#include <QMap>
#include <QVector>

namespace GridSolver {

struct SearchState {
    TriangleCell* cell;
    Disguise disguise;

    bool operator==(const SearchState& other) const {
        return cell == other.cell && disguise == other.disguise;
    }

    bool operator<(const SearchState& other) const {
        if (cell != other.cell)
            return cell < other.cell;
        return static_cast<int>(disguise) < static_cast<int>(other.disguise);
    }
};

struct Solution {
    QVector<TriangleCell*> path;
};

Solution solve(TriangularGrid* grid, TriangleCell* start, int turnCount);

} 



#endif
