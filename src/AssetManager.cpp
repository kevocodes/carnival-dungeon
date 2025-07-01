#include "AssetManager.h"

void AssetManager::loadAssets()
{
  // 1) Personajes
  auto loadChar = [&](const QString &name)
  {
    // Cargar el sprite de parado
    _charMap[name + "_iddle"] = {
        QPixmap(":/sprites/characters/" + name + "/" + name + "_iddle_1.png")};

    // Cargar las animaciones de caminar
    for (const char *dir : {"down", "left", "right", "up"})
    {
      QString key = name + "_walk_" + dir;
      _charMap[key] = {
          QPixmap(":/sprites/characters/" + name + "/" + name + "_walk_" + dir + "_1.png"),
          QPixmap(":/sprites/characters/" + name + "/" + name + "_walk_" + dir + "_2.png")};
    }
  };

  // Cargar los personajes
  for (const char *n : {"knight", "main_character", "skull", "troll", "viking", "wizard"})
    loadChar(n);

  // 2) Tiles de escenario
  auto loadTile = [&](const QString &key)
  {
    // Cargar el sprite de abajo
    _tileMap[key + "_down"] =
        QPixmap(":/sprites/scenario/" + key + "/" + key + "_down.png");
    // Cargar el sprite de arriba
    _tileMap[key + "_up"] =
        QPixmap(":/sprites/scenario/" + key + "/" + key + "_up.png");
  };

  // Cargar los tiles de escenario
  for (const char *t : {
           "base_cell", "wall", "changing_wall",
           "give_knight", "give_skull", "give_troll", "give_viking", "give_wizard",
           "requires_knight", "requires_skull", "requires_troll",
           "requires_viking", "requires_wizard", "start", "goal", "visited_cell"})
    loadTile(t);

  // Cargar los tiles de escenario especiales
  _tileMap["changing_wall_inactive_down"] =
      QPixmap(":/sprites/scenario/changing_wall/inactive_changing_wall_down.png");
  _tileMap["changing_wall_inactive_up"] =
      QPixmap(":/sprites/scenario/changing_wall/inactive_changing_wall_up.png");
}

// Métodos para acceder a los assets
const QVector<QPixmap> &AssetManager::characterFrames(const QString &key)
{
  return _charMap[key];
}

// Método para acceder a los pixmaps de los tiles
const QPixmap &AssetManager::tilePixmap(const QString &key)
{
  return _tileMap[key];
}
