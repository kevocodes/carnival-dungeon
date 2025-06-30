#include "AssetManager.h"

void AssetManager::loadAssets() {
    // 1) Personajes
    auto loadChar = [&](const QString& name){
        _charMap[name + "_iddle"] = {
            QPixmap(":/sprites/characters/" + name + "/" + name + "_iddle_1.png")
        };
        for(const char* dir : {"down","left","right","up"}) {
            QString key = name + "_walk_" + dir;
            _charMap[key] = {
                QPixmap(":/sprites/characters/" + name + "/" + name + "_walk_"  + dir + "_1.png"),
                QPixmap(":/sprites/characters/" + name + "/" + name + "_walk_"  + dir + "_2.png")
            };
        }
    };
    for(const char* n : {"knight","main_character","skull","troll","viking","wizard"})
        loadChar(n);

    // 2) Tiles de escenario
    auto loadTile = [&](const QString& key){
        _tileMap[key + "_down"] =
          QPixmap(":/sprites/scenario/" + key + "/" + key + "_down.png");
        _tileMap[key + "_up"]   =
          QPixmap(":/sprites/scenario/" + key + "/" + key + "_up.png");
    };
    for(const char* t : {
        "base_cell","wall","changing_wall",
        "give_knight","give_skull","give_troll","give_viking","give_wizard",
        "requires_knight","requires_skull","requires_troll",
        "requires_viking","requires_wizard","start","goal", "visited_cell"
    }) loadTile(t);

    // changing_wall inactive
    _tileMap["changing_wall_inactive_down"] =
      QPixmap(":/sprites/scenario/changing_wall/inactive_changing_wall_down.png");
    _tileMap["changing_wall_inactive_up"]   =
      QPixmap(":/sprites/scenario/changing_wall/inactive_changing_wall_up.png");
}

const QVector<QPixmap>& AssetManager::characterFrames(const QString& key){
    return _charMap[key];
}
const QPixmap& AssetManager::tilePixmap(const QString& key){
    return _tileMap[key];
}
