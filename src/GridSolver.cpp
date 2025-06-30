#include "GridSolver.h"
#include "TriangularGrid.h"
#include "TriangleCell.h"
#include <QSet>
#include <QMap>
#include <QQueue>
#include <QVector>
#include <QDebug>
#include <QPair>
#include <QtMath>       
#include <algorithm>
#include <set>
#include <map>
#include <queue>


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


#include <set>
#include <map>
#include <queue>


//BFS con manejo de estado
Solution GridSolver::solve(TriangularGrid* grid, TriangleCell* start) {
    Solution sol;

    if (!isStartValid(grid, start))
        return sol;

    checkGridIntegrity(grid);

    std::set<SearchState> visited; //Set de visitados
    std::map<SearchState, SearchState> parent;//set de padres o ancestros
    std::map<SearchState, int> turnAt;
    std::queue<SearchState> q;// Cola  para guardar los SearchState

    SearchState startState{start, Disguise::None};//Inicializamos el estado de busqueda sin disfraz
    q.push(startState);
    visited.insert(startState);
    turnAt[startState] = 1;

    SearchState goalState{};
    bool found = false;

    while (!q.empty()) {
        SearchState current = q.front();
        q.pop();
        TriangleCell* cell = current.cell;
        int turn = turnAt[current];

        if (cell->isGoal) {
            goalState = current;
            found = true;
            break;
        }

        for (TriangleCell* neighbor : cell->neighbors) {// vemos las celdas adyacentes
            if (!neighbor)
                continue;

            if (neighbor->isWall)// si es un muro lo ignoramos
                continue;

            bool even = (turn % 2 == 0);
            if ((even && neighbor->wallOnEven) || (!even && neighbor->wallOnOdd))// muro par o impar
                continue;

            if (neighbor->requiredDisguise != Disguise::None &&
                neighbor->requiredDisguise != current.disguise)
                continue;// requiere de disfraz?

            Disguise nextDisguise = current.disguise;
            if (neighbor->givesDisguise != Disguise::None)
                nextDisguise = neighbor->givesDisguise;

            SearchState nextState{neighbor, nextDisguise};// llenamos el estado de busqueda con el disfraz si aplica
            if (visited.count(nextState))
                continue;

            visited.insert(nextState);
            parent[nextState] = current;
            turnAt[nextState] = turn + 1;// siguiente turno
            q.push(nextState);
        }
    }

    if (found) {
        QList<TriangleCell*> path;
        SearchState current = goalState;

        while (current.cell != start) {// Reconstruimos ruta optima en un vector
            path.prepend(current.cell);
            if (parent.find(current) == parent.end()) {
                qDebug() << "GridSolver: Missing parent for state, aborting path build";
                path.clear();
                break;
            }
            current = parent[current];
        }
        path.prepend(start);
        sol.path = path.toVector();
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