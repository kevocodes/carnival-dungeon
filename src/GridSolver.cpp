#include "GridSolver.h"
#include "TriangularGrid.h"
#include "TriangleCell.h"
#include <QSet>
#include <QMap>
#include <QQueue>
#include <QVector>
#include <QDebug>
#include <algorithm>


namespace GridSolver {

// Helper: Verificar validez de celda de inicio.
bool isStartValid(TriangularGrid* grid, TriangleCell* start) {
    if (!grid || !start) {
        qDebug() << "GridSolver: Null grid or start";
        return false;
    }

    if (start->isWall) {
        qDebug() << "GridSolver: Start cell is a wall";
        return false;
    }

    if (start->requiredDisguise != Disguise::None) {
        qDebug() << "GridSolver: Start cell requires a disguise";
        return false;
    }

    return true;
}

// Helper: Verificar integridad
void checkGridIntegrity(TriangularGrid* grid) {
    if (!grid) {
        qDebug() << "GridSolver: Null grid in integrity check";
        return;
    }

    for (const auto& row : grid->grid) {
        for (auto* cell : row) {
            if (!cell) {
                qDebug() << "GridSolver: Null cell found in grid";
                continue;
            }
            for (TriangleCell* neighbor : cell->neighbors) {
                if (!neighbor) {
                    qDebug() << "GridSolver: Null neighbor for cell" << cell;
                }
            }
        }
    }
}

// Helper: Validar continuidad
bool validatePath(const QVector<TriangleCell*>& path) {
    if (path.isEmpty()) {
        qDebug() << "GridSolver: Empty path";
        return false;
    }

    for (int i = 0; i + 1 < path.size(); ++i) {
        TriangleCell* current = path[i];
        TriangleCell* next = path[i + 1];

        if (std::find(current->neighbors.begin(), current->neighbors.end(), next) == current->neighbors.end()) {
            qDebug() << "GridSolver: Path discontinuity between" << current << "and" << next;
            return false;
        }

        if (current->isWall || next->isWall) {
            qDebug() << "GridSolver: Wall cell in path";
            return false;
        }
    }

    return true;
}


//Imprimir camino
void printPath(const QVector<TriangleCell*>& path) {
    qDebug() << "Solver: Path length =" << path.size();
    for (TriangleCell* cell : path) {
        qDebug() << "  cell at (" << cell->row << "," << cell->col << ") Goal:" << cell->isGoal;
    }
}


Solution solve(TriangularGrid* grid, TriangleCell* start) {
    Solution sol;

    if (!isStartValid(grid, start))
        return sol;

    checkGridIntegrity(grid);

    QSet<TriangleCell*> visited;
    QMap<TriangleCell*, TriangleCell*> parent;
    QMap<TriangleCell*, int> turnAt; // Track turn number at each cell
    QQueue<TriangleCell*> q;

    q.enqueue(start);
    visited.insert(start);
    turnAt[start] = 1; // First move is turn 1

    TriangleCell* goal = nullptr;

    while (!q.isEmpty()) {
        TriangleCell* current = q.dequeue();
        if (!current) continue;

        int currentTurn = turnAt[current];

        if (current->isGoal) {
            goal = current;
            break;
        }

        for (TriangleCell* neighbor : current->neighbors) {
            if (!neighbor || visited.contains(neighbor))
                continue;

            // Muro Estatico
            if (neighbor->isWall)
                continue;

            // No pasar si es muro cambiante en par o impar
            bool even = (currentTurn % 2 == 0);
            if ((even && neighbor->wallOnEven) || (!even && neighbor->wallOnOdd))
                continue;

            // Se requiere disfraz.
            if (neighbor->requiredDisguise != Disguise::None)
                continue;


            visited.insert(neighbor);
            parent[neighbor] = current;
            turnAt[neighbor] = currentTurn + 1; // Next turn
            q.enqueue(neighbor);
        }
    }

    //Reconstruimos el camino y lo guardamos en sol.path
    if (goal) {
        TriangleCell* current = goal;
        while (current && current != start) {
            sol.path.prepend(current);
            if (!parent.contains(current)) {
                qDebug() << "GridSolver: Missing parent for cell, aborting path build";
                sol.path.clear();
                return sol;
            }
            current = parent[current];
        }
        sol.path.prepend(start);
    } else {
        qDebug() << "GridSolver: No goal found from start";
    }

    printPath(sol.path);

    if (!validatePath(sol.path)) {
        qDebug() << "GridSolver: Invalid path, clearing";
        sol.path.clear();
    }

    return sol;
}


} 