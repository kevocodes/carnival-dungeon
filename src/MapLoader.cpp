#include "MapLoader.h"
#include "MapEditor.h"
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QDebug>
#include "TriangleCell.h"

TriangularGrid *MapLoader::loadFromFile(const QString &path)
{
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
  {
    qWarning() << "MapLoader: no se pudo abrir" << path;
    return nullptr;
  }

  // Leemos todas las líneas no vacías ni comentarios
  QTextStream in(&f);
  QStringList lines;
  while (!in.atEnd())
  {
    QString l = in.readLine().trimmed();
    if (l.isEmpty() || l.startsWith(';'))
      continue;
    lines << l;
  }

  if (lines.isEmpty())
  {
    qWarning() << "MapLoader: fichero vacío o solo comentarios";
    return nullptr;
  }

  // Inferimos columnas de la primera línea
  int cols = lines.first().size();
  // Validamos que todas las demás tengan la misma longitud
  for (int i = 0; i < lines.size(); ++i)
  {
    if (lines[i].size() != cols)
    {
      qWarning() << "MapLoader: línea" << i << "tiene longitud"
                 << lines[i].size() << "pero se esperaban" << cols;
      return nullptr;
    }
  }

  // inferimos el número de filas
  int rows = lines.size();

  // Validamos que no exceda el máximo permitido
  if (rows > MAX_MAP_SIZE || cols > MAX_MAP_SIZE) {
    qWarning() << "MapLoader: mapa demasiado grande (" << rows << "x" << cols << "), máximo permitido es" << MAX_MAP_SIZE;
    return nullptr;
  }

  // Construimos la grilla
  TriangularGrid *grid = new TriangularGrid(rows, cols);

  // Recorremos cada carácter y asignamos propiedades
  for (int r = 0; r < rows; ++r)
  {
    const QString &line = lines[r];
    for (int c = 0; c < cols; ++c)
    {
      QChar ch = (c < line.length()) ? line[c] : QChar('.');
      TriangleCell *cell = grid->grid[r][c];
      cell->isVisited = false; // Inicializamos como no visitada
      switch (ch.unicode())
      {
      case '#':
        cell->isWall = true;
        break;
      case 'S':
        cell->isStart = true;
        break;
      case 'G':
        cell->isGoal = true;
        break;
      case 'K':
        cell->givesDisguise = Disguise::Knight;
        break;
      case 'k':
        cell->requiredDisguise = Disguise::Knight;
        break;
      case 'L':
        cell->givesDisguise = Disguise::Skull;
        break;
      case 'l':
        cell->requiredDisguise = Disguise::Skull;
        break;
      case 'T':
        cell->givesDisguise = Disguise::Troll;
        break;
      case 't':
        cell->requiredDisguise = Disguise::Troll;
        break;
      case 'V':
        cell->givesDisguise = Disguise::Viking;
        break;
      case 'v':
        cell->requiredDisguise = Disguise::Viking;
        break;
      case 'W':
        cell->givesDisguise = Disguise::Wizard;
        break;
      case 'w':
        cell->requiredDisguise = Disguise::Wizard;
        break;
      case 'E':
        cell->wallOnEven = true;
        break;
      case 'O':
        cell->wallOnOdd = true;
        break;
      case '.':
        break;
      default:
        qWarning() << "MapLoader: carácter no reconocido" << ch << "en (" << r << "," << c << ")";
        break;
      }
    }
  }

  return grid;
}
