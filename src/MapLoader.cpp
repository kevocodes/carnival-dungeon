#include "MapLoader.h"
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
      case 'C':
        cell->givesDisguise = Disguise::Clown;
        break;
      case 'V':
        cell->givesDisguise = Disguise::Vampire;
        break;
      case 'P':
        cell->givesDisguise = Disguise::Princess;
        break;
      case 'c':
        cell->requiredDisguise = Disguise::Clown;
        break;
      case 'v':
        cell->requiredDisguise = Disguise::Vampire;
        break;
      case 'p':
        cell->requiredDisguise = Disguise::Princess;
        break;
      case 'E':
        cell->wallOnEven = true;
        break;
      case 'O':
        cell->wallOnOdd = true;
        break;
      // '.' o cualquier otro => celda libre
      default:
        qWarning() << "MapLoader: carácter no reconocido" << ch << "en (" << r << "," << c << ")";
        break;
      }
    }
  }

  return grid;
}
