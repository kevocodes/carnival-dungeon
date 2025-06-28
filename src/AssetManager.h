#ifndef ASSETMANAGER_H
#define ASSETMANAGER_H

#include <QPixmap>
#include <QVector>
#include <QMap>
#include <QString>

class AssetManager {
public:
    static void loadAssets();  
    // claves: "knight_iddle", "knight_walk_down", ..., "base_cell_down", "goal_up", etc.
    static const QVector<QPixmap>& characterFrames(const QString& key);
    static const QPixmap&          tilePixmap       (const QString& key);

private:
    static inline QMap<QString,QVector<QPixmap>> _charMap;
    static inline QMap<QString,QPixmap>          _tileMap;
};

#endif // ASSETMANAGER_H
