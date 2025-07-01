#ifndef ASSETMANAGER_H
#define ASSETMANAGER_H

#include <QPixmap>
#include <QVector>
#include <QMap>
#include <QString>

class AssetManager
{
public:
  static void loadAssets();                                           // Carga los assets desde los recursos
  static const QVector<QPixmap> &characterFrames(const QString &key); // Devuelve los frames de un personaje
  static const QPixmap &tilePixmap(const QString &key);               // Devuelve el pixmap de un tile

private:
  static inline QMap<QString, QVector<QPixmap>> _charMap; // Mapa de personajes y sus frames
  static inline QMap<QString, QPixmap> _tileMap;          // Mapa de tiles y sus pixmaps
};

#endif // ASSETMANAGER_H
